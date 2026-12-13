#!/bin/sh
set -eu
cd "$(dirname "$0")/.."
mkdir -p build
gcc -O1 -g -fsanitize=address,undefined -Wall -Wextra -std=c99 \
  tests/test_all.c integration/receiver_games.c launcher/launcher.c games/snake/snake.c \
  games/tetris/tetris.c source/common/ir_learn.c -o build/rg_host_tests
./build/rg_host_tests
