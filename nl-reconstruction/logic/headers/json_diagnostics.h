#pragma once
#include "json_storage.h"

namespace recovered::json_document {
// String construction on observed JSON paths. Each input view is the effective
// extent after reading length or strlen in the guest. The caller owns its data.
namespace diagnostic {
struct Builder {
    StoredString text;
    explicit Builder(size_t expected=0) {
        if (expected>text.limit) reserveText(expected);
    }
    void reserveText(size_t growth);
    void growText(std::string_view extra);
    void growCharacter(char c);
    void add(std::string_view s) {
        if (s.size()>text.limit-text.bytes.size()) growText(s);
        else text.bytes.append(s);
    }
    void add(char c) {
        if (text.bytes.size()==text.limit) growCharacter(c);
        else text.bytes.push_back(c);
    }
    std::string take() { return std::move(text.bytes); }
};
std::string signedDecimal(int32_t value);
std::string unsignedDecimal(uint32_t value);
void appendCode(Builder&,char,std::string_view,std::string_view);
std::string joinException(std::string_view,std::string_view,char,std::string_view,std::string_view);
std::string joinToken(std::string_view,std::string_view);
void appendPosition(Builder&,std::string_view,std::string_view,std::string_view);
std::string joinPosition(std::string_view,std::string_view,std::string_view,std::string_view);
void appendDetail(Builder&,std::string_view,std::string_view,std::string_view);
void appendParseMessage(Builder&,std::string_view,std::string_view,std::string_view,
                        std::string_view,std::string_view,std::string_view);
void appendThree(Builder&,std::string_view,std::string_view,std::string_view);
void appendQuoted(Builder&,std::string_view,std::string_view,char);
std::string joinQuoted(std::string_view,std::string_view,char);
std::string joinLastRead(std::string_view,std::string_view,std::string_view,char);
}
std::string rangeError(unsigned code,std::string_view detail);
}
