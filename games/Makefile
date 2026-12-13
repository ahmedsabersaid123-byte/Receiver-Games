CROSS_COMPILE ?=
CC := $(CROSS_COMPILE)gcc
CFLAGS ?= -O2 -Wall -Wextra -Werror
TARGET := receiver-snake

.PHONY: all clean
all: $(TARGET)

$(TARGET): fb-snake.c
	$(CC) $(CFLAGS) -std=c11 -o $@ $<

clean:
	rm -f $(TARGET)
