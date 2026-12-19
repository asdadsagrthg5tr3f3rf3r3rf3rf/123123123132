#include "../../../headers/exports.h"
#include "../../../headers/globals.h"

namespace recovered::requestor_send {
// UNSURE: analytical names, not original symbols. s represents pseudocode operations.

// FUN_41bc98e0 (orig @ 0x41bc98e0)
// r2 / SDK / traces
// UNSURE: Видна модель метода SDK. Наблюдения из эмулятора не раскрывают нативную реализацию.
// SDK declaration in headers/exports.h. No original body available.
static_assert(static_cast<unsigned>(RequestorSlot::MakeRequest) == 0);
[[maybe_unused]] constexpr unsigned observedMakeRequestEvents = 6;

}

// VA -> name -> status
// 0x41bc98e0 -> MakeRequest -> vmp-by-trace
