/*
 * All rights reserved, (c) 2025, This software was developed and is the property of BOREAS TECHNOLOGIES INC.
 * Any use, reproduction and modification of this source code must be in compliance with BOREAS TECHNOLOGIES INC.
 */

#pragma once

#include "bos1921.h"

/**
 * Checks if the FIFO associated with the given BOS1921 handle is empty.
 *
 * @param handle    The BOS1921 FIFO handle.
 * @param isEmpty   Pointer to a bool that will be set to true if the FIFO is empty, false otherwise.
 *
 * @return true if the operation was successful, false otherwise.
 */
bool bos1921FifoIsEmpty(Bos1921Handle handle, bool* isEmpty);

/**
 * Gets the available space in the FIFO associated with the given BOS1921 handle.
 *
 * @param handle          The BOS1921 FIFO handle.
 * @param spaceAvailable  Pointer to a uint16_t that will be set to the available space.
 *
 * @return true if the operation was successful, false otherwise.
 */
bool bos1921FifoGetSpaceAvailable(Bos1921Handle handle, uint16_t* spaceAvailable);

/**
 * Gets the current size (number of elements) in the FIFO associated with the given BOS1921 handle.
 *
 * @param handle    The BOS1921 FIFO handle.
 * @param fifoSize  Pointer to a uint16_t that will be set to the current FIFO size.
 *
 * @return true if the operation was successful, false otherwise.
 */
bool bos1921FifoGetSize(Bos1921Handle handle, uint16_t* fifoSize);

/**
 * Sets the maximum size of the FIFO associated with the given BOS1921 handle.
 *
 * @param handle    The BOS1921 FIFO handle.
 * @param fifoSize  The new maximum size for the FIFO (1-1024).
 *
 * @return true if the operation was successful, false otherwise.
 */
bool bos1921FifoSetSize(Bos1921Handle handle, uint16_t fifoSize);

/**
 * Writes data to the FIFO associated with the given BOS1921 handle.
 *
 * @param handle    The BOS1921 FIFO handle.
 * @param data      Pointer to the data to write.
 * @param dataLen   Number of elements to write.
 *
 * @return true if the operation was successful, false otherwise.
 */
bool bos1921FifoWrite(Bos1921Handle handle, const int16_t* data, uint16_t dataLen);
