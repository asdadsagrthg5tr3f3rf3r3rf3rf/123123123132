#include "../../headers/exports.h"
#include "../../headers/globals.h"

namespace recovered::sha256_transform {
// UNSURE: analytical names, not original symbols. s represents pseudocode operations.

// FUN_41ebb510 (orig @ 0x41ebb510)
// nl.bin · x86 0x41ebb510–0x41ebb8a4
// UNSURE: Восстановлено преобразование полных блоков. Тип возврата и имена аргументов условны.
// Compression only. State is eight host-order words. Input contains full blocks.
// The original reads four stack arguments and ends with a plain ret.
// UNSURE: source-level return type and argument names.
void SHA256_transform(uint32_t (&state)[8], const uint8_t* input,
                      uint32_t length, uint32_t mode) {
    // Words are grouped in instruction order, not adjacent addresses.
    static constexpr uint32_t K[64] = {
        0x428a2f98u, 0x71374491u, 0xb5c0fbcfu, 0xe9b5dba5u, // VA 0x42113d70
        0x3956c25bu, 0x59f111f1u, 0x923f82a4u, 0xab1c5ed5u, // VA 0x42113d20
        0xd807aa98u, 0x12835b01u, 0x243185beu, 0x550c7dc3u, // VA 0x42113cd0
        0x72be5d74u, 0x80deb1feu, 0x9bdc06a7u, 0xc19bf174u, // VA 0x42113d40
        0xe49b69c1u, 0xefbe4786u, 0x0fc19dc6u, 0x240ca1ccu, // VA 0x42113ca0
        0x2de92c6fu, 0x4a7484aau, 0x5cb0a9dcu, 0x76f988dau, // VA 0x42113cf0
        0x983e5152u, 0xa831c66du, 0xb00327c8u, 0xbf597fc7u, // VA 0x42113d30
        0xc6e00bf3u, 0xd5a79147u, 0x06ca6351u, 0x14292967u, // VA 0x42113c90
        0x27b70a85u, 0x2e1b2138u, 0x4d2c6dfcu, 0x53380d13u, // VA 0x42113cc0
        0x650a7354u, 0x766a0abbu, 0x81c2c92eu, 0x92722c85u, // VA 0x42113d10
        0xa2bfe8a1u, 0xa81a664bu, 0xc24b8b70u, 0xc76c51a3u, // VA 0x42113d60
        0xd192e819u, 0xd6990624u, 0xf40e3585u, 0x106aa070u, // VA 0x42113c80
        0x19a4c116u, 0x1e376c08u, 0x2748774cu, 0x34b0bcb5u, // VA 0x42113cb0
        0x391c0cb3u, 0x4ed8aa4au, 0x5b9cca4fu, 0x682e6ff3u, // VA 0x42113ce0
        0x748f82eeu, 0x78a5636fu, 0x84c87814u, 0x8cc70208u, // VA 0x42113d00
        0x90befffau, 0xa4506cebu, 0xbef9a3f7u, 0xc67178f2u, // VA 0x42113d50
    };
    auto rotate = [](uint32_t x, unsigned n) { return (x >> n) | (x << (32 - n)); };
    for (; length >= 64; input += 64, length -= 64) {
        uint32_t words[64]{};
        for (unsigned i = 0; i < 16; ++i) {
            for (unsigned j = 0; j < 4; ++j) {
                unsigned shift = 8 * (mode == 1 ? 3 - j : j);
                words[i] |= uint32_t(input[i * 4 + j]) << shift;
            }
        }
        for (unsigned i = 16; i < 64; ++i) {
            uint32_t x = words[i - 15], y = words[i - 2];
            uint32_t s0 = rotate(x, 7) ^ rotate(x, 18) ^ (x >> 3);
            uint32_t s1 = rotate(y, 17) ^ rotate(y, 19) ^ (y >> 10);
            words[i] = words[i - 16] + s0 + words[i - 7] + s1;
        }
        auto [a,b,c,d,e,f,g,h] = state;
        for (unsigned i = 0; i < 64; ++i) {
            uint32_t sum1 = rotate(e, 6) ^ rotate(e, 11) ^ rotate(e, 25);
            uint32_t choose = (e & f) ^ (~e & g);
            uint32_t t1 = h + sum1 + choose + K[i] + words[i];
            uint32_t sum0 = rotate(a, 2) ^ rotate(a, 13) ^ rotate(a, 22);
            uint32_t majority = (a & b) ^ (a & c) ^ (b & c);
            uint32_t t2 = sum0 + majority;
            h = g; g = f; f = e; e = d + t1;
            d = c; c = b; b = a; a = t1 + t2;
        }
        state[0] += a; state[1] += b; state[2] += c; state[3] += d;
        state[4] += e; state[5] += f; state[6] += g; state[7] += h;
    }
}

}

// VA -> name -> status
// 0x41ebb510 -> SHA256_transform -> restored
