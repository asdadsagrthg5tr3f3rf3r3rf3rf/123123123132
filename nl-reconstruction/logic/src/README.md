# Исходники по папкам

Здесь 41 файлов C++ и 241 основных адресов. Откройте [карту перемещений и источников имён](../FOLDER_MAP.md), чтобы найти прежний файл или проверить происхождение каталога. Для поиска по адресу есть [указатель функций](../README_reconstruction.md).

| Папка | Файлы | Адреса | Основание для имени |
|---|---:|---:|---|
| [checksums](checksums/) | 2 | 1 | по назначению |
| [cryptopp](cryptopp/) | 7 | 35 | библиотека и метки IDA |
| [neverlose](neverlose/) | 2 | 2 | проект SDK |
| [neverlose/lua](neverlose/lua/) | 1 | 13 | по назначению |
| [neverlose/network](neverlose/network/) | 7 | 7 | проект и namespace SDK |
| [nlohmann](nlohmann/) | 1 | 9 | путь в json.hpp |
| [nlohmann/detail](nlohmann/detail/) | 3 | 37 | путь в json.hpp |
| [nlohmann/detail/input](nlohmann/detail/input/) | 9 | 73 | путь в json.hpp |
| [nlohmann/detail/iterators](nlohmann/detail/iterators/) | 1 | 7 | путь в json.hpp |
| [nlohmann/detail/output](nlohmann/detail/output/) | 1 | 1 | путь в json.hpp |
| [runtime](runtime/) | 3 | 32 | по назначению |
| [runtime/streams](runtime/streams/) | 3 | 18 | по назначению |
| [websocketpp/transport/asio](websocketpp/transport/asio/) | 1 | 6 | метка IDA |

## Модули

### checksums

Операции над контрольными суммами и хешами. Привязка к конкретному каталогу библиотеки не известна.

- [crc32.cpp](checksums/crc32.cpp) — Фрагмент общей функции, проверенный по таблице CRC32. Не отдельная точка входа.
- [sha256_transform.cpp](checksums/sha256_transform.cpp) — Обработка полных блоков SHA-256. Имя исходного файла библиотеки неизвестно.

### cryptopp

У ряда методов есть метки cryptopp:: в IDA. В образе сохранились строки CryptoPP в RTTI. Регистр каталога выбран по меткам.

- [base_encoding.cpp](cryptopp/base_encoding.cpp) — Классы кодирования, декодирования и группировки, сходство с API библиотеки.
- [buffered_filter.cpp](cryptopp/buffered_filter.cpp) — Три метки IDA для FilterWithBufferedInput и StreamTransformationFilter.
- [crypto_buffers.cpp](cryptopp/crypto_buffers.cpp) — Приёмники и хранилища данных. Одна метка IDA шире наблюдений в модели.
- [crypto_channels.cpp](cryptopp/crypto_channels.cpp) — Передача параметров через виртуальные методы с разным числом аргументов.
- [crypto_parameters.cpp](cryptopp/crypto_parameters.cpp) — Метки Algorithm и SimpleKeyingInterface в IDA согласуются с назначением части проверок.
- [hash_blocks.cpp](cryptopp/hash_blocks.cpp) — Блочная обработка в соседней группе функций библиотеки. Заголовок не установлен.
- [integer_input.cpp](cryptopp/integer_input.cpp) — Чтение целого из последовательности байтов, расположение рядом с группой библиотеки.

### neverlose

Имя проекта в neverlose.sln. Отнесение к нему кода DLL условно.

- [entry_point.cpp](neverlose/entry_point.cpp) — Вход в образ указан в отчётах. Исходная папка точки входа неизвестна.
- [render_targets.cpp](neverlose/render_targets.cpp) — В видимой ветви обращение к Requestor. Рендеринг и принадлежность к gui не доказаны.

### neverlose/lua

Строка LuaJIT найдена в образе. Стек и ссылки характерны для Lua. Имя каталога выбрано по роли.

- [lua_references.cpp](neverlose/lua/lua_references.cpp) — Операции со стеком, проверка типов и перенос ссылок. Точный слой интеграции неизвестен.

### neverlose/network

В neverlosesdk.hpp внутри neverlosesdk объявлены network, Requestor и Client. Иерархия папок реконструирована.

- [auth_serial.cpp](neverlose/network/auth_serial.cpp) — Метод GetSerial объявлен у network::Requestor. Семантика вычисления не установлена.
- [lua_query.cpp](neverlose/network/lua_query.cpp) — QueryLuaLibrary относится к Requestor по SDK. Имя GetLuaLib встречается в IDA.
- [protocol.cpp](neverlose/network/protocol.cpp) — Две ссылки на строки. Установленной вызывающей функции нет.
- [requestor.cpp](neverlose/network/requestor.cpp) — Интерфейс Requestor и получение экземпляра по SDK. IDA использует написание Requester.
- [requestor_arguments.cpp](neverlose/network/requestor_arguments.cpp) — Временные аргументы и две неоднозначные метки IDA. Принадлежность Requestor предположительна.
- [requestor_send.cpp](neverlose/network/requestor_send.cpp) — Метод MakeRequest объявлен у network::Requestor. Реализация полностью не наблюдалась.
- [ws_client.cpp](neverlose/network/ws_client.cpp) — В SDK есть network::Client. IDA помечает точку входа как Client::send_wrap.

### nlohmann

В комплектном json.hpp есть nlohmann/json_fwd.hpp. Имя nlohmann::json встречается и в метках IDA.

- [json_values.cpp](nlohmann/json_values.cpp) — Операции над значениями, у 0x413caa20 метка nlohmann::json::operator[].

### nlohmann/detail

В json.hpp указаны detail/exceptions.hpp и detail/value_t.hpp. Часть процедур реализует операции стандартной библиотеки.

- [json_array_growth.cpp](nlohmann/detail/json_array_growth.cpp) — Специализации расширения массивов JSON со значениями разных типов.
- [json_diagnostics.cpp](nlohmann/detail/json_diagnostics.cpp) — Обработка ошибок и формирование сообщений. Вспомогательные строки используются и вне JSON.
- [json_storage.cpp](nlohmann/detail/json_storage.cpp) — Хранение ключей дерева и строк, в том числе общие специализации STL.

### nlohmann/detail/input

В json.hpp указаны detail/input/binary_reader.hpp, json_sax.hpp, lexer.hpp и parser.hpp.

- [binary_json.cpp](nlohmann/detail/input/binary_json.cpp) — Чтение бинарных значений и документов BSON.
- [binary_numbers.cpp](nlohmann/detail/input/binary_numbers.cpp) — Чтение чисел разной разрядности для двоичных форматов.
- [cbor_reader.cpp](nlohmann/detail/input/cbor_reader.cpp) — Чтение и диспетчеризация CBOR.
- [json_callbacks.cpp](nlohmann/detail/input/json_callbacks.cpp) — События фильтрующего варианта SAX и условная вставка элементов.
- [json_document.cpp](nlohmann/detail/input/json_document.cpp) — Построение дерева документа и поддержка стека парсера.
- [json_events.cpp](nlohmann/detail/input/json_events.cpp) — События SAX, открытие контейнеров и ошибки чтения.
- [json_lexer.cpp](nlohmann/detail/input/json_lexer.cpp) — Разделители, литералы, числа, строки и Unicode.
- [json_token_parser.cpp](nlohmann/detail/input/json_token_parser.cpp) — Диспетчеры токенов, проверка конца документа.
- [ubjson_reader.cpp](nlohmann/detail/input/ubjson_reader.cpp) — Чтение UBJSON, включая текстовое представление числа.

### nlohmann/detail/iterators

В json.hpp указан detail/iterators/iter_impl.hpp.

- [json_iterators.cpp](nlohmann/detail/iterators/json_iterators.cpp) — Сравнение позиций, доступ к текущему элементу и удаление по итератору.

### nlohmann/detail/output

В json.hpp указан detail/output/serializer.hpp.

- [json_text.cpp](nlohmann/detail/output/json_text.cpp) — Экранирование UTF-8 при выдаче текста.

### runtime

Память, исключения и поддержка среды выполнения. Код CRT, STL и приложения может пересекаться.

- [buffer_allocation.cpp](runtime/buffer_allocation.cpp) — Выделение буферов и повторные попытки, конкретный владелец не установлен.
- [runtime_exceptions.cpp](runtime/runtime_exceptions.cpp) — Метки исключений C++ в IDA и вызовы обработчиков ошибок.
- [runtime_storage.cpp](runtime/runtime_storage.cpp) — Управление памятью и глобальными данными, включая операции вспомогательного проекта.

### runtime/streams

Группа ввода и вывода C++. Название выбрано по работе с потоками.

- [console_output.cpp](runtime/streams/console_output.cpp) — Форматированный вывод, в IDA есть метка log_function.
- [stream_lifetime.cpp](runtime/streams/stream_lifetime.cpp) — Инициализация и проверка состояния потоков и буферов.
- [stream_output.cpp](runtime/streams/stream_output.cpp) — Запись символов, чисел и диапазонов, сброс буфера.

### websocketpp/transport/asio

Порядок имён из websocketpp::transport::asio::endpoint::run. В образе есть строка websocketpp. Вложенность папок условна.

- [async_callbacks.cpp](websocketpp/transport/asio/async_callbacks.cpp) — У 0x41bfaad0 есть метка IDA. Остальные обработчики сгруппированы по работе с очередями и событиями.
