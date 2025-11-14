/*
 * All rights reserved, (c) 2023, This software was developed and is the property of BOREAS TECHNOLOGIES INC.
 * Any use, reproduction and modification of this source code must be in compliance with BOREAS TECHNOLOGIES INC.
 */

#include "pcbNucleoH563zi.h"

#include <assert.h>
#include <boreasHalMcu/drivers/led/led.h>
#include <boreasHalMcu/drivers/usb/usb.h>
#include <boreasHalMcu/hal/halTime.h>
#include <boreasHalMcu/utils.h>
#include <comm-stack-dk/communicationPort/communicationPort.h>
#include <dk-common/boardList.h>
#include <gpioStm32h5.h>
#include <i2cStm32h5.h>
#include <i3cStm32h5.h>
#include <spiStm32h5.h>
#include <usbStm32h5Def.h>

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

static const Stm32H5GpioHal gpioDefs[PCB_NUCLEO_H563ZI_GPIO_COUNT] = {
    {// GPIO_INDEX_BT017_ISR
     .ioPort = GPIOB,
     .ioDef =
         {
             .Pin = GPIO_PIN_2,
             .Mode = GPIO_MODE_INPUT,
             .Pull = GPIO_PULLUP,
             .Speed = GPIO_SPEED_FREQ_LOW,
         },
     .initState = GPIO_PIN_RESET,
     .ioIsr = {.irqNumber = EXTI2_IRQn, .irqPriority = EXTI2_IRQN_PRIORITY, .irqSubPriority = 0}},
    {// GPIO_INDEX_BOS1921_ISR
     .ioPort = GPIOG,
     .ioDef =
         {
             .Pin = GPIO_PIN_3,
             .Mode = GPIO_MODE_INPUT,
             .Pull = GPIO_PULLUP,
             .Speed = GPIO_SPEED_FREQ_LOW,
         },
     .ioIsr = {.irqNumber = EXTI3_IRQn, .irqPriority = EXTI3_IRQN_PRIORITY, .irqSubPriority = 0}},
    {
        // GPIO_INDEX_GREEN_LED
        .ioPort = GPIOC,
        .ioDef =
            {
                .Pin = GPIO_PIN_7,
                .Mode = GPIO_MODE_OUTPUT_PP,
                .Pull = GPIO_NOPULL,
                .Speed = GPIO_SPEED_FREQ_LOW,
            },
        .initState = GPIO_PIN_RESET,
    },
    {
        // GPIO_INDEX_RED_LED
        .ioPort = GPIOG,
        .ioDef =
            {
                .Pin = GPIO_PIN_2,
                .Mode = GPIO_MODE_OUTPUT_PP,
                .Pull = GPIO_NOPULL,
                .Speed = GPIO_SPEED_FREQ_LOW,
            },
        .initState = GPIO_PIN_RESET,
    },

    {
        // GPIO_INDEX_BLUE_LED
        .ioPort = GPIOB,
        .ioDef =
            {
                .Pin = GPIO_PIN_7,
                .Mode = GPIO_MODE_OUTPUT_PP,
                .Pull = GPIO_NOPULL,
                .Speed = GPIO_SPEED_FREQ_LOW,
            },
        .initState = GPIO_PIN_RESET,
    },
    {// Button user
     .ioPort = GPIOC,
     .ioDef =
         {
             .Pin = GPIO_PIN_13,
             .Mode = GPIO_MODE_INPUT,
             .Pull = GPIO_PULLDOWN,
             .Speed = GPIO_SPEED_FREQ_LOW,
         },
     .initState = GPIO_PIN_RESET,
     .ioIsr = {.irqNumber = EXTI13_IRQn, .irqPriority = EXTI13_IRQN_PRIORITY, .irqSubPriority = 0}},
    {// Sense comparator
     .ioPort = GPIOF,
     .ioDef =
         {
             .Pin = GPIO_PIN_5,
             .Mode = GPIO_MODE_OUTPUT_PP,
             .Pull = GPIO_NOPULL,
             .Speed = GPIO_SPEED_FREQ_VERY_HIGH,
         },
     .initState = GPIO_PIN_RESET},
    {// ADC CONVST
     .ioPort = GPIOG,
     .ioDef =
         {
             .Pin = GPIO_PIN_12,
             .Mode = GPIO_MODE_OUTPUT_PP,
             .Pull = GPIO_NOPULL,
             .Speed = GPIO_SPEED_FREQ_VERY_HIGH,
         },
     .initState = GPIO_PIN_SET},
    {// ADC BUSY
     .ioPort = GPIOG,
     .ioDef =
         {
             .Pin = GPIO_PIN_14,
             .Mode = GPIO_MODE_INPUT,
             .Pull = GPIO_NOPULL,
             .Speed = GPIO_SPEED_FREQ_VERY_HIGH,
         },
     .ioIsr = {.irqNumber = EXTI14_IRQn, .irqPriority = EXTI14_IRQN_PRIORITY, .irqSubPriority = 0}},
    {
        // ADC SensingCtrl
        .ioPort = GPIOG,
        .ioDef =
            {
                .Pin = GPIO_PIN_0,
                .Mode = GPIO_MODE_OUTPUT_PP,
                .Pull = GPIO_NOPULL,
                .Speed = GPIO_SPEED_FREQ_VERY_HIGH,
            },
    },
    {
        // ADC SensingCtrl
        .ioPort = GPIOG,
        .ioDef =
            {
                .Pin = GPIO_PIN_1,
                .Mode = GPIO_MODE_OUTPUT_PP,
                .Pull = GPIO_NOPULL,
                .Speed = GPIO_SPEED_FREQ_VERY_HIGH,
            },
    },
    {// User LED LD3 (The user red LED (LD3) is connected to PG4)
     .ioPort = GPIOG,
     .ioDef =
         {
             .Pin = GPIO_PIN_4,
             .Mode = GPIO_MODE_OUTPUT_PP,
             .Pull = GPIO_NOPULL,
             .Speed = GPIO_SPEED_FREQ_LOW,
         },
     .initState = GPIO_PIN_RESET}};

static const Gpio* gpios[DATA_ARRAY_LENGTH(gpioDefs)];

static const Stm32H5SpiHal spiDrivers[PCB_NUCLEO_H563ZI_SPI_COUNT] = {
    // BOS1221 IC1
    {
        .instance = SPI1,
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
                .ioPort = GPIOB,
                .ioDef = {.Pin = GPIO_PIN_5,
                          .Mode = GPIO_MODE_AF_PP,
                          .Pull = GPIO_NOPULL,
                          .Speed = GPIO_SPEED_FREQ_VERY_HIGH,
                          .Alternate = GPIO_AF5_SPI1},
            },
        .miso =
            {
                .ioPort = GPIOG,
                .ioDef = {.Pin = GPIO_PIN_9,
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
        .cs =
            {
                .ioPort = GPIOA,
                .ioDef = {.Pin = GPIO_PIN_15,
                          .Mode = GPIO_MODE_AF_PP,
                          .Pull = GPIO_NOPULL,
                          .Speed = GPIO_SPEED_FREQ_VERY_HIGH,
                          .Alternate = GPIO_AF5_SPI1},
            },
        .isCsManaged = false,
    }};

static const Spi* spi[DATA_ARRAY_LENGTH(spiDrivers)];

static const Stm32H5I2cHal i2cDriversDef[PCB_NUCLEO_H563ZI_I2C_COUNT] = {
    // BOS1921A
    {.mode = I2C_MODE_FAST_MODE_PLUS,
     .type = HAL_I2C_MODE_MASTER,
     .instance.i2c = I2C2,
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
     .scl = {.ioPort = GPIOF,
             .ioDef =
                 {
                     .Pin = GPIO_PIN_1,
                     .Mode = GPIO_MODE_AF_OD,
                     .Pull = GPIO_PULLUP,
                     .Speed = GPIO_SPEED_FREQ_HIGH,
                     .Alternate = GPIO_AF4_I2C2,
                 },
             .initState = GPIO_PIN_SET},
     .sda = {.ioPort = GPIOF,
             .ioDef =
                 {
                     .Pin = GPIO_PIN_0,
                     .Mode = GPIO_MODE_AF_OD,
                     .Pull = GPIO_PULLUP,
                     .Speed = GPIO_SPEED_FREQ_HIGH,
                     .Alternate = GPIO_AF4_I2C2,
                 },
             .initState = GPIO_PIN_SET}}};

static const I2c* i2cDrivers[DATA_ARRAY_LENGTH(i2cDriversDef)];

static const Stm32H5GpioHal usb_dm = {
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
static const Stm32H5GpioHal usb_dp = {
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
static const Stm32H5GpioHal usb_sof = {
    .ioPort = GPIOA,
    .ioDef =
        {
            .Pin = GPIO_PIN_8,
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

    bool res = stm32h5GpioHalInitRaw(&usb_dm);
    res = res && stm32h5GpioHalInitRaw(&usb_dp);
    res = res && stm32h5GpioHalInitRaw(&usb_sof);

    assert(res);

    static Stm32H5UsbHal usbDef = {.pcdhandle = {.Instance = USB_DRD_FS,
                                                 .Init = {.dev_endpoints = 8,
                                                          .ep0_mps = 64,
                                                          .speed = USBD_FS_SPEED,
                                                          .phy_itface = PCD_PHY_EMBEDDED,
                                                          .Sof_enable = ENABLE,
                                                          .low_power_enable = DISABLE,
                                                          .lpm_enable = DISABLE,
                                                          .battery_charging_enable = DISABLE,
                                                          .vbus_sensing_enable = DISABLE,
                                                          .bulk_doublebuffer_enable = DISABLE,
                                                          .iso_singlebuffer_enable = DISABLE}},
                                   .usbHandle =
                                       {
                                           .id = DEVICE_FS,
                                           .pDesc = &usbStringDescriptor,
                                           .pClass = &usbDeviceClass,
                                       },
                                   .preemptPriority = 4,
                                   .subPriority = 0};


    usbService = res ? halUsbInit(&usbDef) : NULL;
    assert(usbService != NULL);
    return usbService != NULL;
}


static Stm32H5I3cHal i3cDriversDef[PCB_NUCLEO_H563ZI_I3C_COUNT] = {{

    .handle = {.Instance = I3C1,
               .Mode = HAL_I3C_MODE_CONTROLLER,
               .Init = {.CtrlBusCharacteristic =
                            {
                                .SDAHoldTime = HAL_I3C_SDA_HOLD_TIME_1_5,
                                .WaitTime = HAL_I3C_OWN_ACTIVITY_STATE_0,

                                // I2C and I3C
                                .SCLPPLowDuration = 0x09,
                                .SCLI3CHighDuration = 0x09,
                                .SCLODLowDuration = 0x95,
                                .SCLI2CHighDuration = 0x63,
                                .BusFreeDuration = 0x77,
                                .BusIdleDuration = 0xf8

                                // I3C only
                                // .SCLPPLowDuration = 0x0b,
                                // .SCLI3CHighDuration = 0x07,
                                // .SCLODLowDuration = 0x59,
                                // .SCLI2CHighDuration = 0x0,
                                // .BusFreeDuration = 0x32,
                                // .BusIdleDuration = 0xf8
                            }}},
    .ctrlConfig =
        {
            .DynamicAddr = 0x00,
            .StallTime = 0x00,
            .HotJoinAllowed = DISABLE,
            .ACKStallState = DISABLE,
            .CCCStallState = DISABLE,
            .TxStallState = DISABLE,
            .RxStallState = DISABLE,
            .HighKeeperSDA = DISABLE,
        },
    .fifoConfig =
        {
            .RxFifoThreshold = HAL_I3C_RXFIFO_THRESHOLD_1_4,
            .TxFifoThreshold = HAL_I3C_TXFIFO_THRESHOLD_1_4,
            .ControlFifo = HAL_I3C_CONTROLFIFO_DISABLE,
            .StatusFifo = HAL_I3C_STATUSFIFO_DISABLE,
        },

    .scl =
        {
            .ioPort = GPIOB,
            .ioDef =
                {
                    .Pin = GPIO_PIN_9,
                    .Mode = GPIO_MODE_AF_PP,
                    .Pull = GPIO_PULLUP,
                    .Speed = GPIO_SPEED_FREQ_VERY_HIGH,
                    .Alternate = GPIO_AF3_I3C1,
                },
            // .initState = GPIO_PIN_SET
        },
    .sda =
        {
            .ioPort = GPIOB,
            .ioDef =
                {
                    .Pin = GPIO_PIN_8,
                    .Mode = GPIO_MODE_AF_PP,
                    .Pull = GPIO_PULLUP,
                    .Speed = GPIO_SPEED_FREQ_VERY_HIGH,
                    .Alternate = GPIO_AF3_I3C1,
                },
            // .initState = GPIO_PIN_SET
        },
    .timeout = 10000}

};
const I3cController* i3cDrivers[DATA_ARRAY_LENGTH(i3cDriversDef)];

bool pcbNucleoH563ziInit()
{
    loggerInitSt(LogLevel_Debug);

    HAL_Init();

    SystemClock_Config();

    bool res = halTimeInit();

    for (size_t i = 0; res && i < DATA_ARRAY_LENGTH(gpioDefs); i++)
    {
        gpios[i] = stm32h5GpioHalInit(&gpioDefs[i]);
        res = res && gpios[i] != NULL;
        assert(res);
    }

    for (size_t i = 0; res && i < DATA_ARRAY_LENGTH(i2cDriversDef); i++)
    {
        i2cDrivers[i] = stm32h5I2cHalInit(&i2cDriversDef[i]);
        res = res && i2cDrivers[i] != NULL;
        assert(res);
    }

    for (size_t index = 0; res && index < DATA_ARRAY_LENGTH(spiDrivers); index++)
    {
        spi[index] = stm32h5SpiHalInit(&spiDrivers[index]);
        res = spi[index] != NULL;
        assert(res);
    }

    for (size_t index = 0; res && index < DATA_ARRAY_LENGTH(i3cDriversDef); index++)
    {
        i3cDrivers[index] = stm32h5I3cHalControllerInit(&i3cDriversDef[index]);
        res = i3cDrivers[index] != NULL;
        assert(res);
    }

    //  uint8_t data[2] = {0};

    // Disable IC spike filter
    // const I2c* i2cMaster = halI3cGetLegacyI2c(i3cDrivers[0].controller);
    // i2cMaster->write(i2cMaster, 0x7e, data, 2);
    //
    // i3cDrivers[0].controller->setTargetDescriptor(i3cDrivers[0].controller, i3CTargetDescriptors, 1);
    // i3cDrivers[0].controller->discovery(i3cDrivers[0].controller);
    //
    //
    // I3cTarget* icI3cTarget = i3cDrivers[0].controller->getTarget(i3cDrivers[0].controller, 0);
    // icI3cTarget->read(icI3cTarget, data, 2);
    // icI3cTarget->read(icI3cTarget, data, 2);
    //
    // icI3cTarget->read(icI3cTarget, data, 2);

    // uint8_t data[2];
    // i2cMaster->read(i2cMaster, 0x44, data, 2);
    // i2cMaster->write(i2cMaster, 0x44, data, 2);
    //
    // i2cMaster->writeMem(i2cMaster, 0x44, 0x1234, 2, data, 2);
    // i2cMaster->readMem(i2cMaster, 0x44, 0x1234, 2, data, 2);

    return res;
}

static void SystemClock_Config(void)
{
    RCC_OscInitTypeDef RCC_OscInitStruct = {0};
    RCC_ClkInitTypeDef RCC_ClkInitStruct = {0};
    RCC_CRSInitTypeDef RCC_CRSInitStruct = {0};

    /** Configure the main internal regulator output voltage
     */
    __HAL_PWR_VOLTAGESCALING_CONFIG(PWR_REGULATOR_VOLTAGE_SCALE0);

    while (!__HAL_PWR_GET_FLAG(PWR_FLAG_VOSRDY))
    {
    }

    /** Initializes the RCC Oscillators according to the specified parameters
     * in the RCC_OscInitTypeDef structure.
     */
    RCC_OscInitStruct.OscillatorType = RCC_OSCILLATORTYPE_HSI48 | RCC_OSCILLATORTYPE_HSI;
    RCC_OscInitStruct.HSIState = RCC_HSI_ON;
    RCC_OscInitStruct.HSIDiv = RCC_HSI_DIV1;
    RCC_OscInitStruct.HSICalibrationValue = RCC_HSICALIBRATION_DEFAULT;
    RCC_OscInitStruct.HSI48State = RCC_HSI48_ON;
    RCC_OscInitStruct.PLL.PLLState = RCC_PLL_ON;
    RCC_OscInitStruct.PLL.PLLSource = RCC_PLL1_SOURCE_HSI;
    RCC_OscInitStruct.PLL.PLLM = 4;
    RCC_OscInitStruct.PLL.PLLN = 31;
    RCC_OscInitStruct.PLL.PLLP = 2;
    RCC_OscInitStruct.PLL.PLLQ = 2;
    RCC_OscInitStruct.PLL.PLLR = 2;
    RCC_OscInitStruct.PLL.PLLRGE = RCC_PLL1_VCIRANGE_3;
    RCC_OscInitStruct.PLL.PLLVCOSEL = RCC_PLL1_VCORANGE_WIDE;
    RCC_OscInitStruct.PLL.PLLFRACN = 2048;
    if (HAL_RCC_OscConfig(&RCC_OscInitStruct) != HAL_OK)
    {
        // Error_Handler();
    }

    /** Initializes the CPU, AHB and APB buses clocks
     */
    RCC_ClkInitStruct.ClockType =
        RCC_CLOCKTYPE_HCLK | RCC_CLOCKTYPE_SYSCLK | RCC_CLOCKTYPE_PCLK1 | RCC_CLOCKTYPE_PCLK2 | RCC_CLOCKTYPE_PCLK3;
    RCC_ClkInitStruct.SYSCLKSource = RCC_SYSCLKSOURCE_PLLCLK;
    RCC_ClkInitStruct.AHBCLKDivider = RCC_SYSCLK_DIV1;
    RCC_ClkInitStruct.APB1CLKDivider = RCC_HCLK_DIV1;
    RCC_ClkInitStruct.APB2CLKDivider = RCC_HCLK_DIV1;
    RCC_ClkInitStruct.APB3CLKDivider = RCC_HCLK_DIV1;

    if (HAL_RCC_ClockConfig(&RCC_ClkInitStruct, FLASH_LATENCY_5) != HAL_OK)
    {
        // Error_Handler();
    }

    /** Enable the CRS APB clock
     */
    __HAL_RCC_CRS_CLK_ENABLE();

    /** Configures CRS
     */
    RCC_CRSInitStruct.Prescaler = RCC_CRS_SYNC_DIV1;
    RCC_CRSInitStruct.Source = RCC_CRS_SYNC_SOURCE_USB;
    RCC_CRSInitStruct.Polarity = RCC_CRS_SYNC_POLARITY_RISING;
    RCC_CRSInitStruct.ReloadValue = __HAL_RCC_CRS_RELOADVALUE_CALCULATE(48000000, 1000);
    RCC_CRSInitStruct.ErrorLimitValue = 34;
    RCC_CRSInitStruct.HSI48CalibrationValue = 32;

    HAL_RCCEx_CRSConfig(&RCC_CRSInitStruct);

    /** Configure the programming delay
     */
    __HAL_FLASH_SET_PROGRAM_DELAY(FLASH_PROGRAMMING_DELAY_2);
    SystemCoreClockUpdate();
}

const Led* boardErrorLedGetLed()
{
    static const Led* boardErrorLed = NULL;
    if (boardErrorLed == NULL)
    {
        if (gpios[PCB_NUCLEO_H563ZI_GPIO_INDEX_PG4] == NULL)
        {
            gpios[PCB_NUCLEO_H563ZI_GPIO_INDEX_PG4] = stm32h5GpioHalInit(&gpioDefs[PCB_NUCLEO_H563ZI_GPIO_INDEX_PG4]);
        }
        boardErrorLed = ledInit(gpios[PCB_NUCLEO_H563ZI_GPIO_INDEX_PG4], LED_POLARITY_ACTIVE_HIGH);
    }
    return boardErrorLed;
}

const Spi* pcbNucleoH563ziGetSpi(PcbNucleoH563ziSpiIndex index)
{
    if (index < DATA_ARRAY_LENGTH(spi))
    {
        return spi[index];
    }
    return NULL;
}

const Gpio* pcbNucleoH563ziGetGpio(PcbNucleoH563ziGpioIndex index)
{
    if (index < DATA_ARRAY_LENGTH(gpios))
    {
        return gpios[index];
    }
    return NULL;
}

const I2c* pcbNucleoH563ziGetI2c(PcbNucleoH563ziI2cIndex index)
{
    if (index < DATA_ARRAY_LENGTH(i2cDrivers))
    {
        return i2cDrivers[index];
    }
    return NULL;
}

const I3cController* pcbNucleoH563ziGetI3cController(PcbNucleoH563ziI3cIndex index)
{
    if (index < DATA_ARRAY_LENGTH(i3cDrivers))
    {
        return i3cDrivers[index];
    }
    return NULL;
}

const Usb* pcbNucleoH563ziGetUsb(void)
{
    if (usbService == NULL)
    {
        initUsbService();
    }
    return usbService;
}
