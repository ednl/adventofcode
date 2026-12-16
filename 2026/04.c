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
 *     Macbook Pro 2024 (M4 4.4 GHz) :  49.5 µs
 *     Mac Mini 2020 (M1 3.2 GHz)    : 134.7 µs
 *     Raspberry Pi 5 (2.4 GHz)      : 257.1 µs
 */

#include <stdio.h>
#include <unistd.h>  // isatty, fileno
#ifdef TIMER
    #include "../startstoptimer.h"
#endif

#define FNAME "../aocinput/2026-04-input.txt"
#define FSIZE (3U<<13)  // 24576, needed for my input: 24041
#define LINES (1U<<12)  // 4096, needed for my input: 4041

static char input[FSIZE];
static char line[FSIZE];  // copy of input without newlines
static unsigned len[LINES];

static unsigned fit(const char *pat, const unsigned len)
{
    for (unsigned m = 1;; ++m) {  // try increasing lengths
        for (unsigned i = 0; i < m; ++i) {  // check all congruent indices
            unsigned j = i;
            for (; j < len && pat[j] == '?'; j += m);  // skip to first colour
            const char c = pat[j];
            j += m;
            for (; j < len; j += m)
                if (pat[j] != '?' && pat[j] != c)  // other colour?
                    goto next_m;  // can't be this length
        }
        return m;  // all good so this length works
    next_m:;
    }
    // return 0;  // impossibru (assume solution exists)
}

int main(void)
{
    if (isatty(fileno(stdin))) {
        FILE *f = fopen(FNAME, "rb");
        if (!f) { fputs("File not found: "FNAME"\n", stderr); return 1; }
        fread(input, 1, sizeof input, f);  // read single bytes until EOF
        fclose(f);
    } else
        fread(input, 1, sizeof input, stdin);  // read single bytes until EOF

    unsigned part1, part2;

#ifdef TIMER
starttimer();
for (int TIMERLOOP = 0; TIMERLOOP < 1000; ++TIMERLOOP) {
#endif

    unsigned lines = 0;
    char *dst = line;
    for (const char *src = input, *tmp = input; *src; ) {
        *dst++ = *src++;  // copy without newlines
        if (*src == '\n') {
            len[lines++] = src - tmp;
            tmp = ++src;
        }
    }
    part2 = fit(line, dst - line);

    part1 = 0;
    const char *s = input;
    for (unsigned i = 0; i < lines; ++i) {
        part1 += fit(s, len[i]);
        s += len[i] + 1;  // skip line +newline
    }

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
