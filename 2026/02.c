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
 *     Macbook Pro 2024 (M4 4.4 GHz) : 0.36 µs
 *     Mac Mini 2020 (M1 3.2 GHz)    : 0.55 µs
 *     Raspberry Pi 5 (2.4 GHz)      : 1.48 µs
 */

#include <stdio.h>
#include <unistd.h>  // isatty, fileno
#include <stdbool.h>
#ifdef TIMER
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

// Only needed if letters are missing from start of "oygbvr"
// which is in order of increasing distance from r
static bool present[SIZE];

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

#ifdef TIMER
starttimer();
for (int TIMERLOOP = 0; TIMERLOOP < 1000; ++TIMERLOOP) {
#endif

    unsigned part1 = 0;
    const char *c = input;
    for (const char *p = "r"; *c & 64; p = c++) {  // start at r, until newline
        part1 += step[*p][*c];  // from previous to current colour
        present[*c] = true;
    }

    unsigned part2 = (c - input) * 6 - 5;  // incorrect for inputlen=0
    // Check missing letters in increasing step size from r
    // which means from end of optimal ordering for part 2
    for (c = "oygbvr"; *c && !present[*c]; ++c)
        part2++;  // correction for missing letter(s) from end

    printf("%u %u\n", part1, part2);  // 3960 6445

#ifdef TIMER
}
fprintf(stderr, "Time: %.0f ns\n", stoptimer_us());  // 1000 loops: µs=ns
#endif
}
