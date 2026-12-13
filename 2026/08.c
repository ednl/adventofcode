/**
 * Advent of Code 2026
 * Day 8: Word Pass
 * https://adventofcode.com/2026/day/8
 * By: E. Dronkert https://github.com/ednl
 *
 * Compile:
 *     cc -std=c17 -Wall -Wextra -pedantic 08.c -lm
 *     cc -DRPI 08.c  (=with own isqrt() instead of sqrt() from math.h)
 * Enable timer:
 *     cc -O3 -march=native -mtune=native -DTIMER ../startstoptimer.c 08.c -lm
 *     cc -O3 -march=native -mtune=native -DTIMER ../startstoptimer.c -DRPI 08.c
 * Get minimum runtime from timer output in bash:
 *     m=99999999;for((i=0;i<20000;++i));do t=$(./a.out 2>&1 1>/dev/null|awk '{print $2}');((t<m))&&m=$t&&echo "$m ($i)";done
 * Minimum runtime measurements:
 *     Macbook Pro 2024 (M4 4.4 GHz) : 0.23 µs
 *     Mac Mini 2020 (M1 3.2 GHz)    : 0.35 µs
 *     Raspberry Pi 5 (2.4 GHz)      : 2.28 µs (with isqrt, or 53.9 µs with sqrt)
 */

#include <stdio.h>
#include <unistd.h>    // isatty, fileno
#include <stdint.h>    // int64_t
#ifndef RPI
    #include <math.h>  // sqrt
#else
    #include <limits.h>  // CHAR_BIT
#endif
#ifdef TIMER
    #include "../startstoptimer.h"
#endif

#define FNAME "../aocinput/2026-08-input.txt"
#define FSIZE (1<<6)  // 64, needed for my input: 56
#define SEEDLEN 8  // max seed length, needed for my input: 8
#define PASSLEN 16  // max password length, needed for my input: 16
#define PART2 100000000000000  // part 2 starting offset

static char input[FSIZE];
static char seed[SEEDLEN];
static char pass[2][PASSLEN];

#ifdef RPI
// Width of binary representation without leading zeros.
// Range: 1..64 (0 => 1).
// clz = Count Leading Zeros (undefined for n=0)
static inline int bit_width(const uint64_t n)
{
    return (int)sizeof(n) * CHAR_BIT - __builtin_clzll(n | 1);
}

// Index of most significant bit that is set.
// Range: 0..63 (0 => 0).
static inline int msb_index(const uint64_t n)
{
    return bit_width(n) - 1;
}

// Integer square root
// https://en.wikipedia.org/wiki/Integer_square_root#Example_implementation_in_C
static int64_t isqrt(const int64_t n)
{
    if (n < 2)
        return n;
    int64_t x0, x1 = INT64_C(1) << (msb_index(n) / 2 + 1);
    do {
        x0 = x1;
        x1 = (x0 + n / x0) / 2;
    } while (x0 > x1);
    return x0;
}
#endif

// Triangular number
// T(0) = 0
// T(n) = T(n-1) + n = n(n+1)/2
static int64_t tri(const int64_t n)
{
    return n * (n + 1) / 2;
}

// From current index after seed (0=first after seed) to index in seed
static unsigned org(int64_t ix, const int seedlen)
{
    while (ix >= 0) {
        // Triangular quotient and remainder
        // e.g. 54->{9,9} and 61->{10,6}
        // T(n) = n(n+1)/2 <= x
        // n^2 + n - 2x <= 0
        // n <= (sqrt(8x + 1) - 1)/2
    #ifndef RPI
        // const int64_t q = ((int64_t)sqrt(ix * 8 + 1) - 1) / 2;  // 10% faster on Pi5 (53.9 vs. 59.3 µs)
        const int64_t q = (sqrt(ix * 8 + 1) - 1) / 2;  // 15% faster on M1/M4 (M4: 0.23 vs. 0.28 µs)
    #else
        const int64_t q = (isqrt(ix * 8 + 1) - 1) / 2;
    #endif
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
    // Part 1: hgtdcwscvstdcvhg
    // Part 2: tsvcwshgcdcwshgt
    printf("%.*s\n%.*s\n", passlen, pass[0], passlen, pass[1]);
#else
}
    const double LOOPTIME = stoptimer_us();
    printf("%.*s\n%.*s\n", passlen, pass[0], passlen, pass[1]);
    fprintf(stderr, "Time: %.0f ns\n", LOOPTIME);  // 1000 loops: µs=ns
#endif
}
