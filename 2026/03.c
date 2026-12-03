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
 *     Macbook Pro 2024 (M4 4.4 GHz) : 2.14 ms
 *     Mac Mini 2020 (M1 3.2 GHz)    : ? ms
 *     Raspberry Pi 5 (2.4 GHz)      : ? ms
 */

#include <stdio.h>
#include <unistd.h>  // isatty, fileno
#ifdef TIMER
    #include "../startstoptimer.h"
#endif

#define FNAME "../aocinput/2026-03-input.txt"
#define N 141

static char grid[N][N + 1];  // +newline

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

    // Corners:
    //   g[i][j]
    //   g[i+r][j+c]
    //   g[i+c][j-r]
    //   g[i+r+c][j+c-r]
    // 1 <= c < min(N-i,N-j)
    // 0 <= r < min(j+1,N-(i+c))
    unsigned part1 = 0, part2 = 0;
    for (unsigned i = 0; i < N - 1; ++i)
        for (unsigned j = 0; j < N - 1; ++j)
            if (grid[i][j] == '#') {
                const unsigned clim = i > j ? N - i : N - j;
                for (unsigned c = 1; c < clim; ++c) {
                    // Part 1: r=0
                    part1 += grid[i][j + c] == '#' && grid[i + c][j] == '#' && grid[i + c][j + c] == '#';
                    // Part 2: r>0
                    const unsigned rlim = j < N - i - c ? j + 1 : N - i - c;
                    for (unsigned r = 1; r < rlim; ++r)
                        part2 += grid[i + r][j + c] == '#' && grid[i + c][j - r] == '#' && grid[i + r + c][j - r + c] == '#';
                }
            }
    printf("%u %u\n", part1, part1 + part2);  //  300 1219

#ifdef TIMER
}
fprintf(stderr, "Time: %.0f us\n", stoptimer_ms());  // 1000 loops: ms=µs
#endif
}
