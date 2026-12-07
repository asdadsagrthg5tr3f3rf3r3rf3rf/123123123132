#!/bin/sh
# Isolated logic checks only. This is NOT a Windows x86 ABI/build/game test.
set -eu
T=$(CDPATH= cd -- "$(dirname -- "$0")" && pwd)
if [ -f "$T/../source/CMakeLists.txt" ]; then
    cd "$T/../source"
else
    cd "$T/.."
fi
CXX=${CXX:-g++}
D=$(mktemp -d)
trap 'rm -rf "$D"' EXIT
F='-std=c++20 -ffunction-sections -fdata-sections'
build() { name=$1; shift; "$CXX" $F -Iinclude -Isrc/rage -I"$T/portable_stubs" '-Dstatic_assert(...)=' -D__stdcall= "$T/test_$name.cpp" "$@" -Wl,--gc-sections -o "$D/$name"; "$D/$name"; echo "$name: PASS"; }
build history src/resolver_runtime/lag_record.cpp src/resolver.cpp src/math.cpp
build environment src/resolver_runtime/environment_score.cpp src/resolver_runtime/attempts.cpp src/resolver.cpp
build feedback_queue
build events src/events/game_events.cpp src/config.cpp src/config_storage/registry_binding.cpp
build next_attempt_bounds src/resolver_runtime/next_attempt.cpp
build matrix_guard src/resolver_runtime/build.cpp src/lagcomp/extrapolated_record.cpp
build missing_state src/lagcomp/extrapolated_record.cpp src/client/player_state.cpp
build interpolation src/lagcomp/matrix_interpolation.cpp src/lagcomp/interpolation.cpp src/lagcomp/records.cpp src/animation/bones.cpp src/math.cpp
build resolver_feedback_guard
build real_queue src/rage/shot_feedback.cpp src/resolver_runtime/lag_record.cpp src/resolver_runtime/next_attempt.cpp src/engine/build_eye_adjustment_bindings.cpp src/client/player_state.cpp src/lagcomp/records.cpp src/events/event_name_storage.cpp src/math.cpp src/rage_damage.cpp src/config.cpp src/config_storage/registry_binding.cpp
