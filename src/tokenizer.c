#include "common.h"

void add_token(lexstate* s)
{
    if (s->lex == none) {
        return;
    }

    s->node->child = NULL;
    s->node->lex = s->lex;
    s->node->line = s->line;
    s->node->column = s->column;
    s->lex = none;

    str_dup(&s->node->str, &s->str);
    str_destroy(&s->str);
    str_init(&s->str);

    s->node->next = malloc(sizeof(node));
    s->node = s->node->next;
}

void tok_punct(lexstate* s)
{
    if (s->lex == strliteral) {
        str_append(&s->str, s->c);
    } else {
        add_token(s);
        str_append(&s->str, s->c);
        s->lex = punctuation;
        add_token(s);
    }
}

void tok_str(lexstate* s)
{
    if (s->lex == strliteral) {
        str_append(&s->str, s->c);
        if (s->prev != '\\' && s->c == s->quote)
            add_token(s);
    } else {
        add_token(s);
        str_append(&s->str, s->c);
        s->lex = strliteral;
        s->quote = s->c;
    }
}

void tok_num(lexstate* s)
{
    if (s->lex == strliteral || s->lex == numliteral ||
        s->lex == identifier || s->lex == keyword) {
        str_append(&s->str, s->c);
    } else {
        add_token(s);
        str_append(&s->str, s->c);
        s->lex = numliteral;
    }
}

void tok_id(lexstate* s)
{
    if (s->lex == strliteral || s->lex == numliteral ||
        s->lex == identifier || s->lex == keyword) {
        str_append(&s->str, s->c);
    } else {
        add_token(s);
        str_append(&s->str, s->c);
        s->lex = identifier;
    }
}

void tok_keyword(lexstate* s)
{
    tok_id(s);
    if (s->lex != strliteral)
        s->lex = keyword;
}

void tok_oper(lexstate* s)
{
    if (s->lex == numliteral && s->c == '.') {
        str_append(&s->str, s->c);
    } else if (s->lex == strliteral || s->lex == operator) {
        str_append(&s->str, s->c);
    } else {
        add_token(s);
        str_append(&s->str, s->c);
        s->lex = operator;
    }
}

void tok_space(lexstate* s)
{
    if (s->lex == strliteral) {
        str_append(&s->str, s->c);
    } else {
        add_token(s);
    }
}

/* don't allow actual newlines inside stings,
 * as that would break commenting */

void tok_newline(lexstate* s)
{
    add_token(s);
    s->column = 1;
    s->line++;
}

void tok_illegal(lexstate* s)
{
    fprintf(stderr, "%i,%i illegal character\n", s->line, s->column);
    fclose(s->file);
    exit(1);
}

void add_fn_array1(fnarr array)
{
    int i;
    for (i = 0; i <= 255; i++) {
        /* numbers */
        if (i >= 48 && i <= 57)
            array[i] = &tok_num;

        /* upper-case letters */
        else if (i >= 65 && i <= 90)
            array[i] = &tok_id;

        /* lower-case letters */
        else if (i >= 97 && i <= 122)
            array[i] = &tok_id;

        /* operators *+-/|\=:.!?$~^%@<>& */
        else if (i >= 32 && i <= 126)
            array[i] = &tok_oper;

        else if (i > 127)
            array[i] = &tok_illegal;

        else
            array[i] = &tok_illegal;
    }
}

void add_fn_array2(fnarr array)
{
    array['_']  = &tok_id;
    array['#']  = &tok_keyword;
    array['"']  = &tok_str;
    array['\''] = &tok_str;
    array[' ']  = &tok_space;
    array['\t'] = &tok_space;
    array['\r'] = &tok_space;
    array['(']  = &tok_punct;
    array[')']  = &tok_punct;
    array['[']  = &tok_punct;
    array[']']  = &tok_punct;
    array['{']  = &tok_punct;
    array['}']  = &tok_punct;
    array[',']  = &tok_punct;
    array[';']  = &tok_punct;
    array['`']  = &tok_punct;
    array['\n'] = &tok_newline;
}

void tokenize(node* node, FILE* file)
{
    fnarr array;
    lexstate s;

    s.node = node;
    s.file = file;
    s.column = 1;
    s.line = 1;
    s.lex = none;
    s.prev = ' ';
    str_init(&s.str);

    add_fn_array1(array);
    add_fn_array2(array);

    while ((s.c = fgetc(file)) != EOF) {
        (*array[s.c])(&s);
        s.prev = s.c;
        s.column++;
    }

    fclose(file);
}
