/*
 * All rights reserved, (c) 2023, This software was developed and is the property of BOREAS TECHNOLOGIES INC.
 * Any use, reproduction and modification of this source code must be in compliance with BOREAS TECHNOLOGIES INC.
 */

#include "pcb0187.h"

#include <assert.h>
#include <boreasHalMcu/drivers/led/led.h>
#include <peripheral/spiStm32f4.h>
#include <usbStmf4Def.h>

#include "boreasHalMcu/hal/halTime.h"
#include "boreasUtils/data.h"
#include "peripheral/gpioStm32f4.h"
#include "stLogger.h"
#include "usb/usbService.h"

#define NUMBER_OF_EXTERNAL_GPIOS (4)

static void SystemClock_Config(void);

/*
 * Embedded Peripheral Configurations
 */

#define EXTI0_IRQN_PRIORITY (5)
#define EXTI1_IRQN_PRIORITY (5)
#define EXTI2_IRQN_PRIORITY (5)
#define EXTI3_IRQN_PRIORITY (5)
#define EXTI4_IRQN_PRIORITY (5)
#define EXTI9_5_IRQN_PRIORITY (5)
#define EXTI15_10_IRQN_PRIORITY (5)

static const Stm32F4GpioHal ledGpioDriverArray[PCB0187_LED_COUNT] = {
    {// D1RedLed
     .ioPort = GPIOD,
     .ioDef =
         {
             .Pin = GPIO_PIN_14,
             .Mode = GPIO_MODE_OUTPUT_PP,
             .Pull = GPIO_NOPULL,
             .Speed = GPIO_SPEED_FREQ_LOW,
         },
     .initState = GPIO_PIN_SET},
    {// D1GreenLed
     .ioPort = GPIOD,
     .ioDef =
         {
             .Pin = GPIO_PIN_13,
             .Mode = GPIO_MODE_OUTPUT_PP,
             .Pull = GPIO_NOPULL,
             .Speed = GPIO_SPEED_FREQ_LOW,
         },
     .initState = GPIO_PIN_SET},
    {// D1BlueLed
     .ioPort = GPIOC,
     .ioDef =
         {
             .Pin = GPIO_PIN_6,
             .Mode = GPIO_MODE_OUTPUT_PP,
             .Pull = GPIO_NOPULL,
             .Speed = GPIO_SPEED_FREQ_LOW,
         },
     .initState = GPIO_PIN_SET},
    {// D2GreenLed
     .ioPort = GPIOC,
     .ioDef =
         {
             .Pin = GPIO_PIN_9,
             .Mode = GPIO_MODE_OUTPUT_PP,
             .Pull = GPIO_NOPULL,
             .Speed = GPIO_SPEED_FREQ_LOW,
         },
     .initState = GPIO_PIN_SET},
    {// D2BlueLed
     .ioPort = GPIOA,
     .ioDef =
         {
             .Pin = GPIO_PIN_10,
             .Mode = GPIO_MODE_OUTPUT_PP,
             .Pull = GPIO_NOPULL,
             .Speed = GPIO_SPEED_FREQ_LOW,
         },
     .initState = GPIO_PIN_SET},
    {// D2 RED LED
     .ioPort = GPIOC,
     .ioDef =
         {
             .Pin = GPIO_PIN_7,
             .Mode = GPIO_MODE_OUTPUT_PP,
             .Pull = GPIO_NOPULL,
             .Speed = GPIO_SPEED_FREQ_LOW,
         },
     .initState = GPIO_PIN_SET},
    {// IcRedLed
     .ioPort = GPIOC,
     .ioDef =
         {
             .Pin = GPIO_PIN_13,
             .Mode = GPIO_MODE_OUTPUT_PP,
             .Pull = GPIO_NOPULL,
             .Speed = GPIO_SPEED_FREQ_LOW,
         },
     .initState = GPIO_PIN_SET},
    {// IcGreenLed
     .ioPort = GPIOE,
     .ioDef =
         {
             .Pin = GPIO_PIN_3,
             .Mode = GPIO_MODE_OUTPUT_PP,
             .Pull = GPIO_NOPULL,
             .Speed = GPIO_SPEED_FREQ_LOW,
         },
     .initState = GPIO_PIN_SET},
    {// IcBlueLed
     .ioPort = GPIOE,
     .ioDef =
         {
             .Pin = GPIO_PIN_1,
             .Mode = GPIO_MODE_OUTPUT_PP,
             .Pull = GPIO_NOPULL,
             .Speed = GPIO_SPEED_FREQ_LOW,
         },
     .initState = GPIO_PIN_SET},
};

static const Stm32F4GpioHal gpioDriverArray[PCB0187_GPIO_COUNT] = {

    {// FlashHold
     .ioPort = GPIOE,
     .ioDef =
         {
             .Pin = GPIO_PIN_15,
             .Mode = GPIO_MODE_OUTPUT_PP,
             .Pull = GPIO_NOPULL,
             .Speed = GPIO_SPEED_FREQ_VERY_HIGH,
         },
     .initState = GPIO_PIN_SET},
    {
        // Io0
        .ioPort = GPIOB,
        .ioDef =
            {
                .Pin = GPIO_PIN_4,
                .Mode = GPIO_MODE_INPUT,
                .Pull = GPIO_PULLUP,
                .Speed = GPIO_SPEED_FREQ_VERY_HIGH,
            },
        .initState = GPIO_PIN_RESET,
        .ioIsr = {.irqNumber = EXTI4_IRQn, .irqPriority = EXTI4_IRQN_PRIORITY, .irqSubPriority = 0},
    },
    {// Io1
     .ioPort = GPIOB,
     .ioDef =
         {
             .Pin = GPIO_PIN_5,
             .Mode = GPIO_MODE_INPUT,
             .Pull = GPIO_PULLUP,
             .Speed = GPIO_SPEED_FREQ_VERY_HIGH,
         },
     .initState = GPIO_PIN_RESET},
    {// Io2
     .ioPort = GPIOB,
     .ioDef =
         {
             .Pin = GPIO_PIN_6,
             .Mode = GPIO_MODE_INPUT,
             .Pull = GPIO_PULLUP,
             .Speed = GPIO_SPEED_FREQ_VERY_HIGH,
         },
     .initState = GPIO_PIN_RESET},
    {// Io3
     .ioPort = GPIOB,
     .ioDef =
         {
             .Pin = GPIO_PIN_7,
             .Mode = GPIO_MODE_INPUT,
             .Pull = GPIO_PULLUP,
             .Speed = GPIO_SPEED_FREQ_VERY_HIGH,
         },
     .initState = GPIO_PIN_RESET},
    {
        // User Button
        .ioPort = GPIOC,
        .ioDef =
            {
                .Pin = GPIO_PIN_8,
                .Mode = GPIO_MODE_INPUT,
                .Pull = GPIO_NOPULL,
                .Speed = GPIO_SPEED_FREQ_VERY_HIGH,
            },
        .ioIsr = {.irqNumber = EXTI9_5_IRQn, .irqPriority = EXTI9_5_IRQN_PRIORITY, .irqSubPriority = 0},
    },
    {// BOS1211 GPIO0
     .ioPort = GPIOA,
     .ioDef =
         {
             .Pin = GPIO_PIN_0,
             .Mode = GPIO_MODE_INPUT,
             .Pull = GPIO_NOPULL,
             .Speed = GPIO_SPEED_FREQ_VERY_HIGH,
         },
     .initState = GPIO_PIN_RESET,
     .ioIsr = {.irqNumber = EXTI0_IRQn, .irqPriority = EXTI0_IRQN_PRIORITY, .irqSubPriority = 0}},
    {// BOS1211 GPIO1
     .ioPort = GPIOA,
     .ioDef =
         {
             .Pin = GPIO_PIN_1,
             .Mode = GPIO_MODE_INPUT,
             .Pull = GPIO_NOPULL,
             .Speed = GPIO_SPEED_FREQ_VERY_HIGH,
         },
     .initState = GPIO_PIN_RESET,
     .ioIsr = {.irqNumber = EXTI1_IRQn, .irqPriority = EXTI1_IRQN_PRIORITY, .irqSubPriority = 0}},
    {// BOS1211 GPIO2
     .ioPort = GPIOA,
     .ioDef =
         {
             .Pin = GPIO_PIN_2,
             .Mode = GPIO_MODE_INPUT,
             .Pull = GPIO_NOPULL,
             .Speed = GPIO_SPEED_FREQ_VERY_HIGH,
         },
     .initState = GPIO_PIN_RESET,
     .ioIsr = {.irqNumber = EXTI2_IRQn, .irqPriority = EXTI2_IRQN_PRIORITY, .irqSubPriority = 0}},
    {
        // BOS1211 GPIO3
        .ioPort = GPIOA,
        .ioDef =
            {
                .Pin = GPIO_PIN_3,
                .Mode = GPIO_MODE_INPUT,
                .Pull = GPIO_NOPULL,
                .Speed = GPIO_SPEED_FREQ_VERY_HIGH,
            },
        .initState = GPIO_PIN_RESET,
        .ioIsr = {.irqNumber = EXTI3_IRQn, .irqPriority = EXTI3_IRQN_PRIORITY, .irqSubPriority = 0},
    },
};
static const Gpio* gpios[DATA_ARRAY_LENGTH(gpioDriverArray)] = {};

#define BOS1211_SPI_CONFIGURATION                                                                                      \
    .Mode = SPI_MODE_MASTER, .Direction = SPI_DIRECTION_2LINES, .DataSize = SPI_DATASIZE_16BIT,                        \
    .CLKPolarity = SPI_POLARITY_LOW, .CLKPhase = SPI_PHASE_1EDGE, .NSS = SPI_NSS_SOFT,                                 \
    .BaudRatePrescaler = SPI_BAUDRATEPRESCALER_4, .FirstBit = SPI_FIRSTBIT_MSB, .TIMode = SPI_TIMODE_DISABLE,          \
    .CRCCalculation = SPI_CRCCALCULATION_DISABLE, .CRCPolynomial = 0

static const Stm32F4GpioHal spi4Mosi = {.ioPort = GPIOE,
                                        .ioDef = {.Pin = GPIO_PIN_6,
                                                  .Mode = GPIO_MODE_AF_PP,
                                                  .Pull = GPIO_NOPULL,
                                                  .Speed = GPIO_SPEED_FREQ_VERY_HIGH,
                                                  .Alternate = GPIO_AF5_SPI4}};
static const Stm32F4GpioHal spi4Miso = {.ioPort = GPIOE,
                                        .ioDef = {.Pin = GPIO_PIN_5,
                                                  .Mode = GPIO_MODE_AF_PP,
                                                  .Pull = GPIO_NOPULL,
                                                  .Speed = GPIO_SPEED_FREQ_VERY_HIGH,
                                                  .Alternate = GPIO_AF5_SPI4}};

static const Stm32F4GpioHal spi4Sclk = {.ioPort = GPIOE,
                                        .ioDef = {.Pin = GPIO_PIN_2,
                                                  .Mode = GPIO_MODE_AF_PP,
                                                  .Pull = GPIO_NOPULL,
                                                  .Speed = GPIO_SPEED_FREQ_VERY_HIGH,
                                                  .Alternate = GPIO_AF5_SPI4}};

static const Stm32F4SpiHal spiConf[PCB0187_SPI_COUNT] = {{.instance = SPI4,
                                                          .configuration = {BOS1211_SPI_CONFIGURATION},
                                                          .mosi = spi4Mosi,
                                                          .miso = spi4Miso,
                                                          .sclk = spi4Sclk,
                                                          .cs =
                                                              {// Spi4Cs0
                                                               .ioPort = GPIOE,
                                                               .ioDef =
                                                                   {
                                                                       .Pin = GPIO_PIN_4,
                                                                       .Mode = GPIO_MODE_OUTPUT_PP,
                                                                       .Pull = GPIO_NOPULL,
                                                                       .Speed = GPIO_SPEED_FREQ_VERY_HIGH,
                                                                   },
                                                               .initState = GPIO_PIN_SET},
                                                          .isCsManaged = true},
                                                         {.instance = SPI4,
                                                          .configuration = {BOS1211_SPI_CONFIGURATION},
                                                          .mosi = spi4Mosi,
                                                          .miso = spi4Miso,
                                                          .sclk = spi4Sclk,
                                                          .cs =
                                                              {// Spi4Cs1
                                                               .ioPort = GPIOE,
                                                               .ioDef =
                                                                   {
                                                                       .Pin = GPIO_PIN_8,
                                                                       .Mode = GPIO_MODE_OUTPUT_PP,
                                                                       .Pull = GPIO_NOPULL,
                                                                       .Speed = GPIO_SPEED_FREQ_VERY_HIGH,
                                                                   },
                                                               .initState = GPIO_PIN_SET},
                                                          .isCsManaged = true},
                                                         {.instance = SPI4,
                                                          .configuration = {BOS1211_SPI_CONFIGURATION},
                                                          .mosi = spi4Mosi,
                                                          .miso = spi4Miso,
                                                          .sclk = spi4Sclk,
                                                          .cs =
                                                              {// Spi4Cs2
                                                               .ioPort = GPIOE,
                                                               .ioDef =
                                                                   {
                                                                       .Pin = GPIO_PIN_10,
                                                                       .Mode = GPIO_MODE_OUTPUT_PP,
                                                                       .Pull = GPIO_NOPULL,
                                                                       .Speed = GPIO_SPEED_FREQ_VERY_HIGH,
                                                                   },
                                                               .initState = GPIO_PIN_SET},
                                                          .isCsManaged = true},
                                                         {.instance = SPI4,
                                                          .configuration = {BOS1211_SPI_CONFIGURATION},
                                                          .mosi = spi4Mosi,
                                                          .miso = spi4Miso,
                                                          .sclk = spi4Sclk,
                                                          .cs =
                                                              {// Spi4Cs3
                                                               .ioPort = GPIOE,
                                                               .ioDef =
                                                                   {
                                                                       .Pin = GPIO_PIN_9,
                                                                       .Mode = GPIO_MODE_OUTPUT_PP,
                                                                       .Pull = GPIO_NOPULL,
                                                                       .Speed = GPIO_SPEED_FREQ_VERY_HIGH,
                                                                   },
                                                               .initState = GPIO_PIN_SET},
                                                          .isCsManaged = true},
                                                         {.instance = SPI2,
                                                          .configuration = {.Mode = SPI_MODE_MASTER,
                                                                            .Direction = SPI_DIRECTION_2LINES,
                                                                            .DataSize = SPI_DATASIZE_8BIT,
                                                                            .CLKPolarity = SPI_POLARITY_LOW,
                                                                            .CLKPhase = SPI_PHASE_1EDGE,
                                                                            .NSS = SPI_NSS_SOFT,
                                                                            .BaudRatePrescaler =
                                                                                SPI_BAUDRATEPRESCALER_2,
                                                                            .FirstBit = SPI_FIRSTBIT_MSB,
                                                                            .TIMode = SPI_TIMODE_DISABLE,
                                                                            .CRCCalculation =
                                                                                SPI_CRCCALCULATION_DISABLE,
                                                                            .CRCPolynomial = 10},
                                                          .mosi = {.ioPort = GPIOB,
                                                                   .ioDef = {.Pin = GPIO_PIN_15,
                                                                             .Mode = GPIO_MODE_AF_PP,
                                                                             .Pull = GPIO_NOPULL,
                                                                             .Speed = GPIO_SPEED_FREQ_VERY_HIGH,
                                                                             .Alternate = GPIO_AF5_SPI2}},
                                                          .miso = {.ioPort = GPIOB,
                                                                   .ioDef = {.Pin = GPIO_PIN_14,
                                                                             .Mode = GPIO_MODE_AF_PP,
                                                                             .Pull = GPIO_NOPULL,
                                                                             .Speed = GPIO_SPEED_FREQ_VERY_HIGH,
                                                                             .Alternate = GPIO_AF5_SPI2}},
                                                          .sclk = {.ioPort = GPIOB,
                                                                   .ioDef = {.Pin = GPIO_PIN_13,
                                                                             .Mode = GPIO_MODE_AF_PP,
                                                                             .Pull = GPIO_NOPULL,
                                                                             .Speed = GPIO_SPEED_FREQ_VERY_HIGH,
                                                                             .Alternate = GPIO_AF5_SPI2}},
                                                          .cs = {.ioPort = GPIOB,
                                                                 .ioDef =
                                                                     {
                                                                         .Pin = GPIO_PIN_12,
                                                                         .Mode = GPIO_MODE_OUTPUT_PP,
                                                                         .Pull = GPIO_NOPULL,
                                                                         .Speed = GPIO_SPEED_FREQ_VERY_HIGH,
                                                                     },
                                                                 .initState = GPIO_PIN_SET},
                                                          /**
                                                           * NOTE
                                                           * Even if NSS is configured to software managed (.NSS =
                                                           * SPI_NSS_SOFT,), we have to disable the CS management from
                                                           * the SPI driver. This SPI port is used by the Flash driver
                                                           * which is responsible to manage the CS.
                                                           */
                                                          .isCsManaged = false}};

static const Spi* spiDrivers[NBR_OF_SPI];

static const Led* ledArray[PCB0187_LED_COUNT];

static const Usb* usbService = NULL;
static bool initUsbService()
{
    if (usbService != NULL)
    {
        return true;
    }
    Stm32F4GpioHal usbDm = {.ioPort = GPIOA,
                            .ioDef = {
                                .Pin = GPIO_PIN_11,
                                .Mode = GPIO_MODE_AF_PP,
                                .Pull = GPIO_NOPULL,
                                .Speed = GPIO_SPEED_FREQ_VERY_HIGH,
                                .Alternate = GPIO_AF10_OTG_FS,
                            }};

    Stm32F4GpioHal usbDp = {.ioPort = GPIOA,
                            .ioDef = {
                                .Pin = GPIO_PIN_12,
                                .Mode = GPIO_MODE_AF_PP,
                                .Pull = GPIO_NOPULL,
                                .Speed = GPIO_SPEED_FREQ_VERY_HIGH,
                                .Alternate = GPIO_AF10_OTG_FS,
                            }};

    static Stm32F4UsbHal usbDef = {.pcdhandle = {.Instance = USB_OTG_FS,
                                                 .Init =
                                                     {
                                                         .dev_endpoints = 6,
                                                         .speed = PCD_SPEED_FULL,
                                                         .dma_enable = DISABLE,
                                                         .phy_itface = PCD_PHY_EMBEDDED,
                                                         .Sof_enable = DISABLE,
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

    bool res = stm32f4GpioHalInitRaw(&usbDm) && stm32f4GpioHalInitRaw(&usbDp);
    usbService = res ? halUsbInit(&usbDef) : NULL;
    assert(usbService != NULL);
    return usbService != NULL;
}

bool pcb0187Init()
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

    for (size_t i = 0; res && i < DATA_ARRAY_LENGTH(ledGpioDriverArray); i++)
    {
        const Gpio* gpio = stm32f4GpioHalInit(&ledGpioDriverArray[i]);
        ledArray[i] = ledInit(gpio, LED_POLARITY_ACTIVE_LOW);
        res = ledArray[i] != NULL && gpio != NULL;
        assert(res);
    }

    for (size_t i = 0; res && i < DATA_ARRAY_LENGTH(spiConf) && res; i++)
    {
        spiDrivers[i] = stm32f4SpiHalInit(&spiConf[i]);
        res = spiDrivers[i] != NULL;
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

    PeriphClkInitStruct.PeriphClockSelection = RCC_PERIPHCLK_CLK48;
    PeriphClkInitStruct.Clk48ClockSelection = RCC_CLK48CLKSOURCE_PLLQ;

    if (HAL_RCCEx_PeriphCLKConfig(&PeriphClkInitStruct) != HAL_OK)
    {
        assert("USB clock Init failed");
    }

    /* Timers Peripheral Clock Enable */
    __HAL_RCC_TIM7_CLK_ENABLE();

    SystemCoreClockUpdate();
}

const Led* boardErrorLedGetLed()
{
    return ledArray[LED_INDEX_MCU_2_RED_LED];
}


bool getUserGpios(const Gpio** _gpios, uint8_t* size)
{
    bool res = false;
    if (_gpios != NULL && size != NULL && *size >= NUMBER_OF_EXTERNAL_GPIOS)
    {
        res = true;
        _gpios[0] = gpios[PCB0187_GPIO_INDEX_IO0];
        _gpios[1] = gpios[PCB0187_GPIO_INDEX_IO1];
        _gpios[2] = gpios[PCB0187_GPIO_INDEX_IO2];
        _gpios[3] = gpios[PCB0187_GPIO_INDEX_IO3];
    }

    if (size != NULL)
    {
        *size = NUMBER_OF_EXTERNAL_GPIOS;
    }

    return res;
}

const Spi* pcb0187GetSpi(Pcb0187SpiIndex index)
{
    if (index < DATA_ARRAY_LENGTH(spiDrivers))
    {
        return spiDrivers[index];
    }
    return NULL;
}

const Gpio* pcb0187GetGpio(Pcb0187GpioIndex index)
{
    if (index < DATA_ARRAY_LENGTH(gpioDriverArray))
    {
        return gpios[index];
    }
    return NULL;
}

const Usb* pcb0187GetUsb(void)
{
    if (usbService == NULL)
    {
        initUsbService();
    }
    return usbService;
}

const Led** pcb0187GetLed(Pcb0187LedIndex index)
{
    if (index < DATA_ARRAY_LENGTH(ledArray))
    {
        return &ledArray[index];
    }
    return NULL;
}
