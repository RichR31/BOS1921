/*
 * All rights reserved, (c) 2023, This software was developed and is the property of BOREAS TECHNOLOGIES INC.
 * Any use, reproduction and modification of this source code must be in compliance with BOREAS TECHNOLOGIES INC.
 */

#pragma once

#include <stddef.h>
#include <stdint.h>

#define I2C_7BIT_ADDRESS_MASK (0x7F)

typedef enum
{
    I2C_ADR_PIN_GND,
    I2C_ADR_PIN_VCC,
    I2C_ADR_PIN_SDA,
    I2C_ADR_PIN_SCL,
    I2C_ADR_PIN_FLT,
    I2C_ADR_PIN_INVALID
} I2cAdrPins;

/**
 * @typedef I2c driver Instance
 */
typedef struct i2cStruct I2c;


/**
 * @brief I2C Master Read Primitive.
 * @note This function do a START, a DEVICE ADDRESS with READ, READ DATA and STOP
 *
 * @param[in] i2c               Driver instance
 * @param[in] deviceAddress     I2C slave address
 * @param[out] data             Buffer for read data
 * @param[in] num               Length to read
 *
 * @return ARM_DRIVER_OK on successful operation, ERRNO on failure
 */
typedef int32_t (*I2cRead)(const I2c* i2c, uint8_t deviceAddress, void* data, size_t num);

/**
 * @brief 2C Master Read memory Primitive
 * @note This function do a START, a DEVICE ADDRESS with WRITE, WRITE memory address, a REPEATED START,
 * a DEVICE ADDRESS with READ, READ DATA and STOP
 *
 * @param[in] i2c               Driver instance
 * @param[in] deviceAddress     I2C slave address
 * @param[in] address           Memory address to read
 * @param[in] addressLength     Memory address length in bytes
 * @param[out] data             Buffer for read data
 * @param[in] num               Length to read
 * @param[in] writeStop         Set to true for writing stop at the end of the transaction
 *
 * @return ARM_DRIVER_OK on successful operation, ERRNO on failure
 */
typedef int32_t (*I2cReadMem)(const I2c* i2c, uint8_t deviceAddress, uint32_t address, uint8_t addressLength,
                              void* data, size_t num);

/**
 * @brief I2C Master Write Primitive
 * @note This function do a START, a DEVICE ADDRESS with WRITE, WRITE DATA and STOP
 *
 * @param[in] i2c               Driver instance
 * @param[in] deviceAddress     I2C slave address
 * @param[in] data              Data buffer to write
 * @param[in] num               Length of the buffer to write
 *
 * @return ARM_DRIVER_OK on successful operation, ERRNO on failure
 */
typedef int32_t (*I2cWrite)(const I2c* i2c, uint8_t deviceAddress, const void* data, size_t num);

/**
 * @brief I2C Master Write memory Primitive
 * @note This function do a START, a DEVICE ADDRESS with WRITE, WRITE memory address, WRITE DATA and STOP
 *
 * @param[in] i2c               Driver instance
 * @param[in] deviceAddress     I2C slave address
 * @param[in] address           Memory address to write
 * @param[in] addressLength     Memory address length in bytes
 * @param[in] data              Data buffer to write
 * @param[in] num               Length of the buffer to write
 * @param[in] writeStop         Set to true for writing stop at the end of the transaction
 *
 * @return ARM_DRIVER_OK on successful operation, ERRNO on failure
 */
typedef int32_t (*I2cWriteMem)(const I2c* i2c, uint8_t deviceAddress, uint32_t address, uint8_t addressLength,
                               const void* data, size_t num);

struct i2cStruct
{
    I2cWrite write;
    I2cWriteMem writeMem;
    I2cRead read;
    I2cReadMem readMem;
    I2cAdrPins pin;
};
