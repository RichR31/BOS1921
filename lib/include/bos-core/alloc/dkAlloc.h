/*
 * All rights reserved, (c) 2023, This software was developed and is the property of BOREAS TECHNOLOGIES INC.
 * Any use, reproduction and modification of this source code must be in compliance with BOREAS TECHNOLOGIES INC.
 */

#pragma once

#ifdef __cplusplus
extern "C" {
#endif

#ifdef __KERNEL__

#include <linux/kernel.h>
#include <linux/slab.h>

#define dkMalloc(size) kzalloc(size, GFP_KERNEL)
#define dkCalloc(num, size) kcalloc(num, size, GFP_KERNEL)
#define dkFree(ptr) kfree(ptr)
#define dkRealloc(ptr, size) krealloc(ptr, size, GFP_KERNEL)

#else
#include "stdlib.h"

#define dkMalloc(size) malloc(size)
#define dkCalloc(num, size) calloc(num, size)
#define dkFree(ptr) free(ptr)
#define dkRealloc(ptr, size) realloc(ptr, size)
#endif

#ifdef __cplusplus
}
#endif
