#include "basic_datatypes.h"
#include "components.h"
#include <stdint.h>
#include <SDL2/SDL.h>

const char CHAR_MAP[64] = {
    '\b', '\t', '\r', ' ', '!', '"',
    '%', '\'', '(', ')', '*', '+', ',',
    '-', '.', '/', ':', ';', '<', '=', '>',
    '?', '@', '[', '\\', ']', '^', '_',
    '0', '1', '2', '3', '4', '5', '6', '7', '8', '9',
    'a', 'b', 'c', 'd', 'e', 'f', 'g', 'h', 'i', 'j',
    'k', 'l', 'm', 'n', 'o', 'p', 'q', 'r', 's', 't',
    'u', 'v', 'w', 'x', 'y', 'z'
};


uint32_t rgb_to_uint32(unsigned char r, unsigned char g, unsigned char b)
{
        uint32_t value = 0;
        value = (value + r) << 8;
        value = (value + g) << 8;
        value = (value + b);
        return value;
}

int abs(int value)
{
        if (value < 0) value *= -1;
        return value;
}

char keycodeToChar(SDL_Keycode key) 
{ 
        switch (key) {
                case SDLK_BACKSPACE: return '\b';
                case SDLK_TAB: return '\t';
                case SDLK_RETURN: return '\r';
                case SDLK_ESCAPE: return 27; // or '^['
                case SDLK_SPACE: return ' ';
                case SDLK_EXCLAIM: return '!';
                case SDLK_QUOTEDBL: return '"';
                case SDLK_HASH: return '#';
                case SDLK_DOLLAR: return '$';
                case SDLK_AMPERSAND: return '&';
                case SDLK_QUOTE: return '\'';
                case SDLK_LEFTPAREN: return '(';
                case SDLK_RIGHTPAREN: return ')';
                case SDLK_ASTERISK: return '*';
                case SDLK_PLUS: return '+';
                case SDLK_COMMA: return ',';
                case SDLK_MINUS: return '-';
                case SDLK_PERIOD: return '.';
                case SDLK_SLASH: return '/';
                case SDLK_0: return '0';
                case SDLK_1: return '1';
                case SDLK_2: return '2';
                case SDLK_3: return '3';
                case SDLK_4: return '4';
                case SDLK_5: return '5';
                case SDLK_6: return '6';
                case SDLK_7: return '7';
                case SDLK_8: return '8';
                case SDLK_9: return '9';
                case SDLK_COLON: return ':';
                case SDLK_SEMICOLON: return ';';
                case SDLK_LESS: return '<';
                case SDLK_EQUALS: return '=';
                case SDLK_GREATER: return '>';
                case SDLK_QUESTION: return '?';
                case SDLK_AT: return '@';
                case SDLK_LEFTBRACKET: return '[';
                case SDLK_BACKSLASH: return '\\';
                case SDLK_RIGHTBRACKET: return ']';
                case SDLK_CARET: return '^';
                case SDLK_UNDERSCORE: return '_';
                case SDLK_BACKQUOTE: return '`';
                case SDLK_a: return 'a';
                case SDLK_b: return 'b';
                case SDLK_c: return 'c';
                case SDLK_d: return 'd';
                case SDLK_e: return 'e';
                case SDLK_f: return 'f';
                case SDLK_g: return 'g';
                case SDLK_h: return 'h';
                case SDLK_i: return 'i';
                case SDLK_j: return 'j';
                case SDLK_k: return 'k';
                case SDLK_l: return 'l';
                case SDLK_m: return 'm';
                case SDLK_n: return 'n';
                case SDLK_o: return 'o';
                case SDLK_p: return 'p';
                case SDLK_q: return 'q';
                case SDLK_r: return 'r';
                case SDLK_s: return 's';
                case SDLK_t: return 't';
                case SDLK_u: return 'u';
                case SDLK_v: return 'v';
                case SDLK_w: return 'w';
                case SDLK_x: return 'x';
                case SDLK_y: return 'y';
                case SDLK_z: return 'z';
                default: return '?'; // Unknown or non-character key
        }
}

int charToIndex(char c) 
{
        for (int i = 0; i < 64; i++) {
                if (CHAR_MAP[i] == c)
                        return i;
        }
        return -1; // not found
}

int keycodeToIndex(SDL_Keycode key) 
{
        char c = keycodeToChar(key);
        return charToIndex(c);
}

char indexToChar(int index) 
{
        if (index >= 0 && index < 64)
                return CHAR_MAP[index];
        return '?'; // Out of range
}

vec2 *get_pos_vec2_from_entity(Entity e)
{
        vec2 *pos = (vec2 *)&((Position *)get_component_by_name("Position", e))->position_Data.pos2;
        return pos;
}

int is_close(float a, float b) 
{
    const float EPSILON = 1e-6f;
    return fabs(a - b) < EPSILON;
}

