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
 * Get minimum runtime from timer output in bash:
 *     m=99999999;for((i=0;i<20000;++i));do t=$(./a.out 2>&1 1>/dev/null|awk '{print $2}');((t<m))&&m=$t&&echo "$m ($i)";done
 * Minimum runtime measurements:
 *     Macbook Pro 2024 (M4 4.4 GHz) : 1.46 µs
 *     Mac Mini 2020 (M1 3.2 GHz)    : 2.36 µs
 *     Raspberry Pi 5 (2.4 GHz)      : 5.33 µs
 */

#include <stdio.h>
#include <unistd.h>  // isatty, fileno
#include <stdint.h>  // uint16_t, uint32_t
#ifdef TIMER
    #include "../startstoptimer.h"
#endif

#define FNAME "../aocinput/2026-01-input.txt"
#define N 1990  // lines in input file
#define FSIZE (N * 4)  // 3 digits +newline
#define BEG 100   // min 3-digit number
#define END 1000  // max+1 3-digit number
#define MAXCOUNT 7  // must cover at least every count, may be higher (needed for my input: 7)
#define MINPROD (BEG * BEG * BEG)  // minimum product of three IDs

// Union of 2x16=32 for quick reset and easy access
typedef union thing {
    uint32_t data;
    struct { uint16_t id, count; };
} Thing;

static char input[FSIZE];
static Thing thing[END];  // histogram of IDs
static unsigned prod[MAXCOUNT + 1];  // product of IDs per count

int main(void)
{
    if (isatty(fileno(stdin))) {
        FILE *f = fopen(FNAME, "rb");
        if (!f) { fputs("File not found: "FNAME"\n", stderr); return 1; }
        fread(input, sizeof input, 1, f);  // read whole file at once
        fclose(f);
    } else
        // Read input or example file from pipe or redirected stdin
        fread(input, 1, sizeof input, stdin);  // read single bytes until EOF

    unsigned part1, part2;

#ifdef TIMER
starttimer();
for (int TIMERLOOP = 0; TIMERLOOP < 1000; ++TIMERLOOP) {
#endif

    // Init
    for (unsigned i = BEG; i < END; ++i)
        thing[i].data = i;  // .id=i, .count=0

    // Parse
    const char *s = input;
    for (unsigned i = 0; i < N; s += 4, ++i)
        thing[s[0] * 100 + s[1] * 10 + s[2] - '0' * 111].count++;

    // Faster but highly specific to my input
    // M4: 1.17 µs, M1: 1.83 µs, Pi5: 4.80 µs
    // part1 = part2 = 1;
    // for (unsigned i = BEG; i < END; ++i)
    //     if (thing[i].count >= 6)
    //         // Three most common (my input: 6 or 7)
    //         part1 *= thing[i].id;
    //     else if (thing[i].count && thing[i].count < 3)
    //         // Three least common (my input: 1 or 2)
    //         part2 *= thing[i].id;

    // Init
    for (unsigned i = 1; i <= MAXCOUNT; ++i)
        prod[i] = 1;

    // Multiply IDs per count
    for (unsigned i = BEG; i < END; ++i)
        if (thing[i].count)  // faster than multiplying 400 IDs for every count=0
            prod[thing[i].count] *= thing[i].id;

    // Three most common IDs
    part1 = 1;
    for (unsigned i = MAXCOUNT; part1 < MINPROD; --i)
        part1 *= prod[i];

    // Three least common IDs
    part2 = 1;
    for (unsigned i = 1; part2 < MINPROD; ++i)
        part2 *= prod[i];

#ifndef TIMER
    printf("%u\n%u\n", part1, part2);  //  689672100 157068288
#else
}
    const double LOOPTIME = stoptimer_us();
    printf("%u\n%u\n", part1, part2);
    fprintf(stderr, "Time: %.0f ns\n", LOOPTIME);  // 1000 loops: µs=ns
#endif
}
