# Статус работ

Цель — имена файлов по операциям, карта адресов, модели всех функций Ghidra и проверка по исходным артефактам. Обработано 141 определение Ghidra. Для каждого сохранены полный листинг, запись в index.json и модель C++20 с заключительной таблицей модуля. Выборка r2 добавляет три тела. По машинному коду образа дополнительно разобраны двенадцать процедур. Добавлены вспомогательные операции числового ввода, binary16, EOF и BSON. Разобраны две таблицы лексеров JSON и переходы вложенных контейнеров. Текущая карта содержит 160 адресов и 35 файлов C++. Проверены экранирование UTF-8 в JSON, настройки Base-N и три обработчика строк CBOR и MessagePack.

Неполное покрытие связано с разрывами потока управления, отсутствием тел и неоднозначностью высокоуровневых типов. MISSING — исполнение оригинальных GetSerial, MakeRequest, QueryLuaLibrary и проверяемые выходные состояния. Эмулятор регистрирует обращения к подставным адресам. Сетевой ответ не определяет алгоритм оригинальной функции. Отдельные краткие модели не заменяют полный разбор всех ветвей. Восстановление обхода защиты, секретов и авторизационного обмена исключено.

Контрольные точки перечислены в verification_report.md. Для повторной сверки в рабочей среде использованы work/sha_source.py, work/rewrite.py, work/check_refined.sh, work/codec/test.sh, work/package.py и work/test_reader.py. В комплекте нет исполняемых файлов, бинарного дампа, сырых сообщений WebSocket или PNG. Подробный перечень находится в README_reconstruction.md.

## Проверенные команды

В рабочем каталоге /workspace выполнены следующие команды с кодом выхода 0.

```sh
python work/sha_source.py
python work/rewrite.py
bash work/check_refined.sh
bash work/codec/test.sh
python work/package.py
python work/test_reader.py
```

Команды компиляции и тестов из сценария приведены ниже для воспроизводимости. Локальные действия для чтения отчётов не нужны.

```sh
set -eu
export ZIG_GLOBAL_CACHE_DIR=$PWD/work/zig-cache ZIG_LOCAL_CACHE_DIR=$PWD/work/local-cache
mkdir -p work/obj_logic
g++ -std=c++20 -Wall -Wextra -Werror -pedantic -fsyntax-only output/logic/src/*.cpp
for f in output/logic/src/*.cpp; do
 work/toolchain/ziglang/zig c++ -target x86-windows-gnu -std=c++20 -c "$f" -o "work/obj_logic/$(basename "$f").obj"
done
g++ -std=c++20 -Ioutput/logic work/verify_logic.cpp -lz -o work/verify_logic
work/verify_logic work/pe/nl_crack/neverlose/bins/nl.bin
g++ -std=c++20 -Ioutput/logic work/unit.cpp -o work/unit
work/unit
g++ -Ioutput/logic -std=c++20 -O2 -msha -msse4.1 work/sha_compare.cpp -lcrypto -o work/sha_compare
work/sha_compare
g++ -Ioutput/logic -std=c++20 -O2 -shared -fPIC work/json_compare.cpp -o work/json_compare.so
python work/json_compare.py
g++ -Ioutput/logic -std=c++20 -Wall -Wextra -Werror -O2 -shared -fPIC work/read_compare.cpp -o work/read_compare.so
python work/read_compare.py
```
Преобразование SHA-256 сверено с моделью SIMD и OpenSSL. Сравнение с исполнением исходной DLL не проводилось. Установление исходного ABI по одним ярлыкам не выполнялось.
