/*
 * All rights reserved, (c) 2024, This software was developed and is the property of BOREAS TECHNOLOGIES INC.
 * Any use, reproduction and modification of this source code must be in compliance with BOREAS TECHNOLOGIES INC.
 */
#pragma once

#include <boreasHalMcu/drivers/led/rgbLed.h>
#include <stdbool.h>

bool heartBeatRoutineInit(const RgbLed* rgbRed);
void heartBeatRoutine();
