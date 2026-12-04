#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// we're not in San Francisco anymore Terry
#define bool char
#define true 1
#define false 0

// (this finds smallest instruction set)
int parse_chunk(char *chunk, int chunk_len) {
  for (int candidate_len = 1; candidate_len <= chunk_len; candidate_len++) {
    char slot[chunk_len];
    memset(slot, 0, candidate_len);
    bool ok = true;
    for (int i = 0; i < chunk_len && ok; i++) {
      if (chunk[i] == '?')
        continue;
      int slot_idx = i % candidate_len;
      if (slot[slot_idx] == 0)
        slot[slot_idx] = chunk[i];
      else if (slot[slot_idx] != chunk[i])
        ok = false;
    }
    if (ok)
      return candidate_len;
  }
  return 0;
}

int main(void) {
  FILE *input = fopen("../input.txt", "r");

  // idk why I wrote this one to be input-agnostic lmao
  fseek(input, 0, SEEK_END);
  int size = ftell(input);
  fseek(input, 0, SEEK_SET);
  char *buffer = malloc(sizeof(char) * size);
  fread(buffer, sizeof(char), size, input);

  int total_instructions = 0;
  int chunk_len = 0;
  for (int i = 0; i < size; i++) {
    if (buffer[i] == '\n') {
      int min_instructions = parse_chunk(&buffer[i - chunk_len], chunk_len);
      if (min_instructions)
        total_instructions += min_instructions;
      else
        printf("Failed to find instruction length");
      chunk_len = 0;
    } else {
      chunk_len++;
    }
  }

  printf("Total newlined instructions: %d\n", total_instructions);

  char *flat_buffer = malloc(sizeof(char) * size);
  int flat_len = 0;
  for (int i = 0; i < size; i++) {
    if (buffer[i] != '\n' && buffer[i] != '\r') {
      flat_buffer[flat_len++] = buffer[i];
    }
  }

  int flat_total_instructions = parse_chunk(flat_buffer, flat_len);

  printf("Total non-newlined instructions: %d\n", flat_total_instructions);
}
