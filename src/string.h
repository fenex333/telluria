#ifndef STRING_H
#define STRING_H

#define DEFAULT_STR_CAP 32

struct string {
    char* arr;
    int cap;
    int len;
};

void str_init(string* str);
void str_destroy(string* str);
void str_append(string* str, char c);
void str_dup(string* new, string* old);
void str_plain(string* str, char* plain);
void fmt(string* str, const char* fmt, ...);

#endif
