#include "../../../headers/exports.h"
#include "../../../headers/globals.h"

namespace recovered::requestor_arguments {
// UNSURE: analytical names, not original symbols. s represents pseudocode operations.

// FUN_415e96c0 (orig @ 0x415e96c0)
// Ghidra L1983–4198
// UNSURE: Один из пяти участков. В теле 63 ссылки на запись C-строк. Виртуальный вызов по индексу 4 не доказывает, что сработала QueryLuaLibrary.
template<class Listing>
void prepareTemporaryArgument(Listing& s) {
    auto instance = s.Requestor_Instance();
    s.FUN_4140f9b0(s.local_234);
    auto data = s.local_220 > 15 ? s.local_234[0] : s.address_of(s.local_234);
    s.virtual_call_on(instance, 4, s.local_338, data, s.local_224);
}

// FUN_41616c00 (orig @ 0x41616c00)
// Ghidra L4204–7339
// UNSURE: Аргументы на стеке не согласуются с fn3 SDK. Не доказано, что это рендеринг.
template<class Listing>
void dispatchTemporaryPair(Listing& s) {
    auto receiver = s.Requestor_Instance();
    s.indirect_at(s.word(receiver) + 0x0c, s.local_880_address, s.local_8e0_address);
    // UNSURE: stack stores visible, SDK fn3 declares no explicit arguments.
}

}

// VA -> name -> status
// 0x415e96c0 -> prepareTemporaryArgument -> partial
// 0x41616c00 -> dispatchTemporaryPair -> partial
