#include "common.h"

/* if var string, returns node pointing to variable declaration
 * if type string, returns node pointing to type struct declaration */

macroval api_typeof(context* s, node* node)
{
    var_info* def;
    macroval arg, result;
    count_args(node, 1);
    result.type = t_node;
    arg = expr(s, node->next);

    if (arg.type != t_string)
        error(node, "argument must be a string");

    def = map_get_var_info(&s->vstack->vars, arg.v_str.arr);

    if (def) {
        result.v_node = def->def;
        return result;
    }

    def = map_get_var_info(&s->types, arg.v_str.arr);

    if (def) {
        result.v_node = def->def;
        return result;
    }

    result.type = t_nil;
    return result;
}

/* accepts either name of the type or name of the variable */

macroval api_sizeof(context* s, node* node)
{
    var_info* type;
    macroval arg, result;
    count_args(node, 1);
    result.type = t_int;
    arg = expr(s, node->next);

    if (arg.type != t_string)
        error(node, "argument must be a string");

    type = map_get_var_info(&s->vstack->vars, arg.v_str.arr);

    if (type) {
        result.v_int = type->type->size;
        return result;
    }

    type = map_get_var_info(&s->types, arg.v_str.arr);

    if (type) {
        result.v_int = type->type->size;
        return result;
    }

    result.type = t_nil;
    return result;
}

/* gets tokenized list from file */
macroval api_include(context* s, node* node)
{
    FILE* file;
    macroval arg, result;
    count_args(node, 1);
    arg = expr(s, node->next);

    if (arg.type != t_string)
        error(node, "argument must be a string");

    if ((file = fopen(arg.v_str.arr, "r")) == 0)
        error(node, "source file not found");

    result.type = t_node;
    tokenize(result.v_node, file);

    return result;
}

/* gets string from file */
macroval api_embed(context* s, node* node)
{
    long size;
    FILE* file;
    macroval arg, result;
    count_args(node, 1);
    arg = expr(s, node->next);

    if (arg.type != t_string)
        error(node, "argument must be a string");

    if ((file = fopen(arg.v_str.arr, "rb")) == 0)
        error(node, "source file not found");

    result.type = t_string;
    fseek(file, 0, SEEK_END);
    size = ftell(file);
    fseek(file, 0, SEEK_SET);
    result.v_str.arr = malloc(size);
    result.v_str.cap = size;
    result.v_str.len = size;
    fread(result.v_str.arr, 1, size, file);
    fclose(file);

    return result;
}

macroval api_gensym(context* s, node* node)
{
    macroval str;
    string var = node->next->str;
    if (!map_get_macroval(&s->mstack->gensym, var.arr)) {
        str.type = t_string;
        str_init(&str.v_str);
        fmt(&str.v_str, "__GENSYM%i", s->symcount);
        map_set_macroval(&s->mstack->gensym, var.arr, str);
        s->symcount++;
    }

    return *map_get_macroval(&s->mstack->gensym, var.arr);
}

macroval api_if(context* s, node* node)
{
    macroval arg1, result;
    count_args(node, 3);
    arg1 = expr(s, node->next);

    if (arg1.type == t_bool && arg1.v_bool)
        return expr(s, node->next->next);
    else
        return expr(s, node->next->next->next);
}

macroval api_while(context* s, node* node)
{
    macroval arg1, result;
    count_args(node, 2);
    result.type = t_nil;
    arg1 = expr(s, node->next);

    while (arg1.type == t_bool && arg1.v_bool) {
        arg1 = expr(s, node->next);
        result = expr(s, node->next->next);
    }

    return result;
}

/* create local var if not exist */

macroval api_set(context* s, node* node)
{
    string var;
    macroval arg;
    count_args(node, 2);
    var = node->next->str;
    arg = expr(s, node->next->next);
    map_set_macroval(&s->mstack->local, var.arr, arg);
    return arg;
}

/* set value in global storage by string hash */
macroval api_setglob(context* s, node* node)
{
    macroval arg1, arg2;
    count_args(node, 2);
    arg1 = expr(s, node->next);
    arg2 = expr(s, node->next->next);

    if (arg1.type != t_string)
        error(node, "first argument must be a string");

    map_set_macroval(&s->global, arg1.v_str.arr, arg2);
    return arg2;
}

/* get value in global storage by string hash */
macroval api_getglob(context* s, node* node)
{
    macroval* var;
    macroval arg1, arg2, result;
    count_args(node, 2);
    arg1 = expr(s, node->next);
    arg2 = expr(s, node->next->next);

    if (arg1.type != t_string)
        error(node, "first argument must be a string");

    var = map_get_macroval(&s->global, arg1.v_str.arr);

    if (var)
        result = *var;
    else
        result.type = t_nil;

    return result;
}

macroval api_error(context* s, node* node)
{
    macroval arg1, arg2, result;
    count_args(node, 2);
    arg1 = expr(s, node->next);
    arg2 = expr(s, node->next->next);

    if (arg1.type != t_node || arg2.type != t_string)
        error(node, "arguments must be node and string");

    error(arg1.v_node, arg2.v_str.arr);
    return result;
}

macroval api_warn(context* s, node* node)
{
    macroval arg1, arg2, result;
    count_args(node, 2);
    arg1 = expr(s, node->next);
    arg2 = expr(s, node->next->next);

    if (arg1.type != t_node || arg2.type != t_string)
        error(node, "arguments must be node and string");

    warn(arg1.v_node, arg2.v_str.arr);
    result.type = t_nil;
    return result;
}

macroval api_add(context* s, node* node)
{
    macroval arg1, arg2, result;
    count_args(node, 2);
    arg1 = expr(s, node->next);
    arg2 = expr(s, node->next->next);

    if (arg1.type != t_int || arg2.type != t_int)
        error(node, "arguments must be integers");

    result.type = t_int;
    result.v_int = arg1.v_int + arg2.v_int;
    return result;
}

macroval api_subtract(context* s, node* node)
{
    macroval arg1, arg2, result;
    count_args(node, 2);
    arg1 = expr(s, node->next);
    arg2 = expr(s, node->next->next);

    if (arg1.type != t_int || arg2.type != t_int)
        error(node, "arguments must be integers");

    result.type = t_int;
    result.v_int = arg1.v_int - arg2.v_int;
    return result;
}

macroval api_multiply(context* s, node* node)
{
    macroval arg1, arg2, result;
    count_args(node, 2);
    arg1 = expr(s, node->next);
    arg2 = expr(s, node->next->next);

    if (arg1.type != t_int || arg2.type != t_int)
        error(node, "arguments must be integers");

    result.type = t_int;
    result.v_int = arg1.v_int * arg2.v_int;
    return result;
}

macroval api_divide(context* s, node* node)
{
    macroval arg1, arg2, result;
    count_args(node, 2);
    arg1 = expr(s, node->next);
    arg2 = expr(s, node->next->next);

    if (arg1.type != t_int || arg2.type != t_int)
        error(node, "arguments must be integers");

    result.type = t_int;
    result.v_int = arg1.v_int / arg2.v_int;
    return result;
}

macroval api_modulo(context* s, node* node)
{
    macroval arg1, arg2, result;
    count_args(node, 2);
    arg1 = expr(s, node->next);
    arg2 = expr(s, node->next->next);

    if (arg1.type != t_int || arg2.type != t_int)
        error(node, "arguments must be integers");

    result.type = t_int;
    result.v_int = arg1.v_int % arg2.v_int;
    return result;
}

macroval api_equal(context* s, node* node)
{
    macroval arg1, arg2, result;
    count_args(node, 2);
    arg1 = expr(s, node->next);
    arg2 = expr(s, node->next->next);
    result.type = t_bool;

    if (arg1.type != arg2.type) {
        result.v_bool = false;
        return result;
    }

    switch (arg1.type) {
        case t_string:
            result.v_bool = strcmp(arg1.v_str.arr, arg2.v_str.arr) == 0;
            break;
        case t_bool:
            result.v_bool = arg1.v_bool == arg2.v_bool;
            break;
        case t_int:
            result.v_bool = arg1.v_int == arg2.v_int;
            break;
        case t_nil:
            result.v_bool = true;
            break;
        case t_node:
            result.v_bool = false;
            break;
        default:
            error(node, "you found a compiler bug!");
            break;
    }

    return result;
}

macroval api_more(context* s, node* node)
{
    macroval arg1, arg2, result;
    count_args(node, 2);
    arg1 = expr(s, node->next);
    arg2 = expr(s, node->next->next);

    if (arg1.type != t_int || arg2.type != t_int)
        error(node, "arguments must be integers");

    result.type = t_bool;
    result.v_bool = arg1.v_int > arg2.v_int;
    return result;
}

macroval api_less(context* s, node* node)
{
    macroval arg1, arg2, result;
    count_args(node, 2);
    arg1 = expr(s, node->next);
    arg2 = expr(s, node->next->next);

    if (arg1.type != t_int || arg2.type != t_int)
        error(node, "arguments must be integers");

    result.type = t_bool;
    result.v_bool = arg1.v_int < arg2.v_int;
    return result;
}

macroval api_and(context* s, node* node)
{
    macroval arg1, arg2, result;
    count_args(node, 2);
    result.type = t_bool;
    arg1 = expr(s, node->next);

    if (arg1.type != t_bool)
        error(node, "arguments must be booleans");

    if (!arg1.v_bool) {
        result.v_bool = false;
        return result;
    }

    arg2 = expr(s, node->next->next);

    if (arg2.type != t_bool)
        error(node, "arguments must be booleans");

    result.v_bool = arg1.v_bool && arg2.v_bool;
    return result;
}

macroval api_or(context* s, node* node)
{
    macroval arg1, arg2, result;
    count_args(node, 2);
    result.type = t_bool;
    arg1 = expr(s, node->next);

    if (arg1.type != t_bool)
        error(node, "arguments must be booleans");

    if (arg1.v_bool) {
        result.v_bool = true;
        return result;
    }

    arg2 = expr(s, node->next->next);

    if (arg2.type != t_bool)
        error(node, "arguments must be booleans");

    result.v_bool = arg1.v_bool || arg2.v_bool;
    return result;
}

macroval api_not(context* s, node* node)
{
    macroval arg, result;
    count_args(node, 1);
    arg = expr(s, node->next);

    if (arg.type != t_bool)
        error(node, "argument must be a boolean");

    result.type = t_bool;
    result.v_bool = !arg.v_bool;
    return result;
}

/* TODO implicit cast of int to string */

macroval api_concat(context* s, node* node)
{
    macroval arg1, arg2, result;
    count_args(node, 2);
    arg1 = expr(s, node->next);
    arg2 = expr(s, node->next->next);

    if (arg1.type != t_string || arg2.type != t_string)
        error(node, "arguments must be strings");

    result.type = t_string;
    str_init(&result.v_str);
    fmt(&result.v_str, "%s%s", arg1.v_str, arg2.v_str);
    return result;
}

/* gets a character at an index in a given string */

macroval api_index(context* s, node* node)
{
    macroval arg1, arg2, result;
    count_args(node, 2);
    result.type = t_string;
    str_init(&result.v_str);
    arg1 = expr(s, node->next);
    arg2 = expr(s, node->next->next);

    if (arg1.type != t_int || arg2.type != t_string)
        error(node, "arguments must be an integer and a string");

    if (arg1.v_int < arg2.v_str.len)
        str_append(&result.v_str, arg2.v_str.arr[arg1.v_int]);
    else
        result.type = t_nil;

    return result;
}

macroval api_progn(context* s, node* node)
{
    macroval result;

    while (node->next) {
        node = node->next;
        result = expr(s, node);
    }

    return result;
}

/* always makes a copy of the node (api_copy) */
macroval api_quote(context* s, node* node)
{
}

macroval api_unquote(context* s, node* node)
{
}

macroval api_getnext(context* s, node* node)
{
    macroval arg, result;
    count_args(node, 1);
    arg = expr(s, node->next);

    if (arg.type != t_node)
        error(node, "argument must be of type node");

    if (arg.v_node->next) {
        result.type = t_node;
        result.v_node = arg.v_node->next;
    } else {
        result.type = t_nil;
    }

    return result;
}

macroval api_setnext(context* s, node* node)
{
    macroval arg1, arg2;
    count_args(node, 2);
    arg1 = expr(s, node->next);
    arg2 = expr(s, node->next->next);

    if (arg1.type != t_node || arg2.type != t_node && arg2.type != t_nil)
        error(node, "arguments must be of type node or nil");

    if (arg2.type == t_node)
        arg1.v_node->next = arg2.v_node;
    else
        arg1.v_node->next = NULL;

    return arg2;
}

macroval api_getchild(context* s, node* node)
{
    macroval arg, result;
    count_args(node, 1);
    arg = expr(s, node->next);

    if (arg.type != t_node)
        error(node, "argument must be of type node");

    if (arg.v_node->child) {
        result.type = t_node;
        result.v_node = arg.v_node->child;
    } else {
        result.type = t_nil;
    }

    return result;
}

macroval api_setchild(context* s, node* node)
{
    macroval arg1, arg2;
    count_args(node, 2);
    arg1 = expr(s, node->next);
    arg2 = expr(s, node->next->next);

    if (arg1.type != t_node || arg2.type != t_node && arg2.type != t_nil)
        error(node, "arguments must be of type node or nil");

    if (arg2.type == t_node)
        arg1.v_node->child = arg2.v_node;
    else
        arg1.v_node->child = NULL;

    return arg2;
}

macroval api_get_string(context* s, node* node)
{
    macroval arg, result;
    count_args(node, 1);
    arg = expr(s, node->next);

    if (arg.type != t_node)
        error(node, "argument must be of type node");

    result.type = t_string;
    str_dup(&result.v_str, &arg.v_str);
    return result;
}

macroval api_set_string(context* s, node* node)
{
    macroval arg1, arg2;
    count_args(node, 2);
    arg1 = expr(s, node->next);
    arg2 = expr(s, node->next->next);

    if (arg1.type != t_node || arg2.type != t_string)
        error(node, "arguments must be of type node and string");

    str_dup(&arg1.v_node->str, &arg2.v_str);
    return arg2;
}

macroval api_set_type(context* s, node* node)
{
    macroval arg1, arg2;
    count_args(node, 2);
    arg1 = expr(s, node->next);
    arg2 = expr(s, node->next->next);

    if (arg1.type != t_node || arg2.type != t_node && arg2.type != t_nil)
        error(node, "arguments must be of type node or nil");

    if (arg2.type == t_node)
        parse_type(arg1.v_node->type, arg2.v_node);
    else
        arg1.v_node->type = NULL;

    return arg2;
}

macroval api_replace(context* s, node* node)
{
    struct node* tmp;
    macroval arg1, arg2;
    count_args(node, 2);
    arg1 = expr(s, node->next);
    arg2 = expr(s, node->next->next);

    if (arg1.type != t_node || arg2.type != t_node)
        error(node, "arguments must be of type node");

    tmp = arg1.v_node->next;
    *arg1.v_node = *arg2.v_node;
    arg1.v_node->next = tmp;
    return arg1;
}

macroval api_getlex(context* s, node* node)
{
    macroval arg, result;
    count_args(node, 1);
    arg = expr(s, node->next);

    if (arg.type != t_node)
        error(node, "argument must be of type node");

    switch (arg.v_node->lex) {
        case strliteral:
            str_plain(&result.v_str, "strliteral");
            break;
        case numliteral:
            str_plain(&result.v_str, "numliteral");
            break;
        case punctuation:
            str_plain(&result.v_str, "punctuation");
            break;
        case identifier:
            str_plain(&result.v_str, "identifier");
            break;
        case operator:
            str_plain(&result.v_str, "operator");
            break;
        case keyword:
            str_plain(&result.v_str, "keyword");
            break;
        default:
            error(node, "you found a compiler bug!");
            break;
    }

    result.type = t_string;
    return result;
}

macroval api_getcolumn(context* s, node* node)
{
    macroval arg, result;
    count_args(node, 1);
    arg = expr(s, node->next);

    if (arg.type != t_node)
        error(node, "argument must be of type node");

    result.type = t_int;
    result.v_int = arg.v_node->column;
    return result;
}

macroval api_getline(context* s, node* node)
{
    macroval arg, result;
    count_args(node, 1);
    arg = expr(s, node->next);

    if (arg.type != t_node)
        error(node, "argument must be of type node");

    result.type = t_int;
    result.v_int = arg.v_node->line;
    return result;
}

macroval api_tostring(context* s, node* node)
{
    macroval arg, result;
    count_args(node, 1);
    arg = expr(s, node->next);

    if (arg.type != t_int)
        error(node, "argument must be an integer");

    result.type = t_string;
    str_init(&result.v_str);
    fmt(&result.v_str, "%i", arg.v_int);
    return result;
}

/* get type of macro var */

macroval api_type(context* s, node* node)
{
    macroval arg, result;
    count_args(node, 1);
    arg = expr(s, node->next);

    switch (arg.type) {
        case t_bool:
            str_plain(&result.v_str, "bool");
            break;
        case t_string:
            str_plain(&result.v_str, "string");
            break;
        case t_int:
            str_plain(&result.v_str, "int");
            break;
        case t_node:
            str_plain(&result.v_str, "node");
            break;
        case t_nil:
            str_plain(&result.v_str, "nil");
            break;
        default:
            error(node, "you found a compiler bug!");
            break;
    }

    result.type = t_string;
    return result;
}

/* node deep copy; (copy nil) creates empty node */
macroval api_copy(context* s, node* node)
{
}

static macroval get_value(context* s, node* node)
{
    macroval val;
    switch (node->lex) {
        case strliteral:
            val.type = t_string;
            val.v_str = node->str;
            break;
        case numliteral:
            val.type = t_int;
            val.v_int = atoi(node->str.arr);
            break;
        case identifier:
            if (strcmp(node->str.arr, "true")) {
                val.type = t_bool;
                val.v_bool = true;
            } else if (strcmp(node->str.arr, "false")) {
                val.type = t_bool;
                val.v_bool = false;
            } else if (strcmp(node->str.arr, "nil")) {
                val.type = t_nil;
            } else {
                macroval* var = map_get_macroval(&s->mstack->local, node->str.arr);
                if (var)
                    val = *var;
                else
                    val.type = t_nil;
            }
            break;
        default:
            error(node, "invalid syntax for macro variable name");
            break;
    }

    return val;
}

void parser_init(context* s)
{
    map_set_macro_fn(&s->mcmap, "typeof",   api_typeof);
    map_set_macro_fn(&s->mcmap, "sizeof",   api_sizeof);
    map_set_macro_fn(&s->mcmap, "include",  api_include);
    map_set_macro_fn(&s->mcmap, "embed",    api_embed);
    map_set_macro_fn(&s->mcmap, "gensym",   api_gensym);
    map_set_macro_fn(&s->mcmap, "if",       api_if);
    map_set_macro_fn(&s->mcmap, "while",    api_while);
    map_set_macro_fn(&s->mcmap, "set",      api_set);
    map_set_macro_fn(&s->mcmap, "setglob",  api_setglob);
    map_set_macro_fn(&s->mcmap, "getglob",  api_getglob);
    map_set_macro_fn(&s->mcmap, "error",    api_error);
    map_set_macro_fn(&s->mcmap, "warn",     api_warn);
    map_set_macro_fn(&s->mcmap, "+",        api_add);
    map_set_macro_fn(&s->mcmap, "-",        api_subtract);
    map_set_macro_fn(&s->mcmap, "*",        api_multiply);
    map_set_macro_fn(&s->mcmap, "/",        api_divide);
    map_set_macro_fn(&s->mcmap, "%",        api_modulo);
    map_set_macro_fn(&s->mcmap, "=",        api_equal);
    map_set_macro_fn(&s->mcmap, ">",        api_more);
    map_set_macro_fn(&s->mcmap, "<",        api_less);
    map_set_macro_fn(&s->mcmap, "and",      api_and);
    map_set_macro_fn(&s->mcmap, "or",       api_or);
    map_set_macro_fn(&s->mcmap, "not",      api_not);
    map_set_macro_fn(&s->mcmap, "concat",   api_concat);
    map_set_macro_fn(&s->mcmap, "index",    api_index);
    map_set_macro_fn(&s->mcmap, "progn",    api_progn);
    map_set_macro_fn(&s->mcmap, "quote",    api_quote);
    map_set_macro_fn(&s->mcmap, "unquote",  api_unquote);
    map_set_macro_fn(&s->mcmap, "getnext",  api_getnext);
    map_set_macro_fn(&s->mcmap, "setnext",  api_setnext);
    map_set_macro_fn(&s->mcmap, "getchild", api_getchild);
    map_set_macro_fn(&s->mcmap, "setchild", api_setchild);
    map_set_macro_fn(&s->mcmap, "getstr",   api_get_string);
    map_set_macro_fn(&s->mcmap, "setstr",   api_set_string);
    map_set_macro_fn(&s->mcmap, "settype",  api_set_type);
    map_set_macro_fn(&s->mcmap, "replace",  api_replace);
    map_set_macro_fn(&s->mcmap, "getlex",   api_getlex);
    map_set_macro_fn(&s->mcmap, "getcol",   api_getcolumn);
    map_set_macro_fn(&s->mcmap, "getline",  api_getline);
    map_set_macro_fn(&s->mcmap, "tostr",    api_tostring);
    map_set_macro_fn(&s->mcmap, "type",     api_type);
    map_set_macro_fn(&s->mcmap, "copy",     api_copy);
}

macroval expr(context* s, node* node)
{
    macro_fn kw;

    if (node->child)
        node = node->child;
    else
        return get_value(s, node);

    if (map_get_node(&s->func_macros, node->str.arr))
        return macrocall(s, node->str.arr, node->next, false);

    kw = map_get_macro_fn(&s->mcmap, node->str.arr);

    if (kw)
        return (*kw)(s, node);
    else
        error(node, "unknown macro command");
}

void state_init(context* s, node* root)
{
    macroval rootval;
    rootval.v_node = root;
    rootval.type = t_node;

    map_init(&s->func_macros, 5000);
    map_init(&s->comp_macros, 5000);
    map_init(&s->global,      2000);
    map_init(&s->types,       2000);
    map_init(&s->labels,      5000);
    map_init(&s->mcmap,       1000);
    map_init(&s->kwmap,       1000);

    setarch(s);
    parser_init(s);
    compiler_init(s);

    s->root = root;
    s->symcount = 0;
    s->offset = 0;
    s->mstack = NULL;
    s->vstack = NULL;

    map_set_macroval(&s->global, "root", rootval);
}

void desugar(node* node, char* str)
{
    struct node* new = malloc(sizeof(node));
    new->child = NULL;
    new->next = node->next;
    new->next->next = NULL;
    str_plain(&new->str, str);
    node->child = new;
    node->next = node->next->next;
}

/* lisp bracket parsing & syntax desugaring */
node* parse(node* node)
{
    while (node->next) {
        struct node* old = node;
        node = node->next;

        if (strcmp(node->str.arr, "(") == 0) {
            node->child = node->next;
            node->next = parse(node);
        }

        if (strcmp(node->str.arr, ")") == 0) {
            old->next = NULL;
            return node->next;
        }

        if (strcmp(node->str.arr, "@") == 0)
            desugar(node, "gensym");

        if (strcmp(node->str.arr, "`") == 0)
            desugar(node, "quote");

        if (strcmp(node->str.arr, ",") == 0)
            desugar(node, "unquote");
    }
}

/* macro and macrofn differ only in namespace */

macroval macrocall(context* s, char* macro, node* args, bool expand)
{
    macroval result, arg;
    struct node* node;
    struct node* body;
    struct node* params;
    macro_stack* tmp;

    macro_stack* stack = malloc(sizeof(macro_stack));
    map_init(&stack->gensym, 100);
    map_init(&stack->local, 100);
    stack->prev = s->mstack;
    s->mstack = stack;

    node = map_get_node(&s->comp_macros, macro);
    body = node->next;
    params = node->child;

    while (params && args) {
        if (expand) {
            arg.type = t_node;
            arg.v_node = args;
        } else {
            arg = expr(s, args);
        }

        map_set_macroval(&s->mstack->local, params->str.arr, arg);

        args = args->next;
        params = params->next;
    }

    result = expr(s, body);

    if (expand && result.type != t_node)
        error(node, "macro expansion must return a value of type node");

    map_destroy(&stack->gensym);
    map_destroy(&stack->local);
    tmp = s->mstack;
    s->mstack = s->mstack->prev;
    free(tmp);

    return result;
}
