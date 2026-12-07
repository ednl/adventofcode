/**
 * Advent of Code 2026
 * Day 7: Lava Flows
 * https://adventofcode.com/2026/day/7
 * By: E. Dronkert https://github.com/ednl
 *
 * Compile:
 *     cc -std=c17 -Wall -Wextra -pedantic 07.c
 * Enable timer:
 *     cc -O3 -march=native -mtune=native -DTIMER ../startstoptimer.c 07.c
 * Get minimum runtime from timer output in bash:
 *     m=99999999;for((i=0;i<20000;++i));do t=$(./a.out 2>&1 1>/dev/null|awk '{print $2}');((t<m))&&m=$t&&echo "$m ($i)";done
 * Minimum runtime measurements:
 *     Macbook Pro 2024 (M4 4.4 GHz) : ? µs
 *     Mac Mini 2020 (M1 3.2 GHz)    : ? µs
 *     Raspberry Pi 5 (2.4 GHz)      : ? µs
 */

#include <stdio.h>
#include <unistd.h>  // isatty, fileno
#include <stdint.h>
#include <stdbool.h>
#ifdef TIMER
    // #include <string.h>  // memset
    #include "../startstoptimer.h"
#endif

#define FNAME "../aocinput/2026-07-input.txt"
#define FSIZE (3U<<13)  // 24576, needed for my input: 22484

static char input[FSIZE];

typedef struct vec {
    int x, y;
} Vec;
typedef Vec (*Fun)(const Vec, const Vec);
typedef struct loc {
    char name[8];
    Vec pos, from;
    Fun fun;
    Loc *a, *b;
    bool done;
} Loc;

static Vec add(const Vec a, const Vec b)
{
    return (Vec){a.x + b.x, a.y + b.y};
}

static Vec sub(const Vec a, const Vec b)
{
    return (Vec){a.x - b.x, a.y - b.y};
}

static Vec half(const Vec a)
{
    return (Vec){a.x / 2, a.y / 2};
}

static Vec between(const Vec a, const Vec b)
{
    return add(a, half(sub(b, a)));
}

static Vec left(const Vec a, const Vec b)
{
    return add(a, sub(a, b));
}

static Vec right(const Vec a, const Vec b)
{
    return add(b, sub(b, a));
}

static Vec eval(Loc *l)
{
    if (l->done)
        return l->pos;
    l->pos = l->fun(eval(l->a), l->b ? eval(l->b) : l->from);
    l->done = true;
    return l->pos;
}

// Fowler–Noll–Vo 32-bit hash function for null-terminated string, version 1a
// https://en.wikipedia.org/wiki/Fowler–Noll–Vo_hash_function
static uint32_t fnv1a32(const char *s)
{
    uint32_t h = 0x811c9dc5;
    while (*s != ' ') {
        h ^= *s++ & 255;
        h *= 0x01000193;
    }
    return h;
}

// Fowler–Noll–Vo 64-bit hash function for null-terminated string, version 1a
// https://en.wikipedia.org/wiki/Fowler–Noll–Vo_hash_function#FNV-1a_hash
static uint64_t fnv1a64(const char *s)
{
    uint64_t h = 0xcbf29ce484222325;
    while (*s != ' ') {
        h ^= *s++ & 255;
        h *= 0x100000001b3;
    }
    return h;
}

// static uint64_t hash64(const char *s)
// {
//     uint64_t h = 0x100;
//     while (*s != ' ') {
//         h ^= *s++;
//         h *= 1111111111111111111;
//     }
//     return h;
// }

int main(void)
{
    if (isatty(fileno(stdin))) {
        FILE *f = fopen(FNAME, "rb");
        if (!f) { fputs("File not found: "FNAME"\n", stderr); return 1; }
        // fread(input, sizeof input, 1, f);  // read whole file at once
        fread(input, 1, sizeof input, f);  // read single bytes until EOF
        fclose(f);
    } else
        // Read input or example file from pipe or redirected stdin
        fread(input, 1, sizeof input, stdin);  // read single bytes until EOF

    // unsigned part1, part2;

#ifdef TIMER
starttimer();
for (int TIMERLOOP = 0; TIMERLOOP < 1000; ++TIMERLOOP) {
    // memset(data, 0, sizeof data);
#endif

    // Ax=b
    // "i is at c"            => i=c      => A[r,i]=1                     b[r]=c
    // "i is c from j"        => i-j=c    => A[r,i]=1 A[r,j]=-1           b[r]=c
    // "i is between j and k" => 2i-j-k=0 => A[r,i]=2 A[r,j]=-1 A[r,k]=-1 b[r]=0

    // 811 lines, 615 unique names
    // int i = 0;
    for (const char *s = input; *s; s++) {
        // printf("%llu\n", hash64(s) >> 48 & ((1U << 16) - 1));
        printf("%u\n", fnv1a_hash(s) & ((1U << 16) - 1));
        // printf("%u\n", fnv1a_hash(s) >> 16);
        while (*s != '\n')
            s++;
    }
    // part1 = 0;
    // TODO

    // part2 = 0;
    // TODO

#ifndef TIMER
    // printf("%u\n%u\n", part1, part2);  // ? ?
#else
}
    const double LOOPTIME = stoptimer_us();
    printf("%u\n%u\n", part1, part2);
    fprintf(stderr, "Time: %.0f ns\n", LOOPTIME);  // 1000 loops: µs=ns
#endif
}
