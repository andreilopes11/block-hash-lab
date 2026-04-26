CC ?= gcc
CPPFLAGS ?= -Iinclude
CFLAGS ?= -std=c11 -Wall -Wextra -O2 -g

BUILD_DIR := build
TARGET := $(BUILD_DIR)/blockhash
SOURCES := src/main.c src/block_hash.c src/hash_mix.S

.PHONY: all run clean

all: $(TARGET)

$(TARGET): $(SOURCES) include/block_hash.h | $(BUILD_DIR)
	$(CC) $(CPPFLAGS) $(CFLAGS) $(SOURCES) -o $@

$(BUILD_DIR):
	mkdir -p $(BUILD_DIR)

run: $(TARGET)
	./$(TARGET)

clean:
	rm -rf $(BUILD_DIR)