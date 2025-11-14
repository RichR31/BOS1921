/*
 * All rights reserved, (c) 2023, This software was developed and is the property of BOREAS TECHNOLOGIES INC.
 * Any use, reproduction and modification of this source code must be in compliance with BOREAS TECHNOLOGIES INC.
*/

#pragma once

/**
 * @brief Evaluate if the pointer is inside the array boundary.
 */
#define IS_PTR_IN_ARRAY(_ptr, _instances) \
    (((uintptr_t)(_ptr) >= ((uintptr_t) (_instances))) && \
    ((uintptr_t)(_ptr) < (((uintptr_t) (_instances) + sizeof(_instances)))))
