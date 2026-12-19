#include "../../../headers/json_document.h"

namespace recovered::json_document {

// Common path in eight specializations. The caller has an active array and
// chooses a position from 0 to size. The native representation uses 16-byte
// values. Moving an index transfers the same logical owner in this model.
Id Document::growAndInsert(size_t position,Node value) {
    Id parent=frames.back();
    const auto& original=nodes.at(parent);
    const auto& old=original.elements;
    if (position>old.size()) throw std::out_of_range("array position");
    uint32_t needed=uint32_t(old.size())+1u;
    uint32_t next=growCapacity(original.arrayLimit,needed,0x0fffffffu);
    // Aligned allocations of at least 0x1000 bytes need 35 extra bytes on x86.
    if (next>=0x0ffffffeu) throw std::bad_array_new_length();
    std::vector<Id> replacement;
    replacement.reserve(next);
    replacement.resize(needed);
    const Id id=nodes.size();
    replacement[position]=id;
    std::copy_n(old.begin(),position,replacement.begin());
    std::copy(old.begin()+position,old.end(),replacement.begin()+position+1);
    // x86 nulls each source tag and payload before retiring the old buffer.
    // No original reference survives a possible reallocation of nodes here.
    nodes.push_back(std::move(value));
    nodes[parent].elements.swap(replacement);
    nodes[parent].arrayLimit=next;
    return id;
}

// FUN_4132a4a0 (orig @ 0x4132a4a0)
// nl.bin · x86 0x4132a4a0–0x4132a75b
// UNSURE: Вставка готового значения при расширении массива. Вместо указателей на перемещённые значения используются индексы.
Id Document::growMovedValue(size_t position,Node value) {
    // The guest transfers the ready value before retiring the old buffer.
    return growAndInsert(position,std::move(value));
}

// FUN_41543630 (orig @ 0x41543630)
// nl.bin · x86 0x41543630–0x415438eb
// UNSURE: Вставка в массив, тег 4 и один байт. Перенос значений показан через индексы. Освобождение памяти и раскрутка стека адаптированы.
Id Document::growBoolean(size_t position,bool input) {
    Node value;
    value.kind=Kind::Boolean;
    value.flag=input;
    return growAndInsert(position,std::move(value));
}

// FUN_415463a0 (orig @ 0x415463a0)
// nl.bin · x86 0x415463a0–0x4154669b
// UNSURE: Вставка в массив, тег 3 и копия строки. Перенос значений показан через индексы. Освобождение памяти и раскрутка стека адаптированы.
Id Document::growString(size_t position,std::string_view input) {
    Node value;
    value.kind=Kind::String;
    value.bytes=copyStoredString(input).bytes;
    return growAndInsert(position,std::move(value));
}

// FUN_4154b000 (orig @ 0x4154b000)
// nl.bin · x86 0x4154b000–0x4154b2bb
// UNSURE: Вставка в массив, тег 6 и два слова. Перенос значений показан через индексы. Освобождение памяти и раскрутка стека адаптированы.
Id Document::growUnsigned(size_t position,uint64_t input) {
    Node value;
    value.kind=Kind::Unsigned;
    value.positive=input;
    return growAndInsert(position,std::move(value));
}

// FUN_4154b480 (orig @ 0x4154b480)
// nl.bin · x86 0x4154b480–0x4154b72b
// UNSURE: Вставка в массив, тег 0 и пустой указатель. Перенос значений показан через индексы. Освобождение памяти и раскрутка стека адаптированы.
Id Document::growNull(size_t position) {
    Node value;
    value.kind=Kind::Null;
    return growAndInsert(position,std::move(value));
}

// FUN_4154c570 (orig @ 0x4154c570)
// nl.bin · x86 0x4154c570–0x4154c82b
// UNSURE: Вставка в массив, тег 5 и два слова. Перенос значений показан через индексы. Освобождение памяти и раскрутка стека адаптированы.
Id Document::growSigned(size_t position,int64_t input) {
    Node value;
    value.kind=Kind::Signed;
    value.negative=input;
    return growAndInsert(position,std::move(value));
}

// FUN_4154ef50 (orig @ 0x4154ef50)
// nl.bin · x86 0x4154ef50–0x4154f1fb
// UNSURE: Вставка в массив, тег 7 и double. Перенос значений показан через индексы. Освобождение памяти и раскрутка стека адаптированы.
Id Document::growReal(size_t position,double input) {
    Node value;
    value.kind=Kind::Real;
    value.real=input;
    return growAndInsert(position,std::move(value));
}

// FUN_41551970 (orig @ 0x41551970)
// nl.bin · x86 0x41551970–0x41551c1b
// UNSURE: Вставка в массив, тег 8 и копия двоичного значения. Перенос значений показан через индексы. Освобождение памяти и раскрутка стека адаптированы.
Id Document::growBinary(size_t position,std::string_view bytes,bool hasSubtype,uint64_t subtype) {
    return growAndInsert(position,copyBinary(bytes,hasSubtype,subtype));
}

// FUN_41554480 (orig @ 0x41554480)
// nl.bin · x86 0x41554480–0x4155473b
// UNSURE: Вставка в массив, тип из аргумента и вызов initialValue. Перенос значений показан через индексы. Освобождение памяти и раскрутка стека адаптированы.
Id Document::growContainer(size_t position,Kind kind) {
    return growAndInsert(position,initialValue(kind));
}

}

// VA -> name -> status
// 0x4132a4a0 -> growMovedValue -> partial
// 0x41543630 -> growBoolean -> partial
// 0x415463a0 -> growString -> partial
// 0x4154b000 -> growUnsigned -> partial
// 0x4154b480 -> growNull -> partial
// 0x4154c570 -> growSigned -> partial
// 0x4154ef50 -> growReal -> partial
// 0x41551970 -> growBinary -> partial
// 0x41554480 -> growContainer -> partial
