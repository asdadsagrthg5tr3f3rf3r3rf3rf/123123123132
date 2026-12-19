#include "../../../../headers/exports.h"
#include "../../../../headers/globals.h"
#include "../../../../headers/binary_numbers.h"
#include "../../../../headers/string_reader.h"

namespace recovered::binary_json {
// UNSURE: analytical names, not original symbols. s represents pseudocode operations.

// FUN_415432e0 (orig @ 0x415432e0)
// nl.bin · x86 0x415432e0–0x415435d6
// UNSURE: Упрощена разметка объекта. При EOF обработчик ошибок может бросить исключение.
string_reader::Result readBsonBinary(string_reader::Reader& r, int32_t count,
                                     uint8_t& subtype) {
    using string_reader::Result;
    if (count < 0) return Result::wrongMarker; // error 0x70
    // 0x41543513 zeroes EAX and rejoins the subtype store on EOF.
    subtype = r.next() ? uint8_t(r.current) : uint8_t(0);
    return r.payload(uint32_t(count));
}

// FUN_41546e50 (orig @ 0x41546e50)
// Ghidra L7979–8220
// UNSURE: MessagePack предполагается по fixstr и str8/16/32. Общая модель чтения приведена в headers/string_reader.h.
string_reader::Result readPackedString(string_reader::Reader& r) {
    using string_reader::Result;
    if (!r.next()) return Result::truncated;
    unsigned tag = r.current;
    if (tag - 0xa0u < 32u) return r.payload(tag - 0xa0);
    if (tag < 0xd9 || tag > 0xdb) return Result::wrongMarker; // error 0x71
    uint64_t length;
    if (!r.readLength(1u << (tag - 0xd9), length)) return Result::truncated;
    return r.payload(length);
}

// FUN_415476f0 (orig @ 0x415476f0)
// Ghidra L16377–16737
// UNSURE: Для массивов и вложенных документов оставлены адаптеры. Ветвь bool трактует EOF как ненулевое значение.
string_reader::Result readBsonString(string_reader::Reader&,int32_t);
// Adapted visitor for JSON events. The caller has consumed type and key.
template<class Visitor>
bool dispatchBsonRecord(string_reader::Reader& r, unsigned type,
                        uint32_t typeOffset, Visitor& visitor) {
    using namespace binary_numbers;
    uint64_t bits = 0;
    uint32_t word = 0;
    switch (type) {
    case 1:
        if (!load(r,8,true,bits)) return false;
        return visitor.realBits(bits,8);
    case 2:
        if (!readBsonDword(r,word)) return false;
        if (readBsonString(r,int32_t(word)) != Result::ok) return false;
        return visitor.text(r.output,r.used);
    case 3: return visitor.document(r); // 0x41550010
    case 4:
        // The size read at 0x41544190 is not explicitly tested here.
        readBsonDword(r,word);
        return visitor.beginArray() && visitor.elements(r,true) && visitor.endArray();
    case 5: {
        uint8_t subtype = 0;
        if (!readBsonDword(r,word)) return false;
        if (readBsonBinary(r,int32_t(word),subtype) != Result::ok) return false;
        return visitor.binary(r.output,r.used,subtype);
    }
    case 8:
        r.next(); // 0x415476f0 compares current with zero even at EOF.
        return visitor.boolean(r.current != 0);
    case 10: return visitor.nullValue();
    case 16:
        if (!readBsonDword(r,word)) return false;
        return visitor.integer(int32_t(word));
    case 18:
        if (!load(r,8,true,bits)) return false;
        return visitor.integer(int64_t(bits));
    default: return visitor.error(0x72,typeOffset);
    }
}

// FUN_41548100 (orig @ 0x41548100)
// nl.bin · x86 0x41548100–0x415483f6
// UNSURE: Аллокатор и исключения заменены ограниченным буфером и статусом.
string_reader::Result readBsonString(string_reader::Reader& r, int32_t count) {
    using string_reader::Result;
    if (count <= 0) return Result::wrongMarker; // error 0x70
    Result result = r.payload(uint32_t(count)-1);
    if (result != Result::ok) return result;
    // 0x41548205 compares the final byte with EOF only, without testing for NUL.
    return r.next() ? Result::ok : Result::truncated;
}

}

// VA -> name -> status
// 0x415432e0 -> readBsonBinary -> partial
// 0x41546e50 -> readPackedString -> partial
// 0x415476f0 -> dispatchBsonRecord -> partial
// 0x41548100 -> readBsonString -> partial
