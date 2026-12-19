#include "../../../headers/exports.h"
#include "../../../headers/globals.h"

namespace recovered::console_output {
// UNSURE: analytical names, not original symbols. s represents pseudocode operations.

// FUN_41bc0660 (orig @ 0x41bc0660)
// Ghidra L24839–24918
// UNSURE: Только ветвь после форматирования. Не восстановлен полный возвращаемый тип.
template<class Listing>
bool writeFormattedBuffer(Listing& s, VA32 formatted) {
    auto handle = s.word(address::g_hConsole);
    return handle && s.indirect_at(0x421b8fc4u,handle,formatted,s.length(formatted),0,0);
}

}

// VA -> name -> status
// 0x41bc0660 -> writeFormattedBuffer -> partial
