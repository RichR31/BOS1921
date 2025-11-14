/*
 * All rights reserved, (c) 2025, This software was developed and is the property of BOREAS TECHNOLOGIES INC.
 * Any use, reproduction and modification of this source code must be in compliance with BOREAS TECHNOLOGIES INC.
 */

#pragma once

#include <bos-core/driver/bosGpio.h>

#include "bos1921.h"

typedef enum
{
    BOS1921_GPO_FUNCTION_RESET = 0,
    BOS1921_GPO_FUNCTION_PLAYBACK_STATUS,
    BOS1921_GPO_FUNCTION_ERROR_STATUS,
    BOS1921_GPO_FUNCTION_MAX_POWER,
    BOS1921_GPO_FUNCTION_FIFO_FULL,
    BOS1921_GPO_FUNCTION_INTERRUPT,
    BOS1921_GPO_FUNCTION_SENSE_TRIGGER,
    BOS1921_GPO_FUNCTION_FIFO_HALF_EMPTY,
    BOS1921_GPO_FUNCTION_LENGTH
} Bos1921GpoFunction;


/**
 * @brief Converts a standard BOS GPO function to a BOS1921 GPO function.
 *
 * @param[in]  stdGpoFct   The standard BOS GPO function.
 * @param[out] gpoFct      Pointer to the resulting BOS1921 GPO function.
 *
 * @return True if the conversion was successful, otherwise false.
 */
bool bosStdGpoFunctionToBos1921Gpo(BosGpoFunction stdGpoFct, Bos1921GpoFunction* gpoFct);

/**
 * @brief Converts a BOS1921 GPO function to a standard BOS GPO function.
 *
 * @param[in]  gpoFct      The BOS1921 GPO function.
 * @param[out] stdGpoFct   Pointer to the resulting standard BOS GPO function.
 *
 * @return True if the conversion was successful, otherwise false.
 */
bool bos1921GpoFunctionToStd(Bos1921GpoFunction gpoFct, BosGpoFunction* stdGpoFct);

/**
 * @brief Returns the current configuration of a BOS1921 GPIO.
 *
 * @param[in]  handle      The BOS1921 handle.
 * @param[out] config      Pointer to the GPIO configuration structure to fill.
 *
 * @return True if the configuration was retrieved successfully, otherwise false.
 */
bool bos1921GpioGetConfig(Bos1921Handle handle, BosGpioConfig* config);

/**
 * @brief Configures a BOS1921 GPIO.
 *
 * @note Some BOS1921 devices may not support all IO configurations. Refer to the device datasheet for details.
 *
 * @param[in] handle       The BOS1921 handle.
 * @param[in] config       Pointer to the configuration to apply.
 *
 * @return True if the configuration was applied successfully, otherwise false.
 */
bool bos1921GpioConfigure(Bos1921Handle handle, const BosGpioConfig* config);
