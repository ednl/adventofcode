/**
 * Advent of Code 2026
 * Day 11: ?
 * https://adventofcode.com/2026/day/11
 * By: E. Dronkert https://github.com/ednl
 *
 * Compile:
 *     cc -std=c17 -Wall -Wextra -pedantic 11.c
 * Enable timer:
 *     cc -O3 -march=native -mtune=native -DTIMER ../startstoptimer.c 11.c
 * Get minimum runtime from timer output in bash:
 *     m=99999999;for((i=0;i<20000;++i));do t=$(./a.out 2>&1 1>/dev/null|awk '{print $2}');((t<m))&&m=$t&&echo "$m ($i)";done
 * Minimum runtime measurements:
 *     Macbook Pro 2024 (M4 4.4 GHz) : 30 ns (part 1)
 *     Mac Mini 2020 (M1 3.2 GHz)    : ? µs
 *     Raspberry Pi 5 (2.4 GHz)      : ? µs
 */

#include <stdio.h>
#include <unistd.h>    // isatty, fileno
#include <stdint.h>    // int64_t
#include <inttypes.h>  // PRId64
#ifdef TIMER
    #include "../startstoptimer.h"
#endif

#define EXAMPLE 1
#if EXAMPLE == 1
    #define FNAME "../aocinput/2026-11-example.txt"
    #define FSIZE (1<<9)  // 512, needed for example: 305
    #define N 12
#else
    #define FNAME "../aocinput/2026-11-input.txt"
    #define FSIZE (3<<11)  // 6144, needed for my input: 5245
    #define N 176
#endif

typedef struct vec {
    int64_t a, b;
} Vec;

typedef struct instr {
    Vec f, g;
} Instr;

static char input[FSIZE];
static Instr instr[N];

static int64_t readnum(const char **s)
{
    int sgn = **s == '-' ? (*s)++, -1 : 1;
    int64_t x = 0;
    while (**s >= '0' && **s <= '9')
        x = x * 10 + (*(*s)++ & 15);
    return x * sgn;
}

static int64_t lin(const Vec f, const int64_t x)
{
    return x * f.a + f.b;
}

static int64_t fwd(const Instr *i, const int64_t x)
{
    return !i->g.a || lin(i->g, x) > 0 ? lin(i->f, x) : x;
}

// static void bck(const Instr *i, Interval *v)
// {
//     Interval j = {0}, k = {0};
//     if (!i->cmp) {
//         v->a = v->a * i->sgn - i->ofs;
//         v->b = v->b * i->sgn - i->ofs;
//         if (v->b > v->a) {
//             const int64_t tmp = v->a;
//             v->a = v->b;
//             v->b = tmp;
//         }
//         return;
//     }
// }

int main(void)
{
    if (isatty(fileno(stdin))) {
        FILE *f = fopen(FNAME, "rb");
        if (!f) { fputs("File not found: "FNAME"\n", stderr); return 1; }
        fread(input, 1, sizeof input, f);  // read single bytes until EOF
        fclose(f);
    } else
        fread(input, 1, sizeof input, stdin);  // read single bytes until EOF

    int64_t x;

#ifdef TIMER
starttimer();
for (int TIMERLOOP = 0; TIMERLOOP < 1000; ++TIMERLOOP) {
    // memset(data, 0, sizeof data);
#endif

    // Parse
    const char *s = input;
    for (int n = 0; n < N; ++s, ++n) {
        Instr i = {0};
        s += 6;
        if (*s == 'a') {
            i.f.a = 1;
            s += 6;
            i.f.b = readnum(&s);
        } else {
            i.f.a = -1;
            i.f.b = readnum(&s);
            s += 6;
        }
        if (*s == ' ') {
            s += 8;
            i.g.a = *s - ('<' + 1);
            s += 2;
            i.g.b = -i.g.a * readnum(&s);
        }
        instr[n] = i;
        // printf("%2d: (%2lld,%5lld)", n+1, i.f.a, i.f.b);
        // if (i.g.a)
        //     printf(" (%2lld,%5lld)", i.g.a, i.g.b);
        // printf("\n");
    }

    // Part 1
    x = 2026;
    for (int i = 0; i < N; ++i)
        x = fwd(instr + i, x);

    // fwd: y=x.fa+fb
    // bck: x=(y-fb)/fa = (y-fb)*fa
    //      fa=-1 => swap(y0,y1)

    // 11: a = +a + -359
    // [2026,2026] -> [2385,2385]
    // 10: a = -a + 4769 if (-a +  2385) > 0
    // [2385,2385] -> [TODO]
    //     1. -a+2385>0  => <,2384] => [2385,>
    //     2. -a+2385<=0 => [2385,> => <,2384]

    //  9: a = +a +   -1 if (-a +  2384) > 0
    //  8: a = -a + 4765 if (-a +  2382) > 0
    //  7: a = +a +    1 if (+a + -2380) > 0
    //  6: a = -a + 4773 if (+a + -2385) > 0
    //  5: a = -a + 3937
    //  4: a = +a +   -8 if (+a + -1554) > 0
    //  3: a = +a +  513
    //  2: a = -a + 2109 if (+a + -1055) > 0
    //  1: a = -a + 1538
    //  0: a = +a +   48 if (-a +   460) > 0



#ifndef TIMER
    printf("%"PRId64"\n", x);  // ex.: 3545, input: 9201697943388
#else
}
    const double LOOPTIME = stoptimer_us();
    printf("%"PRId64"\n", x);
    fprintf(stderr, "Time: %.0f ns\n", LOOPTIME);  // 1000 loops: µs=ns
#endif
}
