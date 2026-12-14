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

## FPS и время кадра

Сравнивайте один и тот же эпизод с одинаковыми настройками. Сначала оставьте Rage включённым и переключите только RESOLVED и RESOLVING. Затем сравните с выключенным Rage. Учитывайте время кадра, пики var и число видимых игроков. Для текста ESP соседние буквы из одной текстуры теперь передаются одним списком треугольников. Смена текстуры, прозрачности или переполнение буфера могут разделить список.

Штатный профилировщик выключен по умолчанию. В интерфейсе `SkeetReadHistoryProfile` сохранены этапы 0–3. Добавлены этапы 4 для выбора записей, 5 для сканирования одной записи, 6 для финальной проверки вероятности, 7 для подготовки встроенных флагов игрока и 8 для подготовки геометрии текста ESP. Данные показывают время на процессоре в микросекундах за вызов. Для сравнения важны число вызовов и p95/p99. Этап 8 не измеряет время исполнения на видеокарте.

## Предпросмотр ESP и нагрузка

В лобби CS:GO [Panorama](https://github.com/Aviarita/panorama/blob/cf5cca9adf97b521dfc6669bd30dc1b0f01dae33/panorama/scripts/common/characteranims.js#L101-L154) задаёт модель, предмет, команду и модификаторы для `ACT_CSGO_UIPLAYER_IDLE`. Предпросмотр использует существующий в проекте 3D-рендер и [набор анимаций меню](https://github.com/ryanocf/csgo-panorama-resources/blob/c08f9d8ca1204d3f890b52ab9e4aee628b57ffa5/resource/ui/econ/itemmodelpanelcharmainmenu.res#L28). Приоритет у [стойки CT с SSG 08](https://github.com/Aviarita/panorama/blob/cf5cca9adf97b521dfc6669bd30dc1b0f01dae33/panorama/scripts/common/characteranims.js#L644-L655) и [стойки T с винтовкой](https://github.com/Aviarita/panorama/blob/cf5cca9adf97b521dfc6669bd30dc1b0f01dae33/panorama/scripts/common/characteranims.js#L1143-L1204). Наличие последовательностей зависит от клиента. При отсутствии набора меню используется доступная поза агента. Если модель локального игрока недоступна, показывается Phoenix. В архиве нет игровых моделей.

Для проверки в клиенте откройте Visuals с разными агентами обеих команд. Поворот выполняется перетаскиванием, правая кнопка возвращает исходный угол. Включите все флаги, здоровье, деньги и подписи. Проверьте полный оборот, открытие палитры над панелью и переключение между двумя профилями с разными цветами. Для Visible используется Player, для Invisible используется Player behind wall. При одинаковых цветах и материале модель будет выглядеть одинаково. Для диагностики `SKEET_PREVIEW_DIAG_LOG` направляет сообщения в отладчик Windows.

Для замера нагрузки сравните этап 5 на расстояниях по обе стороны от 1 000 и 2 000 единиц. При сближении настройки допускают больше дополнительных точек. При поиске трёх лучших вариантов проверка пропускается, если три разные безопасные точки уже набрали максимальную оценку и новая точка не может вытеснить их. Порог урона сохраняется. Для Molotov сравните время кадра при росте и после стабилизации области огня. Геометрия хранится в мировых координатах, поэтому камера и затухание обновляются каждый кадр.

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
run_test record_cost -O2 src/client/player_state.cpp src/lagcomp/history.cpp
run_test preview_performance -O2
python3 tests_manual/test_esp_text_batch.py
```
