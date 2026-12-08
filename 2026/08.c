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
 *     Macbook Pro 2024 (M4 4.4 GHz) : ? µs
 *     Mac Mini 2020 (M1 3.2 GHz)    : ? µs
 *     Raspberry Pi 5 (2.4 GHz)      : ? µs
 */

#include <stdio.h>
#include <unistd.h>    // isatty, fileno
#include <stdint.h>    // int64_t
#include <inttypes.h>  // PRId64
#include <math.h>      // sqrtl
#ifdef TIMER
    #include "../startstoptimer.h"
#endif

#define EXAMPLE 0
#if EXAMPLE == 1
    #define FNAME "../aocinput/2026-08-example.txt"
#else
    #define FNAME "../aocinput/2026-08-input.txt"
#endif
#define FSIZE (1U<<6)  // 64, needed for my input: 56
#define ADD INT64_C(100000000000000)  // part 2

// Triangular number as pair of {n,T(n)}
typedef struct tripair {
    int64_t n, Tn;
} TriPair;

// Triangular quotient and remainder
typedef struct tridiv {
    int64_t quot, rem;
} TriDiv;

static char input[FSIZE];
static char seed[320];

// Triangular number
// T(0) = 0
// T(n) = T(n-1) + n = n(n+1)/2
static int64_t tri(const int64_t n)
{
    return n * (n + 1) / 2;
}

// Largest triangular number <= x
// e.g. 54->{9,45} and 61->{10,55}
// T(n) = n(n+1)/2 <= x
// n^2 + n - 2x <= 0
// n <= (sqrt(8x + 1) - 1)/2
static TriPair tripair(const int64_t x)
{
    const int64_t n = (sqrtl(x * 8 + 1) - 1) / 2;
    return (TriPair){n, tri(n)};
}

// Triangular quotient and remainder
// e.g. 54->{9,9} and 61->{10,6}
// T(n) = n(n+1)/2 <= x
// n^2 + n - 2x <= 0
// n <= (sqrt(8x + 1) - 1)/2
static TriDiv tridiv(const int64_t x)
{
    const int64_t q = (sqrtl(x * 8 + 1) - 1) / 2;
    return (TriDiv){q, x - tri(q)};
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
    int pwdlen = 0;
    while (*s != '\n')
        pwdlen = pwdlen * 10 + (*s++ & 15);

    // Part 1
    int minlen = start + pwdlen - 1;  // example: 67
    int len = seedlen;                // example: 5
    int tri = 0;  // triamgular number index
    for (; len < minlen; tri++)
        for (int i = tri * 2; i >= tri; )
            seed[len++] = seed[i--];

    //  0: 01234                     index add tot
    //  1: 0            0            0-0     1   1
    //  2: 21           12           1-2     2   3
    //  3: 432          345          3-5     3   6
    //  4: 6543         6789         6-9     4  10
    //  5: 87654        01234        10-14   5  15
    //  6: a98765       567890       15-20   6  21
    //  7: cba9876      1234567      21-27   7  28
    //  8: edcba987     89012345     28-35   8  36
    //  9: gfedcba98    678901234    36-44   9  45
    // 10: ihgfedcba9   5678901234   45-54  10  55
    // 11: kjihgfedcba  56789012345  55-65  11  66
    //
    //                1         2         3         4         5         6
    //      012345678901234567890123456789012345678901234567890123456789012345
    // abcdeacbedccaedebcaecdebcaaccdebcdeaccdebbedeaccdeacbedeaccdceacbedeacc
    //                                                            ^^^^^^^^
    //      00101201230123401234501234560123456701234567801234567890123456789a
    //      01 2  3   4    5     6      7       8        9         a

    // Part 2
    int64_t base = ADD + start - 1 - seedlen;  // example: 54 + 100P
    for (int i = 0; i < pwdlen; ++i) {
        int64_t j = base++;
        while (j >= 0) {
            const TriDiv t = tridiv(j);
            j = t.quot * 2 - t.rem - seedlen;
        }
        putchar(seed[seedlen + j]);
    }
    putchar('\n');

#ifndef TIMER
    // printf("%.*s\n", pwdlen, &seed[start - 1]);  // hgtdcwscvstdcvhg ?
#else
}
    const double LOOPTIME = stoptimer_us();
    fprintf(stderr, "Time: %.0f ns\n", LOOPTIME);  // 1000 loops: µs=ns
#endif
}
