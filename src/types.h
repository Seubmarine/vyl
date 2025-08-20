#ifndef VYL_TYPES_H
#define VYL_TYPES_H

#include <stdbool.h>

typedef unsigned char u8;
typedef char i8;
typedef unsigned short u16;
typedef short i16;
typedef unsigned int u32;
typedef int i32;
typedef unsigned long u64;
typedef int i64;
typedef unsigned long usize;
typedef unsigned long isize;

#define ARRAY_DEFINE(TYPE) typedef struct TYPE##_array { TYPE *data; usize length; } TYPE##_array

ARRAY_DEFINE(u8);
ARRAY_DEFINE(i8);
ARRAY_DEFINE(u16);
ARRAY_DEFINE(i16);
ARRAY_DEFINE(u32);
ARRAY_DEFINE(i32);
ARRAY_DEFINE(u64);
ARRAY_DEFINE(i64);

typedef struct vec_u8 {
	usize length;
	usize capacity;
	u8 *begin;
} vec_u8;

#endif
