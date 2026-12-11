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
 *     Macbook Pro 2024 (M4 4.4 GHz) : ex.: 146 ns, part 1: 30 ns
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

#define EXAMPLE 0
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

static int64_t min(const int64_t a, const int64_t b)
{
    return a < b ? a : b;
}

static int64_t max(const int64_t a, const int64_t b)
{
    return a > b ? a : b;
}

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

// fa=+1,ga=0:
//   y=x+fb
//   x=y-fb => [x0,x1]=[y0-fb,y1-fb]
// fa=-1,ga=0:
//   y=-x+fb
//   x=-y+fb => [x0,x1]=[-y1+fb,-y0+fb]
// fa=+1,ga=+1:
//   y=x+fb and x+gb>0 => [y0-fb,y1-fb] and [-gb+1,...>
//     [x0,x1]=[max(y0-fb,-gb+1),y1-fb]
//   y=x and x+gb<=0 => [y0,y1] and <...,-gb]
//     [x0,x1]=[y0,min(y1,-gb)]
// fa=+1,ga=-1:
//   y=x+fb and -x+gb>0 => [y0-fb,y1-fb] and <...,gb-1]
//     [x0,x1]=[y0-fb,min(y1-fb,gb-1)]
//   y=x and -x+gb<=0 => [y0,y1] and [gb,...>
//     [x0,x1]=[max(y0,gb),y1]
// fa=-1,ga=+1:
//   y=-x+fb and x+gb>0 => [-y1+fb,-y0+fb] and [-gb+1,...>
//     [x0,x1]=[max(-y1+fb,-gb+1),-y0+fb]
//   y=x and x+gb<=0 => [y0,y1] and <...,-gb]
//     [x0,x1]=[y0,min(y1,-gb)]
// fa=-1,ga=-1:
//   y=-x+fb and -x+gb>0 => [-y1+fb,-y0+fb] and <...,gb-1]
//     [x0,x1]=[-y1+fb,min(-y0+fb,gb-1)]
//   y=x and -x+gb<=0 => [y0,y1] and [gb,...>
//     [x0,x1]=[max(y0,gb),y1]
static int64_t bck(const int64_t y0, const int64_t y1, const int ii)
{
    if (y0 > y1)
        return 0;
    if (!ii)
        return y1 - y0 + 1;
    const Vec *const f = &(instr + ii - 1)->f;
    const Vec *const g = &(instr + ii - 1)->g;
    if (g->a == 0) {
        if (f->a > 0)
            return bck(y0 - f->b, y1 - f->b, ii - 1);  // fa=+1,ga=0
        return bck(f->b - y1, f->b - y0, ii - 1);  // fa=-1,ga=0
    }
    if (g->a > 0) {
        const int64_t c = bck(y0, min(y1, -g->b), ii - 1);
        if (f->a > 0)
            return c + bck(max(y0 - f->b, 1 - g->b), y1 - f->b, ii - 1);  // fa=+1,ga=+1
        return c + bck(max(f->b - y1, 1 - g->b), f->b - y0, ii - 1);  // fa=-1,ga=+1
    }
    const int64_t c = bck(max(y0, g->b), y1, ii - 1);
    if (f->a > 0)
        return c + bck(y0 - f->b, min(y1 - f->b, g->b - 1), ii - 1);  // fa=+1,ga=-1
    return c + bck(f->b - y1, min(f->b - y0, g->b - 1), ii - 1);  // fa=-1,ga=-1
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

    int64_t part1, part2;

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
    }

    part1 = 2026;
    for (int i = 0; i < N; ++i)
        part1 = fwd(instr + i, part1);
    part2 = bck(2026, 2026, N);

#ifndef TIMER
    printf("%"PRId64"\n%"PRId64"\n", part1, part2);  // ex.: 3545 40, input: 9201697943388 ?
#else
}
    const double LOOPTIME = stoptimer_us();
    printf("%"PRId64"\n%"PRId64"\n", part1, part2);
    fprintf(stderr, "Time: %.0f ns\n", LOOPTIME);  // 1000 loops: µs=ns
#endif
}
