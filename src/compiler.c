#include "common.h"

/* TODO after compilation, verify whether
 * each goto corresponds to an existing label */

string keyword_macrofn(context* s, node* node)
{
    string result; /*
    if (arg->lex != identifier || arg->lex != operator)
        error(arg, "invalid macro name"); */
    return result;
}

string keyword_macro(context* s, node* node)
{
    string result; /*
    if (arg->lex != identifier || arg->lex != operator)
        error(arg, "invalid macro name"); */
    return result;
}

string keyword_unwind(context* s, node* node)
{
    string result;
    count_args(node, 2);
    return result;
}

string keyword_scope(context* s, node* node)
{
    var_stack* tmp;
    var_stack* stack;
    string str, result;
    str_init(&result);

    stack = malloc(sizeof(stack));
    stack->offset = 0;
    stack->prev = s->vstack;
    map_init(&stack->vars, 64);
    s->vstack = stack;

    while (node->next) {
        node = node->next;
        str = compile(s, node);
        fmt(&result, "%s", str);
    }

    switch (s->arch) {
        case arm64:
            break;
        case x86_64:
            fmt(&result, "add esp, %i", s->vstack->offset);
            break;
        case riscv64:
            break;
    }

    s->offset -= s->vstack->offset;
    map_destroy(&s->vstack->vars);
    tmp = s->vstack;
    s->vstack = s->vstack->prev;
    free(tmp);

    return result;
}

string keyword_var(context* s, node* node)
{
    type* type;
    var_info var;
    string name;
    string result;
    str_init(&name);
    str_init(&result);
    count_args(node, 2);

    if (node->next->lex != identifier)
        error(node->next, "invalid variable name");

    str_dup(&name, &node->next->str);
    parse_type(type, node->next->next);

    if (map_get_var_info(&s->vstack->vars, name.arr))
        error(node, "variable with this name is already defined in this scope");

    var.type = type;
    var.def = node->next->next;

    if (s->vstack->prev) {
        var.offset = s->offset;
        s->vstack->offset += type->size;
        s->offset += type->size;

        switch (s->arch) {
            case arm64:
                break;
            case x86_64:
                fmt(&result, "sub esp, %i", type->size);
                break;
            case riscv64:
                break;
        }
    } else { /* global scope */
        var.offset = 0;
        fmt(&result, "%s resb %i", name, type->size);
    }

    map_set_var_info(&s->vstack->vars, name.arr, var);

    return result;
}

string keyword_deref(context* s, node* node)
{
    string result;
    count_args(node, 1);
    return result;
}

string keyword_addrof(context* s, node* node)
{
    string result;
    var_info* var;
    str_init(&result);
    count_args(node, 1);

    if (node->next->lex != identifier)
        error(arg, "invalid variable name");

    get_var(var, node->next);

    /* TODO */

    switch (s->arch) {
        case arm64:
            break;
        case x86_64:
            fmt(&result, "mov eax, ebp");
            fmt(&result, "add eax, %i", var->offset);
            fmt(&result, "push eax");
            break;
        case riscv64:
            break;
    }

    return result;
}

string keyword_asm(context* s, node* node)
{
    struct node* arg = node->next;
    count_args(node, 1);

    if (arg->child || arg->lex != strliteral) {
        error(node, "argument to #asm must be a string literal");
    }

    return arg->str;
}

string keyword_label(context* s, node* node)
{
    struct node* label;
    string result;
    count_args(node, 1);
    label = node->next;
    fmt(&result, "%s:", label->str);

    /* if (arg->lex != identifier || arg->lex != operator)
        error(arg, "invalid label name"); */
    return result;
}

string keyword_goto(context* s, node* node)
{
    struct node* label;
    string result;
    str_init(&result);
    count_args(node, 1);
    label = node->next;

    if (label->child || label->lex != identifier)
        error(node, "argument to goto must be a label name");

    switch (s->arch) {
        case arm64:
            fmt(&result, "b %s", label->str);
            break;
        case x86_64:
            fmt(&result, "jmp %s", label->str);
            break;
        case riscv64:
            fmt(&result, "j %s", label->str);
            break;
    }

    return result;
}

/* jump if equal to zero */
string keyword_cond(context* s, node* node)
{
    string cond;
    struct node* label;
    string result;
    str_init(&result);
    count_args(node, 2);
    cond = compile(s, node->next);
    label = node->next->next;

    if (strncmp(node->next->type->str.arr, "#int", 4) != 0)
        error(node, "first argument to cond must be an integer");

    if (label->child || label->lex != identifier)
        error(node, "second argument to cond must be a label name");

    fmt(&result, "%s", cond);

    switch (s->arch) {
        case arm64:
            break;
        case x86_64:
            fmt(&result, "pop eax");
            fmt(&result, "cmp eax, 0");
            fmt(&result, "jz %s", label->str);
            break;
        case riscv64:
            fmt(&result, "lw t0, 0(sp)");
            fmt(&result, "addi sp, sp, 4");
            fmt(&result, "beqz t0, %s", label->str);
            break;
    }

    return result;
}

string keyword_struct(context* s, node* node)
{
    string result;
    while (node->next) {}

    /* if (arg->lex != identifier)
        error(arg, "invalid scruct name"); */
    return result;
}

string keyword_cast(context* s, node* node)
{
    string result;
    count_args(node, 2);
    return result;
}

string keyword_field(context* s, node* node)
{
    string result;
    count_args(node, 2);
    return result;
}

string keyword_assign(context* s, node* node)
{
    string result;
    count_args(node, 2);
    compare_types(node);
    return result;
}

string keyword_mod(context* s, node* node)
{
    string result;
    count_args(node, 2);
    compare_types(node);
    return result;
}

string keyword_mul(context* s, node* node)
{
    string result;
    count_args(node, 2);
    compare_types(node);
    return result;
}

string keyword_add(context* s, node* node)
{
    string result;
    count_args(node, 2);
    compare_types(node);
    return result;
}

string keyword_neg(context* s, node* node)
{
    string result;
    count_args(node, 1);
    compare_types(node);
    return result;
}

string keyword_sub(context* s, node* node)
{
    string result;
    count_args(node, 2);
    compare_types(node);
    return result;
}
string keyword_div(context* s, node* node)
{
    string result;
    count_args(node, 2);
    compare_types(node);
    return result;
}

string keyword_not(context* s, node* node)
{
    string result;
    count_args(node, 1);
    return result;
}

string keyword_and(context* s, node* node)
{
    string result;
    count_args(node, 2);
    compare_types(node);
    return result;
}

string keyword_xor(context* s, node* node)
{
    string result;
    count_args(node, 2);
    compare_types(node);
    return result;
}

string keyword_or(context* s, node* node)
{
    string result;
    count_args(node, 2);
    compare_types(node);
    return result;
}

string keyword_rshift(context* s, node* node)
{
    string result;
    count_args(node, 2);
    compare_types(node);
    return result;
}

string keyword_lshift(context* s, node* node)
{
    string result;
    count_args(node, 2);
    compare_types(node);
    return result;
}

string keyword_equal(context* s, node* node)
{
    string result;
    count_args(node, 2);
    compare_types(node);
    return result;
}

string keyword_less(context* s, node* node)
{
    string result;
    count_args(node, 2);
    compare_types(node);
    return result;
}

string keyword_more(context* s, node* node)
{
    string result;
    count_args(node, 2);
    compare_types(node);
    return result;
}

string keyword_call(context* s, node* node)
{
    string result;
    while (node->next) {}
    return result;
}

string keyword_return(context* s, node* node)
{
    string result;
    count_args(node, 0);
    return result;
}

static string get_value(context* s, node* node)
{
    string result;
    str_init(&result);

    switch (node->lex) {
        case strliteral:
            break;

        case numliteral:
            break;

        case identifier:
            break;

        default:
            error(node, "wrong token type to be used as a value");
    }

    return result;
}

void compiler_init(context* s)
{
    map_set_keyword(&s->kwmap, "#macrofn", keyword_macrofn);
    map_set_keyword(&s->kwmap, "#macro",   keyword_macro);
    map_set_keyword(&s->kwmap, "#unwind",  keyword_unwind);
    map_set_keyword(&s->kwmap, "#scope",   keyword_scope);
    map_set_keyword(&s->kwmap, "#var",     keyword_var);
    map_set_keyword(&s->kwmap, "#deref",   keyword_deref);
    map_set_keyword(&s->kwmap, "#addrof",  keyword_addrof);
    map_set_keyword(&s->kwmap, "#asm",     keyword_asm);
    map_set_keyword(&s->kwmap, "#label",   keyword_label);
    map_set_keyword(&s->kwmap, "#goto",    keyword_goto);
    map_set_keyword(&s->kwmap, "#cond",    keyword_cond);
    map_set_keyword(&s->kwmap, "#struct",  keyword_struct);
    map_set_keyword(&s->kwmap, "#cast",    keyword_cast);
    map_set_keyword(&s->kwmap, "#field",   keyword_field);
    map_set_keyword(&s->kwmap, "#assign",  keyword_assign);
    map_set_keyword(&s->kwmap, "#mod",     keyword_mod);
    map_set_keyword(&s->kwmap, "#mul",     keyword_mul);
    map_set_keyword(&s->kwmap, "#add",     keyword_add);
    map_set_keyword(&s->kwmap, "#neg",     keyword_neg);
    map_set_keyword(&s->kwmap, "#sub",     keyword_sub);
    map_set_keyword(&s->kwmap, "#div",     keyword_div);
    map_set_keyword(&s->kwmap, "#not",     keyword_not);
    map_set_keyword(&s->kwmap, "#and",     keyword_and);
    map_set_keyword(&s->kwmap, "#xor",     keyword_xor);
    map_set_keyword(&s->kwmap, "#or",      keyword_or);
    map_set_keyword(&s->kwmap, "#rshift",  keyword_rshift);
    map_set_keyword(&s->kwmap, "#lshift",  keyword_lshift);
    map_set_keyword(&s->kwmap, "#equal",   keyword_equal);
    map_set_keyword(&s->kwmap, "#less",    keyword_less);
    map_set_keyword(&s->kwmap, "#more",    keyword_more);
    map_set_keyword(&s->kwmap, "#call",    keyword_call);
    map_set_keyword(&s->kwmap, "#return",  keyword_return);
}

string compile(context* s, node* node)
{
    keyword_fn kw;

    if (node->child)
        node = node->child;
    else
        return get_value(s, node);

    if (map_get_node(&s->comp_macros, node->str.arr))
        node = macrocall(s, node->str.arr, node->next, true).v_node;

    kw = map_get_keyword(&s->kwmap, node->str.arr);

    if (kw)
        return (*kw)(s, node);
    else
        error(node, "unknown keyword");
}

void compile_all(context* s, string* result)
{
    node* node = s->root;
    str_init(result);

    while (node->next) {
        node = node->next;
        fmt(result, "%s", compile(s, node));
    }
}
