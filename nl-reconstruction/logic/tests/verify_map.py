"""Cross-check the published address map and selected x86 evidence. Standard library only."""
import collections
import hashlib
import json
from pathlib import Path
import re
import struct

ROOT=Path(__file__).resolve().parents[1]
def read(name): return (ROOT/name).read_text(encoding="utf-8")
def load(name): return json.loads(read(name))

def check_layout(index,modules,proof):
    layout=load('source_layout.json')
    paths=layout['files']
    actual=[f.relative_to(ROOT).as_posix() for f in (ROOT/'src').rglob('*.cpp')]
    assert len({p.casefold() for p in actual})==len(actual)==len(paths)
    assert set(actual)=={m['path'] for m in paths.values()} and set(paths)==set(modules)
    assert not list((ROOT/'src').glob('*.cpp'))
    assert {m['folder'] for m in paths.values()}==set(layout['folders'])
    assert layout['image_sha256']==proof['image_sha256']
    assert set(re.findall(r'^\s+(src/[\w./-]+\.cpp)$',read('CMakeLists.txt'),re.M))==set(actual)
    assert len([e for e in paths.values() if e['previous_path']])==40
    folder_map=read('FOLDER_MAP.md')
    guide=read('src/README.md')
    counts=collections.Counter(item['src'] for item in index.values())
    for name,m in paths.items():
        path=m['path']
        assert path==f"src/{m['folder']}/{name}"
        assert m['previous_path'] in (None,'src/'+name)
        assert f'[{path}]({path})' in folder_map
        assert f"[{name}]({m['folder']}/{name})" in guide
        assert m['address_count']==counts[path]
        assert m['assignment'] in ('высокая','средняя','низкая') and m['reason']
        assert all(r['src']==path and r['folder']==m['folder'] for r in modules[name])
        text=read(path)
        assert '// VA -> name -> status' in text
        assert not name.lower().startswith(('fun_','func_','0x'))
    for p in [*(ROOT/'src').rglob('*.cpp'),*(ROOT/'headers').glob('*.h'),*(ROOT/'tests').glob('*.cc')]:
        for inc in re.findall(r'^\s*#include "([^"]+)"',p.read_text(encoding='utf-8'),re.M):
            dest=(p.parent/inc).resolve()
            if not dest.is_file() and '/' not in inc:dest=(ROOT/'headers'/inc).resolve()
            assert dest.is_file() and ROOT in dest.parents,(p,inc)
    ida=layout['ida']
    assert set(ida['prefix_sha256'])==set(index)
    assert set(ida['start_conflicts'])=={k for k,item in index.items() if not item['ida_function_start']}
    assert ida['known_starts']==len(index)-len(ida['start_conflicts'])
    assert ida['matching_json_ranges']==len(proof['intervals'])
    assert ida['aliases']=={k:v['ida_alias'] for k,v in index.items() if v.get('ida_alias')}
    # Ignore code blocks with disassembly and markup examples.
    for p in [*ROOT.glob('*.md'),ROOT/'tests/README.md',ROOT/'src/README.md']:
        blob=re.sub(r'```.*?```','',p.read_text(encoding='utf-8'),flags=re.S)
        for link in re.findall(r'\]\(([^ )]+)\)',blob):
            if link.startswith(('https://','http://','#')):continue
            local,_,anchor=link.partition('#')
            dest=(p.parent/local).resolve()
            assert ROOT in dest.parents and dest.exists(),(p.name,link)
            if anchor.startswith('L') and anchor[1:].isdigit():
                assert 1<=int(anchor[1:])<=len(dest.read_text(encoding='utf-8').splitlines()),link
    return paths

def main():
    if not __debug__: raise RuntimeError("Run with assertions enabled")
    index=load("index.json")
    graph=load("graph.json")
    modules=load("module_map.json")
    proof=load("json_checks.json")
    incoming=collections.defaultdict(set)
    outgoing=collections.defaultdict(set)
    edges=set()
    sites=set()
    for entry in graph["edges"]:
        a,b=entry["caller"],entry["target"]
        assert (a,b) not in edges and entry["evidence"],(a,b)
        edges.add((a,b))
        incoming[b].add(a)
        outgoing[a].add(b)
        for evidence in entry["evidence"]:
            if evidence["kind"]=="x86_call":
                sites.add((a,b,evidence["site"]))
    paths=check_layout(index,modules,proof)
    sources={m:read(paths[m]["path"]) for m in modules}
    ida=load("source_layout.json")["ida"]
    listings={}
    lookup=read("README_reconstruction.md")
    bindings=read("module_map.md")
    for addr,item in index.items():
        name,status=item["name"],item["status"]
        filename=item["module"]+".cpp"
        assert item["src"]==paths[filename]["path"] and item["folder"]==paths[filename]["folder"]
        assert addr in sources[filename].splitlines()[item["line"]-1],(addr,filename)
        assert f'// {addr} -> {name} -> {status}' in sources[filename]
        assert f'| {addr} | {name} | [{filename}]({item["src"]}#L{item["line"]})' in lookup
        assert f'| {addr} | {name} | {item["confidence"]} |' in bindings
        binding=[r for r in modules[filename] if r["address"]==addr and r["name"]==name]
        assert len(binding)==1 and binding[0]["confidence"]==item["confidence"]
        reason=binding[0]["reason"]
        assert reason and reason.replace("|","&#124;") in bindings
        assert sorted(incoming[addr])==item["callers"] and sorted(outgoing[addr])==item["callees"]
        assert (ROOT/item["listing"]).is_file()
    parsed={}
    instructions=direct=0
    for addr,record in proof["intervals"].items():
        listing=index[addr]["listing"]
        if listing not in listings:
            text=read(listing)
            listings[listing]={}
            for line in text.splitlines():
                match=re.match(r"^([0-9a-f]{8}): ((?:[0-9a-f]{2} )*[0-9a-f]{2})\s+(.+)$",line)
                if match:
                    p,h,op=match.groups()
                    key=int(p,16)
                    assert key not in listings[listing]
                    listings[listing][key]=(bytes.fromhex(h),op)
        p=int(addr,16)
        raw=bytearray()
        boundaries=set()
        jumps=[]
        count=0
        for _ in range(record["instructions"]):
            h,op=listings[listing][p]
            boundaries.add(p)
            raw+=h
            if h[0]==0xe8 and len(h)==5:
                target=p+5+struct.unpack("<i",h[1:])[0]
                assert op.split()[0]=="call" and int(op.split()[1],16)==target
                assert (addr,hex(target),hex(p)) in sites
                count+=1
            if op.startswith("j") and op.split()[1].startswith("0x"):
                jumps.append(int(op.split()[1],16))
            p+=len(h)
        assert p==int(record["end_exclusive"],16)
        assert all(j in boundaries for j in jumps),addr
        assert len(raw)==record["bytes"] and hashlib.sha256(raw).hexdigest()==record["sha256"]
        assert count==record["direct_calls"]
        assert hashlib.sha256(raw).hexdigest()==ida["interval_sha256"][addr]
        if len(raw)>=ida["prefix_length"]:
            assert hashlib.sha256(raw[:ida["prefix_length"]]).hexdigest()==ida["prefix_sha256"][addr]
        assert record["name"]==index[addr]["name"]
        parsed[addr]=boundaries
        instructions+=len(boundaries)
        direct+=count
    for table in proof["jump_tables"]:
        targets=table["targets"]
        assert len(targets)==table["count"]
        assert all(int(x,16) in parsed[table["owner"]] for x in targets)
        raw=b"".join(struct.pack("<I",int(x,16)) for x in targets)
        assert hashlib.sha256(raw).hexdigest()==table["sha256"]
    print(json.dumps(dict(addresses=len(index),modules=len(modules),folders=len(set(m["folder"] for m in paths.values())),pairs=len(edges),
            intervals=len(parsed),instructions=instructions,direct_calls=direct,
            table_entries=sum(t["count"] for t in proof["jump_tables"])),indent=2))
if __name__=="__main__": main()
