#include "../../headers/types.h"
namespace recovered {
// FUN_413c75c0 (orig @ 0x413c75c0)
// Ghidra L796–830. Extracted operation, no independent entry point.
uint32_t crc32(const uint8_t* bytes, size_t count, const uint32_t (&table)[256]) {
    uint32_t state = 0xffffffffu;
    for (size_t i = 0; i < count; ++i)
        state = (state >> 8) ^ table[(state ^ bytes[i]) & 255u];
    return ~state;
}
}
// VA -> name -> status
// 0x413c75c0 -> crc32 -> restored
