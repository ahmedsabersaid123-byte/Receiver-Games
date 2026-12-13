CC ?= gcc
SRC = launcher/launcher.c games/snake/snake.c games/tetris/tetris.c source/common/ir_learn.c
test:
	sh tools/run_tests.sh
# Cross build: requires a C-SKY toolchain matching the device ABI (NOT verified; none was available).
# make target CROSS=csky-abiv2-elf-
target:
	$(CROSS)gcc -Os -std=c99 -c $(SRC)
