/*
 * All rights reserved, (c) 2025, This software was developed and is the property of BOREAS TECHNOLOGIES INC.
 * Any use, reproduction and modification of this source code must be in compliance with BOREAS TECHNOLOGIES INC.
 */

#pragma once

#include "bos1921.h"

/**
 * @brief Returns the current interrupt mask for the specified BOS1921 handle.
 *
 * @param[in]   handle  The BOS1921 handle.
 * @param[out]  mask    Pointer where the interrupt mask value will be stored.
 *
 * @return True if the mask was read successfully, otherwise false.
 */
bool bos1921InterruptGetMask(Bos1921Handle handle, uint16_t* mask);

/**
 * @brief Sets the interrupt mask for the specified BOS1921 handle.
 *
 * @param[in] handle  The BOS1921 handle.
 * @param[in] mask    The mask to apply to the interrupt mask.
 *
 * @return True if the mask was written successfully, otherwise false.
 */
bool bos1921InterruptSetMask(Bos1921Handle handle, uint16_t mask);

/**
 * @brief Sets bits of the interrupt mask for the specified BOS1921 handle.
 *
 * @param[in] handle  The BOS1921 handle.
 * @param[in] mask    The bits mask to set in the interrupt mask.
 *
 * @return True if the mask bits were set successfully, otherwise false.
 */
bool bos1921InterruptSetMaskBits(Bos1921Handle handle, uint16_t mask);

/**
 * @brief Clears bits of the interrupt mask for the specified BOS1921 handle.
 *
 * @param[in] handle  The BOS1921 handle.
 * @param[in] mask    The bits mask to clear in the interrupt mask.
 *
 * @return True if the mask bits were cleared successfully, otherwise false.
 */
bool bos1921InterruptClearMaskBits(Bos1921Handle handle, uint16_t mask);

/**
 * @brief Returns the active interrupt status for the specified BOS1921 handle.
 *
 * @param[in]  handle     The BOS1921 handle.
 * @param[out] intStatus  Pointer where the active interrupt status will be stored.
 *
 * @return True if the status was read successfully, otherwise false.
 */
bool bos1921InterruptGetStatus(Bos1921Handle handle, uint16_t* intStatus);

/**
 * @brief Enables the interrupt associated with a specific feature for the specified BOS1921 handle.
 *
 * @param[in] handle   The BOS1921 handle.
 * @param[in] feature  The feature for which to enable the interrupt.
 *
 * @return True if the interrupt was enabled successfully, otherwise false.
 */
bool bos1921InterruptEnableFeatureInt(Bos1921Handle handle, BosInterruptFeature feature);

/**
 * @brief Disables the interrupt associated with a specific feature for the specified BOS1921 handle.
 *
 * @param[in] handle   The BOS1921 handle.
 * @param[in] feature  The feature for which to disable the interrupt.
 *
 * @return True if the interrupt was disabled successfully, otherwise false.
 */
bool bos1921InterruptDisableFeatureInt(Bos1921Handle handle, BosInterruptFeature feature);
