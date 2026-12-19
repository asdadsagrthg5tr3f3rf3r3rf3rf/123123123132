# JSON и соглашения о вызовах x86

Таблица содержит 90 диапазонов. В [разборе JSON](JSON_STAGE.md) проверено 68, ещё 22 добавлены при [разборе фильтра](JSON_FILTER.md). Общая обёртка 0x4157b040 учтена один раз. Диапазон заканчивается последним байтом перед заполнителем INT3. Блоки очистки после возврата сохранены в листингах. Смещения полей приведены в [structs.h](headers/structs.h). Размеры, хеши и адреса всех проверенных переходов доступны в [json_checks.json](json_checks.json).

В колонке возврата указана первая инструкция RET в порядке адресов. Непосредственный операнд задаёт число байтов, которые снимает вызываемая функция сверх адреса возврата. Пустая ячейка означает, что в выбранном диапазоне RET не найден.

UNSURE — для методов с получателем ECX и RET с операндом вероятен MSVC __thiscall. Одна инструкция RET не устанавливает соглашение о вызовах. В аргументах встречаются скрытые указатели результата. Типы и имена C++ в комплекте аналитические.

| Адрес | Операция | Последний байт | Первая RET | Инструкции | Вызовы E8 |
|---|---|---|---|---:|---:|
| [0x412a7f70](evidence/json_diagnostics.md) | [signedDecimal](src/nlohmann/detail/json_diagnostics.cpp#L13) | 0x412a80ad | ret | 109 | 5 |
| [0x412aba50](evidence/json_diagnostics.md) | [joinException](src/nlohmann/detail/json_diagnostics.cpp#L30) | 0x412abbf3 | ret | 134 | 10 |
| [0x412abcd0](evidence/json_diagnostics.md) | [joinToken](src/nlohmann/detail/json_diagnostics.cpp#L42) | 0x412abe63 | ret | 121 | 10 |
| [0x412ae620](evidence/json_storage.md) | [releasePending](src/nlohmann/detail/json_storage.cpp#L5) | 0x412ae6fb | ret | 68 | 5 |
| [0x412b5500](evidence/json_diagnostics.md) | [growText](src/nlohmann/detail/json_diagnostics.cpp#L52) | 0x412b564f | ret 0x10 | 119 | 10 |
| [0x412b6220](evidence/json_storage.md) | [treeTooLong](src/nlohmann/detail/json_storage.cpp#L17) | 0x412b6229 | None | 2 | 1 |
| [0x412bc730](evidence/json_diagnostics.md) | [unsignedDecimal](src/nlohmann/detail/json_diagnostics.cpp#L65) | 0x412bc846 | ret | 94 | 5 |
| [0x412bec10](evidence/json_diagnostics.md) | [appendCode](src/nlohmann/detail/json_diagnostics.cpp#L79) | 0x412bed48 | ret | 104 | 7 |
| [0x412c5390](evidence/json_storage.md) | [linkAndBalance](src/nlohmann/detail/json_storage.cpp#L24) | 0x412c557b | ret 0xc | 183 | 0 |
| [0x412c58d0](evidence/json_diagnostics.md) | [rangeError](src/nlohmann/detail/json_diagnostics.cpp#L89) | 0x412c5b5b | ret | 191 | 13 |
| [0x412cbf50](evidence/json_storage.md) | [stringTooLong](src/nlohmann/detail/json_storage.cpp#L92) | 0x412cbf59 | None | 2 | 1 |
| [0x412d0190](evidence/json_diagnostics.md) | [appendThree](src/nlohmann/detail/json_diagnostics.cpp#L99) | 0x412d02e8 | ret | 124 | 7 |
| [0x412f0f50](evidence/json_storage.md) | [growFrames](src/nlohmann/detail/json_storage.cpp#L177) | 0x412f108a | ret 0x8 | 116 | 7 |
| [0x412ff650](evidence/json_document.md) | [exceptionPrefix](src/nlohmann/detail/input/json_document.cpp#L57) | 0x412ff723 | ret | 69 | 5 |
| [0x413096e0](evidence/json_storage.md) | [makePending](src/nlohmann/detail/json_storage.cpp#L99) | 0x413098b0 | ret 0x14 | 141 | 7 |
| [0x4130a840](evidence/json_storage.md) | [allocateCString](src/nlohmann/detail/json_storage.cpp#L112) | 0x4130a985 | ret | 101 | 8 |
| [0x41312160](evidence/json_document.md) | [findOrInsert](src/nlohmann/detail/input/json_document.cpp#L65) | 0x413122d1 | ret 0x8 | 131 | 6 |
| [0x41312570](evidence/json_diagnostics.md) | [growCharacter](src/nlohmann/detail/json_diagnostics.cpp#L109) | 0x413126aa | ret 0xc | 108 | 8 |
| [0x4131a060](evidence/json_diagnostics.md) | [reserveText](src/nlohmann/detail/json_diagnostics.cpp#L120) | 0x4131a179 | ret 0x8 | 103 | 8 |
| [0x4131bff0](evidence/json_storage.md) | [makeCString](src/nlohmann/detail/json_storage.cpp#L121) | 0x4131c0ab | ret 0x4 | 65 | 6 |
| [0x41327050](evidence/json_storage.md) | [copyStoredString](src/nlohmann/detail/json_storage.cpp#L130) | 0x41327185 | ret | 96 | 6 |
| [0x4132a4a0](evidence/json_array_growth.md) | [growMovedValue](src/nlohmann/detail/json_array_growth.cpp#L32) | 0x4132a75b | ret 0x8 | 207 | 7 |
| [0x413c5050](evidence/json_storage.md) | [findOrMove](src/nlohmann/detail/json_storage.cpp#L143) | 0x413c51f5 | ret 0x8 | 140 | 6 |
| [0x4142fc20](evidence/json_diagnostics.md) | [joinPosition](src/nlohmann/detail/json_diagnostics.cpp#L130) | 0x4142fd63 | ret | 97 | 8 |
| [0x4143be50](evidence/json_diagnostics.md) | [appendPosition](src/nlohmann/detail/json_diagnostics.cpp#L141) | 0x4143bf95 | ret | 117 | 8 |
| [0x41517ff0](evidence/json_document.md) | [tooManyBits](src/nlohmann/detail/input/json_document.cpp#L85) | 0x41517ff9 | None | 2 | 1 |
| [0x415238d0](evidence/json_document.md) | [openGap](src/nlohmann/detail/input/json_document.cpp#L93) | 0x41523a5c | ret 0xc | 131 | 3 |
| [0x41524f10](evidence/json_storage.md) | [growWords](src/nlohmann/detail/json_storage.cpp#L161) | 0x41525141 | ret 0x8 | 180 | 8 |
| [0x41543630](evidence/json_array_growth.md) | [growBoolean](src/nlohmann/detail/json_array_growth.cpp#L40) | 0x415438eb | ret 0x8 | 206 | 7 |
| [0x41543fd0](evidence/json_lexer.md) | [diagnosticToken](src/nlohmann/detail/input/json_lexer.cpp#L82) | 0x41544183 | ret 0x4 | 125 | 6 |
| [0x41545370](evidence/json_diagnostics.md) | [appendDetail](src/nlohmann/detail/json_diagnostics.cpp#L151) | 0x415454c4 | ret | 120 | 8 |
| [0x415454d0](evidence/json_lexer.md) | [readEmbeddedString](src/nlohmann/detail/input/json_lexer.cpp#L99) | 0x41545e6b | ret | 631 | 15 |
| [0x415463a0](evidence/json_array_growth.md) | [growString](src/nlohmann/detail/json_array_growth.cpp#L50) | 0x4154669b | ret 0x8 | 225 | 11 |
| [0x415467e0](evidence/json_document.md) | [putContainer](src/nlohmann/detail/input/json_document.cpp#L111) | 0x4154694b | ret 0x4 | 116 | 8 |
| [0x41546970](evidence/json_document.md) | [putUnsigned](src/nlohmann/detail/input/json_document.cpp#L121) | 0x41546adb | ret 0x4 | 107 | 5 |
| [0x41546b80](evidence/json_document.md) | [copyBinary](src/nlohmann/detail/input/json_document.cpp#L133) | 0x41546cd6 | ret | 108 | 7 |
| [0x41546ce0](evidence/json_document.md) | [putBoolean](src/nlohmann/detail/input/json_document.cpp#L145) | 0x41546e4b | ret 0x4 | 108 | 5 |
| [0x41547380](evidence/json_lexer.md) | [skipBom](src/nlohmann/detail/input/json_lexer.cpp#L107) | 0x4154755b | ret | 161 | 3 |
| [0x41547e80](evidence/json_lexer.md) | [appendByte](src/nlohmann/detail/input/json_lexer.cpp#L119) | 0x41547ef0 | ret 0x4 | 37 | 2 |
| [0x41548400](evidence/json_document.md) | [initialValue](src/nlohmann/detail/input/json_document.cpp#L157) | 0x41548535 | ret 0x4 | 85 | 6 |
| [0x4154a4a0](evidence/json_document.md) | [putNull](src/nlohmann/detail/input/json_document.cpp#L186) | 0x4154a5eb | ret 0x4 | 98 | 5 |
| [0x4154b000](evidence/json_array_growth.md) | [growUnsigned](src/nlohmann/detail/json_array_growth.cpp#L60) | 0x4154b2bb | ret 0x8 | 208 | 7 |
| [0x4154b2c0](evidence/json_lexer.md) | [acceptUtf8](src/nlohmann/detail/input/json_lexer.cpp#L128) | 0x4154b476 | ret 0x8 | 130 | 4 |
| [0x4154b480](evidence/json_array_growth.md) | [growNull](src/nlohmann/detail/json_array_growth.cpp#L70) | 0x4154b72b | ret 0x8 | 203 | 7 |
| [0x4154b9b0](evidence/json_document.md) | [putString](src/nlohmann/detail/input/json_document.cpp#L197) | 0x4154bb3b | ret 0x4 | 117 | 8 |
| [0x4154c570](evidence/json_array_growth.md) | [growSigned](src/nlohmann/detail/json_array_growth.cpp#L79) | 0x4154c82b | ret 0x8 | 208 | 7 |
| [0x4154c830](evidence/json_diagnostics.md) | [appendParseMessage](src/nlohmann/detail/json_diagnostics.cpp#L161) | 0x4154c999 | ret | 128 | 9 |
| [0x4154ef50](evidence/json_array_growth.md) | [growReal](src/nlohmann/detail/json_array_growth.cpp#L89) | 0x4154f1fb | ret 0x8 | 204 | 7 |
| [0x4154f590](evidence/json_lexer.md) | [number](src/nlohmann/detail/input/json_lexer.cpp#L145) | 0x4155000b | ret | 750 | 27 |
| [0x41550080](evidence/json_document.md) | [putBinary](src/nlohmann/detail/input/json_document.cpp#L209) | 0x4155020b | ret 0x4 | 121 | 8 |
| [0x41550940](evidence/json_lexer.md) | [skipWhitespace](src/nlohmann/detail/input/json_lexer.cpp#L197) | 0x415509f7 | ret | 62 | 2 |
| [0x41551840](evidence/json_lexer.md) | [readHexQuad](src/nlohmann/detail/input/json_lexer.cpp#L206) | 0x41551967 | ret | 90 | 2 |
| [0x41551970](evidence/json_array_growth.md) | [growBinary](src/nlohmann/detail/json_array_growth.cpp#L99) | 0x41551c1b | ret 0x8 | 212 | 11 |
| [0x415528c0](evidence/json_lexer.md) | [literal](src/nlohmann/detail/input/json_lexer.cpp#L223) | 0x415529c8 | ret 0xc | 82 | 2 |
| [0x41552c10](evidence/json_lexer.md) | [skipComment](src/nlohmann/detail/input/json_lexer.cpp#L233) | 0x41552ef5 | ret | 229 | 4 |
| [0x41553b30](evidence/json_document.md) | [putSigned](src/nlohmann/detail/input/json_document.cpp#L218) | 0x41553c9b | ret 0x4 | 107 | 5 |
| [0x41554480](evidence/json_array_growth.md) | [growContainer](src/nlohmann/detail/json_array_growth.cpp#L106) | 0x4155473b | ret 0x8 | 216 | 11 |
| [0x41554ee0](evidence/json_document.md) | [putReal](src/nlohmann/detail/input/json_document.cpp#L230) | 0x4155504b | ret 0x4 | 105 | 5 |
| [0x41577af0](evidence/json_token_parser.md) | [dispatchParserTokens](src/nlohmann/detail/input/json_token_parser.cpp#L17) | 0x41578b0f | ret 0x4 | 1 137 | 122 |
| [0x41578b50](evidence/json_events.md) | [startFilteredObject](src/nlohmann/detail/input/json_events.cpp#L54) | 0x41578cc3 | ret 0x4 | 125 | 10 |
| [0x4157a6e0](evidence/json_document.md) | [pushBit](src/nlohmann/detail/input/json_document.cpp#L242) | 0x4157a7b7 | ret 0x4 | 85 | 2 |
| [0x4157a7f0](evidence/json_callbacks.md) | [putFilteredSigned](src/nlohmann/detail/input/json_callbacks.cpp#L57) | 0x4157ab36 | ret 0xc | 248 | 10 |
| [0x4157acb0](evidence/json_callbacks.md) | [putFilteredBoolean](src/nlohmann/detail/input/json_callbacks.cpp#L90) | 0x4157aff6 | ret 0xc | 246 | 10 |
| [0x4157b040](evidence/json_token_parser.md) | [parseWithTrailingCheck](src/nlohmann/detail/input/json_token_parser.cpp#L28) | 0x4157b7f4 | ret 0x8 | 546 | 44 |
| [0x4157b880](evidence/json_callbacks.md) | [putFilteredReal](src/nlohmann/detail/input/json_callbacks.cpp#L68) | 0x4157bbc6 | ret 0xc | 246 | 10 |
| [0x4157c470](evidence/json_document.md) | [parseError](src/nlohmann/detail/input/json_document.cpp#L251) | 0x4157c7ab | ret | 239 | 16 |
| [0x4157d100](evidence/json_iterators.md) | [unlinkMember](src/nlohmann/detail/iterators/json_iterators.cpp#L63) | 0x4157d50e | ret 0x4 | 358 | 0 |
| [0x4157d5f0](evidence/json_callbacks.md) | [putFilteredString](src/nlohmann/detail/input/json_callbacks.cpp#L101) | 0x4157d946 | ret 0xc | 250 | 11 |
| [0x4157d960](evidence/json_document.md) | [formatPosition](src/nlohmann/detail/input/json_document.cpp#L262) | 0x4157da93 | ret | 103 | 8 |
| [0x41582640](evidence/json_document.md) | [syntaxMessage](src/nlohmann/detail/input/json_document.cpp#L271) | 0x41582bf3 | ret 0xc | 438 | 27 |
| [0x415856d0](evidence/json_events.md) | [finishFilteredObject](src/nlohmann/detail/input/json_events.cpp#L67) | 0x41585a93 | ret | 295 | 14 |
| [0x41585aa0](evidence/json_iterators.md) | [eraseMember](src/nlohmann/detail/iterators/json_iterators.cpp#L159) | 0x41585bab | ret 0x4 | 86 | 6 |
| [0x41585bb0](evidence/json_events.md) | [startFilteredArray](src/nlohmann/detail/input/json_events.cpp#L99) | 0x41585d23 | ret 0x4 | 125 | 10 |
| [0x41585d40](evidence/json_iterators.md) | [eraseIterator](src/nlohmann/detail/iterators/json_iterators.cpp#L18) | 0x41586063 | ret 0x14 | 238 | 21 |
| [0x415864f0](evidence/json_iterators.md) | [shiftValuesLeft](src/nlohmann/detail/iterators/json_iterators.cpp#L171) | 0x415865b9 | ret | 60 | 2 |
| [0x41586760](evidence/json_diagnostics.md) | [appendQuoted](src/nlohmann/detail/json_diagnostics.cpp#L173) | 0x415868a1 | ret | 106 | 7 |
| [0x415868b0](evidence/json_callbacks.md) | [filterKey](src/nlohmann/detail/input/json_callbacks.cpp#L120) | 0x41586a8e | ret 0x4 | 142 | 11 |
| [0x41586e20](evidence/json_callbacks.md) | [putFilteredContainer](src/nlohmann/detail/input/json_callbacks.cpp#L49) | 0x41587166 | ret 0xc | 248 | 11 |
| [0x41587170](evidence/json_document.md) | [eraseBit](src/nlohmann/detail/input/json_document.cpp#L334) | 0x41587328 | ret 0xc | 144 | 2 |
| [0x41587620](evidence/json_callbacks.md) | [putFilteredUnsigned](src/nlohmann/detail/input/json_callbacks.cpp#L79) | 0x41587966 | ret 0xc | 248 | 10 |
| [0x41587bc0](evidence/json_callbacks.md) | [initializeFilteredReader](src/nlohmann/detail/input/json_callbacks.cpp#L5) | 0x41587d5b | ret 0x30 | 140 | 5 |
| [0x41587e30](evidence/json_callbacks.md) | [finishFilteredArray](src/nlohmann/detail/input/json_callbacks.cpp#L138) | 0x41587feb | ret | 148 | 8 |
| [0x415883a0](evidence/json_diagnostics.md) | [joinQuoted](src/nlohmann/detail/json_diagnostics.cpp#L183) | 0x41588473 | ret | 65 | 4 |
| [0x4158a080](evidence/json_diagnostics.md) | [joinLastRead](src/nlohmann/detail/json_diagnostics.cpp#L192) | 0x4158a1c3 | ret | 101 | 8 |
| [0x4158b020](evidence/json_events.md) | [failFilteredParse](src/nlohmann/detail/input/json_events.cpp#L115) | 0x4158b064 | ret 0xc | 22 | 3 |
| [0x4158b3f0](evidence/json_callbacks.md) | [putFilteredNull](src/nlohmann/detail/input/json_callbacks.cpp#L112) | 0x4158b736 | ret 0xc | 244 | 10 |
| [0x4158c8b0](evidence/json_lexer.md) | [readDocumentString](src/nlohmann/detail/input/json_lexer.cpp#L262) | 0x4158d24b | ret | 631 | 15 |
| [0x4158d780](evidence/json_token_parser.md) | [dispatchReaderTokens](src/nlohmann/detail/input/json_token_parser.cpp#L56) | 0x4158e7df | ret 0x4 | 1 159 | 120 |
| [0x4158fc50](evidence/json_events.md) | [failFilteredRead](src/nlohmann/detail/input/json_events.cpp#L125) | 0x4158fc94 | ret 0xc | 22 | 3 |
| [0x4158fcb0](evidence/json_callbacks.md) | [releaseFilteredReader](src/nlohmann/detail/input/json_callbacks.cpp#L14) | 0x4158fe0b | ret | 109 | 6 |

## Проверенные места передачи данных

| Адрес | Наблюдение | Представление C++ |
|---|---|---|
| 0x41587bc0 | ECX указывает на приёмник. Бит true записан перед первым событием. Поля отслеживают кадры, решения по контейнерам и решения по ключам | JsonFilteredSink32, FilteredReader |
| 0x415868b0 | Адрес строкового ключа передан через стек. По +0x30 сохраняется слот значения | filterKey копирует ключ для события и вставляет исходный текст |
| 0x4157b040 | ECX указывает на парсер, в стеке признак строгого режима и адрес результата. Флаг исключений читается с +0x98 | readDocument возвращает структуру с первой ошибкой |
| 0x4158d780 | +0x28 хранит токен, +0x30 указывает на начало встроенного лексера. В стеке находится указатель на объект вывода | Reader и Document |
| 0x4157bc60, 0x41548ea0 | Получатель в ECX, код токена в EAX. Знаковое, беззнаковое и вещественное значения занимают разные слоты | Lexer::next и Value |
| 0x415238d0 | ECX указывает на битовый вектор. Позиция задаётся адресом слова и номером бита, затем идёт размер вставки | Bits::openGap принимает линейный индекс |
| 0x41312160, 0x413c5050 | В ECX дерево. Аргументы указывают на результат и строку. В результат записываются адрес узла и байт успешной вставки | Пара из индекса значения и логического флага |
| 0x41546970, 0x41553b30, 0x41554ee0 | На входе указатель на восемь байтов, на выходе адрес записанного значения в EAX | Значение по типу и индекс в массиве узлов |
| 0x41582640 | Аргументы задают буфер результата, ожидаемый токен и строку контекста. Фактический токен читается из парсера | syntaxMessage получает значения явно |
