# Привязка функций к модулям

Названия модулей описывают операции. Уверенность показывает, насколько доказана роль функции. Высокую оценку дают таблицы, проверенные переходы и прямые сравнения. Средняя означает, что роль согласуется с фрагментом листинга. Низкая отмечает гипотезу или привязку только по метаданным. Полноту реализации показывает отдельный [статус в карте](README_reconstruction.md).

| Модуль | Адрес | Функция | Уверенность | Основание и ограничения |
|---|---|---|---|---|
| [async_callbacks.cpp](src/async_callbacks.cpp) | 0x41bf1e70 | dispatchMessageCopy | средняя | Смещения даны в байтах. Состав копии, владение и точные параметры callback неизвестны. |
| [async_callbacks.cpp](src/async_callbacks.cpp) | 0x41bf7d50 | notifyWhenIdle | средняя | Наблюдается последовательность LOCK. Точные имена внешних вызовов неизвестны. |
| [async_callbacks.cpp](src/async_callbacks.cpp) | 0x41bfa0b0 | initializeContext | средняя | Восстановлен вход и три варианта с ошибкой. Назначение TLS по ярлыку эмуляции. |
| [async_callbacks.cpp](src/async_callbacks.cpp) | 0x41bfaad0 | onIdle | средняя | Показана ветвь нулевого счётчика. Назначение полного цикла не доказано. |
| [async_callbacks.cpp](src/async_callbacks.cpp) | 0x41bfad20 | dispatchAlternateMessage | средняя | Смещения даны в байтах. Состав копии, владение и точные параметры callback неизвестны. |
| [async_callbacks.cpp](src/async_callbacks.cpp) | 0x41c30d70 | dispatchEmbeddedMessage | средняя | Смещения даны в байтах. Состав копии, владение и точные параметры callback неизвестны. |
| [auth_serial.cpp](src/auth_serial.cpp) | 0x41bc78e0 | GetSerial | низкая | Видна модель метода SDK. Наблюдения из эмулятора не раскрывают нативную реализацию. |
| [base_encoding.cpp](src/base_encoding.cpp) | 0x41e68320 | requireParameter | средняя | Тип обязательного параметра определяется дескриптором. |
| [base_encoding.cpp](src/base_encoding.cpp) | 0x41e683f0 | configureBaseEncoder | средняя | Выделены проверка параметров и вычисление размеров. Выделение буфера FUN_41e51350 и исключения библиотеки не воспроизведены. |
| [base_encoding.cpp](src/base_encoding.cpp) | 0x41e687a0 | configureBaseDecoder | средняя | Выделены проверка параметров и вычисление размеров. Выделение буфера FUN_41e51350 и исключения библиотеки не воспроизведены. |
| [base_encoding.cpp](src/base_encoding.cpp) | 0x41e68ab0 | configureGrouping | средняя | Смена размера и очистка старых байтов свернуты в replaceBuffer. Условия обязательности полей см. в листинге. |
| [binary_json.cpp](src/binary_json.cpp) | 0x415432e0 | readBsonBinary | средняя | Упрощена разметка объекта. При EOF обработчик ошибок может бросить исключение. |
| [binary_json.cpp](src/binary_json.cpp) | 0x41546e50 | readPackedString | средняя | MessagePack предполагается по fixstr и str8/16/32. Общая модель чтения приведена в headers/string_reader.h. |
| [binary_json.cpp](src/binary_json.cpp) | 0x415476f0 | dispatchBsonRecord | средняя | Для массивов и вложенных документов оставлены адаптеры. Ветвь bool трактует EOF как ненулевое значение. |
| [binary_json.cpp](src/binary_json.cpp) | 0x41548100 | readBsonString | средняя | Аллокатор и исключения заменены ограниченным буфером и статусом. |
| [binary_numbers.cpp](src/binary_numbers.cpp) | 0x41543190 | readDword | высокая | Байты в образе и сопоставление результата и состояния с изолированной эмуляцией. |
| [binary_numbers.cpp](src/binary_numbers.cpp) | 0x415435e0 | readByte | высокая | Байты в образе и сопоставление результата и состояния с изолированной эмуляцией. |
| [binary_numbers.cpp](src/binary_numbers.cpp) | 0x41544190 | readBsonDword | высокая | Байты в образе и сопоставление результата и состояния с изолированной эмуляцией. |
| [binary_numbers.cpp](src/binary_numbers.cpp) | 0x415442f0 | readQword | высокая | Байты в образе и сопоставление результата и состояния с изолированной эмуляцией. |
| [binary_numbers.cpp](src/binary_numbers.cpp) | 0x41545260 | readWord | высокая | Байты в образе и сопоставление результата и состояния с изолированной эмуляцией. |
| [binary_numbers.cpp](src/binary_numbers.cpp) | 0x41545300 | halfMagnitude | высокая | Инструкции x86 и полная проверка binary16. |
| [binary_numbers.cpp](src/binary_numbers.cpp) | 0x41551310 | checkInput | средняя | Обработчик исключений заменён функцией обратного вызова. |
| [buffer_allocation.cpp](src/buffer_allocation.cpp) | 0x41bce350 | leaseTailBuffer | средняя | tryCache сворачивает выбор двух указателей и обновление байта вместимости. Размеры считаются в x86. |
| [buffer_allocation.cpp](src/buffer_allocation.cpp) | 0x41beed60 | leaseMiddleBuffer | средняя | tryCache сворачивает выбор двух указателей и обновление байта вместимости. Размеры считаются в x86. |
| [buffer_allocation.cpp](src/buffer_allocation.cpp) | 0x41bf6920 | leaseFrontBuffer | средняя | tryCache сворачивает выбор двух указателей и обновление байта вместимости. Размеры считаются в x86. |
| [buffer_allocation.cpp](src/buffer_allocation.cpp) | 0x41e5bae0 | retryAlignedAllocation | средняя | Ghidra указывает void, но вызывающий код читает результат. Возврат указателя предположителен. |
| [buffer_allocation.cpp](src/buffer_allocation.cpp) | 0x41e5bb70 | retryAllocation | средняя | Ghidra указывает void, но вызывающий код читает результат. Возврат указателя предположителен. |
| [buffered_filter.cpp](src/buffered_filter.cpp) | 0x41e55410 | configureFilterSizes | средняя | Модель конфигурации буфера. Связь со сторонней библиотекой не подтверждена. |
| [buffered_filter.cpp](src/buffered_filter.cpp) | 0x41e554d0 | flushBlockingFilter | средняя | Интерпретация флагов предварительная. Значимым может быть только младший байт. |
| [buffered_filter.cpp](src/buffered_filter.cpp) | 0x41e556a0 | feedBufferedFilter | средняя | Ветви кольцевого буфера и финализации объединены в операции модели. |
| [buffered_filter.cpp](src/buffered_filter.cpp) | 0x41e55d10 | initializeStreamFilter | средняя | Представлена инициализация до выбора схемы дополнения. |
| [buffered_filter.cpp](src/buffered_filter.cpp) | 0x41e55ea0 | chooseBlockPadding | средняя | Только выбор схемы. tailSize обозначает результат виртуального вызова +0x28. |
| [buffered_filter.cpp](src/buffered_filter.cpp) | 0x41e56220 | processFinalBlock | средняя | Модель семейств ветвей. Порядок преобразования и проверки см. в evidence. |
| [buffered_filter.cpp](src/buffered_filter.cpp) | 0x41e56df0 | constructBufferedFilter | средняя | Базовые конструкторы и владение присоединённым объектом сокращены. |
| [cbor_reader.cpp](src/cbor_reader.cpp) | 0x415438f0 | readByteString | высокая | Ветви маркеров и диагностические строки согласуются с CBOR. |
| [cbor_reader.cpp](src/cbor_reader.cpp) | 0x415492e0 | dispatchCborValue | высокая | Ветви маркеров и диагностические строки согласуются с CBOR. |
| [cbor_reader.cpp](src/cbor_reader.cpp) | 0x4154e190 | readTextString | высокая | Ветви маркеров и диагностические строки согласуются с CBOR. |
| [console_output.cpp](src/console_output.cpp) | 0x41bc0660 | writeFormattedBuffer | средняя | Только ветвь после форматирования. Не восстановлен полный возвращаемый тип. |
| [crc32.cpp](src/crc32.cpp) | 0x413c75c0 | crc32 | высокая | Фрагмент L796–830, таблица проверена по zlib. |
| [crypto_buffers.cpp](src/crypto_buffers.cpp) | 0x41e51cc0 | bindStringSink | средняя | Тип строки определяется дескриптором и не восстановлен. |
| [crypto_buffers.cpp](src/crypto_buffers.cpp) | 0x41e51f00 | bindAlternateStringSink | средняя | Тип строки определяется дескриптором и не восстановлен. |
| [crypto_buffers.cpp](src/crypto_buffers.cpp) | 0x41e56fe0 | bindArraySink | средняя | Тип длины предполагается 32-битным. |
| [crypto_buffers.cpp](src/crypto_buffers.cpp) | 0x41e57200 | bindStringStore | средняя | Семантика владения сохранённым указателем не установлена. |
| [crypto_buffers.cpp](src/crypto_buffers.cpp) | 0x41e57580 | resizeAndProcessBuffer | средняя | Полная резервная ветвь не установлена. Выбор алгоритма по длине не делается. |
| [crypto_buffers.cpp](src/crypto_buffers.cpp) | 0x41e678c0 | accumulateBlockBytes | средняя | Модель ожидает ненулевой размер блока и неизменный результат +0x24. Входные VA не разыменовываются. |
| [crypto_channels.cpp](src/crypto_channels.cpp) | 0x41e53da0 | forwardSingle | средняя | Поле +0x10 интерпретировано как длина имени канала. |
| [crypto_channels.cpp](src/crypto_channels.cpp) | 0x41e53e20 | forwardFour | средняя | Поле +0x10 интерпретировано как длина имени канала. |
| [crypto_channels.cpp](src/crypto_channels.cpp) | 0x41e53ee0 | forwardThree | средняя | Поле +0x10 интерпретировано как длина имени канала. |
| [crypto_channels.cpp](src/crypto_channels.cpp) | 0x41e53f70 | forwardPair | средняя | Поле +0x10 интерпретировано как длина имени канала. |
| [crypto_parameters.cpp](src/crypto_parameters.cpp) | 0x4158e900 | checkFeedbackSize | средняя | Текст исключения сокращён. configured соответствует полю +0x14. |
| [crypto_parameters.cpp](src/crypto_parameters.cpp) | 0x41e50eb0 | checkParameterType | средняя | Аргументы TypeInfo названы условно. |
| [crypto_parameters.cpp](src/crypto_parameters.cpp) | 0x41e51160 | checkWordCount | средняя | Тип исключения заменён диагностикой. Сравнение беззнаковое. |
| [crypto_parameters.cpp](src/crypto_parameters.cpp) | 0x41e527c0 | checkAlgorithmAvailability | средняя | Назначение двух проверок по отдельности не установлено. |
| [crypto_parameters.cpp](src/crypto_parameters.cpp) | 0x41e528a0 | setKeyIfValid | средняя | Интерпретация длины ключа косвенная. Текст исключения формируется отдельно. |
| [crypto_parameters.cpp](src/crypto_parameters.cpp) | 0x41e52a40 | checkNullIv | средняя | Тип исключения и имя виртуального метода неизвестны. |
| [crypto_parameters.cpp](src/crypto_parameters.cpp) | 0x41e52ae0 | resolveIvLength | средняя | Выходы виртуальных методов +0x20, +0x24 и +0x28 представлены параметрами. |
| [crypto_parameters.cpp](src/crypto_parameters.cpp) | 0x41e52cd0 | readIvOption | средняя | Получение параметра двумя способами. Владение буфером и длина второго варианта неоднозначны. |
| [crypto_parameters.cpp](src/crypto_parameters.cpp) | 0x41e53090 | transformWithOptionalSpecialBlock | средняя | Смысл входного и выходного указателей предположителен. |
| [crypto_parameters.cpp](src/crypto_parameters.cpp) | 0x41e53150 | compareTruncatedDigest | средняя | Семантика результата сравнения и свойства времени исполнения не установлены. |
| [crypto_parameters.cpp](src/crypto_parameters.cpp) | 0x41e532e0 | validateDigestLength | средняя | Размер возвращается через vtable +0x20. Тип исключения упрощён. |
| [entry_point.cpp](src/entry_point.cpp) | 0x412a0a00 | entry_point | низкая | Два вызова по r2. Назначение точки входа не установлено. |
| [hash_blocks.cpp](src/hash_blocks.cpp) | 0x41e59da0 | processSingleBlock | высокая | Прямые вызовы подтверждённого преобразования, блок 64 байта. |
| [hash_blocks.cpp](src/hash_blocks.cpp) | 0x41e59e00 | processFullBlocks | высокая | Прямые вызовы подтверждённого преобразования, блок 64 байта. |
| [integer_input.cpp](src/integer_input.cpp) | 0x41e5c280 | readBigEndianInteger | средняя | Вызовы +0x54 и +0x4c возвращают байт через выходной параметр. Здесь байт показан результатом. |
| [json_array_growth.cpp](src/json_array_growth.cpp) | 0x41543630 | growBoolean | высокая | Вставка в массив, тег 4 и один байт. Перенос значений показан через индексы. Освобождение памяти и раскрутка стека адаптированы. |
| [json_array_growth.cpp](src/json_array_growth.cpp) | 0x415463a0 | growString | высокая | Вставка в массив, тег 3 и копия строки. Перенос значений показан через индексы. Освобождение памяти и раскрутка стека адаптированы. |
| [json_array_growth.cpp](src/json_array_growth.cpp) | 0x4154b000 | growUnsigned | высокая | Вставка в массив, тег 6 и два слова. Перенос значений показан через индексы. Освобождение памяти и раскрутка стека адаптированы. |
| [json_array_growth.cpp](src/json_array_growth.cpp) | 0x4154b480 | growNull | высокая | Вставка в массив, тег 0 и пустой указатель. Перенос значений показан через индексы. Освобождение памяти и раскрутка стека адаптированы. |
| [json_array_growth.cpp](src/json_array_growth.cpp) | 0x4154c570 | growSigned | высокая | Вставка в массив, тег 5 и два слова. Перенос значений показан через индексы. Освобождение памяти и раскрутка стека адаптированы. |
| [json_array_growth.cpp](src/json_array_growth.cpp) | 0x4154ef50 | growReal | высокая | Вставка в массив, тег 7 и double. Перенос значений показан через индексы. Освобождение памяти и раскрутка стека адаптированы. |
| [json_array_growth.cpp](src/json_array_growth.cpp) | 0x41551970 | growBinary | высокая | Вставка в массив, тег 8 и копия двоичного значения. Перенос значений показан через индексы. Освобождение памяти и раскрутка стека адаптированы. |
| [json_array_growth.cpp](src/json_array_growth.cpp) | 0x41554480 | growContainer | высокая | Вставка в массив, тип из аргумента и вызов initialValue. Перенос значений показан через индексы. Освобождение памяти и раскрутка стека адаптированы. |
| [json_diagnostics.cpp](src/json_diagnostics.cpp) | 0x412a7f70 | signedDecimal | высокая | Деление и знак для 32-битного кода. Выход представлен строкой модели. |
| [json_diagnostics.cpp](src/json_diagnostics.cpp) | 0x412aba50 | joinException | высокая | Объединение пяти фрагментов префикса. Параметры переданы в виде ограниченных строк. |
| [json_diagnostics.cpp](src/json_diagnostics.cpp) | 0x412abcd0 | joinToken | высокая | Здесь склеиваются две C-строки. В модели переданы уже вычисленные длины. |
| [json_diagnostics.cpp](src/json_diagnostics.cpp) | 0x412b5500 | growText | высокая | Разобран путь с одинаковым приростом и длиной копируемого текста. Реальный аллокатор не используется. |
| [json_diagnostics.cpp](src/json_diagnostics.cpp) | 0x412bc730 | unsignedDecimal | высокая | Преобразование без знака, включая 0. Исходный объект строки заменён std::string. |
| [json_diagnostics.cpp](src/json_diagnostics.cpp) | 0x412bec10 | appendCode | высокая | Символ, строка и C-строка добавляются к готовому буферу. Показан путь записи кода исключения. |
| [json_diagnostics.cpp](src/json_diagnostics.cpp) | 0x412c58d0 | rangeError | высокая | Восстановлен текст out_of_range. Исключение и раскрутка стека не создаются. |
| [json_diagnostics.cpp](src/json_diagnostics.cpp) | 0x412d0190 | appendThree | высокая | Добавление трёх строк в переданный объект. Для ошибки 406 средняя строка пуста. |
| [json_diagnostics.cpp](src/json_diagnostics.cpp) | 0x41312570 | growCharacter | высокая | Рост строки с добавлением одного байта. Нуль после него обеспечивает std::string. |
| [json_diagnostics.cpp](src/json_diagnostics.cpp) | 0x4131a060 | reserveText | средняя | У вызывающего кода длина немедленно сбрасывается. Здесь сохранена ёмкость без промежуточного изменения длины. |
| [json_diagnostics.cpp](src/json_diagnostics.cpp) | 0x4142fc20 | joinPosition | высокая | Префикс и три фрагмента описания позиции. Сохранён порядок аргументов. |
| [json_diagnostics.cpp](src/json_diagnostics.cpp) | 0x4143be50 | appendPosition | высокая | Номер строки, метка и номер столбца. Длины строк получены заранее. |
| [json_diagnostics.cpp](src/json_diagnostics.cpp) | 0x41545370 | appendDetail | высокая | Последние три фрагмента текста ошибки. Память выделяет библиотека хоста. |
| [json_diagnostics.cpp](src/json_diagnostics.cpp) | 0x4154c830 | appendParseMessage | высокая | Первые три фрагмента и передача остальных в 0x41545370. Выходом модели служит строка. |
| [json_diagnostics.cpp](src/json_diagnostics.cpp) | 0x41586760 | appendQuoted | высокая | Добавляются C-строка, строка заданной длины и символ. Символ используется также для пробела. |
| [json_diagnostics.cpp](src/json_diagnostics.cpp) | 0x415883a0 | joinQuoted | высокая | Вычисление длины и передача в 0x41586760. Прототип адаптирован. |
| [json_diagnostics.cpp](src/json_diagnostics.cpp) | 0x4158a080 | joinLastRead | высокая | Описание лексической ошибки и последнего ввода. Прототип адаптирован. |
| [json_document.cpp](src/json_document.cpp) | 0x412ff650 | exceptionPrefix | высокая | Структура префикса видна в константах и аргументах. Текст сверен в эмуляции, строка возвращается по значению. |
| [json_document.cpp](src/json_document.cpp) | 0x41312160 | findOrInsert | высокая | Сравнение ключей и результат вставки восстановлены. В красно-чёрном дереве ссылки представлены индексами. |
| [json_document.cpp](src/json_document.cpp) | 0x41517ff0 | tooManyBits | средняя | Текст исключения виден в образе. Тип исключения выведен по вызывающей функции. |
| [json_document.cpp](src/json_document.cpp) | 0x415238d0 | openGap | высокая | Перенос битов и проверка переполнения восстановлены. Ёмкость отслеживается явно, памятью управляет std::vector. |
| [json_document.cpp](src/json_document.cpp) | 0x415467e0 | putContainer | высокая | Разобраны корень, элемент массива и поле объекта. Адрес результата заменён индексом. |
| [json_document.cpp](src/json_document.cpp) | 0x41546970 | putUnsigned | высокая | Тег 6 и 64-битное значение. Вставка при расширении и разрушение заменённого объекта адаптированы. |
| [json_document.cpp](src/json_document.cpp) | 0x41546b80 | copyBinary | высокая | Данные, подтип и флаг копируются отдельно. Выравнивание больших буферов адаптировано. |
| [json_document.cpp](src/json_document.cpp) | 0x41546ce0 | putBoolean | высокая | Тег 4 и один байт полезного значения. В модели вход имеет тип bool. |
| [json_document.cpp](src/json_document.cpp) | 0x41548400 | initialValue | высокая | Восстановлены ветви таблицы инициализации. Незаписываемые старшие байты обнулены в модели. |
| [json_document.cpp](src/json_document.cpp) | 0x4154a4a0 | putNull | высокая | Тег 0. Неактивные поля модели обнулены. |
| [json_document.cpp](src/json_document.cpp) | 0x4154b9b0 | putString | высокая | Тег 3. Содержимое хранится в строке модели без имитации исходного аллокатора. |
| [json_document.cpp](src/json_document.cpp) | 0x41550080 | putBinary | высокая | Объект создаётся через 0x41546b80. Размеры и управление ресурсами заменены типами модели. |
| [json_document.cpp](src/json_document.cpp) | 0x41553b30 | putSigned | высокая | Тег 5 и 64-битное значение. Управление памятью и исключения адаптированы. |
| [json_document.cpp](src/json_document.cpp) | 0x41554ee0 | putReal | высокая | Тег 7. Сохраняются восемь байтов значения double. |
| [json_document.cpp](src/json_document.cpp) | 0x4157a6e0 | pushBit | высокая | В модели передан bool вместо указателя на один байт. Увеличение ёмкости адаптировано. |
| [json_document.cpp](src/json_document.cpp) | 0x4157c470 | parseError | высокая | Собран текст сообщения. Объект исключения и обработка стека не воспроизведены. |
| [json_document.cpp](src/json_document.cpp) | 0x4157d960 | formatPosition | высокая | Порядок строки и столбца подтверждён разбором вызовов. Прототип адаптирован. |
| [json_document.cpp](src/json_document.cpp) | 0x41582640 | syntaxMessage | высокая | Использованы строки из двух таблиц токенов. Преобразование временных строк и исключения упрощены. |
| [json_document.cpp](src/json_document.cpp) | 0x41587170 | eraseBit | высокая | Возвращаемый итератор представлен индексом. Входом служит допустимая позиция. |
| [json_events.cpp](src/json_events.cpp) | 0x415466a0 | startArray | средняя | Расположение стека установлено. Условия пропуска отфильтрованных значений сокращены. |
| [json_events.cpp](src/json_events.cpp) | 0x41549290 | failRead | средняя | Тип исключения не подменён типом из STL. rethrowConstructed обозначает вызов __CxxThrowException_8. |
| [json_events.cpp](src/json_events.cpp) | 0x41551c30 | startObject | средняя | Расположение стека установлено. Условия пропуска отфильтрованных значений сокращены. |
| [json_events.cpp](src/json_events.cpp) | 0x41578b50 | startFilteredObject | средняя | Расположение стека установлено. Условия пропуска отфильтрованных значений сокращены. |
| [json_events.cpp](src/json_events.cpp) | 0x415856d0 | finishFilteredObject | средняя | Условия удаления отброшенного узла сокращены. |
| [json_events.cpp](src/json_events.cpp) | 0x41585bb0 | startFilteredArray | средняя | Расположение стека установлено. Условия пропуска отфильтрованных значений сокращены. |
| [json_events.cpp](src/json_events.cpp) | 0x4158b020 | failFilteredParse | средняя | Тип исключения не подменён типом из STL. rethrowConstructed обозначает вызов __CxxThrowException_8. |
| [json_events.cpp](src/json_events.cpp) | 0x4158fc50 | failFilteredRead | средняя | Тип исключения не подменён типом из STL. rethrowConstructed обозначает вызов __CxxThrowException_8. |
| [json_events.cpp](src/json_events.cpp) | 0x4158fe10 | failParse | средняя | Тип исключения не подменён типом из STL. rethrowConstructed обозначает вызов __CxxThrowException_8. |
| [json_iterators.cpp](src/json_iterators.cpp) | 0x412bd370 | checkedValueAddress | средняя | Исключение упрощено до текста. Модель VA32 не разыменовывает адреса. |
| [json_iterators.cpp](src/json_iterators.cpp) | 0x41585d40 | eraseIterator | средняя | Возвращаемый итератор представлен объектом. Различия освобождения строки и бинарного буфера см. в листинге. |
| [json_iterators.cpp](src/json_iterators.cpp) | 0x41ac3270 | positionValueAddress | средняя | Исключение упрощено до текста. Модель VA32 не разыменовывает адреса. |
| [json_iterators.cpp](src/json_iterators.cpp) | 0x41af4190 | equalPositions | средняя | tag считывался из общего владельца. Текст исключения упрощён. |
| [json_lexer.cpp](src/json_lexer.cpp) | 0x41543fd0 | diagnosticToken | высокая | Формат управляющих байтов виден в образе. Выделение памяти и временные объекты адаптированы. |
| [json_lexer.cpp](src/json_lexer.cpp) | 0x415454d0 | readEmbeddedString | высокая | Операции декодирования проверены. Модель заменяет управление памятью стандартной строкой. |
| [json_lexer.cpp](src/json_lexer.cpp) | 0x41547380 | skipBom | высокая | Проверены потребление префикса и возврат первого байта. Исходная сигнатура условна. |
| [json_lexer.cpp](src/json_lexer.cpp) | 0x41547e80 | appendByte | высокая | Запись и завершающий ноль сохранены. Расширение буфера выполняет стандартная библиотека. |
| [json_lexer.cpp](src/json_lexer.cpp) | 0x4154b2c0 | acceptUtf8 | высокая | Проверены границы продолжений UTF-8. Массив диапазонов передан с явным размером. |
| [json_lexer.cpp](src/json_lexer.cpp) | 0x4154f590 | number | высокая | Лексические переходы проверены. Исходная CRT и локали, отличные от C, не воспроизведены. |
| [json_lexer.cpp](src/json_lexer.cpp) | 0x41550940 | skipWhitespace | высокая | Подтверждены четыре пробельных байта. Исключения аллокатора не моделируются. |
| [json_lexer.cpp](src/json_lexer.cpp) | 0x41551840 | readHexQuad | высокая | Проверены четырёхзначное чтение и остановка при ошибке. Тип возврата выбран по использованию. |
| [json_lexer.cpp](src/json_lexer.cpp) | 0x415528c0 | literal | высокая | Сравнение с шаблоном восстановлено для литералов true, false и null. |
| [json_lexer.cpp](src/json_lexer.cpp) | 0x41552c10 | skipComment | высокая | Условие разрешения комментариев находится у вызывающей функции. |
| [json_lexer.cpp](src/json_lexer.cpp) | 0x4158c8b0 | readDocumentString | высокая | Операции декодирования проверены. Модель заменяет управление памятью стандартной строкой. |
| [json_storage.cpp](src/json_storage.cpp) | 0x412ae620 | releasePending | средняя | Временный узел освобождается, если владение не передано. Вызовы системного аллокатора заменены операциями C++. |
| [json_storage.cpp](src/json_storage.cpp) | 0x412b6220 | treeTooLong | средняя | Строка map/set too long подтверждена. Исходный класс исключения не установлен. |
| [json_storage.cpp](src/json_storage.cpp) | 0x412c5390 | linkAndBalance | высокая | Восстановлены вставка, повороты и перекрашивание. Вместо адресов используются индексы. |
| [json_storage.cpp](src/json_storage.cpp) | 0x412cbf50 | stringTooLong | средняя | Строка string too long подтверждена. Исходный класс исключения не установлен. |
| [json_storage.cpp](src/json_storage.cpp) | 0x412f0f50 | growFrames | высокая | Рост массива 32-битных указателей на открытые контейнеры. В модели используются индексы. |
| [json_storage.cpp](src/json_storage.cpp) | 0x413096e0 | makePending | высокая | Начальные значения полей извлечены из x86. Выделение памяти и откат при исключении адаптированы. |
| [json_storage.cpp](src/json_storage.cpp) | 0x4130a840 | allocateCString | средняя | Строка из NUL-терминированного входа. Модель возвращает содержимое без выделения отдельного объекта. |
| [json_storage.cpp](src/json_storage.cpp) | 0x4131bff0 | makeCString | высокая | Длина определяется по первому нулю. Представление строки MSVC заменено структурой с явной ёмкостью. |
| [json_storage.cpp](src/json_storage.cpp) | 0x41327050 | copyStoredString | высокая | Копируются заданное число байтов и терминатор. Переносимый вариант хранит активную часть строки. |
| [json_storage.cpp](src/json_storage.cpp) | 0x413c5050 | findOrMove | высокая | При вставке исходная строка очищается. Указатель узла заменён индексом значения. |
| [json_storage.cpp](src/json_storage.cpp) | 0x41524f10 | growWords | высокая | Проверены формула роста и заполнение. Выровненное выделение памяти заменено std::vector. |
| [json_text.cpp](src/json_text.cpp) | 0x41434170 | escapeUtf8 | высокая | Таблицы UTF-8 в дампе и сравнение экранирования. |
| [json_token_parser.cpp](src/json_token_parser.cpp) | 0x41548ea0 | scanNumberToken | высокая | Ветви лексера и обработчики проверены по x86. Буферы, преобразование чисел и исключения адаптированы. |
| [json_token_parser.cpp](src/json_token_parser.cpp) | 0x41577af0 | dispatchParserTokens | средняя | Фильтрующий обработчик представлен событиями. Выделение памяти и возвраты обработчиков адаптированы. |
| [json_token_parser.cpp](src/json_token_parser.cpp) | 0x4157b040 | parseWithTrailingCheck | высокая | Запись тега 9 подтверждена по 0x4157b505. Модель отдельно сохраняет первую ошибку. Ветвь с фильтром неполна. |
| [json_token_parser.cpp](src/json_token_parser.cpp) | 0x4157bc60 | scanParserToken | высокая | Ветви лексера и обработчики проверены по x86. Буферы, преобразование чисел и исключения адаптированы. |
| [json_token_parser.cpp](src/json_token_parser.cpp) | 0x4158d780 | dispatchReaderTokens | высокая | Разбор, дерево и первая ошибка проверены по x86. Типы хоста заменяют память гостя и исключения. |
| [json_values.cpp](src/json_values.cpp) | 0x412a5610 | mergeObjectRange | средняя | Значение поля при конфликте ключей и рекурсивное слияние не установлены. |
| [json_values.cpp](src/json_values.cpp) | 0x412a6790 | indexObject | высокая | Подтверждена вставка с копированием ключа в 0x41312160. Псевдокод возвращает адрес поля +0x28. |
| [json_values.cpp](src/json_values.cpp) | 0x412a9b40 | appendMovedValue | средняя | Шаг элемента равен 16. Рост буфера не развёрнут. |
| [json_values.cpp](src/json_values.cpp) | 0x412bb6d0 | readUnsigned | средняя | Входы представляют альтернативы поля +8. Для double вне диапазона результат не проверен. |
| [json_values.cpp](src/json_values.cpp) | 0x412d31c0 | createFromInitializer | средняя | Модель проверки пар. Владение временными элементами не восстановлено. |
| [json_values.cpp](src/json_values.cpp) | 0x412d9f70 | readBooleanByte | средняя | Выходной байт возвращён по значению. В оригинале запись через указатель. |
| [json_values.cpp](src/json_values.cpp) | 0x41319870 | visitOwnedIterators | средняя | Показаны начальный вызов и проверка владельцев. Назначение блокировки предположительно. |
| [json_values.cpp](src/json_values.cpp) | 0x413caa20 | indexObjectCString | высокая | Подтверждена вставка с переносом ключа в 0x413c5050. Псевдокод возвращает адрес поля +0x28. |
| [json_values.cpp](src/json_values.cpp) | 0x41531c30 | appendCopiedValue | средняя | Шаг элемента равен 16. Рост буфера не развёрнут. |
| [lua_query.cpp](src/lua_query.cpp) | 0x41bc9670 | QueryLuaLibrary | низкая | Видна модель метода SDK. Наблюдения из эмулятора не раскрывают нативную реализацию. |
| [lua_references.cpp](src/lua_references.cpp) | 0x41a3e750 | checkCallbackAndResolve | средняя | Начальная проверка типа 6. Связь со стеком Lua вероятна. Жизненный цикл аргументов не восстановлен. |
| [lua_references.cpp](src/lua_references.cpp) | 0x41a5d960 | checkCallbackAndCopy | средняя | Начальная проверка типа 6. Связь со стеком Lua вероятна. Жизненный цикл аргументов не восстановлен. |
| [lua_references.cpp](src/lua_references.cpp) | 0x41a81bd0 | invokeWithStackTail | средняя | Вызов со значением -10000 похож на освобождение ссылки в реестре Lua. Сигнатура не установлена. |
| [lua_references.cpp](src/lua_references.cpp) | 0x41a82d00 | invokeWithLocalDescriptor | средняя | Вызов со значением -10000 похож на освобождение ссылки в реестре Lua. Сигнатура не установлена. |
| [lua_references.cpp](src/lua_references.cpp) | 0x41a88b80 | checkReferenceRange | средняя | Только проверка диапазона и выбор хранения аргумента. |
| [lua_references.cpp](src/lua_references.cpp) | 0x41aa60c0 | invokeWithStackCheck | средняя | Аргументы финального вызова частично известны. |
| [lua_references.cpp](src/lua_references.cpp) | 0x41ab9330 | visitJsonReference | средняя | Фрагмент одной ветви. Полный порядок обхода JSON и переходы между ветвями не установлены. |
| [lua_references.cpp](src/lua_references.cpp) | 0x41abf6b0 | invokeAlternateTail | средняя | Вызов со значением -10000 похож на освобождение ссылки в реестре Lua. Сигнатура не установлена. |
| [lua_references.cpp](src/lua_references.cpp) | 0x41ac9110 | copyOrResolveReference | средняя | Фрагмент ветвления. Назначение результирующего объекта не доказано. |
| [lua_references.cpp](src/lua_references.cpp) | 0x41ae8b60 | prepareStackReference | средняя | Смысл 21 как запаса стека предположителен. |
| [lua_references.cpp](src/lua_references.cpp) | 0x41af0d50 | checkCallbackAndPush | средняя | Начальная проверка типа 6. Связь со стеком Lua вероятна. Жизненный цикл аргументов не восстановлен. |
| [lua_references.cpp](src/lua_references.cpp) | 0x41b57450 | resolveRegistryReference | средняя | Показаны начальный доступ и конечное индексирование. Промежуточное преобразование не воспроизведено. |
| [lua_references.cpp](src/lua_references.cpp) | 0x41b62510 | formatStackDiagnostic | средняя | Роль функции установлена по форматированию и вызывающим ветвям. Выход не восстановлен. |
| [protocol.cpp](src/protocol.cpp) | 0x415890c0 | observations[1] | низкая | Связь со строкой. Вызывающая функция не установлена. |
| [protocol.cpp](src/protocol.cpp) | 0x415ecc45 | observations[2] | низкая | Связь со строкой. Вызывающая функция не установлена. |
| [render_targets.cpp](src/render_targets.cpp) | 0x413c75c0 | readRequestorTable | низкая | В Ghidra видны записи в стек перед вызовом. Тип и количество аргументов не установлены. CRC выделен отдельно. |
| [requestor.cpp](src/requestor.cpp) | 0x41bc9450 | Requestor_Instance | средняя | Граница медленной ветви уточнена по r2. Вспомогательные вызовы и смысл TLS не подтверждены. |
| [requestor_arguments.cpp](src/requestor_arguments.cpp) | 0x415e96c0 | prepareTemporaryArgument | низкая | Один из пяти участков. В теле 63 ссылки на запись C-строк. Виртуальный вызов по индексу 4 не доказывает, что сработала QueryLuaLibrary. |
| [requestor_arguments.cpp](src/requestor_arguments.cpp) | 0x41616c00 | dispatchTemporaryPair | низкая | Аргументы на стеке не согласуются с fn3 SDK. Не доказано, что это рендеринг. |
| [requestor_send.cpp](src/requestor_send.cpp) | 0x41bc98e0 | MakeRequest | низкая | Видна модель метода SDK. Наблюдения из эмулятора не раскрывают нативную реализацию. |
| [runtime_exceptions.cpp](src/runtime_exceptions.cpp) | 0x412a24c0 | throwArrayLength | средняя | Три слова объекта воспроизведены по стеку. Имя класса по одной таблице не доказано. |
| [runtime_exceptions.cpp](src/runtime_exceptions.cpp) | 0x413be780 | throwBadCast | средняя | Три слова объекта воспроизведены по стеку. Имя класса по одной таблице не доказано. |
| [runtime_exceptions.cpp](src/runtime_exceptions.cpp) | 0x414965b0 | throwEmptyObject | средняя | Три слова объекта воспроизведены по стеку. Имя класса по одной таблице не доказано. |
| [runtime_exceptions.cpp](src/runtime_exceptions.cpp) | 0x41b65350 | copyGlobalOrRethrow | средняя | Нулевые параметры похожи на повторный выброс MSVC. |
| [runtime_exceptions.cpp](src/runtime_exceptions.cpp) | 0x41bd6bc0 | throwEmptyCallback | средняя | Три слова объекта воспроизведены по стеку. Имя класса по одной таблице не доказано. |
| [runtime_exceptions.cpp](src/runtime_exceptions.cpp) | 0x41da8afc | throwIndexedSystemError | средняя | Тип кода ошибки и размер таблиц не подтверждены. |
| [runtime_exceptions.cpp](src/runtime_exceptions.cpp) | 0x41da8cb0 | throwAllocationFailure | средняя | Имя обозначает вид построения исключения. Точный тип требует RTTI. Нумерация по порядку в отчёте. |
| [runtime_exceptions.cpp](src/runtime_exceptions.cpp) | 0x41da8ccd | throwFirstMessageError | средняя | Имя обозначает вид построения исключения. Точный тип требует RTTI. Нумерация по порядку в отчёте. |
| [runtime_exceptions.cpp](src/runtime_exceptions.cpp) | 0x41da8ced | throwSecondMessageError | средняя | Имя обозначает вид построения исключения. Точный тип требует RTTI. Нумерация по порядку в отчёте. |
| [runtime_exceptions.cpp](src/runtime_exceptions.cpp) | 0x41da8d0d | throwThirdMessageError | средняя | Имя обозначает вид построения исключения. Точный тип требует RTTI. Нумерация по порядку в отчёте. |
| [runtime_exceptions.cpp](src/runtime_exceptions.cpp) | 0x41da8d2d | throwCustomMessageError | средняя | Имя обозначает вид построения исключения. Точный тип требует RTTI. Нумерация по порядку в отчёте. |
| [runtime_exceptions.cpp](src/runtime_exceptions.cpp) | 0x41da8dac | throwMissingCallable | средняя | Имя обозначает вид построения исключения. Точный тип требует RTTI. Нумерация по порядку в отчёте. |
| [runtime_exceptions.cpp](src/runtime_exceptions.cpp) | 0x41da8e77 | throwRegexError | средняя | Имя обозначает вид построения исключения. Точный тип требует RTTI. Нумерация по порядку в отчёте. |
| [runtime_exceptions.cpp](src/runtime_exceptions.cpp) | 0x41da9213 | copyAndRaiseException | средняя | Модель повторного выброса. Работа со стеком и временем жизни сокращена. |
| [runtime_exceptions.cpp](src/runtime_exceptions.cpp) | 0x41dcd210 | routeRuntimeDiagnostic | средняя | Пара косвенных вызовов похожа на вход и выход из блокировки. |
| [runtime_exceptions.cpp](src/runtime_exceptions.cpp) | 0x41e024ec | throwArrayLengthFromHelper | средняя | Имя обозначает вид построения исключения. Точный тип требует RTTI. Нумерация по порядку в отчёте. |
| [runtime_exceptions.cpp](src/runtime_exceptions.cpp) | 0x41e52010 | throwLibraryError | средняя | Имя обозначает вид построения исключения. Точный тип требует RTTI. Нумерация по порядку в отчёте. |
| [runtime_exceptions.cpp](src/runtime_exceptions.cpp) | 0x41f70f90 | throwComError | средняя | Имя обозначает вид построения исключения. Точный тип требует RTTI. Нумерация по порядку в отчёте. |
| [runtime_exceptions.cpp](src/runtime_exceptions.cpp) | 0x4200a118 | raiseCppExceptionTail | средняя | Финальный вызов. Более ранняя ветвь способна заменить метаданные. |
| [runtime_exceptions.cpp](src/runtime_exceptions.cpp) | 0x4200a6db | adjustDynamicCast | средняя | Смысл флагов выведен по MSVC RTTI. Вспомогательные обходы классов не декомпилированы. |
| [runtime_exceptions.cpp](src/runtime_exceptions.cpp) | 0x42035c07 | recordThreadException | средняя | Обе ветви не возвращаются по Ghidra. Данные CRT см. в листинге. |
| [runtime_exceptions.cpp](src/runtime_exceptions.cpp) | 0x42035fb6 | dispatchExceptionState | средняя | Сводка разбора исключений. Не воспроизводит поиск обработчиков и раскрутку стека. |
| [runtime_storage.cpp](src/runtime_storage.cpp) | 0x412a3310 | parseHexAndWildcards | средняя | Фрагмент разбора текста. Конечный потребитель и его результат не моделируются. |
| [runtime_storage.cpp](src/runtime_storage.cpp) | 0x41391230 | releaseGlobalRange | средняя | Расчёт размера и проверка метаданных аллокатора свернуты. |
| [runtime_storage.cpp](src/runtime_storage.cpp) | 0x413c7290 | releaseGuardedObject | средняя | Тип флагов неизвестен. Вызов по нулевому смещению может быть деструктором. |
| [runtime_storage.cpp](src/runtime_storage.cpp) | 0x415bb670 | initializeAndDispatch | средняя | Фрагмент общей инициализации. Назначение диспетчера не доказано. |
| [runtime_storage.cpp](src/runtime_storage.cpp) | 0x41da0ba0 | mem_dispatcher | низкая | Ghidra L39254 в логе сообщает об ошибке pcode. В r2 нет тела. |
| [sha256_transform.cpp](src/sha256_transform.cpp) | 0x41ebb510 | SHA256_transform | высокая | 64 константы, инструкции SHA-NI и сравнение состояний. |
| [stream_lifetime.cpp](src/stream_lifetime.cpp) | 0x413a47d0 | initializeStreamFields | средняя | Ветвь инициализации. Происхождение локали и назначение флага не установлены. |
| [stream_lifetime.cpp](src/stream_lifetime.cpp) | 0x413c7110 | checkStreamState | средняя | Предполагаемое закрытие буфера. Точный тип ресурса не определён. |
| [stream_lifetime.cpp](src/stream_lifetime.cpp) | 0x413cf630 | initBufferView | средняя | constructBase означает param_5 != 0. Назначение таблицы и флагов предварительное. |
| [stream_lifetime.cpp](src/stream_lifetime.cpp) | 0x415e9400 | initExtendedBufferView | средняя | constructBase означает param_5 != 0. Назначение таблицы и флагов предварительное. |
| [stream_lifetime.cpp](src/stream_lifetime.cpp) | 0x415f2300 | checkExtendedStreamState | средняя | Предполагаемое закрытие буфера. Точный тип ресурса не определён. |
| [stream_lifetime.cpp](src/stream_lifetime.cpp) | 0x419951e0 | initConsoleBuffer | средняя | constructBase означает param_5 != 0. Назначение таблицы и флагов предварительное. |
| [stream_output.cpp](src/stream_output.cpp) | 0x412cdf20 | putByte | средняя | Показана ветвь записи байта. Состояние потока, синхронизация и исключения сокращены. |
| [stream_output.cpp](src/stream_output.cpp) | 0x412da840 | writeSpan | средняя | Два слова длины объединены. Обработка исключений сокращена. |
| [stream_output.cpp](src/stream_output.cpp) | 0x412f6a60 | flushBuffer | средняя | Смысл связанных потоков выведен по рекурсивному вызову. |
| [stream_output.cpp](src/stream_output.cpp) | 0x412f8740 | syncWhenGood | средняя | Не моделируются маска исключений и очистка локального состояния. |
| [stream_output.cpp](src/stream_output.cpp) | 0x412ff910 | writePaddedCString | средняя | Успешная ветвь. Ошибки заполнения и состояния потока см. в листинге. |
| [stream_output.cpp](src/stream_output.cpp) | 0x4133b4a0 | writePaddedRange | средняя | Успешная ветвь. Ошибки заполнения и состояния потока см. в листинге. |
| [stream_output.cpp](src/stream_output.cpp) | 0x413ab410 | insertFloat | средняя | Смещение виртуального метода известно. Тип фасета и полный список аргументов предположительны. |
| [stream_output.cpp](src/stream_output.cpp) | 0x413ea9d0 | insertByteFacet | средняя | Смещение виртуального метода известно. Тип фасета и полный список аргументов предположительны. |
| [stream_output.cpp](src/stream_output.cpp) | 0x41417e70 | insertWordFacet | средняя | Смещение виртуального метода известно. Тип фасета и полный список аргументов предположительны. |
| [stream_output.cpp](src/stream_output.cpp) | 0x415e8b60 | insertNumericFacet | средняя | Смещение виртуального метода известно. Тип фасета и полный список аргументов предположительны. |
| [stream_output.cpp](src/stream_output.cpp) | 0x415e90d0 | insertScalarFacet | средняя | Смещение виртуального метода известно. Тип фасета и полный список аргументов предположительны. |
| [ubjson_reader.cpp](src/ubjson_reader.cpp) | 0x4154bcd0 | readHighPrecisionNumber | высокая | Лексер для числа восстановлен. Встроенный вариант использует локаль C и ограниченное представление ввода. |
| [ubjson_reader.cpp](src/ubjson_reader.cpp) | 0x4154cb70 | dispatchUbjsonValue | средняя | Биты float передаются адаптеру без преобразования. Вложенные контейнеры выполняет внешний обработчик. |
| [ubjson_reader.cpp](src/ubjson_reader.cpp) | 0x41550370 | readUbjsonLength | средняя | Вместо исходного указателя и флага AL возвращён статус. Ошибка конца ввода до тега проходит через default. |
| [ubjson_reader.cpp](src/ubjson_reader.cpp) | 0x41551f60 | readUbjsonString | средняя | Отрицательные длины не приводят к чтению байтов. Вместо динамической строки используется ограниченный буфер. |
| [ws_client.cpp](src/ws_client.cpp) | 0x41c16ea0 | ws_client_send_wrap | низкая | Два смещения vtable по r2. Назначение второго вызова по имени из отчёта. |
