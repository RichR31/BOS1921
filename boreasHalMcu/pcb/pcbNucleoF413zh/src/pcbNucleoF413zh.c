/*
 * All rights reserved, (c) 2023, This software was developed and is the property of BOREAS TECHNOLOGIES INC.
 * Any use, reproduction and modification of this source code must be in compliance with BOREAS TECHNOLOGIES INC.
 */

#include "pcbNucleoF413zh.h"

#include <assert.h>
#include <boreasHalMcu/drivers/led/led.h>
#include <peripheral/i2cStm32f4.h>

#include "boreasHalMcu/hal/halTime.h"
#include "boreasUtils/data.h"
#include "peripheral/gpioStm32f4.h"
#include "stLogger.h"

static void SystemClock_Config(void);

/*
 * Embedded Peripheral Configurations
 */

#define EXTI0_IRQN_PRIORITY (5)
#define EXTI15_10_IRQN_PRIORITY (5)

static const Stm32F4GpioHal gpioDriverArray[PCBNUCLEOF413ZH_GPIO_COUNT] = {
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
        .ioIsr = {.irqNumber = EXTI15_10_IRQn, .irqPriority = EXTI15_10_IRQN_PRIORITY, .irqSubPriority = 0},
    },
    {// BOS1921 GPIO0
     .ioPort = GPIOG,
     .ioDef =
         {
             .Pin = GPIO_PIN_0,
             .Mode = GPIO_MODE_INPUT,
             .Pull = GPIO_NOPULL,
             .Speed = GPIO_SPEED_FREQ_VERY_HIGH,
         },
     .initState = GPIO_PIN_RESET,
     .ioIsr = {.irqNumber = EXTI0_IRQn, .irqPriority = EXTI0_IRQN_PRIORITY, .irqSubPriority = 0}},
    {// D1_RED_LED
     .ioPort = GPIOB,
     .ioDef =
         {
             .Pin = GPIO_PIN_14,
             .Mode = GPIO_MODE_OUTPUT_PP,
             .Pull = GPIO_NOPULL,
             .Speed = GPIO_SPEED_FREQ_LOW,
         },
     .initState = GPIO_PIN_SET},
    {// D1_GREEN_LED
     .ioPort = GPIOB,
     .ioDef =
         {
             .Pin = GPIO_PIN_0,
             .Mode = GPIO_MODE_OUTPUT_PP,
             .Pull = GPIO_NOPULL,
             .Speed = GPIO_SPEED_FREQ_LOW,
         },
     .initState = GPIO_PIN_SET},
    {// D1_BLUE_LED
     .ioPort = GPIOB,
     .ioDef =
         {
             .Pin = GPIO_PIN_7,
             .Mode = GPIO_MODE_OUTPUT_PP,
             .Pull = GPIO_NOPULL,
             .Speed = GPIO_SPEED_FREQ_LOW,
         },
     .initState = GPIO_PIN_SET},
};

static const Gpio* gpios[DATA_ARRAY_LENGTH(gpioDriverArray)] = {};

static const Stm32F4I2cHal i2cDriversDef[PCBNUCLEOF413ZH_I2C_COUNT] = {
    // BOS1921A
    {.mode = I2C_MODE_FAST_MODE_PLUS,
     .type = HAL_I2C_MODE_MASTER,
     .instance.i2cfmp = FMPI2C1,
     .configuration.i2cfmp =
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
             .Timing = 0x00840C17,
             .OwnAddress1 = 0,
             .AddressingMode = FMPI2C_ADDRESSINGMODE_7BIT,
             .DualAddressMode = FMPI2C_DUALADDRESS_DISABLE,
             .OwnAddress2 = 0,
             .OwnAddress2Masks = 0,
             .GeneralCallMode = FMPI2C_GENERALCALL_DISABLE,
             .NoStretchMode = FMPI2C_NOSTRETCH_DISABLE,
         },
     .timeout = 10000,
     .scl =
         {// BOS1921A_I2C_SCL
          .ioPort = GPIOF,
          .ioDef = {.Pin = GPIO_PIN_14,
                    .Mode = GPIO_MODE_AF_OD,
                    .Pull = GPIO_NOPULL,
                    .Speed = GPIO_SPEED_FREQ_VERY_HIGH,
                    .Alternate = GPIO_AF4_FMPI2C1}}, //// ????
     .sda =
         {// BOS1921A_I2C_SDA
          .ioPort = GPIOF,
          .ioDef = {.Pin = GPIO_PIN_15,
                    .Mode = GPIO_MODE_AF_OD,
                    .Pull = GPIO_NOPULL,
                    .Speed = GPIO_SPEED_FREQ_VERY_HIGH,
                    .Alternate = GPIO_AF4_FMPI2C1}}

    },
};

static const I2c* i2cDrivers[DATA_ARRAY_LENGTH(i2cDriversDef)];

bool pcbNucleoF413ZHInit()
{
    loggerInitSt(LogLevel_Debug);

    __HAL_RCC_SYSCFG_CLK_ENABLE();
    __HAL_RCC_PWR_CLK_ENABLE();

    /* System interrupt init*/
    /* PendSV_IRQn interrupt configuration */
    HAL_NVIC_SetPriority(PendSV_IRQn, 15, 0);

    HAL_Init();

    SystemClock_Config();

    bool res = halTimeInit();

    for (size_t i = 0; res && i < DATA_ARRAY_LENGTH(gpioDriverArray); i++)
    {
        gpios[i] = stm32f4GpioHalInit(&gpioDriverArray[i]);
        res = gpios[i] != NULL;
        assert(res);
    }

    for (size_t i = 0; res && i < DATA_ARRAY_LENGTH(i2cDriversDef) && res; i++)
    {
        i2cDrivers[i] = stm32f4I2cHalInit(&i2cDriversDef[i]);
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

    /** Configure the main internal regulator output voltage
     */
    __HAL_RCC_PWR_CLK_ENABLE();
    __HAL_PWR_VOLTAGESCALING_CONFIG(PWR_REGULATOR_VOLTAGE_SCALE1);
    /** Initializes the RCC Oscillators according to the specified parameters
     * in the RCC_OscInitTypeDef structure.
     */

    RCC_OscInitStruct.OscillatorType = RCC_OSCILLATORTYPE_HSE;
    RCC_OscInitStruct.HSEState = RCC_HSE_BYPASS;
    RCC_OscInitStruct.PLL.PLLState = RCC_PLL_ON;
    RCC_OscInitStruct.PLL.PLLSource = RCC_PLLSOURCE_HSE;
    RCC_OscInitStruct.PLL.PLLM = 6;
    RCC_OscInitStruct.PLL.PLLN = 96;
    RCC_OscInitStruct.PLL.PLLP = RCC_PLLP_DIV2;
    RCC_OscInitStruct.PLL.PLLQ = 4;
    RCC_OscInitStruct.PLL.PLLR = 2;

    if (HAL_RCC_OscConfig(&RCC_OscInitStruct) != HAL_OK)
    {
        assert("RCC oscillator config Init failed");
    }

    /** Initializes the CPU, AHB and APB buses clocks
     */
    RCC_ClkInitStruct.ClockType = RCC_CLOCKTYPE_HCLK | RCC_CLOCKTYPE_SYSCLK | RCC_CLOCKTYPE_PCLK1 | RCC_CLOCKTYPE_PCLK2;
    RCC_ClkInitStruct.SYSCLKSource = RCC_SYSCLKSOURCE_PLLCLK;
    RCC_ClkInitStruct.AHBCLKDivider = RCC_SYSCLK_DIV1;
    RCC_ClkInitStruct.APB1CLKDivider = RCC_HCLK_DIV2;
    RCC_ClkInitStruct.APB2CLKDivider = RCC_HCLK_DIV2;

    if (HAL_RCC_ClockConfig(&RCC_ClkInitStruct, FLASH_LATENCY_3) != HAL_OK)
    {
        assert("RCC clock Init failed");
    }

    PeriphClkInitStruct.PeriphClockSelection = RCC_PERIPHCLK_CLK48 | RCC_PERIPHCLK_FMPI2C1;
    PeriphClkInitStruct.Clk48ClockSelection = RCC_CLK48CLKSOURCE_PLLQ;
    PeriphClkInitStruct.Fmpi2c1ClockSelection = RCC_FMPI2C1CLKSOURCE_APB;

    if (HAL_RCCEx_PeriphCLKConfig(&PeriphClkInitStruct) != HAL_OK)
    {
        assert("USB clock Init failed");
    }

    /* Timers Peripheral Clock Enable */
    __HAL_RCC_TIM7_CLK_ENABLE();

    SystemCoreClockUpdate();
}

const I2c* pcbNucleoF413ZHGetI2c(PcbNucleoF413ZHI2cIndex index)
{
    if (index < DATA_ARRAY_LENGTH(i2cDrivers))
    {
        return i2cDrivers[index];
    }
    return NULL;
}

const Gpio* pcbNucleoF413ZHGetGpio(PcbNucleoF413ZHGpioIndex index)
{
    if (index < DATA_ARRAY_LENGTH(gpioDriverArray))
    {
        return gpios[index];
    }
    return NULL;
}
