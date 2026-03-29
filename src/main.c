#include "common.h"

int main(int argc, char** argv)
{
    FILE* infile;
    FILE* outfile;
    string result;
    context s;
    node node;
    int out;

    if (argc < 2) {
        fputs("not enough arguments provided\n", stderr);
        exit(1);
    }

    if ((infile = fopen(argv[1], "r")) == 0) {
        fputs("source file not found\n", stderr);
        exit(1);
    }

    tokenize(&node, infile);
    state_init(&s, &node);
    out = parse_flags(&s, argc, argv);
    compile_all(&s, &result);

    if (out == 0) {
        puts(result.arr);
    } else {
        outfile = fopen(argv[out], "w");
        fputs(result.arr, outfile);
        fclose(outfile);
    }

    return 0;
}
