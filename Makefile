.POSIX:

CC = cc
CFLAGS = -std=c99 -O2 -Wall -Wextra -pedantic
PREFIX = /usr/local
MANDIR = $(PREFIX)/share/man

OBJ = src/main.o src/cotton.o src/vm.o src/compiler.o src/cogs.o src/cogs/io.o src/cogs/immediate.o

HDR = src/cotton.h src/vm.h src/compiler.h src/cogs.h src/cogs/io.h src/cogs/immediate.h

.PHONY: all clean

all: cotton

cotton: $(OBJ)
	$(CC) $(LDFLAGS) -o $@ $(OBJ)

.c.o:
	$(CC) $(CFLAGS) -c $< -o $@

$(OBJ): $(HDR)

clean:
	rm -f cotton $(OBJ)
