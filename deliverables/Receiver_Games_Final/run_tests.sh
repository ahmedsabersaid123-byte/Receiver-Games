#!/bin/sh
# Host logic tests with AddressSanitizer + UBSan. Run from Receiver_Games_Final/.
set -e
gcc -O1 -g -fsanitize=address,undefined -Wall -Wextra -std=c99 tests/test_all.c launcher/launcher.c \
  games/snake/snake.c games/tetris/tetris.c source/common/ir_learn.c -o /tmp/rg_test && /tmp/rg_test
