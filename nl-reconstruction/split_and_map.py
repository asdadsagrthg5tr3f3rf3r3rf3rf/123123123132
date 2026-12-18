"""Offline mapper for Ghidra headless and radare2 reports. Python 3.10+."""
import argparse
import hashlib
import json
import re
from collections import defaultdict, Counter
from pathlib import Path

HEX = r'0x[0-9a-fA-F]+'
MODULES = {
    'crypto/xor': r'sha(?:1|256|512)|crypt(?:o|encrypt|decrypt)|\b(?:aes|xor|decrypt|encrypt)\b|\bpxor\b',
    'routing': r'(?:^|[\s/])api/|\broute[s]?\b|\brouter\b|\bMakeRequest\b',
    'network/probe': r'websocket|ws_client|ws_event|ssl_|\btls\b|\b(?:send|recv|socket|connect|WSASend|WSARecv)\b|https?[:/]|Content-Type|User-Agent|Requestor_Instance',
    'simd': r'\b(?:[xyz]mm\d+|_+m(?:128|256|512)\w*|_mm\w+|movdqu|movaps|padd\w+|pshuf\w*|pxor)\b',
    'exports/entry': r'\b(?:entry_point|DllMain|DllEntryPoint|DllRegisterServer|DllGetClassObject)\b',
    'resources': r'FindResource|LoadResource|LockResource|SizeofResource|/rt_|dev/glow|texture|\.png\b|\.ttf\b|/sfnts'
}

def va(x):
    if isinstance(x, int) and not isinstance(x, bool):
        n = x
    elif isinstance(x, str) and re.fullmatch(r'(?:0[xX]|FUN_)?[\da-fA-F]+', x):
        n = int(x.removeprefix('FUN_'), 16)
    else:
        return None
    return f'0x{n:08x}' if 0 < n < 2**64 else None

def fun(a):
    return 'FUN_' + a[2:]

def dump(obj):
    return json.dumps(obj, ensure_ascii=False, sort_keys=True)

def main():
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument('input', type=Path, help='Directory containing ghidra_results.txt')
    parser.add_argument('-o','--out', type=Path, default=Path('mapped'))
    args = parser.parse_args()
    hashes, missing, unresolved = {}, [], []
    def read(name):
        p = args.input / name
        if not p.exists() and name.endswith('.json'):
            missing.append(name)
            return {}
        raw = p.read_bytes()
        hashes[name] = hashlib.sha256(raw).hexdigest()
        s = raw.decode('utf-8-sig')
        return json.loads(s) if name.endswith('.json') else s

    g = read('ghidra_results.txt')
    r = re.sub(r'\x1b\[[0-?]*[ -/]*[@-~]', '', read('r2_results.txt'))
    nodes, bodies, asm, names, owners = {}, {}, {}, {}, defaultdict(set)
    edges = defaultdict(list)
    refs = []
    def node(a, name=None, source=None):
        if not a:
            raise ValueError(f'Invalid address for {name}')
        n = nodes.setdefault(a, dict(name=fun(a), aliases=[], sources=[], strings=[], routes=[],
                                     xrefs=[], calls=[], callers=[], literals=[], indirect=[]))
        if name and name not in n['aliases']:
            n['aliases'].append(name)
            names[name] = a if names.get(name,a) == a else None
        if source and source not in n['sources']:
            n['sources'].append(source)
        return n

    def link(a,b,kind,site=None):
        node(a)
        node(b)
        proof = dict(kind=kind,site=site)
        if proof not in edges[a,b]:
            edges[a,b].append(proof)

    for name,a in re.findall(r'=== References to (\S+) \(('+HEX+r')\)',g.split('--- Analyzing Data References')[0]):
        node(va(a),name,'ghidra_label')
    for section in re.split(r'(?m)(?=^ *(?:--- |=== |\[\*\]))',g):
        m = re.match(r' *--- (?:Caller|Function referencing [^:]+): (\S+) at ('+HEX+r') ---\n',section)
        if m:
            name,addr = m.groups()
            a = va(addr)
            node(a,name,'ghidra')
            bodies[a] = section[m.end():].strip()
        m = re.match(r' *=== References to (\S+) \(('+HEX+r')\)',section)
        if m:
            for x in re.finditer(r'Ref from (\w+)(?: in (\S+))? type=(\w+)(?:\n +In function: (\S+) at (\w+))?',section):
                site,alias,kind,name,addr = x.groups()
                if addr:
                    node(va(addr),name,'ghidra_xref')
                    owners[va(site)].add(va(addr))
                refs.append((va(site),alias,kind,va(m[2]),'ghidra'))

    for section in re.split(r'(?m)(?=^(?:=== |--- ))',r):
        m = re.match(r'=== (XRefs to )?(.+?) \(('+HEX+r')\) ===\n',section)
        if not m:
            continue
        a = va(m[3])
        if m[1]:
            for alias,site,kind in re.findall(r'(?m)^(\S+) ('+HEX+r') \[(\w+)',section):
                refs.append((va(site),alias,kind,a,'r2'))
            continue
        n = node(a,m[2],'r2')
        text = section[m.end():].strip()
        n['diagnostics'] = re.findall(r'(?m)^(?:WARN|ERROR):.*',text)
        for site,insn in re.findall(r'('+HEX+r')\s+[\da-f.]+\s+([^\n]+)',text):
            asm[a] = text
            owners[va(site)].add(a)
            call = re.match(r'call\s+([^;]+)',insn)
            if call:
                op = call[1].strip()
                dest = va(op) or names.get(op)
                if dest:
                    link(a,dest,'r2_call',va(site))
                else:
                    n['indirect'].append(dict(site=va(site),operand=op))

    data_refs = defaultdict(set)
    for a,body in bodies.items():
        n = nodes[a]
        n['warnings'] = body.count('WARNING')
        n['literals'] = sorted(set(re.findall(r'"((?:\\.|[^"\\\n])*)"',body)))
        code = re.sub(r'/\*.*?\*/|//[^\n]*|"(?:\\.|[^"\\])*"', ' ',body,flags=re.S)
        for addr in re.findall(r'\b(?:DAT_|PTR_\w*?_|s_\w*?_)([\da-fA-F]{8,16})\b',code):
            data_refs[va(addr)].add(a)
        for symbol in re.findall(r'\b(\w+)\s*\(',code.partition('{')[2]):
            dest = va(symbol) if symbol.startswith('FUN_') else names.get(symbol)
            if dest:
                link(a,dest,'ghidra_call')

    traces = {f:read(f) for f in ('emulation_v2.json','phase4_emulation.json')}
    em = traces['emulation_v2.json']
    for doc in traces.values():
        for key in ('function_results','function_traces'):
            for name,obj in doc.get(key,{}).items():
                if isinstance(obj,dict) and va(obj.get('address')):
                    node(va(obj['address']),name,'trace_start')
    for x in em.get('instance_callers_scan',[]):
        a,site = va(x.get('func_start')),va(x['call_va'])
        if a:
            node(a,source='scan')
            owners[site].add(a)
        if names.get('Requestor_Instance'):
            refs.append((site,None,'CALL',names['Requestor_Instance'],'instance_scan'))

    def owner(site):
        candidates = owners.get(site,set())
        return next(iter(candidates)) if len(candidates)==1 else None

    for site,alias,kind,b,source in refs:
        a = names.get(alias) or owner(site)
        ref = dict(site=site,caller=a,target=b,type=kind,source=source)
        for addr in {a,b} & nodes.keys():
            nodes[addr]['xrefs'].append(ref)
        if not a:
            unresolved.append(ref)
        elif 'CALL' in kind:
            link(a,b,source+'_xref',site)

    for source,key,field in [('all_decrypted_strings.json','all_strings','string'),
                             ('decrypted_routes.json','routes','route'),
                             ('xor_decrypted_routes.json','routes','route'),
                             ('simd_traced_routes.json','all_strings','string'),
                             ('simd_traced_routes.json','routes','route'),
                             ('phase4_emulation.json','string_refs','string')]:
        data = traces[source] if source in traces else read(source)
        for x in data if isinstance(data,list) else data.get(key,[]):
            if not isinstance(x,dict) or field not in x:
                unresolved.append(dict(source=source,record=x))
                continue
            sites = x.get('sites',[]) + [x.get('call_site')] + [z.get('instruction_va') for z in x.get('code_refs',[])]
            direct = va(x.get('func')) or names.get(x.get('func'))
            targets = {direct} if direct else {owner(va(s)) for s in sites} - {None}
            via = 'func' if direct else 'site'
            if not targets and va(x.get('va')):
                targets = data_refs.get(va(x['va']),set())
                via = 'data_va'
            if not targets:
                unresolved.append(dict(source=source,record=x))
            for a in targets:
                node(a,source=source)[field+'s'].append(dict(source=source,via=via,record=x))

    pattern = None
    for block in re.split(r'(?m)(?=^    0x|^  Pattern )',g.partition('--- Step 6:')[2]):
        if block.startswith('  Pattern '):
            pattern = block.split('"')[1]
            continue
        if not block.startswith('    0x'):
            continue
        full = re.search(r'Full string: "(.*)"',block)
        for name,site in re.findall(r'Referenced (?:by (\S+) at|from) (\w+)',block):
            a = names.get(name) or (va(name) if name.startswith('FUN_') else owner(va(site)))
            rec = dict(source='ghidra',va=va(block.split()[0]),site=va(site),pattern=pattern,
                       string=full[1] if full else None)
            if a:
                node(a,source='ghidra_string')['strings'].append(rec)
            else:
                unresolved.append(rec)

    trace_edges = []
    candidates = Counter()
    for source,doc in traces.items():
        groups = [(doc,None)]
        for key in ('function_results','function_traces'):
            groups.extend((v,k) for k,v in doc.get(key,{}).items() if isinstance(v,dict))
        seen = set()
        for group,parent in groups:
            for key in ('indirect_calls','vtable_calls','external_calls','external_calls_made','vmp_direct_calls','vmp_calls'):
                for x in group.get(key,[]):
                    if not isinstance(x,dict):
                        unresolved.append(dict(source=source,record=x))
                        continue
                    caller = x.get('caller_function') or x.get('caller') or parent
                    site = va(x.get('call_site') or x.get('call_va'))
                    a = names.get(caller) or va(caller) or owner(site)
                    b = next((va(x.get(k)) or names.get(x.get(k)) for k in ('target_va','target_address','target','callee','destination') if x.get(k)),None)
                    sig = (a,dump(x))
                    if parent and sig in seen:
                        continue
                    seen.add(sig)
                    item = dict(source=source,caller=a,target=b,event=x,category=key)
                    if a and b:
                        link(a,b,'trace:'+source,site)
                    elif key=='vtable_calls' and a and names.get(x.get('name')):
                        item['symbol_candidate'] = names[x['name']]
                        candidates[a,item['symbol_candidate']] += 1
                        item['reason'] = 'symbol only, emulator EIP is not a verified native target'
                    else:
                        unresolved.append(item)
                    trace_edges.append(item)
                    if a and isinstance(x.get('args'),dict) and x['args'].get('route'):
                        node(a)['routes'].append(dict(source=source,via='trace argument',record={'route':x['args']['route']}))

    candidate_edges = [dict(caller=a,target=b,count=count,basis='vtable symbol only')
                       for (a,b),count in sorted(candidates.items())]
    for event in trace_edges:
        if event['caller'] in nodes:
            nodes[event['caller']]['indirect'].append(event)
    for a,b in sorted(edges):
        nodes[a]['calls'].append(b)
        nodes[b]['callers'].append(a)
    for a,n in nodes.items():
        n['body'] = [k for k,d in [('ghidra',bodies),('r2',asm)] if a in d]
        evidence = defaultdict(list)
        for label,regex in MODULES.items():
            for kind,text in [('name',' '.join(n['aliases'])),('code',bodies.get(a,'')+' '+asm.get(a,'')),
                              ('strings',' '.join(str(x.get('record',x).get('string') or x.get('pattern','')) for x in n['strings'])),
                              ('routes',' '.join(x['record']['route'] for x in n['routes']))]:
                hits = sorted(set(re.findall(regex,text,re.I)))
                if hits:
                    evidence[label].append([kind,hits[:8]])
        if any(x['source']=='xor_decrypted_routes.json' for x in n['routes']):
            evidence['crypto/xor'].append(['xor dataset',['enc_va/key_va']])
        n['evidence'] = dict(evidence)
        scores = {k:sum(5 if t=='name' else 1 if t=='xor dataset' else min(4,len(h)+1) for t,h in v) for k,v in evidence.items()}
        best = max(scores,key=scores.get,default='unknown')
        score = scores.get(best,0)
        gap = score-max([v for k,v in scores.items() if k!=best] or [0])
        n['module'] = best if gap else 'unknown'
        n['confidence'] = 'high' if score>=5 and gap>=3 else 'medium' if score>=2 and gap>=2 else 'low' if gap else 'none'
    for a,n in nodes.items():
        if n['evidence'] or not n['sources']:
            continue
        votes = Counter(nodes[b]['module'] for b in set(n['calls']+n['callers'])
                        if nodes[b]['confidence'] in ('high','medium') and len(nodes[b]['callers'])<20)
        if len(votes)==1 and sum(votes.values())>=2:
            n.update(module=next(iter(votes)),confidence='low',neighbor_votes=dict(votes))

    out = args.out
    if out.exists() and any(out.iterdir()):
        parser.error('Choose an empty output directory')
    for folder in ('functions','modules'):
        (out/folder).mkdir(parents=True,exist_ok=True)
    def write(path,text):
        (out/path).write_text(text,encoding='utf-8')
    md = ['# Карта функций','', 'Уверенность эвристическая. unknown означает нехватку данных или равенство оценок. trace_start может быть началом фрагмента. Файлы .cpp служат указателями на псевдокод.','',
          '| Раздел | Функция | Уверенность | Источник тела |','|---|---|---|---|']
    for label in [*MODULES,'unknown']:
        lines = ['// Analysis index only. Ghidra pseudocode is not compilable C++.']
        for a,n in sorted(nodes.items()):
            if n['module']!=label or not n['sources']:
                continue
            path = 'functions/'+fun(a)+'.c'
            n['file'] = path
            meta = dict(address=a,**n)
            header = json.dumps(meta,ensure_ascii=False,indent=2,sort_keys=True)
            content = ''.join('// '+line+'\n' for line in header.split('\n'))+'\n'+bodies.get(a,'/* No Ghidra body in report. */')+'\n'
            if a in asm:
                content += '\n'+'\n'.join('// '+s for s in asm[a].splitlines())+'\n'
            write(path,content)
            lines.append(f'// {n["confidence"]} {a}\n#include "../{path}"')
            md.append(f'| {label} | [{fun(a)}]({path}) | {n["confidence"]} | {", ".join(n["body"]) or "только метаданные"} |')
        if len(lines)==1:
            md.append(f'| {label} | — | — | — |')
        write('modules/'+label.replace('/','_')+'.cpp','\n'.join(lines)+'\n')
    counts = dict(ghidra=len(bodies),r2=len(asm),files=sum('file' in n for n in nodes.values()),
                  bodies=len(bodies.keys()|asm.keys()),nodes=len(nodes),edges=len(edges),trace_events=len(trace_edges),
                  modules=Counter(n['module'] for n in nodes.values() if 'file' in n))
    summary = dict(counts=counts,input_sha256=hashes,missing=sorted(set(missing)),functions=nodes,
                   edges=[dict(caller=a,target=b,evidence=v) for (a,b),v in sorted(edges.items())],
                   candidate_edges=candidate_edges,trace_events=trace_edges,unresolved=unresolved)
    md.extend(['', '## Возможные вызовы по именам из таблицы виртуальных функций', '',
               'Адрес начала трассы может находиться внутри функции. Цель в DLL не подтверждена.', '',
               '| Начало трассы | Возможная цель | Наблюдений |','|---|---|---|'])
    for (a,b),count in sorted(candidates.items()):
        md.append(f'| {a} | {b} | {count} |')
    write('summary.json',json.dumps(summary,ensure_ascii=False,indent=2,sort_keys=True)+'\n')
    write('summary.md','\n'.join(md)+'\n')
    print(dump(counts))

if __name__=='__main__':
    main()
