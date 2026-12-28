# AI generated Makefile
CC ?= cc

CPPFLAGS ?= -Iinclude
CFLAGS ?= -std=c11 -Wall -Wextra -Wpedantic
LDFLAGS ?=
LDLIBS ?= -lncurses

TARGET := bin/riscv
SOURCES := $(wildcard src/*.c)
OBJECTS := $(patsubst src/%.c,build/%.o,$(SOURCES))
DEPFILES := $(OBJECTS:.o=.d)

.PHONY: all clean run

all: $(TARGET)

$(TARGET): $(OBJECTS) | bin
	$(CC) $(CFLAGS) $(LDFLAGS) -o $@ $(OBJECTS) $(LDLIBS)

build/%.o: src/%.c
	@mkdir -p $(dir $@)
	$(CC) $(CPPFLAGS) $(CFLAGS) -MMD -MP -c $< -o $@

bin:
	mkdir -p $@

run: $(TARGET)
	@test -n "$(PROGRAM)" || (echo "Usage: make run PROGRAM=program.bin" >&2; exit 2)
	$(TARGET) $(PROGRAM)

clean:
	rm -rf build bin

-include $(DEPFILES)