CFLAGS=-std=c89 -pedantic -Wall -Wextra -Wno-unused-parameter
SRC=$(wildcard *.c)
BIN=$(SRC:.c=.bin)
all: $(BIN)
%.bin: %.c
	gcc $(CFLAGS) -o $@ $< -lm
clean:
	rm -f *.bin
