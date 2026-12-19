#include "../../headers/exports.h"
#include "../../headers/globals.h"

namespace recovered::runtime_storage {
// UNSURE: analytical names, not original symbols. s represents pseudocode operations.

// FUN_412a3310 (orig @ 0x412a3310)
// Ghidra L24691–24791
// UNSURE: Фрагмент разбора текста. Конечный потребитель и его результат не моделируются.
auto parseHexAndWildcards(auto& s) {
    while (s.cursor < s.end) {
        if (s.current() == '?') {
            s.skipQuestionMarks(2);
            s.recordWildcard();
        } else {
            s.recordByte(s.FUN_4202c9c4(16));
        }
        s.advanceSeparator();
    }
}

// FUN_41391230 (orig @ 0x41391230)
// Ghidra L24650–24685
// UNSURE: Расчёт размера и проверка метаданных аллокатора свернуты.
auto releaseGlobalRange(auto& s) {
    s.mem_dispatcher(2);
    if (s.begin == 0) return;
    auto block = s.begin;
    if (s.bytes >= 4096) block = s.checkedAllocationBase(block);
    s.FUN_41da7be5(block);
    s.begin = s.end = s.limit = 0;
}

// FUN_413c7290 (orig @ 0x413c7290)
// Ghidra L8590–8620
// UNSURE: Тип флагов неизвестен. Вызов по нулевому смещению может быть деструктором.
auto releaseGuardedObject(auto& s) {
    s.words[0] = 0x420719fcu;
    if (s.byte(8) && !s.byte(9)) {
        s.FUN_413ce1b0(s.words[1]);
        s.raise(0x421c648cu);
    }
    if (s.words[3]) s.virtualCall(s.words[3], 0, 1);
}

// FUN_415bb670 (orig @ 0x415bb670)
// Ghidra L24325–24644
// UNSURE: Фрагмент общей инициализации. Назначение диспетчера не доказано.
template<class Listing>
void initializeAndDispatch(Listing& s) {
    s.DAT_4250827c = 1;
    s.FUN_413f2ea0();
    s.FUN_41572800();
    s.mem_dispatcher(); // UNSURE: arguments may be missing
}

// FUN_41da0ba0 (orig @ 0x41da0ba0)
// r2 / SDK / traces
// UNSURE: Ghidra L39254 в логе сообщает об ошибке pcode. В r2 нет тела.
// MISSING: no native body or verified signature.

}

// VA -> name -> status
// 0x412a3310 -> parseHexAndWildcards -> partial
// 0x41391230 -> releaseGlobalRange -> partial
// 0x413c7290 -> releaseGuardedObject -> partial
// 0x415bb670 -> initializeAndDispatch -> partial
// 0x41da0ba0 -> mem_dispatcher -> partial
