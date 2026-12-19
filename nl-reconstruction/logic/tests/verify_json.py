"""Reproducible, offline tests of the JSON reconstruction. Python >= 3.9, C++20."""
import ctypes
import json
import locale
import math
import os
from pathlib import Path
import random
import struct
import subprocess
import sys
import tempfile

HERE=Path(__file__).resolve().parent
PROJECT=HERE.parent
U32=lambda n: struct.pack('<I',n)

def build(tmp):
    library=Path(tmp)/'model.so'
    paths=json.loads((PROJECT/'source_layout.json').read_text(encoding='utf-8'))['files']
    sources=[PROJECT/paths[name+'.cpp']['path'] for name in
             ('json_lexer','json_document','json_storage','json_array_growth',
              'json_diagnostics','json_callbacks','json_iterators','json_events')]
    command=[os.environ.get('CXX','c++'),'-std=c++20','-Wall','-Wextra','-Werror',
             '-pedantic','-O2','-fPIC','-shared','-I',str(PROJECT/'headers'),
             *map(str,sources),str(HERE/'reader_bridge.cc'),'-o',str(library)]
    subprocess.run(command,check=True)
    os.environ['JSON_MODEL_LIB']=str(library)

def vectors(name):
    for line in (HERE/(name+'_vectors.jsonl')).read_text().splitlines():
        yield json.loads(line)

def pack(event):
    return [v.hex() if isinstance(v,bytes) else v for v in event]

def check_vectors(lib):
    lexical=events=documents=trees=0
    for hex_text,flags,expected in vectors('lex'):
        seq=list(lib.scan(bytes.fromhex(hex_text),flags))
        assert [pack(event) for event,label in seq]==expected,(hex_text,flags)
        for event,label in seq:
            formatted=b''.join(b'<U+%04X>'%b if b<32 else bytes([b]) for b in event.raw)
            assert label==formatted
        lexical+=1
        events+=len(seq)
    for hex_text,comments,expected in vectors('document'):
        actual=lib.parse(bytes.fromhex(hex_text),False,comments)
        assert pack(actual[:8])==expected,(hex_text,comments,actual)
        documents+=1
    strict=0
    for hex_text,comments,expected in vectors('strict'):
        actual=lib.parse(bytes.fromhex(hex_text),True,comments)
        assert pack(actual)==expected,(hex_text,comments,actual)
        strict+=1
    for codes,expected in vectors('tree'):
        keys=[bytes.fromhex(k) for k in codes]
        for move in (False,True):
            assert lib.inspect_keys(keys,move)==expected,(codes,move)
            trees+=1
    return dict(lex_inputs=lexical,lex_events=events,document_inputs=documents,strict_inputs=strict,tree_inputs=trees)

# Independent typed reference. parse_int preserves the sign of integer -0.
def prefixed(s):
    data=s.encode()
    return U32(len(data))+data

def encode(v):
    if v is None: return b'\x00'
    if isinstance(v,dict):
        return b'\x01'+U32(len(v))+b''.join(prefixed(k)+encode(v[k]) for k in sorted(v))
    if isinstance(v,list): return b'\x02'+U32(len(v))+b''.join(map(encode,v))
    if isinstance(v,str): return b'\x03'+prefixed(v)
    if type(v) is bool: return bytes([4,v])
    if isinstance(v,tuple):
        original=v[0]
        n=int(original)
        if original.startswith('-') and -(1<<63)<=n: return b'\x05'+struct.pack('<q',n)
        if 0<=n<1<<64: return b'\x06'+struct.pack('<Q',n)
        v=float(original)
    if type(v) is float and math.isfinite(v): return b'\x07'+struct.pack('<d',v)
    raise ValueError(v)

def reference(data):
    return encode(json.loads(data.decode('utf-8-sig'),parse_int=lambda s:(s,)))

def check_valid(lib):
    rng=random.Random(92173)
    def value(depth):
        if depth and rng.random()<0.5:
            if rng.randrange(2): return [value(depth-1) for _ in range(rng.randrange(6))]
            return {rng.choice(('', 'Ä', 'a', '💡', 'x\0y', 'z'*18))+str(i):value(depth-1)
                    for i in range(rng.randrange(6))}
        return rng.choice([None,True,False,rng.randint(-(1<<67),1<<67),-0.0,
                           rng.uniform(-1e210,1e210),rng.random(),
                           ''.join(rng.choices('a\n\b\0 \t\rßΩ🕊"/\\字',k=rng.randrange(50)))])
    samples=[b'null',b'{}',b'[]',b'true',b'false',b'-0',b'0',b'-0.0',b'-1.0e-500',
             b'1.7976931348623157e308',b'5e-324',b'1e-500',b'  [ 0,1,2 ]\r\n',
             b'{"a":1,"a":2}',b'{"k":{"x":2},"k":[[],1],"l":0}',
             b'{"a":1,"\\u0061":2,"":0}',b'{"\\u0000":1,"\\u0000x":null}',
             b'\xef\xbb\xbf\n{"bom":true}',b'"\\/\\\\\\b\\r\\t\\n\\f\\""',
             b'[18446744073709551615,18446744073709551616,-9223372036854775808,-9223372036854775809]']
    samples.extend(str(n+delta).encode() for power in (7,8,15,16,31,32,52,53,63,64,100,255)
                   for n in (1<<power,-(1<<power)) for delta in range(-4,5))
    samples.extend(json.dumps(value(6),ensure_ascii=bool(i%2),indent=i%4 if i%3 else None,
                              separators=(',',':')).encode() for i in range(3000))
    for data in samples:
        doc=lib.parse(data)
        assert not doc.code and doc.actual==15 and doc.total==len(data)+1,(data[:200],doc[:7])
        assert doc.tree==reference(data),(data[:200],doc.tree[:80])
    return len(samples)

def check_errors(lib):
    # code, expected, actual token, logical bytes, one-based line and column.
    samples={
        b'':(101,16,15,1,1,1),
        b'1.\n':(101,0,14,3,2,0),
        b'{"a",1}':(101,12,13,5,1,5),
        b'[1,]':(101,16,10,4,1,4),
        b'{"a":0,}':(101,4,11,8,1,8),
        b'\n[\n1,\n*]':(101,0,14,7,4,1),
        b'1e550':(406,7,7,5,1,5),
        b'[]3':(101,15,5,3,1,3),
        b'01':(101,15,5,2,1,2),
        b'\xef\xbb':(101,0,14,3,1,3),
        b'{"a":1]':(101,11,10,7,1,7),
    }
    for data,expected in samples.items():
        doc=lib.parse(data)
        assert doc[:6]==expected and doc.tree==b'\x09',(data,doc)
        assert doc.message.startswith(b'[json.exception.')
    assert lib.parse(b'{"a",1}').message==(
        b"[json.exception.parse_error.101] parse error at line 1, column 5: "
        b"syntax error while parsing object separator - unexpected ','; expected ':'")
    assert lib.parse(b'1e550').message==b"[json.exception.out_of_range.406] number overflow parsing '1e550'"
    assert b'<U+000A>' in lib.parse(b'1.\n').message
    assert lib.parse(b'1.\n').diagnostic==0x4217b915
    assert lib.parse(b'1\0ignored').tree==reference(b'1')
    assert lib.parse(b'1\0ignored').total==2
    assert lib.parse(b'true 0',False).tree==reference(b'true')
    assert lib.parse(b'true 0').code==101
    assert lib.parse(b' /*x*/ //y\n [1,/*z*/false]',True,True).tree==reference(b'[1,false]')
    assert lib.parse(b'/*x*/null').code==101
    assert lib.parse(b'/*',True,True).diagnostic==0x4217b8bf
    bad=[b'+1',b'-',b'00',b'.0',b'1.',b'1E',b'1e+',b'NaN',b'Infinity',b'falsee',
         b'null,',b'{\'q\':1}',b'[,]',b'{1:2}',b'{"a":1,}',b'\xff',b'"\\v"',b'"\\u00z0"',
         b'"\xc0\x80"',b'"\xed\xa0\x80"',b'"\xf4\x90\x80\x80"',b'"\xe1\x80"',
         b'"\\uD800\\uD800"',b'"\\uDC00\\uDC00"',b'"\\uD800x"']
    bad += [b'"'+bytes([c])+b'"' for c in range(32)]
    bad += [b'"\\u%04x"'%i for i in range(0xd800,0xe000)]
    for data in bad:
        doc=lib.parse(data)
        assert doc.code==101 and doc.message and doc.tree==b'\x09',(data,doc)
    return len(bad)+len(samples)

def check_unicode(lib):
    total=0
    for block in range(0,0x110000,1024):
        chars=''.join(chr(c) for c in range(block,block+1024) if not 0xd800<=c<=0xdfff)
        if not chars: continue
        for escaped in (False,True):
            text=json.dumps(chars,ensure_ascii=escaped).encode()
            doc=lib.parse(text)
            assert not doc.code and doc.tree==encode(chars),(block,escaped,doc[:7])
        total+=len(chars)
    return total

def check_bits(lib):
    rng=random.Random(497)
    passes=0
    for n in (*range(70),95,96,97,127,128,129,255,256,257,511,512,513,1023,1024,1025):
        for value in (0,(1<<n)-1,rng.getrandbits(n)):
            for at in sorted({i for i in (0,1,30,31,32,33,63,64,n//2,n-1,n) if 0<=i<=n}):
                for width in (0,1,2,31,32,33,65):
                    # openGap preserves existing bits in the gap until its caller writes them.
                    expected=(value&((1<<(at+width))-1))|((value>>at)<<(at+width))
                    assert lib.operate_bits(value,n,at,0,width)==(at,expected)
                    passes+=1
                if at<n:
                    expected=(value&((1<<at)-1))|((value>>(at+1))<<at)
                    assert lib.operate_bits(value,n,at,2,0)==(at,expected)
                    passes+=1
            for b in (0,1):
                assert lib.operate_bits(value,n,n,1,b)==(n,value|(b<<n))
                passes+=1
    return passes

def check_depth(lib):
    depths=(1,2,30,31,32,33,63,64,65,127,128,129,511,512,513,1024,4096,8192)
    for n in depths:
        for left,right,prefix in [(b'[',b']',b'\x02'+U32(1)),(b'{"":',b'}',b'\x01'+U32(1)+U32(0))]:
            data=left*n+b'false'+right*n
            doc=lib.parse(data)
            assert not doc.code and doc.tree==prefix*n+b'\x04\x00'
            assert lib.parse(data[:-1]).code==101
    return max(depths)

def check_ubjson(lib):
    # The helper starts immediately after the high-precision marker H.
    good=[b'0',b'-0',b'-1',b'-3.25',b'2.0E-13',b'18446744073709551615',
          b'18446744073709551616',b'-9223372036854775808',b'-9223372036854775809',b' 6\n']
    for data in good:
        expected=reference(data)
        for marker in (b'U'+bytes([len(data)]),b'NI'+len(data).to_bytes(2,'big')):
            tag,bits=lib.high_precision(marker+data)
            assert bytes([tag])+bits.to_bytes(8,'little')==expected,(data,tag,bits)
    bad=[b'',b'1 2',b'+1',b'-',b'00',b'null',b'[]',b'false',b'"1"',b'1E+',b'/*c*/1']
    for data in bad:
        assert lib.high_precision(b'U'+bytes([len(data)])+data)[0]==0x73,data
    assert lib.high_precision(b'U\x02x')[0]==0
    return len(good)*2+len(bad)+1

def check_decimals(lib):
    rng=random.Random(434513)
    cases=[0,1,100,101,406,0xffffffff,0x80000000,0x7fffffff]
    cases.extend(10**p+offset for p in range(1,10) for offset in range(-2,3))
    cases.extend(rng.getrandbits(32) for i in range(4096))
    function=lib.library.numberText
    function.argtypes=[ctypes.c_uint32,ctypes.c_uint32,ctypes.c_char_p]
    function.restype=None
    out=ctypes.create_string_buffer(24)
    for n in cases:
        for signed in (0,1):
            function(n,signed,out)
            text=str(n-2**32 if signed and n>=2**31 else n).encode()
            assert out.value==text,(n,signed,out.value)
    return 2*len(cases)

def check_filters(lib):
    values=0
    events=0
    for data,drop,comments,strict,expected,log in vectors('filter'):
        result,seen,n=lib.filtered(bytes.fromhex(data),drop,comments,strict)
        assert [*result[:7],result.tree.hex(),result.message.hex()]==expected,(data,drop)
        assert [list(e) for e in seen]==log and len(log)==n,(data,drop)
        events+=n
        values+=1
    # A rejected scalar may leave an explicit discarded value. A rejected
    # nested object triggers a search through its parent in key order.
    case,log,_=lib.filtered(b'{"x":1}',[2])
    assert case.tree==b'\x01'+U32(1)+U32(1)+b'x\x09'
    assert [s[1] for s in log]==[0,4,5,1]
    case,_,_=lib.filtered(b'{"x":{}}',[3])
    assert case.tree==b'\x01'+U32(0)
    case,_,_=lib.filtered(b'{"x":1,"x":2}',[3])
    assert case.tree==reference(b'{"x":1}')
    case,_,_=lib.filtered(b'{"x":1,"x":2}',[4])
    assert case.tree==b'\x01'+U32(1)+U32(1)+b'x\x09'
    case,_,_=lib.filtered(b'[1,2]',[3])
    assert case.code==0 and case.tree==b'\x00'
    case,_,_=lib.filtered(b'[1,]',[0])
    assert case.code==101 and case.tree==b'\x09'
    # No callback selects the ordinary reader. An accept-all predicate
    # must preserve the observable result, including the first error.
    parity=0
    for data,_,_ in vectors('strict'):
        d=bytes.fromhex(data)
        for comments in (False,True):
            ordinary=lib.parse(d,True,comments)
            result,_,_=lib.filtered(d,[],comments,True,trace=False)
            assert result==ordinary
            result,log,n=lib.filtered(d,[],comments,True,trace=False,no_filter=True)
            assert result==ordinary and not log and n==0
            parity+=1
    depth=8192
    data=b'['*depth+b'0'+b']'*depth
    accepted,_,n=lib.filtered(data,trace=False)
    assert accepted==lib.parse(data) and n==2*depth+1
    dropped,_,n=lib.filtered(data,[0],trace=False)
    assert dropped.code==0
    assert dropped.tree==b'\x00' and n==depth+1
    return dict(filtered_vectors=values,filtered_events=events,
                filtered_parity=parity,filtered_depth=depth)

def check_deletion(lib):
    total=0
    for keys,drops,successors,links in vectors('deletion'):
        actual,tree=lib.removal(keys,drops)
        assert actual==successors and [list(row) for row in tree]==links
        total+=1
    # Independent black-height, ordering and successor checks on new inputs.
    rng=random.Random(13748)
    rounds=500
    for _ in range(rounds):
        keys=rng.sample(range(1<<24),rng.randrange(1,151))
        drops=rng.sample(keys,rng.randrange(len(keys)+1))
        actual,tree=lib.removal(keys,drops)
        ids={k:j for j,k in enumerate(keys,1)}
        for key,nxt in zip(drops,actual):
            del ids[key]
            following=min((k for k in ids if k>key),default=None)
            assert nxt==ids.get(following,0)
        first,root,last,black=tree[0]
        assert black and tree[root][3]
        assert first==ids.get(min(ids,default=None),0)
        assert last==ids.get(max(ids,default=None),0)
        visited=set()
        def visit(at,parent,lo,hi):
            if at==0: return 1
            assert at not in visited
            visited.add(at)
            l,p,r,b=tree[at]
            key=keys[at-1]
            assert p==parent and lo<key<hi
            if not b: assert tree[l][3] and tree[r][3]
            height=visit(l,at,lo,key)
            assert visit(r,at,key,hi)==height
            return height+b
        visit(root,0,-1,1<<24)
        assert visited==set(ids.values())
    return dict(deletion_vectors=total,deletion_invariants=rounds)

def main():
    if not __debug__: raise RuntimeError('Assertions must be enabled')
    if sys.byteorder!='little': raise RuntimeError('The binary lexer vectors use little-endian numeric slots')
    locale.setlocale(locale.LC_NUMERIC,'C')
    with tempfile.TemporaryDirectory() as working:
        build(working)
        import lexlib as lib
        assert lib.library.checkAuxiliary()==0
        assert lib.library.checkGrowth()==0
        assert lib.library.checkNumberText()==0
        counts=check_vectors(lib)
        counts.update(check_filters(lib))
        counts.update(check_deletion(lib))
        counts.update(decimal_conversions=check_decimals(lib),valid_documents=check_valid(lib),invalid_documents=check_errors(lib),
                      unicode_scalars_both_encodings=check_unicode(lib),bit_operations=check_bits(lib),
                      maximum_depth=check_depth(lib),ubjson_numbers=check_ubjson(lib))
        print(json.dumps(counts,sort_keys=True,indent=2))
if __name__=='__main__': main()
