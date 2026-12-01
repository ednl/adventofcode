/**
 * Advent of Code 2026
 * Day 1: Dusty Shed
 * https://adventofcode.com/2026/day/1
 * By: E. Dronkert https://github.com/ednl
 *
 * Compile:
 *     cc -std=c17 -Wall -Wextra -pedantic 01.c
 * Enable timer:
 *     cc -O3 -march=native -mtune=native -DTIMER ../startstoptimer.c 01.c
 * Test output with timer enabled:
 *     ./a.out | tail -n1
 * Get minimum runtime from timer output in bash:
 *     m=99999999;for((i=0;i<20000;++i));do t=$(./a.out 2>&1 1>/dev/null|awk '{print $2}');((t<m))&&m=$t&&echo "$m ($i)";done
 * Minimum runtime measurements:
 *     Macbook Pro 2024 (M4 4.4 GHz) : 1.17 µs
 *     Mac Mini 2020 (M1 3.2 GHz)    : 1.83 µs
 *     Raspberry Pi 5 (2.4 GHz)      : 4.80 µs
 */

#include <stdio.h>
#include <stdint.h>
#ifdef TIMER
    #include "../startstoptimer.h"
#endif

#define FNAME "../aocinput/2026-01-input.txt"
#define N 1990  // lines in input file
#define FSIZE (N * 4)  // 3-digit numbers +newlines
#define BEG 100   // min number
#define END 1000  // max number
#define MIN 6  // minimum count part 1
#define MAX 2  // maximum count part 2

// Union for quick reset
typedef union pair {
    uint32_t data;
    struct { uint16_t id, count; };  // histogram
} Pair;

static char input[FSIZE];
static Pair thing[END];

int main(void)
{
    FILE *f = fopen(FNAME, "rb");
    if (!f) { fputs("File not found: "FNAME"\n", stderr); return 1; }
    fread(input, sizeof input, 1, f);  // read whole file at once
    fclose(f);

#ifdef TIMER
starttimer();
for (int TIMERLOOP = 0; TIMERLOOP < 1000; ++TIMERLOOP) {
#endif

    // Reset
    for (unsigned i = BEG; i < END; ++i)
        thing[i].data = i;

    // Parse
    const char *s = input;
    for (unsigned i = 0; i < N; s += 4, ++i)
        thing[s[0] * 100 + s[1] * 10 + s[2] - '0' * 111].count++;

    unsigned part1 = 1, part2 = 1;
    for (int i = BEG; i < END; ++i)
        if (thing[i].count >= MIN)
            // three most common (my input: 6 or 7)
            part1 *= thing[i].id;
        else if (thing[i].count && thing[i].count <= MAX)
            // three least common (my input: 1 or 2)
            part2 *= thing[i].id;
    printf("%u %u\n", part1, part2);  //  689672100 157068288

#ifdef TIMER
}
fprintf(stderr, "Time: %.0f ns\n", stoptimer_us());  // 1000 loops: µs=ns
#endif
}
