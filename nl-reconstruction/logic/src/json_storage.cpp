#include "../headers/json_document.h"

namespace recovered::json_document {

// FUN_412ae620 (orig @ 0x412ae620)
// nl.bin · x86 0x412ae620–0x412ae6fb
// UNSURE: Временный узел освобождается, если владение не передано. Вызовы системного аллокатора заменены операциями C++.
void PendingLink::releasePending() {
    if (!owned) return;
    // The original destroys the mapped value, releases a possible long key,
    // resets length/limit to 0/15 and frees a 0x38-byte node. The temporary
    // used by this reconstruction owns only a null value and a key.
    value=Link{};
    owned=false;
}

// FUN_412b6220 (orig @ 0x412b6220)
// nl.bin · x86 0x412b6220–0x412b6229
// UNSURE: Строка map/set too long подтверждена. Исходный класс исключения не установлен.
[[noreturn]] void treeTooLong() {
    throw std::length_error("map/set too long"); // 0x42178dcc
}

// FUN_412c5390 (orig @ 0x412c5390)
// nl.bin · x86 0x412c5390–0x412c557b
// UNSURE: Восстановлены вставка, повороты и перекрашивание. Вместо адресов используются индексы.
Id Tree::linkAndBalance(Id parent,bool left,Link entry) {
    const Id inserted=links.size();
    entry.parent=parent;
    links.push_back(std::move(entry));
    Link& head=links[0];
    if (!parent) head.left=head.parent=head.right=inserted;
    else if (left) {
        links[parent].left=inserted;
        if (head.left==parent) head.left=inserted;
    } else {
        links[parent].right=inserted;
        if (head.right==parent) head.right=inserted;
    }

    auto replaceChild = [&](Id p,Id child,Id replacement) {
        if (!p) head.parent=replacement;
        else if (links[p].left==child) links[p].left=replacement;
        else links[p].right=replacement;
        links[replacement].parent=p;
    };
    auto rotateLeft = [&](Id x) {
        Id y=links[x].right, middle=links[y].left;
        links[x].right=middle;
        if (middle) links[middle].parent=x;
        replaceChild(links[x].parent,x,y);
        links[y].left=x;
        links[x].parent=y;
    };
    auto rotateRight = [&](Id x) {
        Id y=links[x].left, middle=links[y].right;
        links[x].left=middle;
        if (middle) links[middle].parent=x;
        replaceChild(links[x].parent,x,y);
        links[y].right=x;
        links[x].parent=y;
    };

    Id current=inserted;
    while (!links[links[current].parent].black) {
        Id p=links[current].parent;
        Id g=links[p].parent;
        bool onLeft=p==links[g].left;
        Id uncle=onLeft ? links[g].right : links[g].left;
        if (!links[uncle].black) {
            links[p].black=links[uncle].black=true;
            links[g].black=false;
            current=g;
            continue;
        }
        if (onLeft && current==links[p].right) {
            rotateLeft(p);
            std::swap(p,current);
        } else if (!onLeft && current==links[p].left) {
            rotateRight(p);
            std::swap(p,current);
        }
        links[p].black=true;
        links[g].black=false;
        if (onLeft) rotateRight(g);
        else rotateLeft(g);
    }
    links[head.parent].black=true;
    return inserted;
}

// FUN_412cbf50 (orig @ 0x412cbf50)
// nl.bin · x86 0x412cbf50–0x412cbf59
// UNSURE: Строка string too long подтверждена. Исходный класс исключения не установлен.
[[noreturn]] void stringTooLong() {
    throw std::length_error("string too long"); // 0x42178ded
}

// FUN_413096e0 (orig @ 0x413096e0)
// nl.bin · x86 0x413096e0–0x413098b0
// UNSURE: Начальные значения полей извлечены из x86. Выделение памяти и откат при исключении адаптированы.
PendingLink makePending(std::string_view key,Id member) {
    // +0x10 key, +0x28 null value and +0x30 zero payload pointer.
    // All three initial links point to the sentinel, color and isNil are zero.
    PendingLink pending;
    pending.value.key=copyStoredString(key);
    pending.value.member=member;
    pending.owned=true;
    return pending;
}

// FUN_4130a840 (orig @ 0x4130a840)
// nl.bin · x86 0x4130a840–0x4130a985
// UNSURE: Строка из NUL-терминированного входа. Модель возвращает содержимое без выделения отдельного объекта.
StoredString allocateCString(const char* input) {
    // 0x4130a872 allocates a separate 24-byte string object. This model
    // returns the active fields by value. Source length ends at the first NUL.
    return makeCString(input);
}

// FUN_4131bff0 (orig @ 0x4131bff0)
// nl.bin · x86 0x4131bff0–0x4131c0ab
// UNSURE: Длина определяется по первому нулю. Представление строки MSVC заменено структурой с явной ёмкостью.
StoredString makeCString(const char* input) {
    // strlen at 0x42033bb0. A terminator is written after the copied bytes.
    // The byte-counted and zero-terminated paths use the same capacity rule.
    return copyStoredString(std::string_view(input));
}

// FUN_41327050 (orig @ 0x41327050)
// nl.bin · x86 0x41327050–0x41327185
// UNSURE: Копируются заданное число байтов и терминатор. Переносимый вариант хранит активную часть строки.
StoredString copyStoredString(std::string_view input) {
    // Source length at +0x10, capacity at +0x14. The heap form dereferences +0.
    // 0x413270fe allocates limit+0x24 and aligns the payload to 32 bytes
    // when limit+1 reaches 0x1000. The host manages its own allocation.
    if (input.size()>0x7fffffffu) stringTooLong();
    uint32_t length=uint32_t(input.size());
    uint32_t limit=length<=15 ? 15u : std::max(22u,length|15u);
    return {std::string(input),limit};
}

// FUN_413c5050 (orig @ 0x413c5050)
// nl.bin · x86 0x413c5050–0x413c51f5
// UNSURE: При вставке исходная строка очищается. Указатель узла заменён индексом значения.
std::pair<Id,bool> Document::findOrMove(StoredString& key) {
    Tree& tree=nodes.at(frames.back()).members;
    auto at=tree.locate(key.bytes);
    if (at.equal) return {tree.links[at.equal].member,false};
    if (tree.links.size()-1==0x04924924u) treeTooLong();
    Id memberId=nodes.size();
    Link entry;
    entry.member=memberId;
    entry.key=std::move(key);
    key=StoredString{};  // +0x10 = 0, +0x14 = 15, bytes[0] = 0
    tree.linkAndBalance(at.parent,at.left,std::move(entry));
    nodes.emplace_back();
    return {memberId,true};
}

// FUN_41524f10 (orig @ 0x41524f10)
// nl.bin · x86 0x41524f10–0x41525141
// UNSURE: Проверены формула роста и заполнение. Выровненное выделение памяти заменено std::vector.
void Bits::growWords(uint32_t needed,uint32_t fill) {
    // Caller requests more words than fit in the current capacity.
    // With at least 0x400 DWORDs the guest adds 35 bytes and aligns to 32.
    auto next=growCapacity(limit,needed,0x3fffffffu);
    if (next>=0x3ffffff8u) throw std::bad_array_new_length();
    std::vector<uint32_t> replacement;
    replacement.reserve(next);
    replacement.resize(needed,fill);
    std::copy(words.begin(),words.end(),replacement.begin());
    words.swap(replacement);
    limit=next;
}

// FUN_412f0f50 (orig @ 0x412f0f50)
// nl.bin · x86 0x412f0f50–0x412f108a
// UNSURE: Рост массива 32-битных указателей на открытые контейнеры. В модели используются индексы.
size_t Document::growFrames(size_t at,Id value) {
    // At the two caller sites at==size. The body also copies a suffix.
    if (at>frames.size()) throw std::out_of_range("frame position");
    uint32_t needed=uint32_t(frames.size())+1u;
    auto next=growCapacity(frameLimit,needed,0x3fffffffu);
    if (next>=0x3ffffff8u) throw std::bad_array_new_length();
    std::vector<Id> replacement;
    replacement.reserve(next);
    replacement.insert(replacement.end(),frames.begin(),frames.begin()+at);
    replacement.push_back(value);
    replacement.insert(replacement.end(),frames.begin()+at,frames.end());
    frames.swap(replacement);
    frameLimit=next;
    return at;
}

}

// VA -> name -> status
// 0x412ae620 -> releasePending -> partial
// 0x412b6220 -> treeTooLong -> partial
// 0x412c5390 -> linkAndBalance -> restored
// 0x412cbf50 -> stringTooLong -> partial
// 0x413096e0 -> makePending -> partial
// 0x4130a840 -> allocateCString -> partial
// 0x4131bff0 -> makeCString -> partial
// 0x41327050 -> copyStoredString -> partial
// 0x413c5050 -> findOrMove -> partial
// 0x41524f10 -> growWords -> partial
// 0x412f0f50 -> growFrames -> partial
