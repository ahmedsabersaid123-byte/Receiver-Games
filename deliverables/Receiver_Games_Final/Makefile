# Receiver Games host tests and compile-only cross-build.
CC ?= gcc
CROSS ?=
CFLAGS ?= -Os -std=c99 -Wall -Wextra
CORE_SRC = integration/receiver_games.c launcher/launcher.c games/snake/snake.c games/tetris/tetris.c source/common/ir_learn.c

.PHONY: test host-objects target-objects clean

test:
	sh tools/run_tests.sh

host-objects:
	mkdir -p build/host
	$(CC) $(CFLAGS) -c integration/receiver_games.c -o build/host/receiver_games.o
	$(CC) $(CFLAGS) -c launcher/launcher.c -o build/host/launcher.o
	$(CC) $(CFLAGS) -c games/snake/snake.c -o build/host/snake.o
	$(CC) $(CFLAGS) -c games/tetris/tetris.c -o build/host/tetris.o
	$(CC) $(CFLAGS) -c source/common/ir_learn.c -o build/host/ir_learn.o

# Compile-only portable objects. This does NOT create a receiver executable or firmware.
target-objects:
	@test -n "$(CROSS)" || { echo "Set CROSS to the verified C-SKY compiler prefix; no default compiler is assumed."; exit 2; }
	mkdir -p build/target
	$(CROSS)gcc $(CFLAGS) -c integration/receiver_games.c -o build/target/receiver_games.o
	$(CROSS)gcc $(CFLAGS) -c launcher/launcher.c -o build/target/launcher.o
	$(CROSS)gcc $(CFLAGS) -c games/snake/snake.c -o build/target/snake.o
	$(CROSS)gcc $(CFLAGS) -c games/tetris/tetris.c -o build/target/tetris.o
	$(CROSS)gcc $(CFLAGS) -c source/common/ir_learn.c -o build/target/ir_learn.o

clean:
	rm -rf build
