/*
 * All rights reserved, (c) 2023, This software was developed and is the property of BOREAS TECHNOLOGIES INC.
 * Any use, reproduction and modification of this source code must be in compliance with BOREAS TECHNOLOGIES INC.
 */

#include "pcbNucleoG071rb.h"

#include <assert.h>
#include <boreasHalMcu/drivers/led/led.h>
#include <peripheral/i2cStm32g0.h>

#include "boreasHalMcu/hal/halTime.h"
#include "boreasUtils/data.h"
#include "peripheral/gpioStm32g0.h"
#include "stLogger.h"

static void SystemClock_Config(void);

/*
 * Embedded Peripheral Configurations
 */

#define EXTI0_IRQN_PRIORITY (3)
#define EXTI15_10_IRQN_PRIORITY (3)

static const Stm32G0GpioHal gpioDriverArray[PCBNUCLEOG071RB_GPIO_COUNT] = {
    {
        // User Button
        .ioPort = GPIOC,
        .ioDef =
            {
                .Pin = GPIO_PIN_13,
                .Mode = GPIO_MODE_IT_RISING_FALLING,
                .Pull = GPIO_PULLDOWN,
                .Speed = GPIO_SPEED_FREQ_LOW,
            },
        .initState = GPIO_PIN_RESET,
        .ioIsr = {.irqNumber = EXTI4_15_IRQn, .irqPriority = EXTI15_10_IRQN_PRIORITY, .irqSubPriority = 0},
    },
    {// BOS1921 GPIO0
     .ioPort = GPIOA,
     .ioDef =
         {
             .Pin = GPIO_PIN_8,
             .Mode = GPIO_MODE_INPUT,
             .Pull = GPIO_NOPULL,
             .Speed = GPIO_SPEED_FREQ_VERY_HIGH,
         },
     .initState = GPIO_PIN_RESET,
     .ioIsr = {.irqNumber = EXTI4_15_IRQn, .irqPriority = EXTI0_IRQN_PRIORITY, .irqSubPriority = 0}},
};

static const Gpio* gpios[DATA_ARRAY_LENGTH(gpioDriverArray)] = {};

static const Stm32G0I2cHal i2cDriversDef[PCBNUCLEOG071RB_I2C_COUNT] = {
    // BOS1921A
    {.mode = I2C_MODE_FAST_MODE_PLUS,
     .type = HAL_I2C_MODE_MASTER,
     .instance.i2c = I2C1,
     .configuration.i2c =
         {
             /*
              * Timing register value calculated using the reference manual:
              *  - Ti2cclk = 20.83ns (48MHz)
              *  - PRESC = 0
              *  - SCLDEL = 8 (9 * 20.83ns = ~187.5ns)
              *  - SDADEL = 4 (4 * 20.83 s = 83.3ns)
              *  - SCLH = 12 (13 * 20.83ns = 270ns)
              *  - SCLL = 23 (24 * 20.83ns = 499ns)
              */
             .Timing = 0x30000306,
             .OwnAddress1 = 0,
             .AddressingMode = I2C_ADDRESSINGMODE_7BIT,
             .DualAddressMode = I2C_DUALADDRESS_DISABLE,
             .OwnAddress2 = 0,
             .OwnAddress2Masks = 0,
             .GeneralCallMode = I2C_GENERALCALL_DISABLE,
             .NoStretchMode = I2C_NOSTRETCH_DISABLE,
         },
     .timeout = 10000,
     .scl =
         {// BOS1921A_I2C_SCL
          .ioPort = GPIOA,
          .ioDef = {.Pin = GPIO_PIN_9,
                    .Mode = GPIO_MODE_AF_OD,
                    .Pull = GPIO_NOPULL,
                    .Speed = GPIO_SPEED_FREQ_VERY_HIGH,
                    .Alternate = GPIO_AF6_I2C2}}, //// ????
     .sda =
         {// BOS1921A_I2C_SDA
          .ioPort = GPIOA,
          .ioDef = {.Pin = GPIO_PIN_10,
                    .Mode = GPIO_MODE_AF_OD,
                    .Pull = GPIO_NOPULL,
                    .Speed = GPIO_SPEED_FREQ_VERY_HIGH,
                    .Alternate = GPIO_AF6_I2C2}}

    },
};

static const I2c* i2cDrivers[DATA_ARRAY_LENGTH(i2cDriversDef)];

bool pcbNucleoG071RBInit()
{
    loggerInitSt(LogLevel_Debug);

    __HAL_RCC_SYSCFG_CLK_ENABLE();
    __HAL_RCC_PWR_CLK_ENABLE();

    /* System interrupt init*/
    /* PendSV_IRQn interrupt configuration */
    // HAL_NVIC_SetPriority(PendSV_IRQn, 15, 0);
    HAL_NVIC_SetPriority(RTC_TAMP_IRQn, 1, 0);

    HAL_Init();

    SystemClock_Config();

    bool res = halTimeInit();

    for (size_t i = 0; res && i < DATA_ARRAY_LENGTH(gpioDriverArray); i++)
    {
        gpios[i] = stm32g0GpioHalInit(&gpioDriverArray[i]);
        res = gpios[i] != NULL;
        assert(res);
    }

    for (size_t i = 0; res && i < DATA_ARRAY_LENGTH(i2cDriversDef) && res; i++)
    {
        i2cDrivers[i] = stm32g0I2cHalInit(&i2cDriversDef[i]);
        res = i2cDrivers[i] != NULL;
        assert(res);
    }

    return res;
}

static void SystemClock_Config(void)
{
    RCC_OscInitTypeDef RCC_OscInitStruct = {0};
    RCC_ClkInitTypeDef RCC_ClkInitStruct = {0};
    RCC_PeriphCLKInitTypeDef PeriphClkInitStruct = {0};

    HAL_PWREx_ControlVoltageScaling(PWR_REGULATOR_VOLTAGE_SCALE1);

    RCC_OscInitStruct.OscillatorType = RCC_OSCILLATORTYPE_HSI | RCC_OSCILLATORTYPE_LSI;
    RCC_OscInitStruct.HSIState = RCC_HSI_ON;
    RCC_OscInitStruct.HSIDiv = RCC_HSI_DIV1;
    RCC_OscInitStruct.HSICalibrationValue = RCC_HSICALIBRATION_DEFAULT;
    RCC_OscInitStruct.LSIState = RCC_LSI_ON;

    RCC_OscInitStruct.PLL.PLLState = RCC_PLL_ON;
    RCC_OscInitStruct.PLL.PLLSource = RCC_PLLSOURCE_HSI;
    RCC_OscInitStruct.PLL.PLLM = RCC_PLLM_DIV1;
    RCC_OscInitStruct.PLL.PLLN = 8;
    RCC_OscInitStruct.PLL.PLLP = RCC_PLLP_DIV2;
    RCC_OscInitStruct.PLL.PLLQ = RCC_PLLQ_DIV2;
    RCC_OscInitStruct.PLL.PLLR = RCC_PLLR_DIV2;

    bool res = (HAL_RCC_OscConfig(&RCC_OscInitStruct) == HAL_OK);

    RCC_ClkInitStruct.ClockType = RCC_CLOCKTYPE_HCLK | RCC_CLOCKTYPE_SYSCLK | RCC_CLOCKTYPE_PCLK1;

    RCC_ClkInitStruct.SYSCLKSource = RCC_SYSCLKSOURCE_PLLCLK;

    RCC_ClkInitStruct.AHBCLKDivider = RCC_SYSCLK_DIV1;
    RCC_ClkInitStruct.APB1CLKDivider = RCC_HCLK_DIV1;

    res = res && (HAL_RCC_ClockConfig(&RCC_ClkInitStruct, FLASH_LATENCY_2) == HAL_OK);

    PeriphClkInitStruct.PeriphClockSelection = RCC_PERIPHCLK_RTC;
    PeriphClkInitStruct.RTCClockSelection = RCC_RTCCLKSOURCE_LSI;

    res = res && (HAL_RCCEx_PeriphCLKConfig(&PeriphClkInitStruct) == HAL_OK);

    SystemCoreClockUpdate();
}

const I2c* pcbNucleoG071RBGetI2c(PcbNucleoG071RBI2cIndex index)
{
    if (index < DATA_ARRAY_LENGTH(i2cDrivers))
    {
        return i2cDrivers[index];
    }
    return NULL;
}

const Gpio* pcbNucleoG071RBGetGpio(PcbNucleoFG071RBGpioIndex index)
{
    if (index < DATA_ARRAY_LENGTH(gpioDriverArray))
    {
        return gpios[index];
    }
    return NULL;
}
