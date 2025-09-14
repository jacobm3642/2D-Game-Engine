#ifndef SPRITES_H
#define SPRITES_H
#include <stddef.h>
#include <stdint.h>

typedef struct Sprite {
        size_t width;
        size_t height;
        uint32_t *pixels;
        float layer;
} Sprite;

int read_tga(char *filename, Sprite *s);
void free_internal_sprite(Sprite *s);
void sprite_constructor(void *sprite);
void sprite_deconstructor(void *sprite);
void clear_world_space();
#endif // !SPRITES_H
