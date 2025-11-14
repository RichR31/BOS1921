/*
 * All rights reserved, (c) 2023, This software was developed and is the property of BOREAS TECHNOLOGIES INC.
 * Any use, reproduction and modification of this source code must be in compliance with BOREAS TECHNOLOGIES INC.
*/

#pragma once
#define LOBYTE(x)  ((uint8_t)((x) & 0x00FFU))
#define HIBYTE(x)  ((uint8_t)(((x) & 0xFF00U) >> 8U))
#ifndef MIN
#define MIN(a, b)  (((a) < (b)) ? (a) : (b))
#endif
#ifndef MAX
#define MAX(a, b)  (((a) > (b)) ? (a) : (b))
#endif

__STATIC_INLINE uint16_t SWAPBYTE(uint8_t *addr)
{
    uint16_t _SwapVal, _Byte1, _Byte2;
    uint8_t *_pbuff = addr;

    _Byte1 = *(uint8_t *)_pbuff;
    _pbuff++;
    _Byte2 = *(uint8_t *)_pbuff;

    _SwapVal = (_Byte2 << 8) | _Byte1;

    return _SwapVal;
}
