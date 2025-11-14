/*
 * All rights reserved, (c) 2024, This software was developed and is the property of BOREAS TECHNOLOGIES INC.
 * Any use, reproduction and modification of this source code must be in compliance with BOREAS TECHNOLOGIES INC.
*/

/*
 * This file contains a simplified BSP for the BOS1921-KIT. This file should be replaced with the actual BSP for
 * the target platform. This code is specific to the BOS1921-KIT you should not modify this file unless it is to replace
 * it with the BSP for your target platform.
 */

#include <assert.h>
#include <stdio.h>

#include "simplifiedBsp.h"
#include "boreasHalMcu/hal/boreasTime.h"
#include "peripheral/gpioStm32u5.h"
#include "peripheral/i2cStm32u5.h"
#include "boreasHalMcu/hal/halTime.h"


#define DEBOUNCING_DELAY_MS (15)

#define POWER_OFF_DELAY_MS (2000)
#define POWER_ON_DELAY_MS (100)

#define I2C_TIMEOUT (10000)

#define GPIO_ARRAY_SIZE (4)

/*
 * Embedded Peripheral Configurations
 */
#define EXTI3_IRQN_PRIORITY (5)
#define EXTI4_IRQN_PRIORITY (5)
#define EXTI6_IRQN_PRIORITY (5)


static I2C_HandleTypeDef hi2c2 = {
    .Instance = I2C3,
    .Init = {
        .Timing = 0x00200C17,
        .OwnAddress1 = 0,
        .AddressingMode = I2C_ADDRESSINGMODE_7BIT,
        .DualAddressMode = I2C_DUALADDRESS_DISABLE,
        .OwnAddress2 = 0,
        .OwnAddress2Masks = 0,
        .GeneralCallMode = I2C_GENERALCALL_DISABLE,
        .NoStretchMode = I2C_NOSTRETCH_DISABLE,
    },
    .Mode = HAL_I2C_MODE_MASTER,

};

static GPIO_TypeDef *gpioPorts[GPIO_ARRAY_SIZE] = {GPIOC, GPIOC, GPIOF, GPIOC};

static GPIO_InitTypeDef gpioInit[GPIO_ARRAY_SIZE] = {
    {
        //BOS1921A_I2C_SCL
        .Pin = GPIO_PIN_0,
        .Mode = GPIO_MODE_AF_OD,
        .Pull = GPIO_NOPULL,
        .Speed = GPIO_SPEED_FREQ_VERY_HIGH,
        .Alternate = GPIO_AF4_I2C3
    },
    {
        //BOS1921A_I2C_SDA
        .Pin = GPIO_PIN_1,
        .Mode = GPIO_MODE_AF_OD,
        .Pull = GPIO_NOPULL,
        .Speed = GPIO_SPEED_FREQ_VERY_HIGH,
        .Alternate = GPIO_AF4_I2C3
    },
    {
        // VDDIO Control
        .Pin = GPIO_PIN_2,
        .Mode = GPIO_MODE_OUTPUT_PP,
        .Pull = GPIO_NOPULL,
        .Speed = GPIO_SPEED_LOW
    },
    {
        // VBUS Control
        .Pin = GPIO_PIN_5,
        .Mode = GPIO_MODE_OUTPUT_PP,
        .Pull = GPIO_NOPULL,
        .Speed = GPIO_SPEED_LOW
    }
};


static void initGpio()
{
    __HAL_RCC_GPIOC_CLK_ENABLE();
    __HAL_RCC_GPIOF_CLK_ENABLE();

    for (uint8_t i = 0; i < GPIO_ARRAY_SIZE; i++)
    {
        HAL_GPIO_Init(gpioPorts[i], &gpioInit[i]);

        if (gpioInit[i].Mode == GPIO_MODE_OUTPUT_PP)
        {
            HAL_GPIO_WritePin(gpioPorts[i], gpioInit[i].Pin, GPIO_PIN_RESET);
        }
    }
}


static bool i2cInit()
{
    __HAL_RCC_I2C3_CLK_ENABLE();

    if (HAL_I2C_Init(&hi2c2) != HAL_OK)
    {
        return false;
    }

    if (HAL_I2CEx_ConfigAnalogFilter(&hi2c2, I2C_ANALOGFILTER_ENABLE) != HAL_OK)
    {
        return false;
    }

    return HAL_I2CEx_ConfigFastModePlus(&hi2c2, I2C_FASTMODEPLUS_ENABLE) == HAL_OK;
}


bool i2cWrite(uint16_t address, void* data, size_t num)
{
    return HAL_I2C_Master_Transmit(&hi2c2, address, (void*) data, num, I2C_TIMEOUT) == HAL_OK;
}


bool i2cRead(uint16_t address, void* data, size_t num)
{
    return HAL_I2C_Master_Receive(&hi2c2, address, data, num, I2C_TIMEOUT) == HAL_OK;
}

void waitMs(uint32_t timeMs)
{
    //Using dk-core library
    timeWaitMs(timeMs);
}


static void SystemClock_Config(void)
{
    RCC_OscInitTypeDef RCC_OscInitStruct = {0};
    RCC_ClkInitTypeDef RCC_ClkInitStruct = {0};
    RCC_CRSInitTypeDef RCC_CRSInitStruct = {0};

    /** Configure the main internal regulator output voltage
     */
    if (HAL_PWREx_ControlVoltageScaling(PWR_REGULATOR_VOLTAGE_SCALE2) != HAL_OK)
    {
        assert("Main internal regulator output voltage configuration failed");
    }

    /** Initializes the CPU, AHB and APB busses clocks
     */
    RCC_OscInitStruct.OscillatorType = RCC_OSCILLATORTYPE_HSI48 | RCC_OSCILLATORTYPE_MSI | RCC_OSCILLATORTYPE_MSIK;
    RCC_OscInitStruct.HSI48State = RCC_HSI48_ON;
    RCC_OscInitStruct.MSIState = RCC_MSI_ON;
    RCC_OscInitStruct.MSICalibrationValue = RCC_MSICALIBRATION_DEFAULT;
    RCC_OscInitStruct.MSIClockRange = RCC_MSIRANGE_4;
    RCC_OscInitStruct.MSIKClockRange = RCC_MSIKRANGE_0;
    RCC_OscInitStruct.MSIKState = RCC_MSIK_ON;
    RCC_OscInitStruct.PLL.PLLState = RCC_PLL_ON;
    RCC_OscInitStruct.PLL.PLLSource = RCC_PLLSOURCE_MSI;
    RCC_OscInitStruct.PLL.PLLMBOOST = RCC_PLLMBOOST_DIV1;
    RCC_OscInitStruct.PLL.PLLM = 1;
    RCC_OscInitStruct.PLL.PLLN = 96;
    RCC_OscInitStruct.PLL.PLLP = 2;
    RCC_OscInitStruct.PLL.PLLQ = 6;
    RCC_OscInitStruct.PLL.PLLR = 4;
    RCC_OscInitStruct.PLL.PLLRGE = RCC_PLLVCIRANGE_0;
    RCC_OscInitStruct.PLL.PLLFRACN = 0;

    if (HAL_RCC_OscConfig(&RCC_OscInitStruct) != HAL_OK)
    {
        assert("Oscillator config error");
    }

    RCC_ClkInitStruct.ClockType =
        RCC_CLOCKTYPE_HCLK | RCC_CLOCKTYPE_SYSCLK | RCC_CLOCKTYPE_PCLK1 | RCC_CLOCKTYPE_PCLK2 | RCC_CLOCKTYPE_PCLK3;
    RCC_ClkInitStruct.SYSCLKSource = RCC_SYSCLKSOURCE_PLLCLK;
    RCC_ClkInitStruct.AHBCLKDivider = RCC_SYSCLK_DIV1;
    RCC_ClkInitStruct.APB1CLKDivider = RCC_HCLK_DIV2;
    RCC_ClkInitStruct.APB2CLKDivider = RCC_HCLK_DIV1;
    RCC_ClkInitStruct.APB3CLKDivider = RCC_HCLK_DIV1;

    if (HAL_RCC_ClockConfig(&RCC_ClkInitStruct, FLASH_LATENCY_3) != HAL_OK)
    {
        assert("Clock configuration error");
    }

    __HAL_RCC_CRS_CLK_ENABLE();

    /** Configures CRS
     */
    RCC_CRSInitStruct.Prescaler = RCC_CRS_SYNC_DIV1;
    RCC_CRSInitStruct.Source = RCC_CRS_SYNC_SOURCE_USB;
    RCC_CRSInitStruct.Polarity = RCC_CRS_SYNC_POLARITY_RISING;
    RCC_CRSInitStruct.ReloadValue = __HAL_RCC_CRS_RELOADVALUE_CALCULATE(48000000, 1000);
    RCC_CRSInitStruct.ErrorLimitValue = 34;
    RCC_CRSInitStruct.HSI48CalibrationValue = 63;

    HAL_RCCEx_CRSConfig(&RCC_CRSInitStruct);

    RCC_PeriphCLKInitTypeDef PeriphClkInit = {0};
    PeriphClkInit.PeriphClockSelection = RCC_PERIPHCLK_I2C3;
    PeriphClkInit.I2c3ClockSelection = RCC_I2C3CLKSOURCE_MSIK;
    if (HAL_RCCEx_PeriphCLKConfig(&PeriphClkInit) != HAL_OK)
    {
        assert("Peripheral I2c3 clock config error");
    }

    PeriphClkInit.PeriphClockSelection = RCC_PERIPHCLK_I2C2;
    PeriphClkInit.I2c2ClockSelection = RCC_I2C2CLKSOURCE_MSIK;
    if (HAL_RCCEx_PeriphCLKConfig(&PeriphClkInit) != HAL_OK)
    {
        assert("Peripheral I2c2 clock config error");
    }

    PeriphClkInit.PeriphClockSelection = RCC_PERIPHCLK_SPI1;
    PeriphClkInit.Spi1ClockSelection = RCC_SPI1CLKSOURCE_SYSCLK;
    if (HAL_RCCEx_PeriphCLKConfig(&PeriphClkInit) != HAL_OK)
    {
        assert("Peripheral Spi1 clock config error");
    }

    PeriphClkInit.PeriphClockSelection = RCC_PERIPHCLK_SPI2;
    PeriphClkInit.Spi2ClockSelection = RCC_SPI2CLKSOURCE_SYSCLK;
    if (HAL_RCCEx_PeriphCLKConfig(&PeriphClkInit) != HAL_OK)
    {
        assert("Peripheral Spi2 clock config error");
    }

    /* Timers Peripheral Clock Enable */
    __HAL_RCC_TIM7_CLK_ENABLE();

    SystemCoreClockUpdate();
}


bool initBoard()
{
    HAL_PWREx_DisableUCPDDeadBattery();

    __HAL_RCC_SYSCFG_CLK_ENABLE();
    __HAL_RCC_PWR_CLK_ENABLE();

    /* System interrupt init*/
    /* PendSV_IRQn interrupt configuration */
    HAL_NVIC_SetPriority(PendSV_IRQn, 15, 0);

    HAL_Init();

    SystemClock_Config();

    bool res = halTimeInit();

    initGpio();

    timeWaitMs(POWER_ON_DELAY_MS);

    res = res && i2cInit();

    res = res && HAL_I2C_IsDeviceReady(&hi2c2, 0x44<<1, 100, I2C_TIMEOUT) == HAL_OK;

    return res;
}


#ifdef USE_FULL_ASSERT

/**
  * @brief  Reports the name of the source file and the source line number
  *         where the assert_param error has occurred.
  * @param  file: pointer to the source file name
  * @param  line: assert_param error line source number
  * @retval None
  */
void assert_failed(uint8_t* file, uint32_t line)
{
    /* USER CODE BEGIN 6 */
    //User can add his own implementation to report the file name and line number,
    printf("Wrong parameters value: file %s on line %ld\r\n", file, line);
    /* USER CODE END 6 */

    while (1);
}

#endif /* USE_FULL_ASSERT */