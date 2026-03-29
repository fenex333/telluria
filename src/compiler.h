#ifndef COMPILER_H
#define COMPILER_H

#include "common.h"

/*

type can have either
    a null ptr (base type or type hashmap lookup)
    an array of 1 element (pointer to another type)
    an array of n>1 elements (struct decl or funcion pointer) (if func ptr, type size is set as sizeof(int))

(Dog)
(Dog 5)                                     // array
(#ptr int)
(#const (#ptr int))
(#hollow (#const (#ptr int)))

(int (#const bool) Dog)                     // func ptr
(((int int int) (bool float) (void Dog)))   // higher order fn
((float f) (int counter) (Dog john))        // struct decl

final trees are added into a hashmap of types by string keys

validate label: must be in eclosed scope or contain one (maybe done by macros)

on jump, check if label exists in labels hash table
    true: leave it as is, assembler will substitute
    false: check if variable with this name exists and its integer type (on #call only)
        true: output (pseudocode) "jmp [addr]", where addr is address of variable
        false: error

on var set: identifier for value being set is first checked in labels table and subs as it is, as with jump kw

*/



struct type {
    bool m_volatile;     /* ignored in this compiler, as it doesnt do any optimizations */
    bool m_const;
    bool m_hollow;
    bool m_extern;       /* mark extern to use globals from other translation units */
    bool m_global;       /* visible to other translation units */
    type* types;
    string* fields;      /* array of field names */
    int* offsets;        /* array of field offsets */
    int arr_len;
    int size;
    string str;
};

struct node {
    node* next;
    node* child;
    string str;
    type* type;
    int lex;
    int column;
    int line;
};

struct var_info {
    int offset;
    type* type;
    node* def;
};

struct macroval {
    int type;
    bool v_bool;
    string v_str;
    int v_int;
    node* v_node;
};

void compiler_init(context* s);
string compile(context* s, node* node);
void compile_all(context* s, string* result);

#endif
