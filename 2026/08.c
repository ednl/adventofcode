/**
 * Advent of Code 2026
 * Day 8: ?
 * https://adventofcode.com/2026/day/8
 * By: E. Dronkert https://github.com/ednl
 *
 * Compile:
 *     cc -std=c17 -Wall -Wextra -pedantic 08.c
 * Enable timer:
 *     cc -O3 -march=native -mtune=native -DTIMER ../startstoptimer.c 08.c
 * Get minimum runtime from timer output in bash:
 *     m=99999999;for((i=0;i<20000;++i));do t=$(./a.out 2>&1 1>/dev/null|awk '{print $2}');((t<m))&&m=$t&&echo "$m ($i)";done
 * Minimum runtime measurements:
 *     Macbook Pro 2024 (M4 4.4 GHz) : ? µs
 *     Mac Mini 2020 (M1 3.2 GHz)    : ? µs
 *     Raspberry Pi 5 (2.4 GHz)      : ? µs
 */

#include <stdio.h>
#include <unistd.h>  // isatty, fileno
#ifdef TIMER
    // #include <string.h>  // memset
    #include "../startstoptimer.h"
#endif

#define EXAMPLE 1
#if EXAMPLE ==1
    #define FNAME "../aocinput/2026-08-example.txt"
    #define S "abcde"
    #define N 60
    #define L 8
#else
    #define FNAME "../aocinput/2026-08-input.txt"
    #define S "hwsvcdtg"
    #define N 1510
    #define L 16
#endif
#define FSIZE (1U<<6)  // 64, needed for my input: 56
#define M (N + L - 1)
#define N2 (100000000000000 + N)

static char input[FSIZE];
static char str[M + 1] = S;

int main(void)
{
    if (isatty(fileno(stdin))) {
        FILE *f = fopen(FNAME, "rb");
        if (!f) { fputs("File not found: "FNAME"\n", stderr); return 1; }
        // fread(input, sizeof input, 1, f);  // read whole file at once
        fread(input, 1, sizeof input, f);  // read single bytes until EOF
        fclose(f);
    } else
        // Read input or example file from pipe or redirected stdin
        fread(input, 1, sizeof input, stdin);  // read single bytes until EOF

#ifdef TIMER
starttimer();
for (int TIMERLOOP = 0; TIMERLOOP < 1000; ++TIMERLOOP) {
    // memset(data, 0, sizeof data);
#endif

    // Part 1
    int k = sizeof S - 1;
    for (int i = 0; k < M; ++i)
        for (int j = i * 2; j >= i && k < M; )
            str[k++] = str[j--];

    // Part 2
    //  0: 01234
    //  1: 0            1
    //  2: 21           23
    //  3: 432          456
    //  4: 6543         7890         +10
    //  5: 87654        12345
    //  6: a98765       678901       +20
    //  7: cba9876      2345678
    //  8: edcba987     90123456     +30
    //  9: gfedcba98    789012345    +40
    // 10: ihgfedcba9   6789012345   +50
    // 11: kjihgfedcba  67890123456  +60
    //
    //               1         2         3         4         5         6
    //      123456789012345678901234567890123456789012345678901234567890123456
    // abcdeacbedccaedebcaecdebcaaccdebcdeaccdebbedeaccdeacbedeaccdceacbedeacc
    //                                                            ^^^^^^^^
    //

#ifndef TIMER
    printf("%s\n", str + N - 1);  // hgtdcwscvstdcvhg ?
#else
}
    const double LOOPTIME = stoptimer_us();
    printf("%u\n%u\n", part1, part2);
    fprintf(stderr, "Time: %.0f ns\n", LOOPTIME);  // 1000 loops: µs=ns
#endif
}
