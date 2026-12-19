# Карта папок и происхождение имён

[Каталоги C++](src/README.md) · [Функции по адресам](README_reconstruction.md) · [Поиск по модулям](module_map.md) · [Машиночитаемая карта](source_layout.json)

**Исходное дерево DLL не установлено.** Все 40 ранее опубликованных файлов сохранили свои имена. К ним добавлен `json_callbacks.cpp`. В 13 каталогах с исходниками теперь 41 файл. Имена каталогов взяты из доступных материалов там, где их удалось привязать к коду. Уровень уверенности в таблице относится к выбору группы. Он не подтверждает, что авторы DLL хранили файл по этому пути.

## Что сохранилось в материалах

- В `nl.bin` и отчётах Ghidra и Radare2 не найдено путей к исходным `.cpp` или символам `.pdb`. Поиск по образу охватил однобайтовые строки и UTF-16LE. Единственный найденный явный путь к заголовку ведёт в UCRT. Участок по VA `0x421ae860` содержит `minkernel/crts/ucrt/inc/corecrt_internal_strtox.h`. Эту системную папку в дерево приложения не включали.
- В `neverlose.sln` сохранён относительный путь `neverlose/neverlose.vcxproj`. Все 20 элементов `ClCompile` проекта находятся на одном уровне. Журнал `CL.read.1.tlog` подтверждает общую родительскую папку. В `neverlose.vcxproj.filters` у них виртуальный фильтр `Source Files`. Эти данные относятся к вспомогательному проекту.
- Строки 10, 12 и 36 `neverlosesdk.hpp` задают пространства имён `neverlosesdk`, `network` и `gui`. Ветка `neverlose/network` объединяет имя проекта и пространство имён. Метод `QueryLuaLibrary` помещён рядом с другими методами `Requestor`. Для `render_targets.cpp` привязка к `gui` осталась UNSURE.
- В поставленном `json.hpp` версии 3.11.3 найдено 44 разных пути включения `nlohmann/...` в комментариях. По ним восстановлены имена библиотечных папок. Версия библиотеки в DLL и превращение отдельных заголовков в единицы компиляции остаются UNSURE.
- В образе есть маркеры `CryptoPP` по адресу `0x424aed8e`, `websocketpp` по адресу `0x421777bd`, `LuaJIT` по адресу `0x421a2310`, `json.exception` по адресу `0x4217b342`. Они подтверждают наличие этих строк. Принадлежность каждого файла оценивалась отдельно.

## Куда перемещены файлы

Все пути даны от корня `logic`. Колонка адресов учитывает только основные записи из `index.json`. Фрагмент CRC и две ссылки на строки протокола не добавляют отдельных функций.

| Прежний путь | Новый путь | Адреса | Уверенность | Основание отнесения |
|---|---|---:|---|---|
| `src/crc32.cpp` | [src/checksums/crc32.cpp](src/checksums/crc32.cpp) | 0 | высокая | Фрагмент общей функции, проверенный по таблице CRC32. Не отдельная точка входа. |
| `src/sha256_transform.cpp` | [src/checksums/sha256_transform.cpp](src/checksums/sha256_transform.cpp) | 1 | высокая | Обработка полных блоков SHA-256. Имя исходного файла библиотеки неизвестно. |
| `src/base_encoding.cpp` | [src/cryptopp/base_encoding.cpp](src/cryptopp/base_encoding.cpp) | 4 | средняя | Классы кодирования, декодирования и группировки, сходство с API библиотеки. |
| `src/buffered_filter.cpp` | [src/cryptopp/buffered_filter.cpp](src/cryptopp/buffered_filter.cpp) | 7 | высокая | Три метки IDA для FilterWithBufferedInput и StreamTransformationFilter. |
| `src/crypto_buffers.cpp` | [src/cryptopp/crypto_buffers.cpp](src/cryptopp/crypto_buffers.cpp) | 6 | средняя | Приёмники и хранилища данных. Одна метка IDA шире наблюдений в модели. |
| `src/crypto_channels.cpp` | [src/cryptopp/crypto_channels.cpp](src/cryptopp/crypto_channels.cpp) | 4 | средняя | Передача параметров через виртуальные методы с разным числом аргументов. |
| `src/crypto_parameters.cpp` | [src/cryptopp/crypto_parameters.cpp](src/cryptopp/crypto_parameters.cpp) | 11 | высокая | Метки Algorithm и SimpleKeyingInterface в IDA согласуются с назначением части проверок. |
| `src/hash_blocks.cpp` | [src/cryptopp/hash_blocks.cpp](src/cryptopp/hash_blocks.cpp) | 2 | средняя | Блочная обработка в соседней группе функций библиотеки. Заголовок не установлен. |
| `src/integer_input.cpp` | [src/cryptopp/integer_input.cpp](src/cryptopp/integer_input.cpp) | 1 | средняя | Чтение целого из последовательности байтов, расположение рядом с группой библиотеки. |
| `src/entry_point.cpp` | [src/neverlose/entry_point.cpp](src/neverlose/entry_point.cpp) | 1 | средняя | Вход в образ указан в отчётах. Исходная папка точки входа неизвестна. |
| `src/render_targets.cpp` | [src/neverlose/render_targets.cpp](src/neverlose/render_targets.cpp) | 1 | низкая | В видимой ветви обращение к Requestor. Рендеринг и принадлежность к gui не доказаны. |
| `src/lua_references.cpp` | [src/neverlose/lua/lua_references.cpp](src/neverlose/lua/lua_references.cpp) | 13 | средняя | Операции со стеком, проверка типов и перенос ссылок. Точный слой интеграции неизвестен. |
| `src/auth_serial.cpp` | [src/neverlose/network/auth_serial.cpp](src/neverlose/network/auth_serial.cpp) | 1 | высокая | Метод GetSerial объявлен у network::Requestor. Семантика вычисления не установлена. |
| `src/lua_query.cpp` | [src/neverlose/network/lua_query.cpp](src/neverlose/network/lua_query.cpp) | 1 | высокая | QueryLuaLibrary относится к Requestor по SDK. Имя GetLuaLib встречается в IDA. |
| `src/protocol.cpp` | [src/neverlose/network/protocol.cpp](src/neverlose/network/protocol.cpp) | 0 | низкая | Две ссылки на строки. Установленной вызывающей функции нет. |
| `src/requestor.cpp` | [src/neverlose/network/requestor.cpp](src/neverlose/network/requestor.cpp) | 1 | высокая | Интерфейс Requestor и получение экземпляра по SDK. IDA использует написание Requester. |
| `src/requestor_arguments.cpp` | [src/neverlose/network/requestor_arguments.cpp](src/neverlose/network/requestor_arguments.cpp) | 2 | низкая | Временные аргументы и две неоднозначные метки IDA. Принадлежность Requestor предположительна. |
| `src/requestor_send.cpp` | [src/neverlose/network/requestor_send.cpp](src/neverlose/network/requestor_send.cpp) | 1 | высокая | Метод MakeRequest объявлен у network::Requestor. Реализация полностью не наблюдалась. |
| `src/ws_client.cpp` | [src/neverlose/network/ws_client.cpp](src/neverlose/network/ws_client.cpp) | 1 | средняя | В SDK есть network::Client. IDA помечает точку входа как Client::send_wrap. |
| `src/json_values.cpp` | [src/nlohmann/json_values.cpp](src/nlohmann/json_values.cpp) | 9 | высокая | Операции над значениями, у 0x413caa20 метка nlohmann::json::operator[]. |
| `src/json_array_growth.cpp` | [src/nlohmann/detail/json_array_growth.cpp](src/nlohmann/detail/json_array_growth.cpp) | 9 | средняя | Специализации расширения массивов JSON со значениями разных типов. |
| `src/json_diagnostics.cpp` | [src/nlohmann/detail/json_diagnostics.cpp](src/nlohmann/detail/json_diagnostics.cpp) | 17 | высокая | Обработка ошибок и формирование сообщений. Вспомогательные строки используются и вне JSON. |
| `src/json_storage.cpp` | [src/nlohmann/detail/json_storage.cpp](src/nlohmann/detail/json_storage.cpp) | 11 | средняя | Хранение ключей дерева и строк, в том числе общие специализации STL. |
| `src/binary_json.cpp` | [src/nlohmann/detail/input/binary_json.cpp](src/nlohmann/detail/input/binary_json.cpp) | 4 | высокая | Чтение бинарных значений и документов BSON. |
| `src/binary_numbers.cpp` | [src/nlohmann/detail/input/binary_numbers.cpp](src/nlohmann/detail/input/binary_numbers.cpp) | 7 | высокая | Чтение чисел разной разрядности для двоичных форматов. |
| `src/cbor_reader.cpp` | [src/nlohmann/detail/input/cbor_reader.cpp](src/nlohmann/detail/input/cbor_reader.cpp) | 3 | высокая | Чтение и диспетчеризация CBOR. |
| Новый файл | [src/nlohmann/detail/input/json_callbacks.cpp](src/nlohmann/detail/input/json_callbacks.cpp) | 11 | высокая | События фильтрующего варианта SAX и условная вставка элементов. |
| `src/json_document.cpp` | [src/nlohmann/detail/input/json_document.cpp](src/nlohmann/detail/input/json_document.cpp) | 19 | высокая | Построение дерева документа и поддержка стека парсера. |
| `src/json_events.cpp` | [src/nlohmann/detail/input/json_events.cpp](src/nlohmann/detail/input/json_events.cpp) | 9 | высокая | События SAX, открытие контейнеров и ошибки чтения. |
| `src/json_lexer.cpp` | [src/nlohmann/detail/input/json_lexer.cpp](src/nlohmann/detail/input/json_lexer.cpp) | 11 | высокая | Разделители, литералы, числа, строки и Unicode. |
| `src/json_token_parser.cpp` | [src/nlohmann/detail/input/json_token_parser.cpp](src/nlohmann/detail/input/json_token_parser.cpp) | 5 | высокая | Диспетчеры токенов, проверка конца документа. |
| `src/ubjson_reader.cpp` | [src/nlohmann/detail/input/ubjson_reader.cpp](src/nlohmann/detail/input/ubjson_reader.cpp) | 4 | высокая | Чтение UBJSON, включая текстовое представление числа. |
| `src/json_iterators.cpp` | [src/nlohmann/detail/iterators/json_iterators.cpp](src/nlohmann/detail/iterators/json_iterators.cpp) | 7 | высокая | Сравнение позиций, доступ к текущему элементу и удаление по итератору. |
| `src/json_text.cpp` | [src/nlohmann/detail/output/json_text.cpp](src/nlohmann/detail/output/json_text.cpp) | 1 | высокая | Экранирование UTF-8 при выдаче текста. |
| `src/buffer_allocation.cpp` | [src/runtime/buffer_allocation.cpp](src/runtime/buffer_allocation.cpp) | 5 | средняя | Выделение буферов и повторные попытки, конкретный владелец не установлен. |
| `src/runtime_exceptions.cpp` | [src/runtime/runtime_exceptions.cpp](src/runtime/runtime_exceptions.cpp) | 22 | высокая | Метки исключений C++ в IDA и вызовы обработчиков ошибок. |
| `src/runtime_storage.cpp` | [src/runtime/runtime_storage.cpp](src/runtime/runtime_storage.cpp) | 5 | средняя | Управление памятью и глобальными данными, включая операции вспомогательного проекта. |
| `src/console_output.cpp` | [src/runtime/streams/console_output.cpp](src/runtime/streams/console_output.cpp) | 1 | средняя | Форматированный вывод, в IDA есть метка log_function. |
| `src/stream_lifetime.cpp` | [src/runtime/streams/stream_lifetime.cpp](src/runtime/streams/stream_lifetime.cpp) | 6 | высокая | Инициализация и проверка состояния потоков и буферов. |
| `src/stream_output.cpp` | [src/runtime/streams/stream_output.cpp](src/runtime/streams/stream_output.cpp) | 11 | высокая | Запись символов, чисел и диапазонов, сброс буфера. |
| `src/async_callbacks.cpp` | [src/websocketpp/transport/asio/async_callbacks.cpp](src/websocketpp/transport/asio/async_callbacks.cpp) | 6 | средняя | У 0x41bfaad0 есть метка IDA. Остальные обработчики сгруппированы по работе с очередями и событиями. |

## Названия каталогов

| Каталог с кодом | Источник имени | Ограничения |
|---|---|---|
| [checksums](src/checksums/) | по назначению | Операции над контрольными суммами и хешами. Привязка к конкретному каталогу библиотеки не известна. |
| [cryptopp](src/cryptopp/) | библиотека и метки IDA | У ряда методов есть метки cryptopp:: в IDA. В образе сохранились строки CryptoPP в RTTI. Регистр каталога выбран по меткам. |
| [neverlose](src/neverlose/) | проект SDK | Имя проекта в neverlose.sln. Отнесение к нему кода DLL условно. |
| [neverlose/lua](src/neverlose/lua/) | по назначению | Строка LuaJIT найдена в образе. Стек и ссылки характерны для Lua. Имя каталога выбрано по роли. |
| [neverlose/network](src/neverlose/network/) | проект и namespace SDK | В neverlosesdk.hpp внутри neverlosesdk объявлены network, Requestor и Client. Иерархия папок реконструирована. |
| [nlohmann](src/nlohmann/) | путь в json.hpp | В комплектном json.hpp есть nlohmann/json_fwd.hpp. Имя nlohmann::json встречается и в метках IDA. |
| [nlohmann/detail](src/nlohmann/detail/) | путь в json.hpp | В json.hpp указаны detail/exceptions.hpp и detail/value_t.hpp. Часть процедур реализует операции стандартной библиотеки. |
| [nlohmann/detail/input](src/nlohmann/detail/input/) | путь в json.hpp | В json.hpp указаны detail/input/binary_reader.hpp, json_sax.hpp, lexer.hpp и parser.hpp. |
| [nlohmann/detail/iterators](src/nlohmann/detail/iterators/) | путь в json.hpp | В json.hpp указан detail/iterators/iter_impl.hpp. |
| [nlohmann/detail/output](src/nlohmann/detail/output/) | путь в json.hpp | В json.hpp указан detail/output/serializer.hpp. |
| [runtime](src/runtime/) | по назначению | Память, исключения и поддержка среды выполнения. Код CRT, STL и приложения может пересекаться. |
| [runtime/streams](src/runtime/streams/) | по назначению | Группа ввода и вывода C++. Название выбрано по работе с потоками. |
| [websocketpp/transport/asio](src/websocketpp/transport/asio/) | метка IDA | Порядок имён из websocketpp::transport::asio::endpoint::run. В образе есть строка websocketpp. Вложенность папок условна. |

### Примеры путей библиотеки JSON

| Строка в комплектном `json.hpp` | Указанный заголовок |
|---:|---|
| 172 | `nlohmann/detail/exceptions.hpp` |
| 192 | `nlohmann/detail/value_t.hpp` |
| 3359 | `nlohmann/json_fwd.hpp` |
| 6112 | `nlohmann/detail/input/binary_reader.hpp` |
| 6635 | `nlohmann/detail/input/json_sax.hpp` |
| 7367 | `nlohmann/detail/input/lexer.hpp` |
| 12160 | `nlohmann/detail/input/parser.hpp` |
| 12861 | `nlohmann/detail/iterators/iter_impl.hpp` |
| 16881 | `nlohmann/detail/output/serializer.hpp` |

## Что удалось проверить по IDA

Вложенная база `.i64` содержит один сегмент от `0x412a0000` до `0x447a1000` без правой границы. Из ID1 считаны младшие байты записей флагов. При сравнении 55 578 624 байтов с выбранным `nl.bin` найдены 1 570 различий на 12 страницах по 4 КиБ. Хеши образов различаются. Для листингов использован `nl.bin` с SHA-256 `682ce73b371349f87da6fd9365f8550e240dcdb97951e80445e70286275ad96e`.

По всем 241 адресам совпали первые 32 байта. Отдельно совпали полностью все 90 проверенных диапазонов JSON. В данных `$ dirtree/funcs` прочитано 69 384 адреса в одной последовательности. Именованных проектных папок там не обнаружено. Эта последовательность не определяет число исходных функций C++.

С началом функции IDA совпали 239 адресов. Для двух других сохранена исходная разбивка Ghidra. Соседние точки входа IDA показывают расхождение границ, но не доказывают включение в соседнюю процедуру.

| VA Ghidra | Имя в модели | Предыдущий старт IDA | Следующий старт IDA |
|---|---|---|---|
| 0x41391230 | [releaseGlobalRange](src/runtime/runtime_storage.cpp#L22) | 0x41391220 | 0x413912e0 |
| 0x413c75c0 | [readRequestorTable](src/neverlose/render_targets.cpp#L7) | 0x413c7480 | 0x413ca550 |

### Дополнительные имена IDA

Для 31 записей проверены обе стороны соответствия имени и адреса. База хранит номера узлов относительно базы образа. Метки могли быть назначены аналитиком. Они служат для поиска и не заменяют подтверждённые имена методов SDK. Например, `Requester::GetLuaLib` соответствует записи `QueryLuaLibrary`, а назначение функции с меткой `CrashMessage` остаётся UNSURE.

| Адрес | Модель | Метка IDA |
|---|---|---|
| 0x412a0a00 | [entry_point](src/neverlose/entry_point.cpp#L7) | `EntryPoint` |
| 0x412a24c0 | [throwArrayLength](src/runtime/runtime_exceptions.cpp#L7) | `throw_bad_array_new_length` |
| 0x412a3310 | [parseHexAndWildcards](src/runtime/runtime_storage.cpp#L7) | `FindPattern` |
| 0x412b5500 | [growText](src/nlohmann/detail/json_diagnostics.cpp#L52) | `std::string::append` |
| 0x412cbf50 | [stringTooLong](src/nlohmann/detail/json_storage.cpp#L92) | `throw_string_too_long` |
| 0x4131bff0 | [makeCString](src/nlohmann/detail/json_storage.cpp#L121) | `std::string::string` |
| 0x413caa20 | [indexObjectCString](src/nlohmann/json_values.cpp#L91) | `nlohmann::json::operator[]` |
| 0x415e96c0 | [prepareTemporaryArgument](src/neverlose/network/requestor_arguments.cpp#L7) | `CrashMessage` |
| 0x41616c00 | [dispatchTemporaryPair](src/neverlose/network/requestor_arguments.cpp#L18) | `crc_check2?` |
| 0x41bc0660 | [writeFormattedBuffer](src/runtime/streams/console_output.cpp#L7) | `log_function` |
| 0x41bc78e0 | [GetSerial](src/neverlose/network/auth_serial.cpp#L7) | `Requester::GetSerial` |
| 0x41bc9450 | [Requestor_Instance](src/neverlose/network/requestor.cpp#L7) | `Requester::GetInstance` |
| 0x41bc9670 | [QueryLuaLibrary](src/neverlose/network/lua_query.cpp#L7) | `Requester::GetLuaLib` |
| 0x41bc98e0 | [MakeRequest](src/neverlose/network/requestor_send.cpp#L7) | `Requester::MakeRequest` |
| 0x41bfaad0 | [onIdle](src/websocketpp/transport/asio/async_callbacks.cpp#L51) | `websocketpp::transport::asio::endpoint::run` |
| 0x41c16ea0 | [ws_client_send_wrap](src/neverlose/network/ws_client.cpp#L7) | `Client::send_wrap` |
| 0x41da0ba0 | [mem_dispatcher](src/runtime/runtime_storage.cpp#L57) | `MemDispatcher` |
| 0x41da8afc | [throwIndexedSystemError](src/runtime/runtime_exceptions.cpp#L48) | `throw_num_error` |
| 0x41da8cb0 | [throwAllocationFailure](src/runtime/runtime_exceptions.cpp#L58) | `throw_bad_allocation` |
| 0x41da8ced | [throwSecondMessageError](src/runtime/runtime_exceptions.cpp#L74) | `throw_msg0` |
| 0x41da8d0d | [throwThirdMessageError](src/runtime/runtime_exceptions.cpp#L82) | `throw_msg` |
| 0x41e024ec | [throwArrayLengthFromHelper](src/runtime/runtime_exceptions.cpp#L147) | `throw_bad_array_new_len` |
| 0x41e527c0 | [checkAlgorithmAvailability](src/cryptopp/crypto_parameters.cpp#L32) | `cryptopp::Algorithm::Algorithm` |
| 0x41e528a0 | [setKeyIfValid](src/cryptopp/crypto_parameters.cpp#L43) | `cryptopp::SimpleKeyingInterface::SetKey` |
| 0x41e556a0 | [feedBufferedFilter](src/cryptopp/buffered_filter.cpp#L27) | `cryptopp::FilterWithBufferedInput::PutMaybeModifiable` |
| 0x41e55d10 | [initializeStreamFilter](src/cryptopp/buffered_filter.cpp#L41) | `cryptopp::StreamTransformationFilter::StreamTransformationFilter` |
| 0x41e56220 | [processFinalBlock](src/cryptopp/buffered_filter.cpp#L68) | `cryptopp::StreamTransformationFilter::LastPut` |
| 0x41e57580 | [resizeAndProcessBuffer](src/cryptopp/crypto_buffers.cpp#L45) | `AES_key_expansion` |
| 0x41ebb510 | [SHA256_transform](src/checksums/sha256_transform.cpp#L7) | `sha256_trash` |
| 0x4200a118 | [raiseCppExceptionTail](src/runtime/runtime_exceptions.cpp#L171) | `_CxxThrowException` |
| 0x4200a6db | [adjustDynamicCast](src/runtime/runtime_exceptions.cpp#L181) | `dynamic_cast` |

## Совместимость

Ключи `module_map.json` остались короткими именами файлов. Поле `src` каждой записи содержит действующий путь. В `index.json` добавлены `folder`, `ida_function_start` и, при наличии, `ida_alias`. В `source_layout.json` раздел `files` связывает старый путь с новым, а `ida.prefix_sha256` хранит хеши сравнённых участков длиной 32 байта. Ранние архивы в каталоге `earlier` сохранены в прежнем виде.
