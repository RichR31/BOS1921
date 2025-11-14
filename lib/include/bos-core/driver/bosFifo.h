/*
 * All rights reserved, (c) 2023, This software was developed and is the property of BOREAS TECHNOLOGIES INC.
 * Any use, reproduction and modification of this source code must be in compliance with BOREAS TECHNOLOGIES INC.
 */

#pragma once

#include <stdint.h>

#ifdef __cplusplus
extern "C" {
#endif

typedef struct BosFifoStruct BosFifo;

/**
 *
 */
typedef bool (*BosFifoIsEmpty)(const BosFifo* fifo, bool* isEmpty);

/**
 *
 */
typedef bool (*BosFifoGetSpaceAvailable)(const BosFifo* fifo, uint16_t* spaceAvailable);

/**
 *
 */
typedef bool (*BosFifoGetSize)(const BosFifo* fifo, uint16_t* size);

/**
 *
 */
typedef bool (*BosFifoWrite)(const BosFifo* fifo, const int16_t* data, uint16_t dataLen);

/**
 *
 */
typedef bool (*BosFifoSetSize)(const BosFifo* fifo, uint16_t fifoSize);

struct BosFifoStruct
{
    uint16_t fifoMaxSize;
    BosFifoIsEmpty isEmpty;
    BosFifoGetSpaceAvailable getSpaceAvailable;
    BosFifoGetSize getSize;
    BosFifoSetSize setSize;
    BosFifoWrite write;
};

#ifdef __cplusplus
}
#endif
