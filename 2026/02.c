/**
 * Advent of Code 2026
 * Day 2: Fulminating Farmland
 * https://adventofcode.com/2026/day/2
 * By: E. Dronkert https://github.com/ednl
 *
 * Compile:
 *     cc -std=c17 -Wall -Wextra -pedantic -Wno-char-subscripts 02.c
 * Enable timer:
 *     cc -O3 -march=native -mtune=native -DTIMER ../startstoptimer.c 02.c
 * Test output with timer enabled:
 *     ./a.out | tail -n1
 * Get minimum runtime from timer output in bash:
 *     m=99999999;for((i=0;i<20000;++i));do t=$(./a.out 2>&1 1>/dev/null|awk '{print $2}');((t<m))&&m=$t&&echo "$m ($i)";done
 * Minimum runtime measurements:
 *     Macbook Pro 2024 (M4 4.4 GHz) : 0.76 µs
 *     Mac Mini 2020 (M1 3.2 GHz)    : 1.42 µs
 *     Raspberry Pi 5 (2.4 GHz)      : 1.77 µs
 */

#include <stdio.h>
#ifdef TIMER
    #include <string.h>  // memset
    #include "../startstoptimer.h"
#endif

#define FNAME "../aocinput/2026-02-input.txt"
#define FSIZE (5 << 8)  // 1280, needed for my input: 1076
#define SIZE ('y' + 1)  // 121+1  last colour
#define BASE 'b'        // 98    first colour

// Step size matrix between colours, from row to col
static const unsigned char step[][SIZE] = {
    ['r'] = {['r']=6, ['o']=1, ['y']=2, ['g']=3, ['b']=4, ['v']=5},
    ['o'] = {['r']=5, ['o']=6, ['y']=1, ['g']=2, ['b']=3, ['v']=4},
    ['y'] = {['r']=4, ['o']=5, ['y']=6, ['g']=1, ['b']=2, ['v']=3},
    ['g'] = {['r']=3, ['o']=4, ['y']=5, ['g']=6, ['b']=1, ['v']=2},
    ['b'] = {['r']=2, ['o']=3, ['y']=4, ['g']=5, ['b']=6, ['v']=1},
    ['v'] = {['r']=1, ['o']=2, ['y']=3, ['g']=4, ['b']=5, ['v']=6}};

static char input[FSIZE];
static unsigned count[SIZE];  // count colours

int main(void)
{
    FILE *f = fopen(FNAME, "rb");
    if (!f) { fputs("File not found: "FNAME"\n", stderr); return 1; }
    fread(input, 1, sizeof input, f);  // read single bytes until EOF
    fclose(f);

#ifdef TIMER
starttimer();
for (int TIMERLOOP = 0; TIMERLOOP < 1000; ++TIMERLOOP) {
    memset(count + BASE, 0, (SIZE - BASE) * sizeof *count);  // reset to zero
#endif

    unsigned part1 = 0, part2 = 0;
    for (const char *p = "r", *c = input; *c & 64; p = c++) {  // start at r, until newline
        part1 += step[*p][*c];  // from previous to current colour
        count[*c]++;  // count colours
    }
    for (const char *p = "r", *c = "rvbgyo";; p = c++) {  // in order of largest step from r
        while (*c && !count[*c])
            c++;  // skip missing colours (for my input: y)
        if (!*c)  // done?
            break;
        part2 += step[*p][*c] + (count[*c] - 1) * 6;  // from prev to cur, and 6x (cur-1)
    }
    printf("%u %u\n", part1, part2);  // 3960 6445

#ifdef TIMER
}
fprintf(stderr, "Time: %.0f ns\n", stoptimer_us());  // 1000 loops: µs=ns
#endif
}
