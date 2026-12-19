#include "../../headers/exports.h"
#include "../../headers/globals.h"

namespace recovered::crypto_channels {
// UNSURE: analytical names, not original symbols. s represents pseudocode operations.

// FUN_41e53da0 (orig @ 0x41e53da0)
// Ghidra L22624–22653
// UNSURE: Поле +0x10 интерпретировано как длина имени канала.
auto forwardSingle(auto& s) {
    if (s.channelLength == 0) {
        s.invoke(0x10, s.arg3);
        return;
    }
    s.FUN_41e53c10(s.invoke(8));
    s.raiseChannelError();
}

// FUN_41e53e20 (orig @ 0x41e53e20)
// Ghidra L14942–14973
// UNSURE: Поле +0x10 интерпретировано как длина имени канала.
auto forwardFour(auto& s) {
    if (s.channelLength == 0) {
        s.invoke(0x18, s.arg3, s.arg4, s.arg5, s.arg6);
        return;
    }
    s.FUN_41e53c10(s.invoke(8));
    s.raiseChannelError();
}

// FUN_41e53ee0 (orig @ 0x41e53ee0)
// Ghidra L22249–22279
// UNSURE: Поле +0x10 интерпретировано как длина имени канала.
auto forwardThree(auto& s) {
    if (s.channelLength == 0) {
        s.invoke(0x30, s.arg3, s.arg4, s.arg5);
        return;
    }
    s.FUN_41e53c10(s.invoke(8));
    s.raiseChannelError();
}

// FUN_41e53f70 (orig @ 0x41e53f70)
// Ghidra L9760–9789
// UNSURE: Поле +0x10 интерпретировано как длина имени канала.
auto forwardPair(auto& s) {
    if (s.channelLength == 0) {
        s.invoke(0x34, s.arg3, s.arg4);
        return;
    }
    s.FUN_41e53c10(s.invoke(8));
    s.raiseChannelError();
}

}

// VA -> name -> status
// 0x41e53da0 -> forwardSingle -> partial
// 0x41e53e20 -> forwardFour -> partial
// 0x41e53ee0 -> forwardThree -> partial
// 0x41e53f70 -> forwardPair -> partial
