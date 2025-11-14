/*
 * All rights reserved, (c) 2023, This software was developed and is the property of BOREAS TECHNOLOGIES INC.
 * Any use, reproduction and modification of this source code must be in compliance with BOREAS TECHNOLOGIES INC.
 */

#pragma once

#include <stdbool.h>
#include <stdint.h>

#ifdef __cplusplus
extern "C" {
#endif

typedef struct BosGpioStruct BosGpio;

typedef enum
{
    GPO_INTERNAL_RESET = 0,
    GPO_SENSE_TRIGGER,
    GPO_WAVEFORM_FIFO_DONE,
    GPO_ERROR_NOTIFY,
    GPO_MAX_POWER,
    GPO_BUTTON_STATE,
    GPO_INTERRUPT,
    GPO_REQUEST_LENGTH
} BosGpoFunction;

typedef enum
{
    BOS_GPIO_DIRECTION_OUTPUT = 0,
    BOS_GPIO_DIRECTION_INPUT = 1
} BosGpioDirection;

typedef enum
{
    BOS_GPIO_OUTPUT_MODE_OD = 0,
    BOS_GPIO_OUTPUT_MODE_PP = 1
} BosGpoOutputMode;

typedef enum
{
    BOS_GPO_SIGNAL_TYPE_STANDARD = 0,
    BOS_GPO_SIGNAL_TYPE_SPECIFIC = 1
} BosGpoSignalType;

typedef struct
{
    BosGpoSignalType type;

    union
    {
        BosGpoFunction standard;
        uint16_t specific;
    } value;
} BosGpoSignal;

typedef struct
{
    BosGpioDirection direction;
    BosGpoOutputMode outputMode;
    BosGpoSignal outputSignal;
} BosGpioConfig;

/**
 * @brief Returns the current configuration of a BOS IO.
 *
 * @param[in]   instance    The BosGpio instance.
 * @param[out]  config      The IO configuration to apply.
 *
 * @return The BOS IO configuration.
 */
typedef bool (*BosGpioGetConfig)(const BosGpio* instance, BosGpioConfig* config);

/**
 * @brief Configure the BOS GPIO.
 *
 * @note Some Boreas IC may not support some IO configuration. Refer to the IC datasheet for details.
 *
 * @param[in]   instance    The BosGpio instance.
 * @param[in]   config      The IO configuration to apply.
 *
 * @return True if the configuration have been applied, otherwise false.
 */
typedef bool (*BosGpioConfigure)(const BosGpio* instance, const BosGpioConfig* config);

struct BosGpioStruct
{
    BosGpioGetConfig getConfig;
    BosGpioConfigure configure;
};

#ifdef __cplusplus
}
#endif
