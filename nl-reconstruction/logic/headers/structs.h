#pragma once
#include "types.h"
namespace recovered {
// UNSURE: SDK layout, x86 only.
struct alignas(4) Requestor32 { VA32 vptr; }; // UNSURE
struct alignas(4) Client32 { // UNSURE: neverlosesdk.hpp network::Client
    VA32 vptr;
    int32_t IsConnected;
    VA32 endpoint;
    uint32_t reserved[2];
    VA32 SomeKey;
    uint32_t reserved2[6];
    VA32 SomeKey1;
};
struct alignas(4) Menu32 { // UNSURE: neverlosesdk.hpp gui::Menu
    uint8_t pad0[4];
    uint8_t IsOpen;
    uint8_t pad1[3];
    float Alpha;
    int32_t IsEditingStyle;
    uint8_t pad2[8];
};
static_assert(sizeof(Requestor32)==4 && alignof(Requestor32)==4);
static_assert(sizeof(Client32)==52 && alignof(Client32)==4);
static_assert(offsetof(Client32, IsConnected)==4 && offsetof(Client32, endpoint)==8);
static_assert(offsetof(Client32, SomeKey)==20 && offsetof(Client32, SomeKey1)==48);
static_assert(sizeof(Menu32)==24 && alignof(Menu32)==4);
static_assert(offsetof(Menu32, IsOpen)==4 && offsetof(Menu32, Alpha)==8);
static_assert(offsetof(Menu32, IsEditingStyle)==12);

// UNSURE: neither numeric route IDs nor XOR key values/types are established.
// Incomplete types prevent accidental use. key_va is an address, not a key.
struct RouteId;
struct XorKey;
}

namespace recovered {
// UNSURE: x86 prefixes inferred from loads, not complete source types.
// Byte readers at 0x41543190 and 0x41544190 use opposite interpretations
// of the flag at +0x10. The common EOF handler loads the sink at +0x14.
struct alignas(4) BinaryInputPrefix32 {
    VA32 cursor, end;
    uint32_t current, attempts;
    uint8_t orderFlag, unknown11[3];
    VA32 sink;
};
struct alignas(4) TokenSourcePrefix32 {
    VA32 cursor, end;
    uint8_t allowComments, unknown09[3];
    uint32_t current;
    uint8_t replay, unknown11[3];
    uint32_t bytesRead, column, line;
    VA32 rawBegin, rawEnd, rawLimit;
    uint8_t decodedStorage[16]; // inline bytes or a VA32 for long strings
    uint32_t decodedLength, decodedCapacity;
    VA32 diagnostic;
};
// UNSURE: the accessed decimal separator is at +0x60. Trailing padding
// is a model choice. Numeric values are laid out as pairs of DWORDs.
struct alignas(4) JsonLexer32 {
    TokenSourcePrefix32 prefix;
    uint32_t signedBits[2], unsignedBits[2], realBits[2];
    uint8_t decimalPoint, padding61[3];
};
struct alignas(4) JsonBits32 {
    VA32 begin, end, limit;
    uint32_t count;
};
struct alignas(4) JsonSinkPrefix32 {
    VA32 root, framesBegin, framesEnd, framesLimit, member;
    uint8_t failed, allowExceptions, unknown16[2];
};
// UNSURE: offsets and strides are observed. alignas(4) here models raw
// x86 fields. It does not establish the compiler's native alignof.
struct alignas(4) JsonValue32 {
    uint8_t tag, unknown01[7];
    uint32_t payload[2];
};
// 0x41587bc0, 0x415868b0 and 0x4158fcb0. Byte layout in the x86 guest.
// UNSURE: native callback type, ownership and compiler alignment of the sink.
struct alignas(4) JsonFilteredSink32 {
    VA32 root, framesBegin, framesEnd, framesLimit;
    JsonBits32 keepContainers, keepKeys;
    VA32 member;
    uint8_t failed, unknown35[3];
    uint8_t callbackStorage[0x24];
    VA32 callback;
    uint8_t allowExceptions, unknown61[7];
    JsonValue32 discarded;
};
static_assert(offsetof(JsonFilteredSink32,keepContainers)==0x10);
static_assert(offsetof(JsonFilteredSink32,keepKeys)==0x20);
static_assert(offsetof(JsonFilteredSink32,member)==0x30);
static_assert(offsetof(JsonFilteredSink32,failed)==0x34);
static_assert(offsetof(JsonFilteredSink32,callback)==0x5c);
static_assert(offsetof(JsonFilteredSink32,allowExceptions)==0x60);
static_assert(offsetof(JsonFilteredSink32,discarded)==0x68);
static_assert(sizeof(JsonFilteredSink32)==0x78);

struct alignas(4) JsonBinary32 {
    VA32 begin, end, limit;
    uint32_t unknown0c;
    uint32_t subtype[2];
    uint8_t hasSubtype, padding19[7];
};
struct alignas(4) JsonTreeLink32 {
    VA32 left, parent, right;
    uint8_t black, isNil, unknown0e[2];
    uint8_t keyStorage[16];
    uint32_t keyLength, keyCapacity;
    JsonValue32 mapped;
};
struct alignas(4) JsonInsertResult32 {
    VA32 link;
    uint8_t inserted, unknown05[3];
};
static_assert(sizeof(TokenSourcePrefix32)==0x48);
static_assert(offsetof(TokenSourcePrefix32,allowComments)==8);
static_assert(offsetof(TokenSourcePrefix32,current)==0xc);
static_assert(offsetof(TokenSourcePrefix32,replay)==0x10);
static_assert(offsetof(TokenSourcePrefix32,column)==0x18);
static_assert(offsetof(TokenSourcePrefix32,line)==0x1c);
static_assert(offsetof(TokenSourcePrefix32,rawBegin)==0x20);
static_assert(offsetof(TokenSourcePrefix32,decodedStorage)==0x2c);
static_assert(offsetof(TokenSourcePrefix32,decodedLength)==0x3c);
static_assert(offsetof(TokenSourcePrefix32,decodedCapacity)==0x40);
static_assert(offsetof(JsonLexer32,signedBits)==0x48);
static_assert(offsetof(JsonLexer32,unsignedBits)==0x50);
static_assert(offsetof(JsonLexer32,realBits)==0x58);
static_assert(offsetof(JsonLexer32,decimalPoint)==0x60);
static_assert(sizeof(JsonBits32)==0x10 && offsetof(JsonBits32,count)==0xc);
static_assert(offsetof(JsonSinkPrefix32,member)==0x10);
static_assert(offsetof(JsonSinkPrefix32,failed)==0x14);
static_assert(offsetof(JsonSinkPrefix32,allowExceptions)==0x15);
static_assert(sizeof(JsonValue32)==0x10 && offsetof(JsonValue32,payload)==8);
static_assert(sizeof(JsonBinary32)==0x20 && offsetof(JsonBinary32,subtype)==0x10);
static_assert(offsetof(JsonBinary32,hasSubtype)==0x18);
static_assert(sizeof(JsonTreeLink32)==0x38 && offsetof(JsonTreeLink32,black)==0xc);
static_assert(offsetof(JsonTreeLink32,keyStorage)==0x10);
static_assert(offsetof(JsonTreeLink32,keyCapacity)==0x24);
static_assert(offsetof(JsonTreeLink32,mapped)==0x28);
static_assert(offsetof(JsonInsertResult32,inserted)==4);
// UNSURE: numeric slots copied as pairs of DWORDs in both parser variants.
struct alignas(4) ParserPrefix32 {
    uint8_t unknown00[0x24];
    VA32 callback;
    uint32_t token;
    uint8_t unknown2c[4];
    TokenSourcePrefix32 source;
    uint32_t signedBits[2], unsignedBits[2], realBits[2];
};
static_assert(sizeof(BinaryInputPrefix32)==0x18);
static_assert(offsetof(BinaryInputPrefix32,orderFlag)==0x10);
static_assert(offsetof(BinaryInputPrefix32,sink)==0x14);
static_assert(offsetof(TokenSourcePrefix32,bytesRead)==0x14);
static_assert(offsetof(TokenSourcePrefix32,diagnostic)==0x44);
static_assert(offsetof(ParserPrefix32,source)==0x30);
static_assert(offsetof(ParserPrefix32,signedBits)==0x78);
static_assert(offsetof(ParserPrefix32,unsignedBits)==0x80);
static_assert(offsetof(ParserPrefix32,realBits)==0x88);
static_assert(sizeof(ParserPrefix32)==0x90);
}
