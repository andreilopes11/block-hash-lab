# Block Hash Lab

Educational C + Assembly project for building a small hash-like program inspired by blockchain data flow.

This project does not implement real SHA-256 and must not be used as production cryptography. The purpose is to learn how terminal text becomes bytes, how bytes are structured into blocks, how padding works, how C calls Assembly, and how a final hexadecimal value is produced.

## Project Idea

Create a program named `block-hash-lab` that receives:

```text
title
text
```

and generates a fixed-size hexadecimal hash that resembles the kind of output used in blockchain systems.

The hash is educational. It is meant to teach the mechanism: input bytes, blocks, mixing, internal state, avalanche behavior, and hexadecimal output.

## Structure

```text
Development/block-hash-lab/
  include/
    block_hash.h
  src/
    main.c
    block_hash.c
    hash_mix.S
  Makefile
  README.md
```

File roles:

```text
main.c          reads title/text from the terminal and prints the hash
block_hash.h    declares the public functions
block_hash.c    builds the payload, applies padding, processes blocks, and generates hex
hash_mix.S      mixes one byte block into the internal state using Assembly
Makefile        builds the program in the terminal or WSL
README.md       explains the algorithm and manual tests
```

## Terminal Flow

The program works like this:

```text
Block Hash Lab

Enter title (leave empty to quit): Genesis Block
Enter text: The Times 03/Jan/2009 Chancellor on brink of second bailout for banks

Payload:
TITLE_LEN=13
TITLE=Genesis Block
TEXT_LEN=74
TEXT=The Times 03/Jan/2009 Chancellor on brink of second bailout for banks

Hash:
a3f91c0e87b2d44c19ad077fa92e010b

Do you want to hash another block? (y/n):
```

Rules:

```text
The title can contain spaces.
The text can contain spaces.
Use fgets, not scanf("%s").
If the user presses Enter on an empty title, the program can exit.
The same title and text must always produce the same hash.
Changing one letter should produce a different hash.
```

## Hash Concept

Suggested algorithm name:

```text
EduBlockHash-128
```

It produces a **128-bit** output:

```text
16 bytes
32 hexadecimal characters
```

Example:

```text
a3f91c0e87b2d44c19ad077fa92e010b
```

The internal state uses two 64-bit registers:

```c
uint64_t state_a;
uint64_t state_b;
```

Suggested initial values:

```text
state_a = 0x243f6a8885a308d3
state_b = 0x13198a2e03707344
```

## Canonical Payload

Before hashing, do not simply concatenate `title + text`.

Build a predictable payload:

```text
TITLE_LEN=<title length>
TITLE=<title>
TEXT_LEN=<text length>
TEXT=<text>
```

Example:

```text
TITLE_LEN=13
TITLE=Genesis Block
TEXT_LEN=11
TEXT=Hello world
```

Including lengths teaches an important hashing idea: the input should have an unambiguous structure.

For example:

```text
title = ab
text = c
```

must not be confused with:

```text
title = a
text = bc
```

## Algorithm Phases

Implement the hash in phases:

1. Receive `title` and `text`.
2. Build the canonical payload.
3. Convert the payload to bytes.
4. Apply padding.
5. Split the padded data into 16-byte blocks.
6. For every block, call an Assembly function that mixes the block into the state.
7. Apply finalization.
8. Convert `state_a` and `state_b` to hexadecimal.

## Padding

Use padding similar to real hash functions.

Suggested rule:

```text
1. Start with the payload bytes.
2. Add byte 0x80.
3. Add 0x00 bytes until exactly 8 bytes remain in the final 16-byte block.
4. Store the original payload length in bits in the final 8 bytes.
```

Conceptual example:

```text
[payload bytes][80][00][00][00]...[original length in bits]
```

The final data length must always be a multiple of 16 bytes.

## Block Size

Use blocks of:

```text
16 bytes
```

Each block can be seen as two 64-bit integers:

```text
block0 = first 8 bytes
block1 = next 8 bytes
```

## C/Assembly Contract

In `block_hash.h`, the public contract is:

```c
#ifndef BLOCK_HASH_H
#define BLOCK_HASH_H

#include <stddef.h>
#include <stdint.h>

#define EDUBLOCK_BLOCK_SIZE 16
#define EDUBLOCK_HASH_HEX_SIZE 33

void edublock_hash(
    const char *title,
    const char *text,
    char output_hash[EDUBLOCK_HASH_HEX_SIZE]);

size_t edublock_build_payload(
    const char *title,
    const char *text,
    char *buffer,
    size_t buffer_size);

void asm_mix_block(
    uint64_t state[2],
    const uint8_t block[EDUBLOCK_BLOCK_SIZE]);

#endif
```

The main C function is:

```c
void edublock_hash(
    const char *title,
    const char *text,
    char output_hex[33]
);
```

It receives a title and text, then returns a 32-character hexadecimal string plus `\0`.

The Assembly function is:

```c
void asm_mix_block(
    uint64_t state[2],
    const uint8_t block[16]
);
```

Arguments:

```text
state = pointer to two 64-bit state values
block = current 16-byte block
```

## Windows and MSYS2 Note

When compiling with `gcc.exe` from MSYS2 on Windows, the Assembly must respect the Windows x64 ABI:

```text
RCX = first argument
RDX = second argument
```

For Linux and WSL with the System V AMD64 ABI:

```text
RDI = first argument
RSI = second argument
```

The current Assembly uses macros so one source can support both:

```asm
#ifdef _WIN64
#define STATE_REG %rcx
#define BLOCK_REG %rdx
#else
#define STATE_REG %rdi
#define BLOCK_REG %rsi
#endif
```

## Assembly Mixing

The Assembly function should do operations like:

```text
load state_a
load state_b
load block0
load block1
state_a ^= block0
state_b ^= block1
rotate state_a
rotate state_b
multiply or add constants
combine state_a and state_b
store state back in memory
```

Assembly operations to practice:

```asm
movq
xorq
addq
imulq
rolq
rorq
```

Useful constants:

```text
0x9e3779b97f4a7c15
0xbf58476d1ce4e5b9
0x94d049bb133111eb
```

These constants are common in bit-mixing algorithms.

## Finalization

After all blocks are processed, apply a final avalanche step in C or Assembly.

Goal: small input changes should strongly affect the output.

## Hex Conversion

At the end, convert the 16 bytes of state to hexadecimal.

The output must have exactly:

```text
32 hexadecimal characters
1 null terminator
```

So the output buffer must have room for:

```text
33 chars
```

## `main.c`

`main.c` should handle only terminal flow:

```text
show the program name
read title
read text
call edublock_hash
print payload or debug data
print hash
ask whether to generate another hash
pause on Windows before exit
```

Use fixed buffers at first:

```c
#define TITLE_SIZE 256
#define TEXT_SIZE 1024
```

You can later evolve this to dynamic allocation.

## `block_hash.c`

This file contains the main hashing logic:

```text
build canonical payload
calculate payload length
apply padding
split into 16-byte blocks
call asm_mix_block for each block
apply finalization
convert to hexadecimal
```

Suggested internal helpers:

```text
write_u64_le
final_avalanche
state_to_hex
set_error_hash
```

## `hash_mix.S`

This file should contain only the mixing of one block.

Do not put terminal logic here.
Do not put hexadecimal conversion here.

Assembly should only handle the lower-level part:

```text
receive state
receive block
mix state
store state
return
```

## Makefile

The Makefile builds the program from the C and Assembly files:

```makefile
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
```

## Build

```bash
cd Development/block-hash-lab
make
```

Manual compile command:

```bash
gcc -Iinclude -std=c11 -Wall -Wextra -O2 -g \
  src/main.c src/block_hash.c src/hash_mix.S \
  -o build/blockhash
```

## Manual Tests

### Determinism

Input:

```text
title: Genesis Block
text: Hello world
```

Run it twice. The hash must be the same both times.

### Small Change

Input A:

```text
title: Genesis Block
text: Hello world
```

Input B:

```text
title: Genesis Block
text: Hello world!
```

Only `!` changed. The hash should change.

### Payload Ambiguity

Input A:

```text
title: ab
text: c
```

Input B:

```text
title: a
text: bc
```

The hashes should be different because the canonical payload includes lengths.

## Acceptance Criteria

Consider the project ready when all of this works:

- builds with GCC;
- runs from the terminal;
- reads a title with spaces;
- reads text with spaces;
- builds the canonical payload;
- generates a 32-character hexadecimal hash;
- produces the same hash for the same input;
- changes the hash when the input changes;
- calls Assembly from C;
- allows generating several hashes in a row;
- pauses on Windows at the end when compiled for Windows.

## Extra Challenge 1: Nonce

Add a numeric nonce:

```text
NONCE=0
```

Then include it in the hash payload.

## Extra Challenge 2: Mining

Create a loop that searches for a nonce whose hash starts with three zeroes:

```text
000
```

Pseudo-flow:

```text
nonce = 0
while true:
    hash = hash(title, text, nonce)
    if hash starts with 000, found
    else nonce++
```

This simulates the idea of proof of work.

## Extra Challenge 3: Previous Block

Add a previous block hash:

```text
PREV_HASH=<32 hex characters>
```

Then include it in the hash.

This begins to show the chain concept:

```text
current block depends on previous block hash
```

## Recommended Order

1. Create the folder structure.
2. Create the Makefile.
3. Create `block_hash.h` with the contracts.
4. Create `block_hash.c` returning a fixed fake hash.
5. Configure the build.
6. Replace the fake hash with the canonical payload.
7. Add padding.
8. Split into 16-byte blocks.
9. Process the blocks in C.
10. Create `asm_mix_block` in Assembly.
11. Call Assembly for every block.
12. Convert the final state to hex.
13. Add a repeat loop.
14. Add manual tests.
15. Add difficulty or mining.

## Current Implementation

The repository already contains a working version of the project:

```text
include/block_hash.h
src/main.c
src/block_hash.c
src/hash_mix.S
Makefile
```

The main test is simple: enter the same `title` and `text` twice and confirm that the hash is identical; then change one letter and confirm that the hash changes significantly.
