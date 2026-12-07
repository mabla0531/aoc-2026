#include "../../vec.h"

#include <math.h>
#include <stdbool.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAP_CAP 65535
#define EPS 1e-10L

unsigned long stupid_hasher(char *s) {
  unsigned short h = 0;

  while (*s)
    h = h * 31 + *s++;

  return h;
}

enum RelationKind { Between, At, From };

typedef struct Relation {
  enum RelationKind kind;
  int n1;
  int n2;
  char *source;
  char *source2;
} Relation;

impl_vec(Relation, RelationVec);

typedef struct Point {
  long double x;
  long double y;
} Point;

typedef struct HMEntry {
  char *key;
  RelationVec value;
  bool resolved;
  Point point;
  size_t index;
} HMEntry;

typedef struct HashMap {
  HMEntry entries[MAP_CAP];
} HashMap;

bool hm_insert(HashMap *map, char *key, RelationVec value) {
  size_t idx = stupid_hasher(key) % MAP_CAP;

  for (size_t i = 0; i < MAP_CAP; i++) {
    HMEntry *e = &map->entries[idx];

    if (!e->key || strcmp(e->key, key) == 0) {
      e->key = key;
      e->value = value;
      return true;
    }

    idx = (idx + 1) % MAP_CAP;
  }

  return false;
}

HMEntry *hm_get(HashMap *map, char *key) {
  size_t idx = stupid_hasher(key) % MAP_CAP;

  for (size_t i = 0; i < MAP_CAP; i++) {
    HMEntry *e = &map->entries[idx];

    if (!e->key)
      return NULL;

    if (strcmp(e->key, key) == 0)
      return e;

    idx = (idx + 1) % MAP_CAP;
  }

  return NULL;
}

HashMap *hm_init(void) { return calloc(1, sizeof(HashMap)); }

char *copy_string(const char *s) {
  size_t len = strlen(s) + 1;
  char *copy = malloc(len);

  if (copy)
    memcpy(copy, s, len);

  return copy;
}

HMEntry *hm_ensure(HashMap *map, char *key) {
  HMEntry *entry = hm_get(map, key);

  if (entry)
    return entry;

  RelationVec *vec = RelationVec_init();
  char *owned_key = copy_string(key);

  if (!vec || !owned_key || !hm_insert(map, owned_key, *vec)) {
    fprintf(stderr, "Failed to insert %s\n", key);
    exit(1);
  }

  free(vec);

  return hm_get(map, key);
}

void add_relation(HashMap *map, char *key, Relation rel) {
  HMEntry *entry = hm_ensure(map, key);

  if (rel.kind != At)
    hm_ensure(map, rel.source);

  if (rel.kind == Between)
    hm_ensure(map, rel.source2);

  RelationVec_push(&entry->value, rel);
}

void solve(HashMap *map) {
  size_t n = 0;
  size_t m = 0;

  for (size_t i = 0; i < MAP_CAP; i++) {
    HMEntry *entry = &map->entries[i];

    if (!entry->key)
      continue;

    entry->index = n++;
    m += entry->value.len;
  }

  size_t width = n + 2;

  long double *matrix = calloc(m * width, sizeof(long double));
  size_t *pivot_col = malloc(n * sizeof(size_t));

  if (!matrix || !pivot_col) {
    fprintf(stderr, "Failed to allocate matrix\n");
    exit(1);
  }

#define A(r, c) matrix[(r) * width + (c)]

  size_t row = 0;

  for (size_t i = 0; i < MAP_CAP; i++) {
    HMEntry *target = &map->entries[i];

    if (!target->key)
      continue;

    for (size_t j = 0; j < target->value.len; j++) {
      Relation *rel = &target->value.data[j];

      size_t t = target->index;

      switch (rel->kind) {
      case At:
        A(row, t) = 1;
        A(row, n) = rel->n1;
        A(row, n + 1) = rel->n2;
        break;

      case From: {
        HMEntry *source = hm_get(map, rel->source);

        A(row, t) += 1;
        A(row, source->index) -= 1;

        A(row, n) = rel->n1;
        A(row, n + 1) = rel->n2;
        break;
      }

      case Between: {
        HMEntry *a = hm_get(map, rel->source);
        HMEntry *b = hm_get(map, rel->source2);

        A(row, t) += 2;
        A(row, a->index) -= 1;
        A(row, b->index) -= 1;
        break;
      }
      }

      row++;
    }
  }

  size_t rank = 0;

  for (size_t col = 0; col < n && rank < m; col++) {
    size_t pivot = rank;

    for (size_t r = rank + 1; r < m; r++) {
      if (fabsl(A(r, col)) > fabsl(A(pivot, col)))
        pivot = r;
    }

    if (fabsl(A(pivot, col)) < EPS)
      continue;

    if (pivot != rank) {
      for (size_t c = col; c < width; c++) {
        long double temp = A(rank, c);
        A(rank, c) = A(pivot, c);
        A(pivot, c) = temp;
      }
    }

    long double divisor = A(rank, col);

    for (size_t c = col; c < width; c++)
      A(rank, c) /= divisor;

    for (size_t r = 0; r < m; r++) {
      if (r == rank)
        continue;

      long double factor = A(r, col);

      if (fabsl(factor) < EPS)
        continue;

      for (size_t c = col; c < width; c++)
        A(r, c) -= factor * A(rank, c);
    }

    pivot_col[rank] = col;
    rank++;
  }

  for (size_t r = rank; r < m; r++) {
    if (fabsl(A(r, n)) > EPS || fabsl(A(r, n + 1)) > EPS) {
      fprintf(stderr, "Inconsistent location instructions\n");
      free(matrix);
      free(pivot_col);
      return;
    }
  }

  for (size_t r = 0; r < rank; r++) {
    size_t col = pivot_col[r];
    bool unique = true;

    for (size_t c = 0; c < n; c++) {
      if (c == col)
        continue;

      bool is_pivot = false;

      for (size_t p = 0; p < rank; p++) {
        if (pivot_col[p] == c) {
          is_pivot = true;
          break;
        }
      }

      if (!is_pivot && fabsl(A(r, c)) > EPS) {
        unique = false;
        break;
      }
    }

    if (!unique)
      continue;

    for (size_t i = 0; i < MAP_CAP; i++) {
      HMEntry *entry = &map->entries[i];

      if (!entry->key || entry->index != col)
        continue;

      entry->point = (Point){A(r, n), A(r, n + 1)};

      entry->resolved = true;
      break;
    }
  }

  printf("Resolved system rank: %zu / %zu\n", rank, n);

  free(matrix);
  free(pivot_col);

#undef A
}

int main(void) {
  FILE *input = fopen("../input.txt", "r");

  if (!input) {
    perror("fopen");
    return 1;
  }

  HashMap *relation_map = hm_init();

  char line[256];

  while (fgets(line, sizeof(line), input)) {
    char key[32];
    char source[32];
    char source2[32];

    int x, y;

    Relation rel = {0};

    if (sscanf(line, "%31s is at %d,%d", key, &x, &y) == 3) {

      rel.kind = At;
      rel.n1 = x;
      rel.n2 = y;

    } else if (sscanf(line, "%31s is between %31s and %31s", key, source,
                      source2) == 3) {

      rel.kind = Between;
      rel.source = copy_string(source);
      rel.source2 = copy_string(source2);

    } else if (sscanf(line, "%31s is %d,%d from %31s", key, &x, &y, source) ==
               4) {

      rel.kind = From;
      rel.n1 = x;
      rel.n2 = y;
      rel.source = copy_string(source);

    } else {
      fprintf(stderr, "Invalid instruction: %s", line);
      continue;
    }

    add_relation(relation_map, key, rel);
  }

  fclose(input);

  solve(relation_map);

  HMEntry *shovel = hm_get(relation_map, "SHOVEL");
  HMEntry *x = hm_get(relation_map, "X");

  if (shovel && shovel->resolved)
    printf("SHOVEL: %.0Lf,%.0Lf\n", shovel->point.x, shovel->point.y);
  else
    printf("Could not resolve SHOVEL\n");

  if (x && x->resolved)
    printf("X: %.0Lf,%.0Lf\n", x->point.x, x->point.y);
  else
    printf("Could not resolve X\n");

  return 0;
}
