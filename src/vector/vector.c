#include "../types.h"
#include <inttypes.h>
#include <malloc.h>

#define vec_declare(type, var_name)                                            \
    struct {                                                                   \
        usize len;                                                             \
        usize cap;                                                             \
        type *data;                                                            \
    } var_name

#define vec_push(vec, to_push)                                                 \
    {                                                                          \
        if (vec.len == vec.cap) {                                              \
            vec.cap *= 2;                                                      \
            vec.data = realloc(vec.data, vec.cap * sizeof(vec.data));          \
        }                                                                      \
        vec.data[vec.len++] = to_push;                                         \
    }

#define vec_init(vec)                                                          \
    vec.data = NULL;                                                           \
    vec.cap = 0;                                                               \
    vec.len = 0
