#pragma once
#include "types.h"
namespace recovered::address {
// Dump VAs. Names from Ghidra, not addresses in the host process.
constexpr VA32 g_pRequestor = 0x42518c58;
constexpr VA32 g_hConsole = 0x42518c44; // UNSURE: phase4 labels a different read
constexpr VA32 guard = 0x42518c54; // UNSURE: shared initialization guard
constexpr VA32 g_crc32_table = 0x420f2494;
constexpr VA32 g_integrity_ctx = 0x42501908; // UNSURE: observed CRC input base
constexpr VA32 auth_token_ptr = 0x41bf8341; // UNSURE: no Ghidra xref, type unknown
}
