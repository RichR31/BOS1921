/*
 * All rights reserved, (c) 2023, This software was developed and is the property of BOREAS TECHNOLOGIES INC.
 * Any use, reproduction and modification of this source code must be in compliance with BOREAS TECHNOLOGIES INC.
 */

#include "pcb0487.h"

#include <assert.h>
#include <peripheral/gpioStm32u5.h>
#include <peripheral/i2cStm32u5.h>
#include <peripheral/spiStm32u5.h>

#include "boreasHalMcu/drivers/gpio/gpio.h"
#include "boreasHalMcu/hal/boreasTime.h"
#include "boreasHalMcu/hal/halTime.h"
#include "boreasUtils/data.h"
#include "dk-common/boardList.h"
#include "service/monitoring/boardErrorLed.h"
#include "stLogger.h"
#include "stm32u5xx.h"
#include "stm32u5xx_hal_tsc.h"
#include "usb/usbService.h"
#include "usbStm32u5Def.h"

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

static bool touchSensingPeripheralInit(void)
{
    static TSC_HandleTypeDef htsc;

    /* USER CODE BEGIN TSC_Init 0 */

    /* USER CODE END TSC_Init 0 */

    /* USER CODE BEGIN TSC_Init 1 */

    /* USER CODE END TSC_Init 1 */

    /** Configure the TSC peripheral
     */
    htsc.Instance = TSC;
    htsc.Init.CTPulseHighLength = TSC_CTPH_4CYCLES;
    htsc.Init.CTPulseLowLength = TSC_CTPL_4CYCLES;
    htsc.Init.SpreadSpectrum = DISABLE;
    htsc.Init.SpreadSpectrumDeviation = 1;
    htsc.Init.SpreadSpectrumPrescaler = TSC_SS_PRESC_DIV1;
    htsc.Init.PulseGeneratorPrescaler = TSC_PG_PRESC_DIV8;
    htsc.Init.MaxCountValue = TSC_MCV_16383;
    htsc.Init.IODefaultMode = TSC_IODEF_OUT_PP_LOW;
    htsc.Init.SynchroPinPolarity = TSC_SYNC_POLARITY_FALLING;
    htsc.Init.AcquisitionMode = TSC_ACQ_MODE_NORMAL;
    htsc.Init.MaxCountInterrupt = DISABLE;
    htsc.Init.ChannelIOs = TSC_GROUP1_IO1 | TSC_GROUP2_IO1 | TSC_GROUP3_IO4 | TSC_GROUP4_IO4;
    htsc.Init.ShieldIOs = 0;
    htsc.Init.SamplingIOs = TSC_GROUP1_IO2 | TSC_GROUP2_IO3 | TSC_GROUP3_IO3 | TSC_GROUP4_IO3;
    return HAL_TSC_Init(&htsc) == HAL_OK;
}

static Stm32U5GpioHal gpioDriverDefs[PCB0487_GPIO_COUNT] = {
    {// FLASH_HOLD
     .ioPort = GPIOB,
     .ioDef =
         {
             .Pin = GPIO_PIN_10,
             .Mode = GPIO_MODE_OUTPUT_PP,
             .Pull = GPIO_NOPULL,
             .Speed = GPIO_SPEED_FREQ_VERY_HIGH,
         },
     .initState = GPIO_PIN_SET},
    {// VDDIO Control
     .ioPort = GPIOA,
     .ioDef = {.Pin = GPIO_PIN_2, .Mode = GPIO_MODE_OUTPUT_PP, .Pull = GPIO_NOPULL, .Speed = GPIO_SPEED_LOW},
     .initState = GPIO_PIN_RESET},
    {// VBUS Control
     .ioPort = GPIOA,
     .ioDef = {.Pin = GPIO_PIN_3, .Mode = GPIO_MODE_OUTPUT_PP, .Pull = GPIO_NOPULL, .Speed = GPIO_SPEED_LOW},
     .initState = GPIO_PIN_RESET},
    {// BOS1921A_GPIO
     .ioPort = GPIOE,
     .ioDef =
         {
             .Pin = GPIO_PIN_5,
             .Mode = GPIO_MODE_INPUT,
             .Pull = GPIO_NOPULL,
             .Speed = GPIO_SPEED_FREQ_LOW,
         },
     .initState = GPIO_PIN_RESET,
     .ioIsr = {.irqNumber = EXTI3_IRQn, .irqPriority = EXTI3_IRQN_PRIORITY, .irqSubPriority = 0}},
};

static const Gpio* gpios[DATA_ARRAY_LENGTH(gpioDriverDefs)];

const static Stm32U5SpiHal spiDriversDef[PCB0487_SPI_COUNT] = {
    // SPI_INDEX_FLASH
    {.instance = SPI1,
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
     .mosi =
         {// FLASH_SPI_MOSI
          .ioPort = GPIOE,
          .ioDef = {.Pin = GPIO_PIN_15,
                    .Mode = GPIO_MODE_AF_PP,
                    .Pull = GPIO_NOPULL,
                    .Speed = GPIO_SPEED_FREQ_VERY_HIGH,
                    .Alternate = GPIO_AF5_SPI1}},
     .miso =
         {// FLASH_SPI_MISO
          .ioPort = GPIOE,
          .ioDef = {.Pin = GPIO_PIN_14,
                    .Mode = GPIO_MODE_AF_PP,
                    .Pull = GPIO_NOPULL,
                    .Speed = GPIO_SPEED_FREQ_VERY_HIGH,
                    .Alternate = GPIO_AF5_SPI1}},
     .sclk =
         {// FLASH_SPI_SCLK
          .ioPort = GPIOE,
          .ioDef = {.Pin = GPIO_PIN_13,
                    .Mode = GPIO_MODE_AF_PP,
                    .Pull = GPIO_NOPULL,
                    .Speed = GPIO_SPEED_FREQ_VERY_HIGH,
                    .Alternate = GPIO_AF5_SPI1}},
     .cs =
         {// FLASH_SPI_CS
          .ioPort = GPIOE,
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

static Stm32U5I2cHal i2cDriversDef[PCB0487_I2C_COUNT] = {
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
              *  - SCLDEL = 11 ((11 + 1) * 20.83ns = 250ns)
              *  - SDADEL = 1 ((1 + 1) * 20.83ns = 41.6ns)
              *  - SCLH = 12 (13 * 20.83ns = 270ns)
              *  - SCLL = 27 ((27 + 1) * 20.83ns = 583ns)
              */
             .Timing = 0x00B10C1B,
             .OwnAddress1 = 0,
             .AddressingMode = I2C_ADDRESSINGMODE_7BIT,
             .DualAddressMode = I2C_DUALADDRESS_DISABLE,
             .OwnAddress2 = 0,
             .OwnAddress2Masks = 0,
             .GeneralCallMode = I2C_GENERALCALL_DISABLE,
             .NoStretchMode = I2C_NOSTRETCH_DISABLE,
         },
     .timeout = 10000,
     .scl = {.ioPort = GPIOC,
             .ioDef = {.Pin = GPIO_PIN_0,
                       .Mode = GPIO_MODE_AF_OD,
                       .Pull = GPIO_NOPULL,
                       .Speed = GPIO_SPEED_FREQ_VERY_HIGH,
                       .Alternate = GPIO_AF4_I2C3}},
     .sda = {.ioPort = GPIOC,
             .ioDef = {.Pin = GPIO_PIN_1,
                       .Mode = GPIO_MODE_AF_OD,
                       .Pull = GPIO_NOPULL,
                       .Speed = GPIO_SPEED_FREQ_VERY_HIGH,
                       .Alternate = GPIO_AF4_I2C3}}}};
static const I2c* i2cDrivers[DATA_ARRAY_LENGTH(i2cDriversDef)];

Stm32U5GpioHal usbDm = {
    // USB_DM
    .ioPort = GPIOA,
    .ioDef = {
        .Pin = GPIO_PIN_11,
        .Mode = GPIO_MODE_AF_PP,
        .Pull = GPIO_NOPULL,
        .Speed = GPIO_SPEED_FREQ_VERY_HIGH,
        .Alternate = GPIO_AF10_USB,
    }};
Stm32U5GpioHal usbDp = {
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

    bool res = stm32u5GpioHalInitRaw(&usbDm) && stm32u5GpioHalInitRaw(&usbDp);
    usbService = res ? halUsbInit(&usbDef) : NULL;

    assert(usbService != NULL);
    return usbService != NULL;
}


static const Stm32U5GpioHal ledGpioDef[NBR_OF_LED] = {{// D1_RED_LED
                                                       .ioPort = GPIOD,
                                                       .ioDef =
                                                           {
                                                               .Pin = GPIO_PIN_8,
                                                               .Mode = GPIO_MODE_OUTPUT_PP,
                                                               .Pull = GPIO_NOPULL,
                                                               .Speed = GPIO_SPEED_FREQ_LOW,
                                                           },
                                                       .initState = GPIO_PIN_SET},
                                                      {// D1_GREEN_LED
                                                       .ioPort = GPIOD,
                                                       .ioDef =
                                                           {
                                                               .Pin = GPIO_PIN_9,
                                                               .Mode = GPIO_MODE_OUTPUT_PP,
                                                               .Pull = GPIO_NOPULL,
                                                               .Speed = GPIO_SPEED_FREQ_LOW,
                                                           },
                                                       .initState = GPIO_PIN_SET},
                                                      {// D1_BLUE_LED
                                                       .ioPort = GPIOD,
                                                       .ioDef =
                                                           {
                                                               .Pin = GPIO_PIN_10,
                                                               .Mode = GPIO_MODE_OUTPUT_PP,
                                                               .Pull = GPIO_NOPULL,
                                                               .Speed = GPIO_SPEED_FREQ_LOW,
                                                           },
                                                       .initState = GPIO_PIN_SET},
                                                      {// D2_GREEN_LED
                                                       .ioPort = GPIOD,
                                                       .ioDef =
                                                           {
                                                               .Pin = GPIO_PIN_15,
                                                               .Mode = GPIO_MODE_OUTPUT_PP,
                                                               .Pull = GPIO_NOPULL,
                                                               .Speed = GPIO_SPEED_FREQ_LOW,
                                                           },
                                                       .initState = GPIO_PIN_SET},
                                                      {// D2_BLUE_LED
                                                       .ioPort = GPIOC,
                                                       .ioDef =
                                                           {
                                                               .Pin = GPIO_PIN_6,
                                                               .Mode = GPIO_MODE_OUTPUT_PP,
                                                               .Pull = GPIO_NOPULL,
                                                               .Speed = GPIO_SPEED_FREQ_LOW,
                                                           },
                                                       .initState = GPIO_PIN_SET},
                                                      {// D2_RED_LED
                                                       .ioPort = GPIOD,
                                                       .ioDef =
                                                           {
                                                               .Pin = GPIO_PIN_14,
                                                               .Mode = GPIO_MODE_OUTPUT_PP,
                                                               .Pull = GPIO_NOPULL,
                                                               .Speed = GPIO_SPEED_FREQ_LOW,
                                                           },
                                                       .initState = GPIO_PIN_SET},
                                                      {// BOS1921A_RED_LED
                                                       .ioPort = GPIOA,
                                                       .ioDef =
                                                           {
                                                               .Pin = GPIO_PIN_4,
                                                               .Mode = GPIO_MODE_OUTPUT_PP,
                                                               .Pull = GPIO_NOPULL,
                                                               .Speed = GPIO_SPEED_FREQ_LOW,
                                                           },
                                                       .initState = GPIO_PIN_SET},
                                                      {// BOS1921A_GREEN_LED
                                                       .ioPort = GPIOA,
                                                       .ioDef =
                                                           {
                                                               .Pin = GPIO_PIN_5,
                                                               .Mode = GPIO_MODE_OUTPUT_PP,
                                                               .Pull = GPIO_NOPULL,
                                                               .Speed = GPIO_SPEED_FREQ_LOW,
                                                           },
                                                       .initState = GPIO_PIN_SET},

                                                      {// BOS1921A_BLUE_LED
                                                       .ioPort = GPIOA,
                                                       .ioDef =
                                                           {
                                                               .Pin = GPIO_PIN_6,
                                                               .Mode = GPIO_MODE_OUTPUT_PP,
                                                               .Pull = GPIO_NOPULL,
                                                               .Speed = GPIO_SPEED_FREQ_LOW,
                                                           },
                                                       .initState = GPIO_PIN_SET}};
const Led* leds[NBR_OF_LED];
static bool initLeds()
{
    bool res = true;
    for (size_t i = 0; res && i < NBR_OF_LED; i++)
    {
        const Gpio* gpio = stm32u5GpioHalInit(&ledGpioDef[i]);
        leds[i] = ledInit(gpio, LED_POLARITY_ACTIVE_LOW);
        res = leds[i] != NULL && gpio != NULL;
        assert(res);
    }
    return res;
}

static const Button* userButton;
static bool initUserButton()
{
#define DEBOUNCING_DELAY_MS (15)
    Stm32U5GpioHal gpioDef = {
        // USER_BUTTON
        .ioPort = GPIOB,
        .ioDef =
            {
                .Pin = GPIO_PIN_14,
                .Mode = GPIO_MODE_INPUT,
                .Pull = GPIO_NOPULL,
                .Speed = GPIO_SPEED_FREQ_VERY_HIGH,
            },
        .ioIsr = {.irqNumber = EXTI6_IRQn, .irqPriority = EXTI6_IRQN_PRIORITY, .irqSubPriority = 0}};
    const Gpio* gpio = stm32u5GpioHalInit(&gpioDef);

    static ButtonConfig btnConfig = {.debouncingDelayMs = DEBOUNCING_DELAY_MS, .pressIsrType = GPIO_ISR_FALLING};
    userButton = buttonInit(gpio, &btnConfig);

    bool res = userButton != NULL && gpio != NULL;
    assert(res);
    return res;
}


bool pcb0487Init()
{
    loggerInitSt(LogLevel_Debug);

    HAL_PWREx_DisableUCPDDeadBattery();

    __HAL_RCC_PWR_CLK_ENABLE();

    HAL_Init();

    SystemClock_Config();

    bool res = halTimeInit();
    assert(res);

    res = res && initLeds();
    assert(res);

    res = res && initUserButton();

    res = res && touchSensingPeripheralInit();
    assert(res);

    for (size_t i = 0; res && i < DATA_ARRAY_LENGTH(gpioDriverDefs); i++)
    {
        gpios[i] = stm32u5GpioHalInit(&gpioDriverDefs[i]);
        res = res && gpios[i] != NULL;
        assert(res);
    }

    for (size_t i = 0; res && i < DATA_ARRAY_LENGTH(i2cDrivers); i++)
    {
        i2cDrivers[i] = stm32u5I2cHalInit(&i2cDriversDef[i]);
        res = res && i2cDrivers[i] != NULL;
        assert(res);
    }

    for (size_t index = 0; index < DATA_ARRAY_LENGTH(spiDrivers) && res; index++)
    {
        spiDrivers[index] = stm32u5SpiHalInit(&spiDriversDef[index]);
        res = spiDrivers[index] != NULL;
        assert(res);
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
    PeriphClkInit.PeriphClockSelection = RCC_PERIPHCLK_I2C1;
    PeriphClkInit.I2c1ClockSelection = RCC_I2C1CLKSOURCE_MSIK;
    if (HAL_RCCEx_PeriphCLKConfig(&PeriphClkInit) != HAL_OK)
    {
        assert("Peripheral I2c1 clock config error");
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
    return pcb0487GetLed(PCB0487_LED_D2_RED);
}

BoardSupportType boardGetType(void)
{
    return BOARD_PCB_0487_SLIDER_CAPTOUCH;
}

const Gpio* pcb0487GetGpio(Pcb0487GpioIndex index)
{
    if (index < DATA_ARRAY_LENGTH(gpios))
    {
        return gpios[index];
    }
    return NULL;
}

const I2c* pcb0487GetI2c(Pcb0487I2cIndex index)
{
    if (index < DATA_ARRAY_LENGTH(i2cDrivers))
    {
        return i2cDrivers[index];
    }
    return NULL;
}

const Usb* pcb0487GetUsb(void)
{
    if (usbService == NULL)
    {
        initUsbService();
    }
    return usbService;
}

const Button* pcb0487GetUserButton(void)
{
    return userButton;
}

const Led* pcb0487GetLed(Pcb0487LedIndex index)
{
    if (index < DATA_ARRAY_LENGTH(leds))
    {
        return leds[index];
    }
    return NULL;
}
