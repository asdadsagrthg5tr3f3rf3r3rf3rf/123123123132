#include "../../../../headers/json_lexer.h"
#include <cerrno>
#include <cstdlib>

namespace recovered::json_lexer {

// Shared control flow observed at 0x415454d0 and 0x4158c8b0.
// The LF branch precedes the first jump table.
unsigned Lexer::decodeString() {
    using namespace json_machine;
    static constexpr VA32 controlErrors[] = {
        0x4217b17b, 0x4217b0e9, 0x4217aff9, 0x4217af2f, // U+0000..U+0003
        0x4217ae84, 0x4217adf2, 0x4217ad60, 0x4217acce, // U+0004..U+0007
        0x4217a536, 0x42177bd8, 0x42178b02, 0x4217aa46, // U+0008..U+000B
        0x42179002, 0x4217860d, 0x4217a919, 0x4217a840, // U+000C..U+000F
        0x4217b132, 0x4217b0a0, 0x4217afb0, 0x4217aee6, // U+0010..U+0013
        0x4217ae3b, 0x4217ada9, 0x4217ad17, 0x4217ac85, // U+0014..U+0017
        0x4217ac3c, 0x4217abf4, 0x4217aa8e, 0x4217a9fd, // U+0018..U+001B
        0x4217a9b5, 0x4217a969, 0x4217a8d1, 0x4217a7f8, // U+001C..U+001F
    };
    constexpr Range common{0x80,0xbf};
    // The following ranges include validation of overlong forms, UTF-16
    // surrogate encodings and values above U+10FFFF.
    constexpr Range e0[] = {{0xa0,0xbf},common}; // 0x4209e590
    constexpr Range ed[] = {{0x80,0x9f},common}; // 0x4209e570
    constexpr Range f0[] = {{0x90,0xbf},common,common}; // 0x4209e1c8
    constexpr Range f4[] = {{0x80,0x8f},common,common}; // 0x4209e338
    constexpr Range regular[] = {common,common,common}; // 0x4209e494
    auto writeScalar = [this](uint32_t cp) {
        if (cp < 0x80) { appendByte(uint8_t(cp)); return; }
        if (cp < 0x800) appendByte(uint8_t(0xc0 | (cp >> 6)));
        else {
            if (cp < 0x10000) appendByte(uint8_t(0xe0 | (cp >> 12)));
            else {
                appendByte(uint8_t(0xf0 | (cp >> 18)));
                appendByte(uint8_t(0x80 | ((cp >> 12) & 63)));
            }
            appendByte(uint8_t(0x80 | ((cp >> 6) & 63)));
        }
        appendByte(uint8_t(0x80 | (cp & 63)));
    };
    beginToken();
    for (;;) {
        unsigned c = get();
        if (c == eof) return fail(0x421791a3);
        if (c < 32) return fail(controlErrors[c]);
        if (c == '"') return String;
        if (c == '\\') {
            switch (get()) {
            case '"': case '/': case '\\': appendByte(uint8_t(current)); break;
            case 'b': appendByte(8); break;
            case 'f': appendByte(12); break;
            case 'n': appendByte(10); break;
            case 'r': appendByte(13); break;
            case 't': appendByte(9); break;
            case 'u': {
                int first = readHexQuad();
                if (first < 0) return fail(0x42177cf9);
                uint32_t cp = uint32_t(first);
                if (cp >= 0xd800 && cp <= 0xdbff) {
                    if (get() != '\\' || get() != 'u') return fail(0x4217a757);
                    int second = readHexQuad();
                    if (second < 0) return fail(0x42177cf9);
                    if (second < 0xdc00 || second > 0xdfff) return fail(0x4217a757);
                    cp = 0x10000 + ((cp - 0xd800) << 10) + uint32_t(second-0xdc00);
                } else if (cp >= 0xdc00 && cp <= 0xdfff) return fail(0x4217a7a3);
                writeScalar(cp);
                break;
            }
            default: return fail(0x42178d47);
            }
            continue;
        }
        if (c < 0x80) { appendByte(uint8_t(c)); continue; }
        if (c < 0xc2 || c > 0xf4) return fail(0x4217917d);
        const Range* ranges = c == 0xe0 ? e0 : c == 0xed ? ed :
                              c == 0xf0 ? f0 : c == 0xf4 ? f4 : regular;
        if (!acceptUtf8(ranges, c < 0xe0 ? 1 : c < 0xf0 ? 2 : 3)) return Error;
    }
}

// FUN_41543fd0 (orig @ 0x41543fd0)
// nl.bin · x86 0x41543fd0–0x41544183
// UNSURE: Формат управляющих байтов виден в образе. Выделение памяти и временные объекты адаптированы.
std::string Lexer::diagnosticToken() const {
    // The formatting template at 0x4217ab24 is "<U+%.4X>".
    constexpr char hex[] = "0123456789ABCDEF";
    std::string result;
    for (uint8_t c : raw) {
        if (c > 31) { result.push_back(char(c)); continue; }
        result += "<U+00";
        result.push_back(hex[c >> 4]);
        result.push_back(hex[c & 15]);
        result.push_back('>');
    }
    return result;
}

// FUN_415454d0 (orig @ 0x415454d0)
// nl.bin · x86 0x415454d0–0x41545e6b
// UNSURE: Операции декодирования проверены. Модель заменяет управление памятью стандартной строкой.
unsigned Lexer::readEmbeddedString() {
    // Primary table 0x41545e70, escape table 0x41546248.
    return decodeString();
}

// FUN_41547380 (orig @ 0x41547380)
// nl.bin · x86 0x41547380–0x4154755b
// UNSURE: Проверены потребление префикса и возврат первого байта. Исходная сигнатура условна.
bool Lexer::skipBom() {
    if (get() != 0xef) {
        unget();
        return true;
    }
    // A partial BOM fails at the first differing byte.
    return get() == 0xbb && get() == 0xbf;
}

// FUN_41547e80 (orig @ 0x41547e80)
// nl.bin · x86 0x41547e80–0x41547ef0
// UNSURE: Запись и завершающий ноль сохранены. Расширение буфера выполняет стандартная библиотека.
void Lexer::appendByte(uint8_t value) {
    // 0x41547e9c reads size, 0x41547e9f capacity, +0x2c holds SSO or a pointer.
    // The original maintains a trailing zero even for an embedded NUL.
    decoded.push_back(char(value));
}

// FUN_4154b2c0 (orig @ 0x4154b2c0)
// nl.bin · x86 0x4154b2c0–0x4154b476
// UNSURE: Проверены границы продолжений UTF-8. Массив диапазонов передан с явным размером.
bool Lexer::acceptUtf8(const Range* bounds, unsigned count) {
    // The lead byte has already been accepted. Keep the valid prefix on error.
    appendByte(uint8_t(current));
    for (unsigned i=0; i<count; ++i) {
        unsigned c = get();
        if (c < bounds[i].low || c > bounds[i].high) {
            fail(0x4217917d);
            return false;
        }
        appendByte(uint8_t(c));
    }
    return true;
}

// FUN_4154f590 (orig @ 0x4154f590)
// nl.bin · x86 0x4154f590–0x4155000b
// UNSURE: Лексические переходы проверены. Исходная CRT и локали, отличные от C, не воспроизведены.
unsigned Lexer::number() {
    // Called with '-' or the first digit in current.
    using namespace json_machine;
    beginToken();
    auto digit = [](uint32_t c) { return c >= '0' && c <= '9'; };
    auto consume = [&]() { appendByte(uint8_t(current)); get(); };
    bool negative = current == '-';
    bool floating = false;
    if (negative) {
        consume();
        if (!digit(current)) return fail(0x4217b93e);
    }
    // Leading zero completes the integer part. The following digit, if present,
    // is a separate token and can be rejected by the strict document reader.
    if (current == '0') consume();
    else while (digit(current)) consume();
    if (current == '.') {
        floating = true;
        appendByte(uint8_t(decimalPoint));
        get();
        if (!digit(current)) return fail(0x4217b915);
        do { consume(); } while (digit(current));
    }
    if (current == 'e' || current == 'E') {
        floating = true;
        consume();
        if (current == '-' || current == '+') {
            consume();
            if (!digit(current)) return fail(0x42178a86);
        } else if (!digit(current)) return fail(0x421778cc);
        do { consume(); } while (digit(current));
    }
    unget();
    // The original selects integer conversion by sign, falling back on errno.
    // UNSURE: source-level names of the CRT entry points. Tests use the C locale.
    const char* text = decoded.c_str();
    char* end = nullptr;
    errno = 0;
    if (!floating && !negative) {
        auto n = std::strtoull(text,&end,10); // 0x4202ca0a
        if (!errno) { numbers.positive = n; return Unsigned; }
    } else if (!floating) {
        auto n = std::strtoll(text,&end,10); // 0x4202c978
        if (!errno) { numbers.negative = n; return Signed; }
    }
    numbers.real = std::strtod(text,&end); // 0x42033f4d
    return Real;
}

// FUN_41550940 (orig @ 0x41550940)
// nl.bin · x86 0x41550940–0x415509f7
// UNSURE: Подтверждены четыре пробельных байта. Исключения аллокатора не моделируются.
void Lexer::skipWhitespace() {
    // Table at 0x415509fc. get() accounts for LF and leaves the next byte current.
    do { get(); }
    while (current == 9 || current == 10 || current == 13 || current == 32);
}

// FUN_41551840 (orig @ 0x41551840)
// nl.bin · x86 0x41551840–0x41551967
// UNSURE: Проверены четырёхзначное чтение и остановка при ошибке. Тип возврата выбран по использованию.
int Lexer::readHexQuad() {
    // Four DWORD shifts at 0x4209e5d0.
    int result = 0;
    for (unsigned shift : {12u,8u,4u,0u}) {
        unsigned c = get(), nibble;
        if (c >= '0' && c <= '9') nibble = c-'0';
        else if (c >= 'A' && c <= 'F') nibble = c-'A'+10;
        else if (c >= 'a' && c <= 'f') nibble = c-'a'+10;
        else return -1;
        result |= int(nibble << shift);
    }
    return result;
}

// FUN_415528c0 (orig @ 0x415528c0)
// nl.bin · x86 0x415528c0–0x415529c8
// UNSURE: Сравнение с шаблоном восстановлено для литералов true, false и null.
unsigned Lexer::literal(const char* expected, unsigned length, unsigned token) {
    // First character selected this handler. Only the suffix is compared.
    for (unsigned i=1; i<length; ++i)
        if (uint8_t(get()) != uint8_t(expected[i])) return fail(0x42178c58);
    return token;
}

// FUN_41552c10 (orig @ 0x41552c10)
// nl.bin · x86 0x41552c10–0x41552ef5
// UNSURE: Условие разрешения комментариев находится у вызывающей функции.
bool Lexer::skipComment() {
    // Caller consumed the first slash.
    switch (get()) {
    case '/':
        do { get(); } while (current != eof && current && current != '\n' && current != '\r');
        return true;
    case '*':
        for (;;) {
            switch (get()) {
            case '*':
                if (get() == '/') return true;
                unget();
                break;
            case 0:
            case eof:
                fail(0x4217b8bf); // missing closing delimiter
                return false;
            default: break;
            }
        }
    default:
        fail(0x4217b8e5); // invalid second byte
        return false;
    }
}

// FUN_4158c8b0 (orig @ 0x4158c8b0)
// nl.bin · x86 0x4158c8b0–0x4158d24b
// UNSURE: Операции декодирования проверены. Модель заменяет управление памятью стандартной строкой.
unsigned Lexer::readDocumentString() {
    // Primary table 0x4158d250, escape table 0x4158d628.
    return decodeString();
}

}

// VA -> name -> status
// 0x41543fd0 -> diagnosticToken -> partial
// 0x415454d0 -> readEmbeddedString -> restored
// 0x41547380 -> skipBom -> restored
// 0x41547e80 -> appendByte -> partial
// 0x4154b2c0 -> acceptUtf8 -> restored
// 0x4154f590 -> number -> partial
// 0x41550940 -> skipWhitespace -> restored
// 0x41551840 -> readHexQuad -> restored
// 0x415528c0 -> literal -> restored
// 0x41552c10 -> skipComment -> restored
// 0x4158c8b0 -> readDocumentString -> restored
