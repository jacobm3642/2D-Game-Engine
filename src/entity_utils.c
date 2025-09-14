#include "basic_datatypes.h"
#include "entity_utils.h"
#include "components.h"
#include "sprites.h"
#include "collision.h"
#include "math_tooling.h"
#include "utils.h"
#include "rendering.h"
#include "containers.h"
#include <stddef.h>
#include <stdlib.h>
#include <string.h>

Con_Linked_List entitys = {.vaild = false};

void *encapsulate(void *data, size_t size)
{
        void *blob = malloc(size);
        memcpy(blob, data, size);
        return blob;
}

Entity *init_entity_internal(unsigned long long sig)
{
        if (!entitys.vaild) {
                entitys = init_linked_list(NULL, NULL, NULL);
        }

        Entity new_e = init_entity(sig);
        Entity *e = encapsulate(&new_e, sizeof(Entity));
        insert_linked_list(e, entitys.count, &entitys);
        return e;
}

void set_2d_pos(Entity e, float x, float y)
{
        vec2 *pos = get_pos_vec2_from_entity(e);
        pos->x = x;
        pos->y = y;
}

void draw_entity(Entity e)
{
        copy_sprite_to_world(get_component_by_name("Sprite", e), *get_pos_vec2_from_entity(e));
}

void draw_all_entitys()
{
        Entity *e;
        while ((e = (Entity *)sequential_access_linked_list(&entitys)) != NULL) {
                draw_entity(*e);
        }
}

void fit_collider_to_square_sprite(Entity *e)
{
        vec2 *pos = get_pos_vec2_from_entity(*e);
        Sprite *s = (Sprite *)get_component_by_name("Sprite", *e);
        vec2 shift = {(float)s->height/2-1, (float)s->width/2-1};
        Collider *c = (Collider *)get_component_by_name("Collider", *e);
        
        set_collider_polygon(c);
        
        vec2 v[4] = {{-1, 1}, {1, 1}, {1, -1}, {-1, -1}};
        
        mat2 r45 = mat2_identity((float)s->width/2);

        apply_transform(v, 4, r45);
        apply_translation(v, 4, shift);


        set_polygon_points(c, v, sizeof(v) / sizeof(vec2));
        set_collider_mCenter_to_foreign_ptr(c, pos);

}

void set_circle_collider_to_sprite(Entity *e)
{
        vec2 *pos = get_pos_vec2_from_entity(*e);
        Collider *c = (Collider *)get_component_by_name("Collider", *e);
        Sprite *s = (Sprite *)get_component_by_name("Sprite", *e);
        vec2 shift = {(float)s->height/2-1, (float)s->width/2-1};
        
        c->bounding.circle.radius = shift.x + 1;
        c->bounding.circle.offset = shift;

        set_collider_mCenter_to_foreign_ptr(c, pos);
}
