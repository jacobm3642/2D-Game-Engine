#include "sprites.h"
#include <stddef.h>
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <sys/stat.h>
#include <sys/types.h>

int getFileSize(char *fileName)
{
        struct stat st;
        if (stat(fileName, &st) != 0) {
                perror("stat failed");
                return -1;
        }
        return st.st_size;
}

char *read_in_file_bin(char *fileName)
{
        FILE *fptr = fopen(fileName, "rb");
        if (fptr == NULL) {
                perror("Failed to open file");
                return NULL;
        }

        int size = getFileSize(fileName);
        if (size == -1) {
                fclose(fptr);
                return NULL;
        }

        char *buf = calloc(size, sizeof(char));
        if (buf == NULL) {
                perror("Failed to allocate memory");
                fclose(fptr);
                return NULL;
        }

        size_t read_size = fread(buf, 1, size, fptr);
        if (read_size != (size_t)size) {
                printf("Error reading file: Expected %d bytes, but only read %zu\n", size, read_size);
                free(buf);
                fclose(fptr);
                return NULL;
        }

        fclose(fptr);
        return buf;
}

int read_tga(char *filepath, Sprite *s)
{

        char *file_data = read_in_file_bin(filepath);
        if (file_data == NULL) {
                return -1;
        }

        // Read width and height (little-endian 16-bit)
        s->width = file_data[12] | (file_data[13] << 8);
        s->height = file_data[14] | (file_data[15] << 8);

        int start = 18;

        uint32_t *pixel_buffer = malloc(s->width * s->height * sizeof(uint32_t));
        if (!pixel_buffer) {
                free(file_data);
                return -1;
        }

        for (size_t y = 0; y < s->height; y++) {
                for (size_t x = 0; x < s->width; x++) {
                        int file_index = start + (y * s->width + x) * 4;
                        int flipped_y = s->height - 1 - y;
                        pixel_buffer[flipped_y * s->width + x] = *(uint32_t *)(file_data + file_index);
                }
        }
        s->pixels = pixel_buffer;

        free(file_data);
        return 0;
}

void sprite_constructor(void *sprite)
{
        Sprite *s = (Sprite *)sprite;
        s->height = 0;
        s->width = 0;
        s->layer = 0;
        s->pixels = NULL;
}

void free_internal_sprite(Sprite *s)
{
        free(s->pixels);
}

void sprite_deconstructor(void *sprite)
{
        Sprite *s = (Sprite *)sprite;
        free_internal_sprite(s);
}
