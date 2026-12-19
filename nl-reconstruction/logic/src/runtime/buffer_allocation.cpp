#include "../../headers/exports.h"
#include "../../headers/globals.h"

namespace recovered::buffer_allocation {
// UNSURE: analytical names, not original symbols. s represents pseudocode operations.

// FUN_41bce350 (orig @ 0x41bce350)
// Ghidra L18589–18689
// UNSURE: tryCache сворачивает выбор двух указателей и обновление байта вместимости. Размеры считаются в x86.
auto leaseTailBuffer(auto& s) {
    const uint32_t units = (s.size + 3u) >> 2;
    auto block = s.tryCache(24, 28, units, s.alignment);
    if (!block) {
        auto align = s.alignment > 8u ? s.alignment : 8u;
        auto bytes = units * 4u + 1;
        auto extra = bytes % align ? align - bytes % align : 0;
        block = s.alignedMalloc(bytes + extra, align);
        if (!block) throw "bad allocation";
        block[s.size] = units < 256 ? units : 0;
    } else {
        block[s.size] = block[0];
    }
    return block;
}

// FUN_41beed60 (orig @ 0x41beed60)
// Ghidra L12460–12560
// UNSURE: tryCache сворачивает выбор двух указателей и обновление байта вместимости. Размеры считаются в x86.
auto leaseMiddleBuffer(auto& s) {
    const uint32_t units = (s.size + 3u) >> 2;
    auto block = s.tryCache(16, 20, units, s.alignment);
    if (!block) {
        auto align = s.alignment > 8u ? s.alignment : 8u;
        auto bytes = units * 4u + 1;
        auto extra = bytes % align ? align - bytes % align : 0;
        block = s.alignedMalloc(bytes + extra, align);
        if (!block) throw "bad allocation";
        block[s.size] = units < 256 ? units : 0;
    } else {
        block[s.size] = block[0];
    }
    return block;
}

// FUN_41bf6920 (orig @ 0x41bf6920)
// Ghidra L22009–22108
// UNSURE: tryCache сворачивает выбор двух указателей и обновление байта вместимости. Размеры считаются в x86.
auto leaseFrontBuffer(auto& s) {
    const uint32_t units = (s.size + 3u) >> 2;
    auto block = s.tryCache(0, 4, units, s.alignment);
    if (!block) {
        auto align = s.alignment > 8u ? s.alignment : 8u;
        auto bytes = units * 4u + 1;
        auto extra = bytes % align ? align - bytes % align : 0;
        block = s.alignedMalloc(bytes + extra, align);
        if (!block) throw "bad allocation";
        block[s.size] = units < 256 ? units : 0;
    } else {
        block[s.size] = block[0];
    }
    return block;
}

// FUN_41e5bae0 (orig @ 0x41e5bae0)
// Ghidra L13954–13975
// UNSURE: Ghidra указывает void, но вызывающий код читает результат. Возврат указателя предположителен.
auto retryAlignedAllocation(auto& s) {
    for (;;) {
        auto ptr = s.alignedMalloc(s.size, 16);
        if (ptr) return ptr;
        auto handler = s.exchangeNewHandler(nullptr);
        if (!handler) { s.FUN_41da8c98(); s.raise(0x42231ea8u); }
        s.exchangeNewHandler(handler);
        handler();
    }
}

// FUN_41e5bb70 (orig @ 0x41e5bb70)
// Ghidra L17038–17059
// UNSURE: Ghidra указывает void, но вызывающий код читает результат. Возврат указателя предположителен.
auto retryAllocation(auto& s) {
    for (;;) {
        auto ptr = s.FUN_42032493(s.size);
        if (ptr) return ptr;
        auto handler = s.exchangeNewHandler(nullptr);
        if (!handler) { s.FUN_41da8c98(); s.raise(0x42231ea8u); }
        s.exchangeNewHandler(handler);
        handler();
    }
}

}

// VA -> name -> status
// 0x41bce350 -> leaseTailBuffer -> partial
// 0x41beed60 -> leaseMiddleBuffer -> partial
// 0x41bf6920 -> leaseFrontBuffer -> partial
// 0x41e5bae0 -> retryAlignedAllocation -> partial
// 0x41e5bb70 -> retryAllocation -> partial
