#include "update.h"
#include "basic_datatypes.h"
#include "components.h"
#include "containers.h"
#include "hash_table.h"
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
        if (!update_component->update_set || update_component->update_func_ptr == NULL) {
                return;
        }
        if (update_component->knowledge.table == NULL) {
                update_component->knowledge = init_fixed_size_hash_table(16);
        }
        if (update_component->update_func_ptr != NULL) {
                update_component->update_func_ptr(e);
        } else {
                DEBUG_MSG("call update called on Entity with update_func_ptr set to NULL");
        }
}

void add_knowladge(Entity *e, char *label, void *data)
{
        Update *update_component = (Update *)get_component_by_name("Update", *e);
        if (update_component->knowledge.table == NULL) {
                update_component->knowledge = init_fixed_size_hash_table(16);
        }
        update_table_value(label, data, update_component->knowledge);
}

void *get_knowladge(Entity *e, char *label)
{
        Update *update_component = (Update *)get_component_by_name("Update", *e);
        if (update_component->knowledge.table == NULL) {
                update_component->knowledge = init_fixed_size_hash_table(16);
        }
        return retreve_value(label, update_component->knowledge);
}

void init_update(Entity *e)
{
        Update *update_component = (Update *)get_component_by_name("Update", *e);
        update_component->update_func_ptr = NULL;
        update_component->knowledge = init_fixed_size_hash_table(16);
}
