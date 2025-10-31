#ifndef entity_utils_H
#define entity_utils_H
#include "components.h"
#include "basic_datatypes.h"
#include "containers.h"

void fit_collider_to_square_sprite(Entity *e);
void set_circle_collider_to_sprite(Entity *e);
void set_2d_pos(Entity e, float x, float y);
void draw_entity(Entity e);
void draw_point(Entity *e1, Entity *e2, vec2 point);
void *encapsulate(void *data, size_t size);
Entity *init_entity_internal(unsigned long long sig);
void draw_all_entitys();
void update_all_entitys();
int has_component(Entity *e, char *component_name);
Con_Linked_List get_entitys_ll();


#endif  // INCLUDE/home/jacob/code/game_jam/includeentity_utilsentity_utils.h_
