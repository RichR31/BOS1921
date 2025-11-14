/*
 * All rights reserved, (c) 2024, This software was developed and is the property of BOREAS TECHNOLOGIES INC.
 * Any use, reproduction and modification of this source code must be in compliance with BOREAS TECHNOLOGIES INC.
 */
#include "heartBeatRoutine.h"

#include <boreasHalMcu/hal/boreasTime.h>
#include <stddef.h>

#ifndef HEART_BEAT_PERIOD_MS
#define HEART_BEAT_PERIOD_MS 500
#endif

static TimeStamp lastToogle = 0;
const RgbLed* heartBeatLed = NULL;

bool heartBeatRoutineInit(const RgbLed* rgbRed)
{
    lastToogle = timeGet();
    heartBeatLed = rgbRed;
    if (heartBeatLed == NULL)
    {
        return false;
    }
    heartBeatLed->setColor(heartBeatLed, RGB_LED_COLOR_GREEN);
    return true;
}

void heartBeatRoutine()
{
    if (timeGet() - lastToogle > HEART_BEAT_PERIOD_MS)
    {
        lastToogle = timeGet();
        heartBeatLed->toggle(heartBeatLed);
    }
}
