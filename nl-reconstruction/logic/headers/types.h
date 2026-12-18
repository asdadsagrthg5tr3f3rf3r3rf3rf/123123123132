#pragma once
#include <stddef.h>
#include <stdint.h>

namespace recovered {
// nl.bin SHA-256 682ce73b371349f87da6fd9365f8550e240dcdb97951e80445e70286275ad96e
// phase1_results.json binary_info. Dump VAs, not PE file offsets.
inline constexpr uint32_t dump_base = 0x412A0000;
inline constexpr uint32_t dump_bytes = 55578624;
inline constexpr uint32_t table_va = 0x420F5BF4;
// Little-endian words read from nl.bin at table_va - dump_base.
inline constexpr uint32_t table_words[] = {
    0x41BC98E0, 0x41BC78E0, 0x41BC9050, 0x41BC9E20, 0x41BC9670
};

// UNSURE: neverlosesdk.hpp Requestor order and Ghidra labels. Not PE ordinals.
enum class RequestorSlot : uint32_t {
    MakeRequest = 0, GetSerial = 1, fn2 = 2, fn3 = 3, QueryLuaLibrary = 4
};

using VA32 = uint32_t;
}
