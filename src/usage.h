const char* help =
"                                                                              \
tll <SOURCE> [OPTIONS]                                                         \
                                                                               \
-m[VAR=STRING]                                                                 \
    sets a global macro variable to a specified string                         \
                                                                               \
-i[FILE]                                                                       \
    prepend a file to source buffer                                            \
                                                                               \
-o [FILE]                                                                      \
    output result to a file instead of STDOUT                                  \
                                                                               \
-debug                                                                         \
    emit DWARF debug info instead of assembly                                  \
                                                                               \
-version                                                                       \
    print compiler version                                                     \
                                                                               \
-help                                                                          \
    print this message                                                         \
                                                                               \
The taget architecture is specified using environment variable TLL_ARCH        \
The taget operating system is specified using environment variable TLL_OS      \
                                                                               \
Supported CPU architectures: arm64, x86_64, riscv64                            \
";
