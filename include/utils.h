#ifndef UTILS_H
#define UTILS_H
#include <stdint.h>
#include <SDL2/SDL.h>
#include "basic_datatypes.h"
#include "components.h"

uint32_t rgb_to_uint32(unsigned char r, unsigned char g, unsigned char b);
char keycodeToChar(SDL_Keycode key);
int charToIndex(char c);
int keycodeToIndex(SDL_Keycode key);
char indexToChar(int index);
int abs(int value);
vec2 *get_pos_vec2_from_entity(Entity e);
int is_close(float a, float b);

#endif
