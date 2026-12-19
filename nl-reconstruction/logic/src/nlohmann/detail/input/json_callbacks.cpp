#include "../../../../headers/json_reader_state.h"

namespace recovered::json_document {

// FUN_41587bc0 (orig @ 0x41587bc0)
// nl.bin · x86 0x41587bc0–0x41587d5b
// UNSURE: Инициализация приёмника и первого бита. Копирование и владение объектом обратного вызова адаптированы.
void FilteredReader::initializeFilteredReader() {
    // At depth zero, a scalar is eligible before the first container opens.
    discarded.kind=Kind::Discarded;
    containers.pushBit(true);
}

// FUN_4158fcb0 (orig @ 0x4158fcb0)
// nl.bin · x86 0x4158fcb0–0x4158fe0b
// UNSURE: Видна очистка временного значения, объекта вызова и трёх буферов. В модели используются владельцы C++.
void FilteredReader::releaseFilteredReader() {
    // The guest owns the callback copy, the sentinel and three buffers.
    // The host borrows accept and destroys its own storage using RAII.
    discarded=Node{};
    keys=Bits{};
    containers=Bits{};
    result.document.frames={};
    result.document.frameLimit=0;
}

// Factored from seven near-identical generated specializations. Each prepares
// its value only when the current decision bit is set. A callback for a scalar
// happens before testing whether its parent has a live result slot.
Id FilteredReader::store(Node value,bool skipCallback) {
    auto& doc=result.document;
    if (!skipCallback && !accept(depth(),Event::Value,value,doc)) return missing;
    if (doc.frames.empty()) return doc.place(std::move(value));
    const auto id=parent();
    if (id==missing) return missing;
    if (doc.nodes[id].kind==Kind::Array) {
        if (doc.arrayFull())
            return doc.growMovedValue(doc.nodes[id].elements.size(),std::move(value));
        return doc.place(std::move(value));
    }
    // A key decision is consumed only on this path. Dropping a scalar before
    // reaching its parent can leave a placeholder with tag 9 in the object.
    if (!keys.count) throw std::logic_error("missing key decision");
    const bool keep=keys.get(keys.count-1);
    keys.eraseBit(keys.count-1);
    return keep ? doc.place(std::move(value)) : missing;
}

// FUN_41586e20 (orig @ 0x41586e20)
// nl.bin · x86 0x41586e20–0x41587166
// UNSURE: При открытии объекта или массива отдельная проверка значения пропускается. Результат с указателем заменён индексом.
Id FilteredReader::putFilteredContainer(Kind kind,bool skipCallback) {
    if (!enabled()) return missing;
    return store(initialValue(kind),skipCallback);
}

// FUN_4157a7f0 (orig @ 0x4157a7f0)
// nl.bin · x86 0x4157a7f0–0x4157ab36
// UNSURE: Знаковое 64-битное значение с тегом 5. Общие ветви условного сохранения вынесены в store.
Id FilteredReader::putFilteredSigned(int64_t input,bool skipCallback) {
    if (!enabled()) return missing;
    Node value;
    value.kind=Kind::Signed;
    value.negative=input;
    return store(std::move(value),skipCallback);
}

// FUN_4157b880 (orig @ 0x4157b880)
// nl.bin · x86 0x4157b880–0x4157bbc6
// UNSURE: Число double с тегом 7. Пользовательское изменение значения не моделируется.
Id FilteredReader::putFilteredReal(double input,bool skipCallback) {
    if (!enabled()) return missing;
    Node value;
    value.kind=Kind::Real;
    value.real=input;
    return store(std::move(value),skipCallback);
}

// FUN_41587620 (orig @ 0x41587620)
// nl.bin · x86 0x41587620–0x41587966
// UNSURE: Беззнаковое 64-битное значение с тегом 6. Пара результата представлена индексом.
Id FilteredReader::putFilteredUnsigned(uint64_t input,bool skipCallback) {
    if (!enabled()) return missing;
    Node value;
    value.kind=Kind::Unsigned;
    value.positive=input;
    return store(std::move(value),skipCallback);
}

// FUN_4157acb0 (orig @ 0x4157acb0)
// nl.bin · x86 0x4157acb0–0x4157aff6
// UNSURE: Логическое значение с тегом 4. Показаны ветви текстового парсера.
Id FilteredReader::putFilteredBoolean(bool input,bool skipCallback) {
    if (!enabled()) return missing;
    Node value;
    value.kind=Kind::Boolean;
    value.flag=input;
    return store(std::move(value),skipCallback);
}

// FUN_4157d5f0 (orig @ 0x4157d5f0)
// nl.bin · x86 0x4157d5f0–0x4157d946
// UNSURE: Строка копируется перед событием 5. Освобождение памяти передано объекту C++.
Id FilteredReader::putFilteredString(std::string_view input,bool skipCallback) {
    if (!enabled()) return missing;
    Node value;
    value.kind=Kind::String;
    value.bytes=copyStoredString(input).bytes;
    return store(std::move(value),skipCallback);
}

// FUN_4158b3f0 (orig @ 0x4158b3f0)
// nl.bin · x86 0x4158b3f0–0x4158b736
// UNSURE: Нулевой тег перед событием 5. Возврат представлен индексом.
Id FilteredReader::putFilteredNull(bool skipCallback) {
    if (!enabled()) return missing;
    return store(Node{},skipCallback);
}

// FUN_415868b0 (orig @ 0x415868b0)
// nl.bin · x86 0x415868b0–0x41586a8e
// UNSURE: Ключ передаётся обработчику в копии. Вставка использует исходный ключ. Изменяемый ABI не повторён.
bool FilteredReader::filterKey() {
    auto& doc=result.document;
    Node keyCopy;
    keyCopy.kind=Kind::String;
    keyCopy.bytes=copyStoredString(lexer.decoded).bytes;
    const bool keep=accept(depth(),Event::Key,keyCopy,doc);
    keys.pushBit(keep);
    if (keep && parent()!=missing) {
        // Lookup uses the original token even though the predicate saw a copy.
        doc.member=doc.findOrInsert(lexer.decoded).first;
        doc.nodes[doc.member]=discarded;
    }
    return true;
}

// FUN_41587e30 (orig @ 0x41587e30)
// nl.bin · x86 0x41587e30–0x41587feb
// UNSURE: Отклонённый массив удаляется с конца массива-родителя. Если родитель объект, остаётся тег 9.
bool FilteredReader::finishFilteredArray() {
    auto& doc=result.document;
    bool keep=true;
    const Id id=parent();
    if (id!=missing) {
        keep=accept(depth()-1,Event::ArrayEnd,doc.nodes[id],doc);
        if (!keep) doc.nodes[id]=discarded;
    }
    popFrame();
    // An object parent retains the tag. A direct array parent drops the tail.
    if (!keep && parent()!=missing && doc.nodes[parent()].kind==Kind::Array)
        doc.nodes[parent()].elements.pop_back();
    return true;
}

bool FilteredReader::scalar(unsigned tokenId,bool) {
    switch (tokenId) {
    case json_machine::True: case json_machine::False:
        putFilteredBoolean(tokenId==json_machine::True); break;
    case json_machine::Null: putFilteredNull(); break;
    case json_machine::Signed: putFilteredSigned(lexer.numbers.negative); break;
    case json_machine::Unsigned: putFilteredUnsigned(lexer.numbers.positive); break;
    case json_machine::Real: putFilteredReal(lexer.numbers.real); break;
    case json_machine::String: putFilteredString(lexer.decoded); break;
    default: return false;
    }
    return true; // Rejection skips storage, never the parser grammar.
}

Parsed readFiltered(std::string_view input,const Predicate& accept,
                    bool strict,bool comments) {
    if (!accept) return readDocument(input,strict,comments);
    FilteredReader reader(input,comments,accept);
    Parsed parsed=runReader(reader,strict,true);
    reader.releaseFilteredReader();
    return parsed;
}

} // namespace recovered::json_document

// VA -> name -> status
// 0x4157a7f0 -> putFilteredSigned -> partial
// 0x4157acb0 -> putFilteredBoolean -> partial
// 0x4157b880 -> putFilteredReal -> partial
// 0x4157d5f0 -> putFilteredString -> partial
// 0x415868b0 -> filterKey -> partial
// 0x41586e20 -> putFilteredContainer -> partial
// 0x41587620 -> putFilteredUnsigned -> partial
// 0x41587bc0 -> initializeFilteredReader -> partial
// 0x41587e30 -> finishFilteredArray -> partial
// 0x4158b3f0 -> putFilteredNull -> partial
// 0x4158fcb0 -> releaseFilteredReader -> partial
