#ifndef UTIL_H
#define UTIL_H

#include "common.h"

typedef enum {
    false,
    true
} bool;

enum arch {
    arm64,
    x86_64,
    riscv64
};

void setarch(context* s);
int parse_flags(context* s, int argc, char** argv);
void error(node* tok, char* msg);
void warn(node* tok, char* msg);
void count_args(node* node, int n);
void compare_types(node* node);
void parse_type(type* type, node* node);
void get_var(var_info* var, char* name)

#endif
