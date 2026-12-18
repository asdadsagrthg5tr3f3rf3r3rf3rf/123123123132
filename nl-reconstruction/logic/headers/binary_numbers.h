#pragma once
#include "string_reader.h"
namespace recovered::binary_numbers {
using string_reader::Reader;
using string_reader::Result;
// Analytical result conventions. Successful reads commit to the caller's word.
// UNSURE: x86 calls keep the input object in ECX, pop 8 bytes and return AL.
// The format argument only affects diagnostics and is implicit in this model.
bool readByte(Reader&,uint8_t&);
bool readWord(Reader&,uint16_t&);
bool readDword(Reader&,uint32_t&);
bool readBsonDword(Reader&,uint32_t&);
bool readQword(Reader&,uint64_t&);
double halfMagnitude(uint16_t);
inline bool load(Reader& r, unsigned width, bool bson, uint64_t& out) {
    uint64_t temp = 0;
    for (unsigned i=0; i<width; ++i) {
        if (!r.next()) return false;
        unsigned index = r.reverse != bson ? width-1-i : i;
        temp |= uint64_t(r.current) << (8*index);
    }
    out = temp;
    return true;
}
inline int64_t signedValue(uint64_t bits, unsigned width) {
    unsigned shift = 64 - width*8;
    return int64_t(bits << shift) >> shift;
}
}
