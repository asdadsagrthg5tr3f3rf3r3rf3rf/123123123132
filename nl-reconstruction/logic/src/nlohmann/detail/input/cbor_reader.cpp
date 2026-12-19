#include "../../../../headers/exports.h"
#include "../../../../headers/globals.h"
#include "../../../../headers/string_reader.h"

namespace recovered::cbor_reader {
// UNSURE: analytical names, not original symbols. s represents pseudocode operations.

// FUN_415438f0 (orig @ 0x415438f0)
// Ghidra L10061–10391
// UNSURE: Точка входа адаптирована. Ёмкость фиксирована. Выделение памяти и исключения не воспроизведены.
// See headers/string_reader.h for length, break and error handling.
string_reader::Result readByteString(string_reader::Reader& reader) {
    return reader.cbor(0x40);
}

// FUN_415492e0 (orig @ 0x415492e0)
// Ghidra L20069–20859
// UNSURE: Переходы по первому байту сверены с Ghidra. События представлены адаптером. Типы чисел и обработка ошибок восстановлены частично.
// Adapted visitor. Names describe branch effects, not original symbols.
enum class Kind { invalid, positive, negative, binary, text, array, map, tag,
                  boolean, nullValue, floating };
constexpr Kind classify(unsigned marker) {
    if (marker < 0xc0) {
        unsigned extra = marker & 31;
        if (extra > 27 && !(extra == 31 && marker >= 0x40)) return Kind::invalid;
        constexpr Kind major[] = {Kind::positive, Kind::negative, Kind::binary,
                                  Kind::text, Kind::array, Kind::map};
        return major[marker >> 5];
    }
    if ((marker >= 0xc6 && marker <= 0xd4) || (marker >= 0xd8 && marker <= 0xdb))
        return Kind::tag;
    if (marker == 0xf4 || marker == 0xf5) return Kind::boolean;
    if (marker == 0xf6) return Kind::nullValue;
    if (marker >= 0xf9 && marker <= 0xfb) return Kind::floating;
    return Kind::invalid;
}
template<class Visitor>
bool dispatchCborValue(Visitor& s, bool advance, unsigned tagMode) {
    const uint32_t marker = advance ? s.nextByte() : s.current;
    if (marker == 0xffffffffu) return s.eofError();
    const Kind kind = classify(marker);
    unsigned extra = marker & 31;
    uint64_t value = extra;
    switch (kind) {
    case Kind::positive:
    case Kind::negative:
    case Kind::array:
    case Kind::map:
        if (extra == 31) value = 0xffffffffu;
        else if (extra >= 24 && !s.readLength(1u << (extra - 24), value)) return false;
        if (kind == Kind::array) return s.array(uint32_t(value), tagMode);
        if (kind == Kind::map) return s.map(uint32_t(value), tagMode);
        // Keep the encoded magnitude. Negative CBOR represents -1 - value.
        return s.integer(kind == Kind::negative, value);
    case Kind::binary: return s.byteString();
    case Kind::text: return s.textString();
    case Kind::boolean: return s.boolean(marker == 0xf5);
    case Kind::nullValue: return s.nullValue();
    case Kind::floating: return s.floating(2u << (marker - 0xf9));
    case Kind::tag:
        if (tagMode == 0) return s.error(0x70);
        if (tagMode > 2) return false;
        if (marker >= 0xd8) {
            // UNSURE: decompiler shows no explicit check after reading tag bytes.
            if (!s.readLength(1u << (marker - 0xd8), value)) return false;
            if (tagMode == 2) return s.taggedBinary(value);
        }
        return dispatchCborValue(s, true, tagMode);
    default: return s.error(0x70);
    }
}

// FUN_4154e190 (orig @ 0x4154e190)
// Ghidra L21301–21657
// UNSURE: Точка входа адаптирована. Ёмкость фиксирована. Выделение памяти и исключения не воспроизведены.
// See headers/string_reader.h for length, break and error handling.
string_reader::Result readTextString(string_reader::Reader& reader) {
    return reader.cbor(0x60);
}

}

// VA -> name -> status
// 0x415438f0 -> readByteString -> partial
// 0x415492e0 -> dispatchCborValue -> partial
// 0x4154e190 -> readTextString -> partial
