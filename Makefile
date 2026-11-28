.POSIX:

CC = cc
CFLAGS = -std=c99 -O2 -Wall -Wextra -pedantic
PREFIX = /usr/local
MANDIR = $(PREFIX)/share/man

OBJ = src/main.o src/cotton.o src/interpreter.o src/cogs.o \
	src/cogs/arithmetic.o src/cogs/comparison.o src/cogs/logic.o src/cogs/stack.o src/cogs/memory.o src/cogs/output.o src/cogs/immediate.o

HDR = src/cotton.h src/interpreter.h src/cogs.h \ 
	src/cogs/arithmetic.h src/cogs/comparison.h src/cogs/logic.h src/cogs/stack.h src/cogs/memory.h src/cogs/output.h src/cogs/immediate.h

.PHONY: all clean

all: cotton

cotton: $(OBJ)
	$(CC) $(LDFLAGS) -o $@ $(OBJ)

.c.o:
	$(CC) $(CFLAGS) -c $< -o $@

$(OBJ): $(HDR)

clean:
	rm -f cotton $(OBJ)
