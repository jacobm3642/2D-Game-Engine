#ifndef MATH_TOOLING_H
#define MATH_TOOLING_H
#include "basic_datatypes.h"

vec2 vec2_subtract(vec2 a, vec2 b);
float euclidean_distance(vec2 a, vec2 b);
vec2 vec2_add(vec2 a, vec2 b);
vec2 perpendicular_vector(vec2 a);
vec2 scale_vec2(vec2 a, float s);
float vec2_norm2(vec2 a);
vec2 scalar_div_vec2(vec2 a, float d);
vec2 normalize(vec2 a);
vec2 normal_vector_of_line(vec2 p1, vec2 p2);
float dot_vec2(vec2 a, vec2 b);
float clampf(float val, float min, float max);
float cos_between_vectors(vec2 a, vec2 b);
vec2 project_on_to_vector(vec2 a, vec2 b);
void apply_transform(vec2 *v2_array, size_t len, mat2 t);
mat2 mat2_rotate(float angle);
mat2 mat2_mult(mat2 a, mat2 b);
mat2 mat2_identity(float s);
void apply_translation(vec2 *v2_array, size_t len, vec2 t);
float vec2_squared_magnitude(vec2 a);



// pass though from math.h
float acosf(float);
float asinf(float);
float atanf(float);

float sinf(float);
float cosf(float);
float tanf(float);

#endif // !MATH_TOOLING_H
