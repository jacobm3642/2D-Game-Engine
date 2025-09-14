#ifndef RENDERING_H
#define RENDERING_H
#include <stddef.h>
#include <stdint.h>
#include "sprites.h"
#include "basic_datatypes.h"

typedef struct {
        size_t height;
        size_t width;

        uint32_t *blob;
} Space;

void set_pixel(int x, int y, uint32_t color);
void draw_line(vec2 p1, vec2 p2, uint32_t color);
void draw_circle(vec2 center, float radius, uint32_t color);
void copy_sprite_to_world(const Sprite *sprite, vec2 position);
void clear_world_space();
void write_world_space_to_pixel_space();


#endif // !RENDERING_H
