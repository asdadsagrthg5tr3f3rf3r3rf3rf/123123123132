// Test adapter, built against the reconstruction only.
#include "json_lexer.h"
#include <cstring>
#include <limits>
#include <type_traits>
using recovered::json_lexer::Lexer;
extern "C" {
void* makeLexer(const char* data, size_t n, unsigned flags) {
    return new Lexer(std::string_view(data,n),flags&1,flags&2);
}
void freeLexer(void* object) { delete static_cast<Lexer*>(object); }
unsigned readLexeme(void* object, uint32_t* stats, char* raw, char* decoded, char* diagnostic, size_t cap) {
    auto& l=*static_cast<Lexer*>(object);
    unsigned token=l.next();
    std::string label = l.diagnosticToken();
    if (l.raw.size()>cap || l.decoded.size()>cap || label.size()>cap*8) return 0;
    std::memcpy(raw,l.raw.data(),l.raw.size());
    std::memcpy(decoded,l.decoded.data(),l.decoded.size());
    std::memcpy(diagnostic,label.data(),label.size());
    uint32_t values[] = {uint32_t(l.cursor), l.current, uint32_t(l.replay), l.bytesRead, l.column,
        l.line,l.diagnostic,uint32_t(l.raw.size()),uint32_t(l.decoded.size()),uint32_t(label.size())};
    std::memcpy(stats,values,sizeof(values));
    std::memcpy(stats+10,&l.numbers.negative,8);
    std::memcpy(stats+12,&l.numbers.positive,8);
    std::memcpy(stats+14,&l.numbers.real,8);
    return token;
}
}

#include "json_document.h"
#include "json_callbacks.h"
#include "structs.h"
#include "../src/nlohmann/detail/input/ubjson_reader.cpp"
#include <bit>
using namespace recovered::json_document;

namespace {
void appendNumber(std::string& out,uint64_t value,int width) {
    for (int i=0;i<width;++i) {
        out.push_back(static_cast<char>(value&255u));
        value >>= 8;
    }
}
void appendString(std::string& out,std::string_view value) {
    appendNumber(out,value.size(),4);
    out+=value;
}

// Test representation, independent of the DLL format. Lengths precede payloads.
// Visit reachable nodes iteratively. Replaced subtrees need not be serialized.
std::string encode(const Document& doc,const Node* initial=nullptr) {
    std::string out;
    struct Pending { Id id; const std::string* key; };
    std::vector<Pending> todo{{0,nullptr}};
    while (!todo.empty()) {
        auto [id,key]=todo.back();
        todo.pop_back();
        if (key) appendString(out,*key);
        const auto& node=initial && id==0 ? *initial : doc.nodes.at(id);
        out.push_back(static_cast<char>(node.kind));
        switch (node.kind) {
        case Kind::Null: case Kind::Discarded: break;
        case Kind::Boolean: out.push_back(node.flag); break;
        case Kind::Signed: appendNumber(out,static_cast<uint64_t>(node.negative),8); break;
        case Kind::Unsigned: appendNumber(out,node.positive,8); break;
        case Kind::Real: appendNumber(out,std::bit_cast<uint64_t>(node.real),8); break;
        case Kind::String: appendString(out,node.bytes); break;
        case Kind::Array:
            appendNumber(out,node.elements.size(),4);
            for (auto i=node.elements.rbegin();i!=node.elements.rend();++i)
                todo.push_back({*i,nullptr});
            break;
        case Kind::Object: {
            auto order=node.members.ordered();
            appendNumber(out,order.size(),4);
            for (auto i=order.rbegin();i!=order.rend();++i) {
                const auto& link=node.members.links.at(*i);
                todo.push_back({link.member,&link.key.bytes});
            }
            break;
        }
        case Kind::Binary: appendString(out,node.bytes); break;
        }
    }
    return out;
}
struct NumberVisitor {
    unsigned tag=0;
    uint64_t bits=0;
    bool integer(int64_t v) { tag=5; bits=static_cast<uint64_t>(v); return true; }
    bool unsignedInteger(uint64_t v) { tag=6; bits=v; return true; }
    bool real(double v) { tag=7; bits=std::bit_cast<uint64_t>(v); return true; }
    bool error(unsigned code,unsigned) { tag=code; return false; }
};
}
extern "C" int readJson(const char* data,size_t n,unsigned flags,uint32_t* stats,
                         char* tree,size_t capacity,char* msg,size_t limit) {
    try {
        Parsed parsed=readDocument(std::string_view(data,n),flags&1,flags&2);
        if (!parsed.document.frames.empty()) return -1;
        auto out=encode(parsed.document);
        if (out.size()>capacity || parsed.message.size()>limit) return -2;
        uint32_t values[]={parsed.errorCode,parsed.expected,parsed.actual,parsed.bytesRead,
            parsed.line,parsed.column,parsed.diagnostic,uint32_t(out.size()),uint32_t(parsed.message.size())};
        std::memcpy(stats,values,sizeof(values));
        std::memcpy(tree,out.data(),out.size());
        std::memcpy(msg,parsed.message.data(),parsed.message.size());
        return 0;
    } catch (...) { return -3; }
}
extern "C" uint32_t operateBits(uint32_t* words,uint32_t size,uint32_t pos,uint32_t op,uint32_t arg) {
    Bits bits;
    bits.words.assign(words,words+(size+31)/32);
    bits.count=size; bits.limit=uint32_t(bits.words.size());
    uint32_t at=size;
    if (op==0) at=bits.openGap(pos,arg);
    else if (op==1) bits.pushBit(arg!=0);
    else at=bits.eraseBit(pos);
    if (!bits.words.empty()) std::memcpy(words,bits.words.data(),bits.words.size()*4);
    return at;
}
extern "C" unsigned readHighPrecision(const char* data,size_t n,uint64_t* result) {
    recovered::string_reader::Reader input{reinterpret_cast<const uint8_t*>(data),n,nullptr,0};
    NumberVisitor visitor;
    bool ok=recovered::ubjson_reader::readHighPrecisionNumber(input,visitor);
    *result=visitor.bits;
    return ok ? visitor.tag : visitor.tag==0x73 ? 0x73 : 0;
}
extern "C" unsigned checkAuxiliary() {
    Document doc;
    if (doc.putContainer(Kind::Object)!=0) return 1;
    doc.frames.push_back(0);
    auto [id,created]=doc.findOrInsert("key");
    doc.member=id;
    if (!created || !id || doc.findOrInsert("key")!=std::pair{id,false}) return 2;
    std::string bytes("a\0b",3);
    if (doc.putBinary(bytes,true,0xdeadbeef00112233ULL)!=id) return 3;
    bytes[0]='x';
    const Node& n=doc.nodes.at(id);
    if (!n.hasSubtype || n.subtype!=0xdeadbeef00112233ULL || n.bytes!=std::string("a\0b",3)) return 4;
    if (doc.putBinary("",false,31)!=id || n.hasSubtype || n.subtype!=31 || !n.bytes.empty()) return 5;
    if (doc.putContainer(Kind::Array)!=id) return 6;
    doc.frames.push_back(id);
    if (doc.putBinary(bytes,false,3)!=2 || doc.nodes.at(id).elements.at(0)!=2) return 7;
    Bits bits;
    bits.pushBit(true);
    try { bits.openGap(1,0x7fffffffu); return 8; }
    catch (const std::length_error& e) {
        if (std::string_view(e.what())!="vector<bool> too long") return 9;
    }
    if (bits.count!=1 || !bits.get(0)) return 10;
    return 0;
}

// Links are encoded as insertion numbers, with zero used for the sentinel.
// Validate key ownership and return both the insertion flags and final tree.
extern "C" int inspectKeys(const char* packed,const uint32_t* sizes,unsigned count,
                           unsigned useMove,uint32_t* out) {
    Document doc;
    doc.putContainer(Kind::Object);
    doc.frames.push_back(0);
    for (unsigned i=0;i<count;++i) {
        std::string_view key(packed,sizes[i]);
        packed+=sizes[i];
        auto text=copyStoredString(key);
        const uint32_t capacity=text.limit;
        auto [id,inserted]=useMove ? doc.findOrMove(text) : doc.findOrInsert(key);
        if (useMove && inserted) {
            if (!text.bytes.empty() || text.limit!=15) return -1;
        } else if (text.bytes!=key || text.limit!=capacity) return -2;
        *out++=uint32_t(id);
        *out++=inserted;
    }
    const auto& tree=doc.nodes[0].members;
    for (const auto& link : tree.links) {
        *out++=uint32_t(link.left);
        *out++=uint32_t(link.parent);
        *out++=uint32_t(link.right);
        *out++=link.black;
        *out++=link.key.limit;
    }
    return int(tree.links.size());
}

extern "C" int checkGrowth() {
    // All eight specializations can also insert before the old end.
    Document doc;
    doc.putContainer(Kind::Array);
    doc.frames.push_back(0);
    auto a=doc.growNull(0);
    auto b=doc.growBoolean(0,true);
    auto c=doc.growSigned(1,-13);
    auto d=doc.growUnsigned(3,27);
    auto e=doc.growReal(2,-0.5);
    auto f=doc.growString(2,"abc");
    auto g=doc.growContainer(2,Kind::Object);
    auto h=doc.growBinary(1,"xyz",true,42);
    if (doc.nodes[0].elements!=std::vector<Id>{b,h,c,g,f,e,a,d}) return 1;
    if (doc.nodes[a].kind!=Kind::Null || !doc.nodes[b].flag ||
        doc.nodes[c].negative!=-13 || doc.nodes[d].positive!=27 ||
        doc.nodes[e].real!=-0.5 || doc.nodes[f].bytes!="abc" ||
        doc.nodes[g].kind!=Kind::Object || doc.nodes[h].subtype!=42 ||
        doc.nodes[h].bytes!="xyz" || !doc.nodes[h].hasSubtype) return 2;
    Document series;
    series.putContainer(Kind::Array);
    series.frames.push_back(0);
    uint32_t limit=0;
    for (unsigned i=0;i<4096;++i) {
        if (i==limit) limit=std::max(i+1,limit+limit/2);
        if (series.putUnsigned(i)!=i+1 || series.nodes[0].arrayLimit!=limit) return 3;
    }
    for (unsigned i=0;i<series.nodes[0].elements.size();++i)
        if (series.nodes.at(series.nodes[0].elements[i]).positive!=i) return 4;
    Bits words;
    words.growWords(2,9);
    words.growWords(8,3);
    if (words.limit!=8 || words.words!=std::vector<uint32_t>{9,9,3,3,3,3,3,3}) return 5;
    PendingLink pending=makePending("k",1);
    pending.releasePending();
    if (pending.owned || !pending.value.key.bytes.empty()) return 6;
    if (allocateCString("a\0b").bytes!="a") return 7;
    for (unsigned i=0;i<5200;++i) {
        std::string s(i,'s');
        auto stored=makeCString(s.c_str());
        if (stored.bytes!=s || stored.limit!=(i|15u)) return 8;
    }
    return 0;
}

extern "C" int checkNumberText() {
    using namespace recovered::json_document::diagnostic;
    for (uint32_t n : {0u,1u,9u,10u,99u,100u,101u,406u,999u,1000u,
                       0x7fffffffu,0x80000000u,0xfffffffeu,0xffffffffu}) {
        if (unsignedDecimal(n)!=std::to_string(n)) return 1;
        if (signedDecimal(int32_t(n))!=std::to_string(int32_t(n))) return 2;
    }
    Builder builder;
    for (int i=0;i<8192;++i) builder.add('x');
    if (builder.text.bytes!=std::string(8192,'x')) return 3;
    builder.add(std::string(8192,'y'));
    if (builder.text.bytes.substr(8192)!=std::string(8192,'y')) return 4;
    if (builder.text.limit<builder.text.bytes.size()) return 5;
    return 0;
}
extern "C" void numberText(uint32_t n,unsigned isSigned,char* out) {
    using namespace recovered::json_document::diagnostic;
    std::string text=isSigned ? signedDecimal(int32_t(n)) : unsignedDecimal(n);
    std::memcpy(out,text.c_str(),text.size()+1);
}

// Event snapshots use the same test encoding as the final document. The
// callback is synthetic and rejects by ordinal, including keys and containers.
extern "C" int readFilteredJson(const char* data,size_t n,unsigned flags,
        const char* decisions,size_t count,uint32_t* stats,char* out,size_t cap) {
    try {
        std::string log;
        size_t ordinal=0;
        Predicate filter=[&](uint32_t depth,Event event,const Node& value,const Document& doc) {
            bool keep=ordinal>=count || !decisions[ordinal];
            ++ordinal;
            if (!(flags&4)) {
                appendNumber(log,depth,4);
                appendNumber(log,unsigned(event),1);
                appendNumber(log,keep,1);
                appendString(log,encode(doc,&value));
            }
            return keep;
        };
        if (flags&8) filter={};
        auto parsed=readFiltered(std::string_view(data,n),filter,flags&1,flags&2);
        if (!parsed.document.frames.empty()) return -1;
        auto tree=encode(parsed.document);
        if (tree.size()+parsed.message.size()+log.size()>cap) return -2;
        uint32_t values[]={parsed.errorCode,parsed.expected,parsed.actual,parsed.bytesRead,
            parsed.line,parsed.column,parsed.diagnostic,uint32_t(tree.size()),
            uint32_t(parsed.message.size()),uint32_t(log.size()),uint32_t(ordinal)};
        std::memcpy(stats,values,sizeof(values));
        std::memcpy(out,tree.data(),tree.size());
        std::memcpy(out+tree.size(),parsed.message.data(),parsed.message.size());
        std::memcpy(out+tree.size()+parsed.message.size(),log.data(),log.size());
        return 0;
    } catch (...) { return -3; }
}

// Reproduce the root, extrema, links and colors after removing the requested
// keys. One-based indices remain stable. Zero is the black sentinel.
extern "C" int inspectRemoval(const uint32_t* keys,unsigned count,
                              const uint32_t* remove,unsigned drops,uint32_t* out) {
    try {
        Document doc;
        doc.putContainer(Kind::Object);
        doc.frames.push_back(0);
        auto keyOf=[](uint32_t value) {
            std::string key;
            for (int i=3;i>=0;--i) key.push_back(char((value>>(8*i))&255));
            return key;
        };
        for (unsigned i=0;i<count;++i) {
            const auto [id,fresh]=doc.findOrInsert(keyOf(keys[i]));
            if (!fresh || id!=i+1) return -1;
        }
        auto& tree=doc.nodes[0].members;
        for (unsigned i=0;i<drops;++i) {
            Id index=tree.locate(keyOf(remove[i])).equal;
            if (!index) return -2;
            auto next=tree.eraseMember(index);
            *out++=uint32_t(next);
            if (tree.size()!=count-i-1) return -3;
        }
        for (const auto& link : tree.links) {
            *out++=uint32_t(link.left);
            *out++=uint32_t(link.parent);
            *out++=uint32_t(link.right);
            *out++=uint32_t(link.black);
        }
        return 0;
    } catch (...) { return -4; }
}
