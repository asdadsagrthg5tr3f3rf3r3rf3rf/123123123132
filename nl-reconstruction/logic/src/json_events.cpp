#include "../headers/exports.h"
#include "../headers/globals.h"

namespace recovered::json_events {
// UNSURE: analytical names, not original symbols. s represents pseudocode operations.

// FUN_415466a0 (orig @ 0x415466a0)
// Ghidra L12566–12614
// UNSURE: Расположение стека установлено. Условия пропуска отфильтрованных значений сокращены.
auto startArray(auto& s) {
    auto value = s.FUN_415467e0(2);
    s.pushFrame(value);
    // VA 0x4209e488. Limits for tags 0, 1 and 2.
    constexpr uint32_t limits[] = {0, 0x04924924, 0x0fffffff};
    if (s.size == 0xffffffffu) return 1;
    unsigned tag = s.topTag();
    unsigned limit = tag < 3 ? limits[tag] : 1;
    if (limit < s.size)
        throw "excessive array size";
    return 1;
}

// FUN_41549290 (orig @ 0x41549290)
// Ghidra L15591–15608
// UNSURE: Тип исключения не подменён типом из STL. rethrowConstructed обозначает вызов __CxxThrowException_8.
auto failRead(auto& s) {
    s.byte(0x14) = 1;
    if (!s.byte(0x15)) return 0;
    s.FUN_41548560(s.error);
    s.rethrowConstructed();
}

// FUN_41551c30 (orig @ 0x41551c30)
// Ghidra L10822–10870
// UNSURE: Расположение стека установлено. Условия пропуска отфильтрованных значений сокращены.
auto startObject(auto& s) {
    auto value = s.FUN_415467e0(1);
    s.pushFrame(value);
    // VA 0x4209e488. Limits for tags 0, 1 and 2.
    constexpr uint32_t limits[] = {0, 0x04924924, 0x0fffffff};
    if (s.size == 0xffffffffu) return 1;
    unsigned tag = s.topTag();
    unsigned limit = tag < 3 ? limits[tag] : 1;
    if (limit < s.size)
        throw "excessive object size";
    return 1;
}

// FUN_41578b50 (orig @ 0x41578b50)
// Ghidra L16887–16949
// UNSURE: Расположение стека установлено. Условия пропуска отфильтрованных значений сокращены.
auto startFilteredObject(auto& s) {
    auto depth = (s.end - s.begin) / 4;
    if (!s.callback) s.FUN_41da8dac();
    s.filter(depth, 0);
    s.pushFrame();
    // VA 0x420a0350. Limits for tags 0, 1 and 2.
    constexpr uint32_t limits[] = {0, 0x04924924, 0x0fffffff};
    if (s.size == 0xffffffffu || !s.top) return 1;
    unsigned tag = s.topTag();
    unsigned limit = tag < 3 ? limits[tag] : 1;
    if (limit < s.size)
        throw "excessive object size";
    return 1;
}

// FUN_415856d0 (orig @ 0x415856d0)
// Ghidra L14754–14936
// UNSURE: Условия удаления отброшенного узла сокращены.
auto finishFilteredObject(auto& s) {
    if (s.top != 0) {
        if (!s.callback) s.FUN_41da8dac();
        if (!s.accept(s.depth - 1, 1)) s.markDiscarded();
    }
    s.popFrame();
    s.eraseDiscardedIfPresent();
    return 1;
}

// FUN_41585bb0 (orig @ 0x41585bb0)
// Ghidra L23427–23489
// UNSURE: Расположение стека установлено. Условия пропуска отфильтрованных значений сокращены.
auto startFilteredArray(auto& s) {
    auto depth = (s.end - s.begin) / 4;
    if (!s.callback) s.FUN_41da8dac();
    s.filter(depth, 2);
    s.pushFrame();
    // VA 0x420a0350. Limits for tags 0, 1 and 2.
    constexpr uint32_t limits[] = {0, 0x04924924, 0x0fffffff};
    if (s.size == 0xffffffffu || !s.top) return 1;
    unsigned tag = s.topTag();
    unsigned limit = tag < 3 ? limits[tag] : 1;
    if (limit < s.size)
        throw "excessive array size";
    return 1;
}

// FUN_4158b020 (orig @ 0x4158b020)
// Ghidra L18792–18809
// UNSURE: Тип исключения не подменён типом из STL. rethrowConstructed обозначает вызов __CxxThrowException_8.
auto failFilteredParse(auto& s) {
    s.byte(0x34) = 1;
    if (!s.byte(0x60)) return 0;
    s.FUN_412d0830(s.error);
    s.rethrowConstructed();
}

// FUN_4158fc50 (orig @ 0x4158fc50)
// Ghidra L15190–15207
// UNSURE: Тип исключения не подменён типом из STL. rethrowConstructed обозначает вызов __CxxThrowException_8.
auto failFilteredRead(auto& s) {
    s.byte(0x34) = 1;
    if (!s.byte(0x60)) return 0;
    s.FUN_41548560(s.error);
    s.rethrowConstructed();
}

// FUN_4158fe10 (orig @ 0x4158fe10)
// Ghidra L14685–14702
// UNSURE: Тип исключения не подменён типом из STL. rethrowConstructed обозначает вызов __CxxThrowException_8.
auto failParse(auto& s) {
    s.byte(0x14) = 1;
    if (!s.byte(0x15)) return 0;
    s.FUN_412d0830(s.error);
    s.rethrowConstructed();
}

}

// VA -> name -> status
// 0x415466a0 -> startArray -> partial
// 0x41549290 -> failRead -> partial
// 0x41551c30 -> startObject -> partial
// 0x41578b50 -> startFilteredObject -> partial
// 0x415856d0 -> finishFilteredObject -> partial
// 0x41585bb0 -> startFilteredArray -> partial
// 0x4158b020 -> failFilteredParse -> partial
// 0x4158fc50 -> failFilteredRead -> partial
// 0x4158fe10 -> failParse -> partial
