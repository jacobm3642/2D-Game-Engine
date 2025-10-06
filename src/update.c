#include "update.h"
#include "basic_datatypes.h"
#include "components.h"
#include "containers.h"
#include <string.h>

void set_update_ptr(Entity *e, update *u)
{
        Update *update_component = (Update *)get_component_by_name("Update", *e);
        update_component->update_func_ptr = u;
        update_component->update_set = true;
}

void call_update(Entity *e)
{
        Update *update_component = (Update *)get_component_by_name("Update", *e);
        if (!update_component->update_set) {
                return;
        }
        if (update_component->knowledge.entries.blob == NULL) {
                update_component->knowledge = init_hash_table(5, 0.75, NULL, NULL, NULL);
        }
        update_component->update_func_ptr(e);
}


// TODO: write a new hash table for knowledge dict
void add_knowladge(Entity *e, char *label, void *data)
{
        ERROR_MSG("hash table implentation is flawed");
        Update *update_component = (Update *)get_component_by_name("Update", *e);
        if (update_component->knowledge.entries.blob == NULL) {
                update_component->knowledge = init_hash_table(5, 0.75, NULL, NULL, NULL);
        }
        hash_table_insert((void *)label, strlen(label), data, &update_component->knowledge);
}

void *get_knowladge(Entity *e, char *label)
{
        ERROR_MSG("hash table implentation is flawed");
        Update *update_component = (Update *)get_component_by_name("Update", *e);
        if (update_component->knowledge.entries.blob == NULL) {
                return NULL;
        }
        return hash_table_lookup(label, strlen(label), &update_component->knowledge);
}
