#include "math_tooling.h"
#include "basic_datatypes.h"
#include <math.h>
#include <stddef.h>

/*
 * vec2 math
 * */

vec2 zero_vec2()
{
        vec2 out = {0, 0};
        return out;
}

vec2 vec2_add(vec2 a, vec2 b)
{
        vec2 out = {a.x + b.x, a.y + b.y};
        return out;
}

vec2 vec2_subtract(vec2 a, vec2 b)
{
        vec2 out = {a.x - b.x, a.y - b.y};
        return out;
}

float vec2_norm2(vec2 a)
{
        return sqrt((a.x * a.x) + (a.y * a.y));
}

float euclidean_distance(vec2 a, vec2 b)
{
        vec2 delta = vec2_subtract(a, b);
        return vec2_norm2(delta);
}

vec2 perpendicular_vector(vec2 a)
{
        vec2 out = {-a.y, a.x};
        return out;
}

vec2 scale_vec2(vec2 a, float s)
{
        vec2 out = {a.x * s, a.y *s};
        return out;
}

vec2 scalar_div_vec2(vec2 a, float d)
{
        return scale_vec2(a, 1/d);
}

vec2 normalize(vec2 a)
{
        float norm = vec2_norm2(a);
        if (fabs(norm) < 1e-6) {
                return zero_vec2();
        }
        return scalar_div_vec2(a, norm);
}

vec2 normal_vector_of_line(vec2 p1, vec2 p2)
{
        vec2 out = vec2_subtract(p1, p2);
        out = perpendicular_vector(out);
        return normalize(out);
}

float dot_vec2(vec2 a, vec2 b)
{
        return a.x * b.x + a.y * b.y;
}

float clampf(float val, float min, float max)
{
        if (val < min) return min;
        if (val > max) return max;
        return val;
}

float cos_between_vectors(vec2 a, vec2 b)
{
        a = normalize(a);
        b = normalize(b);
        return clampf(dot_vec2(a, b), -1.0, 1.0);
}

float rad_to_deg(float r)
{
        return r * (180/PI);
}

float deg_to_rad(float d)
{
        return d * (PI/180);
}

vec2 project_on_to_vector(vec2 a, vec2 b)
{
        float magnitude = vec2_norm2(b);

        if (fabs(magnitude) < 1e-6) {
                return zero_vec2();
        }

        float factor = dot_vec2(a, b)/(magnitude * magnitude);
        return scale_vec2(b, factor);
}

float vec2_squared_magnitude(vec2 a)
{
        return (a.x * a.x) + (a.y * a.y);
}

vec2 mat2_transform(mat2 t, vec2 v)
{
        vec2 out = {(v.x * t.i_00) + (v.y * t.i_01), (v.x * t.i_10) + (v.y * t.i_11)};
        return out;
}

mat2 mat2_identity(float s)
{
        mat2 m = {s, 0, 0, s};
        return m;
}

mat2 mat2_mult(mat2 a, mat2 b)
{
        mat2 result = {
                a.i_00 * b.i_00 + a.i_01 * b.i_10,
                a.i_00 * b.i_01 + a.i_01 * b.i_11,
                a.i_10 * b.i_00 + a.i_11 * b.i_10,
                a.i_10 * b.i_01 + a.i_11 * b.i_11
        };
        return result;
}

float mat2_determinant(mat2 m)
{
        return m.i_00 * m.i_11 - m.i_01 * m.i_10;
}

mat2 mat2_rotate(float angle)
{
        float cos_a = cosf(angle);
        float sin_a = sinf(angle);

        mat2 m = {
                cos_a, -sin_a,
                sin_a,  cos_a
        };
        return m;
}

void apply_transform(vec2 *v2_array, size_t len, mat2 t)
{
        for (size_t i = 0; i < len; i++) {
                v2_array[i] = mat2_transform(t, v2_array[i]);
        }
}

void apply_translation(vec2 *v2_array, size_t len, vec2 t)
{
        for (size_t i = 0; i < len; i++) {
                v2_array[i] = vec2_add(t, v2_array[i]);
        }
}

float sigined_area(vec2 v1, vec2 v2, vec2 v3)
{
        vec2 p = vec2_subtract(v2, v1);
        vec2 q = vec2_subtract(v3, v1);
        return (p.x * q.y) + (p.y * q.x);
}

int is_ccw(vec2 o, vec2 v1, vec2 v2)
{
        float area = sigined_area(o, v1, v2);
        if (area == 0) ERROR_MSG("is ccw called on collinear points");
        return area > 0;
}

int is_intersecting(vec2 a, vec2 b, vec2 c, vec2 d)
{
        return (is_ccw(a, b, c) != is_ccw(a, b, d)) && (is_ccw(c, d, a) != is_ccw(c, d, b));
}

