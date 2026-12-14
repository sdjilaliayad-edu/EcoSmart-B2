CC = gcc
CFLAGS = -Wall -Wextra -Wpedantic -std=c99 -O2
CPPFLAGS = -Iinclude
LDLIBS = -lm

ifeq ($(OS),Windows_NT)
EXE = .exe
endif

.PHONY: all test-reseau

all: energie$(EXE)

energie$(EXE): src/main.c src/csv.c src/reseau.c src/apprentissage.c \
                include/csv.h include/reseau.h include/apprentissage.h
	$(CC) $(CPPFLAGS) $(CFLAGS) $(filter %.c,$^) -o $@ $(LDLIBS)

test_reseau$(EXE): tests/test_reseau.c src/reseau.c include/reseau.h include/csv.h
	$(CC) $(CPPFLAGS) $(CFLAGS) $(filter %.c,$^) -o $@ $(LDLIBS)

test-reseau: test_reseau$(EXE)
	./test_reseau$(EXE)
