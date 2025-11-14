/*
 * All rights reserved, (c) 2023, This software was developed and is the property of BOREAS TECHNOLOGIES INC.
 * Any use, reproduction and modification of this source code must be in compliance with BOREAS TECHNOLOGIES INC.
 */

#include "i3cStm32h5.h"

#include <assert.h>
#include <boreasHalMcu/CMSIS/Driver_Common.h>
#include <boreasHalMcu/drivers/i2c/i2c.h>
#include <boreasUtils/data.h>
#include <string.h>

#include "mcuPeripheralDef.h"
#include "stm32_assert.h"
#include "stm32h5xx_hal_rcc.h"

#define I3C_SLAVE_BUFFER_LENGTH (150)

typedef struct
{
    uint8_t targetId;
    uint64_t pid;
    uint8_t bcr;
    uint8_t dcr;
    uint8_t dynamicAddress;
    I3cTarget driver;
} TargetCtx;

typedef struct
{
    bool isAllocated;
    Stm32H5I3cHal* hal;
    I3cController driver;
    I2c legacyDriver;

    uint8_t nbTargetDescriptors;
    I3cTargetDescriptor targetDescriptors[NBR_OF_I3C_TARGET_PER_CONTROLLER];

    uint8_t nbTargets;
    TargetCtx targetCtxArray[NBR_OF_I3C_TARGET_PER_CONTROLLER];
} Context;

static const I3cController i3cControllerDriverDef;
static const I3cTarget i3cTargetDriverDef;
static const I2c i2cDriverDef;

static bool isInitialized = false;
static Context contextArray[NBR_OF_I3C_CONTROLLER];

/*
 * Private Section
 */

static bool isValidPtr(uintptr_t ptr);
static void initializeCtx(void);
static bool initPortClock(Stm32H5I3cHal* i3cHal);
static Context* getContextFromHal(Stm32H5I3cHal* i3cHal);
static Context* acquireContext(Stm32H5I3cHal* i3cHal);

static bool isValidPtr(uintptr_t ptr)
{
    return ((ptr >= ((uintptr_t)contextArray)) && (ptr < (((uintptr_t)contextArray) + sizeof(contextArray))));
}

static void initializeCtx(void)
{
    memset(contextArray, 0, sizeof(contextArray));
    isInitialized = true;
}

static bool initPortClock(Stm32H5I3cHal* i3cHal)
{
    RCC_PeriphCLKInitTypeDef periphClkInitStruct = {0};

    if (i3cHal->handle.Instance == I3C1)
    {
        periphClkInitStruct.PeriphClockSelection = RCC_PERIPHCLK_I3C1;
        periphClkInitStruct.I3c1ClockSelection = RCC_I3C1CLKSOURCE_PCLK1;

        if (HAL_RCCEx_PeriphCLKConfig(&periphClkInitStruct) != HAL_OK)
        {
            assert("I3C1 clock selection error");
        }

        __HAL_RCC_I3C1_CLK_ENABLE();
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

static Context* acquireContext(Stm32H5I3cHal* i3cHal)
{

    bool res = stm32h5GpioHalInitRaw(&i3cHal->scl) && stm32h5GpioHalInitRaw(&i3cHal->sda);
    Context* ctx = res ? getContextFromHal(i3cHal) : NULL;

    if (ctx != NULL)
    {
        assert("I3C context already allocated");
    }

    if (i3cHal->handle.Mode != HAL_I3C_MODE_CONTROLLER)
    {
        assert("I3C target type not supported");
    }

    for (uint8_t index = 0; ctx == NULL && index < DATA_ARRAY_LENGTH(contextArray); index++)
    {
        Context* currentCtx = &contextArray[index];

        if (currentCtx->isAllocated == false)
        {
            memcpy(&currentCtx->driver, &i3cControllerDriverDef, sizeof(i3cControllerDriverDef));
            memcpy(&currentCtx->legacyDriver, &i2cDriverDef, sizeof(i2cDriverDef));

            for (size_t i = 0; i < DATA_ARRAY_LENGTH(currentCtx->targetCtxArray); i++)
            {
                memcpy(&currentCtx->targetCtxArray[i].driver, &i3cTargetDriverDef, sizeof(i3cTargetDriverDef));
            }

            currentCtx->hal = i3cHal;
            currentCtx->isAllocated = true;

            ctx = currentCtx;
            break;
        }
    }

    return ctx;
}

static Context* getContextFromHal(Stm32H5I3cHal* i3cHal)
{
    for (uint8_t index = 0; index < DATA_ARRAY_LENGTH(contextArray); index++)
    {
        if (contextArray[index].isAllocated && contextArray[index].hal == i3cHal)
        {
            return &contextArray[index];
        }
    }
    return NULL;
}


static bool getContextFromTarget(const I3cTarget* target, Context** ctx, TargetCtx** targetCtx)
{
    for (size_t i = 0; i < DATA_ARRAY_LENGTH(contextArray); i++)
    {
        for (size_t j = 0; contextArray[i].isAllocated && j < contextArray[i].nbTargets; j++)
        {
            if (&contextArray[i].targetCtxArray[j].driver == target)
            {
                *ctx = &contextArray[i];
                *targetCtx = &contextArray[i].targetCtxArray[j];
                return true;
            }
        }
    }
    return false;
}

static bool initializeI3c(Stm32H5I3cHal* i3cHal)
{
    bool res = initPortClock(i3cHal);
    res = res && (HAL_I3C_Init(&i3cHal->handle) == HAL_OK);
    res = res && (HAL_I3C_SetConfigFifo(&i3cHal->handle, &i3cHal->fifoConfig) == HAL_OK);
    res = res && (HAL_I3C_Ctrl_Config(&i3cHal->handle, &i3cHal->ctrlConfig) == HAL_OK);

    return res;
}

static int32_t i3cHalWrite(const I3cTarget* target, const void* data, size_t num)
{
    assert(target != NULL);
    assert(data != NULL);
    assert(isValidPtr((uintptr_t)target));

    if (target == NULL || data == NULL || isValidPtr((uintptr_t)target) == false)
    {
        return ARM_DRIVER_ERROR_PARAMETER;
    }

    if (num == 0)
    {
        return ARM_DRIVER_OK;
    }

    Context* ctx = NULL;
    TargetCtx* targetCtx = NULL;

    if (!getContextFromTarget(target, &ctx, &targetCtx))
    {
        return ARM_DRIVER_ERROR_PARAMETER;
    }

    I3C_PrivateTypeDef privateDescriptor = {0};
    privateDescriptor.TargetAddr = targetCtx->dynamicAddress;
    privateDescriptor.TxBuf.pBuffer = (void*)data;
    privateDescriptor.TxBuf.Size = num;
    privateDescriptor.Direction = HAL_I3C_DIRECTION_WRITE;

    uint32_t controlBuffer[1];
    I3C_XferTypeDef xfer = {0};

    xfer.CtrlBuf.pBuffer = controlBuffer;
    xfer.CtrlBuf.Size = DATA_ARRAY_LENGTH(controlBuffer);
    xfer.TxBuf.pBuffer = (void*)data;
    xfer.TxBuf.Size = num;

    HAL_StatusTypeDef status =
        HAL_I3C_AddDescToFrame(&ctx->hal->handle, NULL, &privateDescriptor, &xfer, 1, I3C_PRIVATE_WITHOUT_ARB_STOP);

    if (status == HAL_OK)
    {
        status = HAL_I3C_Ctrl_Transmit(&ctx->hal->handle, &xfer, 5000);
    }
    return convertToArmReturnCode(status);
}

static int32_t i3cHalRead(const I3cTarget* target, void* data, size_t num)
{
    assert(target != NULL);
    assert(data != NULL);
    assert(isValidPtr((uintptr_t)target));

    if (target == NULL || data == NULL || isValidPtr((uintptr_t)target) == false)
    {
        return ARM_DRIVER_ERROR_PARAMETER;
    }

    if (num == 0)
    {
        return ARM_DRIVER_OK;
    }

    Context* ctx = NULL;
    TargetCtx* targetCtx = NULL;

    if (!getContextFromTarget(target, &ctx, &targetCtx))
    {
        return ARM_DRIVER_ERROR_PARAMETER;
    }

    I3C_PrivateTypeDef privateDescriptor = {0};

    privateDescriptor.TargetAddr = targetCtx->dynamicAddress;
    privateDescriptor.RxBuf.pBuffer = data;
    privateDescriptor.RxBuf.Size = num;
    privateDescriptor.Direction = HAL_I3C_DIRECTION_READ;

    uint32_t controlBuffer[1];
    I3C_XferTypeDef xfer = {0};

    xfer.CtrlBuf.pBuffer = controlBuffer;
    xfer.CtrlBuf.Size = DATA_ARRAY_LENGTH(controlBuffer);
    xfer.RxBuf.pBuffer = data;
    xfer.RxBuf.Size = num;

    HAL_StatusTypeDef status =
        HAL_I3C_AddDescToFrame(&ctx->hal->handle, NULL, &privateDescriptor, &xfer, 1, I3C_PRIVATE_WITHOUT_ARB_STOP);

    if (status == HAL_OK)
    {
        status = HAL_I3C_Ctrl_Receive(&ctx->hal->handle, &xfer, 5000);
    }

    return convertToArmReturnCode(status);
}

static int32_t i3cHalLegacyRead(const I2c* driver, uint8_t deviceAddress, void* data, size_t num)
{
    assert(driver != NULL);
    assert_param(data != NULL);
    assert_param(isValidPtr((uintptr_t)driver));

    if (driver == NULL || data == NULL || isValidPtr((uintptr_t)driver) == false)
    {
        return ARM_DRIVER_ERROR_PARAMETER;
    }

    if (num == 0)
    {
        return ARM_DRIVER_OK;
    }

    const Context* ctx = container_of(driver, Context, legacyDriver);

    I3C_PrivateTypeDef privateDescriptor = {0};

    privateDescriptor.TargetAddr = deviceAddress;
    privateDescriptor.RxBuf.pBuffer = data;
    privateDescriptor.RxBuf.Size = num;
    privateDescriptor.Direction = HAL_I3C_DIRECTION_READ;

    uint32_t controlBuffer[1];
    I3C_XferTypeDef xfer = {0};

    xfer.CtrlBuf.pBuffer = controlBuffer;
    xfer.CtrlBuf.Size = DATA_ARRAY_LENGTH(controlBuffer);
    xfer.RxBuf.pBuffer = data;
    xfer.RxBuf.Size = num;

    HAL_StatusTypeDef status =
        HAL_I3C_AddDescToFrame(&ctx->hal->handle, NULL, &privateDescriptor, &xfer, 1, I2C_PRIVATE_WITHOUT_ARB_STOP);

    if (status == HAL_OK)
    {
        status = HAL_I3C_Ctrl_Receive(&ctx->hal->handle, &xfer, 5000);
    }

    return convertToArmReturnCode(status);
}

static int32_t i3cHalLegacyReadMem(const I2c* driver, uint8_t deviceAddress, uint32_t address, uint8_t addressLength,
                                   void* data, size_t num)
{
    assert_param(driver != NULL);
    assert_param(data != NULL);
    assert_param(isValidPtr((uintptr_t)driver));

    if (driver == NULL || data == NULL || isValidPtr((uintptr_t)driver) == false)
    {
        return ARM_DRIVER_ERROR_PARAMETER;
    }

    if (num == 0)
    {
        return ARM_DRIVER_OK;
    }

    const Context* ctx = container_of(driver, Context, legacyDriver);

    I3C_PrivateTypeDef privateDescriptor = {0};

    endian_reverse_array((uint8_t*)&address, 2);

    privateDescriptor.TargetAddr = deviceAddress;
    privateDescriptor.TxBuf.pBuffer = (uint8_t*)&address;
    privateDescriptor.TxBuf.Size = addressLength;
    privateDescriptor.Direction = HAL_I3C_DIRECTION_WRITE;

    uint32_t controlBuffer[1];
    I3C_XferTypeDef xfer = {0};

    xfer.CtrlBuf.pBuffer = controlBuffer;
    xfer.CtrlBuf.Size = DATA_ARRAY_LENGTH(controlBuffer);
    xfer.TxBuf.pBuffer = (uint8_t*)&address;
    xfer.TxBuf.Size = addressLength;

    HAL_StatusTypeDef status =
        HAL_I3C_AddDescToFrame(&ctx->hal->handle, NULL, &privateDescriptor, &xfer, 1, I2C_PRIVATE_WITHOUT_ARB_RESTART);

    if (status == HAL_OK)
    {
        status = HAL_I3C_Ctrl_Transmit(&ctx->hal->handle, &xfer, 5000);
    }

    privateDescriptor.RxBuf.pBuffer = (void*)data;
    privateDescriptor.RxBuf.Size = num;
    privateDescriptor.Direction = HAL_I3C_DIRECTION_READ;

    xfer.CtrlBuf.pBuffer = controlBuffer;
    xfer.CtrlBuf.Size = DATA_ARRAY_LENGTH(controlBuffer);
    xfer.RxBuf.pBuffer = (void*)data;
    xfer.RxBuf.Size = num;

    if (status == HAL_OK)
    {
        status =
            HAL_I3C_AddDescToFrame(&ctx->hal->handle, NULL, &privateDescriptor, &xfer, 1, I2C_PRIVATE_WITHOUT_ARB_STOP);
    }

    if (status == HAL_OK)
    {
        status = HAL_I3C_Ctrl_Receive(&ctx->hal->handle, &xfer, 5000);
    }

    return convertToArmReturnCode(status);
}

static int32_t i3cHalLegacyWrite(const I2c* driver, uint8_t deviceAddress, const void* data, size_t num)
{
    assert_param(driver != NULL);
    assert_param(data != NULL);
    assert_param(isValidPtr((uintptr_t)driver));

    if (driver == NULL || data == NULL || isValidPtr((uintptr_t)driver) == false)
    {
        return ARM_DRIVER_ERROR_PARAMETER;
    }

    if (num == 0)
    {
        return ARM_DRIVER_OK;
    }

    const Context* ctx = container_of(driver, Context, legacyDriver);

    I3C_PrivateTypeDef privateDescriptor = {0};

    privateDescriptor.TargetAddr = deviceAddress;
    privateDescriptor.TxBuf.pBuffer = (uint8_t*)data;
    privateDescriptor.TxBuf.Size = num;
    privateDescriptor.Direction = HAL_I3C_DIRECTION_WRITE;

    uint32_t controlBuffer[1];
    I3C_XferTypeDef xfer = {0};

    xfer.CtrlBuf.pBuffer = controlBuffer;
    xfer.CtrlBuf.Size = DATA_ARRAY_LENGTH(controlBuffer);
    xfer.TxBuf.pBuffer = (uint8_t*)data;
    xfer.TxBuf.Size = num;

    HAL_StatusTypeDef status =
        HAL_I3C_AddDescToFrame(&ctx->hal->handle, NULL, &privateDescriptor, &xfer, 1, I2C_PRIVATE_WITHOUT_ARB_RESTART);

    if (status == HAL_OK)
    {
        status = HAL_I3C_Ctrl_Transmit(&ctx->hal->handle, &xfer, 5000);
    }

    return convertToArmReturnCode(status);
}

static int32_t i3cHalLegacyWriteMem(const I2c* driver, uint8_t deviceAddress, uint32_t address, uint8_t addressLength,
                                    const void* data, size_t num)
{
    assert_param(driver != NULL);
    assert_param(data != NULL);
    assert_param(isValidPtr((uintptr_t)driver));

    if (driver == NULL || data == NULL || isValidPtr((uintptr_t)driver) == false)
    {
        return ARM_DRIVER_ERROR_PARAMETER;
    }

    if (num == 0)
    {
        return ARM_DRIVER_OK;
    }

    const Context* ctx = container_of(driver, Context, legacyDriver);

    I3C_PrivateTypeDef privateDescriptor = {0};

    endian_reverse_array((uint8_t*)&address, addressLength);

    // FIXME Avoid to create a buffer on the stack
    uint8_t tmpBuffer[addressLength + num];
    memcpy(tmpBuffer, &address, addressLength);
    memcpy(tmpBuffer + addressLength, data, num);

    privateDescriptor.TargetAddr = deviceAddress;
    privateDescriptor.TxBuf.pBuffer = (uint8_t*)tmpBuffer;
    privateDescriptor.TxBuf.Size = addressLength + num;
    privateDescriptor.Direction = HAL_I3C_DIRECTION_WRITE;

    uint32_t controlBuffer[1];
    I3C_XferTypeDef xfer = {0};

    xfer.CtrlBuf.pBuffer = controlBuffer;
    xfer.CtrlBuf.Size = DATA_ARRAY_LENGTH(controlBuffer);
    xfer.TxBuf.pBuffer = (uint8_t*)tmpBuffer;
    xfer.TxBuf.Size = addressLength + num;

    HAL_StatusTypeDef status =
        HAL_I3C_AddDescToFrame(&ctx->hal->handle, NULL, &privateDescriptor, &xfer, 1, I2C_PRIVATE_WITHOUT_ARB_RESTART);

    if (status == HAL_OK)
    {
        status = HAL_I3C_Ctrl_Transmit(&ctx->hal->handle, &xfer, 5000);
    }

    return convertToArmReturnCode(status);
}

static I3cTargetDescriptor* getTargetDescriptorWithBcrDcrPic(Context* ctx, uint64_t bcrDcrPid)
{
    for (uint8_t i = 0; i < ctx->nbTargetDescriptors; i++)
    {
        if (ctx->targetDescriptors[i].expectedBcrDcrPic == bcrDcrPid)
        {
            return &ctx->targetDescriptors[i];
        }
    }
    return NULL;
}

#define PID_SIZE (6)
#define PID_MASK (0x0000FFFFFFFFFFFF)

#define DCR_MASK (0x00000000000000FF)
#define DCR_SHIFT (56)

static bool i3cHalDiscovery(const I3cController* controller)
{
    assert_param(controller != NULL);
    assert_param(isValidPtr((uintptr_t)controller));

    if (controller == NULL || isValidPtr((uintptr_t)controller) == false)
    {
        return ARM_DRIVER_ERROR_PARAMETER;
    }

    Context* ctx = container_of(controller, Context, driver);

    /*##- Start the transmission process ##############################################*/
    /* Assign dynamic address processus */

    HAL_StatusTypeDef status = HAL_OK;

    ctx->nbTargets = 0;
    uint64_t bcrDcrPid = 0;

    do
    {
        status = HAL_I3C_Ctrl_DynAddrAssign(&ctx->hal->handle, &bcrDcrPid, I3C_RSTDAA_THEN_ENTDAA, 5000);
        if (status == HAL_BUSY)
        {
            const I3cTargetDescriptor* targetDesc = getTargetDescriptorWithBcrDcrPic(ctx, bcrDcrPid);

            if (targetDesc == NULL)
            {
                assert("I3C target unknown");
            }
            else
            {
                TargetCtx* targetCtx = &ctx->targetCtxArray[ctx->nbTargets];

                targetCtx->pid = bcrDcrPid & PID_MASK;
                endian_reverse_array((uint8_t*)&targetCtx->pid, PID_SIZE);
                targetCtx->bcr = __HAL_I3C_GET_BCR(bcrDcrPid);
                targetCtx->dcr = (bcrDcrPid >> DCR_SHIFT) & DCR_MASK;
                targetCtx->targetId = targetDesc->targetId;
                targetCtx->dynamicAddress = targetDesc->dynamicAddr;

                HAL_I3C_Ctrl_SetDynAddr(&ctx->hal->handle, targetCtx->dynamicAddress);

                ctx->nbTargets++;
            }
        }
    }
    while (status == HAL_BUSY);

    return status == HAL_OK;
}

static uint8_t i3cHalGetNbTargets(const I3cController* controller)
{
    assert_param(controller != NULL);
    assert_param(isValidPtr((uintptr_t)controller));

    if (controller == NULL || isValidPtr((uintptr_t)controller) == false)
    {
        return 0;
    }

    Context* ctx = container_of(controller, Context, driver);

    return ctx->nbTargets;
}

static I3cTarget* i3cHalGetTarget(const I3cController* controller, uint8_t targetId)
{
    assert_param(controller != NULL);
    assert_param(isValidPtr((uintptr_t)controller));

    if (controller == NULL || isValidPtr((uintptr_t)controller) == false)
    {
        return NULL;
    }

    Context* ctx = container_of(controller, Context, driver);

    for (uint8_t i = 0; i < ctx->nbTargets; i++)
    {
        if (ctx->targetCtxArray[i].targetId == targetId)
        {
            return &ctx->targetCtxArray[i].driver;
        }
    }
    return NULL;
}

static bool i3cHalSetTargetDescriptors(const I3cController* controller, const I3cTargetDescriptor* descriptors,
                                       uint8_t nbDescriptors)
{
    assert_param(controller != NULL);
    assert_param(isValidPtr((uintptr_t)controller));

    if (controller == NULL || isValidPtr((uintptr_t)controller) == false)
    {
        return NULL;
    }

    Context* ctx = container_of(controller, Context, driver);

    if (nbDescriptors > NBR_OF_I3C_TARGET_PER_CONTROLLER)
    {
        return false;
    }

    memcpy(ctx->targetDescriptors, descriptors, nbDescriptors * sizeof(I3cTargetDescriptor));
    ctx->nbTargetDescriptors = nbDescriptors;
    ctx->nbTargets = 0;

    return true;
}

static const I3cController i3cControllerDriverDef = {
    .discovery = i3cHalDiscovery,
    .setTargetDescriptors = i3cHalSetTargetDescriptors,
    .getNbTargets = i3cHalGetNbTargets,
    .getTarget = i3cHalGetTarget,
};

static const I3cTarget i3cTargetDriverDef = {
    .read = i3cHalRead,
    .write = i3cHalWrite,
};

static const I2c i2cDriverDef = {
    .read = i3cHalLegacyRead,
    .readMem = i3cHalLegacyReadMem,
    .write = i3cHalLegacyWrite,
    .writeMem = i3cHalLegacyWriteMem,
};

/*
 * Public Section
 */

const I3cController* stm32h5I3cHalControllerInit(Stm32H5I3cHal* i3cHal)
{
    assert(i3cHal != NULL);

    if (i3cHal == NULL)
    {
        return false;
    }

    if (!isInitialized)
    {
        initializeCtx();
    }

    Context* ctx = acquireContext(i3cHal);

    assert(ctx != NULL);

    if (ctx == NULL)
    {
        return false;
    }
    else
    {
        initializeI3c(i3cHal);
    }

    return &ctx->driver;
}


const I2c* stm32h5I3cHalGetLegacyI2c(const I3cController* controller)
{
    if (controller == NULL)
    {
        return NULL;
    }

    const Context* ctx = container_of(controller, Context, driver);

    return &ctx->legacyDriver;
}

bool stm32h5I3cHalControllerUnInit(const I3cController* controller)
{

    return false;
}
