#include "../../../headers/exports.h"
#include "../../../headers/globals.h"

namespace recovered::requestor {
// UNSURE: analytical names, not original symbols. s represents pseudocode operations.

// FUN_41bc9450 (orig @ 0x41bc9450)
// Ghidra L24804–24826
// UNSURE: Граница медленной ветви уточнена по r2. Вспомогательные вызовы и смысл TLS не подтверждены.
template<class Listing>
VA32 Requestor_Instance(Listing& s) {
    if (s.signed_guard() > s.signed_tls_word(8)) {
        s.FUN_41da7c6a(address::guard);
        if (s.signed_guard() == -1) {
            s.FUN_41bc9610(address::g_pRequestor);
            s.FUN_41da7e9b(0x41bc78b0u);
            s.FUN_41da7ce4(address::guard);
        }
    }
    return s.word(address::g_pRequestor);
}

}

// VA -> name -> status
// 0x41bc9450 -> Requestor_Instance -> partial
