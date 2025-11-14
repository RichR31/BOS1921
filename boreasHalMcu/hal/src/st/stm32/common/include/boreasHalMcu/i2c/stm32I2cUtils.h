/*
 * All rights reserved, (c) 2024, This software was developed and is the property of BOREAS TECHNOLOGIES INC.
 * Any use, reproduction and modification of this source code must be in compliance with BOREAS TECHNOLOGIES INC.
 */
#pragma once

#include <boreasHalMcu/hal/boreasTime.h>
#include <boreasUtils/logger.h>
#include <stdbool.h>

#ifndef I2C_UNLOCK_MAX_ATTEMPT
#define I2C_UNLOCK_MAX_ATTEMPT 20
#endif

/**
 * @brief This macro checks if the SDA line is low and if so, it toggles the SCL line to try to release the SDA line.
 *
 * When the MCU reset during an i2c transaction, the BOS1921 sometimes holds the SDA line low and the MCU
 * is not able to generate a start condition on the bus.
 *
 * @return
 */
#define STM32_I2C_UTILS_UNLOCK_SDA(result, portName, type, scl, sda)                                                   \
    do                                                                                                                 \
    {                                                                                                                  \
        (void)portName;                                                                                                \
        type sclGpioHal = (scl);                                                                                       \
        type sdaGpioHal = (sda);                                                                                       \
        sclGpioHal.ioDef.Mode = GPIO_MODE_OUTPUT_PP;                                                                   \
        HAL_GPIO_Init(sclGpioHal.ioPort, &sclGpioHal.ioDef);                                                           \
        sdaGpioHal.ioDef.Mode = GPIO_MODE_INPUT;                                                                       \
        HAL_GPIO_Init(sdaGpioHal.ioPort, &sdaGpioHal.ioDef);                                                           \
        uint8_t nbAttempts = 0;                                                                                        \
        while (HAL_GPIO_ReadPin(sdaGpioHal.ioPort, sdaGpioHal.ioDef.Pin) == GPIO_PIN_RESET &&                          \
               ((++nbAttempts) <= I2C_UNLOCK_MAX_ATTEMPT))                                                             \
        {                                                                                                              \
            HAL_GPIO_WritePin(sclGpioHal.ioPort, sclGpioHal.ioDef.Pin, GPIO_PIN_RESET);                                \
            timeWaitUs(1);                                                                                             \
            HAL_GPIO_WritePin(sclGpioHal.ioPort, sclGpioHal.ioDef.Pin, GPIO_PIN_SET);                                  \
            timeWaitUs(1);                                                                                             \
        }                                                                                                              \
        if (nbAttempts > I2C_UNLOCK_MAX_ATTEMPT)                                                                       \
        {                                                                                                              \
            result = false;                                                                                            \
        }                                                                                                              \
        else                                                                                                           \
        {                                                                                                              \
            sclGpioHal = (scl);                                                                                        \
            sdaGpioHal = (sda);                                                                                        \
            HAL_GPIO_Init(sclGpioHal.ioPort, &sclGpioHal.ioDef);                                                       \
            HAL_GPIO_Init(sdaGpioHal.ioPort, &sdaGpioHal.ioDef);                                                       \
        }                                                                                                              \
                                                                                                                       \
        if (nbAttempts > 0)                                                                                            \
        {                                                                                                              \
            logDebug("I2C bus %s fixed after %d attempts", portName, nbAttempts);                                      \
        }                                                                                                              \
    }                                                                                                                  \
    while (0)
