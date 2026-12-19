#include "../../headers/exports.h"
#include "../../headers/globals.h"

namespace recovered::entry_point {
// UNSURE: analytical names, not original symbols. s represents pseudocode operations.

// FUN_412a0a00 (orig @ 0x412a0a00)
// r2 / SDK / traces
// UNSURE: Два вызова по r2. Назначение точки входа не установлено.
template<class Listing>
void entry_point(Listing& trace) {
    trace.indirect(0x44790a00u);
    trace.indirect(0x43354dcbu, dump_base, 1, 0);
}

}

// VA -> name -> status
// 0x412a0a00 -> entry_point -> partial
