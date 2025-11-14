/*
 * All rights reserved, (c) 2023, This software was developed and is the property of BOREAS TECHNOLOGIES INC.
 * Any use, reproduction and modification of this source code must be in compliance with BOREAS TECHNOLOGIES INC.
 */

#pragma once

#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>

#ifdef __cplusplus
extern "C" {
#endif

typedef struct BosRamStruct BosRam;

typedef struct
{
    uint16_t startAddress;
    uint16_t length;
    uint16_t* data;
} RamData;

typedef struct
{
    uint8_t nbrOfRamData;
    RamData** ramData;
} DataBlob;

typedef struct
{
    size_t length;
} RamDescriptor;

/**
 *@brief Write a blob of data to the ram
 *
 * @param ram The ram instance to write to
 * @param data The data to write
 *
 * @return true if the write was successful, false otherwise
 */
typedef bool (*BosRamWrite)(const BosRam* ram, const RamData* data);

/**
 *
 */
typedef bool (*BosRamRead)(const BosRam* ram, const RamData* data);

/**
 *
 */
typedef bool (*BosRamClear)(const BosRam* ram, const RamData* data);

/**
 * @brief Delete all the ram blobs in the cache
 *
 * @param ram The ram instance to flush
 *
 * @return true if the flush was successful, false otherwise
 */
typedef bool (*BosRamClearCache)(const BosRam* ram);

struct BosRamStruct
{
    RamDescriptor descriptor;
    BosRamWrite write;
    BosRamRead read;
    BosRamClear clear;
    BosRamClearCache clearCache;
};

#ifdef __cplusplus
}
#endif
