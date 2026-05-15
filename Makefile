CC=gcc
CFLAGS=-Wall -Wextra -Werror
LDFLAGS=-lcrypt

all:
	$(CC) $(CFLAGS) src/main.c -o bruteforcer $(LDFLAGS)
