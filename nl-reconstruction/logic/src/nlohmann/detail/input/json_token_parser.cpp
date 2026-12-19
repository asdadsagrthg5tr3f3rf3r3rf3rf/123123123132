#include "../../../../headers/exports.h"
#include "../../../../headers/globals.h"
#include "../../../../headers/json_machine.h"

namespace recovered::json_token_parser {
// UNSURE: analytical names, not original symbols. s represents pseudocode operations.

// FUN_41548ea0 (orig @ 0x41548ea0)
// nl.bin · x86 0x41548ea0–0x41548fc9
// UNSURE: Ветви лексера и обработчики проверены по x86. Буферы, преобразование чисел и исключения адаптированы.
// The classifier and loop are in headers/json_machine.h.
template<class Source>
unsigned scanNumberToken(Source& source) {
    return json_machine::scan(source,0x415454d0u);
}

// FUN_41577af0 (orig @ 0x41577af0)
// Ghidra L22773–23181
// UNSURE: Подтверждены последовательность событий, отбор значений и ошибки для неизменяющего фильтра. Произвольный код обработчика неизвестен.
// 0x41585bb0 / 0x41578b50 begin arrays and objects.
// 0x415868b0 handles keys. 0x41587e30 / 0x415856d0 close containers.
// Shared loop and error codes are in headers/json_machine.h.
template<class State>
bool dispatchParserTokens(State& s) {
    return json_machine::parse(s,true);
}

// FUN_4157b040 (orig @ 0x4157b040)
// Ghidra L15647–16013
// UNSURE: Проверены ветвь с фильтром и замена тега 9 на 0 при успешном разборе. Модель сохраняет первую ошибку.
// The filtered implementation precedes this wrapper. The regular one follows.
template<class State> bool dispatchReaderTokens(State&);
template<class State>
void parseWithTrailingCheck(State& s, bool strict) {
    const bool filtered = s.hasCallback(); // +0x24
    s.initialize(filtered);
    if (filtered) dispatchParserTokens(s);
    else dispatchReaderTokens(s);
    if (strict) {
        s.token = s.next();
        if (s.token != json_machine::End) s.error(101,json_machine::End);
    }
    if (s.failed()) s.replaceResult(9);
    else if (filtered && s.resultTag()==9) s.replaceResult(0);
}

// FUN_4157bc60 (orig @ 0x4157bc60)
// nl.bin · x86 0x4157bc60–0x4157bd89
// UNSURE: Ветви лексера и обработчики проверены по x86. Буферы, преобразование чисел и исключения адаптированы.
// The classifier and loop are in headers/json_machine.h.
template<class Source>
unsigned scanParserToken(Source& source) {
    return json_machine::scan(source,0x4158c8b0u);
}

// FUN_4158d780 (orig @ 0x4158d780)
// Ghidra L10397–10816
// UNSURE: Разбор, дерево и первая ошибка проверены по x86. Типы хоста заменяют память гостя и исключения.
// 0x415467e0 creates a container. 0x41312160 looks up object keys.
// 0x4157a6e0 pushes a bit and 0x41587170 removes the completed frame.
// Shared loop and error codes are in headers/json_machine.h.
template<class State>
bool dispatchReaderTokens(State& s) {
    return json_machine::parse(s,false);
}

}

// VA -> name -> status
// 0x41548ea0 -> scanNumberToken -> partial
// 0x41577af0 -> dispatchParserTokens -> partial
// 0x4157b040 -> parseWithTrailingCheck -> partial
// 0x4157bc60 -> scanParserToken -> partial
// 0x4158d780 -> dispatchReaderTokens -> partial
