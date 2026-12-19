#include "../../../headers/exports.h"
#include "../../../headers/globals.h"

namespace recovered::ws_client {
// UNSURE: analytical names, not original symbols. s represents pseudocode operations.

// FUN_41c16ea0 (orig @ 0x41c16ea0)
// r2 / SDK / traces
// UNSURE: Два смещения vtable по r2. Назначение второго вызова по имени из отчёта.
template<class Listing>
void ws_client_send_wrap(Listing& s) {
    s.virtual_call(0x1c, s.result_address, s.stack_arg_8, s.temporary_address);
    if (s.result_length != 0) {
        auto bytes = s.capacity < 16 ? s.result_address : s.heap_address;
        s.virtual_call(0x20, bytes, s.result_length, 1);
    }
    // UNSURE: destruction and exceptional exit omitted.
}

}

// VA -> name -> status
// 0x41c16ea0 -> ws_client_send_wrap -> partial
