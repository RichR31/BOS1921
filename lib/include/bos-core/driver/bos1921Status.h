/*
 * All rights reserved, (c) 2025, This software was developed and is the property of BOREAS TECHNOLOGIES INC.
 * Any use, reproduction and modification of this source code must be in compliance with BOREAS TECHNOLOGIES INC.
 */
#pragma once

#include "bos1921.h"

/**
 * @brief Get the current global state of the BOS1921 device.
 *
 * @param handle    The BOS1921 handle.
 * @param state     Pointer to a variable where the state will be stored.
 *
 * @return True if the state was successfully retrieved, false otherwise.
 */
bool bos1921StatusGetState(Bos1921Handle handle, BosState* state);

/**
 * @brief Get the current error mask of the BOS1921 device.
 *
 * @param handle    The BOS1921 handle.
 * @param errorMask Pointer to a variable where the error mask will be stored.
 *
 * @return True if the error mask was successfully retrieved, false otherwise.
 */
bool bos1921StatusGetError(Bos1921Handle handle, BosErrorMask* errorMask);

/**
 * @brief Clear the current error state of the BOS1921 device.
 *
 * @param handle The BOS1921 handle.
 *
 * @return True if the error state was successfully cleared, false otherwise.
 */
bool bos1921StatusClearError(Bos1921Handle handle);
