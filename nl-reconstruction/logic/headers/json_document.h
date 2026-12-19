#pragma once
#include "json_lexer.h"
#include "json_storage.h"
#include "json_diagnostics.h"
#include <vector>
#include <stdexcept>
#include <utility>
#include <cmath>

namespace recovered::json_document {

// Host adapters for the x86 fields documented in structs.h. No process memory is used.
using json_lexer::Lexer;
enum class Kind : uint8_t {
    Null=0, Object=1, Array=2, String=3, Boolean=4, Signed=5,
    Unsigned=6, Real=7, Binary=8, Discarded=9
};
struct Bits {
    std::vector<uint32_t> words;
    uint32_t count=0, limit=0;
    void growWords(uint32_t needed,uint32_t fill);
    bool get(uint32_t pos) const { return (words.at(pos/32)>>(pos%32))&1u; }
    void set(uint32_t pos,bool value) {
        uint32_t mask = 1u << (pos%32);
        auto& word = words.at(pos/32);
        word = value ? word | mask : word & ~mask;
    }
    uint32_t openGap(uint32_t at, uint32_t n);
    void pushBit(bool value);
    uint32_t eraseBit(uint32_t at);
};
[[noreturn]] void tooManyBits();

// Stable indices replace the original pointers. This keeps deeply nested trees
// iterative during parsing and destruction. Index zero is the root.
struct Node {
    Kind kind = Kind::Null;
    bool flag = false;
    int64_t negative = 0;
    uint64_t positive = 0;
    double real = 0;
    std::string bytes;
    bool hasSubtype = false;
    uint64_t subtype = 0;
    std::vector<Id> elements;
    uint32_t arrayLimit=0;
    Tree members;
};
Node initialValue(Kind kind);
Node copyBinary(std::string_view bytes, bool hasSubtype, uint64_t subtype);
struct Document {
    std::vector<Node> nodes{Node{}};
    std::vector<Id> frames;
    Id member=0;
    uint32_t frameLimit=0;
    size_t growFrames(size_t at,Id value);
    std::pair<Id,bool> findOrInsert(std::string_view key);
    std::pair<Id,bool> findOrMove(StoredString&);
    bool arrayFull() const {
        if (frames.empty()) return false;
        const Node& n=nodes[frames.back()];
        return n.kind==Kind::Array && n.elements.size()==n.arrayLimit;
    }
    Id growAndInsert(size_t position,Node value);
    Id growMovedValue(size_t position,Node value);
    Id growBoolean(size_t position,bool input);
    Id growString(size_t position,std::string_view input);
    Id growUnsigned(size_t position,uint64_t input);
    Id growNull(size_t position);
    Id growSigned(size_t position,int64_t input);
    Id growReal(size_t position,double input);
    Id growBinary(size_t position,std::string_view bytes,bool hasSubtype,uint64_t subtype);
    Id growContainer(size_t position,Kind kind);
    Id putContainer(Kind kind);
    Id putNull();
    Id putBoolean(bool);
    Id putSigned(int64_t);
    Id putUnsigned(uint64_t);
    Id putReal(double);
    Id putString(std::string_view);
    Id putBinary(std::string_view,bool,uint64_t);
    Id place(Node value) {
        if (frames.empty()) {
            nodes[0]=std::move(value);
            return 0;
        }
        Id parent=frames.back();
        if (nodes[parent].kind==Kind::Array) {
            Id id=nodes.size();
            nodes.push_back(std::move(value));
            nodes[parent].elements.push_back(id);
            return id;
        }
        nodes.at(member)=std::move(value);
        return member;
    }
};

std::string exceptionPrefix(std::string_view name, unsigned code);
std::string formatPosition(uint32_t line,uint32_t column);
std::string syntaxMessage(const Lexer& lexer,unsigned actual,unsigned expected,
                          std::string_view context);
std::string parseError(unsigned code,const Lexer& lexer,std::string_view detail);

// Result shared by the two text reader adapters.
// No callback ABI, exception unwinding or original allocator is assumed.
struct Parsed {
    Document document;
    unsigned errorCode=0, expected=0, actual=0;
    uint32_t bytesRead=0, line=0, column=0;
    VA32 diagnostic=0;
    std::string message;
    bool ok() const { return errorCode==0; }
};
Parsed readDocument(std::string_view input, bool strict=true, bool comments=false);
}
