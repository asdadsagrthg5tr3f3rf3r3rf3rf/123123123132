# Проверка выбора записей Rage

Для обычной стрельбы Rage проверяет до трёх реальных записей в пределах разрешённого окна. Сначала отбрасываются неактуальные позы. Средняя запись выбирается по времени между допущенными крайними тиками. При равном расстоянии выбирается более свежая. При отсутствии подходящей записи выстрел пропускается. Особые ветки `weapon_kind_124 == 0` и `weapon_id_d8 == 31` сохраняют свой выбор по расстоянию.

Без активного Minimum damage override действует фиксированный порог 100 единиц расчётного урона, даже если у цели осталось меньше здоровья. При активном хоткее числа 1–100 берутся с ползунка override без снижения по здоровью. Auto и HP+N используют штатный расчёт. После отпускания клавиши в режиме Hold следующая команда снова получает 100. Урон перепроверяется и при открытом обзоре. Фактический результат определяет сервер.

Сначала сканируется свежая запись. Средняя и самая старая используются по очереди, если более свежая не дала подходящей точки при сканировании. Среди прошедших точек учитываются альтернативные позы, оценка вероятности и свежесть. Полный расчёт заканчивается на первом подтверждённом варианте. Если все точки отобранной записи отклонены на финальном этапе, её историю повторно в этой команде не сканируем. Перед отправкой сохраняется отдельная проверка позиции, порога и вероятности.

## Что смотреть в игре

- Проверьте переход 100 → 70 → 100 с override 70. До нажатия и после отпускания прогноз 99 должен отклоняться. При нажатии 69 отклоняется, 70 допускается при выполнении остальных условий.
- В логе выстрелов поле `min: 100` показывает применённый порог. При активном хоткее с порогом 70 появится `min: 70 (override)`. Поле `record` показывает `newest`, `middle`, `oldest` или `only`.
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
run_test reliable_records src/client/player_state.cpp src/lagcomp/history.cpp src/rage/{targeting,acquisition_basics}.cpp src/rage_damage.cpp src/math.cpp
```
