# Проверка выбора записей Rage

Для обычной стрельбы поиск охватывает все доступные записи непрерывной истории в разрешённом окне команды. В кольце помещаются 32 записи на цель. Время сервера, интерполяция и предел команды обычно сокращают этот диапазон. В HS дополнительно действуют прежние границы по времени и тику команды. Ветки `weapon_kind_124 == 0` и `weapon_id_d8 == 31` сохраняют свой выбор по расстоянию.

В каждом проходе берётся одна запись на цель. Сначала проверяются две самые свежие, затем изменения положения, анимации и состояния, затем оставшиеся тики. Проверка матриц и геометрии выполняется по мере обращения. При отказе на финальной проверке поиск продолжается в той же команде. Первый прошедший вариант заканчивает поиск. В худшем случае, когда нет подходящих точек, проверка всего окна может занять больше времени, чем прежний перебор трёх записей.

Когда реальные записи всех целей исчерпаны, при включённом `movement.rework` возможна одна попытка прогноза на цель. Для неё нужны актуальная опубликованная поза, непрерывная история, доступный бюджет и допустимый будущий тик. История сохраняет исходные матрицы. Перед отправкой повторно сверяются цель, поколение истории, исходная запись, подготовленная поза и тик команды.

## Minimum damage

Для всех записей цели используется одно значение из штатной подготовки настроек Rage. Обычный ползунок и активный override проходят через `rage_minimum_damage`. В проекте 0 означает Auto, для 1–99 применяется минимум из значения и HP + 5, для 100 и выше применяется HP + (значение − 100). Сохраняются штатные правила Delay shot и специальные настройки для `weapon_id_d8 == 31`. Поиск записей не назначает отдельный порог.

## Что смотреть в игре

- Проверьте обычное значение 35 и override 70 в режиме Hold при 100 HP с выключенным Delay shot. В логе поле `min` должно последовательно показать 35, 70 с отметкой override и снова 35. Повторите с 20 HP, Auto и HP+N.
- В одинаковом эпизоде с выходом из-за укрытия сравните `tick`, `record`, число проверок `scans` и число отказов `rejected`. Для прогноза смотрите `extrapolated` и прибавку `predicted`. Поле `eligible` учитывает записи после первичного отбора, до полной проверки матриц.
- Поле `search` отсчитывает время с начала непрерывного поиска по цели. Сюда может попасть время за укрытием. Отдельно смотрите `empty cmds` и `rejected cmds`. Чтобы измерить задержку от появления цели, сравните тик первого видимого кадра с командой выстрела.
- Проверьте смену цели, сброс истории, недоступную матрицу и окончательный отказ для первой найденной точки. Сравните частоту подтверждённого сервером урона при одинаковых условиях.

## FPS и время кадра

Сравнивайте один и тот же эпизод с одинаковыми настройками. Сначала оставьте Rage включённым и переключите только RESOLVED и RESOLVING. Затем сравните с выключенным Rage. Учитывайте время кадра, пики var и число видимых игроков. Для текста ESP соседние буквы из одной текстуры теперь передаются одним списком треугольников. Смена текстуры, прозрачности или переполнение буфера могут разделить список.

Штатный профилировщик выключен по умолчанию. В интерфейсе `SkeetReadHistoryProfile` сохранены этапы 0–3. Добавлены этапы 4 для выбора записей, 5 для сканирования одной записи, 6 для финальной проверки вероятности, 7 для подготовки встроенных флагов игрока и 8 для подготовки геометрии текста ESP. Этап 9 измеряет подготовку реальной записи, 10 — подготовку прогноза, 11 — поиск с финальными проверками. Этап 11 включает вложенные измерения, поэтому складывать их не нужно. Данные показывают время на процессоре в микросекундах за вызов. Для сравнения важны число вызовов и p95/p99. Этап 8 не измеряет время исполнения на видеокарте.

## Предпросмотр ESP и нагрузка

В лобби CS:GO [Panorama](https://github.com/Aviarita/panorama/blob/cf5cca9adf97b521dfc6669bd30dc1b0f01dae33/panorama/scripts/common/characteranims.js#L101-L154) задаёт модель, предмет, команду и модификаторы для `ACT_CSGO_UIPLAYER_IDLE`. Предпросмотр использует существующий в проекте 3D-рендер и [набор анимаций меню](https://github.com/ryanocf/csgo-panorama-resources/blob/c08f9d8ca1204d3f890b52ab9e4aee628b57ffa5/resource/ui/econ/itemmodelpanelcharmainmenu.res#L28). Приоритет у [стойки CT с SSG 08](https://github.com/Aviarita/panorama/blob/cf5cca9adf97b521dfc6669bd30dc1b0f01dae33/panorama/scripts/common/characteranims.js#L644-L655) и [стойки T с винтовкой](https://github.com/Aviarita/panorama/blob/cf5cca9adf97b521dfc6669bd30dc1b0f01dae33/panorama/scripts/common/characteranims.js#L1143-L1204). Наличие последовательностей зависит от клиента. При отсутствии набора меню используется доступная поза агента. Если модель локального игрока недоступна, показывается Phoenix. В архиве нет игровых моделей.

Для проверки в клиенте откройте Visuals с разными агентами обеих команд. Поворот выполняется перетаскиванием, правая кнопка возвращает исходный угол. Включите все флаги, здоровье, деньги и подписи. Проверьте полный оборот, открытие палитры над панелью и переключение между двумя профилями с разными цветами. Для Visible используется Player, для Invisible используется Player behind wall. При одинаковых цветах и материале модель будет выглядеть одинаково. Для диагностики `SKEET_PREVIEW_DIAG_LOG` направляет сообщения в отладчик Windows.

Для замера нагрузки сравните этап 5 на расстояниях по обе стороны от 1 000 и 2 000 единиц. При сближении настройки допускают больше дополнительных точек. При поиске трёх лучших вариантов проверка пропускается, если три разные безопасные точки уже набрали максимальную оценку и новая точка не может вытеснить их. Порог урона сохраняется. Для Molotov сравните время кадра при росте и после стабилизации области огня. Геометрия хранится в мировых координатах, поэтому камера и затухание обновляются каждый кадр.

## Когда включается коррекция

Боты с серверным признаком `fake_player` исключены. Для остальных целей собственная история углов обновляется только по новым сетевым данным. При включённом резольвере устойчивый поворот, джиттер, разрыв лаг-компенсации или откат симуляции включают коррекцию. Для проверки Fake Lag используется интервал обновлений. Достаточно интервала от трёх тиков или двух интервалов длиннее одного тика в последних четырёх записях. Такие интервалы возможны и при потере пакетов. Состояние возвращается к наблюдению после секунды стабильных данных. Ручной Force body yaw для человека сохраняется.

При наблюдении обычные анимации, основные матрицы и история продолжают обновляться. Перебор поз, обучение на промахах и индикаторы RESOLVED и RESOLVING отключены. При переходе между режимами старые записи с несовместимым типом позы исключаются из выбора. В логах `desync` показывает нормализованную разность угла взгляда и корпуса из одной записи. Серверное значение угла напрямую недоступно.

## Проверка визуальных изменений

Проверьте яркий цвет с низкой прозрачностью в обеих вкладках ESP. В самом предпросмотре модель остаётся непрозрачной, фон сохраняет цвет панели. Для заданного клиента проверяется расположение полей модели после создания объекта. При несовпадении доступен запасной силуэт. В отладочном режиме можно проверить выбор анимации по сообщению `preview root`.

Дуга появляется полной, расходится снизу и исчезает в верхней точке вместе с индикатором. Сравните HE, огонь и дым при приближении. У HE в центре сохранён урон, у огня и дыма показаны секунды. Цвет иконки зависит от дистанции до гранаты в полёте или до ближайшего огня. Дым остаётся белым. Видимость самого предупреждения по-прежнему зависит от прогнозируемой позиции.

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
run_test reliable_records src/client/player_state.cpp src/lagcomp/history.cpp src/rage/{targeting,acquisition_basics}.cpp src/rage_damage.cpp src/rage_selection.cpp src/resolver_runtime/lag_record.cpp src/lagcomp/records.cpp src/math.cpp
run_test record_cost -O2 src/client/player_state.cpp src/lagcomp/history.cpp
run_test record_scan src/rage/{single_target,acquisition_basics,record_candidates}.cpp src/client/{player_state,command_orchestrator}.cpp src/lagcomp/{history,timeline,records}.cpp src/rage_{points,hitboxes,damage,segments,point_scaling}.cpp src/math.cpp
run_test shot_consistency -Itests_manual/portable_stubs -D__stdcall= src/rage/{acquisition_basics,acquisition_state,pending_shot_publication}.cpp src/client/player_state.cpp src/lagcomp/{history,records}.cpp src/events/event_name_storage.cpp src/resolver.cpp src/math.cpp src/config.cpp src/config_storage/registry_binding.cpp
run_test preview_performance -O2
run_test activity_timer -O2
bash tests_manual/run_cosmetic_checks.sh
python3 tests_manual/test_esp_text_batch.py
```
