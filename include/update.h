#ifndef UPDATE_H
#define UPDATE_H
#include <stdbool.h>
#include "components.h"
#include "containers.h"
#include "hash_table.h"
typedef void update(Entity *e);

typedef struct Update {
        bool update_set;
        update *update_func_ptr;
        Hash_table_fixed_size knowledge;
} Update;

void add_knowladge(Entity *e, char *label, void *data);
void call_update(Entity *e);
void set_update_ptr(Entity *e, update *u);
void *get_knowladge(Entity *e, char *label);
void init_update(Entity *e);

#endif // !UPDATE_H
