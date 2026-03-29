#ifndef HASHMAP_H
#define HASHMAP_H

#include "common.h"

/* closed addressing is used */

typedef macroval (*macro_fn)   (context*, node*);
typedef string   (*keyword_fn) (context*, node*);

union map_value {
    node* node;
    var_info var_info;
    macroval macroval;
    macro_fn macro_fn;
    keyword_fn keyword_fn;
};

struct map_entry {
    string key;
    map_entry* next;
    map_value value;
};

struct map {
    map_entry** arr;
    int size;
};

unsigned int hash(char* key);
void map_init(map* map, int size);
void map_destroy(map* map);
map_value* map_get(map* map, char* key);
void map_set(map* map, char* key, map_value value);
void map_delete(map* map, char* key);

node*       map_get_node     (map* map, char* key);
var_info*   map_get_var_info (map* map, char* key);
macroval*   map_get_macroval (map* map, char* key);
macro_fn    map_get_macro_fn (map* map, char* key);
keyword_fn  map_get_keyword  (map* map, char* key);

void map_set_node     (map* map, char* key, node* value);
void map_set_var_info (map* map, char* key, var_info value);
void map_set_macroval (map* map, char* key, macroval value);
void map_set_macro_fn (map* map, char* key, macro_fn value);
void map_set_keyword  (map* map, char* key, keyword_fn value);

#endif
