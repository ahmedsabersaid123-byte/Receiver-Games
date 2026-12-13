CC ?= cc
CFLAGS ?= -std=c99 -O2 -Wall -Wextra -Werror -pedantic

.PHONY: all test clean
all: test_snake

test_snake: snake.c test_snake.c game.h
	$(CC) $(CFLAGS) snake.c test_snake.c -o $@

test: test_snake
	./test_snake

clean:
	rm -f test_snake
