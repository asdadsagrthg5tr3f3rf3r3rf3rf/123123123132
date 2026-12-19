#include "../../headers/exports.h"
#include "../../headers/globals.h"

namespace recovered::crypto_buffers {
// UNSURE: analytical names, not original symbols. s represents pseudocode operations.

// FUN_41e51cc0 (orig @ 0x41e51cc0)
// Ghidra L17846–17876
// UNSURE: Тип строки определяется дескриптором и не восстановлен.
auto bindStringSink(auto& s) {
    if (!s.lookup("OutputStringPointer", 0x424aeec0u, s.base + 0x10))
        throw "StringSink: OutputStringPointer not specified";
}

// FUN_41e51f00 (orig @ 0x41e51f00)
// Ghidra L9468–9498
// UNSURE: Тип строки определяется дескриптором и не восстановлен.
auto bindAlternateStringSink(auto& s) {
    if (!s.lookup("OutputStringPointer", 0x424aee88u, s.base + 0x10))
        throw "StringSink: OutputStringPointer not specified";
}

// FUN_41e56fe0 (orig @ 0x41e56fe0)
// Ghidra L18815–18850
// UNSURE: Тип длины предполагается 32-битным.
auto bindArraySink(auto& s) {
    auto output = s.lookup("OutputBuffer", 0x424af024u);
    if (!output) throw "ArraySink: missing OutputBuffer argument";
    s.word(0x10) = output.data;
    s.word(0x14) = output.length;
}

// FUN_41e57200 (orig @ 0x41e57200)
// Ghidra L12259–12326
// UNSURE: Семантика владения сохранённым указателем не установлена.
auto bindStringStore(auto& s) {
    auto input = s.lookup("InputBuffer", 0x424aede8u);
    if (!input) throw "StringStore: missing InputBuffer argument";
    s.word(0x18) = input.data;
    s.word(0x1c) = input.length;
    s.word(0x20) = 0;
    s.clearTemporary();
}

// FUN_41e57580 (orig @ 0x41e57580)
// Ghidra L23495–23824
// UNSURE: Полная резервная ветвь не установлена. Выбор алгоритма по длине не делается.
auto resizeAndProcessBuffer(auto& s) {
    if (s.word(0x28) != 0x120c) {
        s.wipeAndRelease(s.word(0x2c), s.word(0x28));
        s.word(0x2c) = s.FUN_41e5bb70(0x120c);
    }
    s.word(0x28) = 0x120c;
    s.word(0x24) = 0;
    s.word(0x0c) = (s.size >> 2) + 6;
    auto required = s.word(0x0c) * 4 + 4;
    if (s.word(0x18) != required) {
        s.wipeAndRelease(s.word(0x1c), s.word(0x18));
        s.word(0x1c) = s.FUN_41e51210(required, 0);
    }
    s.word(0x18) = required;
    s.word(0x14) = 0x3fffffffu;
    if (!s.DAT_42527ec4) s.FUN_41eb9bf0();
    if (s.DAT_42527eca && s.DAT_42527ec7) {
        s.FUN_41ebb000(s.input, s.size, s.word(0x1c));
        if (!s.invoke(0x20)) s.FUN_41ebb170(s.word(0x1c), s.word(0x0c));
    } else s.otherPath();
}

// FUN_41e678c0 (orig @ 0x41e678c0)
// Ghidra L15245–15337
// UNSURE: Модель ожидает ненулевой размер блока и неизменный результат +0x24. Входные VA не разыменовываются.
auto accumulateBlockBytes(auto& s) {
    auto n = s.count;
    if (!n) return;
    auto old = s.words[1];
    s.words[1] += n;
    if (s.words[1] < old && ++s.words[2] == 0) s.lengthError();
    auto block = s.invoke(0x24);
    auto used = block > 1 ? old & (block - 1) : 0u;
    auto buf = s.invoke(0x5c);
    auto p = s.data;
    if (used) {
        if (n + used < block) {
            if (p) s.copy(buf + used, p, n);
            return;
        }
        if (p) s.copy(buf + used, p, block - used);
        s.invoke(0x58, buf, block);
        p += block - used;
        n -= block - used;
    }
    if (n >= block) {
        if (p == buf) { s.invoke(0x58, buf, block); return; }
        if ((p & 3) == 0) {
            auto rest = s.invoke(0x58, p, n);
            p += n - rest;
            n = rest;
        } else {
            while (n >= block) {
                s.copy(buf, p, block);
                s.invoke(0x58, buf, block);
                p += block;
                n -= block;
            }
        }
    }
    if (p && p != buf) s.copy(buf, p, n);
}

}

// VA -> name -> status
// 0x41e51cc0 -> bindStringSink -> partial
// 0x41e51f00 -> bindAlternateStringSink -> partial
// 0x41e56fe0 -> bindArraySink -> partial
// 0x41e57200 -> bindStringStore -> partial
// 0x41e57580 -> resizeAndProcessBuffer -> partial
// 0x41e678c0 -> accumulateBlockBytes -> partial
