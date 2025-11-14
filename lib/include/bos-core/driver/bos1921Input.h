/*
 * All rights reserved, (c) 2025, This software was developed and is the property of BOREAS TECHNOLOGIES INC.
 * Any use, reproduction and modification of this source code must be in compliance with BOREAS TECHNOLOGIES INC.
 */

#pragma once

#include "bos1921.h"

/**
 * @brief Calibrate the input sensing of the BOS1921 device.
 *
 * @param handle    BOS1921 driver instance.
 *
 * @return True if calibration succeeded, false otherwise.
 */
bool bos1921InputCalibrate(Bos1921Handle handle);

/**
 * @brief Enable input sensing on the BOS1921 device.
 *
 * @param handle    BOS1921 driver instance.
 *
 * @return True if input sensing was enabled, false otherwise.
 */
bool bos1921InputEnable(Bos1921Handle handle);

/**
 * @brief Disable input sensing on the BOS1921 device.
 *
 * @param handle    BOS1921 driver instance.
 *
 * @return True if input sensing was disabled, false otherwise.
 */
bool bos1921InputDisable(Bos1921Handle handle);

/**
 * @brief Check if input sensing is enabled on the BOS1921 device.
 *
 * @param handle    BOS1921 driver instance.
 *
 * @return True if input sensing is enabled, false otherwise.
 */
bool bos1921InputIsEnabled(Bos1921Handle handle);

/**
 * @brief Set the input polarity for the BOS1921 device.
 *
 * @param handle    BOS1921 driver instance.
 * @param polarity  Desired input polarity.
 *
 * @return True if the polarity was set successfully, false otherwise.
 */
bool bos1921InputSetPolarity(Bos1921Handle handle, BosInputPolarity polarity);

/**
 * @brief Read the current input value from the BOS1921 device.
 *
 * @param handle    BOS1921 driver instance.
 * @param value     Pointer to store the input value (in device-specific units).
 *
 * @return True if the value was read successfully, false otherwise.
 */
bool bos1921InputRead(Bos1921Handle handle, int32_t* value);

/**
 * @brief Set the input gain for the BOS1921 device.
 *
 * @param handle    BOS1921 driver instance.
 * @param gain      Gain value to set.
 *
 * @return True if the gain was set successfully, false otherwise.
 */
bool bos1921InputSetGain(Bos1921Handle handle, uint8_t gain);

/**
 * @brief Get the input gain from the BOS1921 device.
 *
 * @param handle    BOS1921 driver instance.
 * @param gain      Pointer to store the current gain value.
 *
 * @return True if the gain was retrieved successfully, false otherwise.
 */
bool bos1921InputGetGain(Bos1921Handle handle, uint8_t* gain);
