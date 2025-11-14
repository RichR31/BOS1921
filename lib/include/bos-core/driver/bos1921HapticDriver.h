/*
 * All rights reserved, (c) 2025, This software was developed and is the property of BOREAS TECHNOLOGIES INC.
 * Any use, reproduction and modification of this source code must be in compliance with BOREAS TECHNOLOGIES INC.
 */

#pragma once

#include "bos1921.h"

/**
 * @brief Get the HapticDriver instance for the given BOS1921 handle.
 *
 * @param handle    A BOS1921 handle
 *
 * @return An instance of HapticDriver or NULL if the handle is invalid or if not HapticDriver available.
 */
const HapticDriver* bos1921GetDriver(Bos1921Handle handle);
