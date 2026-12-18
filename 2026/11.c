/**
 * Advent of Code 2026
 * Day 11: Sprawling Warehouse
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
 *     Macbook Pro 2024 (M4 4.4 GHz) : part1: 30 ns, part2: 15.8 ms
 *     Mac Mini 2020 (M1 3.2 GHz)    : ? µs
 *     Raspberry Pi 5 (2.4 GHz)      : ? µs
 */

#include <stdio.h>
#include <stdlib.h>    // qsort
#include <unistd.h>    // isatty, fileno
#include <stdint.h>    // int64_t
#include <inttypes.h>  // PRId64
#ifdef TIMER
    #include "../startstoptimer.h"
#endif

#define FNAME "../aocinput/2026-11-input.txt"
#define FSIZE (3<<11)  // 6144, needed for my input: 5245
#define N 176  // lines in input file
#define M (1<<17)  // 131072, needed for my input: 130360

typedef struct vec {
    int64_t a, b;
} Vec;

typedef struct instr {
    Vec f, g;
} Instr;

static char input[FSIZE];
static Instr instr[N];
static Vec range[M];  // interval range::a..range::b inclusive

static int cmp(const void *p, const void *q)
{
    const Vec *v = p;
    const Vec *w = q;
    if (v->a < w->a) return -1;
    if (v->a > w->a) return  1;
    if (v->b < w->b) return -1;
    if (v->b > w->b) return  1;
    return 0;
}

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

// static int64_t bck(const int64_t y0, const int64_t y1, const int ii)
// {
//     if (y0 > y1)
//         return 0;
//     if (!ii)
//         return y1 - y0 + 1;
//     const Vec *const f = &(instr + ii - 1)->f;
//     const Vec *const g = &(instr + ii - 1)->g;
//     if (g->a == 0) {
//         if (f->a > 0)
//             return bck(y0 - f->b, y1 - f->b, ii - 1);  // fa=+1,ga=0
//         return bck(f->b - y1, f->b - y0, ii - 1);  // fa=-1,ga=0
//     }
//     if (g->a > 0) {
//         const int64_t c = bck(y0, min(y1, -g->b), ii - 1);
//         if (f->a > 0)
//             return c + bck(max(y0 - f->b, 1 - g->b), y1 - f->b, ii - 1);  // fa=+1,ga=+1
//         return c + bck(max(f->b - y1, 1 - g->b), f->b - y0, ii - 1);  // fa=-1,ga=+1
//     }
//     const int64_t c = bck(max(y0, g->b), y1, ii - 1);
//     if (f->a > 0)
//         return c + bck(y0 - f->b, min(y1 - f->b, g->b - 1), ii - 1);  // fa=+1,ga=-1
//     return c + bck(f->b - y1, min(f->b - y0, g->b - 1), ii - 1);  // fa=-1,ga=-1
// }

// Merge ranges in-place in array 'r' of size 'len' which
// must already be sorted by lower bound (.a) ascending
// Remove empty ranges
// Range limits ::a and ::b are inclusive
// Return new length (index=0..len-1) of non-overlapping and non-touching ranges
static int mergeranges(Vec *const r, const int len)
{
    int i = 0, j = 0;
    while (j < len && r[j].a > r[j].b)
        j++;  // skip empty ranges from start
    if (j == len)
        return 0;
    if (j > 0)
        r[0] = r[j];
    while (++j < len) {
        while (j < len && r[j].a > r[j].b)
            j++;  // skip empty ranges in middle
        if (j == len)
            break;
        if (r[i].b >= r[j].b)      // fully contained?
            continue;              // skip j range
        if (r[i].b + 1 >= r[j].a)  // overlapping or touching?
            r[i].b = r[j].b;       // merge ranges
        else
            r[++i] = r[j];         // new i range
    }
    return i + 1;                  // new length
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
        if (*s == ' ') {  // restricted range?
            s += 8;
            i.g.a = *s - ('<' + 1);  // '<':-1, '>':+1
            s += 2;
            i.g.b = -i.g.a * readnum(&s);
        }  // else i.g.a=0
        instr[n] = i;
    }

    part1 = 2026;
    for (int i = 0; i < N; ++i)
        part1 = fwd(instr + i, part1);
    part2 = 0;
    // part2 = bck(2026, 2026, N);

    range[0] = (Vec){2026, 2026};
    int ranges = 1;
    for (int i = N - 1; i >= 0; --i) {
        const Vec *const f = &(instr + i)->f;
        const Vec *const g = &(instr + i)->g;
        const int curranges = ranges;
        for (int j = 0; j < curranges; ++j) {
            const int64_t y0 = range[j].a;
            const int64_t y1 = range[j].b;
            if (g->a == 0) {
                if (f->a > 0)
                    range[j] = (Vec){y0 - f->b, y1 - f->b};  // fa=+1,ga=0
                else
                    range[j] = (Vec){f->b - y1, f->b - y0};  // fa=-1,ga=0
            } else if (g->a > 0) {
                range[ranges++] = (Vec){y0, min(y1, -g->b)};
                if (f->a > 0)
                    range[j] = (Vec){max(y0 - f->b, 1 - g->b), y1 - f->b};  // fa=+1,ga=+1
                else
                    range[j] = (Vec){max(f->b - y1, 1 - g->b), f->b - y0};  // fa=-1,ga=+1
            } else {
                range[ranges++] = (Vec){max(y0, g->b), y1};
                if (f->a > 0)
                    range[j] = (Vec){y0 - f->b, min(y1 - f->b, g->b - 1)};  // fa=+1,ga=-1
                else
                    range[j] = (Vec){f->b - y1, min(f->b - y0, g->b - 1)};  // fa=-1,ga=-1
            }
        }
        qsort(range, ranges, sizeof *range, cmp);
        ranges = mergeranges(range, ranges);
    }
    part2 = 0;
    for (int i = 0; i < ranges; ++i)
        part2 += range[i].b - range[i].a + 1;

#ifndef TIMER
    printf("%"PRId64"\n%"PRId64"\n", part1, part2);  // 9201697943388 162176449077284
#else
}
    const double LOOPTIME = stoptimer_us();
    printf("%"PRId64"\n%"PRId64"\n", part1, part2);
    fprintf(stderr, "Time: %.0f ns\n", LOOPTIME);  // 1000 loops: µs=ns
#endif
}
