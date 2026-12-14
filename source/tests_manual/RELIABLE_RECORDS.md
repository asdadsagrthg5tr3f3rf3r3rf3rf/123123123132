# Проверка выбора записей Rage

Для обычной стрельбы Rage проверяет до трёх реальных записей в пределах разрешённого окна. Сначала отбрасываются неактуальные позы. Средняя запись выбирается по времени между допущенными крайними тиками. При равном расстоянии выбирается более свежая. При отсутствии подходящей записи выстрел пропускается. Особые ветки `weapon_kind_124 == 0` и `weapon_id_d8 == 31` сохраняют свой выбор по расстоянию.

В этом режиме минимальный прогнозируемый урон равен 1 HP. Приоритет имеют точки, прошедшие проверку альтернативных поз, затем сравниваются оценка вероятности попадания и свежесть. Указанный в настройках порог вероятности остаётся в силе. Сканирование записей одного игрока выполняется последовательно, поскольку они используют общие данные анимации. Расчёт финальной вероятности поддерживает пул рабочих потоков.

## Что смотреть в игре

- Включите лог выстрелов. Поле `record` показывает `newest`, `middle`, `oldest` или `only`.
- Поле `anim: corrected` означает, что исходную запись создали во время коррекции анимации. Метка `anim: captured` означает обычную запись. Когда для цели требуется коррекция, обычная запись не допускается.
- При отказе резолвера из-за смены истории сопоставьте `[history_reset]` и `[resolver]` по `cmd`, `id` и `target`. Причина сброса сама по себе не доказывает причину промаха.
- Для проверки результата сравнивайте долю выстрелов с подтверждённым уроном, число пропусков и время обработки команд на одинаковых условиях. Локальный тест не подтверждает серверное попадание.

## Изолированные проверки

Команды выполняются в Bash из корня проекта с GCC 14.2.0 на Linux. Они не собирают DLL. Временный каталог выводится на экран.

```bash
set -eu
checks=$(mktemp -d)
echo "$checks"
run_test() {
    local name="$1"
    shift
    g++ -std=c++20 -ffunction-sections -fdata-sections -Wl,--gc-sections -Iinclude tests_manual/test_"$name".cpp "$@" -o "$checks/$name"
    "$checks/$name"
    echo "$name OK"
}
run_test resolver_feedback_guard
run_test feedback_clock
run_test history_lifecycle src/client/player_state.cpp src/lagcomp/{history,interpolation,packet_capture,receive_timing,timeline,records}.cpp
run_test history_reset_log src/client/player_state.cpp src/lagcomp/history.cpp
run_test safe_hitchance src/rage/{scanning_geometry,scanning_chance,targeting_commit}.cpp src/rage_{safety,hitchance,geometry}.cpp src/math.cpp
run_test history_publication src/lagcomp/{history,timeline,receive_timing,records}.cpp src/rage/targeting_records.cpp src/resolver_runtime/{lag_record,attempts}.cpp src/resolver.cpp src/math.cpp
run_test animfix_defensive src/lagcomp/{defensive_timing,velocity_fix,history,records}.cpp src/client/player_state.cpp src/math.cpp
run_test matrix_guard src/resolver_runtime/build.cpp src/lagcomp/extrapolated_record.cpp src/math.cpp
run_test shot_record_guard src/rage/targeting_records.cpp src/lagcomp/{history,records}.cpp
run_test reliable_records src/client/player_state.cpp src/lagcomp/history.cpp src/rage/targeting.cpp
```
