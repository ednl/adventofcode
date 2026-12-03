/**
 * Advent of Code 2026
 * Day 3: Foggy Forest
 * https://adventofcode.com/2026/day/3
 * By: E. Dronkert https://github.com/ednl
 *
 * Compile:
 *     cc -std=c17 -Wall -Wextra -pedantic 03alt.c
 * Enable timer:
 *     cc -O3 -march=native -mtune=native -DTIMER ../startstoptimer.c 03alt.c
 * Get minimum runtime from timer output in bash:
 *     m=99999999;for((i=0;i<20000;++i));do t=$(./a.out 2>&1 1>/dev/null|awk '{print $2}');((t<m))&&m=$t&&echo "$m ($i)";done
 * Minimum runtime measurements:
 *     Macbook Pro 2024 (M4 4.4 GHz) :  318 µs
 *     Mac Mini 2020 (M1 3.2 GHz)    :  710 µs
 *     Raspberry Pi 5 (2.4 GHz)      : 1424 µs
 */

#include <stdio.h>
#include <unistd.h>  // isatty, fileno
#include <stdint.h>
#ifdef TIMER
    #include "../startstoptimer.h"
#endif

#define FNAME "../aocinput/2026-03-input.txt"
#define N 141  // square grid dimension
#define M 24  // max trees per row, needed for my input: 20

static char grid[N][N + 1];  // +newline
static uint8_t tree[N][M];  // jagged array
static uint8_t len[N];

int main(void)
{
    if (isatty(fileno(stdin))) {
        // Read input file from disk
        FILE *f = fopen(FNAME, "rb");
        if (!f) { fputs("File not found: "FNAME"\n", stderr); return 1; }
        fread(grid, sizeof grid, 1, f);  // read whole file at once
        fclose(f);
    } else
        // Read input or example file from pipe or redirected stdin
        fread(grid, 1, sizeof grid, stdin);  // read single bytes until EOF

    int part1, part2;

#ifdef TIMER
starttimer();
for (int TIMERLOOP = 0; TIMERLOOP < 1000; ++TIMERLOOP) {
#endif

    // Find trees, store in ragged array per row
    for (int i = 0; i < N; ++i) {
        int n = 0;
        for (int j = 0; j < N; ++j)
            if (grid[i][j] == '#')
                tree[i][n++] = j;
        len[i] = n;
    }

    // Part 1: squares aligned with grid (cardinal/orthogonal)
    //
    // 0..1
    // ....
    // ....
    // 2..3
    //
    // 0: (x0, y0      )
    // 1: (x1, y0      )  where dx>0
    // 2: (x0, y0+x1-x0)
    // 3: (x1, y0+x1-x0)
    //
    // x0 < x1
    // y0+x1-x0 < N

    part1 = 0;
    for (int y0 = 0; y0 < N - 1; ++y0)
        for (int i = 0; i < len[y0] - 1; ++i) {
            const int x0 = tree[y0][i];
            const int tmp = y0 - x0;
            for (int j = i + 1; j < len[y0]; ++j) {
                const int x1 = tree[y0][j];  // i<j, so always x0<x1
                const int y1 = tmp + x1;
                if (y1 >= N)
                    break;  // no use looking further for larger x1
                part1 += grid[y1][x0] == '#' && grid[y1][x1] == '#';
            }
        }

    // Part 2: squares also at an angle
    //
    // .0...
    // ....1
    // .....
    // 2....
    // ...3.
    //
    // 0: (x0      , y0      )
    // 1: (x1      , y1      )  where dx>0 && dy>=0 (dy=0 is part 1)
    // 2: (x0+y0-y1, y0+x1-x0)
    // 3: (x1+y0-y1, y1+x1-x0)
    //
    // dx = x1-x0 >  0
    // dy = y1-y0 >= 0
    // x2 = x0-dy = x0+y0-y1 >= 0
    // y3 = y1+dx = y1+x1-x0 <  N

    part2 = part1;  // dy=0 is part 1
    for (int y0 = 0; y0 < N - 2; ++y0)  // at least 3 high (2 down from here)
        for (int i = 0; i < len[y0]; ++i) {
            const int x0 = tree[y0][i];
            const int tmp = x0 + y0;
            for (int y1 = y0 + 1; y1 < N - 1; ++y1) {  // dy>0, at least one more down
                const int x2 = tmp - y1;
                if (x2 < 0)
                    break;  // no use looking further for larger y1
                for (int j = len[y1] - 1; j >= 0; --j) {  // start with right-most on this row
                    const int x1 = tree[y1][j];
                    if (x1 <= x0)
                        break;  // no use looking further for smaller x1
                    const int y3 = y1 + x1 - x0;
                    if (y3 >= N)
                        continue;  // smaller x1 might make it fit so go to next
                    const int x3 = x1 + y0 - y1;
                    const int y2 = y0 + x1 - x0;
                    part2 += grid[y2][x2] == '#' && grid[y3][x3] == '#';
                }
            }
        }

#ifndef TIMER
    printf("%u\n%u\n", part1, part2);  // 300 1219
#else
}
    const double LOOPTIME = stoptimer_ms();
    printf("%u\n%u\n", part1, part2);
    fprintf(stderr, "Time: %.0f us\n", LOOPTIME);  // 1000 loops: ms=µs
#endif
}
