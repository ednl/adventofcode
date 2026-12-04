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
 *     Macbook Pro 2024 (M4 4.4 GHz) :  60 µs
 *     Mac Mini 2020 (M1 3.2 GHz)    : 161 µs
 *     Raspberry Pi 5 (2.4 GHz)      : 307 µs
 */

#include <stdio.h>
#include <unistd.h>  // isatty, fileno
#include <string.h>  // memcpy
#ifdef TIMER
    #include "../startstoptimer.h"
#endif

#define FNAME "../aocinput/2026-04-input.txt"
#define FSIZE (3U<<13)  // 24576, needed for my input: 24041

static char input[FSIZE];
static char line[FSIZE];  // copy of input without newlines

static ssize_t linelen(const char *s)
{
    const char *t = s;
    for (; *t != '\n'; ++t);  // find next newline
    return t - s;
}

static unsigned fit(const char *pat, const unsigned len)
{
    for (unsigned m = 1; m <= len; ++m) {  // try increasing lengths
        for (unsigned i = 0; i < m; ++i) {  // check all congruent indices
            char c = 0;
            for (unsigned j = i; j < len; j += m) {
                if (pat[j] == '?' || pat[j] == c)  // don't care, or good
                    continue;
                if (c)  // previously seen colour is different
                    goto next_m;  // can't be this length
                c = pat[j];  // first colour seen at this congruent index
            }
        }
        return m;  // all good so this length works
    next_m:;
    }
    return 0;  // impossibru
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
    char *dst = line;
    while (*s) {
        const unsigned len = linelen(s);
        memcpy(dst, s, len);  // copy string without newline
        dst += len;
        part1 += fit(s, len);
        s += len + 1;  // skip line +newline
    }
    part2 = fit(line, dst - line);

#ifndef TIMER
    // Part 1: 2259*1 + 612*2 + 606*3 + 282*4 + 174*5 + 72*6 + 29*7 + 7*8 = 7990
    printf("%u\n%u\n", part1, part2);  // 7990 1729
#else
}
    const double LOOPTIME = stoptimer_us();
    printf("%u\n%u\n", part1, part2);
    fprintf(stderr, "Time: %.0f ns\n", LOOPTIME);  // 1000 loops: µs=ns
#endif
}
