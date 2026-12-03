/**
 * Advent of Code 2026
 * Day 3: Foggy Forest
 * https://adventofcode.com/2026/day/3
 * By: E. Dronkert https://github.com/ednl
 *
 * Compile:
 *     cc -std=c17 -Wall -Wextra -pedantic 03.c
 * Enable timer:
 *     cc -O3 -march=native -mtune=native -DTIMER ../startstoptimer.c 03.c
 * Test output with timer enabled:
 *     ./a.out | tail -n1
 * Get minimum runtime from timer output in bash:
 *     m=99999999;for((i=0;i<20000;++i));do t=$(./a.out 2>&1 1>/dev/null|awk '{print $2}');((t<m))&&m=$t&&echo "$m ($i)";done
 * Minimum runtime measurements:
 *     Macbook Pro 2024 (M4 4.4 GHz) : 1.15 ms
 *     Mac Mini 2020 (M1 3.2 GHz)    : 1.51 ms
 *     Raspberry Pi 5 (2.4 GHz)      : 2.89 ms
 */

#include <stdio.h>
#include <unistd.h>  // isatty, fileno
#include <stdint.h>
#ifdef TIMER
    #include "../startstoptimer.h"
#endif

#define FNAME "../aocinput/2026-03-input.txt"
#define N 141  // square grid dimensions
#define TREE (3<<9) // 1536, needed for my input: 1342

typedef struct vec {
    uint8_t x, y;
} Vec;

static char grid[N][N + 1];  // +newline
static Vec tree[TREE];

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

#ifdef TIMER
starttimer();
for (int TIMERLOOP = 0; TIMERLOOP < 1000; ++TIMERLOOP) {
#endif

    // t0 = tree[i] = (x,y)
    // t1 = tree[j] = (x+dx,y+dy) where dx>0 && dy>=0
    // => t2 = (x-dy,y+dx)
    //    t3 = (x+dx-dy,y+dy+dx)

    int part1 = 0, part2 = 0, n = 0;
    for (unsigned y = 0; y < N; ++y)
        for (unsigned x = 0; x < N; ++x)
            if (grid[y][x] == '#')
                tree[n++] = (Vec){x, y};
    for (int i = 0; i < n - 1; ++i)
        for (int j = i + 1; j < n; ++j)
            if (tree[i].x < tree[j].x) {
                const int dx = tree[j].x - tree[i].x;  // dx>0
                const int dy = tree[j].y - tree[i].y;  // i<j, so always dy>=0
                const int x = tree[i].x - dy;  // = (tree[i].x + tree[i].y) - tree[j].y
                const int y = tree[j].y + dx;  // = (tree[j].x + tree[j].y) + tree[i].x
                if (x >= 0 && y < N &&
                        grid[tree[i].y + dx][x] == '#' &&  // = (tree[i].x + tree[i].y) + tree[j].x
                        grid[y][tree[j].x - dy] == '#') {  // = (tree[j].x - tree[j].y) + tree[i].y
                    part1 += dy == 0;
                    part2++;
                }
            }
    printf("%u %u\n", part1, part2);  //  300 1219

#ifdef TIMER
}
fprintf(stderr, "Time: %.0f us\n", stoptimer_ms());  // 1000 loops: ms=µs
#endif
}
