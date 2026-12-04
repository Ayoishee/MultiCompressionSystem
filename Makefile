CC ?= cc
CPPFLAGS ?= -Iinclude
CFLAGS ?= -std=c11 -Wall -Wextra -Wpedantic
LDLIBS ?= -lm

TARGET := build/compressor
SOURCES := $(wildcard src/*.c)
OBJECTS := $(patsubst src/%.c,build/%.o,$(SOURCES))
TEST_TARGET := build/test_path_utils

.PHONY: all clean run test

all: $(TARGET)

$(TARGET): $(OBJECTS) | data/output/text data/output/images
	$(CC) $(OBJECTS) -o $@ $(LDLIBS)

build/%.o: src/%.c | build
	$(CC) $(CPPFLAGS) $(CFLAGS) -c $< -o $@

$(TEST_TARGET): tests/test_path_utils.c src/path_utils.c | build
	$(CC) $(CPPFLAGS) $(CFLAGS) $^ -o $@

build data/output/text data/output/images:
	mkdir -p $@

run: all
	./$(TARGET)

test: $(TEST_TARGET)
	./$(TEST_TARGET)

clean:
	$(RM) build/*.o $(TARGET) $(TEST_TARGET)
