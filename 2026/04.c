/**
 * Advent of Code 2026
 * Day 4: Perilous Pier
 * https://adventofcode.com/2026/day/4
 * By: E. Dronkert https://github.com/ednl
 *
 * Compile:
 *     cc -std=c17 -Wall -Wextra -pedantic 04.c
 * Enable timer:
 *     cc -O3 -march=native -mtune=native -DTIMER ../startstoptimer.c 04.c
 * Get minimum runtime from timer output in bash:
 *     m=99999999;for((i=0;i<20000;++i));do t=$(./a.out 2>&1 1>/dev/null|awk '{print $2}');((t<m))&&m=$t&&echo "$m ($i)";done
 * Minimum runtime measurements:
 *     Macbook Pro 2024 (M4 4.4 GHz) : 2.58 ms
 *     Mac Mini 2020 (M1 3.2 GHz)    : 3.76 ms
 *     Raspberry Pi 5 (2.4 GHz)      : 3.84 ms
 */

#include <stdio.h>
#include <unistd.h>  // isatty, fileno
#include <string.h>  // memset
#include <stdbool.h>
#ifdef TIMER
    #include "../startstoptimer.h"
#endif

#define EXAMPLE 0
#if EXAMPLE == 1
    #define FNAME "../aocinput/2026-04-example1.txt"
    #define FSIZE (1U<<6)  // 64, needed for example: 46
#elif EXAMPLE == 2
    #define FNAME "../aocinput/2026-04-example2.txt"
    #define FSIZE (3U<<5)  // 96, needed for example: 84
#else
    #define FNAME "../aocinput/2026-04-input.txt"
    #define FSIZE (3U<<13)  // 24576, needed for my input: 24041
#endif

static char input[FSIZE];
static char match[FSIZE];

static size_t fit(const char **pat, const bool ispart1)
{
    for (size_t m = 0; m < sizeof match; ) {
        memset(match, '?', ++m);
        for (size_t i = 0, j = 0;; i++, j++) {  // pat[i], match[j]
            if ((*pat)[i] == '\n') {
                if (ispart1) {
                    *pat += i + 1;
                    return m;  // part 1: end of line so we have a match
                }
                i++;
            }
            if ((*pat)[i] == '\0')
                return m;  // part 2: end of input so we have a match
            if (j == m)
                j = 0;  // j %= m;
            if ((*pat)[i] == '?')
                continue;  // any match is fine
            if (match[j] == '?')
                match[j] = (*pat)[i];  // fix match
            else if (match[j] != (*pat)[i])
                break;  // this length no worky
        }
    }
    return 0;
}

int main(void)
{
    if (isatty(fileno(stdin))) {
        FILE *f = fopen(FNAME, "rb");
        if (!f) { fputs("File not found: "FNAME"\n", stderr); return 1; }
        fread(input, 1, sizeof input, f);  // read single bytes until EOF
        fclose(f);
    } else
        // Read input or example file from pipe or redirected stdin
        fread(input, 1, sizeof input, stdin);  // read single bytes until EOF

    unsigned part1, part2;

#ifdef TIMER
starttimer();
for (int TIMERLOOP = 0; TIMERLOOP < 1000; ++TIMERLOOP) {
#endif

    part1 = 0;
    const char *s = input;
    while (*s)
        part1 += fit(&s, true);
    s = input;
    part2 = fit(&s, false);

#ifndef TIMER
    printf("%u\n%u\n", part1, part2);  // 7990 1729
#else
}
    const double LOOPTIME = stoptimer_ms();
    printf("%u\n%u\n", part1, part2);
    fprintf(stderr, "Time: %.0f us\n", LOOPTIME);  // 1000 loops: µs=ns
#endif
}
