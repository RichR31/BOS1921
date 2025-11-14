/*
 * All rights reserved, (c) 2025, This software was developed and is the property of BOREAS TECHNOLOGIES INC.
 * Any use, reproduction and modification of this source code must be in compliance with BOREAS TECHNOLOGIES INC.
 */
#pragma once

#include <stdbool.h>

#include "bos1921.h"


/**
 * @brief Writes a blob of data to the BOS1921 RAM.
 *
 * @param handle The BOS1921 handle to write to.
 * @param data   The data to write.
 *
 * @return true if the write was successful, false otherwise.
 */
bool bos1921RamWrite(Bos1921Handle handle, const RamData* data);

/**
 * @brief Reads a blob of data from the BOS1921 RAM.
 *
 * @param handle The BOS1921 handle to read from.
 * @param data   The data structure to fill with the read data.
 *
 * @return true if the read was successful, false otherwise.
 */
bool bos1921RamRead(Bos1921Handle handle, const RamData* data);

/**
 * @brief Clears a blob of data in the BOS1921 RAM.
 *
 * @note To enable cache, BOS_RAM_CACHE_ENTRY_COUNT needs to be defined during compilation.
 *
 * @param handle The BOS1921 handle to clear.
 * @param data   The data region to clear.
 *
 * @return true if the clear was successful, false otherwise.
 */
bool bos1921RamClear(Bos1921Handle handle, const RamData* data);

/**
 * @brief Deletes all RAM blobs in the BOS1921 cache.
 *
 * @note To enable cache, BOS_RAM_CACHE_ENTRY_COUNT needs to be defined during compilation.
 *
 * @param handle The BOS1921 handle whose cache should be flushed.
 *
 * @return true if the flush was successful, false otherwise.
 */
bool bos1921RamClearCache(Bos1921Handle handle);
