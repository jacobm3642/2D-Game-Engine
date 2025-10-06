#ifndef UPDATE_H
#define UPDATE_H
#include <stdbool.h>
#include "components.h"
#include "containers.h"
typedef void update(Entity *e);

typedef struct Update {
        bool update_set;
        update *update_func_ptr;
        Con_Hash_Table knowledge;
} Update;

void add_knowladge(Entity *e, char *label, void *data);
void call_update(Entity *e);
void set_update_ptr(Entity *e, update *u);
void *get_knowladge(Entity *e, char *label);


#endif // !UPDATE_H
