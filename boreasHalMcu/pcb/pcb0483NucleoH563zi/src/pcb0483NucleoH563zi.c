/*
 * All rights reserved, (c) 2023, This software was developed and is the property of BOREAS TECHNOLOGIES INC.
 * Any use, reproduction and modification of this source code must be in compliance with BOREAS TECHNOLOGIES INC.
 */

#include "pcb0483NucleoH563zi.h"

#include <assert.h>
#include <boreasHalMcu/drivers/led/led.h>
#include <boreasHalMcu/hal/halTime.h>
#include <boreasHalMcu/utils.h>
#include <comm-stack-dk/communicationPort/communicationPort.h>
#include <gpioStm32h5.h>
#include <peripheral/i3cStm32h5.h>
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


static Stm32H5GpioHal gpioDriverDef[PCB0483_NUCLEOH563ZI_GPIO_COUNT] = {

    {// GPIO_INDEX_PA5_IO_BOS
     .ioPort = GPIOA,
     .ioDef =
         {
             .Pin = GPIO_PIN_5,
             .Mode = GPIO_MODE_INPUT,
             .Pull = GPIO_NOPULL,
             .Speed = GPIO_SPEED_FREQ_LOW,
         },
     .initState = GPIO_PIN_RESET,
     .ioIsr = {.irqNumber = EXTI5_IRQn, .irqPriority = 5, .irqSubPriority = 0}},

    {// GPIO_INDEX_PG9_IO_BOS
     .ioPort = GPIOG,
     .ioDef =
         {
             .Pin = GPIO_PIN_9,
             .Mode = GPIO_MODE_INPUT,
             .Pull = GPIO_NOPULL,
             .Speed = GPIO_SPEED_FREQ_LOW,
         },
     .initState = GPIO_PIN_RESET,
     .ioIsr = {.irqNumber = EXTI9_IRQn, .irqPriority = 5, .irqSubPriority = 0}},

    {// GPIO_INDEX_PB5_IO_SH_2_3V3
     .ioPort = GPIOB,
     .ioDef =
         {
             .Pin = GPIO_PIN_5,
             .Mode = GPIO_MODE_OUTPUT_PP,
             .Pull = GPIO_NOPULL,
             .Speed = GPIO_SPEED_FREQ_VERY_HIGH,
         },
     .initState = GPIO_PIN_RESET},

    {// GPIO_INDEX_PD14_IO_SH_1_3V3
     .ioPort = GPIOD,
     .ioDef =
         {
             .Pin = GPIO_PIN_14,
             .Mode = GPIO_MODE_OUTPUT_PP,
             .Pull = GPIO_NOPULL,
             .Speed = GPIO_SPEED_FREQ_VERY_HIGH,
         },
     .initState = GPIO_PIN_RESET},

    {// GPIO_INDEX_PD15_IO_FLK_UP_2_3V3
     .ioPort = GPIOD,
     .ioDef =
         {
             .Pin = GPIO_PIN_15,
             .Mode = GPIO_MODE_OUTPUT_PP,
             .Pull = GPIO_NOPULL,
             .Speed = GPIO_SPEED_FREQ_VERY_HIGH,
         },
     .initState = GPIO_PIN_RESET},

    {// GPIO_INDEX_PF3_IO_FLK_DN_2_3V3
     .ioPort = GPIOF,
     .ioDef =
         {
             .Pin = GPIO_PIN_3,
             .Mode = GPIO_MODE_OUTPUT_PP,
             .Pull = GPIO_NOPULL,
             .Speed = GPIO_SPEED_FREQ_VERY_HIGH,
         },
     .initState = GPIO_PIN_RESET},

    {// GPIO_INDEX_PG12_IO_SLK_UP_2_3V3
     .ioPort = GPIOG,
     .ioDef =
         {
             .Pin = GPIO_PIN_12,
             .Mode = GPIO_MODE_OUTPUT_PP,
             .Pull = GPIO_NOPULL,
             .Speed = GPIO_SPEED_FREQ_VERY_HIGH,
         },
     .initState = GPIO_PIN_RESET},

    {// GPIO_INDEX_PE9_IO_SLK_DN_2_3V3
     .ioPort = GPIOE,
     .ioDef =
         {
             .Pin = GPIO_PIN_9,
             .Mode = GPIO_MODE_OUTPUT_PP,
             .Pull = GPIO_NOPULL,
             .Speed = GPIO_SPEED_FREQ_VERY_HIGH,
         },
     .initState = GPIO_PIN_RESET},

    {// GPIO_INDEX_PE11_IO_FLK_DN_1_3V3
     .ioPort = GPIOE,
     .ioDef =
         {
             .Pin = GPIO_PIN_11,
             .Mode = GPIO_MODE_OUTPUT_PP,
             .Pull = GPIO_NOPULL,
             .Speed = GPIO_SPEED_FREQ_VERY_HIGH,
         },
     .initState = GPIO_PIN_RESET},

    {// GPIO_INDEX_PE14_IO_FLK_UP_1_3V3
     .ioPort = GPIOE,
     .ioDef =
         {
             .Pin = GPIO_PIN_14,
             .Mode = GPIO_MODE_OUTPUT_PP,
             .Pull = GPIO_NOPULL,
             .Speed = GPIO_SPEED_FREQ_VERY_HIGH,
         },
     .initState = GPIO_PIN_RESET},

    {// GPIO_INDEX_PE13_IO_SLK_DN_1_3V3
     .ioPort = GPIOE,
     .ioDef =
         {
             .Pin = GPIO_PIN_13,
             .Mode = GPIO_MODE_OUTPUT_PP,
             .Pull = GPIO_NOPULL,
             .Speed = GPIO_SPEED_FREQ_VERY_HIGH,
         },
     .initState = GPIO_PIN_RESET},

    {// GPIO_INDEX_PG14_IO_SLK_UP_1_3V3
     .ioPort = GPIOG,
     .ioDef =
         {
             .Pin = GPIO_PIN_14,
             .Mode = GPIO_MODE_OUTPUT_PP,
             .Pull = GPIO_NOPULL,
             .Speed = GPIO_SPEED_FREQ_VERY_HIGH,
         },
     .initState = GPIO_PIN_RESET},
};


static const Gpio* gpios[DATA_ARRAY_LENGTH(gpioDriverDef)];

// static I3cTargetDescriptor i3CTargetDescriptors[] =
// {
//     {
//         //BOS1921
//         .expectedBcrDcrPic = 0x250001408107a208,
//         .targetId = 0,
//         .dynamicAddr = 0x10,
//         .staticAddr = 0x44,
//     }
// };

static Stm32H5I3cHal i3cDriversDef[PCB0483_NUCLEOH563ZI_I3C_COUNT] = {{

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

    .scl = {.ioPort = GPIOB,
            .ioDef =
                {
                    .Pin = GPIO_PIN_9,
                    .Mode = GPIO_MODE_AF_PP,
                    .Pull = GPIO_PULLUP,
                    .Speed = GPIO_SPEED_FREQ_VERY_HIGH,
                    .Alternate = GPIO_AF3_I3C1,
                },
            .initState = GPIO_PIN_SET},
    .sda = {.ioPort = GPIOB,
            .ioDef =
                {
                    .Pin = GPIO_PIN_8,
                    .Mode = GPIO_MODE_AF_PP,
                    .Pull = GPIO_PULLUP,
                    .Speed = GPIO_SPEED_FREQ_VERY_HIGH,
                    .Alternate = GPIO_AF3_I3C1,
                },
            .initState = GPIO_PIN_SET},
    .timeout = 10000}};

const I3cController* i3cDrivers[DATA_ARRAY_LENGTH(i3cDriversDef)];


static const Stm32H5GpioHal usbDM = {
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

static const Stm32H5GpioHal usbDP = {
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

    static Stm32H5UsbHal usbDef = {.pcdhandle = {.Instance = USB_DRD_FS_NS,
                                                 .Init =
                                                     {
                                                         .dev_endpoints = 8,
                                                         .speed = USBD_FS_SPEED,
                                                         .phy_itface = PCD_PHY_EMBEDDED,
                                                         .Sof_enable = DISABLE,
                                                         .low_power_enable = DISABLE,
                                                         .lpm_enable = DISABLE,
                                                         .battery_charging_enable = DISABLE,
                                                         .vbus_sensing_enable = DISABLE,
                                                         .bulk_doublebuffer_enable = DISABLE,
                                                         .iso_singlebuffer_enable = DISABLE,
                                                     }},
                                   .usbHandle =
                                       {
                                           .id = DEVICE_FS,
                                           .pDesc = &usbStringDescriptor,
                                           .pClass = &usbDeviceClass,
                                       },
                                   .preemptPriority = 4,
                                   .subPriority = 0};


    bool res = stm32h5GpioHalInit(&usbDM) && stm32h5GpioHalInit(&usbDP);
    usbService = res ? halUsbInit(&usbDef) : NULL;
    assert(usbService != NULL);
    return usbService != NULL;
}

bool pcb0483NucleoH563ziInit()
{
    loggerInitSt(LogLevel_Debug);

    HAL_Init();

    SystemClock_Config();

    bool res = halTimeInit();

    for (size_t i = 0; res && i < DATA_ARRAY_LENGTH(gpioDriverDef); i++)
    {
        gpios[i] = stm32h5GpioHalInit(&gpioDriverDef[i]);
        res = gpios[i] != NULL;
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
    return NULL; // TODO add gpio for led on nucleo
}

const Gpio* pcb0483NucleoH563ziGetGpio(Pcb0483NucleoH563ziGpioIndex index)
{
    if (index < DATA_ARRAY_LENGTH(gpios))
    {
        return gpios[index];
    }
    return NULL;
}

const I3cController* pcb0483NucleoH563ziGetI3cController(Pcb0483NucleoH563ziI3cIndex index)
{
    if (index < DATA_ARRAY_LENGTH(i3cDrivers))
    {
        return i3cDrivers[index];
    }
    return NULL;
}

const Usb* pcb0483NucleoH563ziGetUsb(void)
{
    if (usbService == NULL)
    {
        initUsbService();
    }
    return usbService;
}
