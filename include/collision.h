#ifndef COLLISION_H
#define COLLISION_H
#include "basic_datatypes.h"
#include "components.h"
#include <stddef.h>

typedef void (*Callbackfunction)(Entity*, Entity*, vec2 collision_point);

typedef struct Polygon {
        size_t point_count;
        char ownership_points;
        char ownership_mCenter;
        char ownership_normals;
        vec2 *points;
        vec2 *mCenter;
        vec2 *normals;
} Polygon;

typedef struct Circle {
        char ownership_mCenter;
        vec2 *mCenter;
        vec2 offset;
        float radius;
} Circle;

typedef enum Collider_t {
        circle, polygon
} Collider_t;

typedef struct Collider {
        Collider_t type;
        union {
                Circle circle;
                Polygon polygon;
        } bounding;
        Callbackfunction callback;
} Collider;

int test_collision(Collider *c1, Collider *c2);
int entity_collision(Entity e1, Entity e2);

void collider_constructor(void *col_v); // circle collider is the default 
void collider_deconstructor(void *col_v);

void set_collider_polygon(Collider *col);
void set_collider_circle(Collider *col);

void set_collider_mCenter_to_foreign_ptr(Collider *col, vec2 *foreign);
void set_polygon_points(Collider *c1, vec2 *vec_array, size_t len);

void draw_collider(Collider *c1);

#endif // !COLLISION_H
