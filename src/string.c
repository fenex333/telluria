#include "common.h"

void str_init(string* str)
{
    str->arr = malloc(DEFAULT_STR_CAP);
    str->arr[0] = '\0';
    str->cap = DEFAULT_STR_CAP;
    str->len = 1;
}

void str_destroy(string* str)
{
    free(str->arr);
    str->cap = 0;
    str->len = 0;
}

void str_append(string* str, char c)
{
    if (str->len >= str->cap) {
        char* new = malloc(str->cap * 2);
        memcpy(new, str->arr, str->cap);
        free(str->arr);
        str->arr = new;
        str->cap *= 2;
    }

    str->len++;
    str->arr[str->len-2] = c;
    str->arr[str->len-1] = '\0';
}

void str_dup(string* new, string* old)
{
    new->cap = old->cap;
    new->len = old->len;
    new->arr = malloc(new->cap);
    memcpy(new->arr, old->arr, old->len);
}

void str_plain(string* str, char* plain)
{
    int len = strlen(plain) + 1;
    str->arr = malloc(len);
    str->cap = len;
    str->len = len;
    memcpy(str, plain, len);
}

/* only %s and %i are supported as specifiers */
/* appends to a string instead of overwriting */
/* appends \n to the end of the string */

void fmt(string* str, const char* fmt, ...)
{
    string s;
    int n, i, j;
    va_list args;
    va_start(args, fmt);

    for (i = 0; i < str->len; i++) {
        if (fmt[i] != '%')
            str_append(str, fmt[i]);
        else {
            switch (fmt[++i]) {
                case 's':
                    s = va_arg(args, string);
                    for (j = 0; j < s.len-1; j++)
                        str_append(str, s.arr[j]);
                    break;

                case 'i':
                    str_init(&s);
                    n = va_arg(args, int);
                    for (j = 0; n / 10 > 0; n /= 10, j++)
                        str_append(&s, n % 10 + '0');
                    for (j > 0; j--;)
                        str_append(str, s.arr[j]);
                    str_destroy(&s);
                    break;

                case '%':
                    str_append(str, fmt[i]);
                    break;

                default:
                    fputs("invalid fmt specifier", stderr);
                    exit(1);
            }
        }
    }

    va_end(args);
    str_append(str, '\n'); /* TODO may not be good in all situations */
}
