CC ?= cc
CPPFLAGS ?= -Iinclude
CFLAGS ?= -std=c11 -Wall -Wextra -pedantic
LDFLAGS ?=
LDLIBS ?=

PROGRAM := bin/riscv
SOURCE_FILES := $(wildcard src/*.c)
OBJECT_FILES := $(patsubst src/%.c,build/%.o,$(SOURCE_FILES))
DEPENDENCY_FILES := $(OBJECT_FILES:.o=.d)

.PHONY: all clean run

all: $(PROGRAM)

$(PROGRAM): $(OBJECT_FILES) | bin
	$(CC) $(LDFLAGS) $^ $(LDLIBS) -o $@

build/%.o: src/%.c | build
	$(CC) $(CPPFLAGS) $(CFLAGS) -MMD -MP -c $< -o $@

bin build:
	mkdir -p $@

run: $(PROGRAM)
	cd tests && ../$(PROGRAM)

clean:
	rm -rf bin build

-include $(DEPENDENCY_FILES)