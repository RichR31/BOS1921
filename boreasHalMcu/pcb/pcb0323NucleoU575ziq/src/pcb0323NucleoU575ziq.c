/*
 * All rights reserved, (c) 2023, This software was developed and is the property of BOREAS TECHNOLOGIES INC.
 * Any use, reproduction and modification of this source code must be in compliance with BOREAS TECHNOLOGIES INC.
 */

#include "pcb0323NucleoU575ziq.h"

#include <assert.h>
#include <boreasHalMcu/drivers/led/led.h>
#include <boreasHalMcu/hal/halTime.h>
#include <boreasHalMcu/utils.h>
#include <comm-stack-dk/communicationPort/communicationPort.h>
#include <peripheral/gpioStm32u5.h>
#include <peripheral/i2cStm32u5.h>
#include <peripheral/spiStm32u5.h>
#include <usbStm32u5Def.h>

#include "stLogger.h"
#include "usb/usbService.h"


#define DEBOUNCING_DELAY_MS (15)

#define POWER_OFF_DELAY_MS (2000)
#define POWER_ON_DELAY_MS (100)

static void SystemClock_Config(void);

/*
 * Embedded Peripheral Configurations
 */
#define EXTI0_IRQN_PRIORITY (5)
#define EXTI1_IRQN_PRIORITY (5)
#define EXTI2_IRQN_PRIORITY (5)
#define EXTI3_IRQN_PRIORITY (5)
#define EXTI4_IRQN_PRIORITY (5)
#define EXTI6_IRQN_PRIORITY (5)
#define EXTI12_IRQN_PRIORITY (5)
#define EXTI13_IRQN_PRIORITY (5)
#define EXTI14_IRQN_PRIORITY (5)

static Stm32U5GpioHal gpioDriverDefs[PCB0323_NUCLEOU575ZIQ_GPIO_COUNT] = {

    {.ioPort = GPIOB,
     .ioDef =
         {
             .Pin = GPIO_PIN_11,
             .Mode = GPIO_MODE_OUTPUT_PP,
             .Pull = GPIO_NOPULL,
             .Speed = GPIO_SPEED_FREQ_VERY_HIGH,
         },
     .initState = GPIO_PIN_SET},
    {.ioPort = GPIOC,
     .ioDef =
         {
             .Pin = GPIO_PIN_8,
             .Mode = GPIO_MODE_OUTPUT_PP,
             .Pull = GPIO_NOPULL,
             .Speed = GPIO_SPEED_FREQ_VERY_HIGH,
         },
     .initState = GPIO_PIN_RESET},
    {.ioPort = GPIOF,
     .ioDef =
         {
             .Pin = GPIO_PIN_13,
             .Mode = GPIO_MODE_OUTPUT_PP,
             .Pull = GPIO_NOPULL,
             .Speed = GPIO_SPEED_FREQ_VERY_HIGH,
         },
     .initState = GPIO_PIN_RESET},
    {.ioPort = GPIOE,
     .ioDef =
         {
             .Pin = GPIO_PIN_9,
             .Mode = GPIO_MODE_OUTPUT_PP,
             .Pull = GPIO_NOPULL,
             .Speed = GPIO_SPEED_FREQ_VERY_HIGH,
         },
     .initState = GPIO_PIN_SET},
    {.ioPort = GPIOE,
     .ioDef =
         {
             .Pin = GPIO_PIN_11,
             .Mode = GPIO_MODE_OUTPUT_PP,
             .Pull = GPIO_NOPULL,
             .Speed = GPIO_SPEED_FREQ_VERY_HIGH,
         },
     .initState = GPIO_PIN_SET},
    {.ioPort = GPIOF,
     .ioDef =
         {
             .Pin = GPIO_PIN_14,
             .Mode = GPIO_MODE_OUTPUT_PP,
             .Pull = GPIO_NOPULL,
             .Speed = GPIO_SPEED_FREQ_VERY_HIGH,
         },
     .initState = GPIO_PIN_RESET},
    {.ioPort = GPIOF,
     .ioDef =
         {
             .Pin = GPIO_PIN_15,
             .Mode = GPIO_MODE_OUTPUT_PP,
             .Pull = GPIO_NOPULL,
             .Speed = GPIO_SPEED_FREQ_VERY_HIGH,
         },
     .initState = GPIO_PIN_RESET},
    {.ioPort = GPIOB,
     .ioDef =
         {
             .Pin = GPIO_PIN_2,
             .Mode = GPIO_MODE_OUTPUT_PP,
             .Pull = GPIO_NOPULL,
             .Speed = GPIO_SPEED_FREQ_VERY_HIGH,
         },
     .initState = GPIO_PIN_SET},
    {.ioPort = GPIOC,
     .ioDef =
         {
             .Pin = GPIO_PIN_6,
             .Mode = GPIO_MODE_OUTPUT_OD,
             .Pull = GPIO_PULLUP,
             .Speed = GPIO_SPEED_FREQ_VERY_HIGH,
         },
     .initState = GPIO_PIN_SET},
    {.ioPort = GPIOD,
     .ioDef =
         {
             .Pin = GPIO_PIN_8,
             .Mode = GPIO_MODE_OUTPUT_OD,
             .Pull = GPIO_PULLUP,
             .Speed = GPIO_SPEED_FREQ_VERY_HIGH,
         },
     .initState = GPIO_PIN_SET},
    {.ioPort = GPIOE,
     .ioDef =
         {
             .Pin = GPIO_PIN_13,
             .Mode = GPIO_MODE_INPUT,
             .Pull = GPIO_NOPULL,
             .Speed = GPIO_SPEED_FREQ_LOW,
         },
     .initState = GPIO_PIN_RESET,
     .ioIsr = {.irqNumber = EXTI3_IRQn, .irqPriority = EXTI3_IRQN_PRIORITY, .irqSubPriority = 0}},
    {
        .ioPort = GPIOD,
        .ioDef =
            {
                .Pin = GPIO_PIN_15,
                .Mode = GPIO_MODE_OUTPUT_PP,
                .Pull = GPIO_NOPULL,
                .Speed = GPIO_SPEED_FREQ_VERY_HIGH,
            },
        .initState = GPIO_PIN_SET,
    },
    {
        .ioPort = GPIOF,
        .ioDef =
            {
                .Pin = GPIO_PIN_3,
                .Mode = GPIO_MODE_INPUT,
                .Pull = GPIO_NOPULL,
                .Speed = GPIO_SPEED_FREQ_LOW,
            },
        .initState = GPIO_PIN_RESET,
    },
    {.ioPort = GPIOG,
     .ioDef =
         {
             .Pin = GPIO_PIN_5,
             .Mode = GPIO_MODE_OUTPUT_PP,
             .Pull = GPIO_NOPULL,
             .Speed = GPIO_SPEED_FREQ_LOW,
         },
     .initState = GPIO_PIN_SET}};

static const Gpio* gpios[DATA_ARRAY_LENGTH(gpioDriverDefs)];

static Stm32U5SpiHal spiDriversDef[PCB0323_NUCLEOU575ZIQ_SPI_COUNT] = {
    // BOS1221 IC1
    {.instance = SPI1,
     .configuration = {.Mode = SPI_MODE_MASTER,
                       .Direction = SPI_DIRECTION_2LINES,
                       .DataSize = SPI_DATASIZE_16BIT,
                       .CLKPolarity = SPI_POLARITY_LOW,
                       .CLKPhase = SPI_PHASE_1EDGE,
                       .NSS = SPI_NSS_HARD_OUTPUT,
                       //.NSS = SPI_NSS_SOFT,
                       .BaudRatePrescaler = SPI_BAUDRATEPRESCALER_8,
                       .FirstBit = SPI_FIRSTBIT_MSB,
                       .TIMode = SPI_TIMODE_DISABLE,
                       .CRCCalculation = SPI_CRCCALCULATION_DISABLE,
                       .CRCPolynomial = 0,
                       .NSSPMode = SPI_NSS_PULSE_DISABLE,
                       .NSSPolarity = SPI_NSS_POLARITY_LOW,
                       .FifoThreshold = SPI_FIFO_THRESHOLD_01DATA,
                       .MasterSSIdleness = SPI_MASTER_SS_IDLENESS_00CYCLE,
                       .MasterInterDataIdleness = SPI_MASTER_INTERDATA_IDLENESS_00CYCLE,
                       .MasterReceiverAutoSusp = SPI_MASTER_RX_AUTOSUSP_DISABLE,
                       .MasterKeepIOState = SPI_MASTER_KEEP_IO_STATE_DISABLE,
                       .IOSwap = SPI_IO_SWAP_DISABLE,
                       .ReadyMasterManagement = SPI_RDY_MASTER_MANAGEMENT_INTERNALLY,
                       .ReadyPolarity = SPI_RDY_POLARITY_HIGH},
     .mosi =
         {
             .ioPort = GPIOA,
             .ioDef = {.Pin = GPIO_PIN_7,
                       .Mode = GPIO_MODE_AF_PP,
                       .Pull = GPIO_NOPULL,
                       .Speed = GPIO_SPEED_FREQ_VERY_HIGH,
                       .Alternate = GPIO_AF5_SPI1},
         },
     .miso =
         {
             .ioPort = GPIOA,
             .ioDef = {.Pin = GPIO_PIN_6,
                       .Mode = GPIO_MODE_AF_PP,
                       .Pull = GPIO_NOPULL,
                       .Speed = GPIO_SPEED_FREQ_VERY_HIGH,
                       .Alternate = GPIO_AF5_SPI1},
         },
     .sclk =
         {
             .ioPort = GPIOA,
             .ioDef = {.Pin = GPIO_PIN_5,
                       .Mode = GPIO_MODE_AF_PP,
                       .Pull = GPIO_NOPULL,
                       .Speed = GPIO_SPEED_FREQ_VERY_HIGH,
                       .Alternate = GPIO_AF5_SPI1},
         },
     .cs = {.ioPort = GPIOD,
            .ioDef =
                {
                    .Pin = GPIO_PIN_14,
                    .Mode = GPIO_MODE_OUTPUT_PP,
                    .Pull = GPIO_NOPULL,
                    .Speed = GPIO_SPEED_FREQ_VERY_HIGH,
                },
            .initState = GPIO_PIN_SET},
     .isCsManaged = true}};

static const Spi* spiDrivers[DATA_ARRAY_LENGTH(spiDriversDef)];

static Stm32U5I2cHal i2cDriversDef[PCB0323_NUCLEOU575ZIQ_I2C_COUNT] = {
    // BOS1921A
    {.mode = I2C_MODE_FAST_MODE_PLUS,
     .type = HAL_I2C_MODE_MASTER,
     .instance.i2c = I2C3,
     .configuration.i2c =
         {
             /*
              * Timing register value calculated using the reference manual:
              *  - Ti2cclk = 4ns (250MHz)
              *  - PRESC = 3 (3 + 1) * 4ns = 16ns
              *  - SCLDEL = 2 ((2 + 1)) * 16ns = ~48ns)
              *  - SDADEL = 0 (0 ns)
              *  - SCLH = 16 (16 * 16ns = 256ns)
              *  - SCLL = 24 (24 * 16ns = 384ns)
              */
             .Timing = 0x30201018,
             .OwnAddress1 = 0,
             .AddressingMode = I2C_ADDRESSINGMODE_7BIT,
             .DualAddressMode = I2C_DUALADDRESS_DISABLE,
             .OwnAddress2 = 0,
             .OwnAddress2Masks = 0,
             .GeneralCallMode = I2C_GENERALCALL_DISABLE,
             .NoStretchMode = I2C_NOSTRETCH_DISABLE,
         },
     .timeout = 10000,
     .scl = {.ioPort = GPIOG,
             .ioDef =
                 {
                     .Pin = GPIO_PIN_7,
                     .Mode = GPIO_MODE_AF_OD,
                     .Pull = GPIO_PULLUP,
                     .Speed = GPIO_SPEED_FREQ_HIGH,
                     .Alternate = GPIO_AF4_I2C3,
                 },
             .initState = GPIO_PIN_SET},
     .sda = {.ioPort = GPIOG,
             .ioDef =
                 {
                     .Pin = GPIO_PIN_8,
                     .Mode = GPIO_MODE_AF_OD,
                     .Pull = GPIO_PULLUP,
                     .Speed = GPIO_SPEED_FREQ_HIGH,
                     .Alternate = GPIO_AF4_I2C3,
                 },
             .initState = GPIO_PIN_SET}}};
static const I2c* i2cDrivers[DATA_ARRAY_LENGTH(i2cDriversDef)];

Stm32U5GpioHal usbDM = {
    // USB_DM
    .ioPort = GPIOA,
    .ioDef =
        {
            .Pin = GPIO_PIN_11,
            .Mode = GPIO_MODE_AF_PP,
            .Pull = GPIO_NOPULL,
            .Speed = GPIO_SPEED_FREQ_VERY_HIGH,
            .Alternate = GPIO_AF10_USB,
        },
};
Stm32U5GpioHal usbDP = {
    // USB_DP
    .ioPort = GPIOA,
    .ioDef =
        {
            .Pin = GPIO_PIN_12,
            .Mode = GPIO_MODE_AF_PP,
            .Pull = GPIO_NOPULL,
            .Speed = GPIO_SPEED_FREQ_VERY_HIGH,
            .Alternate = GPIO_AF10_USB,
        },
};

static const Usb* usbService = NULL;
static bool initUsbService()
{
    if (usbService != NULL)
    {
        return true;
    }
    static Stm32U5UsbHal usbDef = {.pcdhandle = {.Instance = USB_OTG_FS,
                                                 .Init =
                                                     {
                                                         .dev_endpoints = 6,
                                                         .ep0_mps = 64,
                                                         .speed = PCD_SPEED_FULL,
                                                         .dma_enable = DISABLE,
                                                         .phy_itface = PCD_PHY_EMBEDDED,
                                                         .Sof_enable = ENABLE,
                                                         .low_power_enable = DISABLE,
                                                         .lpm_enable = DISABLE,
                                                         .battery_charging_enable = DISABLE,
                                                         .vbus_sensing_enable = DISABLE,
                                                         .use_dedicated_ep1 = DISABLE,
                                                     }},
                                   .usbHandle = {
                                       .id = DEVICE_FS,
                                       .pDesc = &usbStringDescriptor,
                                       .pClass = &usbDeviceClass,
                                   }};

    bool res = stm32u5GpioHalInitRaw(&usbDM) && stm32u5GpioHalInitRaw(&usbDP);
    usbService = res ? halUsbInit(&usbDef) : NULL;
    assert(usbService != NULL);
    return usbService != NULL;
}

bool pcb0323NucleoU575ziqInit()
{
    loggerInitSt(LogLevel_Debug);

    HAL_PWREx_DisableUCPDDeadBattery();

    __HAL_RCC_PWR_CLK_ENABLE();

    HAL_Init();

    SystemClock_Config();

    bool res = halTimeInit();

    for (size_t i = 0; res && i < DATA_ARRAY_LENGTH(gpioDriverDefs); i++)
    {
        gpios[i] = stm32u5GpioHalInit(&gpioDriverDefs[i]);
        res = res && gpios[i] != NULL;
        assert(res);
    }

    for (size_t index = 0; res && index < DATA_ARRAY_LENGTH(i2cDriversDef); index++)
    {
        i2cDrivers[index] = stm32u5I2cHalInit(&i2cDriversDef[index]);
        res = i2cDrivers[index] != NULL;
        assert(res);
    }

    for (size_t index = 0; res && index < DATA_ARRAY_LENGTH(spiDriversDef); index++)
    {
        spiDrivers[index] = stm32u5SpiHalInit(&spiDriversDef[index]);
        res = spiDrivers[index] != NULL;
    }

    return res;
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

    PeriphClkInit.PeriphClockSelection = RCC_PERIPHCLK_SPI1;
    PeriphClkInit.Spi1ClockSelection = RCC_SPI1CLKSOURCE_SYSCLK;
    if (HAL_RCCEx_PeriphCLKConfig(&PeriphClkInit) != HAL_OK)
    {
        assert("Peripheral Spi1 clock config error");
    }

    /* Timers Peripheral Clock Enable */
    __HAL_RCC_TIM7_CLK_ENABLE();

    SystemCoreClockUpdate();
}

bool getUserGpios(const Gpio** gpios, uint8_t* size)
{
    if (gpios != NULL)
    {
        *gpios = NULL;
    }

    if (size != NULL)
    {
        *size = 0;
    }

    return false;
}

const Led* boardErrorLedGetLed()
{
    static const Led* boardErrorLed = NULL;
    if (boardErrorLed == NULL)
    {
        if (gpios[PCB0323_NUCLEOU575ZIQ_GPIO_INDEX_D2_RED_LED] == NULL)
        {
            gpios[PCB0323_NUCLEOU575ZIQ_GPIO_INDEX_D2_RED_LED] =
                stm32u5GpioHalInit(&gpioDriverDefs[PCB0323_NUCLEOU575ZIQ_GPIO_INDEX_D2_RED_LED]);
        }
        boardErrorLed = ledInit(gpios[PCB0323_NUCLEOU575ZIQ_GPIO_INDEX_D2_RED_LED], LED_POLARITY_ACTIVE_LOW);
    }
    return boardErrorLed;
}

const Spi* pcb0323NucleoU575ziqGetSpi(Pcb0323NucleoU575ziqSpiIndex index)
{
    if (index < DATA_ARRAY_LENGTH(spiDrivers))
    {
        return spiDrivers[index];
    }
    return NULL;
}

const Gpio* pcb0323NucleoU575ziqGetGpio(Pcb0323NucleoU575ziqGpioIndex index)
{
    if (index < DATA_ARRAY_LENGTH(gpios))
    {
        return gpios[index];
    }
    return NULL;
}

const I2c* pcb0323NucleoU575ziqGetI2c(Pcb0323NucleoU575ziqI2cIndex index)
{
    if (index < DATA_ARRAY_LENGTH(i2cDrivers))
    {
        return i2cDrivers[index];
    }
    return NULL;
}

const Usb* pcb0323NucleoU575ziqGetUsb(void)
{
    if (usbService == NULL)
    {
        initUsbService();
    }
    return usbService;
}
