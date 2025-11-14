/* USER CODE BEGIN Header */
/**
 ******************************************************************************
 * @file           : usbd_conf.h
 * @version        : v1.0_Cube
 * @brief          : Header for usbd_conf.c file.
 ******************************************************************************
 * @attention
 *
 * <h2><center>&copy; Copyright (c) 2020 STMicroelectronics.
 * All rights reserved.</center></h2>
 *
 * This software component is licensed by ST under Ultimate Liberty license
 * SLA0044, the "License"; You may not use this file except in compliance with
 * the License. You may obtain a copy of the License at:
 *                             www.st.com/SLA0044
 *
 ******************************************************************************
 */
/* USER CODE END Header */
/* Define to prevent recursive inclusion -------------------------------------*/
#ifndef __STM32F4_USBD_CONF__H__
#define __STM32F4_USBD_CONF__H__
#ifdef __cplusplus
extern "C" {
#endif

/* Includes ------------------------------------------------------------------*/
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "stm32f4xx.h"
#include "stm32f4xx_hal.h"

/* USER CODE BEGIN INCLUDE */

/* USER CODE END INCLUDE */

/** @addtogroup USBD_OTG_DRIVER
 * @brief Driver for Usb device.
 * @{
 */

/** @defgroup USBD_CONF USBD_CONF
 * @brief Configuration file for Usb otg low level driver.
 * @{
 */

/** @defgroup USBD_CONF_Exported_Variables USBD_CONF_Exported_Variables
 * @brief Public variables.
 * @{
 */

/**
 * @}
 */

/** @defgroup USBD_CONF_Exported_Defines USBD_CONF_Exported_Defines
 * @brief Defines for configuration of the Usb device.
 * @{
 */
#define USBD_SUPPORT_USER_STRING_DESC 1U

/*---------- -----------*/
#define USBD_MAX_NUM_INTERFACES 16U
/*---------- -----------*/
#define USBD_MAX_NUM_CONFIGURATION 1U
/*---------- -----------*/
#define USBD_MAX_STR_DESC_SIZ 512U
/*---------- -----------*/
#define USBD_DEBUG_LEVEL 0U
/*---------- -----------*/
#define USBD_LPM_ENABLED 0U
/*---------- -----------*/
#define USBD_SELF_POWERED 1U
/*---------- -----------*/
#define MSC_MEDIA_PACKET 4096U

/****************************************/
/* #define for FS and HS identification */
#define DEVICE_FS 0
#define DEVICE_HS 1

/* DEBUG macros */
#if (USBD_DEBUG_LEVEL > 0U)
#define USBD_UsrLog(...)                                                                                               \
    do                                                                                                                 \
    {                                                                                                                  \
        printf(__VA_ARGS__);                                                                                           \
        printf("\n");                                                                                                  \
    }                                                                                                                  \
    while (0)
#else
#define USBD_UsrLog(...)                                                                                               \
    do                                                                                                                 \
    {                                                                                                                  \
    }                                                                                                                  \
    while (0)
#endif

#if (USBD_DEBUG_LEVEL > 1U)

#define USBD_ErrLog(...)                                                                                               \
    do                                                                                                                 \
    {                                                                                                                  \
        printf("ERROR: ");                                                                                             \
        printf(__VA_ARGS__);                                                                                           \
        printf("\n");                                                                                                  \
    }                                                                                                                  \
    while (0)
#else
#define USBD_ErrLog(...)                                                                                               \
    do                                                                                                                 \
    {                                                                                                                  \
    }                                                                                                                  \
    while (0)
#endif

#if (USBD_DEBUG_LEVEL > 2U)
#define USBD_DbgLog(...)                                                                                               \
    do                                                                                                                 \
    {                                                                                                                  \
        printf("DEBUG : ");                                                                                            \
        printf(__VA_ARGS__);                                                                                           \
        printf("\n");                                                                                                  \
    }                                                                                                                  \
    while (0)
#else
#define USBD_DbgLog(...)                                                                                               \
    do                                                                                                                 \
    {                                                                                                                  \
    }                                                                                                                  \
    while (0)
#endif

#ifdef __cplusplus
}
#endif

#ifdef __cplusplus
}
#endif

#endif /* __STM32F4_USBD_CONF__H__ */

/************************ (C) COPYRIGHT STMicroelectronics *****END OF FILE****/
