/*
 * All rights reserved, (c) 2023, This software was developed and is the property of BOREAS TECHNOLOGIES INC.
 * Any use, reproduction and modification of this source code must be in compliance with BOREAS TECHNOLOGIES INC.
 */

#include "spiStm32h5.h"

#include <assert.h>
#include <boreasHalMcu/CMSIS/Driver_Common.h>
#include <string.h>

#include "boreasUtils/data.h"
#include "boreasUtils/unitTest.h"
#include "gpioStm32h5.h"
#include "mcuPeripheralDef.h"
#include "stm32h5xx_hal_rcc.h"

typedef struct
{
    uint8_t userCount;
    SPI_HandleTypeDef handle;
} SpiPeripheral;

typedef struct
{
    bool isAllocated;

    const Stm32H5SpiHal* hal;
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

static void initDriverFct(Spi* const driver);
static bool initPortClock(const Stm32H5SpiHal* const spiHal);
static bool isSameSpiPort(const Stm32H5SpiHal* const a, const Stm32H5SpiHal* const b);
static Context* const getContextFromHal(const Stm32H5SpiHal* const spiHal);
static Context* const acquireContext(const Stm32H5SpiHal* const spiHal);
static SpiPeripheral* const acquireSpiPeripheral(const Stm32H5SpiHal* spiHal);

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

static void initDriverFct(Spi* const driver)
{
    memcpy(driver, &spiDriverDef, sizeof(spiDriverDef));
}

static bool initPortClock(const Stm32H5SpiHal* const spiHal)
{
    if (spiHal->instance == SPI1)
    {
        __HAL_RCC_SPI1_CLK_ENABLE();
    }
    else if (spiHal->instance == SPI2)
    {
        __HAL_RCC_SPI2_CLK_ENABLE();
    }
    else if (spiHal->instance == SPI3)
    {
        __HAL_RCC_SPI3_CLK_ENABLE();
    }
    else if (spiHal->instance == SPI4)
    {
        __HAL_RCC_SPI4_CLK_ENABLE();
    }
    else if (spiHal->instance == SPI5)
    {
        __HAL_RCC_SPI5_CLK_ENABLE();
    }
    else if (spiHal->instance == SPI6)
    {
        __HAL_RCC_SPI6_CLK_ENABLE();
    }
    else
    {
        return false;
    }
    return true;
}

static int32_t convertToArmReturnCode(HAL_StatusTypeDef status)
{
    uint32_t res = ARM_DRIVER_ERROR;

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

bool isSameSpiPeripheral(const Spi* const spiA, const Spi* const spiB)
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

static bool isSameSpiPort(const Stm32H5SpiHal* const a, const Stm32H5SpiHal* const b)
{
    return a->instance == b->instance;
}

static Context* const acquireContext(const Stm32H5SpiHal* const spiHal)
{
    Context* ctx = getContextFromHal(spiHal);

    for (uint8_t index = 0; ctx == NULL && index < DATA_ARRAY_LENGTH(contextArray); index++)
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

/*static bool releaseContext(Context* const ctx)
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

static Context* const getContextFromHal(const Stm32H5SpiHal* const spiHal)
{
    for (uint8_t index = 0; index < DATA_ARRAY_LENGTH(contextArray); index++)
    {
        if (contextArray[index].isAllocated && contextArray[index].hal == spiHal)
        {
            return &contextArray[index];
        }
    }
    return NULL;
}

static Context* const getContextFromPeripheral(const SpiPeripheral* const peripheral)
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

static SpiPeripheral* const getSpiPeripheral(const Stm32H5SpiHal* spiHal)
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

static SpiPeripheral* const getNewSpiPeripheral(const Stm32H5SpiHal* spiHal)
{
    SpiPeripheral* peripheral = NULL;

    for (uint_fast8_t index = 0; index < DATA_ARRAY_LENGTH(spiPeripheralArray); index++)
    {
        SpiPeripheral* current = &spiPeripheralArray[index];

        if (current->userCount == 0)
        {
            RCC_PeriphCLKInitTypeDef PeriphClkInitStruct = {0};
            PeriphClkInitStruct.PeriphClockSelection = RCC_PERIPHCLK_SPI1;
            PeriphClkInitStruct.Spi1ClockSelection = RCC_SPI1CLKSOURCE_PLL1Q;

            if (HAL_RCCEx_PeriphCLKConfig(&PeriphClkInitStruct) != HAL_OK)
            {
                assert("SPI clock configuration failed");
            }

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

static SpiPeripheral* const acquireSpiPeripheral(const Stm32H5SpiHal* spiHal)
{
    SpiPeripheral* peripheral = getSpiPeripheral(spiHal);

    peripheral = peripheral == NULL ? getNewSpiPeripheral(spiHal) : peripheral;

    return peripheral;
}

static int32_t spiHalRead(const Spi* spi, void* data, size_t dataSize)
{

    assert(spi != NULL);
    assert(data != NULL);
    assert(isValidPtr((uintptr_t)spi));

    if (spi == NULL || data == NULL || isValidPtr((uintptr_t)spi) == false)
    {
        return ARM_DRIVER_ERROR_PARAMETER;
    }

    if (dataSize == 0)
    {
        return ARM_DRIVER_OK;
    }

    Context* ctx = container_of(spi, Context, driver);

    // FIXME SPI peripheral can be access by multiple user, protection needed

    const Stm32H5GpioHal* chipSelectGpio = &ctx->hal->cs;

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

static int32_t spiHalSend(const Spi* spi, const void* data, size_t dataSize)
{

    assert(spi != NULL);
    assert(data != NULL);
    assert(isValidPtr((uintptr_t)spi));

    if (spi == NULL || data == NULL || isValidPtr((uintptr_t)spi) == false)
    {
        return ARM_DRIVER_ERROR_PARAMETER;
    }

    if (dataSize == 0)
    {
        return ARM_DRIVER_OK;
    }

    Context* ctx = container_of(spi, Context, driver);

    // FIXME SPI peripheral can be access by multiple user, protection needed

    const Stm32H5GpioHal* chipSelectGpio = &ctx->hal->cs;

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

static int32_t spiHalTransfer(const Spi* spi, const void* data_out, void* data_in, size_t dataSize)
{

    assert(spi != NULL);
    assert(isValidPtr((uintptr_t)spi));
    assert(data_out != NULL);
    assert(data_in != NULL);

    if (spi == NULL || data_out == NULL || data_in == NULL || isValidPtr((uintptr_t)spi) == false)
    {
        return ARM_DRIVER_ERROR_PARAMETER;
    }

    if (dataSize == 0)
    {
        return ARM_DRIVER_OK;
    }

    Context* ctx = container_of(spi, Context, driver);

    // FIXME SPI peripheral can be access by multiple user, protection needed
    const Stm32H5GpioHal* chipSelectGpio = &ctx->hal->cs;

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

static int32_t spiHalChipSelect(const Spi* spi, bool assertCs)
{

    assert(spi != NULL);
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

    // FIXME SPI peripheral can be access by multiple user, protection needed
    const Stm32H5GpioHal* chipSelectGpio = &ctx->hal->cs;

    HAL_GPIO_WritePin(chipSelectGpio->ioPort, chipSelectGpio->ioDef.Pin, assertCs ? GPIO_PIN_RESET : GPIO_PIN_SET);

    return ARM_DRIVER_OK;
}

/*
 * Public Section
 */
const Spi* stm32h5SpiHalInit(const Stm32H5SpiHal* spiHal)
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

    bool res = true;
    // FIX SF-2246
    {
        Stm32H5GpioHal cs = spiHal->cs;
        cs.ioDef.Pull = GPIO_NOPULL;
        cs.ioDef.Mode = GPIO_MODE_OUTPUT_PP;
        cs.initState = GPIO_PIN_SET;
        res = stm32h5GpioHalInitRaw(&cs);
    }
    res = res && stm32h5GpioHalInitRaw(&spiHal->mosi);
    res = res && stm32h5GpioHalInitRaw(&spiHal->miso);
    res = res && stm32h5GpioHalInitRaw(&spiHal->sclk);
    res = res && stm32h5GpioHalInitRaw(&spiHal->cs);

    Context* ctx = res ? acquireContext(spiHal) : NULL;

    assert(ctx != NULL);

    return ctx == NULL ? NULL : &ctx->driver;
}

bool stm32h5SpiHalUnInit(const Spi* const spi)
{
    return false;
}

/*
 * Private Section
 */

static const Spi spiDriverDef = {spiHalSend, spiHalRead, spiHalTransfer, spiHalChipSelect};

bool halSpiUnInit(const Spi* const spi)
{
    return stm32h5SpiHalUnInit(spi);
}

UNIT_TEST_FUNCTION(void stm32h5SpiHalCleanUp(void) {
    isInitialized = false;
    memset(contextArray, 0, sizeof(contextArray));
    memset(spiPeripheralArray, 0, sizeof(spiPeripheralArray));
})
