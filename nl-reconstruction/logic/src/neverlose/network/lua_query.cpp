#include "../../../headers/exports.h"
#include "../../../headers/globals.h"

namespace recovered::lua_query {
// UNSURE: analytical names, not original symbols. s represents pseudocode operations.

// FUN_41bc9670 (orig @ 0x41bc9670)
// r2 / SDK / traces
// UNSURE: Видна модель метода SDK. Наблюдения из эмулятора не раскрывают нативную реализацию.
// SDK declaration in headers/exports.h. No original body available.
static_assert(static_cast<unsigned>(RequestorSlot::QueryLuaLibrary) == 4);
[[maybe_unused]] constexpr unsigned observedQueryLuaLibraryEvents = 0;

}

// VA -> name -> status
// 0x41bc9670 -> QueryLuaLibrary -> partial
