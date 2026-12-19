#include "../../../headers/exports.h"
#include "../../../headers/globals.h"

namespace recovered::stream_lifetime {
// UNSURE: analytical names, not original symbols. s represents pseudocode operations.

// FUN_413a47d0 (orig @ 0x413a47d0)
// Ghidra L18695–18786
// UNSURE: Ветвь инициализации. Происхождение локали и назначение флага не установлены.
auto initializeStreamFields(auto& s) {
    s.word(0x30) = s.word(0x1c) = 0;
    s.word(0x18) = 6;
    s.copyDefaults(8, 0x4206fba0u, 16);
    for (unsigned off=0x20; off<0x30; off+=4) s.word(off) = 0;
    s.initializeLocale();
    s.word(0x38) = s.buffer;
    s.word(0x3c) = 0;
    s.byte(0x40) = s.widen(0x20);
    if (!s.word(0x38)) {
        s.word(12) = (s.word(12) & 0x13) | 4;
        if (s.word(12) & s.word(16)) s.raiseStreamError();
    }
    if (s.registerFlag) s.FUN_41da82a6(s.base);
}

// FUN_413c7110 (orig @ 0x413c7110)
// Ghidra L19401–19477
// UNSURE: Предполагаемое закрытие буфера. Точный тип ресурса не определён.
auto checkStreamState(auto& s) {
    auto handle = s.words[20];
    bool failed = !handle;
    if (handle) {
        if (s.read(s.words[4]) == s.addressOfWord(16))
            s.restorePointers(s.words[21], s.words[22]);
        bool synced = s.FUN_413cfc60();
        failed = s.FUN_42030751(handle) != 0 || !synced;
    }
    s.resetPointers();
    s.words[20] = 0;
    if (failed) s.updateStreamState();
}

// FUN_413cf630 (orig @ 0x413cf630)
// Ghidra L12332–12454
// UNSURE: constructBase означает param_5 != 0. Назначение таблицы и флагов предварительное.
auto initBufferView(auto& s) {
    if (s.constructBase) s.words[0] = 0x42071668u;
    auto ok = s.FUN_413cc010(s.data, s.flags | 2, s.arg4);
    if (!ok && s.maskedFailure()) s.raiseStreamError();
}

// FUN_415e9400 (orig @ 0x415e9400)
// Ghidra L16743–16867
// UNSURE: constructBase означает param_5 != 0. Назначение таблицы и флагов предварительное.
auto initExtendedBufferView(auto& s) {
    if (s.constructBase) s.words[0] = 0x420a2c80u;
    auto ok = s.FUN_415e5a70(s.data, s.flags | 1, s.arg4);
    if (!ok && s.maskedFailure()) s.raiseStreamError();
}

// FUN_415f2300 (orig @ 0x415f2300)
// Ghidra L16237–16313
// UNSURE: Предполагаемое закрытие буфера. Точный тип ресурса не определён.
auto checkExtendedStreamState(auto& s) {
    auto handle = s.words[23];
    bool failed = !handle;
    if (handle) {
        if (s.read(s.words[7]) == s.addressOfWord(19))
            s.restorePointers(s.words[24], s.words[25]);
        bool synced = s.FUN_413cfc60();
        failed = s.FUN_42030751(handle) != 0 || !synced;
    }
    s.resetPointers();
    s.words[23] = 0;
    if (failed) s.updateStreamState();
}

// FUN_419951e0 (orig @ 0x419951e0)
// Ghidra L15343–15465
// UNSURE: constructBase означает param_5 != 0. Назначение таблицы и флагов предварительное.
auto initConsoleBuffer(auto& s) {
    if (s.constructBase) s.words[0] = 0x42071668u;
    auto ok = s.FUN_415e5a70(s.data, s.flags | 2, s.arg4);
    if (!ok && s.maskedFailure()) s.raiseStreamError();
}

}

// VA -> name -> status
// 0x413a47d0 -> initializeStreamFields -> partial
// 0x413c7110 -> checkStreamState -> partial
// 0x413cf630 -> initBufferView -> partial
// 0x415e9400 -> initExtendedBufferView -> partial
// 0x415f2300 -> checkExtendedStreamState -> partial
// 0x419951e0 -> initConsoleBuffer -> partial
