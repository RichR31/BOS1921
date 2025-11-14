/*
 * All rights reserved, (c) 2023, This software was developed and is the property of BOREAS TECHNOLOGIES INC.
 * Any use, reproduction and modification of this source code must be in compliance with BOREAS TECHNOLOGIES INC.
 */

#include "spiStm32u5.h"

#include <assert.h>
#include <boreasHalMcu/CMSIS/Driver_Common.h>
#include <string.h>

#include "boreasUtils/data.h"
#include "boreasUtils/unitTest.h"
#include "gpioStm32u5.h"
#include "mcuPeripheralDef.h"
#include "stm32u5xx_hal_rcc.h"
#include "stm32u5xx_hal_spi.h"

typedef struct
{
    uint8_t userCount;
    SPI_HandleTypeDef handle;
} SpiPeripheral;

typedef struct
{
    bool isAllocated;

    const Stm32U5SpiHal* hal;
    Spi driver;
    SpiPeripheral* peripheral;
} Context;

static const Spi spiDriverDef;

static bool isInitialized = false;
static SpiPeripheral spiPeripheralArray[NBR_OF_SPI];
static Context contextArray[NBR_OF_SPI];

/*
 * Private Section
 */

static bool isValidPtr(uintptr_t ptr);

static void initializeCtx(void);

static void initDriverFct(Spi* driver);
static bool initPortClock(const Stm32U5SpiHal* spiHal);
static bool isSameSpiPort(const Stm32U5SpiHal* a, const Stm32U5SpiHal* b);
static Context* getContextFromHal(const Stm32U5SpiHal* spiHal);
static Context* acquireContext(const Stm32U5SpiHal* spiHal);
static SpiPeripheral* acquireSpiPeripheral(const Stm32U5SpiHal* spiHal);

static bool isValidPtr(uintptr_t ptr)
{
    return ((ptr >= ((uintptr_t)contextArray)) && (ptr < (((uintptr_t)contextArray) + sizeof(contextArray))));
}

static void initializeCtx(void)
{
    memset(spiPeripheralArray, 0, sizeof(spiPeripheralArray));
    memset(contextArray, 0, sizeof(contextArray));
    isInitialized = true;
}

static void initDriverFct(Spi* driver)
{
    memcpy(driver, &spiDriverDef, sizeof(spiDriverDef));
}

static bool initPortClock(const Stm32U5SpiHal* spiHal)
{
    if (spiHal->instance == SPI1)
    {
        __HAL_RCC_SPI1_CLK_ENABLE();
        return true;
    }
    if (spiHal->instance == SPI2)
    {
        __HAL_RCC_SPI2_CLK_ENABLE();
        return true;
    }
    if (spiHal->instance == SPI3)
    {
        __HAL_RCC_SPI3_CLK_ENABLE();
        return true;
    }

    return false;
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

bool isSameSpiPeripheral(const Spi* spiA, const Spi* spiB)
{
    if (spiA == spiB)
    {
        return true;
    }

    if (spiA == NULL || spiB == NULL || !isValidPtr((uintptr_t)spiA) || !isValidPtr((uintptr_t)spiB))
    {
        return false;
    }

    Context* ctxA = container_of(spiA, Context, driver);
    Context* ctxB = container_of(spiB, Context, driver);

    return ctxA->peripheral == ctxB->peripheral;
}

static bool isSameSpiPort(const Stm32U5SpiHal* a, const Stm32U5SpiHal* b)
{
    return a->instance == b->instance;
}

static Context* acquireContext(const Stm32U5SpiHal* spiHal)
{
    Context* ctx = getContextFromHal(spiHal);

    for (uint32_t index = 0; ctx == NULL && index < DATA_ARRAY_LENGTH(contextArray); index++)
    {
        Context* currentCtx = &contextArray[index];

        if (currentCtx->isAllocated == false)
        {
            currentCtx->hal = spiHal;

            SpiPeripheral* spiPeripheral = acquireSpiPeripheral(spiHal);

            if (spiPeripheral != NULL)
            {
                currentCtx->peripheral = spiPeripheral;

                initDriverFct(&currentCtx->driver);

                currentCtx->isAllocated = true;

                ctx = currentCtx;
                break;
            }
        }
    }

    return ctx;
}

/*static bool releaseContext(Context* ctx)
{
    bool res = true;
    if (ctx == NULL)
    {
        return false;
    }

    if (!releaseSpiPeripheral(ctx->peripheral))
    {
        res = false;
    }

    memset(ctx, 0, sizeof(Context));

    return res;
}*/

static Context* getContextFromHal(const Stm32U5SpiHal* spiHal)
{
    for (uint32_t index = 0; index < DATA_ARRAY_LENGTH(contextArray); index++)
    {
        if (contextArray[index].isAllocated && contextArray[index].hal == spiHal)
        {
            return &contextArray[index];
        }
    }
    return NULL;
}

static Context* getContextFromPeripheral(const SpiPeripheral* peripheral)
{
    for (uint32_t index = 0; index < DATA_ARRAY_LENGTH(contextArray); index++)
    {
        if (contextArray[index].isAllocated && contextArray[index].peripheral == peripheral)
        {
            return &contextArray[index];
        }
    }
    return NULL;
}

static SpiPeripheral* getSpiPeripheral(const Stm32U5SpiHal* spiHal)
{
    SpiPeripheral* peripheral = NULL;

    for (uint_fast8_t index = 0; index < DATA_ARRAY_LENGTH(spiPeripheralArray) && peripheral == NULL; index++)
    {
        SpiPeripheral* currentPeripheral = &spiPeripheralArray[index];
        Context* peripheralCtx = NULL;

        if (currentPeripheral->userCount > 0)
        {
            peripheralCtx = getContextFromPeripheral(currentPeripheral);
        }

        if (peripheralCtx != NULL && isSameSpiPort(peripheralCtx->hal, spiHal))
        {
            currentPeripheral->userCount++;

            peripheral = currentPeripheral;
            break;
        }
    }

    return peripheral;
}

static SpiPeripheral* getNewSpiPeripheral(const Stm32U5SpiHal* spiHal)
{
    SpiPeripheral* peripheral = NULL;

    for (uint_fast8_t index = 0; index < DATA_ARRAY_LENGTH(spiPeripheralArray); index++)
    {
        SpiPeripheral* current = &spiPeripheralArray[index];

        if (current->userCount == 0)
        {
            if (!initPortClock(spiHal))
            {
                break;
            }

            current->handle.Instance = (SPI_TypeDef*)spiHal->instance;
            current->handle.Init = spiHal->configuration;

            HAL_StatusTypeDef status = HAL_SPI_Init(&current->handle);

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

static SpiPeripheral* acquireSpiPeripheral(const Stm32U5SpiHal* spiHal)
{
    SpiPeripheral* peripheral = getSpiPeripheral(spiHal);

    peripheral = peripheral == NULL ? getNewSpiPeripheral(spiHal) : peripheral;

    return peripheral;
}

/*static bool releaseSpiPeripheral(SpiPeripheral* peripheral)
{
    bool res = true;
    if (peripheral == NULL || peripheral->userCount == 0)
    {
        return false;
    }

    if ((--peripheral->userCount) == 0)
    {
        memset(peripheral, 0, sizeof(SpiPeripheral));
    }
    return res;
}
*/
/*
 * Public Section
 */
const Spi* stm32u5SpiHalInit(const Stm32U5SpiHal* spiHal)
{
    assert(spiHal != NULL);

    if (spiHal == NULL)
    {
        return NULL;
    }

    if (!isInitialized)
    {
        initializeCtx();
    }

    // FIX SF-2246
    {
        Stm32U5GpioHal cs = spiHal->cs;
        cs.ioDef.Pull = GPIO_NOPULL;
        cs.ioDef.Mode = GPIO_MODE_OUTPUT_PP;
        HAL_GPIO_Init(cs.ioPort, &cs.ioDef);
        HAL_GPIO_WritePin(cs.ioPort, cs.ioDef.Pin, GPIO_PIN_SET);
    }

    bool res = stm32u5GpioHalInitRaw(&spiHal->mosi);
    res = res && stm32u5GpioHalInitRaw(&spiHal->miso);
    res = res && stm32u5GpioHalInitRaw(&spiHal->sclk);
    res = res && stm32u5GpioHalInitRaw(&spiHal->cs);

    Context* ctx = res ? acquireContext(spiHal) : NULL;

    assert(ctx != NULL);

    return ctx == NULL ? NULL : &ctx->driver;
}

bool stm32u5SpiHalUnInit(const Spi* spi)
{
    return false;
}

int32_t spiHalRead(const Spi* spi, void* data, size_t dataSize)
{

    assert_param(spi != NULL);
    assert_param(data != NULL);
    assert_param(isValidPtr((uintptr_t)spi));

    if (spi == NULL || data == NULL || isValidPtr((uintptr_t)spi) == false)
    {
        return ARM_DRIVER_ERROR_PARAMETER;
    }

    if (dataSize == 0)
    {
        return ARM_DRIVER_OK;
    }

    Context* ctx = container_of(spi, Context, driver);

    const Stm32U5GpioHal* chipSelectGpio = &ctx->hal->cs;

    if (ctx->hal->isCsManaged)
    {
        HAL_GPIO_WritePin(chipSelectGpio->ioPort, chipSelectGpio->ioDef.Pin, GPIO_PIN_RESET);
    }

    if (ctx->hal->configuration.DataSize == SPI_DATASIZE_16BIT)
    {
        dataSize = dataSize / 2;
    }

    HAL_StatusTypeDef result = HAL_SPI_Receive(&ctx->peripheral->handle, data, dataSize, 1000);

    if (ctx->hal->isCsManaged)
    {
        HAL_GPIO_WritePin(chipSelectGpio->ioPort, chipSelectGpio->ioDef.Pin, GPIO_PIN_SET);
    }

    return convertToArmReturnCode(result);
}

int32_t spiHalSend(const Spi* spi, const void* data, size_t dataSize)
{

    assert_param(spi != NULL);
    assert_param(data != NULL);
    assert_param(isValidPtr((uintptr_t)spi));

    if (spi == NULL || data == NULL || isValidPtr((uintptr_t)spi) == false)
    {
        return ARM_DRIVER_ERROR_PARAMETER;
    }

    if (dataSize == 0)
    {
        return ARM_DRIVER_OK;
    }

    Context* ctx = container_of(spi, Context, driver);

    const Stm32U5GpioHal* chipSelectGpio = &ctx->hal->cs;

    if (ctx->hal->isCsManaged)
    {
        HAL_GPIO_WritePin(chipSelectGpio->ioPort, chipSelectGpio->ioDef.Pin, GPIO_PIN_RESET);
    }

    if (ctx->hal->configuration.DataSize == SPI_DATASIZE_16BIT)
    {
        dataSize = dataSize / 2;
    }

    HAL_StatusTypeDef result = HAL_SPI_Transmit(&ctx->peripheral->handle, (void*)data, dataSize, 1000);

    if (ctx->hal->isCsManaged)
    {
        HAL_GPIO_WritePin(chipSelectGpio->ioPort, chipSelectGpio->ioDef.Pin, GPIO_PIN_SET);
    }

    return convertToArmReturnCode(result);
}

int32_t spiHalTransfer(const Spi* spi, const void* data_out, void* data_in, size_t dataSize)
{

    assert_param(spi != NULL);
    assert_param(isValidPtr((uintptr_t)spi));
    assert_param(data_out != NULL);
    assert_param(data_in != NULL);

    if (spi == NULL || data_out == NULL || data_in == NULL || isValidPtr((uintptr_t)spi) == false)
    {
        return ARM_DRIVER_ERROR_PARAMETER;
    }

    if (dataSize == 0)
    {
        return ARM_DRIVER_OK;
    }

    Context* ctx = container_of(spi, Context, driver);

    const Stm32U5GpioHal* chipSelectGpio = &ctx->hal->cs;

    if (ctx->hal->isCsManaged)
    {
        HAL_GPIO_WritePin(chipSelectGpio->ioPort, chipSelectGpio->ioDef.Pin, GPIO_PIN_RESET);
    }

    if (ctx->hal->configuration.DataSize == SPI_DATASIZE_16BIT)
    {
        dataSize = dataSize / 2;
    }

    HAL_StatusTypeDef result =
        HAL_SPI_TransmitReceive(&ctx->peripheral->handle, (void*)data_out, data_in, dataSize, 1000);

    if (ctx->hal->isCsManaged)
    {
        HAL_GPIO_WritePin(chipSelectGpio->ioPort, chipSelectGpio->ioDef.Pin, GPIO_PIN_SET);
    }

    return convertToArmReturnCode(result);
}

int32_t spiHalChipSelect(const Spi* spi, bool assertCs)
{

    assert_param(spi != NULL);
    assert_param(isValidPtr((uintptr_t)spi));

    if (spi == NULL || isValidPtr((uintptr_t)spi) == false)
    {
        return ARM_DRIVER_ERROR_PARAMETER;
    }

    Context* ctx = container_of(spi, Context, driver);

    if (ctx->hal->isCsManaged)
    {
        return ARM_DRIVER_ERROR_UNSUPPORTED;
    }

    const Stm32U5GpioHal* chipSelectGpio = &ctx->hal->cs;

    HAL_GPIO_WritePin(chipSelectGpio->ioPort, chipSelectGpio->ioDef.Pin, assertCs ? GPIO_PIN_RESET : GPIO_PIN_SET);

    return ARM_DRIVER_OK;
}

/*
 * Private Section
 */

static const Spi spiDriverDef = {spiHalSend, spiHalRead, spiHalTransfer, spiHalChipSelect};

bool halSpiUnInit(const Spi* spi)
{
    return stm32u5SpiHalUnInit(spi);
}

UNIT_TEST_FUNCTION(void stm32u5SpiHalCleanUp(void) {
    isInitialized = false;
    memset(contextArray, 0, sizeof(contextArray));
    memset(spiPeripheralArray, 0, sizeof(spiPeripheralArray));
})
