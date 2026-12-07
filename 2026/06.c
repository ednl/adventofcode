/**
 * Advent of Code 2026
 * Day 6: ?
 * https://adventofcode.com/2026/day/6
 * By: E. Dronkert https://github.com/ednl
 *
 * Compile:
 *     cc -std=c17 -Wall -Wextra -pedantic 06.c
 * Enable timer:
 *     cc -O3 -march=native -mtune=native -DTIMER ../startstoptimer.c 06.c
 * Get minimum runtime from timer output in bash:
 *     m=99999999;for((i=0;i<20000;++i));do t=$(./a.out 2>&1 1>/dev/null|awk '{print $2}');((t<m))&&m=$t&&echo "$m ($i)";done
 * Minimum runtime measurements:
 *     Macbook Pro 2024 (M4 4.4 GHz) : ? µs
 *     Mac Mini 2020 (M1 3.2 GHz)    : ? µs
 *     Raspberry Pi 5 (2.4 GHz)      : ? µs
 */

#include <stdio.h>
#include <unistd.h>  // isatty, fileno
#include <stdlib.h>  // qsort
#include <stdint.h>  // int16_t
#include <stdbool.h>
#ifdef TIMER
    #include "../startstoptimer.h"
#endif

#define FNAME "../aocinput/2026-06-input.txt"
#define FSIZE (3U<<13)  // 24576, needed for my input: 21020
#define N 41
#define M (N * N)

typedef struct node {
    int16_t len, id, nb[4];
    // bool fix[4];
} Node;

static char input[FSIZE];
static Node node[M];
static Node *nodebyid[M];
static int16_t grid[N][N];

static int readnum(const char **s)
{
    int x = 0;
    while (**s >= '0')
        x = x * 10 + (*(*s)++ & 15);
    return x < M ? x : 0;  // 2026 -> 0
}

// Sort nodes by nb count
static int cmp(const void *p, const void *q)
{
    const Node *a = p;
    const Node *b = q;
    if (a->len < b->len) return -1;
    if (a->len > b->len) return  1;
    // if (a->id < b->id) return -1;
    // if (a->id > b->id) return  1;
    return 0;
}

// static int common(const int id1, const int id2, const int avoid)
// {
//     const Node *const a = nodebyid[id1];
//     const Node *const b = nodebyid[id2];
//     for (int i = 0; i < a->len; ++i) {
//         // if (a->fix[i])
//         //     continue;
//         for (int j = 0; j < b->len; ++j) {
//             // if (b->fix[j])
//             //     continue;
//             if (a->nb[i] == b->nb[j] && a->nb[i] != avoid)
//                 return a->nb[i];
//         }
//     }
//     return -1;
// }

static void show(const unsigned id)
{
    const Node *const n = nodebyid[id];
    printf("%4ld: %4d [%4d", n - node, n->id, n->nb[0]);
    for (int i = 1; i < n->len; ++i)
        printf(" %4d", n->nb[i]);
    printf("]\n");
}

// Find free neighbour in direction dir=0..3 = N,W,E,S
// static int findfree(const int i, const int j, const int dir)
// {
//     bool chk[4] = {i > 0, j > 0, j < M - 1, i < M - 1};  // N,W,E,S
//     chk[dir] = false;
//     const int nb[4] = {
//         chk[0] ? grid[i-1][j] : -1,
//         chk[1] ? grid[i][j-1] : -1,
//         chk[2] ? grid[i][j+1] : -1,
//         chk[3] ? grid[i+1][j] : -1};
//     const Node *const a = nodebyid[grid[i][j]];
//     for (int k = 0; k < a->len; ++k) {
//         const int id = a->nb[k];
//         //
//     }
//     //
// }

int main(void)
{
    if (isatty(fileno(stdin))) {
        FILE *f = fopen(FNAME, "rb");
        if (!f) { fputs("File not found: "FNAME"\n", stderr); return 1; }
        fread(input, 1, sizeof input, f);  // read single bytes until EOF
        fclose(f);
    } else
        // Read input or example file from pipe or redirected stdin
        fread(input, 1, sizeof input, stdin);  // read single bytes until EOF

    // int part1, part2;

#ifdef TIMER
starttimer();
for (int TIMERLOOP = 0; TIMERLOOP < 1000; ++TIMERLOOP) {
#endif

    for (const char *s = input; *s; ) {
        const int a = readnum(&s);
        node[a].id = a;
        while (*s++ != '\n') {
            const int b = readnum(&s);
            node[b].id = b;
            node[a].nb[node[a].len++] = b;
            node[b].nb[node[b].len++] = a;
        }
    }

    qsort(node, M, sizeof *node, cmp);
    for (int i = 0; i < M; ++i)
        nodebyid[node[i].id] = &node[i];

    show(node[0].id);
    show(node[0].nb[0]);
    show(node[0].nb[1]);
    printf("\n");

    grid[0][0] = node[0].id;
    grid[0][1] = node[0].nb[0];
    grid[1][0] = node[0].nb[1];

    //  |0 1 2 3
    // -+-+-+-+-
    // 0| # # y .
    // 1| # x . .
    // 2| z . . .
    // 3| . . . .
    for (int i = 0; i < 1; ++i) {
        for (int j = 1; j < N - 1; ++j) {
            grid[i + 1][j] = common(grid[i][j], grid[i + 1][j - 1], grid[i][j - 1]);  // x
            const Node *const n = nodebyid[grid[i][j]];
            for (int k = 0; k < n->len; ++k) {
                const int nb = n->nb[k];
                if (nb != grid[i][j - 1] && nb != grid[i + 1][j]) {
                    grid[i][j + 1] = nb;  // y
                    break;
                }
            }
        }
        grid[i + 1][M - 1] = common(grid[i][M - 1], grid[i + 1][M - 2], grid[i][M - 2]);  // last x
    }

    for (int i = 0; i < 3; ++i) {
        for (int j = 0; j < N; ++j)
            printf(" %4d", grid[i][j]);
        printf("\n");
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
