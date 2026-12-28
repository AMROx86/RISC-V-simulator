# AI generated Makefile
CC ?= cc

CPPFLAGS += -Icore/include -Ifrontends/include
CFLAGS ?= -std=c11 -Wall -Wextra -Wpedantic
LDFLAGS ?=
LDLIBS ?= -lncurses

TARGET := bin/riscv
SOURCES := $(wildcard core/src/*.c frontends/src/*.c)
OBJECTS := $(patsubst %.c,build/%.o,$(SOURCES))
DEPFILES := $(OBJECTS:.o=.d)

.PHONY: all clean run

all: $(TARGET)

$(TARGET): $(OBJECTS) | bin
	$(CC) $(CFLAGS) $(LDFLAGS) -o $@ $(OBJECTS) $(LDLIBS)

build/%.o: %.c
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