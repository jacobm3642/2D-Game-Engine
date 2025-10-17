#include "collision.h"
#include "basic_datatypes.h"
#include "components.h"
#include "entity_utils.h"
#include "math_tooling.h"
#include "rendering.h"
#include "utils.h"
#include <stdbool.h>
#include <stddef.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

typedef struct {
        float min;
        float max;
} Projection;

typedef struct {
        int collision;
        vec2 collision_point;
} CollisionResult;

static Projection project_polygon_onto_axis(Polygon *poly, vec2 axis)
{
        vec2 world_point = vec2_add(poly->points[0], *poly->mCenter);
        float min = dot_vec2(world_point, axis);
        float max = min;

        for (size_t i = 1; i < poly->point_count; i++) {
                world_point = vec2_add(poly->points[i], *poly->mCenter);
                float proj = dot_vec2(world_point, axis);
                if (proj < min) min = proj;
                if (proj > max) max = proj;
        }

        return (Projection){min, max};
}

static int projections_overlap(Projection p1, Projection p2)
{
        return !(p1.max < p2.min || p2.max < p1.min);
}

static float projection_overlap_amount(Projection p1, Projection p2)
{
        return fminf(p1.max, p2.max) - fmaxf(p1.min, p2.min);
}

static CollisionResult polygon_collision_detailed(Collider *c1, Collider *c2)
{
        CollisionResult result = {0, {0, 0}};

        if (!c1 || !c2 || c1->type != polygon || c2->type != polygon) {
                return result;
        }

        Polygon *poly1 = &c1->bounding.polygon;
        Polygon *poly2 = &c2->bounding.polygon;

        if (!poly1->points || !poly2->points || 
                !poly1->normals || !poly2->normals ||
                !poly1->mCenter || !poly2->mCenter) {
                return result;
        }

        if (poly1->point_count == 0 || poly2->point_count == 0) {
                return result;
        }

        float min_overlap = INFINITY;
        vec2 collision_normal = {0, 0};

        for (size_t i = 0; i < poly1->point_count; i++) {
                Projection proj1 = project_polygon_onto_axis(poly1, poly1->normals[i]);
                Projection proj2 = project_polygon_onto_axis(poly2, poly1->normals[i]);

                if (!projections_overlap(proj1, proj2)) {
                        return result;
                }

                float overlap = projection_overlap_amount(proj1, proj2);
                if (overlap < min_overlap) {
                        min_overlap = overlap;
                        collision_normal = poly1->normals[i];
                }
        }

        for (size_t i = 0; i < poly2->point_count; i++) {
                Projection proj1 = project_polygon_onto_axis(poly1, poly2->normals[i]);
                Projection proj2 = project_polygon_onto_axis(poly2, poly2->normals[i]);

                if (!projections_overlap(proj1, proj2)) {
                        return result;
                }

                float overlap = projection_overlap_amount(proj1, proj2);
                if (overlap < min_overlap) {
                        min_overlap = overlap;
                        collision_normal = poly2->normals[i];
                }
        }

        result.collision = 1;

        vec2 center1 = *poly1->mCenter;
        vec2 center2 = *poly2->mCenter;
        vec2 center_diff = vec2_subtract(center2, center1);

        if (dot_vec2(collision_normal, center_diff) < 0) {
                collision_normal = scale_vec2(collision_normal, -1);
        }

        result.collision_point = vec2_add(center1, vec2_add(center2, scale_vec2(collision_normal, min_overlap * 0.5)));
        result.collision_point = scale_vec2(result.collision_point, 0.5);

        return result;
}

static CollisionResult circle_polygon_collision_detailed(Collider *circle_col, Collider *poly_col)
{
        CollisionResult result = {0, {0, 0}};

        if (circle_col->type != circle || poly_col->type != polygon) {
                return result;
        }

        Circle *circ = &circle_col->bounding.circle;
        Polygon *poly = &poly_col->bounding.polygon;

        if (!circ->mCenter || !poly->mCenter || !poly->points) {
                return result;
        }

        vec2 circle_center = vec2_add(*circ->mCenter, circ->offset);
        vec2 closest_point = circle_center;
        float min_dist_sq = INFINITY;

        for (size_t i = 0; i < poly->point_count; i++) {
                size_t next = (i + 1) % poly->point_count;

                vec2 p1 = vec2_add(poly->points[i], *poly->mCenter);
                vec2 p2 = vec2_add(poly->points[next], *poly->mCenter);

                vec2 edge = vec2_subtract(p2, p1);
                vec2 to_circle = vec2_subtract(circle_center, p1);

                float edge_length_sq = vec2_squared_magnitude(edge);
                if (edge_length_sq < 1e-6) {
                        vec2 diff = vec2_subtract(circle_center, p1);
                        float dist_sq = vec2_squared_magnitude(diff);
                        if (dist_sq < min_dist_sq) {
                                min_dist_sq = dist_sq;
                                closest_point = p1;
                        }
                        continue;
                }

                float t = dot_vec2(to_circle, edge) / edge_length_sq;
                t = clampf(t, 0.0f, 1.0f);

                vec2 point_on_edge = vec2_add(p1, scale_vec2(edge, t));
                vec2 diff = vec2_subtract(circle_center, point_on_edge);
                float dist_sq = vec2_squared_magnitude(diff);

                if (dist_sq < min_dist_sq) {
                        min_dist_sq = dist_sq;
                        closest_point = point_on_edge;
                }
        }

        result.collision = min_dist_sq <= (circ->radius * circ->radius);
        result.collision_point = closest_point;

        return result;
}

static CollisionResult circle_circle_collision_detailed(Collider *c1, Collider *c2)
{
        CollisionResult result = {0, {0, 0}};

        if (c1->type != circle || c2->type != circle) {
                return result;
        }

        Circle *circ1 = &c1->bounding.circle;
        Circle *circ2 = &c2->bounding.circle;

        if (circ1->mCenter == NULL || circ2->mCenter == NULL) {
                return result;
        }

        vec2 center1 = vec2_add(*circ1->mCenter, circ1->offset);
        vec2 center2 = vec2_add(*circ2->mCenter, circ2->offset);

        vec2 direction = vec2_subtract(center2, center1);
        float distance = vec2_norm2(direction);

        float col_dist = circ1->radius + circ2->radius;
        result.collision = distance <= col_dist;

        if (distance < 1e-6) {
                result.collision_point = center1;
        } else {
                vec2 normalized = normalize(direction);
                result.collision_point = vec2_add(center1, scale_vec2(normalized, circ1->radius));
        }

        return result;
}

static CollisionResult collision_compute(Collider *c1, Collider *c2)
{
        if (c1->type == circle && c2->type == circle) return circle_circle_collision_detailed(c1, c2);
        if (c1->type == circle && c2->type == polygon) return circle_polygon_collision_detailed(c1, c2);
        if (c1->type == polygon && c2->type == circle) return circle_polygon_collision_detailed(c2, c1);
        if (c1->type == polygon && c2->type == polygon) return polygon_collision_detailed(c1, c2);
        CollisionResult r = {0, {0, 0}};
        return r;
}

int test_collision(Collider *c1, Collider *c2)
{
        CollisionResult r = collision_compute(c1, c2);
        return r.collision;
}

int entity_collision(Entity e1, Entity e2)
{
        if (!has_component(&e1, "Collider") || !has_component(&e2, "Collider")) return false;
        Collider *col1 = get_component_by_name("Collider", e1);
        Collider *col2 = get_component_by_name("Collider", e2);
        CollisionResult c = collision_compute(col1, col2);
        if (c.collision && col1->callback != NULL) col1->callback(&e1, &e2, c.collision_point);
        if (c.collision && col2->callback != NULL) col2->callback(&e2, &e1, c.collision_point);
        return c.collision;
}

void set_collider_polygon(Collider *col)
{
        col->type = polygon;
        col->bounding.polygon.mCenter = NULL;
        col->bounding.polygon.normals = NULL;
        col->bounding.polygon.points = NULL;
        col->bounding.polygon.point_count = 0;
        col->bounding.polygon.ownership_points = true;
        col->bounding.polygon.ownership_mCenter = true;
        col->bounding.polygon.ownership_normals = true;

}

void set_collider_circle(Collider *col)
{
        col->type = circle;
        col->bounding.circle.radius = 1;
        col->bounding.circle.offset.x = 0;
        col->bounding.circle.offset.y = 0;
        col->bounding.circle.mCenter = NULL;
        col->bounding.circle.ownership_mCenter = true;
}

void set_circle_collider_mCenter_to_foreign_ptr(Circle *circ, vec2 *foreign)
{
        circ->mCenter = foreign;
        circ->ownership_mCenter = false;
}

void set_polygon_collider_mCenter_to_foreign_ptr(Polygon *poly, vec2 *foreign)
{
        poly->mCenter = foreign;
        poly->ownership_mCenter = false;
}

void set_collider_mCenter_to_foreign_ptr(Collider *col, vec2 *foreign)
{
        if (col->type == circle) set_circle_collider_mCenter_to_foreign_ptr(&col->bounding.circle, foreign);
        if (col->type == polygon) set_polygon_collider_mCenter_to_foreign_ptr(&col->bounding.polygon, foreign);
}

void collider_constructor(void *col_v)
{
        Collider *col = (Collider *)col_v;
        col->callback = NULL;
        // circle collider is the default 
        set_collider_circle(col);
}

void free_polygon(Collider *col)
{
        if (col->type != polygon) {
                ERROR_MSG("free polygon called on collider that isnt a polygon");
                return;
        }
        Polygon poly = col->bounding.polygon;
        if (poly.ownership_mCenter) free(poly.mCenter);
        if (poly.ownership_points) free(poly.points);
        if (poly.ownership_normals) free(poly.normals);
}

void free_circle(Collider *col)
{

        if (col->type != circle) {
                ERROR_MSG("free circle called on collider that isnt a circle");
                return;
        }
        Circle circ = col->bounding.circle;
        if (circ.ownership_mCenter) free(circ.mCenter);
}

void collider_deconstructor(void *col_v)
{
        Collider *col = (Collider *)col_v;
        if (col->type == circle) free_circle(col);
        if (col->type == polygon) free_polygon(col);
}

void compute_normals_of_a_polygon(Collider *c1)
{
        if(c1->type != polygon) {
                ERROR_MSG("compute normals of a polygon called on a non polygon");
                return;
        } 
        if(c1->bounding.polygon.points == NULL) {
                ERROR_MSG("polygon not properly set before calling compute_normals_of_a_polygon");
                return;
        }
        vec2 *normal_array = malloc(c1->bounding.polygon.point_count * sizeof(vec2));

        for (size_t i = 0; i < c1->bounding.polygon.point_count; i++) {
                normal_array[i] = normal_vector_of_line(
                        c1->bounding.polygon.points[i], 
                        c1->bounding.polygon.points[(i + 1) % c1->bounding.polygon.point_count]
                );
        }
        c1->bounding.polygon.normals = normal_array;
}
void set_polygon_points(Collider *c1, vec2 *vec_array, size_t len)
{
        if (c1->type != polygon) {
                ERROR_MSG("set polygon points called on a non polygon collider");
                return;
        }

        vec2 *internal_array = malloc(sizeof(vec2) * len);
        memcpy(internal_array, vec_array, len * sizeof(vec2));
        c1->bounding.polygon.points = internal_array;
        c1->bounding.polygon.point_count = len;
        compute_normals_of_a_polygon(c1);
}

void draw_polygon_collider(Collider *c1)
{
        Polygon *ctx = &c1->bounding.polygon;
        if (ctx->points == NULL || ctx->point_count <= 1) {
                ERROR_MSG("polygon not properly set before calling draw_polygon_collider");
                return;
        }
        vec2 mCenter = *ctx->mCenter;
        for (size_t i = 0; i < ctx->point_count; i++) {
                vec2 p1 = vec2_add(ctx->points[i % ctx->point_count], mCenter);
                vec2 p2 = vec2_add(ctx->points[(i + 1) % ctx->point_count], mCenter);
                draw_line(p1, p2, rgb_to_uint32(0, 255, 0));
        }
}

void draw_collider(Entity *e)
{
        if (!has_component(e, "Collider")) return;
        Collider *c1 = (Collider *)get_component_by_name("Collider", *e);
        if (c1->type == circle) {
                if (c1->bounding.circle.mCenter == NULL) return;
                draw_circle(vec2_add(c1->bounding.circle.offset, *c1->bounding.circle.mCenter), c1->bounding.circle.radius, rgb_to_uint32(0, 255, 0));
                return;
        }
        if (c1->type == polygon) {
                if (c1->bounding.polygon.mCenter == NULL) return;
                draw_polygon_collider(c1);
                return;
        }
}

void set_callback_function(Collider *c, Callbackfunction func)
{
        if (c->callback != NULL) {
                ERROR_MSG("set_callback_function called on Collider that already has callback function");
                return;
        }
        c->callback = func;
}

void set_collider_callback(Entity *e, Callbackfunction func)
{
        Collider *c = get_component_by_name("Collider", *e);
        if (c->callback == NULL) {
                set_callback_function(c, func);
                return;
        }
        // TODO: handle known set callback function eg: funcset 
}

