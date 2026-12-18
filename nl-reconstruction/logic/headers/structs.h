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
    uint8_t input[8], allowComments, unknown09[3];
    uint32_t current;
    uint8_t unknown10[4];
    uint32_t bytesRead;
    uint8_t unknown18[0x2c];
    VA32 diagnostic;
};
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
