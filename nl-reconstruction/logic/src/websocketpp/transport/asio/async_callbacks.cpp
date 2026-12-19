#include "../../../../headers/exports.h"
#include "../../../../headers/globals.h"

namespace recovered::async_callbacks {
// UNSURE: analytical names, not original symbols. s represents pseudocode operations.

// FUN_41bf1e70 (orig @ 0x41bf1e70)
// Ghidra L11836–11934
// UNSURE: Смещения даны в байтах. Состав копии, владение и точные параметры callback неизвестны.
auto dispatchMessageCopy(auto& s) {
    if (!s.word(0x10)) { s.raiseMissingTarget(); return; }
    auto table = s.word(0x14);
    auto direct = s.read(table + 12);
    if (direct) {
        s.invokeDirect(direct, s.message);
        return;
    }
    auto fallback = s.read(table + 8);
    s.FUN_4200c9a0(s.temp, s.message + 0x8, 0x84);
    s.FUN_41be1430(s.message + 0xa0);
    s.FUN_41c21ce0(s.argument);
    s.invokeCopy(fallback, s.temp);
    if (s.cleanup) s.releaseCopy();
}

// FUN_41bf7d50 (orig @ 0x41bf7d50)
// Ghidra L21683–21745
// UNSURE: Наблюдается последовательность LOCK. Точные имена внешних вызовов неизвестны.
auto notifyWhenIdle(auto& s) {
    s.atomicDecrement(0x18);
    if (s.word(0x18) != 0) return;
    if (s.exchange(0x1c, 1) || s.exchange(0x20, 1)) return;
    if (!s.indirectAt(0x421b8f00u, s.word(0x14), 0, 0, 0)) {
        auto error = s.indirectAt(0x421b8de8u);
        if (error) s.systemError(error);
    }
}

// FUN_41bfa0b0 (orig @ 0x41bfa0b0)
// Ghidra L8226–8418
// UNSURE: Восстановлен вход и три варианта с ошибкой. Назначение TLS по ярлыку эмуляции.
template<class Listing>
void initializeContext(Listing& s, uint32_t selector) {
    s.field(4) = 0;
    s.FUN_41be3ad0();
    s.FUN_41e42e10();
    if (selector <= 2) s.context_exception(0x2726);
    // Other switch cases outside the fragment.
}

// FUN_41bfaad0 (orig @ 0x41bfaad0)
// Ghidra L16130–16231
// UNSURE: Показана ветвь нулевого счётчика. Назначение полного цикла не доказано.
template<class Listing>
void onIdle(Listing& s) {
    if (s.field(0x18) != 0) return; // Other branch outside fragment.
    if (!s.exchange(0x1c, 1) && !s.exchange(0x20, 1) &&
        !s.indirect_at(0x421b8f00u, s.field(0x14), 0, 0, 0)) {
        auto error = s.indirect_at(0x421b8de8u);
        if (error) s.raise_cpp_exception(error);
    }
    s.output[0] = 0;
    s.output[1] = 0x420e26d4u;
}

// FUN_41bfad20 (orig @ 0x41bfad20)
// Ghidra L9369–9462
// UNSURE: Смещения даны в байтах. Состав копии, владение и точные параметры callback неизвестны.
auto dispatchAlternateMessage(auto& s) {
    if (!s.word(0x10)) { s.raiseMissingTarget(); return; }
    auto table = s.word(0x14);
    auto direct = s.read(table + 12);
    if (direct) {
        s.invokeDirect(direct, s.message);
        return;
    }
    auto fallback = s.read(table + 8);
    s.FUN_4200c9a0(s.temp, s.message + 0x8, 0x84);
    s.FUN_41be1430(s.message + 0xa0);
    s.FUN_41c3b370(s.argument);
    s.invokeCopy(fallback, s.temp);
    if (s.cleanup) s.releaseCopy();
}

// FUN_41c30d70 (orig @ 0x41c30d70)
// Ghidra L22412–22508
// UNSURE: Смещения даны в байтах. Состав копии, владение и точные параметры callback неизвестны.
auto dispatchEmbeddedMessage(auto& s) {
    if (!s.word(0x10)) { s.raiseMissingTarget(); return; }
    auto table = s.word(0x14);
    auto direct = s.read(table + 12);
    if (direct) {
        s.invokeDirect(direct, s.message);
        return;
    }
    auto fallback = s.read(table + 8);
    s.FUN_4200c9a0(s.temp, s.message + 0x20, 0x84);
    s.FUN_41be1430(s.message + 0xb8);
    s.FUN_41beb3c0();
    s.invokeCopy(fallback, s.temp);
    if (s.cleanup) s.releaseCopy();
}

}

// VA -> name -> status
// 0x41bf1e70 -> dispatchMessageCopy -> partial
// 0x41bf7d50 -> notifyWhenIdle -> partial
// 0x41bfa0b0 -> initializeContext -> partial
// 0x41bfaad0 -> onIdle -> partial
// 0x41bfad20 -> dispatchAlternateMessage -> partial
// 0x41c30d70 -> dispatchEmbeddedMessage -> partial
