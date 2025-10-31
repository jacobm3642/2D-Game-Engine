#include "basic_datatypes.h"
#include "binary_tree.h"
#include "components.h"
#include "containers.h"
#include "entity_utils.h"
#include <stddef.h>
#include <stdint.h>
#include <stdlib.h>

enum dimension {
        x,
        y
};

typedef struct split_array {
        size_t length;
        size_t split_pos;
        vec2 **bottom;
        vec2 **top;
} split_array;

vec2 avg_position(vec2 **array, size_t len)
{
        vec2 avg_pos = {0, 0};
        for (size_t i = 0; i < len; i++) {
                avg_pos.x += (*array[i]).x;
                avg_pos.y += (*array[i]).y;
        }
        avg_pos.x /= len;
        avg_pos.y /= len;
        return avg_pos;
}

split_array split_vec2_array_on_pivot(vec2 *array, size_t length, float pivot, enum dimension side)
{
        vec2 **underlaying_array = malloc(length * sizeof(vec2*));
        split_array pivoted_array = {length, 0, underlaying_array, NULL};
        size_t top_pos = length - 1;
        size_t bottom_pos = 0;
        for (size_t i = 0; i < length; i++) {
                switch (side) {
                        case x:
                        if (array[i].x < pivot) {
                                underlaying_array[bottom_pos] = &array[i];
                                bottom_pos++;
                        } else {
                                underlaying_array[top_pos] = &array[i];
                                top_pos--;
                        }

                        break;
                        case y:
                        if (array[i].y < pivot) {
                                underlaying_array[bottom_pos] = &array[i];
                                bottom_pos++;
                        } else {
                                underlaying_array[top_pos] = &array[i];
                                top_pos--;
                        }

                        break;
                }
        }
        pivoted_array.top = underlaying_array + bottom_pos;
        pivoted_array.split_pos = bottom_pos;
        return pivoted_array;
}

vec2 **extract_vec2_ptr_array(size_t *len)
{
        Con_Linked_List entity_ll = get_entitys_ll();
        *len = entity_ll.count;
        vec2 **array = malloc(*len * sizeof(vec2*));
        Entity *e = NULL;
        for (size_t i = 0; i < *len; i++) {
                e = sequential_access_linked_list(&entity_ll);
                if (e == NULL) break;
                Position *p = (Position *)get_component_by_name("Position", *e);
                if (p == NULL) continue;
                vec2 *v = (vec2 *)&p->position_Data.pos2;
                array[i] = v;
        }
        return array;
}
