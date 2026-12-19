#include "../../headers/exports.h"
#include "../../headers/globals.h"

namespace recovered::json_values {
// UNSURE: analytical names, not original symbols. s represents pseudocode operations.

// FUN_412a5610 (orig @ 0x412a5610)
// Ghidra L21751–22003
// UNSURE: Значение поля при конфликте ключей и рекурсивное слияние не установлены.
auto mergeObjectRange(auto& s) {
    if (s.tag == 0) s.initializeObject();
    if (s.first.owner != s.last.owner) throw "cannot compare iterators of different containers";
    for (auto it = s.first; it != s.last; ++it) {
        if (it.owner->tag != 1) throw "cannot use key() for non-object iterators";
        s.visit(it.key(), *it);
    }
}

// FUN_412a6790 (orig @ 0x412a6790)
// Ghidra L8452–8507
// UNSURE: Подтверждена вставка с копированием ключа в 0x41312160. Псевдокод возвращает адрес поля +0x28.
auto indexObject(auto& s) {
    if (s.tag == 0) {
        s.tag = 1;
        s.initializeSentinel();
    }
    if (s.tag != 1) throw "cannot use operator[] with a string";
    auto key = s.key;
    auto node = s.findOrInsert(key).first; // 0x41312160, original link address
    return node + 0x28;
}

// FUN_412a9b40 (orig @ 0x412a9b40)
// Ghidra L9003–9059
// UNSURE: Шаг элемента равен 16. Рост буфера не развёрнут.
auto appendMovedValue(auto& s) {
    if (s.tag == 0) {
        s.tag = 2;
        s.begin = s.end = s.limit = 0;
    }
    if (s.tag != 2) throw "cannot use push_back()";
    if (s.end == s.limit) return s.growAndAppend();
    s.move16(s.end, s.value);
    s.resetSource();
    s.end += 16;
}

// FUN_412bb6d0 (orig @ 0x412bb6d0)
// Ghidra L14708–14748
// UNSURE: Входы представляют альтернативы поля +8. Для double вне диапазона результат не проверен.
auto readUnsigned(uint8_t tag, uint8_t byteValue, uint32_t lowWord, double realValue) {
    switch (tag) {
    case 4: return uint32_t(byteValue);
    case 5:
    case 6: return lowWord;
    case 7: return static_cast<uint32_t>(realValue);
    default: throw "type must be number";
    }
}

// FUN_412d31c0 (orig @ 0x412d31c0)
// Ghidra L11714–11830
// UNSURE: Модель проверки пар. Владение временными элементами не восстановлено.
auto createFromInitializer(auto& s) {
    bool pairs = true;
    for (auto& v : s.items)
        if (!v.isArray() || v.size() != 2 || !v[0].isString()) { pairs = false; break; }
    if (s.forceObject && !pairs) throw "cannot create object from initializer list";
    if (pairs && !s.forceArray) s.collectPairs();
    else s.collectValues();
}

// FUN_412d9f70 (orig @ 0x412d9f70)
// Ghidra L8551–8584
// UNSURE: Выходной байт возвращён по значению. В оригинале запись через указатель.
auto readBooleanByte(uint8_t tag, uint8_t payload) {
    if (tag != 4) throw "type must be boolean";
    return payload;
}

// FUN_41319870 (orig @ 0x41319870)
// Ghidra L18215–18488
// UNSURE: Показаны начальный вызов и проверка владельцев. Назначение блокировки предположительно.
auto visitOwnedIterators(auto& s) {
    s.byte(0xc4) = 0;
    auto result = s.FUN_41daa472(s.base + 0x8c);
    if (result != 0) s.handleLockError(result);
    if (s.left.owner != s.right.owner) throw "cannot compare iterators of different containers";
}

// FUN_413caa20 (orig @ 0x413caa20)
// Ghidra L11589–11708
// UNSURE: Подтверждена вставка с переносом ключа в 0x413c5050. Псевдокод возвращает адрес поля +0x28.
auto indexObjectCString(auto& s) {
    if (s.tag == 0) {
        s.tag = 1;
        s.initializeSentinel();
    }
    if (s.tag != 1) throw "cannot use operator[] with a string";
    auto key = s.copyCString(s.key);
    auto node = s.findOrMove(key).first; // 0x413c5050, original link address
    return node + 0x28;
}

// FUN_41531c30 (orig @ 0x41531c30)
// Ghidra L11940–11993
// UNSURE: Шаг элемента равен 16. Рост буфера не развёрнут.
auto appendCopiedValue(auto& s) {
    if (s.tag == 0) {
        s.tag = 2;
        s.begin = s.end = s.limit = 0;
    }
    if (s.tag != 2) throw "cannot use push_back()";
    if (s.end == s.limit) return s.growAndAppend();
    s.copyValue(s.end, s.value);
    s.end += 16;
}

}

// VA -> name -> status
// 0x412a5610 -> mergeObjectRange -> partial
// 0x412a6790 -> indexObject -> partial
// 0x412a9b40 -> appendMovedValue -> partial
// 0x412bb6d0 -> readUnsigned -> partial
// 0x412d31c0 -> createFromInitializer -> partial
// 0x412d9f70 -> readBooleanByte -> partial
// 0x41319870 -> visitOwnedIterators -> partial
// 0x413caa20 -> indexObjectCString -> partial
// 0x41531c30 -> appendCopiedValue -> partial
