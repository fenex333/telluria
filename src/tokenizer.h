#ifndef TOKENIZER_H
#define TOKENIZER_H

#include "common.h"

/* lex a stream of chars into tokens with consideration for string literals
 * any number of spaces/tabs/newlines are allowed between tokens
 * line & column info is added */

enum lex {
    keyword,
    strliteral,
    numliteral,
    punctuation,
    identifier,
    operator,
    none
};

struct lexstate {
    node* node;
    int column;
    int line;
    string str;
    int lex;
    char c;
    char prev;
    FILE* file;
    char quote;
    bool dot;
};

typedef void (*fnarr[256])(lexstate*);

void tokenize(node* node, FILE* file);

#endif
