#pragma once
#include "json_machine.h"
#include <string>
#include <string_view>

namespace recovered::json_lexer {

// Model values only. Original 32-bit layout is in headers/structs.h.
struct Range { unsigned low, high; };
struct Value { uint64_t positive{}; int64_t negative{}; double real{}; };
struct Lexer {
    static constexpr uint32_t eof = 0xffffffffu;
    std::string_view input;
    size_t cursor = 0;
    bool allowComments = false;
    uint32_t current = eof;
    bool replay = false;
    uint32_t bytesRead = 0, column = 0, line = 0;
    std::string raw, decoded;
    VA32 diagnostic = 0;
    Value numbers{};
    char decimalPoint = '.';
    bool numberSource = false;

    explicit Lexer(std::string_view bytes, bool comments = false, bool embedded = false)
        : input(bytes), allowComments(comments), numberSource(embedded) {}

    // Inlined at several sites. The physical cursor never retreats.
    uint32_t get() {
        ++bytesRead;
        ++column;
        if (replay) replay = false;
        else current = cursor < input.size() ? uint8_t(input[cursor++]) : eof;
        if (current != eof) raw.push_back(char(current));
        if (current == '\n') { ++line; column = 0; }
        return current;
    }
    void unget() {
        replay = true;
        --bytesRead;
        if (column) --column;
        else if (line) --line;
        if (current != eof) raw.pop_back();
    }
    void beginToken() {
        decoded.clear();
        raw.assign(1, char(current));
    }
    unsigned fail(VA32 address) {
        diagnostic = address;
        return json_machine::Error;
    }
    bool skipBom();
    void skipWhitespace();
    bool skipComment();
    unsigned literal(const char*, unsigned, unsigned);
    unsigned number();
    unsigned string(VA32 routine);
    int readHexQuad();
    bool acceptUtf8(const Range*, unsigned);
    void appendByte(uint8_t);
    std::string diagnosticToken() const;
    unsigned readEmbeddedString();
    unsigned readDocumentString();
    unsigned next();
    Value value() const { return numbers; }
    // Shared body of two observed implementations, specialized by the caller.
    unsigned decodeString();
};
inline unsigned Lexer::string(VA32 routine) {
    return routine == 0x415454d0u ? readEmbeddedString() : readDocumentString();
}
inline unsigned Lexer::next() {
    return json_machine::scan(*this, numberSource ? 0x415454d0u : 0x4158c8b0u);
}
}
