/*
 * All rights reserved, (c) 2023, This software was developed and is the property of BOREAS TECHNOLOGIES INC.
 * Any use, reproduction and modification of this source code must be in compliance with BOREAS TECHNOLOGIES INC.
 */

#pragma once

#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>

typedef struct i2cSlaveStruct I2CSlave;

typedef enum
{
    I2C_SLAVE_WRITE_REQUEST,
    I2C_SLAVE_READ_REQUEST,
    I2C_SLAVE_WRITE_RECEIVED,
} I2CEvent;

typedef enum
{
    I2C_SLAVE_MODE_NOT_LISTENING, /* Default mode, where the peripheral must be set in TX or RX prior to receive a
                                     request*/
    I2C_SLAVE_MODE_LISTENING /* In this mode, write and read operation are requested before been executed. This enables
                                the client to setup the proper buffer.*/
} I2CSlaveMode;

/**
 * @brief Callback signature
 *
 * @param[in] i2c       The i2c slave instance
 * @param[in] arg       The custom argument specified by the client when registering the callback
 * @param[in] event     The @I2CEvent to report
 * @param[in] data      The data to report on @I2C_SLAVE_WRITE_RECEIVED event
 * @param[in] length    The data length received on @I2C_SLAVE_WRITE_RECEIVED event
 *
 * @return void
 */
typedef void (*I2CSlaveCallback)(const I2CSlave* i2c, void* arg, const I2CEvent event, const uint8_t* data,
                                 const size_t length);

/**
 * @brief Register to I2C slave driver
 *
 * @param[in] i2c   The i2c slave instance
 * @param[in] cb    The callback to register
 * @param[in] arg   The client specific argument to return with the callback
 *
 * @return True if the operation succeed, otherwise false
 */
typedef bool (*I2CSlaveRegister)(const I2CSlave* i2c, I2CSlaveCallback cb, void* arg);

/**
 * @brief Unregister to I2C slave driver
 *
 * @param[in] i2c   The i2c slave instance
 *
 * @return True if the operation succeed, otherwise false
 */
typedef bool (*I2CSlaveUnregister)(const I2CSlave* i2c);

/**
 * @brief Set the I2C in receive mode
 *
 * @param[in] i2c   The i2c slave instance
 */
typedef bool (*I2CSlaveSetRx)(const I2CSlave* i2c);


/**
 * @brief Set the I2C in transmit mode
 *
 * @param[in] i2c       The i2c slave instance
 * @param[in] data      The data to transmit. The data is copied in internal buffer.
 * @param[in] length    The data length to transmit
 *
 * @return True if the operation succeed, otherwise false
 */
typedef bool (*I2CSlaveSetTx)(const I2CSlave* i2c, const void* data, size_t length);

/**
 * @brief Set the I2C slave peripheral mode
 *
 * @param[in] i2c       The i2c slave instance
 * @param[in] mode      Operational mode see @I2CSlaveMode
 *
 * @return True if the operation succeed, otherwise false
 */
typedef bool (*I2CSlaveSetMode)(const I2CSlave* i2c, I2CSlaveMode mode);

struct i2cSlaveStruct
{
    I2CSlaveSetMode setMode;
    I2CSlaveRegister registerCb;
    I2CSlaveUnregister unregister;
    I2CSlaveSetTx setTx;
    I2CSlaveSetRx setRx;
};
