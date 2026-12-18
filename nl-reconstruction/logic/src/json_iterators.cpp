#include "../headers/exports.h"
#include "../headers/globals.h"

namespace recovered::json_iterators {
// UNSURE: analytical names, not original symbols. s represents pseudocode operations.

// FUN_412bd370 (orig @ 0x412bd370)
// Ghidra L9708–9754
// UNSURE: Исключение упрощено до текста. Модель VA32 не разыменовывает адреса.
auto checkedValueAddress(uint8_t tag, VA32 owner, VA32 node, VA32 element, uint32_t position) {
    if (tag == 1) return node + 0x28u;
    if (tag == 2) return element;
    if (tag == 0 || position != 0) throw "cannot get value";
    return owner;
}

// FUN_41585d40 (orig @ 0x41585d40)
// Ghidra L19483–19630
// UNSURE: Возвращаемый итератор представлен объектом. Различия освобождения строки и бинарного буфера см. в листинге.
auto eraseIterator(auto& s) {
    if (s.iterator.owner != s.owner) throw "iterator does not fit current value";
    auto result = s.ownerIterator();
    if (s.tag == 1) result.node = s.FUN_41585aa0(s.iterator.node);
    else if (s.tag == 2) {
        auto p = s.iterator.element;
        s.FUN_415864f0(p + 16, s.end, p);
        s.FUN_4130ed20(s.byte(s.end-16));
        s.end -= 16;
        result.element = p;
    } else {
        if (s.tag < 3 || s.tag > 8) throw "cannot use erase()";
        if (s.iterator.position) throw "iterator out of range";
        if (s.tag == 3 || s.tag == 8) s.releasePayload();
        s.resetToNull();
    }
    return result;
}

// FUN_41ac3270 (orig @ 0x41ac3270)
// Ghidra L23388–23421
// UNSURE: Исключение упрощено до текста. Модель VA32 не разыменовывает адреса.
auto positionValueAddress(uint8_t tag, VA32 owner, VA32 node, VA32 element, uint32_t position) {
    if (tag == 1) return node + 0x28u;
    if (tag == 2) return element;
    if (position != 0) throw "cannot get value";
    return owner;
}

// FUN_41af4190 (orig @ 0x41af4190)
// Ghidra L22528–22565
// UNSURE: tag считывался из общего владельца. Текст исключения упрощён.
auto equalPositions(uint8_t tag, const VA32 (&left)[4], const VA32 (&right)[4]) {
    if (left[0] != right[0]) throw "cannot compare iterators of different containers";
    const unsigned index = tag == 2 ? 2 : tag == 1 ? 1 : 3;
    return left[index] == right[index];
}

}

// VA -> name -> status
// 0x412bd370 -> checkedValueAddress -> partial
// 0x41585d40 -> eraseIterator -> partial
// 0x41ac3270 -> positionValueAddress -> partial
// 0x41af4190 -> equalPositions -> partial
