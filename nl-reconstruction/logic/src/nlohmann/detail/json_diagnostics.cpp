#include "../../../headers/json_document.h"

namespace recovered::json_document {

// The three growth specializations use the same saturation and rounding.
// The model records the guest limit. Host allocation follows std::string.
static uint32_t textLimit(const StoredString& text,size_t growth) {
    if (growth>0x7fffffffu-text.bytes.size()) stringTooLong();
    auto required=uint32_t(text.bytes.size()+growth);
    return growCapacity(text.limit,required|15u,0x7fffffffu);
}

// FUN_412a7f70 (orig @ 0x412a7f70)
// nl.bin · x86 0x412a7f70–0x412a80ad
// UNSURE: Деление и знак для 32-битного кода. Выход представлен строкой модели.
std::string diagnostic::signedDecimal(int32_t value) {
    // 0xcccccccd followed by shift is division by ten. The negative path
    // negates in a register, so the magnitude of INT32_MIN is unsigned.
    uint32_t magnitude=value<0 ? 0u-uint32_t(value) : uint32_t(value);
    char digits[11];
    char* out=digits+sizeof(digits);
    do {
        *--out=char('0'+magnitude%10);
        magnitude/=10;
    } while (magnitude);
    if (value<0) *--out='-';
    return std::string(out,digits+sizeof(digits));
}

// FUN_412aba50 (orig @ 0x412aba50)
// nl.bin · x86 0x412aba50–0x412abbf3
// UNSURE: Объединение пяти фрагментов префикса. Параметры переданы в виде ограниченных строк.
std::string diagnostic::joinException(std::string_view prefix,std::string_view name,
        char separator,std::string_view number,std::string_view suffix) {
    Builder out(prefix.size()+name.size()+1+number.size()+suffix.size());
    out.add(prefix);
    out.add(name);
    appendCode(out,separator,number,suffix);
    return out.take();
}

// FUN_412abcd0 (orig @ 0x412abcd0)
// nl.bin · x86 0x412abcd0–0x412abe63
// UNSURE: Здесь склеиваются две C-строки. В модели переданы уже вычисленные длины.
std::string diagnostic::joinToken(std::string_view prefix,std::string_view tokenName) {
    Builder out(prefix.size()+tokenName.size());
    out.add(prefix);
    out.add(tokenName);
    return out.take();
}

// FUN_412b5500 (orig @ 0x412b5500)
// nl.bin · x86 0x412b5500–0x412b564f
// UNSURE: Разобран путь с одинаковым приростом и длиной копируемого текста. Реальный аллокатор не используется.
void diagnostic::Builder::growText(std::string_view extra) {
    // On these call sites the growth and the byte count are equal.
    uint32_t next=textLimit(text,extra.size());
    std::string result;
    result.reserve(next);
    result.append(text.bytes);
    result.append(extra);
    text={std::move(result),next};
}

// FUN_412bc730 (orig @ 0x412bc730)
// nl.bin · x86 0x412bc730–0x412bc846
// UNSURE: Преобразование без знака, включая 0. Исходный объект строки заменён std::string.
std::string diagnostic::unsignedDecimal(uint32_t value) {
    char digits[10];
    char* out=digits+sizeof(digits);
    do {
        uint32_t quotient=uint32_t((uint64_t(value)*0xcccccccdu)>>35);
        *--out=char('0'+value-quotient*10);
        value=quotient;
    } while (value);
    return std::string(out,digits+sizeof(digits));
}

// FUN_412bec10 (orig @ 0x412bec10)
// nl.bin · x86 0x412bec10–0x412bed48
// UNSURE: Символ, строка и C-строка добавляются к готовому буферу. Показан путь записи кода исключения.
void diagnostic::appendCode(Builder& out,char separator,std::string_view number,
                            std::string_view suffix) {
    out.add(separator);
    out.add(number);
    out.add(suffix);
}

// FUN_412c58d0 (orig @ 0x412c58d0)
// nl.bin · x86 0x412c58d0–0x412c5b5b
// UNSURE: Восстановлен текст out_of_range. Исключение и раскрутка стека не создаются.
std::string rangeError(unsigned code,std::string_view detail) {
    auto prefix=exceptionPrefix("out_of_range",code); // 0x4205a950
    diagnostic::Builder out(prefix.size()+detail.size());
    diagnostic::appendThree(out,prefix,{},detail);
    return out.take();
}

// FUN_412d0190 (orig @ 0x412d0190)
// nl.bin · x86 0x412d0190–0x412d02e8
// UNSURE: Добавление трёх строк в переданный объект. Для ошибки 406 средняя строка пуста.
void diagnostic::appendThree(Builder& out,std::string_view prefix,
                             std::string_view context,std::string_view message) {
    out.add(prefix);
    out.add(context);
    out.add(message);
}

// FUN_41312570 (orig @ 0x41312570)
// nl.bin · x86 0x41312570–0x413126aa
// UNSURE: Рост строки с добавлением одного байта. Нуль после него обеспечивает std::string.
void diagnostic::Builder::growCharacter(char c) {
    // 0x41312618 writes the character, followed by NUL at 0x4131261b.
    uint32_t next=textLimit(text,1);
    text.bytes.reserve(next);
    text.bytes.push_back(c);
    text.limit=next;
}

// FUN_4131a060 (orig @ 0x4131a060)
// nl.bin · x86 0x4131a060–0x4131a179
// UNSURE: У вызывающего кода длина немедленно сбрасывается. Здесь сохранена ёмкость без промежуточного изменения длины.
void diagnostic::Builder::reserveText(size_t growth) {
    // This specialization copies the existing terminator. On the observed
    // paths the caller resets the logical length immediately after reserving.
    text.limit=textLimit(text,growth);
    text.bytes.reserve(text.limit);
}

// FUN_4142fc20 (orig @ 0x4142fc20)
// nl.bin · x86 0x4142fc20–0x4142fd63
// UNSURE: Префикс и три фрагмента описания позиции. Сохранён порядок аргументов.
std::string diagnostic::joinPosition(std::string_view prefix,std::string_view line,
                                    std::string_view label,std::string_view column) {
    Builder out(prefix.size()+line.size()+label.size()+column.size());
    out.add(prefix);
    appendPosition(out,line,label,column);
    return out.take();
}

// FUN_4143be50 (orig @ 0x4143be50)
// nl.bin · x86 0x4143be50–0x4143bf95
// UNSURE: Номер строки, метка и номер столбца. Длины строк получены заранее.
void diagnostic::appendPosition(Builder& out,std::string_view line,
                                std::string_view label,std::string_view column) {
    out.add(line);
    out.add(label);
    out.add(column);
}

// FUN_41545370 (orig @ 0x41545370)
// nl.bin · x86 0x41545370–0x415454c4
// UNSURE: Последние три фрагмента текста ошибки. Память выделяет библиотека хоста.
void diagnostic::appendDetail(Builder& out,std::string_view separator,
                              std::string_view context,std::string_view message) {
    out.add(separator);
    out.add(context);
    out.add(message);
}

// FUN_4154c830 (orig @ 0x4154c830)
// nl.bin · x86 0x4154c830–0x4154c999
// UNSURE: Первые три фрагмента и передача остальных в 0x41545370. Выходом модели служит строка.
void diagnostic::appendParseMessage(Builder& out,std::string_view prefix,
        std::string_view kind,std::string_view position,std::string_view separator,
        std::string_view context,std::string_view message) {
    out.add(prefix);
    out.add(kind);
    out.add(position);
    appendDetail(out,separator,context,message);
}

// FUN_41586760 (orig @ 0x41586760)
// nl.bin · x86 0x41586760–0x415868a1
// UNSURE: Добавляются C-строка, строка заданной длины и символ. Символ используется также для пробела.
void diagnostic::appendQuoted(Builder& out,std::string_view label,std::string_view text,char last) {
    // The last character is a space for context and an apostrophe for input.
    out.add(label);
    out.add(text);
    out.add(last);
}

// FUN_415883a0 (orig @ 0x415883a0)
// nl.bin · x86 0x415883a0–0x41588473
// UNSURE: Вычисление длины и передача в 0x41586760. Прототип адаптирован.
std::string diagnostic::joinQuoted(std::string_view label,std::string_view text,char last) {
    Builder out(label.size()+text.size()+1);
    appendQuoted(out,label,text,last);
    return out.take();
}

// FUN_4158a080 (orig @ 0x4158a080)
// nl.bin · x86 0x4158a080–0x4158a1c3
// UNSURE: Описание лексической ошибки и последнего ввода. Прототип адаптирован.
std::string diagnostic::joinLastRead(std::string_view error,std::string_view label,
                                     std::string_view token,char last) {
    Builder out(error.size()+label.size()+token.size()+1);
    out.add(error);
    appendQuoted(out,label,token,last);
    return out.take();
}

}

// VA -> name -> status
// 0x412a7f70 -> signedDecimal -> restored
// 0x412aba50 -> joinException -> partial
// 0x412abcd0 -> joinToken -> partial
// 0x412b5500 -> growText -> partial
// 0x412bc730 -> unsignedDecimal -> restored
// 0x412bec10 -> appendCode -> partial
// 0x412c58d0 -> rangeError -> partial
// 0x412d0190 -> appendThree -> partial
// 0x41312570 -> growCharacter -> partial
// 0x4131a060 -> reserveText -> partial
// 0x4142fc20 -> joinPosition -> partial
// 0x4143be50 -> appendPosition -> partial
// 0x41545370 -> appendDetail -> partial
// 0x4154c830 -> appendParseMessage -> partial
// 0x41586760 -> appendQuoted -> partial
// 0x415883a0 -> joinQuoted -> partial
// 0x4158a080 -> joinLastRead -> partial
