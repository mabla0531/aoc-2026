#include <stdio.h>

// I hate C sometimes
#define MIN(a, b) (((a) < (b)) ? (a) : (b))

#define WIDTH 141
#define HEIGHT 141

// also I decided to do snake case today to see if I still feel
int index_of(int row, int col) { return row * WIDTH + col; }

int main(void) {
  // I sure hope there won't be any fopens today
  // fopen factory
  char buffer[WIDTH * HEIGHT];
  FILE *file = fopen("../input.txt", "r");
  for (int i = 0; i < HEIGHT; i++) {
    fread(&buffer[i * WIDTH], sizeof(char), WIDTH, file);
    fseek(file, 1, SEEK_CUR); // skip those goofy \n's
  }

  int count = 0;
  for (int start = 0; start < WIDTH * HEIGHT; start++) {
    if (buffer[start] != '#')
      continue;

    int row = start / WIDTH;
    int col = start % WIDTH;

    for (int step_right = 1; step_right < WIDTH - col; step_right++) {
      if (step_right + row >= HEIGHT) {
        break;
      }

      // prevent step_down from going over the left or bottom borders
      int max_step_down = MIN(col, HEIGHT - 1 - row - step_right);

      for (int step_down = 0; step_down <= max_step_down; step_down++) {
        int first_edge_end = index_of(row + step_down, col + step_right);
        int second_edge_end = index_of(row + step_right, col - step_down);
        int opposite_corner = index_of(row + step_right + step_down,
                                       col + step_right - step_down);

        if (buffer[first_edge_end] == '#' && buffer[second_edge_end] == '#' &&
            buffer[opposite_corner] == '#') {
          count += 1;
        }
      }
    }
  }

  printf("Counted %d squares\n", count);

  return 0;
}
