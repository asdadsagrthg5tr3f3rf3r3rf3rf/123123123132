#include "../../../../headers/exports.h"
#include "../../../../headers/globals.h"
#include "../../../../headers/binary_numbers.h"
#include "../../../../headers/json_lexer.h"
namespace recovered::ubjson_reader {
// UNSURE: analytical names, not original symbols. s represents pseudocode operations.

// FUN_4154bcd0 (orig @ 0x4154bcd0)
// Ghidra L17882–18209
// UNSURE: Лексер для числа восстановлен. Встроенный вариант использует локаль C и ограниченное представление ввода.
// Default scanner is the 0x41548ea0 reconstruction. A test visitor can override it.
string_reader::Result readUbjsonLength(string_reader::Reader&,uint32_t&);
template<class Visitor>
bool readHighPrecisionNumber(string_reader::Reader& r, Visitor& visitor) {
    uint32_t count = 0;
    if (readUbjsonLength(r,count) != string_reader::Result::ok) return false;
    size_t start = r.pos;
    // The original copies the bytes to a temporary. This view has the same extent.
    for (uint32_t i=0; i<count; ++i) if (!r.next()) return false;
    auto scanner = [&] {
        if constexpr (requires { visitor.lexer(r.input+start,count); })
            return visitor.lexer(r.input+start,count);
        else {
            auto bytes=reinterpret_cast<const char*>(r.input+start);
            return json_lexer::Lexer(std::string_view(bytes,count),false,true);
        }
    }();
    unsigned first = scanner.next();
    auto token = scanner.value();
    if (scanner.next() != 15) return visitor.error(0x73,r.attempts);
    switch (first) {
    case 5: return visitor.unsignedInteger(token.positive);
    case 6: return visitor.integer(token.negative);
    case 7: return visitor.real(token.real);
    default: return visitor.error(0x73,r.attempts);
    }
}

// FUN_4154cb70 (orig @ 0x4154cb70)
// Ghidra L10920–11389
// UNSURE: Биты float передаются адаптеру без преобразования. Вложенные контейнеры выполняет внешний обработчик.
string_reader::Result readUbjsonString(string_reader::Reader&,bool);
template<class Visitor>
bool dispatchUbjsonValue(string_reader::Reader& r, uint32_t tag, Visitor& visitor) {
    using namespace binary_numbers;
    uint64_t bits = 0;
    switch (tag) {
    case 'C':
        if (!r.next()) return false;
        if (r.current > 127) return visitor.error(0x71,r.attempts);
        return visitor.character(uint8_t(r.current));
    case 'H': return readHighPrecisionNumber(r,visitor);
    case 'F': case 'T': return visitor.boolean(tag == 'T');
    case 'Z': return visitor.nullValue();
    case 'S':
        if (readUbjsonString(r,true) != Result::ok) return false;
        return visitor.text(r.output,r.used);
    case '[': return visitor.array(r);  // 0x41548960
    case '{': return visitor.object(r); // 0x41548ae0
    case 'd': case 'D': {
        unsigned width = tag == 'd' ? 4 : 8;
        if (!load(r,width,false,bits)) return false;
        return visitor.realBits(bits,width);
    }
    case 'U':
        if (!r.next()) return false;
        return visitor.unsignedInteger(r.current);
    case 'i': case 'I': case 'l': case 'L': {
        unsigned width = tag == 'i' ? 1 : tag == 'I' ? 2 : tag == 'l' ? 4 : 8;
        if (!load(r,width,false,bits)) return false;
        return visitor.integer(signedValue(bits,width));
    }
    case 0xffffffffu: return visitor.error(0x6e,r.attempts);
    default: return visitor.error(0x70,r.attempts);
    }
}

// FUN_41550370 (orig @ 0x41550370)
// Ghidra L14287–14560
// UNSURE: Вместо исходного указателя и флага AL возвращён статус. Ошибка конца ввода до тега проходит через default.
string_reader::Result readUbjsonLength(string_reader::Reader& r, uint32_t& result) {
    using namespace binary_numbers;
    // This routine skips N. The separate string reader does not.
    do { if (!r.next()) return Result::wrongMarker; } while (r.current == 'N');
    unsigned tag = r.current;
    unsigned width = tag == 'I' ? 2 : tag == 'l' ? 4 : tag == 'L' ? 8 :
                     (tag == 'i' || tag == 'U') ? 1 : 0;
    if (!width) return Result::wrongMarker; // error 0x71
    uint64_t bits = 0;
    if (!load(r,width,false,bits)) return Result::truncated;
    // i and I sign-extend. L reads eight bytes but stores only the low DWORD.
    result = tag == 'U' ? uint32_t(bits) : uint32_t(signedValue(bits,width));
    return Result::ok;
}

// FUN_41551f60 (orig @ 0x41551f60)
// Ghidra L18912–19375
// UNSURE: Отрицательные длины не приводят к чтению байтов. Вместо динамической строки используется ограниченный буфер.
string_reader::Result readUbjsonString(string_reader::Reader& r, bool advance) {
    using namespace binary_numbers;
    if (advance) r.next();
    if (r.current == 0xffffffffu) return Result::truncated;
    unsigned tag = r.current;
    unsigned width = tag == 'I' ? 2 : tag == 'l' ? 4 : tag == 'L' ? 8 :
                     (tag == 'i' || tag == 'U') ? 1 : 0;
    if (!width) return Result::wrongMarker; // error 0x71
    uint64_t bits = 0;
    if (!load(r,width,false,bits)) return Result::truncated;
    int64_t count = tag == 'U' ? int64_t(bits) : signedValue(bits,width);
    // Signed sizes <= 0 reach the success branch at 0x4155271a.
    return count > 0 ? r.payload(uint64_t(count)) : Result::ok;
}

}

// VA -> name -> status
// 0x4154bcd0 -> readHighPrecisionNumber -> partial
// 0x4154cb70 -> dispatchUbjsonValue -> partial
// 0x41550370 -> readUbjsonLength -> partial
// 0x41551f60 -> readUbjsonString -> partial
