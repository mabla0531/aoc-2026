#include "../../vec.h"
#include <stdio.h>

static int dA[10000];
static int dB[10000];
static int dC[10000];
static int width;
static int height;

typedef struct Point {
    int x;
    int y;
} Point;

Point grid_pos(int n) {
    int x = (dA[n] - dB[n] + width) / 2;
    int y = dA[n] - x;
    return (Point){x, y};
}

impl_vec(IntVec, IntVecVec);

void bfs(IntVec** associations, int start, int* distance) {
    int queue[10000];
    for (int i = 0; i < 10000; i++)
        distance[i] = -1;

    int head = 0;
    int tail = 0;
    queue[tail++] = start;
    distance[start] = 0;

    while (head < tail) {
        int current = queue[head++];
        for (int i = 0; i < associations[current]->len; i++) {
            int next = associations[current]->data[i];
            if (distance[next] == -1) {
                distance[next] = distance[current] + 1;
                queue[tail++] = next;
            }
        }
    }
}

int get_eccentricity(IntVec** associations, int start) {
    static int set[10000];
    bfs(associations, start, set);
    int max = 0;
    for (int i = 0; i < 10000; i++)
        if (set[i] > max)
            max = set[i];
    return max;
}

int manhattan(Point a, Point b) { return abs(a.x - b.x) + abs(a.y - b.y); }

int main(void) {
    FILE* input = fopen("../input.txt", "r");

    IntVec* associations[10000];
    for (int i = 0; i < 10000; i++) {
        associations[i] = IntVec_init();
    }

    char fread_buf[1] = {0};
    int num_buffer = 0;
    int index_buffer = 0;
    while (fread(&fread_buf, sizeof(char), 1, input)) {
        if (fread_buf[0] == '-') {
            index_buffer = num_buffer;
            num_buffer = 0;
        } else if (fread_buf[0] == ',' || fread_buf[0] == '\n') {
            if (index_buffer != num_buffer &&
                !IntVec_contains(associations[index_buffer], num_buffer)) {
                IntVec_push(associations[index_buffer], num_buffer);
                IntVec_push(associations[num_buffer], index_buffer);
            }
            num_buffer = 0;
        } else if (fread_buf[0] == '\r') {
            // skip
        } else { // doesn't not look like an num, doesn't not quack like a
                 // num...
            num_buffer *= 10;
            num_buffer += fread_buf[0] - '0';
        }
    }

    int best_id = -1;
    int best_eccentricity = 10000;
    for (int id = 0; id < 10000; id++) {
        if (associations[id]->len == 0)
            continue;
        int e = get_eccentricity(associations, id);
        if (e < best_eccentricity) {
            best_eccentricity = e;
            best_id = id;
        }
    }

    printf("Center light is %d\n", best_id);

    int corners[4];
    int corner_idx = 0;
    for (int id = 0; id < 10000; id++) {
        if (associations[id]->len == 2) {
            if (corner_idx < 4)
                corners[corner_idx] = id;
            corner_idx++;
        }
    }

    bfs(associations, corners[0], dA);
    int o = 1;
    for (int k = 2; k < 4; k++)
        if (dA[corners[k]] > dA[corners[o]])
            o = k;
    int B = -1, C = -1;
    for (int k = 1; k < 4; k++) {
        if (k == o)
            continue;
        if (B == -1)
            B = corners[k];
        else
            C = corners[k];
    }
    width = dA[B];
    height = dA[C];
    bfs(associations, B, dB);
    bfs(associations, C, dC);

    int target = 2026;
    Point t = grid_pos(target);
    Point anchors[3] = {{47, 30}, {29, 59}, {56, 35}};
    Point g1 = grid_pos(1), g2 = grid_pos(2), g3 = grid_pos(3);
    Point g[3] = {g1, g2, g3};

    Point result = {0, 0};
    for (int swap = 0; swap < 2; swap++) {
        for (int sx = -1; sx <= 1; sx += 2) {
            for (int sy = -1; sy <= 1; sy += 2) {
                Point m[3];
                for (int i = 0; i < 3; i++) {
                    int u = swap ? g[i].y : g[i].x;
                    int v = swap ? g[i].x : g[i].y;
                    m[i] = (Point){u * sx, v * sy};
                }
                int ox = anchors[0].x - m[0].x;
                int oy = anchors[0].y - m[0].y;
                if (m[1].x + ox != anchors[1].x || m[1].y + oy != anchors[1].y)
                    continue;
                if (m[2].x + ox != anchors[2].x || m[2].y + oy != anchors[2].y)
                    continue;

                int u = swap ? t.y : t.x;
                int v = swap ? t.x : t.y;
                result = (Point){u * sx + ox, v * sy + oy};
            }
        }
    }

    printf("Light %d is at %d, %d\n", target, result.x, result.y);
}
