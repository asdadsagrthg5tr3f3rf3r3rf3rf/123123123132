#include "../../../headers/exports.h"
#include "../../../headers/globals.h"

namespace recovered::auth_serial {
// UNSURE: analytical names, not original symbols. s represents pseudocode operations.

// FUN_41bc78e0 (orig @ 0x41bc78e0)
// r2 / SDK / traces
// UNSURE: Видна модель метода SDK. Наблюдения из эмулятора не раскрывают нативную реализацию.
// SDK declaration in headers/exports.h. No original body available.
static_assert(static_cast<unsigned>(RequestorSlot::GetSerial) == 1);
[[maybe_unused]] constexpr unsigned observedGetSerialEvents = 5;

}

// VA -> name -> status
// 0x41bc78e0 -> GetSerial -> vmp-by-trace
