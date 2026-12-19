#include "../../headers/exports.h"
#include "../../headers/globals.h"

namespace recovered::integer_input {
// UNSURE: analytical names, not original symbols. s represents pseudocode operations.

// FUN_41e5c280 (orig @ 0x41e5c280)
// Ghidra L7896–7973
// UNSURE: Вызовы +0x54 и +0x4c возвращают байт через выходной параметр. Здесь байт показан результатом.
auto readBigEndianInteger(auto& s) {
    auto n = s.length;
    if (s.sourceCall(0x40) < n) throw "Integer: input length is too small";
    auto first = s.sourceCall(0x54);
    s.negative = s.mode == 1 && (first & 128);
    while (n && first == (s.negative ? 255 : 0)) {
        s.sourceCall(0x58, 1, 0);
        first = s.sourceCall(0x54);
        --n;
    }
    s.FUN_41e5c890(s.FUN_41e676d0((n + 3u) / 4));
    for (auto left = n; left > 0; --left) {
        auto i = left - 1;
        auto byte = s.sourceCall(0x4c);
        s.limbs[i / 4] |= uint32_t(byte) << ((i % 4) * 8);
    }
    if (s.negative) {
        s.extendWithFF(n);
        s.FUN_41e5d0d0(s.limbs, s.wordCount);
    }
}

}

// VA -> name -> status
// 0x41e5c280 -> readBigEndianInteger -> partial
