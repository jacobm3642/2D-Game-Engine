#include "rendering.h"
#include <immintrin.h>
#include <emmintrin.h>
#include <stdint.h>
#include <stddef.h>
#include <stdlib.h>
#include <string.h>
#include "window.h"
#include "sprites.h"
#include "basic_datatypes.h"

static float depth_table[640 * 360];
static uint32_t world_space[640 * 360];
static int world_height = 360;
static int world_width = 640;

void write_world_space_to_pixel_space_SIMD() 
{
        // pull in some ctx data
        const uint32_t* src = world_space;
        int src_width = world_width;
        int src_height = world_height;
        int y_scale = SCREEN_HEIGHT / src_height;
        int x_scale = SCREEN_WIDTH / src_width;
        int dst_width = src_width * x_scale;
        uint32_t* dst = get_pixel_space();

        // the meat
        for (int src_y = 0; src_y < src_height; ++src_y) {
                const uint32_t* src_row = src + src_y * src_width;
                for (int y = 0; y < y_scale; ++y) {
                        uint32_t* dst_row = dst + ((src_y * y_scale + y) * dst_width);
                        int dst_x = 0;
                        for (int src_x = 0; src_x < src_width; ++src_x) {
                                uint32_t px = src_row[src_x];
                                __m128i v = _mm_set1_epi32(px);
                                int full_blocks = x_scale / 4;
                                int rem = x_scale % 4;
                                for (int b = 0; b < full_blocks; ++b) {
                                        _mm_storeu_si128((__m128i*)&dst_row[dst_x], v);
                                        dst_x += 4;
                                }
                                for (int r = 0; r < rem; ++r) {
                                        dst_row[dst_x++] = px;
                                }
                        }
                }
        }
}

void write_world_space_to_pixel_space_AVX2() 
{
        // pull in some ctx data
        const uint32_t* src = world_space;
        int src_width = world_width;
        int src_height = world_height;
        int y_scale = SCREEN_HEIGHT / src_height;
        int x_scale = SCREEN_WIDTH / src_width;
        int dst_width = src_width * x_scale;
        uint32_t* dst = get_pixel_space();

        // the meat
        for (int src_y = 0; src_y < src_height; ++src_y) {
                const uint32_t* src_row = src + src_y * src_width;
                for (int y = 0; y < y_scale; ++y) {
                        uint32_t* dst_row = dst + ((src_y * y_scale + y) * dst_width);
                        int dst_x = 0;

                        for (int src_x = 0; src_x < src_width; ++src_x) {
                                uint32_t px = src_row[src_x];

                                if (x_scale >= 8) {
                                        __m256i v256 = _mm256_set1_epi32(px);
                                        int avx2_blocks = x_scale / 8;
                                        int remaining_after_avx2 = x_scale % 8;

                                        for (int b = 0; b < avx2_blocks; ++b) {
                                                _mm256_storeu_si256((__m256i*)&dst_row[dst_x], v256);
                                                dst_x += 8;
                                        }

                                        if (remaining_after_avx2 >= 4) {
                                                __m128i v128 = _mm_set1_epi32(px);
                                                _mm_storeu_si128((__m128i*)&dst_row[dst_x], v128);
                                                dst_x += 4;
                                                remaining_after_avx2 -= 4;
                                        }

                                        for (int r = 0; r < remaining_after_avx2; ++r) {
                                                dst_row[dst_x++] = px;
                                        }
                                }
                                else if (x_scale >= 4) {
                                        __m128i v128 = _mm_set1_epi32(px);
                                        int sse2_blocks = x_scale / 4;
                                        int remaining_after_sse2 = x_scale % 4;

                                        for (int b = 0; b < sse2_blocks; ++b) {
                                                _mm_storeu_si128((__m128i*)&dst_row[dst_x], v128);
                                                dst_x += 4;
                                        }

                                        for (int r = 0; r < remaining_after_sse2; ++r) {
                                                dst_row[dst_x++] = px;
                                        }
                                }
                                else {
                                        for (int r = 0; r < x_scale; ++r) {
                                                dst_row[dst_x++] = px;
                                        }
                                }
                        }
                }
        }
}

void set_pixel(int x, int y, uint32_t color)
{
        if (x < 0 || x >= world_width || y < 0 || y >= world_height) {
                return;
        }

        world_space[y * world_width + x] = color;
}

static uint32_t blend_pixels(uint32_t src_pixel, uint32_t dst_pixel) {
        uint8_t src_r = (src_pixel >> 24) & 0xFF;
        uint8_t src_g = (src_pixel >> 16) & 0xFF;
        uint8_t src_b = (src_pixel >> 8) & 0xFF;
        uint8_t src_a = src_pixel & 0xFF;

        uint8_t dst_r = (dst_pixel >> 24) & 0xFF;
        uint8_t dst_g = (dst_pixel >> 16) & 0xFF;
        uint8_t dst_b = (dst_pixel >> 8) & 0xFF;
        uint8_t dst_a = dst_pixel & 0xFF;

        float alpha = src_a / 255.0f;

        uint8_t blended_r = (uint8_t)(alpha * src_r + (1.0f - alpha) * dst_r);
        uint8_t blended_g = (uint8_t)(alpha * src_g + (1.0f - alpha) * dst_g);
        uint8_t blended_b = (uint8_t)(alpha * src_b + (1.0f - alpha) * dst_b);
        uint8_t blended_a = (uint8_t)(alpha * src_a + (1.0f - alpha) * dst_a);

        return (blended_r << 24) | (blended_g << 16) | (blended_b << 8) | blended_a;
}

void copy_sprite_to_world(const Sprite *sprite, vec2 position)
{
        if (!sprite || !sprite->pixels) {
                return;
        }

        int start_x = position.x;
        int start_y = position.y;
        int end_x = start_x + sprite->width;
        int end_y = start_y + sprite->height;

        if (start_x >= world_width || start_y >= world_height || end_x <= 0 || end_y <= 0) {
                return; 
        }

        int sprite_start_x = 0;
        int sprite_start_y = 0;

        if (start_x < 0) {
                sprite_start_x = -start_x;
                start_x = 0;
        }

        if (start_y < 0) {
                sprite_start_y = -start_y;
                start_y = 0;
        }

        if (end_x > world_width) {
                end_x = world_width;
        }

        if (end_y > world_height) {
                end_y = world_height;
        }

        int copy_width = end_x - start_x;
        int copy_height = end_y - start_y;

        for (int y = 0; y < copy_height; ++y) {
                const uint32_t *src_row = sprite->pixels + (sprite_start_y + y) * sprite->width + sprite_start_x;
                uint32_t *dst_row = world_space + (start_y + y) * world_width + start_x;
                float *depth_table_row = depth_table + (start_y + y) * world_width + start_x;
                int x = 0;

                for (; x < copy_width; ++x) {
                        if (depth_table_row[x] > sprite->layer) continue;
                        if (dst_row[x] == 0){
                                dst_row[x] = src_row[x];
                        } else {
                                dst_row[x] = blend_pixels(src_row[x], dst_row[x]);        
                        }
                        depth_table_row[x] = sprite->layer;
                }
        }
}

void write_world_space_to_pixel_space()
{
        if (__AVX__) {
                write_world_space_to_pixel_space_AVX2();
        } else {
                // honestly if you dont have SIMD 
                // you shouldn't be running this
                write_world_space_to_pixel_space_SIMD();
        }
}

void clear_world_space()
{
        memset(&world_space, 0, world_height * world_width * sizeof(uint32_t));
        memset(&depth_table, 0, world_height * world_width * sizeof(float));
}

void draw_line(vec2 p1, vec2 p2, uint32_t color)
{
        int x0 = (int)p1.x;
        int y0 = (int)p1.y;
        int x1 = (int)p2.x;
        int y1 = (int)p2.y;

        int dx = x1 - x0;
        int dy = y1 - y0;

        if (dx == 0) {
                int start_y = (y0 < y1) ? y0 : y1;
                int end_y = (y0 < y1) ? y1 : y0;
                for (int y = start_y; y <= end_y; y++) {
                        set_pixel(x0, y, color);
                }
                return;
        }

        if (dy == 0) {
                int start_x = (x0 < x1) ? x0 : x1;
                int end_x = (x0 < x1) ? x1 : x0;
                for (int x = start_x; x <= end_x; x++) {
                        set_pixel(x, y0, color);
                }
                return;
        }

        int abs_dx = (dx < 0) ? -dx : dx;
        int abs_dy = (dy < 0) ? -dy : dy;
        int step_x = (dx > 0) ? 1 : -1;
        int step_y = (dy > 0) ? 1 : -1;

        int x = x0;
        int y = y0;

        if (abs_dx > abs_dy) {
                int error = abs_dx / 2;
                while (x != x1) {
                        set_pixel(x, y, color);
                        error -= abs_dy;
                        if (error < 0) {
                                y += step_y;
                                error += abs_dx;
                        }
                        x += step_x;
                }
        } else {
                int error = abs_dy / 2;
                while (y != y1) {
                        set_pixel(x, y, color);
                        error -= abs_dx;
                        if (error < 0) {
                                x += step_x;
                                error += abs_dy;
                        }
                        y += step_y;
                }
        }

        set_pixel(x1, y1, color);
}

void draw_circle(vec2 center, float radius, uint32_t color)
{
        int cx = (int)center.x;
        int cy = (int)center.y;
        int r = (int)radius;

        int x = 0;
        int y = r;
        int d = 3 - 2 * r;

        while (y >= x) {
                set_pixel(cx + x, cy + y, color);
                set_pixel(cx - x, cy + y, color);
                set_pixel(cx + x, cy - y, color);
                set_pixel(cx - x, cy - y, color);
                set_pixel(cx + y, cy + x, color);
                set_pixel(cx - y, cy + x, color);
                set_pixel(cx + y, cy - x, color);
                set_pixel(cx - y, cy - x, color);

                if (d < 0) {
                        d += 4 * x + 6;
                } else {
                        y--;
                        d += 4 * (x - y) + 10;
                }
                x++;
        }
}

Space generate_space(size_t height, size_t width, uint32_t color)
{
        Space new_space = {height, width, malloc(height * width * sizeof(uint32_t))};
        memset(new_space.blob, color, height * width);
        return new_space;
}

Space genrate_world_scale_space(uint32_t color)
{
        return generate_space(world_height, world_width, color);
}
