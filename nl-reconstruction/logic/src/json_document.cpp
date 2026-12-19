#include "../headers/json_document.h"

namespace recovered::json_document {

static const char* diagnosticText(VA32 address) {
    switch (address) {
    case 0x421778cc: return "invalid number; expected '+', '-', or digit after exponent";
    case 0x42177bd8: return "invalid string: control character U+0009 (HT) must be escaped to \\u0009 or \\t";
    case 0x42177cf9: return "invalid string: '\\u' must be followed by 4 hex digits";
    case 0x4217860d: return "invalid string: control character U+000D (CR) must be escaped to \\u000D or \\r";
    case 0x42178a86: return "invalid number; expected digit after exponent sign";
    case 0x42178ab9: return "invalid BOM; must be 0xEF 0xBB 0xBF if given";
    case 0x42178b02: return "invalid string: control character U+000A (LF) must be escaped to \\u000A or \\n";
    case 0x42178c58: return "invalid literal";
    case 0x42178d47: return "invalid string: forbidden character after backslash";
    case 0x42179002: return "invalid string: control character U+000C (FF) must be escaped to \\u000C or \\f";
    case 0x4217917d: return "invalid string: ill-formed UTF-8 byte";
    case 0x421791a3: return "invalid string: missing closing quote";
    case 0x4217a536: return "invalid string: control character U+0008 (BS) must be escaped to \\u0008 or \\b";
    case 0x4217a757: return "invalid string: surrogate U+D800..U+DBFF must be followed by U+DC00..U+DFFF";
    case 0x4217a7a3: return "invalid string: surrogate U+DC00..U+DFFF must follow U+D800..U+DBFF";
    case 0x4217a7f8: return "invalid string: control character U+001F (US) must be escaped to \\u001F";
    case 0x4217a840: return "invalid string: control character U+000F (SI) must be escaped to \\u000F";
    case 0x4217a8d1: return "invalid string: control character U+001E (RS) must be escaped to \\u001E";
    case 0x4217a919: return "invalid string: control character U+000E (SO) must be escaped to \\u000E";
    case 0x4217a969: return "invalid string: control character U+001D (GS) must be escaped to \\u001D";
    case 0x4217a9b5: return "invalid string: control character U+001C (FS) must be escaped to \\u001C";
    case 0x4217a9fd: return "invalid string: control character U+001B (ESC) must be escaped to \\u001B";
    case 0x4217aa46: return "invalid string: control character U+000B (VT) must be escaped to \\u000B";
    case 0x4217aa8e: return "invalid string: control character U+001A (SUB) must be escaped to \\u001A";
    case 0x4217abf4: return "invalid string: control character U+0019 (EM) must be escaped to \\u0019";
    case 0x4217ac3c: return "invalid string: control character U+0018 (CAN) must be escaped to \\u0018";
    case 0x4217ac85: return "invalid string: control character U+0017 (ETB) must be escaped to \\u0017";
    case 0x4217acce: return "invalid string: control character U+0007 (BEL) must be escaped to \\u0007";
    case 0x4217ad17: return "invalid string: control character U+0016 (SYN) must be escaped to \\u0016";
    case 0x4217ad60: return "invalid string: control character U+0006 (ACK) must be escaped to \\u0006";
    case 0x4217ada9: return "invalid string: control character U+0015 (NAK) must be escaped to \\u0015";
    case 0x4217adf2: return "invalid string: control character U+0005 (ENQ) must be escaped to \\u0005";
    case 0x4217ae3b: return "invalid string: control character U+0014 (DC4) must be escaped to \\u0014";
    case 0x4217ae84: return "invalid string: control character U+0004 (EOT) must be escaped to \\u0004";
    case 0x4217aee6: return "invalid string: control character U+0013 (DC3) must be escaped to \\u0013";
    case 0x4217af2f: return "invalid string: control character U+0003 (ETX) must be escaped to \\u0003";
    case 0x4217afb0: return "invalid string: control character U+0012 (DC2) must be escaped to \\u0012";
    case 0x4217aff9: return "invalid string: control character U+0002 (STX) must be escaped to \\u0002";
    case 0x4217b0a0: return "invalid string: control character U+0011 (DC1) must be escaped to \\u0011";
    case 0x4217b0e9: return "invalid string: control character U+0001 (SOH) must be escaped to \\u0001";
    case 0x4217b132: return "invalid string: control character U+0010 (DLE) must be escaped to \\u0010";
    case 0x4217b17b: return "invalid string: control character U+0000 (NUL) must be escaped to \\u0000";
    case 0x4217b8bf: return "invalid comment; missing closing '*/'";
    case 0x4217b8e5: return "invalid comment; expecting '/' or '*' after '/'";
    case 0x4217b915: return "invalid number; expected digit after '.'";
    case 0x4217b93e: return "invalid number; expected digit after '-'";
    default: return "unknown token";
    }
}

// FUN_412ff650 (orig @ 0x412ff650)
// nl.bin · x86 0x412ff650–0x412ff723
// UNSURE: Структура префикса видна в константах и аргументах. Текст сверен в эмуляции, строка возвращается по значению.
std::string exceptionPrefix(std::string_view name,unsigned code) {
    auto number=diagnostic::signedDecimal(static_cast<int32_t>(code));
    return diagnostic::joinException("[json.exception.",name,'.',number,"] ");
}

// FUN_41312160 (orig @ 0x41312160)
// nl.bin · x86 0x41312160–0x413122d1
// UNSURE: Сравнение ключей и результат вставки восстановлены. В красно-чёрном дереве ссылки представлены индексами.
std::pair<Id,bool> Document::findOrInsert(std::string_view key) {
    // Compare the common prefix, then lengths. An equal key reuses its node.
    // The original returns a link and a flag. The model exposes the member Id.
    Tree& tree=nodes.at(frames.back()).members;
    auto at=tree.locate(key);
    if (at.equal) return {tree.links[at.equal].member,false};
    if (tree.links.size()-1==0x04924924u) treeTooLong();
    Id memberId=nodes.size();
    auto pending=makePending(key,memberId);
    Link entry=std::move(pending.value);
    pending.owned=false;
    pending.releasePending();
    tree.linkAndBalance(at.parent,at.left,std::move(entry));
    nodes.emplace_back();
    return {memberId,true};
}

// FUN_41517ff0 (orig @ 0x41517ff0)
// nl.bin · x86 0x41517ff0–0x41517ff9
// UNSURE: Текст исключения виден в образе. Тип исключения выведен по вызывающей функции.
[[noreturn]] void tooManyBits() {
    // Diagnostic literal at 0x42178e16.
    throw std::length_error("vector<bool> too long");
}

// FUN_415238d0 (orig @ 0x415238d0)
// nl.bin · x86 0x415238d0–0x41523a5c
// UNSURE: Перенос битов и проверка переполнения восстановлены. Ёмкость отслеживается явно, памятью управляет std::vector.
uint32_t Bits::openGap(uint32_t at, uint32_t n) {
    // In x86: at = 8 * (wordAddress - beginAddress) + bitInWord.
    // Precondition in the model: at <= count.
    if (!n) return at;
    if (n > 0x7fffffffu-count) tooManyBits();
    uint32_t old=count;
    const auto needed=(count+n+31u)/32u;
    if (needed>limit) growWords(needed,0);
    else words.resize(needed,0);
    count += n;
    // Shift from the end. The caller initializes the gap.
    for (uint32_t i=old; i>at; --i) set(i-1+n,get(i-1));
    return at;
}

// FUN_415467e0 (orig @ 0x415467e0)
// nl.bin · x86 0x415467e0–0x4154694b
// UNSURE: Разобраны корень, элемент массива и поле объекта. Адрес результата заменён индексом.
Id Document::putContainer(Kind kind) {
    if (arrayFull()) return growContainer(nodes[frames.back()].elements.size(),kind);
    // Root is at +0, open containers at +4..+0xc, active member at +0x10.
    // place() shares these three destinations with the seven value writers.
    return place(initialValue(kind));
}

// FUN_41546970 (orig @ 0x41546970)
// nl.bin · x86 0x41546970–0x41546adb
// UNSURE: Тег 6 и 64-битное значение. Вставка при расширении и разрушение заменённого объекта адаптированы.
Id Document::putUnsigned(uint64_t input) {
    if (arrayFull()) return growUnsigned(nodes[frames.back()].elements.size(),input);
    Node value;
    value.kind=Kind::Unsigned;
    value.positive=input;
    // place() selects the root, appends an array element or replaces a member.
    return place(std::move(value));
}

// FUN_41546b80 (orig @ 0x41546b80)
// nl.bin · x86 0x41546b80–0x41546cd6
// UNSURE: Данные, подтип и флаг копируются отдельно. Выравнивание больших буферов адаптировано.
Node copyBinary(std::string_view bytes,bool hasSubtype,uint64_t subtype) {
    Node value;
    value.kind=Kind::Binary;
    value.bytes.assign(bytes);
    value.subtype=subtype; // two DWORDs even when the flag is false
    value.hasSubtype=hasSubtype;
    return value;
}

// FUN_41546ce0 (orig @ 0x41546ce0)
// nl.bin · x86 0x41546ce0–0x41546e4b
// UNSURE: Тег 4 и один байт полезного значения. В модели вход имеет тип bool.
Id Document::putBoolean(bool input) {
    if (arrayFull()) return growBoolean(nodes[frames.back()].elements.size(),input);
    Node value;
    value.kind=Kind::Boolean;
    value.flag=input;
    // place() selects the root, appends an array element or replaces a member.
    return place(std::move(value));
}

// FUN_41548400 (orig @ 0x41548400)
// nl.bin · x86 0x41548400–0x41548535
// UNSURE: Восстановлены ветви таблицы инициализации. Незаписываемые старшие байты обнулены в модели.
Node initialValue(Kind kind) {
    // Table at 0x41548538. The original constructor initializes just the
    // payload. The calling code writes the type byte before this operation.
    Node node;
    node.kind=kind;
    switch (kind) {
    case Kind::Object:
        // 8-byte tree header, 0x38-byte sentinel, flag word 0x0101 at +0xc.
        node.members.initialize();
        break;
    case Kind::Array: node.elements.clear(); break; // three null pointers
    case Kind::String: node.bytes=allocateCString("").bytes; break;  // 0x4217f180
    case Kind::Boolean: node.flag=false; break;
    case Kind::Signed: node.negative=0; break;
    case Kind::Unsigned: node.positive=0; break;
    case Kind::Real: node.real=0; break;
    case Kind::Binary: // 0x20 bytes, subtype at +0x10 and presence flag at +0x18.
        node.bytes.clear();
        node.hasSubtype=false;
        node.subtype=0;
        break;
    default: break; // original default clears the low pointer word
    }
    return node;
}

// FUN_4154a4a0 (orig @ 0x4154a4a0)
// nl.bin · x86 0x4154a4a0–0x4154a5eb
// UNSURE: Тег 0. Неактивные поля модели обнулены.
Id Document::putNull() {
    if (arrayFull()) return growNull(nodes[frames.back()].elements.size());
    Node value;
    value.kind=Kind::Null;
    // place() selects the root, appends an array element or replaces a member.
    return place(std::move(value));
}

// FUN_4154b9b0 (orig @ 0x4154b9b0)
// nl.bin · x86 0x4154b9b0–0x4154bb3b
// UNSURE: Тег 3. Содержимое хранится в строке модели без имитации исходного аллокатора.
Id Document::putString(std::string_view input) {
    if (arrayFull()) return growString(nodes[frames.back()].elements.size(),input);
    Node value;
    value.kind=Kind::String;
    value.bytes=copyStoredString(input).bytes;
    // place() selects the root, appends an array element or replaces a member.
    return place(std::move(value));
}

// FUN_41550080 (orig @ 0x41550080)
// nl.bin · x86 0x41550080–0x4155020b
// UNSURE: Объект создаётся через 0x41546b80. Размеры и управление ресурсами заменены типами модели.
Id Document::putBinary(std::string_view bytes,bool hasSubtype,uint64_t subtype) {
    if (arrayFull()) return growBinary(nodes[frames.back()].elements.size(),bytes,hasSubtype,subtype);
    // 0x41546b80 copies the source; the source buffer remains owned by the caller.
    return place(copyBinary(bytes,hasSubtype,subtype));
}

// FUN_41553b30 (orig @ 0x41553b30)
// nl.bin · x86 0x41553b30–0x41553c9b
// UNSURE: Тег 5 и 64-битное значение. Управление памятью и исключения адаптированы.
Id Document::putSigned(int64_t input) {
    if (arrayFull()) return growSigned(nodes[frames.back()].elements.size(),input);
    Node value;
    value.kind=Kind::Signed;
    value.negative=input;
    // place() selects the root, appends an array element or replaces a member.
    return place(std::move(value));
}

// FUN_41554ee0 (orig @ 0x41554ee0)
// nl.bin · x86 0x41554ee0–0x4155504b
// UNSURE: Тег 7. Сохраняются восемь байтов значения double.
Id Document::putReal(double input) {
    if (arrayFull()) return growReal(nodes[frames.back()].elements.size(),input);
    Node value;
    value.kind=Kind::Real;
    value.real=input;
    // place() selects the root, appends an array element or replaces a member.
    return place(std::move(value));
}

// FUN_4157a6e0 (orig @ 0x4157a6e0)
// nl.bin · x86 0x4157a6e0–0x4157a7b7
// UNSURE: В модели передан bool вместо указателя на один байт. Увеличение ёмкости адаптировано.
void Bits::pushBit(bool value) {
    // 0x4157a70e reserves exactly one bit at the current end.
    uint32_t position=openGap(count,1);
    set(position,value);
}

// FUN_4157c470 (orig @ 0x4157c470)
// nl.bin · x86 0x4157c470–0x4157c7ab
// UNSURE: Собран текст сообщения. Объект исключения и обработка стека не воспроизведены.
std::string parseError(unsigned code,const Lexer& lexer,std::string_view detail) {
    auto prefix=exceptionPrefix("parse_error",code);
    auto position=formatPosition(lexer.line,lexer.column);
    diagnostic::Builder out(prefix.size()+position.size()+13+detail.size());
    diagnostic::appendParseMessage(out,prefix,"parse error",position,": ",{},detail);
    return out.take();
}

// FUN_4157d960 (orig @ 0x4157d960)
// nl.bin · x86 0x4157d960–0x4157da93
// UNSURE: Порядок строки и столбца подтверждён разбором вызовов. Прототип адаптирован.
std::string formatPosition(uint32_t line,uint32_t column) {
    // The stored line counts LF bytes, while column is already the reported value.
    return diagnostic::joinPosition(" at line ",diagnostic::unsignedDecimal(line+1),
                                    ", column ",diagnostic::unsignedDecimal(column));
}

// FUN_41582640 (orig @ 0x41582640)
// nl.bin · x86 0x41582640–0x41582bf3
// UNSURE: Использованы строки из двух таблиц токенов. Преобразование временных строк и исключения упрощены.
std::string syntaxMessage(const Lexer& lexer,unsigned actual,unsigned expected,
                          std::string_view context) {
    // Two distinct token-name tables from 0x420a035c and 0x420a02e8.
    static constexpr const char* unexpected[] = {
        "<uninitialized>",
        "true literal",
        "false literal",
        "null literal",
        "string literal",
        "number literal",
        "number literal",
        "number literal",
        "'['",
        "'{'",
        "']'",
        "'}'",
        "':'",
        "','",
        "unknown token",
        "end of input",
        "'[', '{', or a literal"
    };
    static constexpr const char* wanted[] = {
        "",
        "true literal",
        "false literal",
        "null literal",
        "string literal",
        "number literal",
        "number literal",
        "number literal",
        "'['",
        "'{'",
        "']'",
        "'}'",
        "':'",
        "','",
        "<parse error>",
        "end of input",
        "'[', '{', or a literal"
    };
    diagnostic::Builder message;
    message.add("syntax error ");
    if (!context.empty()) {
        diagnostic::Builder part(context.size()+15);
        diagnostic::appendQuoted(part,"while parsing ",context,' ');
        message.add(part.text.bytes);
    }
    message.add("- ");
    if (actual==json_machine::Error) {
        message.add(diagnostic::joinLastRead(diagnosticText(lexer.diagnostic),"; last read: '",
                                             lexer.diagnosticToken(),char(39)));
    } else {
        message.add(diagnostic::joinToken("unexpected ",actual<=16 ? unexpected[actual] : "unknown token"));
    }
    if (expected)
        message.add(diagnostic::joinToken("; expected ",expected<=16 ? wanted[expected] : "unknown token"));
    return message.take();
}

// FUN_41587170 (orig @ 0x41587170)
// nl.bin · x86 0x41587170–0x41587328
// UNSURE: Возвращаемый итератор представлен индексом. Входом служит допустимая позиция.
uint32_t Bits::eraseBit(uint32_t at) {
    // Precondition: at < count. The parser removes count-1.
    for (uint32_t i=at+1;i<count;++i) set(i-1,get(i));
    if (!count) tooManyBits();
    --count;
    words.resize((count+31u)/32u);
    if (unsigned used=count%32) words.back() &= (1u<<used)-1u;
    // Original return is the iterator at the same position in the shorter sequence.
    return at;
}

// Adaptation for tests and offline reading. No independent entry point in nl.bin.
// The normal parser stores token at +0x28 and uses +0x30 for the lexer.
struct Reader {
    Lexer lexer;
    Parsed result;
    Bits nesting;
    unsigned token=0;

    Reader(std::string_view input,bool comments):lexer(input,comments) {}
    unsigned next(){ return lexer.next(); }
    void push(bool array){ nesting.pushBit(array); }
    bool top() const { return nesting.get(nesting.count-1); }
    void pop(){ nesting.eraseBit(nesting.count-1); }
    bool empty() const { return !nesting.count; }
    bool finite() const { return std::isfinite(lexer.numbers.real); }
    bool key(bool) {
        auto& doc=result.document;
        doc.member=doc.findOrInsert(lexer.decoded).first;
        return true;
    }
    bool begin(bool array,bool) {
        auto& doc=result.document;
        Id id=doc.putContainer(array ? Kind::Array : Kind::Object);
        if (doc.frames.size()==doc.frameLimit) doc.growFrames(doc.frames.size(),id);
        else doc.frames.push_back(id);
        return true;
    }
    bool finish(bool,bool) {
        result.document.frames.pop_back();
        return true;
    }
    bool scalar(unsigned t,bool) {
        auto& doc=result.document;
        switch (t) {
        case json_machine::True: case json_machine::False:
            doc.putBoolean(t==json_machine::True); break;
        case json_machine::Null: doc.putNull(); break;
        case json_machine::String: doc.putString(lexer.decoded); break;
        case json_machine::Unsigned: doc.putUnsigned(lexer.numbers.positive); break;
        case json_machine::Signed: doc.putSigned(lexer.numbers.negative); break;
        case json_machine::Real: doc.putReal(lexer.numbers.real); break;
        default: return false;
        }
        return true;
    }
    bool error(unsigned code,unsigned expected) {
        if (result.errorCode) return false;
        result.errorCode=code;
        result.expected=expected;
        result.actual=token;
        result.diagnostic=lexer.diagnostic;
        result.bytesRead=lexer.bytesRead;
        result.line=lexer.line+1;
        result.column=lexer.column;
        if (code==406) {
            auto detail=diagnostic::joinQuoted("number overflow parsing '",lexer.diagnosticToken(),char(39));
            result.message=rangeError(406,detail);
            return false;
        }
        std::string_view context="value";
        if (expected==json_machine::Colon) context="object separator";
        if (expected==json_machine::String) context="object key";
        if (expected==json_machine::CloseArray) context="array";
        if (expected==json_machine::CloseObject) context="object";
        auto detail=syntaxMessage(lexer,token,expected,context);
        result.message=parseError(code,lexer,detail);
        return false;
    }
};

Parsed readDocument(std::string_view input,bool strict,bool comments) {
    Reader reader(input,comments);
    reader.token=reader.next();
    // Mirrors dispatchReaderTokens at 0x4158d780. The adapter retains the
    // first error and its position even if additional tokens remain.
    bool parsed=json_machine::parse(reader,false);
    if (parsed && strict) {
        reader.token=reader.next();
        if (reader.token!=json_machine::End) reader.error(101,json_machine::End);
    }
    auto& result=reader.result;
    if (result.ok()) {
        result.bytesRead=reader.lexer.bytesRead;
        result.line=reader.lexer.line+1;
        result.column=reader.lexer.column;
        result.actual=reader.token;
    } else {
        result.document=Document{};
        result.document.nodes[0].kind=Kind::Discarded;
    }
    return std::move(result);
}

}

// VA -> name -> status
// 0x412ff650 -> exceptionPrefix -> partial
// 0x41312160 -> findOrInsert -> partial
// 0x41517ff0 -> tooManyBits -> partial
// 0x415238d0 -> openGap -> partial
// 0x415467e0 -> putContainer -> partial
// 0x41546970 -> putUnsigned -> partial
// 0x41546b80 -> copyBinary -> partial
// 0x41546ce0 -> putBoolean -> partial
// 0x41548400 -> initialValue -> partial
// 0x4154a4a0 -> putNull -> partial
// 0x4154b9b0 -> putString -> partial
// 0x41550080 -> putBinary -> partial
// 0x41553b30 -> putSigned -> partial
// 0x41554ee0 -> putReal -> partial
// 0x4157a6e0 -> pushBit -> restored
// 0x4157c470 -> parseError -> partial
// 0x4157d960 -> formatPosition -> restored
// 0x41582640 -> syntaxMessage -> partial
// 0x41587170 -> eraseBit -> restored
