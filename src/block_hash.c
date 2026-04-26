#include "block_hash.h"

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define STATE_A_INIT UINT64_C(0x243f6a8885a308d3)
#define STATE_B_INIT UINT64_C(0x13198a2e03707344)

#define MIX_C1 UINT64_C(0x9e3779b97f4a7c15)
#define MIX_C2 UINT64_C(0xbf58476d1ce4e5b9)
#define MIX_C3 UINT64_C(0x94d049bb133111eb)

static uint64_t rotate_left(uint64_t value, unsigned int shift)
{
    return (value << shift) | (value >> (64 - shift));
}

static void write_u64_le(uint8_t *target, uint64_t value)
{
    for (size_t i = 0; i < 8; i++)
    {
        target[i] = (uint8_t)(value >> (i * 8));
    }
}

static void final_avalanche(uint64_t state[2], uint64_t payload_len)
{
    state[0] ^= payload_len * MIX_C1;
    state[1] ^= rotate_left(payload_len ^ MIX_C2, 17);

    state[0] ^= state[1] >> 33;
    state[0] *= MIX_C2;
    state[0] ^= state[0] >> 29;

    state[1] ^= state[0] >> 31;
    state[1] *= MIX_C3;
    state[1] ^= state[1] >> 27;

    state[0] += rotate_left(state[1], 23);
    state[1] ^= rotate_left(state[0], 41);
}

static void state_to_hex(const uint64_t state[2], char output_hex[EDUBLOCK_HASH_HEX_SIZE])
{
    static const char digits[] = "0123456789abcdef";
    size_t out = 0;

    for (size_t word = 0; word < 2; word++)
    {
        for (int byte = 7; byte >= 0; byte--)
        {
            uint8_t value = (uint8_t)(state[word] >> (byte * 8));
            output_hex[out++] = digits[value >> 4];
            output_hex[out++] = digits[value & 0x0F];
        }
    }
    output_hex[out] = '\0';
}

static void set_error_hash(char output_hex[EDUBLOCK_HASH_HEX_SIZE])
{
    strcpy(output_hex, "00000000000000000000000000000000");
}

size_t edublock_build_payload(
    const char *title,
    const char *text,
    char *buffer,
    size_t buffer_size)
{
    if (title == NULL)
    {
        title = "";
    }
    if (text == NULL)
    {
        text = "";
    }

    int written = snprintf(
        buffer,
        buffer_size,
        "TITLE_LEN=%zu\nTITLE=%s\nTEXT_LEN=%zu\nTEXT=%s\n",
        strlen(title),
        title,
        strlen(text),
        text);

    if (written < 0)
    {
        if (buffer != NULL && buffer_size > 0)
        {
            buffer[0] = '\0'; // Clear buffer on error
        }
        return 0; // Indicate error
    }

    return (size_t)written; // Return number of bytes written
}

void edublock_hash(
    const char *title,
    const char *text,
    char output_hex[EDUBLOCK_HASH_HEX_SIZE])
{
    uint64_t state[2] = {STATE_A_INIT, STATE_B_INIT};

    size_t payload_len = edublock_build_payload(title, text, NULL, 0);
    char *payload = malloc(payload_len + 1);

    if (payload == NULL)
    {
        set_error_hash(output_hex);
        return; // Memory allocation failed
    }

    edublock_build_payload(title, text, payload, payload_len + 1);

    size_t padded_len = payload_len + 1 + 8; // +1 for null terminator, +8 for length encoding

    while (padded_len % EDUBLOCK_BLOCK_SIZE != 0)
    {
        padded_len++;
    }

    uint8_t *padded = calloc(padded_len, sizeof(uint8_t));

    if (padded == NULL)
    {
        free(payload);
        set_error_hash(output_hex);
        return; // Memory allocation failed
    }

    memcpy(padded, payload, payload_len);
    padded[payload_len] = 0x80;

    uint64_t bit_len = (uint64_t)payload_len * 8;
    write_u64_le(padded + padded_len - 8, bit_len);

    for (size_t offset = 0; offset < padded_len; offset += EDUBLOCK_BLOCK_SIZE)
    {
        asm_mix_block(state, padded + offset);
    }

    final_avalanche(state, (uint64_t)payload_len);
    state_to_hex(state, output_hex);

    free(payload);
    free(padded);
}
