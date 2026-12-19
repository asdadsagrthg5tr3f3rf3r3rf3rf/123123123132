#include "../../../../headers/json_reader_state.h"
#include "../../../../headers/exports.h"
#include "../../../../headers/globals.h"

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

} // namespace recovered::json_events

namespace recovered::json_document {

// FUN_41578b50 (orig @ 0x41578b50)
// Ghidra L16887–16949
// UNSURE: Событие 0 и сохранение решения до вставки объекта. Проверен текстовый путь с неизвестной длиной, исключения упрощены.
bool FilteredReader::startFilteredObject(uint32_t size) {
    const bool keep=accept(depth(),Event::ObjectBegin,discarded,result.document);
    containers.pushBit(keep);
    pushFrame(putFilteredContainer(Kind::Object,true));
    // 0x420a0350. The parser supplies UINT32_MAX for text of unknown length.
    if (parent()!=missing && size!=0xffffffffu && size>0x04924924u)
        throw std::length_error("excessive object size");
    return true;
}

// FUN_415856d0 (orig @ 0x415856d0)
// Ghidra L14754–14936
// UNSURE: Событие 1 при живом кадре. После снятия кадра у родителя удаляется только первый элемент с тегом 9.
bool FilteredReader::finishFilteredObject() {
    auto& doc=result.document;
    const auto id=parent();
    if (id!=missing && !accept(depth()-1,Event::ObjectEnd,doc.nodes[id],doc))
        doc.nodes[id]=discarded;
    popFrame();
    if (parent()==missing) return true;
    // Scan the parent, including placeholders left by earlier siblings.
    // 0x4158590c tests the tag, 0x41585978 begins erasing the first match.
    Node& owner=doc.nodes[parent()];
    if (owner.kind==Kind::Object) {
        auto& tree=owner.members;
        for (Id at=tree.links[0].left;at;at=tree.successor(at)) {
            if (doc.nodes[tree.links[at].member].kind!=Kind::Discarded) continue;
            tree.eraseMember(at);
            break;
        }
    } else if (owner.kind==Kind::Array) {
        auto& items=owner.elements;
        for (size_t i=0;i<items.size();++i) {
            if (doc.nodes[items[i]].kind!=Kind::Discarded) continue;
            shiftValuesLeft(items,i+1,items.size(),i);
            items.pop_back();
            break;
        }
    }
    return true;
}

// FUN_41585bb0 (orig @ 0x41585bb0)
// Ghidra L23427–23489
// UNSURE: Событие 2 и сохранение решения до вставки массива. Проверен текстовый путь с неизвестной длиной, исключения упрощены.
bool FilteredReader::startFilteredArray(uint32_t size) {
    const bool keep=accept(depth(),Event::ArrayBegin,discarded,result.document);
    containers.pushBit(keep);
    pushFrame(putFilteredContainer(Kind::Array,true));
    if (parent()!=missing && size!=0xffffffffu && size>0x0fffffffu)
        throw std::length_error("excessive array size");
    return true;
}

} // namespace recovered::json_document

namespace recovered::json_events {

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
