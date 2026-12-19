#pragma once
#include "json_callbacks.h"

namespace recovered::json_document {

// Adaptation for tests and offline reading. No independent entry point in nl.bin.
// The normal parser stores token at +0x28 and uses +0x30 for the lexer.
struct Reader {
    Lexer lexer;
    Parsed result;
    Bits nesting;
    unsigned token=0;

    Reader(std::string_view input,bool comments):lexer(input,comments) {}
    unsigned next(){ return lexer.next(); }
    void push(bool array){ nesting.pushBit(array); }
    bool top() const { return nesting.get(nesting.count-1); }
    void pop(){ nesting.eraseBit(nesting.count-1); }
    bool empty() const { return !nesting.count; }
    bool finite() const { return std::isfinite(lexer.numbers.real); }
    bool key(bool) {
        auto& doc=result.document;
        doc.member=doc.findOrInsert(lexer.decoded).first;
        return true;
    }
    bool begin(bool array,bool) {
        auto& doc=result.document;
        Id id=doc.putContainer(array ? Kind::Array : Kind::Object);
        if (doc.frames.size()==doc.frameLimit) doc.growFrames(doc.frames.size(),id);
        else doc.frames.push_back(id);
        return true;
    }
    bool finish(bool,bool) {
        result.document.frames.pop_back();
        return true;
    }
    bool scalar(unsigned t,bool) {
        auto& doc=result.document;
        switch (t) {
        case json_machine::True: case json_machine::False:
            doc.putBoolean(t==json_machine::True); break;
        case json_machine::Null: doc.putNull(); break;
        case json_machine::String: doc.putString(lexer.decoded); break;
        case json_machine::Unsigned: doc.putUnsigned(lexer.numbers.positive); break;
        case json_machine::Signed: doc.putSigned(lexer.numbers.negative); break;
        case json_machine::Real: doc.putReal(lexer.numbers.real); break;
        default: return false;
        }
        return true;
    }
    bool error(unsigned code,unsigned expected) {
        if (result.errorCode) return false;
        result.errorCode=code;
        result.expected=expected;
        result.actual=token;
        result.diagnostic=lexer.diagnostic;
        result.bytesRead=lexer.bytesRead;
        result.line=lexer.line+1;
        result.column=lexer.column;
        if (code==406) {
            auto detail=diagnostic::joinQuoted("number overflow parsing '",lexer.diagnosticToken(),char(39));
            result.message=rangeError(406,detail);
            return false;
        }
        std::string_view context="value";
        if (expected==json_machine::Colon) context="object separator";
        if (expected==json_machine::String) context="object key";
        if (expected==json_machine::CloseArray) context="array";
        if (expected==json_machine::CloseObject) context="object";
        auto detail=syntaxMessage(lexer,token,expected,context);
        result.message=parseError(code,lexer,detail);
        return false;
    }
};

// Run the same grammar for both sinks. Prefer the first diagnostic when the
// native wrapper would otherwise continue scanning after a failed event.
template<class State>
Parsed runReader(State& reader,bool strict,bool filtered) {
    reader.token=reader.next();
    const bool parsed=json_machine::parse(reader,filtered);
    if (parsed && strict) {
        reader.token=reader.next();
        if (reader.token!=json_machine::End) reader.error(101,json_machine::End);
    }
    auto& result=reader.result;
    if (result.ok()) {
        result.bytesRead=reader.lexer.bytesRead;
        result.line=reader.lexer.line+1;
        result.column=reader.lexer.column;
        result.actual=reader.token;
        // 0x4157b561..0x4157b5a4. Only the outer discarded result becomes null.
        if (filtered && result.document.nodes[0].kind==Kind::Discarded)
            result.document.nodes[0]=Node{};
    } else {
        result.document=Document{};
        result.document.nodes[0].kind=Kind::Discarded;
    }
    return std::move(result);
}

// The grammar, the active container flags and the pending key flags are
// independent stacks. A skipped frame is distinct from the root at index zero.
struct FilteredReader final : Reader {
    static constexpr Id missing=static_cast<Id>(-1);
    Bits containers, keys;
    const Predicate& accept;
    Node discarded;

    FilteredReader(std::string_view input,bool comments,const Predicate& filter):
        Reader(input,comments),accept(filter) { initializeFilteredReader(); }

    void initializeFilteredReader();
    void releaseFilteredReader();
    bool enabled() const { return containers.get(containers.count-1); }
    Id parent() const {
        const auto& frames=result.document.frames;
        return frames.empty() ? missing : frames.back();
    }
    uint32_t depth() const { return uint32_t(result.document.frames.size()); }
    void pushFrame(Id value) {
        auto& doc=result.document;
        if (doc.frames.size()==doc.frameLimit) doc.growFrames(doc.frames.size(),value);
        else doc.frames.push_back(value);
    }
    void popFrame() {
        result.document.frames.pop_back();
        containers.eraseBit(containers.count-1);
    }
    Id store(Node value,bool skipCallback);
    Id putFilteredContainer(Kind kind,bool skipCallback);
    Id putFilteredBoolean(bool input,bool skipCallback=false);
    Id putFilteredSigned(int64_t input,bool skipCallback=false);
    Id putFilteredUnsigned(uint64_t input,bool skipCallback=false);
    Id putFilteredReal(double input,bool skipCallback=false);
    Id putFilteredString(std::string_view input,bool skipCallback=false);
    Id putFilteredNull(bool skipCallback=false);
    bool filterKey();
    bool startFilteredArray(uint32_t size=0xffffffffu);
    bool startFilteredObject(uint32_t size=0xffffffffu);
    bool finishFilteredArray();
    bool finishFilteredObject();
    bool key(bool) { return filterKey(); }
    bool begin(bool array,bool) { return array ? startFilteredArray() : startFilteredObject(); }
    bool finish(bool array,bool) { return array ? finishFilteredArray() : finishFilteredObject(); }
    bool scalar(unsigned tokenId,bool);
};
void shiftValuesLeft(std::vector<Id>& array,size_t first,size_t end,size_t to);
} // namespace recovered::json_document
