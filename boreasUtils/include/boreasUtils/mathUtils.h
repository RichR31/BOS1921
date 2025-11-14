/*
 * All rights reserved, (c) 2023, This software was developed and is the property of BOREAS TECHNOLOGIES INC.
 * Any use, reproduction and modification of this source code must be in compliance with BOREAS TECHNOLOGIES INC.
*/

#pragma once

#include <stdint.h>

#ifdef __cplusplus
extern "C" {
#endif

#ifndef MIN
#define MIN(a, b) (((a)<(b)) ? (a) : (b))
#endif

#ifndef MAX
#define MAX(a, b) (((a)>(b)) ? (a) : (b))
#endif

#ifndef SIGN
#define SIGN(a)   (((a) > 0) ? 1 : (((a) < 0) ? -1 : 0))
#endif

#ifndef ROUND
#define ROUND(INTEGER, PRECISION) ((((INTEGER) + (((PRECISION) / 2) * ((INTEGER) >= 0 ? 1 : -1))) / (PRECISION)) * (PRECISION))
#endif


uint64_t ipow(uint64_t base, uint8_t exponent);

uint64_t isqrt(uint64_t x);

 int64_t imean(const int64_t* values, uint32_t length);

 uint64_t istddev(const int64_t* values, uint32_t length);


#ifdef __cplusplus
}
#endif