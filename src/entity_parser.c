#include <stdio.h>
#include <string.h>
#include <errno.h>
#include <stdlib.h>
#include <toml.h>
#include "components.h"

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
        print_table_keys(open_subtable(main, "entity"));
}

toml_table_t *get_entity_type(char *filepath, char *entity_type)
{
        toml_table_t *top_level_table = get_toml_table(filename);
        toml_table_t *entity_table = get_subtable(top_level_table, "entity");
        return get_subtable(entity_table, entity_type);
}

bool is_component(char *name)
{
        for (int i = 0; i <)
}

void genrate_entity(toml_table_t *entity_table)
{
        unsigned long long sig = 0;
        for (int i = 0; ; i++) {
                const char* key = toml_key_in(main, i);
                if (!key) break;
                
        }
}


toml_table_t *