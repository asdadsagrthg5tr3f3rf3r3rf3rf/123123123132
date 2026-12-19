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
    assert set(p.name for p in (ROOT/"src").glob("*.cpp"))==set(modules)
    sources={m:read("src/"+m) for m in modules}
    listings={}
    lookup=read("README_reconstruction.md")
    bindings=read("module_map.md")
    for addr,item in index.items():
        name,status=item["name"],item["status"]
        filename=item["module"]+".cpp"
        assert item["src"]=="src/"+filename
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
        parsed[addr]=boundaries
        instructions+=len(boundaries)
        direct+=count
    for table in proof["jump_tables"]:
        targets=table["targets"]
        assert len(targets)==table["count"]
        assert all(int(x,16) in parsed[table["owner"]] for x in targets)
        raw=b"".join(struct.pack("<I",int(x,16)) for x in targets)
        assert hashlib.sha256(raw).hexdigest()==table["sha256"]
    print(json.dumps(dict(addresses=len(index),modules=len(modules),pairs=len(edges),
            intervals=len(parsed),instructions=instructions,direct_calls=direct,
            table_entries=sum(t["count"] for t in proof["jump_tables"])),indent=2))
if __name__=="__main__": main()
