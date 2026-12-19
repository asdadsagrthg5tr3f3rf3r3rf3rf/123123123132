"""Portable ctypes interface to the C++ lexer smoke-test bridge."""
from pathlib import Path
import ctypes as c
import os,struct
from collections import namedtuple
library=c.CDLL(os.environ.get('JSON_MODEL_LIB',str(Path(__file__).resolve().with_name('lexer.so'))))
library.makeLexer.argtypes=[c.c_char_p,c.c_size_t,c.c_uint]
library.makeLexer.restype=c.c_void_p
library.freeLexer.argtypes=[c.c_void_p]
library.freeLexer.restype=None
library.readLexeme.argtypes=[c.c_void_p,c.POINTER(c.c_uint32),c.c_char_p,c.c_char_p,c.c_char_p,c.c_size_t]
library.readLexeme.restype=c.c_uint
Event=namedtuple('Event','token cursor current replay total column lines error raw decoded numbers')
def scan(data,flags=0):
    size=len(data)+8
    raw=c.create_string_buffer(size);out=c.create_string_buffer(size)
    name=c.create_string_buffer(size*8)
    stats=(c.c_uint32*16)()
    obj=library.makeLexer(data,len(data),flags)
    try:
        for i in range(len(data)+2):
            token=library.readLexeme(obj,stats,raw,out,name,size)
            assert 0<token<=15
            yield Event(token,*stats[:7],raw.raw[:stats[7]],out.raw[:stats[8]],bytes(stats)[40:64]),name.raw[:stats[9]]
            if token>=14:return
        raise AssertionError('token stream did not terminate')
    finally:
        library.freeLexer(obj)

library.readJson.argtypes=[c.c_char_p,c.c_size_t,c.c_uint,c.POINTER(c.c_uint32),c.c_char_p,c.c_size_t,c.c_char_p,c.c_size_t]
library.readJson.restype=c.c_int
library.operateBits.argtypes=[c.POINTER(c.c_uint32)]+[c.c_uint32]*4
library.operateBits.restype=c.c_uint32
library.readHighPrecision.argtypes=[c.c_char_p,c.c_size_t,c.POINTER(c.c_uint64)]
library.readHighPrecision.restype=c.c_uint
library.checkAuxiliary.argtypes=[]
library.checkAuxiliary.restype=c.c_uint
Result=namedtuple('Result','code expected actual total line column diagnostic tree message')
def parse(data,strict=True,comments=False):
    stats=(c.c_uint32*9)()
    tree=c.create_string_buffer(12*len(data)+20)
    msg=c.create_string_buffer(8*len(data)+512)
    rc=library.readJson(data,len(data),int(strict)+2*int(comments),stats,tree,len(tree),msg,len(msg))
    if rc: raise RuntimeError(f'bridge error {rc}')
    return Result(*stats[:7],tree.raw[:stats[7]],msg.raw[:stats[8]])

def operate_bits(value,size,position,op,arg):
    new_size=size+[arg,1,-1][op]
    assert 0<=position<=size and (op!=2 or position<size) and value.bit_length()<=size
    n=max(1,(max(size,new_size)+31)//32)
    a=(c.c_uint32*n).from_buffer_copy(value.to_bytes(n*4,'little'))
    at=library.operateBits(a,size,position,op,arg)
    return at,int.from_bytes(bytes(a)[:((new_size+31)//32)*4],'little')

def high_precision(data):
    value=c.c_uint64()
    return library.readHighPrecision(data,len(data),c.byref(value)),value.value

library.inspectKeys.argtypes=[c.c_char_p,c.POINTER(c.c_uint32),c.c_uint,c.c_uint,c.POINTER(c.c_uint32)]
library.inspectKeys.restype=c.c_int
library.checkGrowth.argtypes=[]
library.checkGrowth.restype=c.c_int
def inspect_keys(keys,move=False):
    sizes=(c.c_uint32*len(keys))(*(len(k) for k in keys))
    out=(c.c_uint32*(7*len(keys)+5))()
    count=library.inspectKeys(b''.join(keys),sizes,len(keys),move,out)
    if count<1: raise RuntimeError(f'key ownership check failed {count}')
    return list(out[:2*len(keys)+count*5])

library.checkNumberText.argtypes=[]
library.checkNumberText.restype=c.c_int
