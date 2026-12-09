#include <stdbool.h>
#include <stdlib.h>

// can you tell I'm a Rust developer

// relatively small default cap since this might not be a crazy size
#define DEFAULT_CAPACITY 64

#define Vec(T)                                                                 \
  struct {                                                                     \
    T *data;                                                                   \
    size_t len;                                                                \
    size_t cap;                                                                \
  }

#define impl_init(T, Name)                                                     \
  static inline Name *Name##_init() {                                          \
    Name *res = malloc(sizeof(Name));                                          \
    res->data = malloc(sizeof(T) * DEFAULT_CAPACITY);                          \
    res->len = 0;                                                              \
    res->cap = DEFAULT_CAPACITY;                                               \
    return res;                                                                \
  }                                                                            \
  static inline Name *Name##_init_cap(size_t cap) {                            \
    Name *res = malloc(sizeof(Name));                                          \
    res->data = malloc(sizeof(T) * cap);                                       \
    res->len = 0;                                                              \
    res->cap = cap;                                                            \
    return res;                                                                \
  }

#define impl_push(T, Name)                                                     \
  static inline void Name##_push(Name *v, T value) {                           \
    if (v->len == v->cap) {                                                    \
      size_t cap = v->cap ? v->cap * 2 : 8;                                    \
      T *p = realloc(v->data, cap * sizeof(T));                                \
      if (!p)                                                                  \
        abort();                                                               \
      v->data = p;                                                             \
      v->cap = cap;                                                            \
    }                                                                          \
    v->data[v->len++] = value;                                                 \
  }

#define impl_pop(T, Name)                                                      \
  static inline T Name##_pop(Name *v) { return v->data[--v->len]; }

#define impl_get(T, Name)                                                      \
  /* nullable, implying out of range */                                        \
  static inline T *Name##_get(Name *v, size_t idx) {                           \
    if (idx >= v->len)                                                         \
      return NULL;                                                             \
    return &v->data[idx];                                                      \
  }

#define impl_first(T, Name)                                                    \
  static inline T *Name##_first(Name *v) {                                     \
    if (v->len > 0)                                                            \
      return &v->data[0];                                                      \
    return NULL;                                                               \
  }

#define impl_last(T, Name)                                                     \
  static inline T *Name##_last(Name *v) {                                      \
    if (v->len > 0)                                                            \
      return &v->data[v->len - 1];                                             \
    return NULL;                                                               \
  }

#define impl_empty(T, Name)                                                    \
  static inline bool Name##_empty(Name *v) { return v->len > 0; }

#define impl_contains(T, Name)                                                 \
  static inline bool Name##_contains(Name *v, T target) {                      \
    for (int i = 0; i < v->len; i++) {                                         \
      if (v->data[i] == target)                                                \
        return true;                                                           \
    }                                                                          \
    return false;                                                              \
  }

#define impl_vec(T, Name)                                                      \
  typedef Vec(T) Name;                                                         \
  impl_init(T, Name);                                                          \
  impl_push(T, Name);                                                          \
  impl_pop(T, Name);                                                           \
  impl_get(T, Name);                                                           \
  impl_first(T, Name);                                                         \
  impl_last(T, Name);                                                          \
  impl_empty(T, Name);

impl_vec(int, IntVec);
impl_vec(float, FloatVec);
impl_vec(char, CharVec);
impl_vec(char *, StringVec);
impl_vec(unsigned long, ULongVec);

impl_contains(int, IntVec);
impl_contains(float, FloatVec);
impl_contains(char, CharVec);
impl_contains(unsigned long, ULongVec);
