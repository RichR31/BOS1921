/*
 * All rights reserved, (c) 2025, This software was developed and is the property of BOREAS TECHNOLOGIES INC.
 * Any use, reproduction and modification of this source code must be in compliance with BOREAS TECHNOLOGIES INC.
 */

#include <boreasHalMcu/drivers/button/button.h>
#include <boreasHalMcu/hal/boreasTime.h>
#include <bos-core/driver/bos1921Force.h>
#include <bos-core/driver/bos1921Gpio.h>
#include <bos-core/driver/bos1921Interrupt.h>
#include <bos-core/event/eventBus.h>
#include <pcbNucleoG071rb.h>

#include "../application.h"
#include "../slotCard.h"
#include "assert.h"


#define DEBOUNCING_DELAY_MS (15)
#define POWER_OFF_DELAY_MS (2000)
#define POWER_ON_DELAY_MS (100)

const char* USBD_PRODUCT_STRING = "Boreas DevKit (BOS1921)";
static ApplicationContext appCtx;

static const Bos1921Handle* bos1921Handles[1] = {0};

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
    timeWaitMs(POWER_ON_DELAY_MS);

    const uint8_t slotId = 0;

    bos1921Handles[slotId] = bos1921DriverI2cInit(pcbNucleoG071RBGetI2c(slotId), BOS1921_I2C_DEFAULT_ADDRESS,
                                                  pcbNucleoG071RBGetGpio(PCBNUCLEOG071RB_I2C_INDEX_BOS1921A + slotId));

    if (bos1921Handles[slotId] != NULL && slotCardAddHapticDrivers(bos1921Handles[slotId], slotId))
    {
        configureBosInt(bos1921Handles[slotId]);
    }
}

static bool usrButtonInit(Button** userBtn)
{
    static ButtonConfig usrButtonConfig = {.debouncingDelayMs = DEBOUNCING_DELAY_MS, .pressIsrType = GPIO_ISR_FALLING};

    bool res = true;
    *userBtn = buttonInit(pcbNucleoG071RBGetGpio(PCBNUCLEOG071RB_GPIO_INDEX_USER_BUTTON), &usrButtonConfig);
    res = *userBtn != NULL;

    assert(*userBtn != NULL);

    return res;
}

bool applicationBootStrap()
{
    Button* userButton = NULL;

    bool res = true;
    res = res && usrButtonInit(&userButton);

    bos1921HapticDriversInit(&appCtx);
    res = res && eventBusInit();

    appCtx.userButton = userButton;
    memcpy(appCtx.bos1921Handle, bos1921Handles, sizeof(bos1921Handles));

    res = res & applicationInit(&appCtx);

    return res;
}
