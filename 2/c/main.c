#include <stddef.h>
#include <stdio.h>
#include <stdlib.h>

#define R 0
#define O 1
#define Y 2
#define G 3
#define B 4
#define V 5

int char_to_idx(char val) {
    switch (val) {
    case 'r':
        return R;
    case 'o':
        return O;
    case 'y':
        return Y;
    case 'g':
        return G;
    case 'b':
        return B;
    case 'v':
        return V;
    default:
        return 0;
    }
}

int cmp_instructions(const void* l, const void* r) {
    return *(char*)l - *(char*)r;
}

// Side note, my personal input has zero b's in it lmao
// I wonder if everyone else experienced that too
int main(void) {
    FILE* input = fopen("../input.txt", "r");
    char* instructions = malloc(sizeof(char) * 1012);
    fread(instructions, sizeof(char), 1012, input);

    // convert all instructions to their numeric
    for (int i = 0; i < 1012; i++) {
        instructions[i] = char_to_idx(instructions[i]);
    }

    size_t travelDistance = 0;
    int prevInstruction = R; // start at R
    for (int i = 0; i < 1012; i++) {
        int stepAmount = instructions[i] - prevInstruction;
        if (stepAmount < 1)
            stepAmount += 6; // turn negatives into teleportation
        travelDistance += stepAmount;
        prevInstruction = instructions[i];
    }

    printf("Unoptimized program traveled %lu\n", travelDistance);

    size_t instructionCounts[6] = {0};
    for (int i = 0; i < 1012; i++) {
        instructionCounts[instructions[i]]++;
    }

    travelDistance = 0;
    prevInstruction = R; // start at R
    for (int i = 0; i < 1012; i++) {
        char best = 0;
        size_t bestDist = 0;
        for (int j = 0; j < 6; j++) {
            if (instructionCounts[j] == 0) {
                continue;
            }
            int dist = j - prevInstruction;
            if (dist < 1)
                dist += 6;
            if (dist > bestDist) {
                best = j;
                bestDist = dist;
            }
        }
        travelDistance += bestDist;
        prevInstruction = best;
        instructionCounts[best]--;
    }

    printf("Optimized program traveled %lu\n", travelDistance);
}
