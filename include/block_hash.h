#ifndef BLOCK_HASH_H
#define BLOCK_HASH_H

#include <stdint.h>
#include <stddef.h>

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

#endif // BLOCK_HASH_H