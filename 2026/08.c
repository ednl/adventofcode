/**
 * Advent of Code 2026
 * Day 8: ?
 * https://adventofcode.com/2026/day/8
 * By: E. Dronkert https://github.com/ednl
 *
 * Compile:
 *     cc -std=c17 -Wall -Wextra -pedantic 08.c -lm
 * Enable timer:
 *     cc -O3 -march=native -mtune=native -DTIMER ../startstoptimer.c 08.c -lm
 * Get minimum runtime from timer output in bash:
 *     m=99999999;for((i=0;i<20000;++i));do t=$(./a.out 2>&1 1>/dev/null|awk '{print $2}');((t<m))&&m=$t&&echo "$m ($i)";done
 * Minimum runtime measurements:
 *     Macbook Pro 2024 (M4 4.4 GHz) : 273 ns
 *     Mac Mini 2020 (M1 3.2 GHz)    : ? ns
 *     Raspberry Pi 5 (2.4 GHz)      : ? ns
 */

#include <stdio.h>
#include <unistd.h>    // isatty, fileno
#include <stdint.h>    // int64_t
#include <math.h>      // sqrtl
#ifdef TIMER
    #include "../startstoptimer.h"
#endif

#define FNAME "../aocinput/2026-08-input.txt"
#define FSIZE (1<<6)  // 64, needed for my input: 56
#define SEEDLEN  8  // max seed length, needed for my input: 8
#define PASSLEN 16  // max pass length, needed for my input: 16
#define PART2 100000000000000  // part 2 starting offset

static char input[FSIZE];
static char seed[SEEDLEN];
static char pass[2][PASSLEN];

// Triangular number
// T(0) = 0
// T(n) = T(n-1) + n = n(n+1)/2
static int64_t tri(const int64_t n)
{
    return n * (n + 1) / 2;
}

// From current index after seed (first after seed=0) to index in seed
static unsigned org(int64_t ix, const int seedlen)
{
    while (ix >= 0) {
        // Triangular quotient and remainder
        // e.g. 54->{9,9} and 61->{10,6}
        // T(n) = n(n+1)/2 <= x
        // n^2 + n - 2x <= 0
        // n <= (sqrt(8x + 1) - 1)/2
        const int64_t q = (int64_t)(sqrtl(ix * 8 + 1) - 1) / 2;
        const int64_t r = ix - tri(q);
        // index        0 12 345 6789 01234
        // seed   abcde|a|cb|edc|caed|ebcae|
        // tri quot     0 1  2   3    4
        // tri rem      0 01 012 0123 01234
        // 10=(4,0) -> 2*4 - (10-4*5/2) - 5 = 3=(2,0) -> 2*2 - (3-2*3/2) - 5 = -1 -> e
        // 11=(4,1) -> 2*4 - (11-4*5/2) - 5 = 2=(1,1) -> 2*1 - (2-1*2/2) - 5 = -4 -> b
        // 12=(4,2) -> 2*4 - (12-4*5/2) - 5 = 1=(1,0) -> 2*1 - (1-1*2/2) - 5 = -3 -> c
        // 13=(4,3) -> 2*4 - (13-4*5/2) - 5 = 0=(0,0) -> 2*0 - (0-0*1/2) - 5 = -5 -> a
        // 14=(4,4) -> 2*4 - (14-4*5/2) - 5 = -1 -> c
        ix = q * 2 - r - seedlen;
    }
    return ix + seedlen;
}

static void generator(char *pass, const int passlen, const int seedlen, const int64_t start)
{
    int64_t base = start - 1 - seedlen;  // example: 54
    for (int i = 0; i < passlen; ++i)
        pass[i] = seed[org(base++, seedlen)];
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

    int passlen;

#ifdef TIMER
starttimer();
for (int TIMERLOOP = 0; TIMERLOOP < 1000; ++TIMERLOOP) {
#endif

    const char *s = input + 6;  // skip "Seed: "
    int seedlen = 0;
    while (*s != '\n')
        seed[seedlen++] = *s++;
    s += 17;  // skip "\nPassword start: "
    int start = 0;
    while (*s != '\n')
        start = start * 10 + (*s++ & 15);
    s += 18;  // skip "\nPassword length: "
    passlen = 0;
    while (*s != '\n')
        passlen = passlen * 10 + (*s++ & 15);

    generator(pass[0], passlen, seedlen, start);
    generator(pass[1], passlen, seedlen, start + PART2);

#ifndef TIMER
    printf("%.*s\n%.*s\n", passlen, pass[0], passlen, pass[1]);  // hgtdcwscvstdcvhg tsvcwshgcdcwshgt
#else
}
    const double LOOPTIME = stoptimer_us();
    printf("%.*s\n%.*s\n", passlen, pass[0], passlen, pass[1]);
    fprintf(stderr, "Time: %.0f ns\n", LOOPTIME);  // 1000 loops: µs=ns
#endif
}
