/*
 * All rights reserved, (c) 2025, This software was developed and is the property of BOREAS TECHNOLOGIES INC.
 * Any use, reproduction and modification of this source code must be in compliance with BOREAS TECHNOLOGIES INC.
 */

#include <assert.h>
#include <boreasHalMcu/drivers/button/button.h>
#include <boreasHalMcu/hal/boreasTime.h>
#include <bos-core/driver/bos1921Gpio.h>
#include <bos-core/driver/bos1921Force.h>
#include <bos-core/driver/bos1921Interrupt.h>
#include <bos-core/event/eventBus.h>

#include "application.h"
#include "heartBeatRoutine.h"
#include "pcb0305.h"
#include "slotCard.h"

#define DEBOUNCING_DELAY_MS (15)
#define POWER_OFF_DELAY_MS (2000)
#define POWER_ON_DELAY_MS (100)

const char* USBD_PRODUCT_STRING = "Boreas DevKit (BOS1921)";
static ApplicationContext appCtx;

static const Bos1921Handle* bos1921Handles[BOS1921_NBR_OF_INSTANCE] = {0};

static bool configureBosInt(const Bos1921Handle* handle)
{
    static const BosGpioConfig gpioConfig = {
        .direction = BOS_GPIO_DIRECTION_OUTPUT,
        .outputMode = BOS_GPIO_OUTPUT_MODE_PP,
        .outputSignal = {.type = BOS_GPO_SIGNAL_TYPE_SPECIFIC, .value = {.specific = BOS1921_GPO_FUNCTION_INTERRUPT}}};

    bool res = bos1921GpioConfigure(handle, &gpioConfig);
    res = res &&
          bos1921InterruptSetMaskBits(handle, BOS1921_INT_ENABLE_REG_IE_ERR_MASK | BOS1921_INT_ENABLE_REG_IE_MAXP_MASK |
                                                  BOS1921_INT_ENABLE_REG_IE_PLAY_MASK);
    res = res && bos1921ForceCalibrate(handle);
    return res;
}

static void bos1921HapticDriversInit(ApplicationContext* ctx)
{
    pcb0305GetGpio(PCB0305_GPIO_INDEX_VDDIO_CONTROL)
        ->set(pcb0305GetGpio(PCB0305_GPIO_INDEX_VDDIO_CONTROL), GPIO_STATE_HIGH);
    pcb0305GetGpio(PCB0305_GPIO_INDEX_VBUS_CONTROL)
        ->set(pcb0305GetGpio(PCB0305_GPIO_INDEX_VBUS_CONTROL), GPIO_STATE_HIGH);

    timeWaitMs(POWER_OFF_DELAY_MS);

    pcb0305GetGpio(PCB0305_GPIO_INDEX_VDDIO_CONTROL)
        ->set(pcb0305GetGpio(PCB0305_GPIO_INDEX_VDDIO_CONTROL), GPIO_STATE_LOW);
    pcb0305GetGpio(PCB0305_GPIO_INDEX_VBUS_CONTROL)
        ->set(pcb0305GetGpio(PCB0305_GPIO_INDEX_VBUS_CONTROL), GPIO_STATE_LOW);

    timeWaitMs(POWER_ON_DELAY_MS);

    bool res = ctx != NULL;

    for (size_t slotId = 0; slotId < BOS1921_NBR_OF_INSTANCE; slotId++)
    {
        bos1921Handles[slotId] = bos1921DriverI2cInit(pcb0305GetI2c(slotId), BOS1921_I2C_DEFAULT_ADDRESS,
                                                      pcb0305GetGpio(PCB0305_GPIO_INDEX_BOS1921A_GPIO + slotId));

        if (bos1921Handles[slotId] != NULL && slotCardAddHapticDrivers(bos1921Handles[slotId], slotId))
        {
            res = true;
            configureBosInt(bos1921Handles[slotId]);
        }
        else
        {
            res = false;
        }

        if (!res)
        {
            if (slotId == 0)
            {
                const RgbLed* icA = pcb0305GetRgbLed(PCB0305_RGB_LED_BOS1921_SLOT_A);
                if (icA != NULL)
                {
                    icA->turnOn(icA, RGB_LED_COLOR_YELLOW);
                }
            }
            else if (slotId == 1)
            {
                const RgbLed* icB = pcb0305GetRgbLed(PCB0305_RGB_LED_BOS1921_SLOT_B);
                if (icB != NULL)
                {
                    icB->turnOn(icB, RGB_LED_COLOR_YELLOW);
                }
            }
        }
    }
}

static bool usrButtonInit(Button** userBtn)
{
    static ButtonConfig usrButtonConfig = {.debouncingDelayMs = DEBOUNCING_DELAY_MS, .pressIsrType = GPIO_ISR_FALLING};

    bool res = true;
    *userBtn = buttonInit(pcb0305GetGpio(PCB0305_GPIO_INDEX_USER_BUTTON), &usrButtonConfig);
    res = *userBtn != NULL;

    assert(*userBtn != NULL);

    return res;
}

static bool bootstrapLedInit()
{
    appCtx.rgbLed[RGB_LED_BOS1921_SLOT_A] = pcb0305GetRgbLed(PCB0305_RGB_LED_BOS1921_SLOT_A);
    appCtx.rgbLed[RGB_LED_BOS1921_SLOT_B] = pcb0305GetRgbLed(PCB0305_RGB_LED_BOS1921_SLOT_B);

    return appCtx.rgbLed[RGB_LED_BOS1921_SLOT_A] != NULL && appCtx.rgbLed[RGB_LED_BOS1921_SLOT_B] != NULL;
}

bool applicationBootStrap()
{
    Button* userButton = NULL;

    bool res = true;
    res = res && usrButtonInit(&userButton);
    res = res && bootstrapLedInit();

    bos1921HapticDriversInit(&appCtx);
    res = res && eventBusInit();

    appCtx.userButton = userButton;
    memcpy(appCtx.bos1921Handle, bos1921Handles, sizeof(bos1921Handles));

    res = res && heartBeatRoutineInit(pcb0305GetRgbLed(PCB0305_RGB_LED_D1));
    res = res & applicationInit(&appCtx);

    if (!res)
    {
        const RgbLed* d1Led = pcb0305GetRgbLed(PCB0305_RGB_LED_D1);
        if (d1Led != NULL)
        {
            d1Led->turnOn(d1Led, RGB_LED_COLOR_RED);
        }
    }

    return res;
}
