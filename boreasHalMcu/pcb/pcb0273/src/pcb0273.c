/*
 * All rights reserved, (c) 2023, This software was developed and is the property of BOREAS TECHNOLOGIES INC.
 * Any use, reproduction and modification of this source code must be in compliance with BOREAS TECHNOLOGIES INC.
 */

#include "pcb0273.h"

#include <assert.h>
#include <ioExpander/tca9535/tca9535Driver.h>

#include "boreasHalMcu/hal/halTime.h"
#include "boreasUtils/data.h"
#include "gpioStm32f4.h"
#include "i2cStm32f4.h"
#include "ioExpander/gpioIoExpander.h"
#include "service/monitoring/boardErrorLed.h"
#include "service/monitoring/ledManager.h"
#include "spiStm32f4.h"
#include "stLogger.h"
#include "usb/usbService.h"
#include "usbStmf4Def.h"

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

typedef enum
{
    PCB0273_LED_GPIO_INDEX_D1_RED_LED = 0,
    PCB0273_LED_GPIO_INDEX_D1_GREEN_LED,
    PCB0273_LED_GPIO_INDEX_D1_BLUE_LED,
    PCB0273_LED_GPIO_INDEX_D2_GREEN_LED,
    PCB0273_LED_GPIO_INDEX_D2_BLUE_LED,
    PCB0273_LED_GPIO_INDEX_D2_RED_LED,
    PCB0273_LED_GPIO_COUNT
} Pcb0273LedGpioIndex;

static const Stm32F4GpioHal ledGpioDefs[PCB0273_LED_GPIO_COUNT] = {

    {// D1RedLed
     .ioPort = GPIOD,
     .ioDef =
         {
             .Pin = GPIO_PIN_10,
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
             .Pin = GPIO_PIN_8,
             .Mode = GPIO_MODE_OUTPUT_PP,
             .Pull = GPIO_NOPULL,
             .Speed = GPIO_SPEED_FREQ_LOW,
         },
     .initState = GPIO_PIN_SET},
    {// D2RedLed
     .ioPort = GPIOC,
     .ioDef =
         {
             .Pin = GPIO_PIN_7,
             .Mode = GPIO_MODE_OUTPUT_PP,
             .Pull = GPIO_NOPULL,
             .Speed = GPIO_SPEED_FREQ_LOW,
         },
     .initState = GPIO_PIN_SET}};

static const Gpio* ledGpios[DATA_ARRAY_LENGTH(ledGpioDefs)];

static const Stm32F4GpioHal gpioDefs[PCB0273_GPIO_COUNT] = {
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
        .ioPort = GPIOA,
        .ioDef =
            {
                .Pin = GPIO_PIN_3,
                .Mode = GPIO_MODE_INPUT,
                .Pull = GPIO_PULLUP,
                .Speed = GPIO_SPEED_FREQ_VERY_HIGH,
            },
        .initState = GPIO_PIN_RESET,
        .ioIsr = {.irqNumber = EXTI3_IRQn, .irqPriority = EXTI3_IRQN_PRIORITY, .irqSubPriority = 0},
    },
    {// Io1
     .ioPort = GPIOA,
     .ioDef =
         {
             .Pin = GPIO_PIN_2,
             .Mode = GPIO_MODE_INPUT,
             .Pull = GPIO_PULLUP,
             .Speed = GPIO_SPEED_FREQ_VERY_HIGH,
         },
     .initState = GPIO_PIN_RESET},
    {// Io2
     .ioPort = GPIOA,
     .ioDef =
         {
             .Pin = GPIO_PIN_1,
             .Mode = GPIO_MODE_INPUT,
             .Pull = GPIO_PULLUP,
             .Speed = GPIO_SPEED_FREQ_VERY_HIGH,
         },
     .initState = GPIO_PIN_RESET},
    {// Io3
     .ioPort = GPIOA,
     .ioDef =
         {
             .Pin = GPIO_PIN_0,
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
    {// BOS0614 GPIo0
     .ioPort = GPIOD,
     .ioDef =
         {
             .Pin = GPIO_PIN_7,
             .Mode = GPIO_MODE_INPUT,
             .Pull = GPIO_NOPULL,
             .Speed = GPIO_SPEED_FREQ_VERY_HIGH,
         },
     .initState = GPIO_PIN_RESET,
     .ioIsr = {.irqNumber = EXTI9_5_IRQn, .irqPriority = EXTI9_5_IRQN_PRIORITY, .irqSubPriority = 0}},
    {// BOS0614 GPIo1
     .ioPort = GPIOD,
     .ioDef =
         {
             .Pin = GPIO_PIN_6,
             .Mode = GPIO_MODE_INPUT,
             .Pull = GPIO_NOPULL,
             .Speed = GPIO_SPEED_FREQ_VERY_HIGH,
         },
     .initState = GPIO_PIN_RESET,
     .ioIsr = {.irqNumber = EXTI9_5_IRQn, .irqPriority = EXTI9_5_IRQN_PRIORITY, .irqSubPriority = 0}},
    {// BOS0614 GPIo2
     .ioPort = GPIOD,
     .ioDef =
         {
             .Pin = GPIO_PIN_5,
             .Mode = GPIO_MODE_INPUT,
             .Pull = GPIO_NOPULL,
             .Speed = GPIO_SPEED_FREQ_VERY_HIGH,
         },
     .initState = GPIO_PIN_RESET,
     .ioIsr = {.irqNumber = EXTI9_5_IRQn, .irqPriority = EXTI9_5_IRQN_PRIORITY, .irqSubPriority = 0}},
    {// BOS0614 GPIo3
     .ioPort = GPIOD,
     .ioDef =
         {
             .Pin = GPIO_PIN_4,
             .Mode = GPIO_MODE_INPUT,
             .Pull = GPIO_NOPULL,
             .Speed = GPIO_SPEED_FREQ_VERY_HIGH,
         },
     .initState = GPIO_PIN_RESET,
     .ioIsr = {.irqNumber = EXTI4_IRQn, .irqPriority = EXTI4_IRQN_PRIORITY, .irqSubPriority = 0}},
    {
        // IC Sleep
        .ioPort = GPIOC,
        .ioDef =
            {
                .Pin = GPIO_PIN_13,
                .Mode = GPIO_MODE_INPUT,
                .Pull = GPIO_NOPULL,
                .Speed = GPIO_SPEED_FREQ_VERY_HIGH,
            },
        .ioIsr = {.irqNumber = EXTI15_10_IRQn, .irqPriority = EXTI15_10_IRQN_PRIORITY, .irqSubPriority = 0},
    }};
static const Gpio* gpios[DATA_ARRAY_LENGTH(gpioDefs)];

static const Stm32F4SpiHal spiDef[PCB0273_SPI_COUNT] = {
    // Flash memory
    {.instance = SPI2,
     .configuration = {.Mode = SPI_MODE_MASTER,
                       .Direction = SPI_DIRECTION_2LINES,
                       .DataSize = SPI_DATASIZE_8BIT,
                       .CLKPolarity = SPI_POLARITY_LOW,
                       .CLKPhase = SPI_PHASE_1EDGE,
                       .NSS = SPI_NSS_SOFT,
                       .BaudRatePrescaler = SPI_BAUDRATEPRESCALER_2,
                       .FirstBit = SPI_FIRSTBIT_MSB,
                       .TIMode = SPI_TIMODE_DISABLE,
                       .CRCCalculation = SPI_CRCCALCULATION_DISABLE,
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
      * Even if NSS is configured to software managed (.NSS = SPI_NSS_SOFT,), we have to disable
      * the CS management from the SPI driver. This SPI port is used by the Flash driver which is
      * responsible to manage the CS.
      */
     .isCsManaged = false}};

static const Spi* spiDrivers[DATA_ARRAY_LENGTH(spiDef)];

static const Stm32F4I2cHal i2cDriversDef[PCB0273_I2C_COUNT] = {
    // GPIO Expander
    {.mode = I2C_MODE_STANDARD,
     .type = HAL_I2C_MODE_MASTER,
     .instance.i2c = I2C1,
     .configuration.i2c =
         {
             .ClockSpeed = 50000,
             .DutyCycle = I2C_DUTYCYCLE_2,
             .OwnAddress1 = 0,
             .AddressingMode = I2C_ADDRESSINGMODE_7BIT,
             .DualAddressMode = I2C_DUALADDRESS_DISABLE,
             .OwnAddress2 = 0,
             .GeneralCallMode = I2C_GENERALCALL_DISABLE,
             .NoStretchMode = I2C_NOSTRETCH_DISABLE,
         },
     .timeout = 10000,
     .scl =
         {
             // I2c1SCL
             .ioPort = GPIOB,
             .ioDef = {.Pin = GPIO_PIN_8,
                       .Mode = GPIO_MODE_AF_OD,
                       .Pull = GPIO_NOPULL,
                       .Speed = GPIO_SPEED_FREQ_VERY_HIGH,
                       .Alternate = GPIO_AF4_I2C1},
         },
     .sda =
         {
             // I2c1SDA
             .ioPort = GPIOB,
             .ioDef = {.Pin = GPIO_PIN_9,
                       .Mode = GPIO_MODE_AF_OD,
                       .Pull = GPIO_NOPULL,
                       .Speed = GPIO_SPEED_FREQ_VERY_HIGH,
                       .Alternate = GPIO_AF4_I2C1},
         }},
    // BOS0614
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
         {
             // I2cFmp1SCL
             .ioPort = GPIOD,
             .ioDef = {.Pin = GPIO_PIN_14,
                       .Mode = GPIO_MODE_AF_OD,
                       .Pull = GPIO_NOPULL,
                       .Speed = GPIO_SPEED_FREQ_VERY_HIGH,
                       .Alternate = GPIO_AF4_FMPI2C1},
         },
     .sda = {
         // I2cFmp1SDA

         .ioPort = GPIOD,
         .ioDef = {.Pin = GPIO_PIN_15,
                   .Mode = GPIO_MODE_AF_OD,
                   .Pull = GPIO_NOPULL,
                   .Speed = GPIO_SPEED_FREQ_VERY_HIGH,
                   .Alternate = GPIO_AF4_FMPI2C1},
     }}};
static const I2c* i2cDrivers[DATA_ARRAY_LENGTH(i2cDriversDef)];

const Stm32F4GpioHal usbDM = {
    .ioPort = GPIOA,
    .ioDef =
        {
            .Pin = GPIO_PIN_11,
            .Mode = GPIO_MODE_AF_PP,
            .Pull = GPIO_NOPULL,
            .Speed = GPIO_SPEED_FREQ_VERY_HIGH,
            .Alternate = GPIO_AF10_OTG_FS,
        },
};
const Stm32F4GpioHal usbDP = {
    // USB DP
    .ioPort = GPIOA,
    .ioDef =
        {
            .Pin = GPIO_PIN_12,
            .Mode = GPIO_MODE_AF_PP,
            .Pull = GPIO_NOPULL,
            .Speed = GPIO_SPEED_FREQ_VERY_HIGH,
            .Alternate = GPIO_AF10_OTG_FS,
        },
};
static const Usb* usbService = NULL;

typedef struct
{
    GpioType gpioType;
    uint8_t gpioIndex;
    uint8_t polarity;
    const Led* led;
} LedDriverConfig;

typedef enum
{
    GPIO_EXPANDER_INDEX_CHANNEL_0_RED_LED = 0,
    GPIO_EXPANDER_INDEX_CHANNEL_0_GREEN_LED,
    GPIO_EXPANDER_INDEX_CHANNEL_0_BLUE_LED,
    GPIO_EXPANDER_INDEX_CHANNEL_1_RED_LED,
    GPIO_EXPANDER_INDEX_CHANNEL_1_GREEN_LED,
    GPIO_EXPANDER_INDEX_CHANNEL_1_BLUE_LED,
    GPIO_EXPANDER_INDEX_CHANNEL_2_RED_LED,
    GPIO_EXPANDER_INDEX_CHANNEL_2_GREEN_LED,
    GPIO_EXPANDER_INDEX_CHANNEL_2_BLUE_LED,
    GPIO_EXPANDER_INDEX_CHANNEL_3_RED_LED,
    GPIO_EXPANDER_INDEX_CHANNEL_3_GREEN_LED,
    GPIO_EXPANDER_INDEX_CHANNEL_3_BLUE_LED,
} GpioExpanderIndex;

static LedDriverConfig ledDrivers[] = {
    {.gpioIndex = PCB0273_LED_GPIO_INDEX_D1_RED_LED, .polarity = LED_POLARITY_ACTIVE_LOW, .gpioType = GPIO_TYPE_BOARD},
    {.gpioIndex = PCB0273_LED_GPIO_INDEX_D1_GREEN_LED,
     .polarity = LED_POLARITY_ACTIVE_LOW,
     .gpioType = GPIO_TYPE_BOARD},
    {.gpioIndex = PCB0273_LED_GPIO_INDEX_D1_BLUE_LED, .polarity = LED_POLARITY_ACTIVE_LOW, .gpioType = GPIO_TYPE_BOARD},
    {.gpioIndex = PCB0273_LED_GPIO_INDEX_D2_GREEN_LED,
     .polarity = LED_POLARITY_ACTIVE_LOW,
     .gpioType = GPIO_TYPE_BOARD},
    {.gpioIndex = PCB0273_LED_GPIO_INDEX_D2_BLUE_LED, .polarity = LED_POLARITY_ACTIVE_LOW, .gpioType = GPIO_TYPE_BOARD},
    {.gpioIndex = PCB0273_LED_GPIO_INDEX_D2_RED_LED, .polarity = LED_POLARITY_ACTIVE_LOW, .gpioType = GPIO_TYPE_BOARD},
    {.gpioIndex = GPIO_EXPANDER_INDEX_CHANNEL_0_RED_LED,
     .polarity = LED_POLARITY_ACTIVE_LOW,
     .gpioType = GPIO_TYPE_IO_EXPANDER},
    {.gpioIndex = GPIO_EXPANDER_INDEX_CHANNEL_0_GREEN_LED,
     .polarity = LED_POLARITY_ACTIVE_LOW,
     .gpioType = GPIO_TYPE_IO_EXPANDER},
    {.gpioIndex = GPIO_EXPANDER_INDEX_CHANNEL_0_BLUE_LED,
     .polarity = LED_POLARITY_ACTIVE_LOW,
     .gpioType = GPIO_TYPE_IO_EXPANDER},
    {.gpioIndex = GPIO_EXPANDER_INDEX_CHANNEL_1_RED_LED,
     .polarity = LED_POLARITY_ACTIVE_LOW,
     .gpioType = GPIO_TYPE_IO_EXPANDER},
    {.gpioIndex = GPIO_EXPANDER_INDEX_CHANNEL_1_GREEN_LED,
     .polarity = LED_POLARITY_ACTIVE_LOW,
     .gpioType = GPIO_TYPE_IO_EXPANDER},
    {.gpioIndex = GPIO_EXPANDER_INDEX_CHANNEL_1_BLUE_LED,
     .polarity = LED_POLARITY_ACTIVE_LOW,
     .gpioType = GPIO_TYPE_IO_EXPANDER},
    {.gpioIndex = GPIO_EXPANDER_INDEX_CHANNEL_2_RED_LED,
     .polarity = LED_POLARITY_ACTIVE_LOW,
     .gpioType = GPIO_TYPE_IO_EXPANDER},
    {.gpioIndex = GPIO_EXPANDER_INDEX_CHANNEL_2_GREEN_LED,
     .polarity = LED_POLARITY_ACTIVE_LOW,
     .gpioType = GPIO_TYPE_IO_EXPANDER},
    {.gpioIndex = GPIO_EXPANDER_INDEX_CHANNEL_2_BLUE_LED,
     .polarity = LED_POLARITY_ACTIVE_LOW,
     .gpioType = GPIO_TYPE_IO_EXPANDER},
    {.gpioIndex = GPIO_EXPANDER_INDEX_CHANNEL_3_RED_LED,
     .polarity = LED_POLARITY_ACTIVE_LOW,
     .gpioType = GPIO_TYPE_IO_EXPANDER},
    {.gpioIndex = GPIO_EXPANDER_INDEX_CHANNEL_3_GREEN_LED,
     .polarity = LED_POLARITY_ACTIVE_LOW,
     .gpioType = GPIO_TYPE_IO_EXPANDER},
    {.gpioIndex = GPIO_EXPANDER_INDEX_CHANNEL_3_BLUE_LED,
     .polarity = LED_POLARITY_ACTIVE_LOW,
     .gpioType = GPIO_TYPE_IO_EXPANDER},
};

static const Gpio* ioExpanderGpios[NBR_OF_IO_EXPANDER_GPIO] = {NULL};

static bool initUsbService()
{
    bool res = stm32f4GpioHalInitRaw(&usbDM) && stm32f4GpioHalInitRaw(&usbDP);
    assert(res);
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


    usbService = res ? halUsbInit(&usbDef) : NULL;
    assert(usbService != NULL);
    return usbService != NULL;
}

bool gpioExpanderInit()
{
    const I2c* i2c = pcb0273GetI2c(PCB0273_I2C_INDEX_PCA9535_0);
    const uint8_t addr = 0x20;

    const IoExpanderDriverConf conf = {.addr = addr, .i2c = &i2c};

    const IoExpanderDriver* ioExpander = tca9535DriverInit(&conf);

    static GpioIoExpanderConf ioExpandersDriversConf[NBR_OF_IO_EXPANDER_GPIO] = {
        {.channel = 2, .direction = GPIO_DIRECTION_OUTPUT, .initState = GPIO_STATE_HIGH},
        {.channel = 1, .direction = GPIO_DIRECTION_OUTPUT, .initState = GPIO_STATE_HIGH},
        {.channel = 0, .direction = GPIO_DIRECTION_OUTPUT, .initState = GPIO_STATE_HIGH},
        {.channel = 6, .direction = GPIO_DIRECTION_OUTPUT, .initState = GPIO_STATE_HIGH},
        {.channel = 4, .direction = GPIO_DIRECTION_OUTPUT, .initState = GPIO_STATE_HIGH},
        {.channel = 3, .direction = GPIO_DIRECTION_OUTPUT, .initState = GPIO_STATE_HIGH},
        {.channel = 11, .direction = GPIO_DIRECTION_OUTPUT, .initState = GPIO_STATE_HIGH},
        {.channel = 10, .direction = GPIO_DIRECTION_OUTPUT, .initState = GPIO_STATE_HIGH},
        {.channel = 7, .direction = GPIO_DIRECTION_OUTPUT, .initState = GPIO_STATE_HIGH},
        {.channel = 14, .direction = GPIO_DIRECTION_OUTPUT, .initState = GPIO_STATE_HIGH},
        {.channel = 13, .direction = GPIO_DIRECTION_OUTPUT, .initState = GPIO_STATE_HIGH},
        {.channel = 12, .direction = GPIO_DIRECTION_OUTPUT, .initState = GPIO_STATE_HIGH},
    };

    for (uint8_t i = 0; i < DATA_ARRAY_LENGTH(ioExpandersDriversConf); i++)
    {
        ioExpanderGpios[i] = gpioIoExpanderInit(ioExpander, &ioExpandersDriversConf[i]);
    }

    return true;
}

bool pcb0273Init()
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
    for (size_t i = 0; res && i < DATA_ARRAY_LENGTH(gpioDefs); i++)
    {
        gpios[i] = stm32f4GpioHalInit(&gpioDefs[i]);
        res = res && gpios[i] != NULL;
        assert(res);
    }

    for (size_t i = 0; res && i < DATA_ARRAY_LENGTH(ledGpioDefs); i++)
    {
        ledGpios[i] = stm32f4GpioHalInit(&ledGpioDefs[i]);
        res = res && ledGpios[i] != NULL;
        assert(res);
    }

    for (size_t index = 0; res && index < DATA_ARRAY_LENGTH(spiDef) && res; index++)
    {
        spiDrivers[index] = stm32f4SpiHalInit(&spiDef[index]);
        res = spiDrivers[index] != NULL;
        assert(res);
    }

    for (size_t index = 0; res && index < DATA_ARRAY_LENGTH(i2cDriversDef); index++)
    {
        i2cDrivers[index] = stm32f4I2cHalInit(&i2cDriversDef[index]);
        res = i2cDrivers[index] != NULL;
        assert(res);
    }

    res = res && gpioExpanderInit();

    for (size_t index = 0; index < DATA_ARRAY_LENGTH(ledDrivers) && res == true; index++)
    {
        if (ledDrivers[index].gpioType == GPIO_TYPE_BOARD)
        {
            ledDrivers[index].led = ledInit(ledGpios[ledDrivers[index].gpioIndex], ledDrivers[index].polarity);
        }
        else if (ledDrivers[index].gpioType == GPIO_TYPE_IO_EXPANDER)
        {
            ledDrivers[index].led = ledInit(ioExpanderGpios[ledDrivers[index].gpioIndex], ledDrivers[index].polarity);
        }

        res = ledDrivers[index].led != NULL;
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


const Led* boardErrorLedGetLed()
{
    return ledDrivers[LED_INDEX_MCU_2_RED_LED].led;
}

const I2c* pcb0273GetI2c(Pcb0273I2cIndex index)
{
    if (index < DATA_ARRAY_LENGTH(i2cDrivers))
    {
        return i2cDrivers[index];
    }
    return NULL;
}

const Gpio* pcb0273GetGpio(Pcb0273GpioIndex index)
{
    if (index < DATA_ARRAY_LENGTH(gpios))
    {
        return gpios[index];
    }
    return NULL;
}

const Spi* pcb0273GetSpi(Pcb0273SpiIndex index)
{
    if (index < DATA_ARRAY_LENGTH(spiDrivers))
    {
        return spiDrivers[index];
    }
    return NULL;
}

const Usb* pcb0273GetUsb(void)
{
    if (usbService == NULL)
    {
        initUsbService();
    }
    return usbService;
}

const Led** pcb0273GetLed(Pcb0273LedIndex index)
{
    if (index < DATA_ARRAY_LENGTH(ledDrivers))
    {
        return &ledDrivers[index].led;
    }
    return NULL;
}
