#ifndef COMMON_H
#define COMMON_H

struct type;
struct node;
struct map;
struct map_entry;
union  map_value;
struct macroval;
struct context;
struct string;
struct lexstate;
struct allocator;
struct macro_stack;
struct var_info;
struct var_stack;

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stdarg.h>

#include "util.h"
#include "string.h"
#include "debug.h"
#include "compiler.h"
#include "hashmap.h"
#include "macros.h"
#include "tokenizer.h"

#endif
