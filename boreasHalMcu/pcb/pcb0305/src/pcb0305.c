/*
 * All rights reserved, (c) 2023, This software was developed and is the property of BOREAS TECHNOLOGIES INC.
 * Any use, reproduction and modification of this source code must be in compliance with BOREAS TECHNOLOGIES INC.
 */

#include "pcb0305.h"

#include <assert.h>
#include <boreasHalMcu/drivers/led/led.h>
#include <boreasHalMcu/drivers/led/rgbLed.h>
#include <gpioStm32u5.h>
#include <i2cStm32u5.h>
#include <spiStm32u5.h>
#include <stLogger.h>
#include <usbStm32u5Def.h>

#include "boreasHalMcu/drivers/gpio/gpio.h"
#include "boreasHalMcu/hal/halTime.h"
#include "boreasUtils/data.h"
#include "usb/usbService.h"


static void SystemClock_Config(void);

/*
 * Embedded Peripheral Configurations
 */

#define EXTI0_IRQN_PRIORITY (5)
#define EXTI1_IRQN_PRIORITY (5)
#define EXTI2_IRQN_PRIORITY (5)
#define EXTI3_IRQN_PRIORITY (5)
#define EXTI4_IRQN_PRIORITY (5)
#define EXTI5_IRQN_PRIORITY (5)
#define EXTI6_IRQN_PRIORITY (5)
#define EXTI8_IRQN_PRIORITY (5)


static const Stm32U5GpioHal ledGpioDef[PCB0305_LED_COUNT] = {{// D1_RED_LED
                                                              .ioPort = GPIOD,
                                                              .ioDef =
                                                                  {
                                                                      .Pin = GPIO_PIN_12,
                                                                      .Mode = GPIO_MODE_OUTPUT_PP,
                                                                      .Pull = GPIO_NOPULL,
                                                                      .Speed = GPIO_SPEED_FREQ_LOW,
                                                                  },
                                                              .initState = GPIO_PIN_SET},
                                                             {// D1_GREEN_LED
                                                              .ioPort = GPIOD,
                                                              .ioDef =
                                                                  {
                                                                      .Pin = GPIO_PIN_13,
                                                                      .Mode = GPIO_MODE_OUTPUT_PP,
                                                                      .Pull = GPIO_NOPULL,
                                                                      .Speed = GPIO_SPEED_FREQ_LOW,
                                                                  },
                                                              .initState = GPIO_PIN_SET},
                                                             {// D1_BLUE_LED
                                                              .ioPort = GPIOD,
                                                              .ioDef =
                                                                  {
                                                                      .Pin = GPIO_PIN_15,
                                                                      .Mode = GPIO_MODE_OUTPUT_PP,
                                                                      .Pull = GPIO_NOPULL,
                                                                      .Speed = GPIO_SPEED_FREQ_LOW,
                                                                  },
                                                              .initState = GPIO_PIN_SET},
                                                             {// D2_GREEN_LED
                                                              .ioPort = GPIOG,
                                                              .ioDef =
                                                                  {
                                                                      .Pin = GPIO_PIN_8,
                                                                      .Mode = GPIO_MODE_OUTPUT_PP,
                                                                      .Pull = GPIO_NOPULL,
                                                                      .Speed = GPIO_SPEED_FREQ_LOW,
                                                                  },
                                                              .initState = GPIO_PIN_SET},

                                                             {// D2_BLUE_LED
                                                              .ioPort = GPIOG,
                                                              .ioDef =
                                                                  {
                                                                      .Pin = GPIO_PIN_3,
                                                                      .Mode = GPIO_MODE_OUTPUT_PP,
                                                                      .Pull = GPIO_NOPULL,
                                                                      .Speed = GPIO_SPEED_FREQ_LOW,
                                                                  },
                                                              .initState = GPIO_PIN_SET},
                                                             {// DA Red
                                                              .ioPort = GPIOC,
                                                              .ioDef =
                                                                  {
                                                                      .Pin = GPIO_PIN_4,
                                                                      .Mode = GPIO_MODE_OUTPUT_PP,
                                                                      .Pull = GPIO_NOPULL,
                                                                      .Speed = GPIO_SPEED_FREQ_LOW,
                                                                  },
                                                              .initState = GPIO_PIN_SET},
                                                             {// DA Green
                                                              .ioPort = GPIOA,
                                                              .ioDef =
                                                                  {
                                                                      .Pin = GPIO_PIN_6,
                                                                      .Mode = GPIO_MODE_OUTPUT_PP,
                                                                      .Pull = GPIO_NOPULL,
                                                                      .Speed = GPIO_SPEED_FREQ_LOW,
                                                                  },
                                                              .initState = GPIO_PIN_SET},

                                                             {// DA Blue
                                                              .ioPort = GPIOA,
                                                              .ioDef =
                                                                  {
                                                                      .Pin = GPIO_PIN_5,
                                                                      .Mode = GPIO_MODE_OUTPUT_PP,
                                                                      .Pull = GPIO_NOPULL,
                                                                      .Speed = GPIO_SPEED_FREQ_LOW,
                                                                  },
                                                              .initState = GPIO_PIN_SET},
                                                             {// DB Red
                                                              .ioPort = GPIOE,
                                                              .ioDef =
                                                                  {
                                                                      .Pin = GPIO_PIN_5,
                                                                      .Mode = GPIO_MODE_OUTPUT_PP,
                                                                      .Pull = GPIO_NOPULL,
                                                                      .Speed = GPIO_SPEED_FREQ_LOW,
                                                                  },
                                                              .initState = GPIO_PIN_SET},
                                                             {// DB Green
                                                              .ioPort = GPIOE,
                                                              .ioDef =
                                                                  {
                                                                      .Pin = GPIO_PIN_3,
                                                                      .Mode = GPIO_MODE_OUTPUT_PP,
                                                                      .Pull = GPIO_NOPULL,
                                                                      .Speed = GPIO_SPEED_FREQ_LOW,
                                                                  },
                                                              .initState = GPIO_PIN_SET},

                                                             {// DB Blue
                                                              .ioPort = GPIOE,
                                                              .ioDef =
                                                                  {
                                                                      .Pin = GPIO_PIN_1,
                                                                      .Mode = GPIO_MODE_OUTPUT_PP,
                                                                      .Pull = GPIO_NOPULL,
                                                                      .Speed = GPIO_SPEED_FREQ_LOW,
                                                                  },
                                                              .initState = GPIO_PIN_SET},
                                                             {// D2_RED_LED
                                                              .ioPort = GPIOG,
                                                              .ioDef =
                                                                  {
                                                                      .Pin = GPIO_PIN_5,
                                                                      .Mode = GPIO_MODE_OUTPUT_PP,
                                                                      .Pull = GPIO_NOPULL,
                                                                      .Speed = GPIO_SPEED_FREQ_LOW,
                                                                  },
                                                              .initState = GPIO_PIN_SET}};
static const Gpio* ledGpioArray[DATA_ARRAY_LENGTH(ledGpioDef)];


static const Stm32U5GpioHal gpioDef[PCB0305_GPIO_COUNT] = {
    {
        // BOS_SYNC_GPIO
        .ioPort = GPIOA,
        .ioDef =
            {
                .Pin = GPIO_PIN_2,
                .Mode = GPIO_MODE_INPUT,
                .Pull = GPIO_NOPULL,
                .Speed = GPIO_SPEED_FREQ_LOW,
            },
        .initState = GPIO_PIN_RESET,
    },
    {// FLASH_HOLD
     .ioPort = GPIOD,
     .ioDef =
         {
             .Pin = GPIO_PIN_10,
             .Mode = GPIO_MODE_OUTPUT_PP,
             .Pull = GPIO_NOPULL,
             .Speed = GPIO_SPEED_FREQ_VERY_HIGH,
         },
     .initState = GPIO_PIN_SET},
    {
        // IO0
        .ioPort = GPIOE,
        .ioDef =
            {
                .Pin = GPIO_PIN_7,
                .Mode = GPIO_MODE_INPUT,
                .Pull = GPIO_PULLUP,
                .Speed = GPIO_SPEED_FREQ_VERY_HIGH,
            },
        .initState = GPIO_PIN_RESET,
    },
    {// IO1
     .ioPort = GPIOE,
     .ioDef =
         {
             .Pin = GPIO_PIN_9,
             .Mode = GPIO_MODE_INPUT,
             .Pull = GPIO_PULLUP,
             .Speed = GPIO_SPEED_FREQ_VERY_HIGH,
         },
     .initState = GPIO_PIN_RESET},
    {// IO2
     .ioPort = GPIOE,
     .ioDef =
         {
             .Pin = GPIO_PIN_10,
             .Mode = GPIO_MODE_INPUT,
             .Pull = GPIO_PULLUP,
             .Speed = GPIO_SPEED_FREQ_VERY_HIGH,
         },
     .initState = GPIO_PIN_RESET},
    {// IO3
     .ioPort = GPIOE,
     .ioDef =
         {
             .Pin = GPIO_PIN_8,
             .Mode = GPIO_MODE_INPUT,
             .Pull = GPIO_PULLUP,
             .Speed = GPIO_SPEED_FREQ_VERY_HIGH,
         },
     .initState = GPIO_PIN_RESET},
    {
        // USER_BUTTON
        .ioPort = GPIOB,
        .ioDef =
            {
                .Pin = GPIO_PIN_6,
                .Mode = GPIO_MODE_INPUT,
                .Pull = GPIO_NOPULL,
                .Speed = GPIO_SPEED_FREQ_VERY_HIGH,
            },
        .ioIsr = {.irqNumber = EXTI6_IRQn, .irqPriority = EXTI6_IRQN_PRIORITY, .irqSubPriority = 0},
    },
    {// VDDIO Control
     .ioPort = GPIOF,
     .ioDef = {.Pin = GPIO_PIN_2, .Mode = GPIO_MODE_OUTPUT_PP, .Pull = GPIO_NOPULL, .Speed = GPIO_SPEED_LOW},
     .initState = GPIO_PIN_RESET},
    {// VBUS Control
     .ioPort = GPIOC,
     .ioDef = {.Pin = GPIO_PIN_5, .Mode = GPIO_MODE_OUTPUT_PP, .Pull = GPIO_NOPULL, .Speed = GPIO_SPEED_LOW},
     .initState = GPIO_PIN_RESET},
    {// BOS1921A_GPIO
     .ioPort = GPIOC,
     .ioDef =
         {
             .Pin = GPIO_PIN_3,
             // Set as an output to allow Address programming.
             .Mode = GPIO_MODE_OUTPUT_PP,
             .Pull = GPIO_NOPULL,
             .Speed = GPIO_SPEED_FREQ_LOW,
         },
     .initState = GPIO_PIN_SET,
     .ioIsr = {.irqNumber = EXTI3_IRQn, .irqPriority = EXTI3_IRQN_PRIORITY, .irqSubPriority = 0}},
    {// BOS1921B_GPIO
     .ioPort = GPIOE,
     .ioDef =
         {
             .Pin = GPIO_PIN_4,
             // Set as an output to allow Address programming.
             .Mode = GPIO_MODE_OUTPUT_PP,
             .Pull = GPIO_NOPULL,
             .Speed = GPIO_SPEED_FREQ_LOW,
         },
     .initState = GPIO_PIN_SET,
     .ioIsr = {.irqNumber = EXTI4_IRQn, .irqPriority = EXTI4_IRQN_PRIORITY, .irqSubPriority = 0}}};
static const Gpio* gpioArray[DATA_ARRAY_LENGTH(gpioDef)];

static const Stm32U5SpiHal spiDriversDef[PCB0305_SPI_COUNT] = {
    // SPI_INDEX_FLASH
    {.instance = SPI2,
     .configuration =
         {
             .Mode = SPI_MODE_MASTER,
             .Direction = SPI_DIRECTION_2LINES,
             .DataSize = SPI_DATASIZE_8BIT,
             .CLKPolarity = SPI_POLARITY_LOW,
             .CLKPhase = SPI_PHASE_1EDGE,
             .NSS = SPI_NSS_SOFT,
             .BaudRatePrescaler = SPI_BAUDRATEPRESCALER_2,
             .FirstBit = SPI_FIRSTBIT_MSB,
             .TIMode = SPI_TIMODE_DISABLE,
             .CRCCalculation = SPI_CRCCALCULATION_DISABLE,
             .CRCPolynomial = 10,
             .NSSPMode = SPI_NSS_PULSE_DISABLE,
             .NSSPolarity = SPI_NSS_POLARITY_LOW,
             .FifoThreshold = SPI_FIFO_THRESHOLD_01DATA,
             .MasterSSIdleness = SPI_MASTER_SS_IDLENESS_00CYCLE,
             .MasterInterDataIdleness = SPI_MASTER_INTERDATA_IDLENESS_00CYCLE,
             .MasterReceiverAutoSusp = SPI_MASTER_RX_AUTOSUSP_DISABLE,
             .MasterKeepIOState = SPI_MASTER_KEEP_IO_STATE_DISABLE,
             .IOSwap = SPI_IO_SWAP_DISABLE,
             .ReadyMasterManagement = SPI_RDY_MASTER_MANAGEMENT_INTERNALLY,
             .ReadyPolarity = SPI_RDY_POLARITY_HIGH,
         },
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
      * Even if NSS is configured to software managed (.NSS = SPI_NSS_SOFT,), we have to disable
      * the CS management from the SPI driver. This SPI port is used by the Flash driver which is
      * responsible to manage the CS.
      */
     .isCsManaged = false},
};

static const Spi* spiDrivers[DATA_ARRAY_LENGTH(spiDriversDef)];

static const Stm32U5I2cHal i2cDriversDef[PCB0305_I2C_COUNT] = {
    // BOS1921A
    {.mode = I2C_MODE_FAST_MODE_PLUS,
     .type = HAL_I2C_MODE_MASTER,
     .instance.i2c = I2C3,
     .configuration.i2c =
         {
             /*
              * Timing register value calculated using the reference manual:
              *  - Ti2cclk = 20.83ns (48MHz)
              *  - PRESC = 0
              *  - SCLDEL = 2 (3 * 20.83ns = ~62.5ns)
              *  - SDADEL = 0 (0 ns)
              *  - SCLH = 12 (13 * 20.83ns = 270ns)
              *  - SCLL = 23 (24 * 20.83ns = 499ns)
              */
             .Timing = 0x00200C17,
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
          .ioPort = GPIOC,
          .ioDef = {.Pin = GPIO_PIN_0,
                    .Mode = GPIO_MODE_AF_OD,
                    .Pull = GPIO_NOPULL,
                    .Speed = GPIO_SPEED_FREQ_VERY_HIGH,
                    .Alternate = GPIO_AF4_I2C3}},
     .sda =
         {// BOS1921A_I2C_SDA
          .ioPort = GPIOC,
          .ioDef = {.Pin = GPIO_PIN_1,
                    .Mode = GPIO_MODE_AF_OD,
                    .Pull = GPIO_NOPULL,
                    .Speed = GPIO_SPEED_FREQ_VERY_HIGH,
                    .Alternate = GPIO_AF4_I2C3}}

    },
    // BOS1921B
    {
        .mode = I2C_MODE_FAST_MODE_PLUS,
        .type = HAL_I2C_MODE_MASTER,
        .instance.i2c = I2C2,
        .configuration.i2c =
            {
                /*
                 * Timing register value calculated using the reference manual:
                 *  - Ti2cclk = 20.83ns (48MHz)
                 *  - PRESC = 0
                 *  - SCLDEL = 2 (3 * 20.83ns = ~62.5ns)
                 *  - SDADEL = 0 (0 ns)
                 *  - SCLH = 12 (13 * 20.83ns = 270ns)
                 *  - SCLL = 23 (24 * 20.83ns = 499ns)
                 */
                .Timing = 0x00200C17,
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
            {// BOS1921B_I2C_SCL,
             .ioPort = GPIOF,
             .ioDef = {.Pin = GPIO_PIN_1,
                       .Mode = GPIO_MODE_AF_OD,
                       .Pull = GPIO_NOPULL,
                       .Speed = GPIO_SPEED_FREQ_VERY_HIGH,
                       .Alternate = GPIO_AF4_I2C2}},
        .sda =
            {// BOS1921B_I2C_SDA
             .ioPort = GPIOF,
             .ioDef = {.Pin = GPIO_PIN_0,
                       .Mode = GPIO_MODE_AF_OD,
                       .Pull = GPIO_NOPULL,
                       .Speed = GPIO_SPEED_FREQ_VERY_HIGH,
                       .Alternate = GPIO_AF4_I2C2}},
    }};

static const I2c* i2cDrivers[DATA_ARRAY_LENGTH(i2cDriversDef)];


static const Stm32U5GpioHal usbDM = {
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

static const Stm32U5GpioHal usbDP = {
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

static const Led* ledArray[PCB0305_LED_COUNT];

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

static const RgbLed* rgbLed[PBC0305_RGB_LED_COUNT];
static bool initRgbLed()
{
    rgbLed[PCB0305_RGB_LED_D1] =
        rgbLedInit(ledGpioArray[PCB0305_LED_INDEX_D1_RED_LED], ledGpioArray[PCB0305_LED_INDEX_D1_GREEN_LED],
                   ledGpioArray[PCB0305_LED_INDEX_D1_BLUE_LED], LED_POLARITY_ACTIVE_LOW);
    rgbLed[PCB0305_RGB_LED_D2] =
        rgbLedInit(ledGpioArray[PCB0305_LED_INDEX_D2_RED_LED], ledGpioArray[PCB0305_LED_INDEX_D2_GREEN_LED],
                   ledGpioArray[PCB0305_LED_INDEX_D2_BLUE_LED], LED_POLARITY_ACTIVE_LOW);

    rgbLed[PCB0305_RGB_LED_BOS1921_SLOT_A] =
        rgbLedInit(ledGpioArray[PCB0305_LED_INDEX_BOS1921A_RED_LED], ledGpioArray[PCB0305_LED_INDEX_BOS1921A_GREEN_LED],
                   ledGpioArray[PCB0305_LED_INDEX_BOS1921A_BLUE_LED], LED_POLARITY_ACTIVE_LOW);
    rgbLed[PCB0305_RGB_LED_BOS1921_SLOT_B] =
        rgbLedInit(ledGpioArray[PCB0305_LED_INDEX_BOS1921B_RED_LED], ledGpioArray[PCB0305_LED_INDEX_BOS1921B_GREEN_LED],
                   ledGpioArray[PCB0305_LED_INDEX_BOS1921B_BLUE_LED], LED_POLARITY_ACTIVE_LOW);

    bool res = true;
    for (size_t i = 0; i < DATA_ARRAY_LENGTH(rgbLed); i++)
    {
        res = res && rgbLed[i] != NULL;
    }
    return res;
}

bool pcb0305Init()
{
    loggerInitSt(LogLevel_Debug);

    HAL_PWREx_DisableUCPDDeadBattery();

    __HAL_RCC_PWR_CLK_ENABLE();

    HAL_Init();

    SystemClock_Config();

    bool res = halTimeInit();

    for (size_t i = 0; i < DATA_ARRAY_LENGTH(gpioDef); i++)
    {
        gpioArray[i] = stm32u5GpioHalInit(&gpioDef[i]);
        res = res && gpioArray[i] != NULL;
        assert(gpioArray[i] != NULL);
    }

    for (size_t i = 0; i < DATA_ARRAY_LENGTH(ledGpioDef); i++)
    {
        ledGpioArray[i] = stm32u5GpioHalInit(&ledGpioDef[i]);
        res = res && ledGpioArray[i] != NULL;
        assert(ledGpioArray[i] != NULL);
    }

    for (size_t i = 0; i < DATA_ARRAY_LENGTH(i2cDriversDef); i++)
    {
        i2cDrivers[i] = stm32u5I2cHalInit(&i2cDriversDef[i]);
        res = res && i2cDrivers[i] != NULL;
        assert(i2cDrivers[i] != NULL);
    }

    for (size_t index = 0; index < DATA_ARRAY_LENGTH(spiDrivers) && res; index++)
    {
        spiDrivers[index] = stm32u5SpiHalInit(&spiDriversDef[index]);
        res = spiDrivers[index] != NULL;
        assert(res);
    }

    for (uint8_t i = 0; i < DATA_ARRAY_LENGTH(ledArray); i++)
    {
        ledArray[i] = ledInit(ledGpioArray[i], LED_POLARITY_ACTIVE_LOW);
        res = res && ledArray[i] != NULL;
    }

    res = res && initRgbLed();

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

const Led* boardErrorLedGetLed()
{
    return ledArray[PCB0305_LED_INDEX_D2_RED_LED];
}


const Gpio* pcb0305GetGpio(Pcb0305GpioIndex index)
{
    if (index < DATA_ARRAY_LENGTH(gpioArray))
    {
        return gpioArray[index];
    }
    return NULL;
}

const I2c* pcb0305GetI2c(Pcb0305I2cIndex index)
{
    if (index < DATA_ARRAY_LENGTH(i2cDrivers))
    {
        return i2cDrivers[index];
    }
    return NULL;
}

const Spi* pcb0305GetSpi(Pcb0305SpiIndex index)
{
    if (index < DATA_ARRAY_LENGTH(spiDrivers))
    {
        return spiDrivers[index];
    }
    return NULL;
}

const Usb* pcb0305GetUsb(void)
{
    if (usbService == NULL)
    {
        initUsbService();
    }
    return usbService;
}

const Led** pcb0305GetLed(PCB0305LedIndex index)
{
    if (index < DATA_ARRAY_LENGTH(ledArray))
    {
        return &ledArray[index];
    }
    return NULL;
}

const RgbLed* pcb0305GetRgbLed(Pcb0305RgbLedIndex index)
{
    if (index < DATA_ARRAY_LENGTH(rgbLed))
    {
        return rgbLed[index];
    }
    return NULL;
}
