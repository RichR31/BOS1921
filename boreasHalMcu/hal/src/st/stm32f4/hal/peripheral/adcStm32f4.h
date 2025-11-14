/*
 * All rights reserved, (c) 2023, This software was developed and is the property of BOREAS TECHNOLOGIES INC.
 * Any use, reproduction and modification of this source code must be in compliance with BOREAS TECHNOLOGIES INC.
 */

#pragma once

#include "boreasHalMcu/drivers/adc/adc.h"
#include "boreasUtils/unitTest.h"
#include "stm32f4xx.h"

#define MAX_NBR_OF_ADC_CHANNELS (16)

typedef struct
{
    ADC_TypeDef* instance;
    ADC_InitTypeDef* configuration;
    TIM_TypeDef* timerInstance;
    uint16_t maxBinaryValue;
    int32_t maxVoltageValue;
    uint8_t channelNumber;
    uint8_t rank;
    uint8_t sampleTime;
} Stm32F4AdcHal;

const Adc* stm32f4AdcHalInit(const Stm32F4AdcHal* adcHal);

bool stm32f4AdcHalUnInit(const Adc* adc);

UNIT_TEST_FUNCTION(void stm32f4AdcHalCleanUp(void);)
