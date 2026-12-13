/**
 * Advent of Code 2021
 * Day 4: Giant Squid
 * https://adventofcode.com/2021/day/4
 * By: E. Dronkert https://github.com/ednl
 * Algorithm: /u/theMachine0094 | https://redd.it/1yjqys2
 *
 * Compile:
 *     cc -std=c17 -Wall -Wextra -pedantic 04alt.c
 * Enable timer:
 *     cc -O3 -march=native -mtune=native -DTIMER ../startstoptimer.c 04alt.c
 * Get minimum runtime from timer output in bash:
 *     m=99999999;for((i=0;i<20000;++i));do t=$(./a.out 2>&1 1>/dev/null|awk '{print $2}');((t<m))&&m=$t&&echo "$m ($i)";done
 * Minimum runtime measurements:
 *     Macbook Pro 2024 (M4 4.4 GHz) : 0.95 µs
 *     Mac Mini 2020 (M1 3.2 GHz)    : ? µs
 *     Raspberry Pi 5 (2.4 GHz)      : ? µs
 */

#include <stdio.h>
#include <unistd.h>  // isatty, fileno
#ifdef TIMER
    #include "../startstoptimer.h"
#endif

#define FNAME "../aocinput/2021-04-input.txt"
#define FSIZE (1<<13)  // 8192, needed for my input: 7890
#define N 100  // 100 numbers drawn (0..99), 100 bingo cards
#define M 5    // 5x5 numbers per bingo card

typedef unsigned int u32;

static char input[FSIZE];
static u32 draw_n[N];  // numbers drawn in order
static u32 draw_i[N];  // order drawn by number (index)
static u32 card_n[N][M][M];  // numbers on cards
static u32 card_i[N][M][M];  // order of numbers (index)

// Sum of numbers that have not been drawn yet, times the last number drawn
static u32 score(const u32 k, const u32 b)
{
    u32 sum = 0;
    for (u32 i = 0; i < M; ++i)
        for (u32 j = 0; j < M; ++j)
            sum += card_i[k][i][j] > b ? card_n[k][i][j] : 0;
    return sum * draw_n[b];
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

    u32 part1, part2;

#ifdef TIMER
starttimer();
for (u32 TIMERLOOP = 0; TIMERLOOP < 1000; ++TIMERLOOP) {
#endif

    // Parse
    const char *s = input;
    for (u32 i = 0; i < N; ++s, ++i) {
        u32 n = 0;
        while (*s >= '0')
            n = n * 10 + (*s++ & 15);
        draw_n[i] = n;
        draw_i[n] = i;
    }
    for (u32 k = 0; k < N; ++k) {  // cards
        s++;  // skip empty line
        for (u32 i = 0; i < M; ++i)
            for (u32 j = 0; j < M; s += 3, ++j) {
                const u32 n = (*s & 15) * 10 + (*(s + 1) & 15);
                card_n[k][i][j] = n;
                card_i[k][i][j] = draw_i[n];
            }
    }

    // Find first and last bingo
    u32 k1 = 0, k2 = 0;  // card numbers that have first and last bingo (=parts 1 and 2)
    u32 b1 = N, b2 = 0;  // bingo after this many numbers called (parts 1 and 2)
    for (u32 k = 0; k < N; ++k) {  // cards
        u32 bingo = N;  // current card has bingo after this many numbers called
        u32 col[M] = {0};  // column is complete after this many numbers called
        for (u32 i = 0; i < M; ++i) {
            u32 row = 0;  // row is complete after this many numbers called
            for (u32 j = 0; j < M; ++j) {
                const u32 ix = card_i[k][i][j];
                if (ix > col[j]) col[j] = ix;  // col completed after last number
                if (ix > row   ) row    = ix;  // row completed after last number
            }
            if (row < bingo)
                bingo = row;  // first completed row
        }
        for (u32 j = 0; j < M; ++j)
            if (col[j] < bingo)
                bingo = col[j];  // first completed column
        if (bingo < b1) {
            b1 = bingo;  // this card is the first to have bingo
            k1 = k;      // card number
        }
        if (bingo > b2) {
            b2 = bingo;  // this card is the last to have bingo
            k2 = k;      // card number
        }
    }

    // Scores
    part1 = score(k1, b1);
    part2 = score(k2, b2);

#ifndef TIMER
    // Part 1: 28082
    // Part 2: 8224
    printf("%u\n%u\n", part1, part2);
#else
}
    const double LOOPTIME = stoptimer_us();
    printf("%u\n%u\n", part1, part2);
    fprintf(stderr, "Time: %.0f ns\n", LOOPTIME);  // 1000 loops: µs=ns
#endif
}
