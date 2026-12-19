#include "../../../../headers/json_reader_state.h"
#include "../../../../headers/exports.h"
#include "../../../../headers/globals.h"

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
// UNSURE: Подтверждены две ветви удаления в связанных контейнерах. Путь ошибок итератора и владение памятью показаны частично.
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

namespace recovered::json_document {

// FUN_4157d100 (orig @ 0x4157d100)
// nl.bin · x86 0x4157d100–0x4157d50e
// UNSURE: Удаление из красно-чёрного дерева, повороты и восстановление цвета. Границы пересчитываются по оставшимся узлам.
Id Tree::unlinkMember(Id at) {
    // Node zero remains the black sentinel. Its parent is the tree root,
    // so the parent of a missing replacement must be tracked separately.
    auto& head=links.at(0);
    if (!at || at>=links.size() || !links[at].member)
        throw std::out_of_range("tree member");
    auto replace=[&](Id old,Id fresh) {
        const Id p=links[old].parent;
        if (!p) head.parent=fresh;
        else if (links[p].left==old) links[p].left=fresh;
        else links[p].right=fresh;
        if (fresh) links[fresh].parent=p;
    };
    auto side=[&](Id id,bool left) -> Id& {
        return left ? links[id].left : links[id].right;
    };
    auto rotate=[&](Id pivot,bool left) {
        Id above=side(pivot,!left);
        Id middle=side(above,left);
        side(pivot,!left)=middle;
        if (middle) links[middle].parent=pivot;
        replace(pivot,above);
        side(above,left)=pivot;
        links[pivot].parent=above;
    };

    Id removed=at;
    Id child=0, parent=0;
    bool lostBlack=links[at].black;
    if (!links[at].left || !links[at].right) {
        child=links[at].left ? links[at].left : links[at].right;
        parent=links[at].parent;
        replace(at,child);
    } else {
        removed=successor(at);
        lostBlack=links[removed].black;
        child=links[removed].right;
        parent=links[removed].parent;
        if (parent==at) {
            parent=removed;
        } else {
            replace(removed,child);
            links[removed].right=links[at].right;
            links[links[removed].right].parent=removed;
        }
        replace(at,removed);
        links[removed].left=links[at].left;
        links[links[removed].left].parent=removed;
        std::swap(links[removed].black,links[at].black);
    }
    if (lostBlack) {
        while (child!=head.parent && links[child].black) {
            const bool left=links[parent].left==child;
            Id sibling=side(parent,!left);
            if (!links[sibling].black) {
                links[sibling].black=true;
                links[parent].black=false;
                rotate(parent,left);
                sibling=side(parent,!left);
            }
            if (!sibling || (links[side(sibling,left)].black && links[side(sibling,!left)].black)) {
                if (sibling) links[sibling].black=false;
                child=parent;
                parent=links[child].parent;
                continue;
            }
            if (links[side(sibling,!left)].black) {
                links[side(sibling,left)].black=true;
                links[sibling].black=false;
                rotate(sibling,!left);
                sibling=side(parent,!left);
            }
            links[sibling].black=links[parent].black;
            links[parent].black=true;
            links[side(sibling,!left)].black=true;
            rotate(parent,left);
            child=head.parent;
        }
        links[child].black=true;
    }
    // Same extrema after removal. Recompute the affected side in the model.
    if (head.left==at) {
        head.left=head.parent;
        while (head.left && links[head.left].left) head.left=links[head.left].left;
    }
    if (head.right==at) {
        head.right=head.parent;
        while (head.right && links[head.right].right) head.right=links[head.right].right;
    }
    ++detached;
    return at;
}

// FUN_41585aa0 (orig @ 0x41585aa0)
// nl.bin · x86 0x41585aa0–0x41585bab
// UNSURE: Сохранение следующей позиции перед удалением узла. Освобождение полей отделено от времени жизни индексов.
Id Tree::eraseMember(Id at) {
    const Id next=successor(at);
    const Id original=unlinkMember(at);
    // Detached IDs keep the indices of other nodes stable. Dropped payloads
    // are reclaimed with their owning Document in this host representation.
    links[original]=Link{};
    return next;
}

// FUN_415864f0 (orig @ 0x415864f0)
// nl.bin · x86 0x415864f0–0x415865b9
// UNSURE: Перенос элементов в сторону начала массива. Идентификаторы заменяют 16-байтовые значения и их владение.
void shiftValuesLeft(std::vector<Id>& array,size_t first,size_t end,size_t to) {
    if (to>first || first>end || end>array.size()) throw std::out_of_range("array shift");
    while (first<end) {
        array[to++]=std::exchange(array[first++],Id{});
    }
}
} // namespace recovered::json_document

// VA -> name -> status
// 0x412bd370 -> checkedValueAddress -> partial
// 0x4157d100 -> unlinkMember -> partial
// 0x41585aa0 -> eraseMember -> partial
// 0x41585d40 -> eraseIterator -> partial
// 0x415864f0 -> shiftValuesLeft -> partial
// 0x41ac3270 -> positionValueAddress -> partial
// 0x41af4190 -> equalPositions -> partial
