
/*
 * All rights reserved, (c) 2023, This software was developed and is the property of BOREAS TECHNOLOGIES INC.
 * Any use, reproduction and modification of this source code must be in compliance with BOREAS TECHNOLOGIES INC.
 */

#pragma once

#ifdef __cplusplus
extern "C" {
#endif

#define CLEAR_BITS(reg, mask) ((reg) = ((uint16_t)(reg)) & (~((uint16_t)(mask))))
#define SET_BITS(reg, mask) ((reg) = ((uint16_t)(reg)) | ((uint16_t)(mask)))

#define GET_VALUE(reg, mask, shift) ((((uint16_t)(reg)) & ((uint16_t)(mask))) >> ((uint8_t)(shift)))

#define SET_VALUE(reg, mask, shift, value)                                                                             \
    do                                                                                                                 \
    {                                                                                                                  \
        (reg) = ((uint16_t)(reg)) & ~((uint16_t)(mask));                                                               \
        (reg) = (reg) | ((((uint16_t)(value)) << (uint8_t)(shift)) & (uint16_t)(mask));                                \
    }                                                                                                                  \
    while (0)

#ifdef __cplusplus
}
#endif
