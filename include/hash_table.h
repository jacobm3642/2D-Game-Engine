#ifndef HASH_TABLE_H
#define HASH_TABLE_H

#include <stddef.h>
#include <stdint.h>
typedef struct Table_pair {
        char key[256];
        void *value;
} Table_pair;

typedef struct Hash_table_fixed_size_ptr {
        size_t size;
        size_t used;
        Table_pair *table;        
} Hash_table_fixed_size;

Hash_table_fixed_size init_fixed_size_hash_table(size_t size);
void update_table_value(char *key, void *value, Hash_table_fixed_size table);
void *retreve_value(char *key, Hash_table_fixed_size table);
void delete_value(char *key, Hash_table_fixed_size table);
#endif // !HASH_TABLE_H
