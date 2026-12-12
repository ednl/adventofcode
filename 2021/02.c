/**
 * Advent of Code 2021
 * Day 2: Dive!
 * https://adventofcode.com/2021/day/2
 * By: E. Dronkert https://github.com/ednl
 *
 * Compile:
 *     cc -std=c17 -Wall -Wextra -pedantic 02.c
 * Enable timer:
 *     cc -O3 -march=native -mtune=native -DTIMER ../startstoptimer.c 02.c
 * Get minimum runtime from timer output in bash:
 *     m=99999999;for((i=0;i<20000;++i));do t=$(./a.out 2>&1 1>/dev/null|awk '{print $2}');((t<m))&&m=$t&&echo "$m ($i)";done
 * Minimum runtime measurements:
 *     Macbook Pro 2024 (M4 4.4 GHz) :  501 ns
 *     Mac Mini 2020 (M1 3.2 GHz)    :  832 ns
 *     Raspberry Pi 5 (2.4 GHz)      : 1528 ns
 */

#include <stdio.h>
#ifdef TIMER
    #include "../startstoptimer.h"
#endif

#define FNAME "../aocinput/2021-02-input.txt"
#define FSIZE 8192  // needed for my input: 7811
#define N 1000

static char input[FSIZE];

int main(void)
{
    FILE *f = fopen(FNAME, "rb");
    if (!f) return 1;
    fread(input, 1, FSIZE, f);  // read char-by-char to EOF or max size
    fclose(f);

    unsigned fwd, aim, dep;

#ifdef TIMER
starttimer();
for (int TIMERLOOP = 0; TIMERLOOP < 1000; ++TIMERLOOP) {
#endif

    const char *c = input;
    fwd = aim = dep = 0;
    for (unsigned i = 0; i < N; ++i)
        switch (*c) {
        case 'd':  // down
            aim += *(c + 5) & 15;  // part 1+2
            c += 7;
        break;
        case 'f': {  // forward
            unsigned x = *(c + 8) & 15;
            fwd += x;        // part 1+2
            dep += x * aim;  // part 2
            c += 10;
        }
        break;
        case 'u':  // up
            aim -= *(c + 3) & 15;  // part 1+2
            c += 5;
        break;
        }

#ifndef TIMER
    printf("%u\n%u\n", fwd * aim, fwd * dep);  // 2150351 1842742223
#else
}
    const double LOOPTIME = stoptimer_us();
    printf("%u\n%u\n", fwd * aim, fwd * dep);
    fprintf(stderr, "Time: %.0f ns\n", LOOPTIME);  // 1000 loops: µs=ns
#endif
}
