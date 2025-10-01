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
}

toml_table_t *get_entity_type(char *filepath, char *entity_type)
{
        toml_table_t *top_level_table = get_toml_table(filepath);
        toml_table_t *entity_table = get_subtable(top_level_table, "entity");
        return get_subtable(entity_table, entity_type);
}

bool is_component(char *name)
{
        for (int i = 0; i < 64; i++) {
                if (strcmp(get_component_name(i), name)) {
                        return true;
                }
        }
        return false;
}

void set_enitity_value(Entity *e, char *name, toml_table_t *entity_table) 
{
        switch (get_component_id(name)) {
                case 1: // Postion 
                break;
                case 2: // Sprite
                read_tga(toml_string_in(entity_table, name).u.s, (Sprite *)get_component_by_name("Sprite", *e));
                break;
                case 3: // Collider
                printf("%s\n", toml_string_in(entity_table, name).u.s);
                if (strcmp(toml_string_in(entity_table, name).u.s, "Polygon")) {
                                fit_collider_to_square_sprite(e);
                } else {
                                set_circle_collider_to_sprite(e);
                }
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
        for (int i = 0; i < step_count; i++) {
                table = get_subtable(table, steps[i]);
        }
        return genrate_entity(table);
}
