#ifndef MACROS_H
#define MACROS_H

#include "common.h"

enum mvartype {
    t_bool,
    t_string,
    t_int,
    t_node,
    t_nil
};

struct macro_stack {
    map gensym; /* str -> macroval */
    map local;  /* str -> macroval */
    macro_stack* prev;
};

struct var_stack {
    int offset;
    map vars;        /* str -> var_info */
    var_stack* prev; /* if NULL -> global scope */
};

struct context {
    int arch;
    node* root;
    int offset;
    unsigned long symcount;
    macro_stack* mstack;
    var_stack* vstack;
    map func_macros;     /* str -> node */
    map comp_macros;     /* str -> node */
    map global;          /* str -> macroval */
    map types;           /* str -> var_info */
    map labels;          /* str -> bool */
    map mcmap;           /* str -> func */
    map kwmap;           /* str -> func */
};

macroval expr(context* s, node* node);
void state_init(context* s, node* root);
macroval macrocall(context* s, char* macro, node* args, bool expand);
node* parse(node* node);

#endif
