#include "../../headers/exports.h"
#include "../../headers/globals.h"

namespace recovered::buffered_filter {
// UNSURE: analytical names, not original symbols. s represents pseudocode operations.

// FUN_41e55410 (orig @ 0x41e55410)
// Ghidra L16955–16987
// UNSURE: Модель конфигурации буфера. Связь со сторонней библиотекой не подтверждена.
auto configureFilterSizes(auto& s) {
    s.invoke(0xd0, s.options, s.words[7], s.words[8], s.words[9]);
    if (s.words[7] == -1 || !s.words[8] || s.words[9] == -1)
        throw "invalid buffer size";
    s.FUN_41e55b60(1, s.words[7]);
    s.byte(40) = 0;
}

// FUN_41e554d0 (orig @ 0x41e554d0)
// Ghidra L7858–7890
// UNSURE: Интерпретация флагов предварительная. Значимым может быть только младший байт.
auto flushBlockingFilter(auto& s) {
    if (!s.blocking) s.raise(0x42236e20u);
    if (s.hardFlush) s.FUN_41e55570();
    return s.invoke(0xec) & 0xffffff00u;
}

// FUN_41e556a0 (orig @ 0x41e556a0)
// Ghidra L17522–17773
// UNSURE: Ветви кольцевого буфера и финализации объединены в операции модели.
auto feedBufferedFilter(auto& s) {
    if (!s.blocking) s.raise(0x42236e20u);
    const auto total = s.words[17] + s.count;
    if (s.count && !s.byte(40) && total >= s.words[7]) {
        const auto needed = s.words[7] - s.words[17];
        s.FUN_41e55c20(s.input, needed);
        s.consumeFirstRegion(0xd8);
    }
    s.processRemainingAndTail();
}

// FUN_41e55d10 (orig @ 0x41e55d10)
// Ghidra L11999–12079
// UNSURE: Представлена инициализация до выбора схемы дополнения.
auto initializeStreamFilter(auto& s) {
    s.FUN_41e55370(s.options);
    s.words[25] = s.transform;
    s.words[26] = 5;
    if (s.FUN_4200a6db(s.transform)) s.rejectTransform();
    auto block = s.invokeTransform(0x10);
    auto optimal = s.invokeTransform(0x14);
    s.words[27] = block;
    s.words[28] = optimal;
    s.byte(120) = s.invokeTransform(0x2c) && block >= 2;
    s.words[29] = 2*block < optimal ? optimal : 2*block;
}

// FUN_41e55ea0 (orig @ 0x41e55ea0)
// Ghidra L16019–16124
// UNSURE: Только выбор схемы. tailSize обозначает результат виртуального вызова +0x28.
auto chooseBlockPadding(uint32_t blockSize, uint32_t tailSize, int scheme) {
    bool blockOnly = blockSize >= 2 && tailSize == 0;
    if (scheme == 5) scheme = blockOnly ? 2 : 0;
    if (!blockOnly && (scheme == 2 || scheme == 3 || scheme == 4))
        throw "incompatible padding";
    return scheme;
}

// FUN_41e56220 (orig @ 0x41e56220)
// Ghidra L17100–17328
// UNSURE: Модель семейств ветвей. Порядок преобразования и проверки см. в evidence.
auto processFinalBlock(auto& s) {
    if (s.byte(120)) return s.specialLastBlock();
    switch (s.words[26]) {
    case 0: case 1: return s.handleUnpaddedOrZero();
    case 2: case 3: case 4:
        if (s.forward) return s.addPadding();
        s.checkBlockSize();
        if (s.words[26] == 2) s.checkRepeatedLengthBytes();
        if (s.words[26] == 3) s.checkMarkerAndZeros();
        if (s.words[26] == 4) s.checkLastLengthByte();
        return s.outputUnpadded();
    default: return s.defaultBranch();
    }
}

// FUN_41e56df0 (orig @ 0x41e56df0)
// Ghidra L19992–20063
// UNSURE: Базовые конструкторы и владение присоединённым объектом сокращены.
auto constructBufferedFilter(auto& s) {
    s.FUN_41e527c0(0);
    s.words[4] = s.arg5;
    s.words[5] = s.words[6] = 0;
    s.words[7] = s.arg3;
    s.words[8] = 1;
    s.words[9] = s.arg4;
    s.byte(40) = 0;
    if (s.arg3 == -1 || s.arg4 == -1) throw "invalid buffer size";
    s.FUN_41e55b60(1, s.arg3);
    s.attachIfPresent();
}

}

// VA -> name -> status
// 0x41e55410 -> configureFilterSizes -> partial
// 0x41e554d0 -> flushBlockingFilter -> partial
// 0x41e556a0 -> feedBufferedFilter -> partial
// 0x41e55d10 -> initializeStreamFilter -> partial
// 0x41e55ea0 -> chooseBlockPadding -> partial
// 0x41e56220 -> processFinalBlock -> partial
// 0x41e56df0 -> constructBufferedFilter -> partial
