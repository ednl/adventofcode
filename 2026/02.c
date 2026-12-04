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
 * Get minimum runtime from timer output in bash:
 *     m=99999999;for((i=0;i<20000;++i));do t=$(./a.out 2>&1 1>/dev/null|awk '{print $2}');((t<m))&&m=$t&&echo "$m ($i)";done
 * Minimum runtime measurements:
 *     Macbook Pro 2024 (M4 4.4 GHz) : 0.23 µs
 *     Mac Mini 2020 (M1 3.2 GHz)    : 0.34 µs
 *     Raspberry Pi 5 (2.4 GHz)      : 1.55 µs (was 1.48 in non-vector version)
 */

#include <stdio.h>
#include <unistd.h>  // isatty, fileno
#include <stdbool.h>
#ifdef TIMER
    #include "../startstoptimer.h"
#endif

#define FNAME "../aocinput/2026-02-input.txt"
#define FSIZE (5 << 8)  // 1280, needed for my input: 1076
#define SIZE ('y' + 1)  // last colour +1

// Possible index (rank) calculation
// #define INDEX 38801460U  // 0..5 << "roygbv"&28
// static unsigned index(const char c)
// {
//     return INDEX >> (c & 28) & 7;
// }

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

// Alternative version
// static int last(const unsigned fsize)
// {
//     for (unsigned i = 5; i; --i) {  // skip r because i=0 anyway
//         unsigned j = 0;
//         while (j < fsize && input[j] != "rvbgyo"[i])
//             j++;
//         if (j < fsize)
//             return i;
//     }
//     return 0;  // inputlen=0
// }

int main(void)
{
    unsigned bytes = 0;  // needed to vectorize part 1
    if (isatty(fileno(stdin))) {
        FILE *f = fopen(FNAME, "rb");
        if (!f) { fputs("File not found: "FNAME"\n", stderr); return 1; }
        bytes = fread(input, 1, sizeof input, f);  // read single bytes until EOF
        fclose(f);
    } else
        // Read input or example file from pipe or redirected stdin
        bytes = fread(input, 1, sizeof input, stdin);  // read single bytes until EOF

    unsigned part1, part2;

#ifdef TIMER
starttimer();
for (int TIMERLOOP = 0; TIMERLOOP < 1000; ++TIMERLOOP) {
#endif

    // Strip newline from fsize, if present
    if (bytes > 0 && input[bytes - 1] < ' ')
        bytes--;

    part1 = 0;
    char prev = 'r';
    for (unsigned i = 0; i < bytes; prev = input[i++]) {
        part1 += step[prev][input[i]];
        present[input[i]] = true;  // not needed in alternative version
    }

    part2 = bytes * 6 - 5;  // incorrect for inputlen=0
    // Check missing letters in increasing step size from r
    // which means from end of optimal ordering for part 2
    for (const char *c = "oygbvr"; *c && !present[*c]; ++c)
        part2++;  // correction for missing letter(s) from end

    // Alternative version
    // const unsigned part2 = fsize * 6 - last(fsize);

#ifndef TIMER
    printf("%u\n%u\n", part1, part2);  // 3960 6445
#else
}
    const double LOOPTIME = stoptimer_us();
    printf("%u\n%u\n", part1, part2);
    fprintf(stderr, "Time: %.0f ns\n", LOOPTIME);  // 1000 loops: µs=ns
#endif
}
