#pragma once
#include "types.h"

namespace recovered::string_reader {
// Shared model for 0x415438f0, 0x4154e190, 0x41546e50.
// UNSURE: adapter begins with the tag still in the input. The original
// functions begin with this byte already in the current-marker field.
enum class Result { ok, truncated, wrongMarker, noSpace };
struct Reader {
    const uint8_t* input;
    size_t size;
    uint8_t* output;
    size_t capacity;
    bool reverse = true; // +0x10 controls the order of bytes in x86 storage.
    size_t pos = 0, used = 0;
    uint32_t attempts = 0, current = 0xffffffffu;
    bool next() {
        ++attempts;
        if (pos == size) { current = 0xffffffffu; return false; }
        current = input[pos++];
        return true;
    }
    bool readLength(unsigned width, uint64_t& value) {
        value = 0;
        for (unsigned i = 0; i < width; ++i) {
            if (!next()) return false;
            const unsigned index = reverse ? width - i - 1 : i;
            value |= uint64_t(current) << (8 * index);
        }
        return true;
    }
    // UNSURE: fixed capacity replaces vector/string growth. The length stays
    // 64-bit until the input ends. Only consumed bytes are materialized.
    Result payload(uint64_t length) {
        while (length) {
            if (!next()) return Result::truncated;
            if (used == capacity) return Result::noSpace;
            output[used++] = uint8_t(current);
            --length;
        }
        return Result::ok;
    }
    Result cbor(unsigned base) {
        size_t depth = 0;
        size_t committed = used;
        auto fail = [&](Result error) {
            if (depth) used = committed;
            return error;
        };
        // Recursive calls build one temporary per chunk. Only complete
        // top-level chunks are appended. A counter suffices for identical tags.
        for (;;) {
            if (!next()) return fail(Result::truncated);
            if (depth && current == 0xff) {
                if (--depth == 0) return Result::ok;
                if (depth == 1) committed = used;
                continue;
            }
            const unsigned tag = current - base;
            if (tag == 31) { ++depth; continue; }
            if (tag > 27) return fail(Result::wrongMarker); // original error 0x71
            uint64_t length = tag;
            if (tag >= 24 && !readLength(1u << (tag - 24), length))
                return fail(Result::truncated);
            Result result = payload(length);
            if (result != Result::ok) return fail(result);
            if (!depth) return result;
            if (depth == 1) committed = used;
        }
    }
};
}
