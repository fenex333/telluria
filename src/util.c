#include "common.h"
#include "usage.h"

void setarch(context* s)
{
    char* os_str;
    char* arch_str;
    macroval os_var;
    macroval arch_var;

    os_var.type = t_string;
    arch_var.type = t_string;

    os_str = getenv("TLL_OS");
    arch_str = getenv("TLL_ARCH");

    str_plain(&os_var.v_str, os_str);
    str_plain(&arch_var.v_str, arch_str);

    map_set_macroval(&s->global, "os", os_var);
    map_set_macroval(&s->global, "arch", arch_var);

    if (strcmp(arch_str, "arm64")   == 0) {s->arch = arm64; return;}
    if (strcmp(arch_str, "x86_64")  == 0) {s->arch = x86_64; return;}
    if (strcmp(arch_str, "riscv64") == 0) {s->arch = riscv64; return;}

    fputs("unknown CPU architecture provided\n", stderr);
    exit(1);
}

int parse_flags(context* s, int argc, char** argv)
{
    int i;
    int out = 0;

    for (i = 2; i < argc; i++) {
        if (strncmp(argv[i], "-m", 2) == 0) {
            int c;
            macroval val;
            char* expr = argv[i] + 2;
            val.type = t_string;

            for (c = 0; expr[c] != '\0'; c++) {
                if (c != 0 && expr[c] == '='
                      && expr[c-1] != '\\'
                      && expr[c+1] != '\0')
                {
                    expr[c] = '\0';
                    str_plain(&val.v_str, expr + c + 1);
                    map_set_macroval(&s->global, expr, val);
                    goto label;
                }
            }

            fprintf(stderr, "invalid expression for macrovar flag: %s\n", expr);
            exit(1);

label:
            continue;
        }

        if (strncmp(argv[i], "-i", 2) == 0) {
            FILE* file;
            node* end;
            node* begin = malloc(sizeof(node));
            char* fname = argv[i] + 2;

            if ((file = fopen(fname, "r")) == 0) {
                fprintf(stderr, "source file %s not found\n", fname);
                exit(1);
            }

            tokenize(begin, file);
            end = begin;

            while (end->next)
                end = end->next;

            end->next = s->root;
            s->root = begin;

            continue;
        }

        if (strcmp(argv[i], "-o") == 0) {
            out = i + 1;

            if (out == argc) {
                fprintf(stderr, "no output file specified\n");
                exit(1);
            }

            continue;
        }

        if (strcmp(argv[i], "-debug") == 0) {
            puts("-debug not implemented yet");
            /* TODO */
            continue;
        }

        if (strcmp(argv[i], "-version") == 0) {
            puts("0.0.1");
            exit(0);
        }

        if (strcmp(argv[i], "-help") == 0) {
            puts(help);
            exit(0);
        }

        fprintf(stderr, "unrecognized command: %s\n", argv[i]);
        fprintf(stderr, "run %s -help to learn more", argv[0]);
        exit(1);
    }

    return out;
}

void error(node* tok, char* msg)
{
    fprintf(stderr, "%i,%i %s\n", tok->line, tok->column, msg);
    exit(1);
}

void warn(node* tok, char* msg)
{
    printf("%i,%i %s\n", tok->line, tok->column, msg);
}

void count_args(node* kw, int n)
{
    int i = 0;
    node* arg = kw;

    while (arg) {
        arg = arg->next;
        i++;
    }

    if (i != n)
        error(kw, "wrong number of arguments given");
}

void compare_types(node* node)
{
}

void parse_type(type* type, node* node)
{
}

void get_var(var_info* var, node* node)
{
    var_stack* stack = s->vstack;

    while (stack->prev) {
        var_info* tmp = map_get_var_info(stack, node->str.arr);
        stack = stack->prev;

        if (tmp) {
            *var = *tmp;
            return;
        }
    }

    error(node, "variable with this name is not found");
}
