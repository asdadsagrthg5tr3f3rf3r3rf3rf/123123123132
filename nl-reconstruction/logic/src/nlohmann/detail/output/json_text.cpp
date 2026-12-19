#include "../../../../headers/exports.h"
#include "../../../../headers/globals.h"

namespace recovered::json_text {
// UNSURE: analytical names, not original symbols. s represents pseudocode operations.

// FUN_41434170 (orig @ 0x41434170)
// Ghidra L19636–19943
// UNSURE: Реализованы режимы 0, 1 и 2. Исключения и запись байтов используют адаптированный интерфейс.
// Adapted interface. write receives a temporary byte range, without quotes.
// errorMode: 0 reject, 1 replace, 2 ignore. The original error code is 316.
// UNSURE: the exception class and stream ownership are not reproduced.
struct Utf8Error { size_t index; uint8_t byte; bool incomplete; };
template<class Writer>
void escapeUtf8(const uint8_t* input, size_t count, bool asciiOnly,
                unsigned errorMode, Writer write) {
    if (errorMode > 2) throw "unsupported error mode";
    static constexpr uint8_t classes[256] = { // VA 0x42075bbc
        0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
        0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
        0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
        0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
        0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
        0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
        0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
        0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
        1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1,
        9, 9, 9, 9, 9, 9, 9, 9, 9, 9, 9, 9, 9, 9, 9, 9,
        7, 7, 7, 7, 7, 7, 7, 7, 7, 7, 7, 7, 7, 7, 7, 7,
        7, 7, 7, 7, 7, 7, 7, 7, 7, 7, 7, 7, 7, 7, 7, 7,
        8, 8, 2, 2, 2, 2, 2, 2, 2, 2, 2, 2, 2, 2, 2, 2,
        2, 2, 2, 2, 2, 2, 2, 2, 2, 2, 2, 2, 2, 2, 2, 2,
        10, 3, 3, 3, 3, 3, 3, 3, 3, 3, 3, 3, 3, 4, 3, 3,
        11, 6, 6, 6, 5, 8, 8, 8, 8, 8, 8, 8, 8, 8, 8, 8,
    };
    static constexpr uint8_t next[9][16] = { // VA 0x42075cbc
        {0, 1, 2, 3, 5, 8, 7, 1, 1, 1, 4, 6, 1, 1, 1, 1},
        {1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1},
        {1, 0, 1, 1, 1, 1, 1, 0, 1, 0, 1, 1, 1, 1, 1, 1},
        {1, 2, 1, 1, 1, 1, 1, 2, 1, 2, 1, 1, 1, 1, 1, 1},
        {1, 1, 1, 1, 1, 1, 1, 2, 1, 1, 1, 1, 1, 1, 1, 1},
        {1, 2, 1, 1, 1, 1, 1, 1, 1, 2, 1, 1, 1, 1, 1, 1},
        {1, 1, 1, 1, 1, 1, 1, 3, 1, 3, 1, 1, 1, 1, 1, 1},
        {1, 3, 1, 1, 1, 1, 1, 3, 1, 3, 1, 1, 1, 1, 1, 1},
        {1, 3, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1},
    };
    char buffer[512];
    size_t used = 0, committed = 0;
    uint32_t cp = 0;
    uint8_t state = 0;
    auto hexEscape = [&](uint32_t value) {
        buffer[used++] = '\\';
        buffer[used++] = 'u';
        for (int shift = 12; shift >= 0; shift -= 4)
            buffer[used++] = "0123456789abcdef"[(value >> shift) & 15];
    };
    auto replacement = [&]() {
        if (asciiOnly) hexEscape(0xfffd);
        else { buffer[used++] = char(0xef); buffer[used++] = char(0xbf); buffer[used++] = char(0xbd); }
    };
    auto commit = [&]() {
        if (used >= 500) { write(buffer, used); used = 0; }
        committed = used;
    };
    size_t i = 0;
    while (i < count) {
        uint8_t b = input[i];
        uint8_t cls = classes[b];
        bool continuation = state != 0;
        cp = continuation ? (cp << 6) | (b & 63u) : b & (255u >> cls);
        state = next[state][cls];
        if (state == 1) {
            if (errorMode == 0) throw Utf8Error{i, b, false};
            used = committed;
            if (errorMode == 1) replacement();
            commit();
            state = 0;
            if (!continuation) ++i; // Retry a byte that broke a pending sequence.
            continue;
        }
        ++i;
        if (state != 0) {
            if (!asciiOnly) buffer[used++] = char(b);
            continue;
        }
        char escape = 0;
        switch (cp) {
        case 8: escape = 'b'; break;
        case 9: escape = 't'; break;
        case 10: escape = 'n'; break;
        case 12: escape = 'f'; break;
        case 13: escape = 'r'; break;
        case 34: case 92: escape = char(cp); break;
        }
        if (escape) {
            buffer[used++] = '\\';
            buffer[used++] = escape;
        } else if (cp < 32 || (asciiOnly && cp > 126)) {
            if (cp < 65536) hexEscape(cp);
            else {
                hexEscape(0xd7c0 + (cp >> 10));
                hexEscape(0xdc00 + (cp & 1023));
            }
        } else buffer[used++] = char(b);
        commit();
    }
    if (state != 0) {
        if (errorMode == 0) throw Utf8Error{count-1, input[count-1], true};
        write(buffer, committed);
        used = 0;
        if (errorMode == 1) replacement();
    }
    if (used) write(buffer, used);
}

}

// VA -> name -> status
// 0x41434170 -> escapeUtf8 -> partial
