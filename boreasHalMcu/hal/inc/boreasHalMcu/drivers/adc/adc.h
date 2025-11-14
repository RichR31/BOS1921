/*
 * All rights reserved, (c) 2023, This software was developed and is the property of BOREAS TECHNOLOGIES INC.
 * Any use, reproduction and modification of this source code must be in compliance with BOREAS TECHNOLOGIES INC.
 */

#ifndef ADC_H
#define ADC_H

#include <stdbool.h>
#include <stdint.h>

typedef struct __adc Adc;

typedef enum
{
    ADC_MODE_AUTOMATIC = 0,
    ADC_MODE_POLLING
} AdcMode;

typedef void (*AdcConversionCb)(int32_t uvValue, void* cbCtx);

/**
 * @brief Read the value on the ADC channel
 *
 * @param[in]   adc             The ADC Channel Context
 * @param[out]  uvValue  The value
 *
 * @return ARM_DRIVER_OK if the operation succeed and anything else if the operation fails
 */
typedef int32_t (*AdcRead)(const Adc* adc, int32_t* uvValue);

/**
 * @brief Set conversion mode for the ADC driver, the mode cannot differ between channels of the same ADC controller
 *
 * @param[in]  adc          The ADC Channel Context
 * @param[in]  mode         Operating mode, either AdcPolling or AdcAutomatic
 *
 * @return ARM_DRIVER_OK if the operation succeed and anything else if the operation fails
 */
typedef int32_t (*AdcSetMode)(const Adc* adc, AdcMode mode);

/**
 * @brief Set callback period for the ADC driver, the period cannot differ between channels of the same ADC controller.
 * The period should preferably be set before setting the ADC to Automatic mode.
 *
 * @param[in]  adc          The ADC Channel Context
 * @param[in]  periodUs     In automatic mode, period between sampling, in microseconds
 *
 * @return ARM_DRIVER_OK if the operation succeed and anything else if the operation fails
 */
typedef int32_t (*AdcSetCallbackPeriod)(const Adc* adc, uint32_t periodUs);

/**
 * @brief Register function callback to be invoked at the end of a conversion
 *
 * @param[in]  adc          The ADC Channel Context
 * @param[in]  cb           The function callback
 * @param[in]  periodUs     The context to be passed as parameter to the callback
 *
 * @return ARM_DRIVER_OK if the operation succeed and anything else if the operation fails
 */
typedef int32_t (*AdcRegisterCallback)(const Adc* adc, AdcConversionCb cb, void* cbCtx);

/**
 * @brief Unregister end of conversion function callback
 *
 * @param[in]  adc          The ADC Channel Context
 *
 * @return ARM_DRIVER_OK if the operation succeed and anything else if the operation fails
 */
typedef int32_t (*AdcUnregisterCallback)(const Adc* adc);

struct __adc
{
    AdcRead read;
    AdcSetMode setMode;
    AdcSetCallbackPeriod setPeriod;
    AdcRegisterCallback registerCallback;
    AdcUnregisterCallback unregisterCallback;
};
#endif
