/*
 * All rights reserved, (c) 2025, This software was developed and is the property of BOREAS TECHNOLOGIES INC.
 * Any use, reproduction and modification of this source code must be in compliance with BOREAS TECHNOLOGIES INC.
 */

#pragma once

#include "bos1921.h"

/**
 * @brief Set the force polarity for the BOS1921 device.
 *
 * @param handle    BOS1921 driver instance.
 * @param polarity  Desired force polarity.
 *
 * @return True if the polarity was set successfully, false otherwise.
 */
bool bos1921ForceSetPolarity(Bos1921Handle handle, BosForcePolarity polarity);

/**
 * @brief Calibrate the force sensing of the BOS1921 device.
 *
 * @param handle    BOS1921 driver instance.
 *
 * @return True if calibration succeeded, false otherwise.
 */
bool bos1921ForceCalibrate(Bos1921Handle handle);

/**
 * @brief Enable force sensing on the BOS1921 device.
 *
 * @param handle    BOS1921 driver instance.
 *
 * @return True if force sensing was enabled, false otherwise.
 */
bool bos1921ForceEnable(Bos1921Handle handle);

/**
 * @brief Disable force sensing on the BOS1921 device.
 *
 * @param handle    BOS1921 driver instance.
 *
 * @return True if force sensing was disabled, false otherwise.
 */
bool bos1921ForceDisable(Bos1921Handle handle);

/**
 * @brief Check if force sensing is enabled on the BOS1921 device.
 *
 * @param handle    BOS1921 driver instance.
 *
 * @return True if force sensing is enabled, false otherwise.
 */
bool bos1921ForceIsEnabled(Bos1921Handle handle);

/**
 * @brief Read the current force value from the BOS1921 device.
 *
 * @param handle    BOS1921 driver instance.
 * @param value     Pointer to store the force value (in device-specific units).
 *
 * @return True if the value was read successfully, false otherwise.
 */
bool bos1921ForceRead(Bos1921Handle handle, int32_t* value);

/**
 * @brief Read the force slope value from the BOS1921 device.
 *
 * @param handle    BOS1921 driver instance.
 * @param value     Pointer to store the force slope value.
 *
 * @return True if the value was read successfully, false otherwise.
 */
bool bos1921ForceSlopeRead(Bos1921Handle handle, int32_t* value);

/**
 * @brief Reset the force sensing logic of the BOS1921 device.
 *
 * @param handle    BOS1921 driver instance.
 *
 * @return True if the reset was successful, false otherwise.
 */
bool bos1921ForceReset(Bos1921Handle handle);
