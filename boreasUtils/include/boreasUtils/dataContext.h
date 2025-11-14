/*
 * All rights reserved, (c) 2023, This software was developed and is the property of BOREAS TECHNOLOGIES INC.
 * Any use, reproduction and modification of this source code must be in compliance with BOREAS TECHNOLOGIES INC.
*/

#pragma once

#include <stdint.h>
#include <string.h>
#include <stdbool.h>

#ifdef __cplusplus
extern "C" {
#endif

typedef enum
{
    READER_READ_LOCATION_HEAD = 0,
    READER_READ_LOCATION_TAIL,
} ReaderReadLocation;

typedef enum
{
    READER_ENDIANNESS_LITTLE = 0,
    READER_ENDIANNESS_BIG,
    READER_ENDIANNESS_PLATFORM,
} ReaderEndianness;

typedef enum
{
    WRITER_WRITE_LOCATION_TAIL = 0,
    WRITER_WRITE_LOCATION_HEAD,
} WriterWriteLocation;

typedef enum
{
    WRITER_ENDIANNESS_LITTLE = 0,
    WRITER_ENDIANNESS_BIG,
    WRITER_ENDIANNESS_PLATFORM,
} WriterEndianness;

typedef struct
{
    uint8_t* data;
    size_t maxLen;
    size_t headIndex;
    size_t tailIndex;
    bool error;
    WriterEndianness targetEndianness;
    ReaderEndianness sourceEndianness;
    WriterWriteLocation writeLocation;
    ReaderReadLocation readLocation;
} DataCtx;

#ifdef __cplusplus
}
#endif
