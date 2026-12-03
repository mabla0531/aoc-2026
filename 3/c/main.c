#include <stdio.h>

int main(void) {
  const int WIDTH = 141;
  const int HEIGHT = 141;

  // I sure hope there won't be any fopens today
  // fopen factory
  char buffer[WIDTH * HEIGHT];
  FILE *file = fopen("../input.txt", "r");
  for (int i = 0; i < HEIGHT; i++) {
    fread(&buffer[i * WIDTH], WIDTH, sizeof(char), file);
    fseek(file, 1, SEEK_CUR); // skip those goofy \n's
  }

  int count = 0;
  for (int start = 0; start < WIDTH * HEIGHT; start++) {
    if (buffer[start] != '#')
      continue;

    int row = start / WIDTH;
    int column = start % WIDTH;

    for (int step = 1; step < HEIGHT - row && step < WIDTH - column; step++) {
      if (buffer[start + step] == '#' && buffer[start + step * WIDTH] == '#' &&
          buffer[start + step * WIDTH + step] == '#') {
        count += 1;
      }
    }
  }

  printf("Counted %d squares\n", count);

  return 0;
}
