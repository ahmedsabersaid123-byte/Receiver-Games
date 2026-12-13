CC ?= cc
CFLAGS ?= -std=c99 -O2 -Wall -Wextra -Werror -D_DEFAULT_SOURCE
CORE = ../core/snake.c
all: receiver-games
receiver-games: main.c rg_fb.c rg_input.c $(CORE) ../core/game.h
	$(CC) $(CFLAGS) -I../core main.c rg_fb.c rg_input.c $(CORE) -o $@
clean:
	rm -f receiver-games
