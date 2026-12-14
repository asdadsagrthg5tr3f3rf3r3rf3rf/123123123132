#!/bin/sh
# Host-only logic/syntax checks, NOT Windows x86 ABI or in-game validation.
set -eu
cd "$(dirname "$0")/.."
CXX=${CXX:-g++}
D=$(mktemp -d)
trap 'rm -rf "$D"' EXIT
F='-std=c++20 -ffunction-sections -fdata-sections -Iinclude -Itests_manual/portable_stubs -D__stdcall= -D__cdecl='
"$CXX" $F '-Dstatic_assert(...)=' -include tests_manual/portable_stubs/msvc_strings.hpp tests_manual/test_knife_world.cpp src/skins/sequences.cpp src/skins/models.cpp -Wl,--gc-sections -o "$D/knife"
"$D/knife"
echo 'Knife held-world update, unchanged weapon index, ownership, invalid handles, selection and precache guards: PASS'
"$CXX" $F '-Dstatic_assert(...)=' -include tests_manual/portable_stubs/clipboard.hpp tests_manual/test_warning_ring.cpp src/esp/grenade_prediction_warning.cpp src/color_picker.cpp -Wl,--gc-sections -o "$D/ring"
"$D/ring"
echo 'Two-sided warning arc, caps, icon colors, labels and lifetime gates: PASS'
"$CXX" -Itests_manual/feature_stubs $F '-Dstatic_assert(...)=' tests_manual/test_agent_additions.cpp src/skins/native_catalog.cpp src/esp/other_config.cpp src/misc/config.cpp src/config.cpp src/config_storage/registry_binding.cpp src/config_storage/blob_value.cpp src/config_storage/native_blob.cpp src/events/game_events.cpp -Wl,--gc-sections -o "$D/agents"
"$D/agents"
echo 'Agent choices/paths, old indices, no duplicate builtins, custom ring color absent: PASS'
"$CXX" $F -Wall -Wextra -Werror -fsyntax-only '-Dstatic_assert(...)=' -include tests_manual/portable_stubs/msvc_strings.hpp src/skins/sequences.cpp src/skins/native_sequence_update.cpp src/esp/grenade_prediction_warning.cpp src/skins/native_catalog.cpp src/menu/other_esp_menu.cpp src/esp/other_config.cpp src/misc/config.cpp src/esp/grenade_live_hud.cpp
echo 'Changed translation units, host syntax with warnings-as-errors: PASS'
"$CXX" $F -Wall -Wextra -Werror -D_GLIBCXX_ASSERTIONS '-Dstatic_assert(...)=' tests_manual/test_fake_pose.cpp src/effects/model_render_fake.cpp -Wl,--gc-sections -o "$D/fake"
"$D/fake"
echo 'Fake pose transform, age, reset/empty input, buffer capacity and integer boundary: PASS'
"$CXX" $F -Wall -Wextra -Werror -fsyntax-only '-Dstatic_assert(...)=' -include tests_manual/portable_stubs/msvc_strings.hpp src/effects/model_hooks.cpp src/effects/model_render_fake.cpp
echo 'Fake hook and matrix builder, host syntax with warnings-as-errors: PASS'
echo 'NOT TESTED: Windows x86 compilation/linking, DLL loading, model assets, or in-game rendering.'
