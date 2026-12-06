#include <stdlib.h>

// can you tell I'm a Rust developer

// relatively small default cap since this might not be a crazy size
#define DEFAULT_CAPACITY 64

#define Vec(T)                                                                 \
    struct {                                                                   \
        T* data;                                                               \
        size_t len;                                                            \
        size_t cap;                                                            \
    }

#define impl_init(T, Name)                                                     \
    static inline Name* Name##_init() {                                        \
        Name* res = malloc(sizeof(Name));                                      \
        res->data = malloc(sizeof(T) * DEFAULT_CAPACITY);                      \
        res->len = 0;                                                          \
        res->cap = DEFAULT_CAPACITY;                                           \
        return res;                                                            \
    }                                                                          \
    static inline Name* Name##_init_cap(size_t cap) {                          \
        Name* res = malloc(sizeof(Name));                                      \
        res->data = malloc(sizeof(T) * DEFAULT_CAPACITY);                      \
        res->len = 0;                                                          \
        res->cap = cap;                                                        \
        return res;                                                            \
    }

#define impl_push(T, Name)                                                     \
    static inline void Name##_push(Name* v, T value) {                         \
        if (v->len == v->cap) {                                                \
            size_t cap = v->cap ? v->cap * 2 : 8;                              \
            T* p = realloc(v->data, cap * sizeof(T));                          \
            if (!p)                                                            \
                abort();                                                       \
            v->data = p;                                                       \
            v->cap = cap;                                                      \
        }                                                                      \
        v->data[v->len++] = value;                                             \
    }

#define impl_pop(T, Name)                                                      \
    static inline T Name##_pop(Name* v) { return v->data[--v->len]; }

#define impl_get(T, Name)                                                      \
    /* nullable, implying out of range */                                      \
    static inline T* Name##_get(Name* v, size_t idx) {                         \
        if (idx >= v->len)                                                     \
            return NULL;                                                       \
        return &v->data[idx];                                                  \
    }

typedef Vec(int) IntVec;
typedef Vec(float) FloatVec;
typedef Vec(char) CharVec;
typedef Vec(char*) StringVec;

impl_init(int, IntVec);
impl_init(float, FloatVec);
impl_init(char, CharVec);
impl_init(char*, StringVec);

impl_push(int, IntVec);
impl_push(float, FloatVec);
impl_push(char, CharVec);
impl_push(char*, StringVec);

impl_pop(int, IntVec);
impl_pop(float, FloatVec);
impl_pop(char, CharVec);
impl_pop(char*, StringVec);

impl_get(int, IntVec);
impl_get(float, FloatVec);
impl_get(char, CharVec);
impl_get(char*, StringVec);
