# Карта реконструкции nl.bin

Образ x86 · VA 0x412A0000–0x447A0FFF · SHA-256 `682ce73b371349f87da6fd9365f8550e240dcdb97951e80445e70286275ad96e`.

Карта объединяет 241 адрес. У 141 есть тело Ghidra, у трёх только листинг Radare2. Для 93 процедур источником служат инструкции nl.bin. Четыре адреса остаются без надёжного тела. Отдельно приведены фрагмент CRC и привязки строк в protocol.cpp.

[Папки и происхождение имён](FOLDER_MAP.md) · [Фильтр JSON](JSON_FILTER.md) · [Этап JSON](JSON_STAGE.md) · [Уверенность привязок](module_map.md) · [Проверки](verification_report.md) · [Наблюдения протокола](protocol.md) · [Методы SDK](headers/exports.h) · [Поля](headers/structs.h) · [Индекс](index.json)

## Как читать код

[Каталоги C++](src/README.md) объединяют 41 файл в 13 папках. Каждая строка таблицы ведёт к модели и листингу. Дополнительные имена IDA и две спорные границы перечислены в [карте папок](FOLDER_MAP.md). Листинги Ghidra сохранены целиком, включая предупреждения. В комментариях сохранены идентификаторы из листингов. Новые имена описывают наблюдаемую операцию. Для повторяющихся обработчиков имена различают ветви или сигнатуры, например forwardPair и forwardThree.

Параметр s обозначает состояние фрагмента псевдокода. Его поля и операции служат записью наблюдений, они не определяют ABI. Например, s.word(0x10) означает чтение или запись 32-битного поля, s.invoke(0x20) обозначает косвенный вызов. Названия из SDK приоритетны для API. В файле headers/exports.h нет подтверждённых PE-экспортов.

Статус restored присвоен 21 процедуре с восстановленной локальной логикой. У 218 записей статус partial, включая неполные тела, упрощённые ошибки, неизвестный ABI и описания по метаданным. Две записи vmp-by-trace основаны на наблюдениях в точках вызова. Ни один статус не гарантирует совпадение исходных типов или всех ветвей DLL. Фрагмент CRC учитывается отдельно.

В [индексе](index.json) сохранены исходящие вызовы и входящие ссылки. В [графе](graph.json) также есть внешние цели. В коде и заголовках UNSURE отмечает границы интерпретации. Для новых процедур добавлена [таблица возвратов x86](JSON_ABI.md).

## Адреса и функции

| VA | Имя | Код | Листинг | Статус |
|---|---|---|---|---|
| 0x412a0a00 | entry_point | [entry_point.cpp](src/neverlose/entry_point.cpp#L7) | [r2 / SDK / traces](evidence/entry_point.md) | partial |
| 0x412a24c0 | throwArrayLength | [runtime_exceptions.cpp](src/runtime/runtime_exceptions.cpp#L7) | [Ghidra L9880–9894](evidence/runtime_exceptions.md) | partial |
| 0x412a3310 | parseHexAndWildcards | [runtime_storage.cpp](src/runtime/runtime_storage.cpp#L7) | [Ghidra L24691–24791](evidence/runtime_storage.md) | partial |
| 0x412a5610 | mergeObjectRange | [json_values.cpp](src/nlohmann/json_values.cpp#L7) | [Ghidra L21751–22003](evidence/json_values.md) | partial |
| 0x412a6790 | indexObject | [json_values.cpp](src/nlohmann/json_values.cpp#L19) | [Ghidra L8452–8507](evidence/json_values.md) | partial |
| 0x412a7f70 | signedDecimal | [json_diagnostics.cpp](src/nlohmann/detail/json_diagnostics.cpp#L13) | [nl.bin · x86 0x412a7f70–0x412a80ad](evidence/json_diagnostics.md) | restored |
| 0x412a9b40 | appendMovedValue | [json_values.cpp](src/nlohmann/json_values.cpp#L33) | [Ghidra L9003–9059](evidence/json_values.md) | partial |
| 0x412aba50 | joinException | [json_diagnostics.cpp](src/nlohmann/detail/json_diagnostics.cpp#L30) | [nl.bin · x86 0x412aba50–0x412abbf3](evidence/json_diagnostics.md) | partial |
| 0x412abcd0 | joinToken | [json_diagnostics.cpp](src/nlohmann/detail/json_diagnostics.cpp#L42) | [nl.bin · x86 0x412abcd0–0x412abe63](evidence/json_diagnostics.md) | partial |
| 0x412ae620 | releasePending | [json_storage.cpp](src/nlohmann/detail/json_storage.cpp#L5) | [nl.bin · x86 0x412ae620–0x412ae6fb](evidence/json_storage.md) | partial |
| 0x412b5500 | growText | [json_diagnostics.cpp](src/nlohmann/detail/json_diagnostics.cpp#L52) | [nl.bin · x86 0x412b5500–0x412b564f](evidence/json_diagnostics.md) | partial |
| 0x412b6220 | treeTooLong | [json_storage.cpp](src/nlohmann/detail/json_storage.cpp#L17) | [nl.bin · x86 0x412b6220–0x412b6229](evidence/json_storage.md) | partial |
| 0x412bb6d0 | readUnsigned | [json_values.cpp](src/nlohmann/json_values.cpp#L48) | [Ghidra L14708–14748](evidence/json_values.md) | partial |
| 0x412bc730 | unsignedDecimal | [json_diagnostics.cpp](src/nlohmann/detail/json_diagnostics.cpp#L65) | [nl.bin · x86 0x412bc730–0x412bc846](evidence/json_diagnostics.md) | restored |
| 0x412bd370 | checkedValueAddress | [json_iterators.cpp](src/nlohmann/detail/iterators/json_iterators.cpp#L8) | [Ghidra L9708–9754](evidence/json_iterators.md) | partial |
| 0x412bec10 | appendCode | [json_diagnostics.cpp](src/nlohmann/detail/json_diagnostics.cpp#L79) | [nl.bin · x86 0x412bec10–0x412bed48](evidence/json_diagnostics.md) | partial |
| 0x412c5390 | linkAndBalance | [json_storage.cpp](src/nlohmann/detail/json_storage.cpp#L24) | [nl.bin · x86 0x412c5390–0x412c557b](evidence/json_storage.md) | restored |
| 0x412c58d0 | rangeError | [json_diagnostics.cpp](src/nlohmann/detail/json_diagnostics.cpp#L89) | [nl.bin · x86 0x412c58d0–0x412c5b5b](evidence/json_diagnostics.md) | partial |
| 0x412cbf50 | stringTooLong | [json_storage.cpp](src/nlohmann/detail/json_storage.cpp#L92) | [nl.bin · x86 0x412cbf50–0x412cbf59](evidence/json_storage.md) | partial |
| 0x412cdf20 | putByte | [stream_output.cpp](src/runtime/streams/stream_output.cpp#L7) | [Ghidra L22659–22767](evidence/stream_output.md) | partial |
| 0x412d0190 | appendThree | [json_diagnostics.cpp](src/nlohmann/detail/json_diagnostics.cpp#L99) | [nl.bin · x86 0x412d0190–0x412d02e8](evidence/json_diagnostics.md) | partial |
| 0x412d31c0 | createFromInitializer | [json_values.cpp](src/nlohmann/json_values.cpp#L61) | [Ghidra L11714–11830](evidence/json_values.md) | partial |
| 0x412d9f70 | readBooleanByte | [json_values.cpp](src/nlohmann/json_values.cpp#L73) | [Ghidra L8551–8584](evidence/json_values.md) | partial |
| 0x412da840 | writeSpan | [stream_output.cpp](src/runtime/streams/stream_output.cpp#L16) | [Ghidra L15471–15571](evidence/stream_output.md) | partial |
| 0x412f0f50 | growFrames | [json_storage.cpp](src/nlohmann/detail/json_storage.cpp#L177) | [nl.bin · x86 0x412f0f50–0x412f108a](evidence/json_storage.md) | partial |
| 0x412f6a60 | flushBuffer | [stream_output.cpp](src/runtime/streams/stream_output.cpp#L26) | [Ghidra L7764–7852](evidence/stream_output.md) | partial |
| 0x412f8740 | syncWhenGood | [stream_output.cpp](src/runtime/streams/stream_output.cpp#L35) | [Ghidra L18856–18906](evidence/stream_output.md) | partial |
| 0x412ff650 | exceptionPrefix | [json_document.cpp](src/nlohmann/detail/input/json_document.cpp#L57) | [nl.bin · x86 0x412ff650–0x412ff723](evidence/json_document.md) | partial |
| 0x412ff910 | writePaddedCString | [stream_output.cpp](src/runtime/streams/stream_output.cpp#L43) | [Ghidra L23187–23382](evidence/stream_output.md) | partial |
| 0x413096e0 | makePending | [json_storage.cpp](src/nlohmann/detail/json_storage.cpp#L99) | [nl.bin · x86 0x413096e0–0x413098b0](evidence/json_storage.md) | partial |
| 0x4130a840 | allocateCString | [json_storage.cpp](src/nlohmann/detail/json_storage.cpp#L112) | [nl.bin · x86 0x4130a840–0x4130a985](evidence/json_storage.md) | partial |
| 0x41312160 | findOrInsert | [json_document.cpp](src/nlohmann/detail/input/json_document.cpp#L65) | [nl.bin · x86 0x41312160–0x413122d1](evidence/json_document.md) | partial |
| 0x41312570 | growCharacter | [json_diagnostics.cpp](src/nlohmann/detail/json_diagnostics.cpp#L109) | [nl.bin · x86 0x41312570–0x413126aa](evidence/json_diagnostics.md) | partial |
| 0x41319870 | visitOwnedIterators | [json_values.cpp](src/nlohmann/json_values.cpp#L81) | [Ghidra L18215–18488](evidence/json_values.md) | partial |
| 0x4131a060 | reserveText | [json_diagnostics.cpp](src/nlohmann/detail/json_diagnostics.cpp#L120) | [nl.bin · x86 0x4131a060–0x4131a179](evidence/json_diagnostics.md) | partial |
| 0x4131bff0 | makeCString | [json_storage.cpp](src/nlohmann/detail/json_storage.cpp#L121) | [nl.bin · x86 0x4131bff0–0x4131c0ab](evidence/json_storage.md) | partial |
| 0x41327050 | copyStoredString | [json_storage.cpp](src/nlohmann/detail/json_storage.cpp#L130) | [nl.bin · x86 0x41327050–0x41327185](evidence/json_storage.md) | partial |
| 0x4132a4a0 | growMovedValue | [json_array_growth.cpp](src/nlohmann/detail/json_array_growth.cpp#L32) | [nl.bin · x86 0x4132a4a0–0x4132a75b](evidence/json_array_growth.md) | partial |
| 0x4133b4a0 | writePaddedRange | [stream_output.cpp](src/runtime/streams/stream_output.cpp#L55) | [Ghidra L23830–24009](evidence/stream_output.md) | partial |
| 0x41391230 | releaseGlobalRange | [runtime_storage.cpp](src/runtime/runtime_storage.cpp#L22) | [Ghidra L24650–24685](evidence/runtime_storage.md) | partial |
| 0x413a47d0 | initializeStreamFields | [stream_lifetime.cpp](src/runtime/streams/stream_lifetime.cpp#L7) | [Ghidra L18695–18786](evidence/stream_lifetime.md) | partial |
| 0x413ab410 | insertFloat | [stream_output.cpp](src/runtime/streams/stream_output.cpp#L67) | [Ghidra L22114–22227](evidence/stream_output.md) | partial |
| 0x413be780 | throwBadCast | [runtime_exceptions.cpp](src/runtime/runtime_exceptions.cpp#L15) | [Ghidra L8531–8545](evidence/runtime_exceptions.md) | partial |
| 0x413c5050 | findOrMove | [json_storage.cpp](src/nlohmann/detail/json_storage.cpp#L143) | [nl.bin · x86 0x413c5050–0x413c51f5](evidence/json_storage.md) | partial |
| 0x413c7110 | checkStreamState | [stream_lifetime.cpp](src/runtime/streams/stream_lifetime.cpp#L26) | [Ghidra L19401–19477](evidence/stream_lifetime.md) | partial |
| 0x413c7290 | releaseGuardedObject | [runtime_storage.cpp](src/runtime/runtime_storage.cpp#L34) | [Ghidra L8590–8620](evidence/runtime_storage.md) | partial |
| 0x413c75c0 | readRequestorTable | [render_targets.cpp](src/neverlose/render_targets.cpp#L7) | [Ghidra L92–1977](evidence/render_targets.md) | partial |
| 0x413caa20 | indexObjectCString | [json_values.cpp](src/nlohmann/json_values.cpp#L91) | [Ghidra L11589–11708](evidence/json_values.md) | partial |
| 0x413cf630 | initBufferView | [stream_lifetime.cpp](src/runtime/streams/stream_lifetime.cpp#L43) | [Ghidra L12332–12454](evidence/stream_lifetime.md) | partial |
| 0x413ea9d0 | insertByteFacet | [stream_output.cpp](src/runtime/streams/stream_output.cpp#L77) | [Ghidra L17403–17516](evidence/stream_output.md) | partial |
| 0x41417e70 | insertWordFacet | [stream_output.cpp](src/runtime/streams/stream_output.cpp#L87) | [Ghidra L20909–21022](evidence/stream_output.md) | partial |
| 0x4142fc20 | joinPosition | [json_diagnostics.cpp](src/nlohmann/detail/json_diagnostics.cpp#L130) | [nl.bin · x86 0x4142fc20–0x4142fd63](evidence/json_diagnostics.md) | partial |
| 0x41434170 | escapeUtf8 | [json_text.cpp](src/nlohmann/detail/output/json_text.cpp#L7) | [Ghidra L19636–19943](evidence/json_text.md) | partial |
| 0x4143be50 | appendPosition | [json_diagnostics.cpp](src/nlohmann/detail/json_diagnostics.cpp#L141) | [nl.bin · x86 0x4143be50–0x4143bf95](evidence/json_diagnostics.md) | partial |
| 0x414965b0 | throwEmptyObject | [runtime_exceptions.cpp](src/runtime/runtime_exceptions.cpp#L23) | [Ghidra L21663–21677](evidence/runtime_exceptions.md) | partial |
| 0x41517ff0 | tooManyBits | [json_document.cpp](src/nlohmann/detail/input/json_document.cpp#L85) | [nl.bin · x86 0x41517ff0–0x41517ff9](evidence/json_document.md) | partial |
| 0x415238d0 | openGap | [json_document.cpp](src/nlohmann/detail/input/json_document.cpp#L93) | [nl.bin · x86 0x415238d0–0x41523a5c](evidence/json_document.md) | partial |
| 0x41524f10 | growWords | [json_storage.cpp](src/nlohmann/detail/json_storage.cpp#L161) | [nl.bin · x86 0x41524f10–0x41525141](evidence/json_storage.md) | partial |
| 0x41531c30 | appendCopiedValue | [json_values.cpp](src/nlohmann/json_values.cpp#L105) | [Ghidra L11940–11993](evidence/json_values.md) | partial |
| 0x41543190 | readDword | [binary_numbers.cpp](src/nlohmann/detail/input/binary_numbers.cpp#L8) | [nl.bin · x86 0x41543190–0x415432dd](evidence/binary_numbers.md) | restored |
| 0x415432e0 | readBsonBinary | [binary_json.cpp](src/nlohmann/detail/input/binary_json.cpp#L9) | [nl.bin · x86 0x415432e0–0x415435d6](evidence/binary_json.md) | partial |
| 0x415435e0 | readByte | [binary_numbers.cpp](src/nlohmann/detail/input/binary_numbers.cpp#L20) | [nl.bin · x86 0x415435e0–0x4154361f](evidence/binary_numbers.md) | restored |
| 0x41543630 | growBoolean | [json_array_growth.cpp](src/nlohmann/detail/json_array_growth.cpp#L40) | [nl.bin · x86 0x41543630–0x415438eb](evidence/json_array_growth.md) | partial |
| 0x415438f0 | readByteString | [cbor_reader.cpp](src/nlohmann/detail/input/cbor_reader.cpp#L8) | [Ghidra L10061–10391](evidence/cbor_reader.md) | partial |
| 0x41543fd0 | diagnosticToken | [json_lexer.cpp](src/nlohmann/detail/input/json_lexer.cpp#L82) | [nl.bin · x86 0x41543fd0–0x41544183](evidence/json_lexer.md) | partial |
| 0x41544190 | readBsonDword | [binary_numbers.cpp](src/nlohmann/detail/input/binary_numbers.cpp#L32) | [nl.bin · x86 0x41544190–0x415442e5](evidence/binary_numbers.md) | restored |
| 0x415442f0 | readQword | [binary_numbers.cpp](src/nlohmann/detail/input/binary_numbers.cpp#L44) | [nl.bin · x86 0x415442f0–0x4154439b](evidence/binary_numbers.md) | restored |
| 0x41545260 | readWord | [binary_numbers.cpp](src/nlohmann/detail/input/binary_numbers.cpp#L56) | [nl.bin · x86 0x41545260–0x415452fb](evidence/binary_numbers.md) | restored |
| 0x41545300 | halfMagnitude | [binary_numbers.cpp](src/nlohmann/detail/input/binary_numbers.cpp#L68) | [nl.bin · x86 0x41545300–0x4154535f](evidence/binary_numbers.md) | restored |
| 0x41545370 | appendDetail | [json_diagnostics.cpp](src/nlohmann/detail/json_diagnostics.cpp#L151) | [nl.bin · x86 0x41545370–0x415454c4](evidence/json_diagnostics.md) | partial |
| 0x415454d0 | readEmbeddedString | [json_lexer.cpp](src/nlohmann/detail/input/json_lexer.cpp#L99) | [nl.bin · x86 0x415454d0–0x41545e6b](evidence/json_lexer.md) | restored |
| 0x415463a0 | growString | [json_array_growth.cpp](src/nlohmann/detail/json_array_growth.cpp#L50) | [nl.bin · x86 0x415463a0–0x4154669b](evidence/json_array_growth.md) | partial |
| 0x415466a0 | startArray | [json_events.cpp](src/nlohmann/detail/input/json_events.cpp#L8) | [Ghidra L12566–12614](evidence/json_events.md) | partial |
| 0x415467e0 | putContainer | [json_document.cpp](src/nlohmann/detail/input/json_document.cpp#L111) | [nl.bin · x86 0x415467e0–0x4154694b](evidence/json_document.md) | partial |
| 0x41546970 | putUnsigned | [json_document.cpp](src/nlohmann/detail/input/json_document.cpp#L121) | [nl.bin · x86 0x41546970–0x41546adb](evidence/json_document.md) | partial |
| 0x41546b80 | copyBinary | [json_document.cpp](src/nlohmann/detail/input/json_document.cpp#L133) | [nl.bin · x86 0x41546b80–0x41546cd6](evidence/json_document.md) | partial |
| 0x41546ce0 | putBoolean | [json_document.cpp](src/nlohmann/detail/input/json_document.cpp#L145) | [nl.bin · x86 0x41546ce0–0x41546e4b](evidence/json_document.md) | partial |
| 0x41546e50 | readPackedString | [binary_json.cpp](src/nlohmann/detail/input/binary_json.cpp#L21) | [Ghidra L7979–8220](evidence/binary_json.md) | partial |
| 0x41547380 | skipBom | [json_lexer.cpp](src/nlohmann/detail/input/json_lexer.cpp#L107) | [nl.bin · x86 0x41547380–0x4154755b](evidence/json_lexer.md) | restored |
| 0x415476f0 | dispatchBsonRecord | [binary_json.cpp](src/nlohmann/detail/input/binary_json.cpp#L35) | [Ghidra L16377–16737](evidence/binary_json.md) | partial |
| 0x41547e80 | appendByte | [json_lexer.cpp](src/nlohmann/detail/input/json_lexer.cpp#L119) | [nl.bin · x86 0x41547e80–0x41547ef0](evidence/json_lexer.md) | partial |
| 0x41548100 | readBsonString | [binary_json.cpp](src/nlohmann/detail/input/binary_json.cpp#L79) | [nl.bin · x86 0x41548100–0x415483f6](evidence/binary_json.md) | partial |
| 0x41548400 | initialValue | [json_document.cpp](src/nlohmann/detail/input/json_document.cpp#L157) | [nl.bin · x86 0x41548400–0x41548535](evidence/json_document.md) | partial |
| 0x41548ea0 | scanNumberToken | [json_token_parser.cpp](src/nlohmann/detail/input/json_token_parser.cpp#L8) | [nl.bin · x86 0x41548ea0–0x41548fc9](evidence/json_token_parser.md) | partial |
| 0x41549290 | failRead | [json_events.cpp](src/nlohmann/detail/input/json_events.cpp#L24) | [Ghidra L15591–15608](evidence/json_events.md) | partial |
| 0x415492e0 | dispatchCborValue | [cbor_reader.cpp](src/nlohmann/detail/input/cbor_reader.cpp#L16) | [Ghidra L20069–20859](evidence/cbor_reader.md) | partial |
| 0x4154a4a0 | putNull | [json_document.cpp](src/nlohmann/detail/input/json_document.cpp#L186) | [nl.bin · x86 0x4154a4a0–0x4154a5eb](evidence/json_document.md) | partial |
| 0x4154b000 | growUnsigned | [json_array_growth.cpp](src/nlohmann/detail/json_array_growth.cpp#L60) | [nl.bin · x86 0x4154b000–0x4154b2bb](evidence/json_array_growth.md) | partial |
| 0x4154b2c0 | acceptUtf8 | [json_lexer.cpp](src/nlohmann/detail/input/json_lexer.cpp#L128) | [nl.bin · x86 0x4154b2c0–0x4154b476](evidence/json_lexer.md) | restored |
| 0x4154b480 | growNull | [json_array_growth.cpp](src/nlohmann/detail/json_array_growth.cpp#L70) | [nl.bin · x86 0x4154b480–0x4154b72b](evidence/json_array_growth.md) | partial |
| 0x4154b9b0 | putString | [json_document.cpp](src/nlohmann/detail/input/json_document.cpp#L197) | [nl.bin · x86 0x4154b9b0–0x4154bb3b](evidence/json_document.md) | partial |
| 0x4154bcd0 | readHighPrecisionNumber | [ubjson_reader.cpp](src/nlohmann/detail/input/ubjson_reader.cpp#L8) | [Ghidra L17882–18209](evidence/ubjson_reader.md) | partial |
| 0x4154c570 | growSigned | [json_array_growth.cpp](src/nlohmann/detail/json_array_growth.cpp#L79) | [nl.bin · x86 0x4154c570–0x4154c82b](evidence/json_array_growth.md) | partial |
| 0x4154c830 | appendParseMessage | [json_diagnostics.cpp](src/nlohmann/detail/json_diagnostics.cpp#L161) | [nl.bin · x86 0x4154c830–0x4154c999](evidence/json_diagnostics.md) | partial |
| 0x4154cb70 | dispatchUbjsonValue | [ubjson_reader.cpp](src/nlohmann/detail/input/ubjson_reader.cpp#L39) | [Ghidra L10920–11389](evidence/ubjson_reader.md) | partial |
| 0x4154e190 | readTextString | [cbor_reader.cpp](src/nlohmann/detail/input/cbor_reader.cpp#L73) | [Ghidra L21301–21657](evidence/cbor_reader.md) | partial |
| 0x4154ef50 | growReal | [json_array_growth.cpp](src/nlohmann/detail/json_array_growth.cpp#L89) | [nl.bin · x86 0x4154ef50–0x4154f1fb](evidence/json_array_growth.md) | partial |
| 0x4154f590 | number | [json_lexer.cpp](src/nlohmann/detail/input/json_lexer.cpp#L145) | [nl.bin · x86 0x4154f590–0x4155000b](evidence/json_lexer.md) | partial |
| 0x41550080 | putBinary | [json_document.cpp](src/nlohmann/detail/input/json_document.cpp#L209) | [nl.bin · x86 0x41550080–0x4155020b](evidence/json_document.md) | partial |
| 0x41550370 | readUbjsonLength | [ubjson_reader.cpp](src/nlohmann/detail/input/ubjson_reader.cpp#L78) | [Ghidra L14287–14560](evidence/ubjson_reader.md) | partial |
| 0x41550940 | skipWhitespace | [json_lexer.cpp](src/nlohmann/detail/input/json_lexer.cpp#L197) | [nl.bin · x86 0x41550940–0x415509f7](evidence/json_lexer.md) | restored |
| 0x41551310 | checkInput | [binary_numbers.cpp](src/nlohmann/detail/input/binary_numbers.cpp#L86) | [nl.bin · x86 0x41551310–0x415514d3](evidence/binary_numbers.md) | partial |
| 0x41551840 | readHexQuad | [json_lexer.cpp](src/nlohmann/detail/input/json_lexer.cpp#L206) | [nl.bin · x86 0x41551840–0x41551967](evidence/json_lexer.md) | restored |
| 0x41551970 | growBinary | [json_array_growth.cpp](src/nlohmann/detail/json_array_growth.cpp#L99) | [nl.bin · x86 0x41551970–0x41551c1b](evidence/json_array_growth.md) | partial |
| 0x41551c30 | startObject | [json_events.cpp](src/nlohmann/detail/input/json_events.cpp#L34) | [Ghidra L10822–10870](evidence/json_events.md) | partial |
| 0x41551f60 | readUbjsonString | [ubjson_reader.cpp](src/nlohmann/detail/input/ubjson_reader.cpp#L96) | [Ghidra L18912–19375](evidence/ubjson_reader.md) | partial |
| 0x415528c0 | literal | [json_lexer.cpp](src/nlohmann/detail/input/json_lexer.cpp#L223) | [nl.bin · x86 0x415528c0–0x415529c8](evidence/json_lexer.md) | restored |
| 0x41552c10 | skipComment | [json_lexer.cpp](src/nlohmann/detail/input/json_lexer.cpp#L233) | [nl.bin · x86 0x41552c10–0x41552ef5](evidence/json_lexer.md) | restored |
| 0x41553b30 | putSigned | [json_document.cpp](src/nlohmann/detail/input/json_document.cpp#L218) | [nl.bin · x86 0x41553b30–0x41553c9b](evidence/json_document.md) | partial |
| 0x41554480 | growContainer | [json_array_growth.cpp](src/nlohmann/detail/json_array_growth.cpp#L106) | [nl.bin · x86 0x41554480–0x4155473b](evidence/json_array_growth.md) | partial |
| 0x41554ee0 | putReal | [json_document.cpp](src/nlohmann/detail/input/json_document.cpp#L230) | [nl.bin · x86 0x41554ee0–0x4155504b](evidence/json_document.md) | partial |
| 0x41577af0 | dispatchParserTokens | [json_token_parser.cpp](src/nlohmann/detail/input/json_token_parser.cpp#L17) | [Ghidra L22773–23181](evidence/json_token_parser.md) | partial |
| 0x41578b50 | startFilteredObject | [json_events.cpp](src/nlohmann/detail/input/json_events.cpp#L54) | [Ghidra L16887–16949](evidence/json_events.md) | partial |
| 0x4157a6e0 | pushBit | [json_document.cpp](src/nlohmann/detail/input/json_document.cpp#L242) | [nl.bin · x86 0x4157a6e0–0x4157a7b7](evidence/json_document.md) | restored |
| 0x4157a7f0 | putFilteredSigned | [json_callbacks.cpp](src/nlohmann/detail/input/json_callbacks.cpp#L57) | [nl.bin · x86 0x4157a7f0–0x4157ab36](evidence/json_callbacks.md) | partial |
| 0x4157acb0 | putFilteredBoolean | [json_callbacks.cpp](src/nlohmann/detail/input/json_callbacks.cpp#L90) | [nl.bin · x86 0x4157acb0–0x4157aff6](evidence/json_callbacks.md) | partial |
| 0x4157b040 | parseWithTrailingCheck | [json_token_parser.cpp](src/nlohmann/detail/input/json_token_parser.cpp#L28) | [Ghidra L15647–16013](evidence/json_token_parser.md) | partial |
| 0x4157b880 | putFilteredReal | [json_callbacks.cpp](src/nlohmann/detail/input/json_callbacks.cpp#L68) | [nl.bin · x86 0x4157b880–0x4157bbc6](evidence/json_callbacks.md) | partial |
| 0x4157bc60 | scanParserToken | [json_token_parser.cpp](src/nlohmann/detail/input/json_token_parser.cpp#L47) | [nl.bin · x86 0x4157bc60–0x4157bd89](evidence/json_token_parser.md) | partial |
| 0x4157c470 | parseError | [json_document.cpp](src/nlohmann/detail/input/json_document.cpp#L251) | [nl.bin · x86 0x4157c470–0x4157c7ab](evidence/json_document.md) | partial |
| 0x4157d100 | unlinkMember | [json_iterators.cpp](src/nlohmann/detail/iterators/json_iterators.cpp#L63) | [nl.bin · x86 0x4157d100–0x4157d50e](evidence/json_iterators.md) | partial |
| 0x4157d5f0 | putFilteredString | [json_callbacks.cpp](src/nlohmann/detail/input/json_callbacks.cpp#L101) | [nl.bin · x86 0x4157d5f0–0x4157d946](evidence/json_callbacks.md) | partial |
| 0x4157d960 | formatPosition | [json_document.cpp](src/nlohmann/detail/input/json_document.cpp#L262) | [nl.bin · x86 0x4157d960–0x4157da93](evidence/json_document.md) | restored |
| 0x41582640 | syntaxMessage | [json_document.cpp](src/nlohmann/detail/input/json_document.cpp#L271) | [nl.bin · x86 0x41582640–0x41582bf3](evidence/json_document.md) | partial |
| 0x415856d0 | finishFilteredObject | [json_events.cpp](src/nlohmann/detail/input/json_events.cpp#L67) | [Ghidra L14754–14936](evidence/json_events.md) | partial |
| 0x41585aa0 | eraseMember | [json_iterators.cpp](src/nlohmann/detail/iterators/json_iterators.cpp#L159) | [nl.bin · x86 0x41585aa0–0x41585bab](evidence/json_iterators.md) | partial |
| 0x41585bb0 | startFilteredArray | [json_events.cpp](src/nlohmann/detail/input/json_events.cpp#L99) | [Ghidra L23427–23489](evidence/json_events.md) | partial |
| 0x41585d40 | eraseIterator | [json_iterators.cpp](src/nlohmann/detail/iterators/json_iterators.cpp#L18) | [Ghidra L19483–19630](evidence/json_iterators.md) | partial |
| 0x415864f0 | shiftValuesLeft | [json_iterators.cpp](src/nlohmann/detail/iterators/json_iterators.cpp#L171) | [nl.bin · x86 0x415864f0–0x415865b9](evidence/json_iterators.md) | partial |
| 0x41586760 | appendQuoted | [json_diagnostics.cpp](src/nlohmann/detail/json_diagnostics.cpp#L173) | [nl.bin · x86 0x41586760–0x415868a1](evidence/json_diagnostics.md) | partial |
| 0x415868b0 | filterKey | [json_callbacks.cpp](src/nlohmann/detail/input/json_callbacks.cpp#L120) | [nl.bin · x86 0x415868b0–0x41586a8e](evidence/json_callbacks.md) | partial |
| 0x41586e20 | putFilteredContainer | [json_callbacks.cpp](src/nlohmann/detail/input/json_callbacks.cpp#L49) | [nl.bin · x86 0x41586e20–0x41587166](evidence/json_callbacks.md) | partial |
| 0x41587170 | eraseBit | [json_document.cpp](src/nlohmann/detail/input/json_document.cpp#L334) | [nl.bin · x86 0x41587170–0x41587328](evidence/json_document.md) | restored |
| 0x41587620 | putFilteredUnsigned | [json_callbacks.cpp](src/nlohmann/detail/input/json_callbacks.cpp#L79) | [nl.bin · x86 0x41587620–0x41587966](evidence/json_callbacks.md) | partial |
| 0x41587bc0 | initializeFilteredReader | [json_callbacks.cpp](src/nlohmann/detail/input/json_callbacks.cpp#L5) | [nl.bin · x86 0x41587bc0–0x41587d5b](evidence/json_callbacks.md) | partial |
| 0x41587e30 | finishFilteredArray | [json_callbacks.cpp](src/nlohmann/detail/input/json_callbacks.cpp#L138) | [nl.bin · x86 0x41587e30–0x41587feb](evidence/json_callbacks.md) | partial |
| 0x415883a0 | joinQuoted | [json_diagnostics.cpp](src/nlohmann/detail/json_diagnostics.cpp#L183) | [nl.bin · x86 0x415883a0–0x41588473](evidence/json_diagnostics.md) | partial |
| 0x4158a080 | joinLastRead | [json_diagnostics.cpp](src/nlohmann/detail/json_diagnostics.cpp#L192) | [nl.bin · x86 0x4158a080–0x4158a1c3](evidence/json_diagnostics.md) | partial |
| 0x4158b020 | failFilteredParse | [json_events.cpp](src/nlohmann/detail/input/json_events.cpp#L115) | [Ghidra L18792–18809](evidence/json_events.md) | partial |
| 0x4158b3f0 | putFilteredNull | [json_callbacks.cpp](src/nlohmann/detail/input/json_callbacks.cpp#L112) | [nl.bin · x86 0x4158b3f0–0x4158b736](evidence/json_callbacks.md) | partial |
| 0x4158c8b0 | readDocumentString | [json_lexer.cpp](src/nlohmann/detail/input/json_lexer.cpp#L262) | [nl.bin · x86 0x4158c8b0–0x4158d24b](evidence/json_lexer.md) | restored |
| 0x4158d780 | dispatchReaderTokens | [json_token_parser.cpp](src/nlohmann/detail/input/json_token_parser.cpp#L56) | [Ghidra L10397–10816](evidence/json_token_parser.md) | partial |
| 0x4158e900 | checkFeedbackSize | [crypto_parameters.cpp](src/cryptopp/crypto_parameters.cpp#L7) | [Ghidra L15213–15239](evidence/crypto_parameters.md) | partial |
| 0x4158fc50 | failFilteredRead | [json_events.cpp](src/nlohmann/detail/input/json_events.cpp#L125) | [Ghidra L15190–15207](evidence/json_events.md) | partial |
| 0x4158fcb0 | releaseFilteredReader | [json_callbacks.cpp](src/nlohmann/detail/input/json_callbacks.cpp#L14) | [nl.bin · x86 0x4158fcb0–0x4158fe0b](evidence/json_callbacks.md) | partial |
| 0x4158fe10 | failParse | [json_events.cpp](src/nlohmann/detail/input/json_events.cpp#L135) | [Ghidra L14685–14702](evidence/json_events.md) | partial |
| 0x415bb670 | initializeAndDispatch | [runtime_storage.cpp](src/runtime/runtime_storage.cpp#L46) | [Ghidra L24325–24644](evidence/runtime_storage.md) | partial |
| 0x415e8b60 | insertNumericFacet | [stream_output.cpp](src/runtime/streams/stream_output.cpp#L97) | [Ghidra L9504–9617](evidence/stream_output.md) | partial |
| 0x415e90d0 | insertScalarFacet | [stream_output.cpp](src/runtime/streams/stream_output.cpp#L107) | [Ghidra L14566–14679](evidence/stream_output.md) | partial |
| 0x415e9400 | initExtendedBufferView | [stream_lifetime.cpp](src/runtime/streams/stream_lifetime.cpp#L52) | [Ghidra L16743–16867](evidence/stream_lifetime.md) | partial |
| 0x415e96c0 | prepareTemporaryArgument | [requestor_arguments.cpp](src/neverlose/network/requestor_arguments.cpp#L7) | [Ghidra L1983–4198](evidence/requestor_arguments.md) | partial |
| 0x415f2300 | checkExtendedStreamState | [stream_lifetime.cpp](src/runtime/streams/stream_lifetime.cpp#L61) | [Ghidra L16237–16313](evidence/stream_lifetime.md) | partial |
| 0x41616c00 | dispatchTemporaryPair | [requestor_arguments.cpp](src/neverlose/network/requestor_arguments.cpp#L18) | [Ghidra L4204–7339](evidence/requestor_arguments.md) | partial |
| 0x419951e0 | initConsoleBuffer | [stream_lifetime.cpp](src/runtime/streams/stream_lifetime.cpp#L78) | [Ghidra L15343–15465](evidence/stream_lifetime.md) | partial |
| 0x41a3e750 | checkCallbackAndResolve | [lua_references.cpp](src/neverlose/lua/lua_references.cpp#L7) | [Ghidra L14979–15164](evidence/lua_references.md) | partial |
| 0x41a5d960 | checkCallbackAndCopy | [lua_references.cpp](src/neverlose/lua/lua_references.cpp#L18) | [Ghidra L9900–10055](evidence/lua_references.md) | partial |
| 0x41a81bd0 | invokeWithStackTail | [lua_references.cpp](src/neverlose/lua/lua_references.cpp#L29) | [Ghidra L10876–10914](evidence/lua_references.md) | partial |
| 0x41a82d00 | invokeWithLocalDescriptor | [lua_references.cpp](src/neverlose/lua/lua_references.cpp#L41) | [Ghidra L16993–17032](evidence/lua_references.md) | partial |
| 0x41a88b80 | checkReferenceRange | [lua_references.cpp](src/neverlose/lua/lua_references.cpp#L54) | [Ghidra L21042–21295](evidence/lua_references.md) | partial |
| 0x41aa60c0 | invokeWithStackCheck | [lua_references.cpp](src/neverlose/lua/lua_references.cpp#L64) | [Ghidra L18494–18583](evidence/lua_references.md) | partial |
| 0x41ab9330 | visitJsonReference | [lua_references.cpp](src/neverlose/lua/lua_references.cpp#L74) | [Ghidra L12620–13948](evidence/lua_references.md) | partial |
| 0x41abf6b0 | invokeAlternateTail | [lua_references.cpp](src/neverlose/lua/lua_references.cpp#L84) | [Ghidra L16319–16357](evidence/lua_references.md) | partial |
| 0x41ac3270 | positionValueAddress | [json_iterators.cpp](src/nlohmann/detail/iterators/json_iterators.cpp#L40) | [Ghidra L23388–23421](evidence/json_iterators.md) | partial |
| 0x41ac9110 | copyOrResolveReference | [lua_references.cpp](src/neverlose/lua/lua_references.cpp#L96) | [Ghidra L8816–8958](evidence/lua_references.md) | partial |
| 0x41ae8b60 | prepareStackReference | [lua_references.cpp](src/neverlose/lua/lua_references.cpp#L109) | [Ghidra L8626–8726](evidence/lua_references.md) | partial |
| 0x41af0d50 | checkCallbackAndPush | [lua_references.cpp](src/neverlose/lua/lua_references.cpp#L119) | [Ghidra L13981–14281](evidence/lua_references.md) | partial |
| 0x41af4190 | equalPositions | [json_iterators.cpp](src/nlohmann/detail/iterators/json_iterators.cpp#L50) | [Ghidra L22528–22565](evidence/json_iterators.md) | partial |
| 0x41b57450 | resolveRegistryReference | [lua_references.cpp](src/neverlose/lua/lua_references.cpp#L130) | [Ghidra L24068–24241](evidence/lua_references.md) | partial |
| 0x41b62510 | formatStackDiagnostic | [lua_references.cpp](src/neverlose/lua/lua_references.cpp#L141) | [Ghidra L9623–9702](evidence/lua_references.md) | partial |
| 0x41b65350 | copyGlobalOrRethrow | [runtime_exceptions.cpp](src/runtime/runtime_exceptions.cpp#L31) | [Ghidra L19381–19395](evidence/runtime_exceptions.md) | partial |
| 0x41bc0660 | writeFormattedBuffer | [console_output.cpp](src/runtime/streams/console_output.cpp#L7) | [Ghidra L24839–24918](evidence/console_output.md) | partial |
| 0x41bc78e0 | GetSerial | [auth_serial.cpp](src/neverlose/network/auth_serial.cpp#L7) | [r2 / SDK / traces](evidence/auth_serial.md) | vmp-by-trace |
| 0x41bc9450 | Requestor_Instance | [requestor.cpp](src/neverlose/network/requestor.cpp#L7) | [Ghidra L24804–24826](evidence/requestor.md) | partial |
| 0x41bc9670 | QueryLuaLibrary | [lua_query.cpp](src/neverlose/network/lua_query.cpp#L7) | [r2 / SDK / traces](evidence/lua_query.md) | partial |
| 0x41bc98e0 | MakeRequest | [requestor_send.cpp](src/neverlose/network/requestor_send.cpp#L7) | [r2 / SDK / traces](evidence/requestor_send.md) | vmp-by-trace |
| 0x41bce350 | leaseTailBuffer | [buffer_allocation.cpp](src/runtime/buffer_allocation.cpp#L7) | [Ghidra L18589–18689](evidence/buffer_allocation.md) | partial |
| 0x41bd6bc0 | throwEmptyCallback | [runtime_exceptions.cpp](src/runtime/runtime_exceptions.cpp#L40) | [Ghidra L15170–15184](evidence/runtime_exceptions.md) | partial |
| 0x41beed60 | leaseMiddleBuffer | [buffer_allocation.cpp](src/runtime/buffer_allocation.cpp#L26) | [Ghidra L12460–12560](evidence/buffer_allocation.md) | partial |
| 0x41bf1e70 | dispatchMessageCopy | [async_callbacks.cpp](src/websocketpp/transport/asio/async_callbacks.cpp#L7) | [Ghidra L11836–11934](evidence/async_callbacks.md) | partial |
| 0x41bf6920 | leaseFrontBuffer | [buffer_allocation.cpp](src/runtime/buffer_allocation.cpp#L45) | [Ghidra L22009–22108](evidence/buffer_allocation.md) | partial |
| 0x41bf7d50 | notifyWhenIdle | [async_callbacks.cpp](src/websocketpp/transport/asio/async_callbacks.cpp#L26) | [Ghidra L21683–21745](evidence/async_callbacks.md) | partial |
| 0x41bfa0b0 | initializeContext | [async_callbacks.cpp](src/websocketpp/transport/asio/async_callbacks.cpp#L39) | [Ghidra L8226–8418](evidence/async_callbacks.md) | partial |
| 0x41bfaad0 | onIdle | [async_callbacks.cpp](src/websocketpp/transport/asio/async_callbacks.cpp#L51) | [Ghidra L16130–16231](evidence/async_callbacks.md) | partial |
| 0x41bfad20 | dispatchAlternateMessage | [async_callbacks.cpp](src/websocketpp/transport/asio/async_callbacks.cpp#L66) | [Ghidra L9369–9462](evidence/async_callbacks.md) | partial |
| 0x41c16ea0 | ws_client_send_wrap | [ws_client.cpp](src/neverlose/network/ws_client.cpp#L7) | [r2 / SDK / traces](evidence/ws_client.md) | partial |
| 0x41c30d70 | dispatchEmbeddedMessage | [async_callbacks.cpp](src/websocketpp/transport/asio/async_callbacks.cpp#L85) | [Ghidra L22412–22508](evidence/async_callbacks.md) | partial |
| 0x41da0ba0 | mem_dispatcher | [runtime_storage.cpp](src/runtime/runtime_storage.cpp#L57) | [r2 / SDK / traces](evidence/runtime_storage.md) | partial |
| 0x41da8afc | throwIndexedSystemError | [runtime_exceptions.cpp](src/runtime/runtime_exceptions.cpp#L48) | [Ghidra L8513–8525](evidence/runtime_exceptions.md) | partial |
| 0x41da8cb0 | throwAllocationFailure | [runtime_exceptions.cpp](src/runtime/runtime_exceptions.cpp#L58) | [Ghidra L22514–22522](evidence/runtime_exceptions.md) | partial |
| 0x41da8ccd | throwFirstMessageError | [runtime_exceptions.cpp](src/runtime/runtime_exceptions.cpp#L66) | [Ghidra L8438–8446](evidence/runtime_exceptions.md) | partial |
| 0x41da8ced | throwSecondMessageError | [runtime_exceptions.cpp](src/runtime/runtime_exceptions.cpp#L74) | [Ghidra L8424–8432](evidence/runtime_exceptions.md) | partial |
| 0x41da8d0d | throwThirdMessageError | [runtime_exceptions.cpp](src/runtime/runtime_exceptions.cpp#L82) | [Ghidra L9795–9803](evidence/runtime_exceptions.md) | partial |
| 0x41da8d2d | throwCustomMessageError | [runtime_exceptions.cpp](src/runtime/runtime_exceptions.cpp#L90) | [Ghidra L16363–16371](evidence/runtime_exceptions.md) | partial |
| 0x41da8dac | throwMissingCallable | [runtime_exceptions.cpp](src/runtime/runtime_exceptions.cpp#L98) | [Ghidra L16873–16881](evidence/runtime_exceptions.md) | partial |
| 0x41da8e77 | throwRegexError | [runtime_exceptions.cpp](src/runtime/runtime_exceptions.cpp#L106) | [Ghidra L17334–17342](evidence/runtime_exceptions.md) | partial |
| 0x41da9213 | copyAndRaiseException | [runtime_exceptions.cpp](src/runtime/runtime_exceptions.cpp#L114) | [Ghidra L17779–17840](evidence/runtime_exceptions.md) | partial |
| 0x41dcd210 | routeRuntimeDiagnostic | [runtime_exceptions.cpp](src/runtime/runtime_exceptions.cpp#L129) | [Ghidra L24015–24062](evidence/runtime_exceptions.md) | partial |
| 0x41e024ec | throwArrayLengthFromHelper | [runtime_exceptions.cpp](src/runtime/runtime_exceptions.cpp#L147) | [Ghidra L21028–21036](evidence/runtime_exceptions.md) | partial |
| 0x41e50eb0 | checkParameterType | [crypto_parameters.cpp](src/cryptopp/crypto_parameters.cpp#L15) | [Ghidra L17065–17094](evidence/crypto_parameters.md) | partial |
| 0x41e51160 | checkWordCount | [crypto_parameters.cpp](src/cryptopp/crypto_parameters.cpp#L25) | [Ghidra L15614–15641](evidence/crypto_parameters.md) | partial |
| 0x41e51cc0 | bindStringSink | [crypto_buffers.cpp](src/cryptopp/crypto_buffers.cpp#L7) | [Ghidra L17846–17876](evidence/crypto_buffers.md) | partial |
| 0x41e51f00 | bindAlternateStringSink | [crypto_buffers.cpp](src/cryptopp/crypto_buffers.cpp#L15) | [Ghidra L9468–9498](evidence/crypto_buffers.md) | partial |
| 0x41e52010 | throwLibraryError | [runtime_exceptions.cpp](src/runtime/runtime_exceptions.cpp#L155) | [Ghidra L22233–22243](evidence/runtime_exceptions.md) | partial |
| 0x41e527c0 | checkAlgorithmAvailability | [crypto_parameters.cpp](src/cryptopp/crypto_parameters.cpp#L32) | [Ghidra L17348–17397](evidence/crypto_parameters.md) | partial |
| 0x41e528a0 | setKeyIfValid | [crypto_parameters.cpp](src/cryptopp/crypto_parameters.cpp#L43) | [Ghidra L8964–8997](evidence/crypto_parameters.md) | partial |
| 0x41e52a40 | checkNullIv | [crypto_parameters.cpp](src/cryptopp/crypto_parameters.cpp#L51) | [Ghidra L19949–19986](evidence/crypto_parameters.md) | partial |
| 0x41e52ae0 | resolveIvLength | [crypto_parameters.cpp](src/cryptopp/crypto_parameters.cpp#L58) | [Ghidra L9065–9153](evidence/crypto_parameters.md) | partial |
| 0x41e52cd0 | readIvOption | [crypto_parameters.cpp](src/cryptopp/crypto_parameters.cpp#L68) | [Ghidra L22285–22406](evidence/crypto_parameters.md) | partial |
| 0x41e53090 | transformWithOptionalSpecialBlock | [crypto_parameters.cpp](src/cryptopp/crypto_parameters.cpp#L78) | [Ghidra L9832–9874](evidence/crypto_parameters.md) | partial |
| 0x41e53150 | compareTruncatedDigest | [crypto_parameters.cpp](src/cryptopp/crypto_parameters.cpp#L90) | [Ghidra L9211–9283](evidence/crypto_parameters.md) | partial |
| 0x41e532e0 | validateDigestLength | [crypto_parameters.cpp](src/cryptopp/crypto_parameters.cpp#L104) | [Ghidra L22571–22618](evidence/crypto_parameters.md) | partial |
| 0x41e53da0 | forwardSingle | [crypto_channels.cpp](src/cryptopp/crypto_channels.cpp#L7) | [Ghidra L22624–22653](evidence/crypto_channels.md) | partial |
| 0x41e53e20 | forwardFour | [crypto_channels.cpp](src/cryptopp/crypto_channels.cpp#L19) | [Ghidra L14942–14973](evidence/crypto_channels.md) | partial |
| 0x41e53ee0 | forwardThree | [crypto_channels.cpp](src/cryptopp/crypto_channels.cpp#L31) | [Ghidra L22249–22279](evidence/crypto_channels.md) | partial |
| 0x41e53f70 | forwardPair | [crypto_channels.cpp](src/cryptopp/crypto_channels.cpp#L43) | [Ghidra L9760–9789](evidence/crypto_channels.md) | partial |
| 0x41e55410 | configureFilterSizes | [buffered_filter.cpp](src/cryptopp/buffered_filter.cpp#L7) | [Ghidra L16955–16987](evidence/buffered_filter.md) | partial |
| 0x41e554d0 | flushBlockingFilter | [buffered_filter.cpp](src/cryptopp/buffered_filter.cpp#L18) | [Ghidra L7858–7890](evidence/buffered_filter.md) | partial |
| 0x41e556a0 | feedBufferedFilter | [buffered_filter.cpp](src/cryptopp/buffered_filter.cpp#L27) | [Ghidra L17522–17773](evidence/buffered_filter.md) | partial |
| 0x41e55d10 | initializeStreamFilter | [buffered_filter.cpp](src/cryptopp/buffered_filter.cpp#L41) | [Ghidra L11999–12079](evidence/buffered_filter.md) | partial |
| 0x41e55ea0 | chooseBlockPadding | [buffered_filter.cpp](src/cryptopp/buffered_filter.cpp#L57) | [Ghidra L16019–16124](evidence/buffered_filter.md) | partial |
| 0x41e56220 | processFinalBlock | [buffered_filter.cpp](src/cryptopp/buffered_filter.cpp#L68) | [Ghidra L17100–17328](evidence/buffered_filter.md) | partial |
| 0x41e56df0 | constructBufferedFilter | [buffered_filter.cpp](src/cryptopp/buffered_filter.cpp#L86) | [Ghidra L19992–20063](evidence/buffered_filter.md) | partial |
| 0x41e56fe0 | bindArraySink | [crypto_buffers.cpp](src/cryptopp/crypto_buffers.cpp#L23) | [Ghidra L18815–18850](evidence/crypto_buffers.md) | partial |
| 0x41e57200 | bindStringStore | [crypto_buffers.cpp](src/cryptopp/crypto_buffers.cpp#L33) | [Ghidra L12259–12326](evidence/crypto_buffers.md) | partial |
| 0x41e57580 | resizeAndProcessBuffer | [crypto_buffers.cpp](src/cryptopp/crypto_buffers.cpp#L45) | [Ghidra L23495–23824](evidence/crypto_buffers.md) | partial |
| 0x41e59da0 | processSingleBlock | [hash_blocks.cpp](src/cryptopp/hash_blocks.cpp#L7) | [Ghidra L24256–24268](evidence/hash_blocks.md) | partial |
| 0x41e59e00 | processFullBlocks | [hash_blocks.cpp](src/cryptopp/hash_blocks.cpp#L17) | [Ghidra L24274–24308](evidence/hash_blocks.md) | partial |
| 0x41e5bae0 | retryAlignedAllocation | [buffer_allocation.cpp](src/runtime/buffer_allocation.cpp#L64) | [Ghidra L13954–13975](evidence/buffer_allocation.md) | partial |
| 0x41e5bb70 | retryAllocation | [buffer_allocation.cpp](src/runtime/buffer_allocation.cpp#L78) | [Ghidra L17038–17059](evidence/buffer_allocation.md) | partial |
| 0x41e5c280 | readBigEndianInteger | [integer_input.cpp](src/cryptopp/integer_input.cpp#L7) | [Ghidra L7896–7973](evidence/integer_input.md) | partial |
| 0x41e678c0 | accumulateBlockBytes | [crypto_buffers.cpp](src/cryptopp/crypto_buffers.cpp#L70) | [Ghidra L15245–15337](evidence/crypto_buffers.md) | partial |
| 0x41e68320 | requireParameter | [base_encoding.cpp](src/cryptopp/base_encoding.cpp#L7) | [Ghidra L20865–20903](evidence/base_encoding.md) | partial |
| 0x41e683f0 | configureBaseEncoder | [base_encoding.cpp](src/cryptopp/base_encoding.cpp#L16) | [Ghidra L8732–8810](evidence/base_encoding.md) | partial |
| 0x41e687a0 | configureBaseDecoder | [base_encoding.cpp](src/cryptopp/base_encoding.cpp#L33) | [Ghidra L9289–9363](evidence/base_encoding.md) | partial |
| 0x41e68ab0 | configureGrouping | [base_encoding.cpp](src/cryptopp/base_encoding.cpp#L47) | [Ghidra L12085–12253](evidence/base_encoding.md) | partial |
| 0x41ebb510 | SHA256_transform | [sha256_transform.cpp](src/checksums/sha256_transform.cpp#L7) | [nl.bin · x86 0x41ebb510–0x41ebb8a4](evidence/sha256_transform.md) | restored |
| 0x41f70f90 | throwComError | [runtime_exceptions.cpp](src/runtime/runtime_exceptions.cpp#L163) | [Ghidra L15577–15585](evidence/runtime_exceptions.md) | partial |
| 0x4200a118 | raiseCppExceptionTail | [runtime_exceptions.cpp](src/runtime/runtime_exceptions.cpp#L171) | [r2 / SDK / traces](evidence/runtime_exceptions.md) | partial |
| 0x4200a6db | adjustDynamicCast | [runtime_exceptions.cpp](src/runtime/runtime_exceptions.cpp#L181) | [Ghidra L9159–9205](evidence/runtime_exceptions.md) | partial |
| 0x42035c07 | recordThreadException | [runtime_exceptions.cpp](src/runtime/runtime_exceptions.cpp#L196) | [Ghidra L9809–9826](evidence/runtime_exceptions.md) | partial |
| 0x42035fb6 | dispatchExceptionState | [runtime_exceptions.cpp](src/runtime/runtime_exceptions.cpp#L206) | [Ghidra L11395–11583](evidence/runtime_exceptions.md) | partial |
| 0x413c75c0, L796–830 | crc32 | [crc32.cpp](src/checksums/crc32.cpp) | [фрагмент](evidence/render_targets.md) | restored |
| 0x415890c0 | observations[1] | [protocol.cpp](src/neverlose/network/protocol.cpp) | [строка](protocol.md) | partial |
| 0x415ecc45 | observations[2] | [protocol.cpp](src/neverlose/network/protocol.cpp) | [строка](protocol.md) | partial |
