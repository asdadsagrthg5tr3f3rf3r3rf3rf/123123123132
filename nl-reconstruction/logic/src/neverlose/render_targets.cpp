#include "../../headers/exports.h"
#include "../../headers/globals.h"

namespace recovered::render_targets {
// UNSURE: analytical names, not original symbols. s represents pseudocode operations.

// FUN_413c75c0 (orig @ 0x413c75c0)
// Ghidra L92–1977
// UNSURE: В Ghidra видны записи в стек перед вызовом. Тип и количество аргументов не установлены. CRC выделен отдельно.
template<class Listing>
auto readRequestorTable(Listing& s) {
    // Only the sequence after the global Instance call is shown here.
    auto requestor = s.Requestor_Instance();
    auto table = s.word(requestor);
    s.indirect_at(table + 12, s.temporary8, s.temporary6c);
    auto capacity = s.tempCapacity;
    if (capacity > 15) {
        auto storage = s.tempData;
        if (capacity + 1u >= 4096) {
            auto actual = s.word(storage - 4);
            if (storage - 4 - actual > 31) s.FUN_42028cef();
            storage = actual;
        }
        s.release(storage);
    }
    s.tempSize = 0;
    s.tempCapacity = 15;
    s.firstByte = 0;
    // UNSURE: Ghidra terminated at an unresolved indirect transfer.
}

}

// VA -> name -> status
// 0x413c75c0 -> readRequestorTable -> partial
