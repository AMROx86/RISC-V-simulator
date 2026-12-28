#include "program_loader.h"

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

int load_program(uint8_t memory[], const char *path)
{
    if (path == NULL) return -1;

    FILE *program = fopen(path, "rb");
    if (program == NULL)
        return -1;

    if (fseek(program, 0, SEEK_END) != 0)
    {
        fclose(program);
        return -1;
    }

    long file_size = ftell(program);
    if (file_size < 0 || (unsigned long)file_size > MEMORY_SIZE)
    {
        fclose(program);
        return -1;
    }

    if (fseek(program, 0, SEEK_SET) != 0)
    {
        fclose(program);
        return -1;
    }

    size_t size = (size_t)file_size;
    uint32_t *buffer = NULL;
    if (size > 0)
    {
        buffer = malloc(size);
        if (buffer == NULL)
        {
            fclose(program);
            return -1;
        }

        if (fread(buffer, 1, size, program) != size)
        {
            free(buffer);
            fclose(program);
            return -1;
        }
    }

    if (fclose(program) != 0)
    {
        free(buffer);
        return -1;
    }

    if (size > 0)
        memcpy(memory, buffer, size);

    free(buffer);
    return 0;
}