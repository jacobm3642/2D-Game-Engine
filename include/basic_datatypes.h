#ifndef BASIC_DATATYPES_H
#define BASIC_DATATYPES_H

#define PI 3.14159265358979323846

typedef struct vec2 {
        float x;
        float y;
} vec2;

typedef struct mat2{
        float i_00, i_10, i_01, i_11;
} mat2;


/* 
 * logging
 * */

#ifndef DISABLE_LOGGING
#include <stdio.h>

#define ERROR_MSG(fmt, ...) \
do { \
    printf("[\033[31mERROR\033[39m] %s:%d: " fmt "\n", __FILE__, __LINE__, ##__VA_ARGS__); \
} while (0);

#ifdef DEBUG

#define DEBUG_MSG(fmt, ...) \
do { \
    printf("[\033[36mDEBUG\033[39m] %s:%d: " fmt "\n", __FILE__, __LINE__, ##__VA_ARGS__); \
} while (0);

#else

#define DEBUG_MSG(fmt, ...)

#endif // DEBUG

#else

#define ERROR_MSG(fmt, ...)
#define DEBUG_MSG(fmt, ...)

#endif // !DISABLE_LOGGING

#endif // !BASIC_DATATYPES_H
