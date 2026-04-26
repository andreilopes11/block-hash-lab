#include "block_hash.h"

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define TITLE_SIZE 256
#define TEXT_SIZE 1024
#define PAYLOAD_PREVIEW_SIZE 2048

static void remove_newline(char *text)
{
    text[strcspn(text, "\r\n")] = '\0';
}

static int read_line(const char *prompt, char *buffer, size_t buffer_size)
{
    printf("%s", prompt);
    fflush(stdout); // Ensure prompt is printed before input

    if (fgets(buffer, buffer_size, stdin) == NULL)
    {
        return 0; // Error or EOF
    }

    remove_newline(buffer);
    return 1; // Success
}

int main(void)
{
    char title[TITLE_SIZE];
    char text[TEXT_SIZE];
    char hash[EDUBLOCK_HASH_HEX_SIZE];
    char payload[PAYLOAD_PREVIEW_SIZE];
    char again[8];

    printf("Block Hash Lab\n");

    while (1)
    {
        putchar('\n');

        if (!read_line("Enter title (leave empty to quit): ", title, sizeof(title)))
        {
            break; // EOF or error
        }

        if (title[0] == '\0')
        {
            break; // Exit on empty title
        }

        if (!read_line("Enter text: ", text, sizeof(text)))
        {
            break; // EOF or error
        }

        edublock_hash(title, text, hash);
        edublock_build_payload(title, text, payload, sizeof(payload));

        printf("\nPayload:\n%s\n", payload);
        printf("\nHash: \n%s\n", hash);

        if (!read_line("\nDo you want to hash another block? (y/n): ", again, sizeof(again)))
        {
            break; // EOF or error
        }

        if (again[0] != 'y' && again[0] != 'Y')
        {
            break; // Exit if not 'y' or 'Y'
        }
    }

#ifdef _WIN32
    putchar('\n');
    system("pause");
#endif
    return 0;
}