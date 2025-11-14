/*
 * All rights reserved, (c) 2023, This software was developed and is the property of BOREAS TECHNOLOGIES INC.
 * Any use, reproduction and modification of this source code must be in compliance with BOREAS TECHNOLOGIES INC.
 */

#include "i2cStm32f4.h"

#include <assert.h>
#include <boreasHalMcu/i2c/stm32I2cUtils.h>
#include <string.h>

#include "boreasHalMcu/CMSIS/Driver_Common.h"
#include "boreasHalMcu/utils.h"
#include "boreasUtils/unitTest.h"
#include "gpioStm32f4.h"
#include "mcuPeripheralDef.h"
#include "stm32f4xx_hal_fmpi2c_ex.h"
#include "stm32f4xx_hal_i2c.h"
#include "stm32f4xx_hal_rcc.h"


#define I2C_SLAVE_BUFFER_LENGTH (150)

typedef union
{
    I2C_HandleTypeDef i2c;
    FMPI2C_HandleTypeDef i2cfmp;
} I2cHandleTypeDef;

typedef struct
{
    uint8_t userCount;
    I2cMode mode;
    I2cHandleTypeDef handle;
} I2cPeripheral;

typedef struct
{
    I2CSlaveCallback cb;
    uint8_t buffer[I2C_SLAVE_BUFFER_LENGTH];
    void* arg;
    size_t length;
} Slave;

typedef struct
{
    bool isAllocated;

    const Stm32F4I2cHal* hal;
    I2cPeripheral* peripheral;

    I2c masterDriver;

    Slave slave;
    I2CSlave slaveDriver;
    I2CSlaveMode mode;
} Context;

static const I2c i2cDriverDef;
static const I2CSlave i2CSlaveDef;

static bool isInitialized = false;
static I2cPeripheral i2cPeripheralArray[NBR_OF_I2C];
static Context contextArray[NBR_OF_I2C];

/*
 * Private Section
 */

static bool isValidPtr(uintptr_t ptr);

static void initializeCtx(void);

static void initDriverFct(Context* ctx);
static bool initPortClock(const Stm32F4I2cHal* i2cHal);
static bool isSameI2cPort(const Stm32F4I2cHal* a, const Stm32F4I2cHal* b);
static Context* getContextFromHal(const Stm32F4I2cHal* i2cHal);
static Context* acquireContext(const Stm32F4I2cHal* i2cHal);
static I2cPeripheral* acquireI2cPeripheral(const Stm32F4I2cHal* i2cHal);

static bool isValidPtr(uintptr_t ptr)
{
    return ((ptr >= ((uintptr_t)contextArray)) && (ptr < (((uintptr_t)contextArray) + sizeof(contextArray))));
}

static void initializeCtx(void)
{
    memset(i2cPeripheralArray, 0, sizeof(i2cPeripheralArray));
    memset(contextArray, 0, sizeof(contextArray));
    isInitialized = true;
}

static void initDriverFct(Context* ctx)
{
    memcpy(&ctx->masterDriver, &i2cDriverDef, sizeof(i2cDriverDef));
    memcpy(&ctx->slaveDriver, &i2CSlaveDef, sizeof(i2CSlaveDef));
}

static bool initPortClock(const Stm32F4I2cHal* i2cHal)
{

    if (i2cHal->instance.data == I2C1)
    {
        __HAL_RCC_I2C1_CLK_ENABLE();
    }
    else if (i2cHal->instance.data == I2C2)
    {
        __HAL_RCC_I2C2_CLK_ENABLE();
    }
    else if (i2cHal->instance.data == I2C3)
    {
        __HAL_RCC_I2C3_CLK_ENABLE();
    }
    else if (i2cHal->instance.data == FMPI2C1)
    {
        __HAL_RCC_FMPI2C1_CLK_ENABLE();
    }
    else
    {
        return false;
    }

    return true;
}

static int32_t convertToArmReturnCode(HAL_StatusTypeDef status)
{
    int32_t res = ARM_DRIVER_ERROR;

    switch (status)
    {
        case HAL_OK:
            res = ARM_DRIVER_OK;
            break;
        case HAL_ERROR:
            res = ARM_DRIVER_ERROR;
            break;
        case HAL_BUSY:
            res = ARM_DRIVER_ERROR_BUSY;
            break;
        case HAL_TIMEOUT:
            res = ARM_DRIVER_ERROR_TIMEOUT;
            break;
    }
    return res;
}

static bool isSameI2cPort(const Stm32F4I2cHal* a, const Stm32F4I2cHal* b)
{
    return (a->mode == b->mode) && (a->instance.data == b->instance.data);
}

static Context* acquireContext(const Stm32F4I2cHal* i2cHal)
{
    Context* ctx = getContextFromHal(i2cHal);

    for (uint8_t index = 0; ctx == NULL && index < DATA_ARRAY_LENGTH(contextArray); index++)
    {
        Context* currentCtx = &contextArray[index];

        if (currentCtx->isAllocated == false)
        {
            currentCtx->hal = i2cHal;

            I2cPeripheral* i2cPeripheral = acquireI2cPeripheral(i2cHal);

            if (i2cPeripheral != NULL)
            {
                currentCtx->peripheral = i2cPeripheral;

                initDriverFct(currentCtx);

                currentCtx->isAllocated = true;

                ctx = currentCtx;
                break;
            }
        }
    }

    return ctx;
}

static Context* getContextFromHal(const Stm32F4I2cHal* i2cHal)
{
    for (uint8_t index = 0; index < DATA_ARRAY_LENGTH(contextArray); index++)
    {
        if (contextArray[index].isAllocated && contextArray[index].hal == i2cHal)
        {
            return &contextArray[index];
        }
    }
    return NULL;
}

static Context* getContextFromPeripheral(const I2cPeripheral* peripheral)
{
    for (uint8_t index = 0; index < DATA_ARRAY_LENGTH(contextArray); index++)
    {
        if (contextArray[index].isAllocated && contextArray[index].peripheral == peripheral)
        {
            return &contextArray[index];
        }
    }
    return NULL;
}

static I2cPeripheral* getI2cPeripheral(const Stm32F4I2cHal* i2cHal)
{
    I2cPeripheral* peripheral = NULL;

    for (uint8_t index = 0; index < DATA_ARRAY_LENGTH(i2cPeripheralArray) && peripheral == NULL; index++)
    {
        I2cPeripheral* currentPeripheral = &i2cPeripheralArray[index];
        Context* peripheralCtx = NULL;

        if (currentPeripheral->userCount > 0)
        {
            peripheralCtx = getContextFromPeripheral(currentPeripheral);
        }

        if (peripheralCtx != NULL && isSameI2cPort(peripheralCtx->hal, i2cHal))
        {
            currentPeripheral->userCount++;

            peripheral = currentPeripheral;
            break;
        }
    }

    return peripheral;
}

static bool activateInterrupt(const Stm32F4I2cHal* i2cHal)
{
    bool res = false;

    IRQn_Type IRQnErr;
    IRQn_Type IRQnEv;

    if (i2cHal->instance.data == I2C1)
    {
        IRQnErr = I2C1_ER_IRQn;
        IRQnEv = I2C1_EV_IRQn;
        res = true;
    }
    else if (i2cHal->instance.data == I2C2)
    {
        IRQnErr = I2C2_ER_IRQn;
        IRQnEv = I2C2_EV_IRQn;
        res = true;
    }
    else if (i2cHal->instance.data == I2C3)
    {
        IRQnErr = I2C3_ER_IRQn;
        IRQnEv = I2C3_EV_IRQn;
        res = true;
    }

    if (res)
    {
        // TODO: handle priority by hal configuration
        HAL_NVIC_SetPriority(IRQnErr, 4, 0);
        HAL_NVIC_EnableIRQ(IRQnErr);
        HAL_NVIC_SetPriority(IRQnEv, 4, 1);
        HAL_NVIC_EnableIRQ(IRQnEv);
    }

    return res;
}

static char* portName(const Stm32F4I2cHal* i2cHal)
{

    if (i2cHal->instance.data == I2C1)
    {
        return "I2C1";
    }
    else if (i2cHal->instance.data == I2C2)
    {
        return "I2C2";
    }
    else if (i2cHal->instance.data == I2C3)
    {
        return "I2C3";
    }
    else if (i2cHal->instance.data == FMPI2C1)
    {
        return "FMPI2C1";
    }

    return "Unknown";
}

static I2C_HandleTypeDef* retrieveI2CHandle(I2C_TypeDef* i2cHandleId)
{
    I2C_HandleTypeDef* i2cHandle = NULL;

    for (size_t index = 0; index < DATA_ARRAY_LENGTH(i2cPeripheralArray); index++)
    {
        I2cPeripheral* i2cP = &i2cPeripheralArray[index];

        Context* peripheralCtx = NULL;

        if (i2cP->userCount > 0)
        {
            peripheralCtx = getContextFromPeripheral(i2cP);
        }

        if (peripheralCtx != NULL && peripheralCtx->hal->instance.data == I2C1)
        {
            i2cHandle = &i2cP->handle.i2c;
            break;
        }
    }

    return i2cHandle;
}

void I2C1_EV_IRQHandler(void)
{
    I2C_HandleTypeDef* i2CHandle = retrieveI2CHandle(I2C1);

    if (i2CHandle != NULL)
    {
        HAL_I2C_EV_IRQHandler(i2CHandle);
    }
}

void I2C1_ER_IRQHandler(void)
{
    I2C_HandleTypeDef* i2CHandle = retrieveI2CHandle(I2C1);

    if (i2CHandle != NULL)
    {
        HAL_I2C_ER_IRQHandler(i2CHandle);
    }
}

static I2cPeripheral* getNewI2cPeripheral(const Stm32F4I2cHal* i2cHal)
{
    I2cPeripheral* peripheral = NULL;

    for (uint8_t index = 0; index < DATA_ARRAY_LENGTH(i2cPeripheralArray); index++)
    {
        I2cPeripheral* current = &i2cPeripheralArray[index];

        if (current->userCount == 0)
        {
            if (!initPortClock(i2cHal))
            {
                break;
            }

            current->mode = i2cHal->mode;
            HAL_StatusTypeDef status = HAL_ERROR;
            switch (i2cHal->mode)
            {
                case I2C_MODE_STANDARD:
                {
                    current->handle.i2c.Instance = i2cHal->instance.i2c;
                    current->handle.i2c.Init = i2cHal->configuration.i2c;

                    if (i2cHal->type == HAL_I2C_MODE_SLAVE)
                    {
                        activateInterrupt(i2cHal);
                    }

                    status = HAL_I2C_Init(&current->handle.i2c);
                    break;
                }
                case I2C_MODE_FAST_MODE_PLUS:
                {
                    if (i2cHal->type != HAL_I2C_MODE_MASTER)
                    {
                        break;
                    }
                    current->handle.i2cfmp.Instance = i2cHal->instance.i2cfmp;
                    current->handle.i2cfmp.Init = i2cHal->configuration.i2cfmp;

                    status = HAL_FMPI2C_Init(&current->handle.i2cfmp);
                    if (status != HAL_OK)
                    {
                        break;
                    }
                    status = HAL_FMPI2CEx_ConfigAnalogFilter(&current->handle.i2cfmp, FMPI2C_ANALOGFILTER_ENABLE);
                    if (status != HAL_OK)
                    {
                        break;
                    }
                    HAL_FMPI2CEx_EnableFastModePlus(FMPI2C_FASTMODEPLUS_SCL);
                    HAL_FMPI2CEx_EnableFastModePlus(FMPI2C_FASTMODEPLUS_SDA);
                    break;
                }
                default:
                    break;
            }

            if (status == HAL_OK)
            {
                current->userCount++;
                peripheral = current;
                break;
            }
        }
    }

    return peripheral;
}

static I2cPeripheral* acquireI2cPeripheral(const Stm32F4I2cHal* i2cHal)
{
    I2cPeripheral* peripheral = getI2cPeripheral(i2cHal);

    peripheral = peripheral == NULL ? getNewI2cPeripheral(i2cHal) : peripheral;

    return peripheral;
}

static Context* getContextByI2CHandleSlaveOnly(I2C_HandleTypeDef* hi2c)
{
    Context* ctx = NULL;
    I2cPeripheral* peripheral = NULL;

    for (size_t index = 0; index < DATA_ARRAY_LENGTH(i2cPeripheralArray); index++)
    {
        if (&i2cPeripheralArray[index].handle.i2c == hi2c)
        {
            peripheral = &i2cPeripheralArray[index];
        }
    }

    if (peripheral != NULL)
    {
        for (size_t index = 0; index < DATA_ARRAY_LENGTH(contextArray); index++)
        {
            if (contextArray[index].peripheral == peripheral)
            {
                ctx = &contextArray[index];
            }
        }
    }

    return ctx;
}

static bool isInListeningMode(Context* ctx)
{
    return ctx->mode == I2C_SLAVE_MODE_LISTENING;
}

static void slaveRxCompleted(I2C_HandleTypeDef* hi2c)
{
    Context* ctx = getContextByI2CHandleSlaveOnly(hi2c);

    if (ctx != NULL && ctx->slave.cb != NULL)
    {
        // TODO: Find a way to determine the RX data length
        ctx->slave.cb(&ctx->slaveDriver, ctx->slave.arg, I2C_SLAVE_WRITE_RECEIVED, ctx->slave.buffer,
                      (hi2c->XferSize - hi2c->XferCount));
    }
}

static void listenCompleted(I2C_HandleTypeDef* hi2c)
{
    Context* ctx = getContextByI2CHandleSlaveOnly(hi2c);

    if (ctx != NULL && isInListeningMode(ctx))
    {
        HAL_I2C_EnableListen_IT(hi2c);
    }
}

static void errorCallback(I2C_HandleTypeDef* hi2c)
{
    // Process again IRQ for I2C, we may have dropped an event.
    I2C1_EV_IRQHandler();

    (void)hi2c;
}

static void addrCallback(I2C_HandleTypeDef* hi2c, uint8_t TransferDirection, uint16_t AddrMatchCode)
{
    Context* ctx = getContextByI2CHandleSlaveOnly(hi2c);

    if (ctx != NULL && ctx->slave.cb != NULL && ctx->hal->configuration.i2c.OwnAddress1 == AddrMatchCode)
    {
        I2CEvent event;

        switch (TransferDirection)
        {
            case I2C_DIRECTION_RECEIVE:
                event = I2C_SLAVE_READ_REQUEST;
                break;
            case I2C_DIRECTION_TRANSMIT:
                event = I2C_SLAVE_WRITE_REQUEST;
                break;
            default:
                return;
        }

        ctx->slave.cb(&ctx->slaveDriver, ctx->slave.arg, event, NULL, 0);
    }
}

static I2C_HandleTypeDef* getI2CHandle(Context* ctx)
{
    if (ctx->peripheral->mode != I2C_MODE_STANDARD)
    {
        return NULL;
    }

    return &ctx->peripheral->handle.i2c;
}

static bool slaveRegisterCallback(Context* ctx)
{
    I2C_HandleTypeDef* hi2c = getI2CHandle(ctx);

    if (hi2c == NULL)
    {
        assert("Cannot retrieve ST I2C instance");
        return false;
    }

    bool res = HAL_I2C_RegisterCallback(hi2c, HAL_I2C_SLAVE_RX_COMPLETE_CB_ID, slaveRxCompleted) == HAL_OK;
    res = res && HAL_I2C_RegisterCallback(hi2c, HAL_I2C_ERROR_CB_ID, errorCallback) == HAL_OK;
    res = res && HAL_I2C_RegisterCallback(hi2c, HAL_I2C_LISTEN_COMPLETE_CB_ID, listenCompleted) == HAL_OK;
    res = res && HAL_I2C_RegisterAddrCallback(hi2c, addrCallback) == HAL_OK;

    return res;
}


/*
 * Public Section
 */
const I2c* stm32f4I2cHalInit(const Stm32F4I2cHal* i2cHal)
{
    assert(i2cHal != NULL);

    if (i2cHal == NULL)
    {
        return NULL;
    }

    if (i2cHal->type != HAL_I2C_MODE_MASTER)
    {
        return NULL;
    }

    if (!isInitialized)
    {
        initializeCtx();
    }

    bool res = stm32f4GpioHalInitRaw(&i2cHal->scl) && stm32f4GpioHalInitRaw(&i2cHal->sda);
    STM32_I2C_UTILS_UNLOCK_SDA(res, portName(i2cHal), Stm32F4GpioHal, i2cHal->scl, i2cHal->sda);
    Context* ctx = res ? acquireContext(i2cHal) : NULL;

    assert(ctx != NULL);

    return ctx == NULL ? NULL : &ctx->masterDriver;
}

static int32_t i2cHalWrite(const I2c* i2c, uint8_t address, const void* data, size_t num)
{
    assert(i2c != NULL);
    assert(data != NULL);
    assert(isValidPtr((uintptr_t)i2c));

    address = address << 1;

    if (i2c == NULL || data == NULL || isValidPtr((uintptr_t)i2c) == false)
    {
        return ARM_DRIVER_ERROR_PARAMETER;
    }

    if (num == 0)
    {
        return ARM_DRIVER_OK;
    }

    Context* ctx = container_of(i2c, Context, masterDriver);

    HAL_StatusTypeDef result = HAL_ERROR;
    switch (ctx->peripheral->mode)
    {
        case I2C_MODE_STANDARD:
        {
            result =
                HAL_I2C_Master_Transmit(&ctx->peripheral->handle.i2c, address, (void*)data, num, ctx->hal->timeout);
            break;
        }
        case I2C_MODE_FAST_MODE_PLUS:
        {
            result = HAL_FMPI2C_Master_Transmit(&ctx->peripheral->handle.i2cfmp, address, (void*)data, num,
                                                ctx->hal->timeout);
            break;
        }
        default:
            break;
    }

    return convertToArmReturnCode(result);
}

static int32_t i2cHalWriteMem(const I2c* i2c, uint8_t deviceAddress, uint32_t address, uint8_t addressLength,
                              const void* data, size_t num)
{
    assert(i2c != NULL);
    assert(data != NULL);
    assert(isValidPtr((uintptr_t)i2c));

    deviceAddress = deviceAddress << 1;

    if (i2c == NULL || data == NULL || isValidPtr((uintptr_t)i2c) == false || addressLength < 1 || addressLength > 2)
    {
        return ARM_DRIVER_ERROR_PARAMETER;
    }

    if (num == 0)
    {
        return ARM_DRIVER_OK;
    }

    Context* ctx = container_of(i2c, Context, masterDriver);

    uint16_t memAddressSize = addressLength == 1 ? I2C_MEMADD_SIZE_8BIT : I2C_MEMADD_SIZE_16BIT;

    HAL_StatusTypeDef result = HAL_ERROR;
    switch (ctx->peripheral->mode)
    {
        case I2C_MODE_STANDARD:
        {
            result = HAL_I2C_Mem_Write(&ctx->peripheral->handle.i2c, deviceAddress, address, memAddressSize,
                                       (void*)data, num, ctx->hal->timeout);
            break;
        }
        case I2C_MODE_FAST_MODE_PLUS:
        {
            result = HAL_FMPI2C_Mem_Write(&ctx->peripheral->handle.i2cfmp, deviceAddress, address, memAddressSize,
                                          (void*)data, num, ctx->hal->timeout);
            break;
        }
        default:
            break;
    }

    return convertToArmReturnCode(result);
}

static int32_t i2cHalRead(const I2c* i2c, uint8_t address, void* data, size_t num)
{
    assert(i2c != NULL);
    assert(data != NULL);
    assert(isValidPtr((uintptr_t)i2c));

    address = address << 1;

    if (i2c == NULL || data == NULL || isValidPtr((uintptr_t)i2c) == false)
    {
        return ARM_DRIVER_ERROR_PARAMETER;
    }

    if (num == 0)
    {
        return ARM_DRIVER_OK;
    }

    Context* ctx = container_of(i2c, Context, masterDriver);

    HAL_StatusTypeDef result = HAL_ERROR;
    switch (ctx->peripheral->mode)
    {
        case I2C_MODE_STANDARD:
        {
            result = HAL_I2C_Master_Receive(&ctx->peripheral->handle.i2c, address, data, num, ctx->hal->timeout);
            break;
        }
        case I2C_MODE_FAST_MODE_PLUS:
        {
            result = HAL_FMPI2C_Master_Receive(&ctx->peripheral->handle.i2cfmp, address, data, num, ctx->hal->timeout);
            break;
        }
        default:
            break;
    }

    return convertToArmReturnCode(result);
}

static int32_t i2cHalReadMem(const I2c* i2c, uint8_t deviceAddress, uint32_t address, uint8_t addressLength, void* data,
                             size_t num)
{
    assert(i2c != NULL);
    assert(data != NULL);
    assert(isValidPtr((uintptr_t)i2c));

    deviceAddress = deviceAddress << 1;

    if (i2c == NULL || data == NULL || isValidPtr((uintptr_t)i2c) == false || addressLength < 1 || addressLength > 2)
    {
        return ARM_DRIVER_ERROR_PARAMETER;
    }

    if (num == 0)
    {
        return ARM_DRIVER_OK;
    }

    Context* ctx = container_of(i2c, Context, masterDriver);

    uint16_t memAddressSize = addressLength == 1 ? I2C_MEMADD_SIZE_8BIT : I2C_MEMADD_SIZE_16BIT;

    HAL_StatusTypeDef result = HAL_ERROR;
    switch (ctx->peripheral->mode)
    {
        case I2C_MODE_STANDARD:
        {
            result = HAL_I2C_Mem_Read(&ctx->peripheral->handle.i2c, deviceAddress, address, memAddressSize, (void*)data,
                                      num, ctx->hal->timeout);
            break;
        }
        case I2C_MODE_FAST_MODE_PLUS:
        {
            result = HAL_FMPI2C_Mem_Read(&ctx->peripheral->handle.i2cfmp, deviceAddress, address, memAddressSize,
                                         (void*)data, num, ctx->hal->timeout);
            break;
        }
        default:
            break;
    }

    return convertToArmReturnCode(result);
}

/*
 * I2C Slave Public
 */

const I2CSlave* stm32f4I2cSlaveHalInit(const Stm32F4I2cHal* i2cHal)
{
    assert(i2cHal != NULL);

    if (i2cHal == NULL)
    {
        return NULL;
    }

    if (i2cHal->type != HAL_I2C_MODE_SLAVE)
    {
        return NULL;
    }

    if (!isInitialized)
    {
        initializeCtx();
    }

    bool res = stm32f4GpioHalInitRaw(&i2cHal->scl) && stm32f4GpioHalInitRaw(&i2cHal->sda);
    Context* ctx = res ? acquireContext(i2cHal) : NULL;

    assert(ctx != NULL);

    if (ctx == NULL)
    {
        return NULL;
    }

    res = slaveRegisterCallback(ctx);

    if (!res)
    {
        return NULL;
    }

    ctx->mode = I2C_SLAVE_MODE_NOT_LISTENING;

    return &ctx->slaveDriver;
}

static bool i2cSlaveRegister(const I2CSlave* i2c, I2CSlaveCallback cb, void* arg)
{
    assert(i2c != NULL);
    assert(cb != NULL);

    if (i2c == NULL || cb == NULL)
    {
        return false;
    }

    Context* ctx = container_of(i2c, Context, slaveDriver);

    bool res = false;
    I2C_HandleTypeDef* hi2c = getI2CHandle(ctx);

    if (ctx->slave.cb == NULL && hi2c != NULL)
    {
        ctx->slave.cb = cb;
        ctx->slave.arg = arg;
        res = true;
    }

    return res;
}

static bool i2cSlaveUnregister(const I2CSlave* i2c)
{
    assert(i2c != NULL);

    if (i2c == NULL)
    {
        return false;
    }

    bool res = false;

    Context* ctx = container_of(i2c, Context, slaveDriver);
    I2C_HandleTypeDef* hi2c = getI2CHandle(ctx);

    if (ctx->slave.cb != NULL && hi2c != NULL)
    {
        res = true;

        if (isInListeningMode(ctx))
        {
            ctx->mode = I2C_SLAVE_MODE_NOT_LISTENING;
            res = HAL_I2C_DisableListen_IT(hi2c) == HAL_OK;
        }

        if (res)
        {
            ctx->slave.cb = NULL;
            ctx->slave.arg = NULL;
        }
    }

    return res;
}

static bool i2cSlaveSetReceiving(const I2CSlave* i2c)
{
    assert(i2c != NULL);

    if (i2c == NULL)
    {
        return false;
    }

    Context* ctx = container_of(i2c, Context, slaveDriver);

    bool res = false;

    I2C_HandleTypeDef* hi2c = getI2CHandle(ctx);

    res = hi2c != NULL;

    if (isInListeningMode(ctx))
    {
        res = res &&
              HAL_I2C_Slave_Seq_Receive_IT(hi2c, ctx->slave.buffer, I2C_SLAVE_BUFFER_LENGTH, I2C_FIRST_FRAME) == HAL_OK;
    }
    else
    {
        res = res && HAL_I2C_Slave_Receive_IT(hi2c, ctx->slave.buffer, I2C_SLAVE_BUFFER_LENGTH) == HAL_OK;
    }

    return res;
}

static bool i2cSlaveSetTransmit(const I2CSlave* i2c, const void* data, size_t length)
{
    assert(i2c != NULL);

    if (i2c == NULL)
    {
        return false;
    }

    Context* ctx = container_of(i2c, Context, slaveDriver);

    bool res = length < I2C_SLAVE_BUFFER_LENGTH;

    if (res)
    {
        memcpy(ctx->slave.buffer, data, length);
        ctx->slave.length = length;
    }

    I2C_HandleTypeDef* hi2c = getI2CHandle(ctx);

    res = res && hi2c != NULL;
    if (isInListeningMode(ctx))
    {
        res =
            res && HAL_I2C_Slave_Seq_Transmit_IT(hi2c, ctx->slave.buffer, ctx->slave.length, I2C_FIRST_FRAME) == HAL_OK;
    }
    else
    {
        res = res && HAL_I2C_Slave_Transmit_IT(hi2c, ctx->slave.buffer, ctx->slave.length) == HAL_OK;
    }

    return res;
}

static bool i2cSlaveSetMode(const I2CSlave* i2c, I2CSlaveMode mode)
{
    if (i2c == NULL || mode > I2C_SLAVE_MODE_LISTENING)
    {
        return false;
    }

    Context* ctx = container_of(i2c, Context, slaveDriver);
    I2C_HandleTypeDef* hi2c = getI2CHandle(ctx);
    bool res = false;

    if (mode == I2C_SLAVE_MODE_LISTENING && ctx->slave.cb == NULL)
    {
        assert("Cannot set to listening mode when no client is registered this driver instance");
        return false;
    }

    ctx->mode = mode;

    if (isInListeningMode(ctx))
    {
        res = HAL_I2C_EnableListen_IT(hi2c) == HAL_OK;
    }
    else
    {
        res = HAL_I2C_DisableListen_IT(hi2c) == HAL_OK;
    }

    return res;
}

/*
 * Private Section
 */

static const I2c i2cDriverDef = {
    .write = i2cHalWrite,
    .writeMem = i2cHalWriteMem,
    .read = i2cHalRead,
    .readMem = i2cHalReadMem,
};

static const I2CSlave i2CSlaveDef = {
    .setMode = i2cSlaveSetMode,
    .registerCb = i2cSlaveRegister,
    .unregister = i2cSlaveUnregister,
    .setTx = i2cSlaveSetTransmit,
    .setRx = i2cSlaveSetReceiving,
};

UNIT_TEST_FUNCTION(void stm32f4I2cHalCleanUp(void) {
    isInitialized = false;
    memset(contextArray, 0, sizeof(contextArray));
    memset(i2cPeripheralArray, 0, sizeof(i2cPeripheralArray));
})
