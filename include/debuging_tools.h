#ifndef DEBUGING_TOOLS_H
#define DEBUGING_TOOLS_H

#include <time.h>

#define PROFILE_BLOCK(label, code_block)                                  \
    do {                                                                  \
        struct timespec _start, _end;                                     \
        clock_gettime(CLOCK_MONOTONIC, &_start);                          \
                                                                          \
        code_block;                                                       \
                                                                          \
        clock_gettime(CLOCK_MONOTONIC, &_end);                            \
        double _elapsed = (_end.tv_sec - _start.tv_sec) +                 \
                          (_end.tv_nsec - _start.tv_nsec) / 1e9;          \
        fprintf(stderr, "[PROFILE] %s: %.6f s\n", label, _elapsed);       \
    } while (0)

#endif // !DEBUGING_TOOL_H
