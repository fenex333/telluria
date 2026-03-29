#include "common.h"

/* Fowler–Noll–Vo hash */

unsigned int hash(char* key)
{
    int i = 0;
    unsigned int hash = 2166136261;
    unsigned int prime = 16777619;

    while (key[i]) {
        hash ^= key[i++];
        hash *= prime;
    }

    return hash;
}

void map_init(map* map, int size)
{
    map->size = size;
    map->arr = calloc(size, sizeof(void*));
}

void map_destroy(map* map)
{
    int i;
    for (i = 0; i < map->size; i++) {
        map_entry* entry = map->arr[i];
        while (entry) {
            map_entry* this = entry;
            entry = entry->next;
            free(this);
        }
    }

    free(map->arr);
}

map_value* map_get(map* map, char* key)
{
    int index = hash(key) % map->size;
    map_entry* entry = map->arr[index];

    while (entry) {
        if (strcmp(key, entry->key.arr) == 0)
            return &entry->value;
        entry = entry->next;
    }

    return NULL;
}

void map_set(map* map, char* key, map_value value)
{
    int index = hash(key) % map->size;
    map_entry* entry = malloc(sizeof(map_entry));
    map_delete(map, key);
    str_plain(&entry->key, key);
    entry->value = value;
    map->arr[index] = entry;
    entry->next = NULL;
}

void map_delete(map* map, char* key)
{
    int index = hash(key) % map->size;
    map_entry* entry = map->arr[index];
    map_entry* prev = NULL;

    while (entry) {
        if (strcmp(key, entry->key.arr) == 0) {
            if (prev)
                prev->next = entry->next;
            else
                map->arr[index] = NULL;

            free(entry);
            return;
        }

        prev = entry;
        entry = entry->next;
    }
}



/* ---------------- type-specific wrapper function ---------------- */



var_info* map_get_var_info(map* map, char* key)
{
    return &map_get(map, key)->var_info;
}

node* map_get_node(map* map, char* key)
{
    return map_get(map, key)->node;
}

macroval* map_get_macroval(map* map, char* key)
{
    return &map_get(map, key)->macroval;
}

macro_fn map_get_macro_fn(map* map, char* key)
{
    return map_get(map, key)->macro_fn;
}

keyword_fn map_get_keyword(map* map, char* key)
{
    return map_get(map, key)->keyword_fn;
}

void map_set_node(map* map, char* key, node* value)
{
    map_value v;
    v.node = value;
    map_set(map, key, v);
}

void map_set_var_info(map* map, char* key, var_info value)
{
    map_value v;
    v.var_info = value;
    map_set(map, key, v);
}

void map_set_macroval(map* map, char* key, macroval value)
{
    map_value v;
    v.macroval = value;
    map_set(map, key, v);
}

void map_set_macro_fn(map* map, char* key, macro_fn value)
{
    map_value v;
    v.macro_fn = value;
    map_set(map, key, v);
}

void map_set_keyword(map* map, char* key, keyword_fn value)
{
    map_value v;
    v.keyword_fn = value;
    map_set(map, key, v);
}
