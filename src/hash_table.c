#include "hash_table.h"
#include "basic_datatypes.h"
#include <stddef.h>
#include <stdint.h>
#include <stdlib.h>
#include <string.h>


uint32_t Jenkins_one_at_a_time_hash(const char *str)
{
    uint32_t hash, i;
    for (hash = i = 0; str[i] != '\0'; ++i)
    {
        hash += str[i];
        hash += (hash << 10);
        hash ^= (hash >> 6);
    }
    hash += (hash << 3);
    hash ^= (hash >> 11);
    hash += (hash << 15);
    return hash;
}

void set_pair_to_zero(Table_pair *pair)
{
        pair->key[0] = '\0';
        pair->value = NULL;
}

Hash_table_fixed_size init_fixed_size_hash_table(size_t size)
{
        Hash_table_fixed_size table = {size, 0, calloc(sizeof(Table_pair), size)};
        for (size_t i = 0; i < size; i++) {
                set_pair_to_zero(&table.table[i]);
        }
        return table;
}

void update_table_value(char *key, void *value, Hash_table_fixed_size table)
{
        Table_pair pair = {.value = value};
        for (int i = 0; i < 255; i++) {
                pair.key[i] = key[i];
                if (key[i] == '\0') {
                        break;
                }
        }
        pair.key[255] = '\0';
        uint32_t hash_value = Jenkins_one_at_a_time_hash(pair.key) % table.size;
        Table_pair *field = table.table;
        for (size_t i = 0; i < table.size; i++) {
                if (field[hash_value].key[0] == '\0' || !strcmp(field[hash_value].key, pair.key)) {
                        memcpy(&field[hash_value], &pair, sizeof(Table_pair));
                        return;
                }
                hash_value += 1;
                hash_value %= table.size;
        }
        ERROR_MSG("hash table full");
}

Table_pair *retreve_pair_ptr(char *key, Hash_table_fixed_size table) 
{
        char *cleaned_key = malloc(256);
        for (int i = 0; i < 255; i++) {
                cleaned_key[i] = key[i];
                if (key[i] == '\0') {
                        break;
                }
        }
        cleaned_key[255] = '\0';
        uint32_t hash_value = Jenkins_one_at_a_time_hash(cleaned_key) % table.size;
        Table_pair *field = table.table;
        for (size_t i = 0; i < table.size; i++) {
                if (!strcmp(field[hash_value].key, cleaned_key)) {
                        return &field[hash_value];
                }
                hash_value += 1;
                hash_value %= table.size;
        }
        return NULL;        

}

void *retreve_value(char *key, Hash_table_fixed_size table)
{
        Table_pair *pair = retreve_pair_ptr(key, table);
        if (pair != NULL) {
                return pair->value;
        }
        return NULL;
}

void delete_value(char *key, Hash_table_fixed_size table)
{
        Table_pair *pair = retreve_pair_ptr(key, table);
        if (pair != NULL) {
                set_pair_to_zero(pair);
        }
}
