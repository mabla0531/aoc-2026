#include "../../vec.h"
#include <math.h>
#include <stdio.h>
#include <string.h>

char at(unsigned long long segment_start, const char *seed, int seed_len) {
  while (segment_start >= seed_len) {
    unsigned long long step =
        (unsigned long long)sqrt(2.0 * (double)(segment_start - seed_len));
    while (seed_len + step * (step + 1) / 2 <= segment_start)
      step++;
    while (step > 1 && seed_len + (step - 1) * step / 2 > segment_start)
      step--;

    unsigned long long offset =
        segment_start - (seed_len + (step - 1) * step / 2);
    segment_start = 2 * step - 2 - offset;
  }
  return seed[segment_start];
}

int main(void) {
  char *seed = "wjckrnfd";
  int seed_len = strlen(seed);
  unsigned long long pwd_start = 100000000000000ULL + 1676 - 1;
  int pwd_len = 16;

  int start = 0;
  int step_len = 1;

  for (unsigned long long i = 0; i < pwd_len; i++) {
    putchar(at(pwd_start + i, seed, seed_len));
  }

  putchar('\n');

  return 0;
}
