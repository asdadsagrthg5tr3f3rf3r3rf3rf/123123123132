#!/bin/sh
set -eu
cd "$(dirname "$0")/.."
tmp=$(mktemp -d)
trap 'rm -rf "$tmp"' EXIT
"${CXX:-g++}" -std=c++20 -O1 -g -ffunction-sections -fdata-sections \
    -Iinclude -Itests_manual/portable_stubs -D__stdcall= \
    -fsanitize=address,undefined -fno-omit-frame-pointer -fno-pie -no-pie \
    tests_manual/test_animfix_visual.cpp src/animation/bones.cpp src/animation/entity_update.cpp \
    src/animation/state_copy.cpp -Wl,--gc-sections -o "$tmp/visual"
"$tmp/visual"
