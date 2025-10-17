#include <stdio.h>
#include <string.h>
#include <errno.h>
#include <stdlib.h>
#include <toml.h>
#include <stdbool.h>
#include "components.h"
#include "sprites.h"
#include "string_tools.h"
#include "collision.h"
#include "entity_utils.h"
#include "basic_datatypes.h"
#include "update.h"

toml_table_t *get_toml_table(char *filepath)
{
        FILE* fp;
        char errbuf[200];

        fp = fopen(filepath, "r");
        if (!fp) {
                return (void *)0;
        }

        toml_table_t* conf = toml_parse_file(fp, errbuf, sizeof(errbuf));
        fclose(fp);
        return conf;

}

toml_table_t *get_subtable(toml_table_t *table, char *table_name)
{
        return toml_table_in(table, table_name);
}

void print_table_keys(toml_table_t *main)
{
        for (int i = 0; ; i++) {
                const char* key = toml_key_in(main, i);
                if (!key) break;
                printf("key %d: %s\n", i, key);
        }
}

void print_keys(char *filepath)
{
        toml_table_t *main = get_toml_table(filepath);
        print_table_keys(main);
        print_table_keys(get_subtable(main, "entity"));
        toml_free(main);
}

bool is_component(char *name)
{
        for (int i = 0; i < 64; i++) {
                if (get_component_name(i) != NULL && !strcmp(get_component_name(i), name)) {
                        return true;
                }
        }
        return false;
}

void *get_array(toml_table_t *t, char *name, int *len_out)
{
        toml_array_t *arr = toml_array_in(t, name);
        int len = toml_array_nelem(arr);
        if (len_out != NULL) *len_out = len;
        char type = toml_array_type(arr);
        if (!(type == 'i' || type == 'd')) {
                ERROR_MSG("non int or double types not implemted yet");
                return NULL;
        }
        size_t size = 0;
        switch (type) {
                case 'i':
                size = sizeof(int);
                break;
                case 'd':
                size = sizeof(double);
                break;
        }
        void *array_out = malloc(size * len);
        for (int i = 0; i < len; i++) {
                switch (type) {
                        case 'i':
                        ((int *)array_out)[i] = toml_int_at(arr, i).u.i;
                        break;
                        case 'd':
                        ((double *)array_out)[i] = toml_double_at(arr, i).u.d;
                }
        }
        return array_out;
}

void set_sub_field(char *name, toml_table_t *t, Entity *e)
{
        if (!strcmp(name, "layer")) {
                Sprite *s = get_component_by_name("Sprite", *e);
                s->layer = (float)toml_double_in(t, "layer").u.d;
                return;
        }
}

void set_enitity_value(Entity *e, char *name, toml_table_t *entity_table) 
{
        switch (get_component_id(name)) {
                case 1: // Postion 
                {int *pos = get_array(entity_table, name, NULL);
                set_2d_pos(*e, (float)pos[0], (float)pos[1]);
                free(pos);}
                break;
                case 2: // Sprite
                read_tga(toml_string_in(entity_table, name).u.s, (Sprite *)get_component_by_name("Sprite", *e));
                break;
                case 3: // Collider
                if (!strcmp(toml_string_in(entity_table, name).u.s, "Polygon")) {
                                fit_collider_to_square_sprite(e);
                } else {
                                set_circle_collider_to_sprite(e);
                }
                break;
                case 4: // update
                init_update(e); 
                break;
                default: //pass to subobject fields
                set_sub_field(name, entity_table, e); 
                break;
        }
}

Entity *genrate_entity(toml_table_t *entity_table)
{
        unsigned long long sig = 0;
        for (int i = 0; ; i++) {
                const char* key = toml_key_in(entity_table, i);
                if (!key) break;
                if (is_component((char *)key)){
                        enable_component_by_name(key, &sig);        
                } 
        }
        Entity *e = init_entity_internal(sig);
        
        for (int i = 0; ; i++) {
                const char* key = toml_key_in(entity_table, i);
                if (!key) break;
                if (is_component((char *)key)){
                        set_enitity_value(e, (char *)key, entity_table);
                } 
        }
        
        return e;
}


Entity *genrate_entity_from_path(char *filepath, char *path)
{
        int step_count = 0;
        char **steps = splitString(path, '/', &step_count);
        toml_table_t *table = get_toml_table(filepath);
        toml_table_t *top_level_table = table;
        for (int i = 0; i < step_count; i++) {
                table = get_subtable(table, steps[i]);
        }
        freeStringArray(steps, step_count);
        Entity *e = genrate_entity(table);
        toml_free(top_level_table);
        return e;
}
