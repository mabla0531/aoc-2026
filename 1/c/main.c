#include <stdint.h>
#include <stdio.h>

int main(void) {
  FILE *inputFile = fopen("../input.txt", "r");
  // file is 2018 lines long and each number is 3 chars

  // BUT... since numbers can only be 3-digit, we can use the array index
  // as the "Hashmap" "Key"
  // who cares about 2000 bytes right?
  uint16_t counts[1000] = {0};

  char numChars[3];
  uint16_t currentNum = 0;
  for (size_t i = 0; i < 2018; i++) {
    fread(&numChars, sizeof(char), 3, inputFile);
    fseek(inputFile, 1, SEEK_CUR); // skip the \n
    currentNum = (numChars[0] - '0') * 100 + (numChars[1] - '0') * 10 +
                 (numChars[2] - '0');
    counts[currentNum]++;
  }

  size_t largest[3] = {0};
  size_t smallest[3] = {0};
  size_t largest_counts[3] = {0};
  size_t smallest_counts[3] = {SIZE_MAX, SIZE_MAX, SIZE_MAX};

  for (size_t i = 0; i < 1000; i++) {
    // skip entries that aren't populated
    if (counts[i] == 0)
      continue;

    // guard largest
    if (counts[i] > largest_counts[0]) {
      largest_counts[2] = largest_counts[1];
      largest[2] = largest[1];

      largest_counts[1] = largest_counts[0];
      largest[1] = largest[0];

      largest_counts[0] = counts[i];
      largest[0] = i;
    } else if (counts[i] > largest_counts[1]) {
      largest_counts[2] = largest_counts[1];
      largest[2] = largest[1];

      largest_counts[1] = counts[i];
      largest[1] = i;
    } else if (counts[i] > largest_counts[2]) {
      largest_counts[2] = counts[i];
      largest[2] = i;
    }

    // guard smallest
    if (counts[i] < smallest_counts[0]) {
      smallest_counts[2] = smallest_counts[1];
      smallest[2] = smallest[1];

      smallest_counts[1] = smallest_counts[0];
      smallest[1] = smallest[0];

      smallest_counts[0] = counts[i];
      smallest[0] = i;
    } else if (counts[i] < smallest_counts[1]) {
      smallest_counts[2] = smallest_counts[1];
      smallest[2] = smallest[1];

      smallest_counts[1] = counts[i];
      smallest[1] = i;
    } else if (counts[i] < smallest_counts[2]) {
      smallest_counts[2] = counts[i];
      smallest[2] = i;
    }
  }

  printf("Most common 3: %lu, %lu, %lu\n", largest[0], largest[1], largest[2]);
  printf("Least common 3: %lu, %lu, %lu\n", smallest[0], smallest[1],
         smallest[2]);
  printf("Largest 3 counts: %lu, %lu, %lu\n", largest_counts[0],
         largest_counts[1], largest_counts[2]);
  printf("Smallest 3 counts: %lu, %lu, %lu\n", smallest_counts[0],
         smallest_counts[1], smallest_counts[2]);

  printf("Most common 3 product: %lu\n", largest[0] * largest[1] * largest[2]);
  printf("Least common 3 product: %lu\n",
         smallest[0] * smallest[1] * smallest[2]);
  return 0;
}
