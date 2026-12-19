#include "../../headers/exports.h"
#include "../../headers/globals.h"

namespace recovered::hash_blocks {
// UNSURE: analytical names, not original symbols. s represents pseudocode operations.

// FUN_41e59da0 (orig @ 0x41e59da0)
// Ghidra L24256–24268
// UNSURE: Подтверждена SHA-NI ветвь. Резервный обработчик не проверен.
template<class State>
void processSingleBlock(State& s, VA32 dst, VA32 input) {
    if (!s.DAT_42527ec4) s.FUN_41eb9bf0();
    if (s.DAT_42527ece) s.SHA256_transform(dst, input, 64, 0);
    else s.FUN_41e59ee0();
}

// FUN_41e59e00 (orig @ 0x41e59e00)
// Ghidra L24274–24308
// UNSURE: Резервная ветвь do-while подразумевает минимум один полный блок. Предусловие неизвестно.
template<class State>
uint32_t processFullBlocks(State& s, VA32 input, uint32_t count) {
    if (!s.DAT_42527ec4) s.FUN_41eb9bf0();
    if (s.DAT_42527ece) {
        s.SHA256_transform(s.words[0x30], input, count, 1);
        return count & 63;
    }
    if (!s.DAT_42527ec4) s.FUN_41eb9bf0();
    if (s.DAT_42527ec5) {
        s.FUN_41e5ab80(count & ~63u);
        return count & 63;
    }
    const auto copy = s.indirect(0x50);
    const auto buffer = s.indirect(0x5c);
    do {
        if (copy) s.FUN_41e59c50(buffer, input, 64);
        s.FUN_41e59ee0(s.words[0x30], copy ? buffer : input);
        count -= 64;
        input += 64;
    } while (count >= 64);
    return count;
}

}

// VA -> name -> status
// 0x41e59da0 -> processSingleBlock -> partial
// 0x41e59e00 -> processFullBlocks -> partial
