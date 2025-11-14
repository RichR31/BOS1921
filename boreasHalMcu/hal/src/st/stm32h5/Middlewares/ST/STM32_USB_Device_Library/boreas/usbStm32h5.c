/*
 * All rights reserved, (c) 2023, This software was developed and is the property of BOREAS TECHNOLOGIES INC.
 * Any use, reproduction and modification of this source code must be in compliance with BOREAS TECHNOLOGIES INC.
 */

/* USER CODE BEGIN Header */
/**
 ******************************************************************************
 * @file           : usbd_conf.c
 * @version        : v1.0_Cube
 * @brief          : This file implements the board support package for the USB device library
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

/* Includes ------------------------------------------------------------------*/

#include <assert.h>

#include "usbStm32h5Def.h"
#include "boreasHalMcu/drivers/usb/usb.h"
#include "usb/usbDeviceClass.h"
#include "boreasUtils/data.h"
#include "mcuPeripheralDef.h"
#include "stm32_assert.h"
#include "stm32h5xx_hal_cortex.h"
#include "stm32h5xx_hal_def.h"
#include "stm32h5xx_hal_pcd.h"
#include "stm32h5xx_hal_rcc.h"
#include "usbd_core.h"
#include "usbd_def.h"

typedef struct
{
    bool isInitiated;
    Stm32H5UsbHal* hal;

    Usb driver;
} Context;

extern const UsbDeviceClass audioDeviceClass;
extern const UsbDeviceClass commDeviceClass;
extern const UsbDeviceClass mscDeviceClass;
extern const UsbDeviceClass hidDeviceClass;

extern const UsbDeviceClass* delegateDeviceClasses[USB_MAX_NB_DEVICE_CLASS];

static const Usb usbDriverDef;

static bool isInitialized = false;
static Context contextArray[NBR_OF_USB];

#if NBR_OF_USB > 1
#error "Only one USB driver can be instanciated"
#endif

/*
 * Private Section
 */
static void initialized(void);
static void initiateDriver(Context* ctx);
static bool initPortClock(const Stm32H5UsbHal* const usbHal);

/*
 * Private Section
 */
static void initialized(void)
{
    memset(contextArray, 0, sizeof(contextArray));
    isInitialized = true;
}

/*******************************************************************************
                       LL Driver Callbacks (PCD -> USB Device Library)
*******************************************************************************/

/**
 * @brief  Retuns the USB status depending on the HAL status:
 * @param  hal_status: HAL status
 * @retval USB status
 */
USBD_StatusTypeDef USBD_Get_USB_Status(HAL_StatusTypeDef hal_status)
{
    USBD_StatusTypeDef usb_status = USBD_OK;

    switch (hal_status)
    {
        case HAL_OK:
            usb_status = USBD_OK;
            break;
        case HAL_ERROR:
            usb_status = USBD_FAIL;
            break;
        case HAL_BUSY:
            usb_status = USBD_BUSY;
            break;
        case HAL_TIMEOUT:
            usb_status = USBD_FAIL;
            break;
        default:
            usb_status = USBD_FAIL;
            break;
    }
    return usb_status;
}

/**
 * @brief This function handles USB FS global interrupt.
 */
void USB_DRD_FS_IRQHandler(void)
{
    /* USER CODE BEGIN USB_DRD_FS_IRQn 0 */

    /* USER CODE END USB_DRD_FS_IRQn 0 */
    HAL_PCD_IRQHandler(&contextArray->hal->pcdhandle);
    /* USER CODE BEGIN USB_DRD_FS_IRQn 1 */

    /* USER CODE END USB_DRD_FS_IRQn 1 */
}

/**
 * @brief  Starts the low level portion of the device driver.
 * @param  pdev: Device handle
 * @retval USBD status
 */
static USBD_StatusTypeDef USBD_LL_Start(USBD_HandleTypeDef* pdev)
{
    HAL_StatusTypeDef hal_status = HAL_OK;

    hal_status = HAL_PCD_Start(pdev->pData);

    return USBD_Get_USB_Status(hal_status);
}

/**
 * @brief  Stops the low level portion of the device driver.
 * @param  pdev: Device handle
 * @retval USBD status
 */
static USBD_StatusTypeDef USBD_LL_Stop(USBD_HandleTypeDef* pdev)
{
    HAL_StatusTypeDef hal_status = HAL_OK;

    hal_status = HAL_PCD_Stop(pdev->pData);

    return USBD_Get_USB_Status(hal_status);
}

USBD_StatusTypeDef USBD_LL_DeInit(USBD_HandleTypeDef* pdev)
{
    HAL_StatusTypeDef hal_status = HAL_OK;

    hal_status = HAL_PCD_DeInit(pdev->pData);

    return USBD_Get_USB_Status(hal_status);
}

static Context* getNewContext()
{
    Context* ctx = NULL;

    for (uint8_t index = 0; index < DATA_ARRAY_LENGTH(contextArray); index++)
    {
        if (contextArray[index].isInitiated == false)
        {
            contextArray[index].isInitiated = true;
            ctx = &contextArray[index];
            break;
        }
    }

    return ctx;
}

static void initiateDriver(Context* ctx)
{
    memcpy(&ctx->driver, &usbDriverDef, sizeof(usbDriverDef));
}

static bool initPortClock(const Stm32H5UsbHal* const usbHal)
{
    if (usbHal->pcdhandle.Instance == USB_DRD_FS)
    {

        RCC_PeriphCLKInitTypeDef PeriphClkInitStruct = {0};

        PeriphClkInitStruct.PeriphClockSelection = RCC_PERIPHCLK_USB;
        PeriphClkInitStruct.UsbClockSelection = RCC_USBCLKSOURCE_HSI48;

        if (HAL_RCCEx_PeriphCLKConfig(&PeriphClkInitStruct) != HAL_OK)
        {
            // Error_Handler();
        }

        /* Enable VDDUSB */
        HAL_PWREx_EnableVddUSB();
        HAL_PWREx_EnableUSBVoltageDetector();

        /* Peripheral clock enable */
        __HAL_RCC_USB_CLK_ENABLE();

        HAL_NVIC_SetPriority(USB_DRD_FS_IRQn, usbHal->preemptPriority, usbHal->subPriority);
        HAL_NVIC_EnableIRQ(USB_DRD_FS_IRQn);
    }
    else
    {
        return false;
    }
    return true;
}

static bool unInitPortClock(const Stm32H5UsbHal* const usbHal)
{
    if (usbHal->pcdhandle.Instance == USB_DRD_FS)
    {
        __HAL_RCC_USB_CLK_DISABLE();

        HAL_NVIC_DisableIRQ(USB_DRD_FS_IRQn);
    }
    else
    {
        return false;
    }

    return true;
}


#define CDC_DATA_IN_EP (0x81U) /* EP1 for data IN */
#define CDC_DATA_OUT_EP (0x01U) /* EP1 for data OUT */
#define CDC_CMD_IN_EP (0x82U) /* EP2 for CDC commands */


static bool initHal(Stm32H5UsbHal* usbHal)
{
    if (usbHal->usbHandle.id != DEVICE_FS)
    {
        return false;
    }

    /* Set Device initial State */
    usbHal->usbHandle.dev_state = USBD_STATE_DEFAULT;

    usbHal->pcdhandle.pData = &usbHal->usbHandle;
    usbHal->usbHandle.pData = &usbHal->pcdhandle;

    if (HAL_PCD_Init(&usbHal->pcdhandle) != HAL_OK)
    {
        return false;
    }

    /* Control Endpoints */
    HAL_PCDEx_PMAConfig(&usbHal->pcdhandle, 0x00, PCD_SNG_BUF, 0x20);
    HAL_PCDEx_PMAConfig(&usbHal->pcdhandle, 0x80, PCD_SNG_BUF, 0x60);
    /* CDC Endpoints */
    HAL_PCDEx_PMAConfig(&usbHal->pcdhandle, CDC_DATA_OUT_EP, PCD_SNG_BUF, 0xE0);
    HAL_PCDEx_PMAConfig(&usbHal->pcdhandle, CDC_DATA_IN_EP, PCD_SNG_BUF, 0x120);
    HAL_PCDEx_PMAConfig(&usbHal->pcdhandle, CDC_CMD_IN_EP, PCD_SNG_BUF, 0x140);

    return true;
}

static bool unInitHal(Stm32H5UsbHal* usbHal)
{
    HAL_NVIC_DisableIRQ(USB_DRD_FS_IRQn);

    HAL_PCD_DeInit(&usbHal->pcdhandle);

    return true;
}

/*
 * Public Section
 */

const Usb* halUsbInit(Stm32H5UsbHal* usbHal)
{
    assert(usbHal != NULL);

    if (usbHal == NULL || usbHal->usbHandle.pClass == NULL || usbHal->usbHandle.pDesc == NULL || usbHal->preemptPriority == 0)
    {
        assert(0);
        return NULL;
    }

    if (!isInitialized)
    {
        initialized();
    }


    if (!initPortClock(usbHal))
    {
        return NULL;
    }

    Context* ctx = getNewContext();

    assert(ctx != NULL);

    if (ctx == NULL)
    {
        return NULL;
    }

    bool res = initHal(usbHal);

    if (res)
    {
        ctx->hal = usbHal;
        ctx->isInitiated = true;
        initiateDriver(ctx);

        return &ctx->driver;
    }

    return NULL;
}

bool halUsbUnInit(const Usb* usb)
{
    if (usb == NULL)
    {
        return false;
    }

    Context* ctx = container_of(usb, Context, driver);

    unInitHal(ctx->hal);
    unInitPortClock(ctx->hal);

    memset(ctx, 0, sizeof(*ctx));

    return true;
}

void OTG_HS_IRQHandler(void)
{
    if (!contextArray[0].isInitiated)
    {
        return;
    }

    if (contextArray[0].hal->pcdhandle.Instance == USB_DRD_FS)
    {
        HAL_PCD_IRQHandler(&contextArray[0].hal->pcdhandle);
    }
}

static bool stm32UsbStart(const Usb* usb)
{
    if (usb == NULL)
    {
        return false;
    }

    Context* ctx = container_of(usb, Context, driver);


    uint16_t len = 0U;
    ctx->hal->usbHandle.pConfDesc = (void*)ctx->hal->usbHandle.pClass->GetConfigDescriptor(USBD_SPEED_FULL, &len);

    return USBD_LL_Start(&ctx->hal->usbHandle) == USBD_OK;
}

static bool stm32UsbStop(const Usb* usb)
{
    if (usb == NULL)
    {
        return false;
    }

    Context* ctx = container_of(usb, Context, driver);

    USBD_HandleTypeDef* usbHandle = &ctx->hal->usbHandle;

    /* Free Class Resources */
    if (usbHandle->pClass != NULL)
    {
        usbHandle->pClass->DeInit(usbHandle, (uint8_t)usbHandle->dev_config);
    }

    usbHandle->pConfDesc = NULL;

    USBD_StatusTypeDef ret;

    ret = USBD_LL_Stop(usbHandle);

    if (ret != USBD_OK)
    {
        return ret;
    }

    /* Initialize low level driver */
    ret = USBD_LL_DeInit(usbHandle);

    return ret;
}

static bool stm32UsbSetDeviceType(const Usb* usb, uint8_t type)
{
    uint8_t deviceClassCount = 0;
    (void)deviceClassCount;

    if ((type & ~USB_DEVICE_TYPE_MASK) != 0)
    {
        return false;
    }

    memset(delegateDeviceClasses, 0, sizeof(delegateDeviceClasses));


    /*
     * NOTE
     * The order of the descriptor is not random. It is based on the interface and
     * endpoint IDs used by each device class. Don't change the order for fun.
     */
    if (type & USB_DEVICE_TYPE_AUDIO)
    {
        delegateDeviceClasses[deviceClassCount++] = &audioDeviceClass;
    }

    if (type & USB_DEVICE_TYPE_CDC)
    {
        delegateDeviceClasses[deviceClassCount++] = &commDeviceClass;
    }

    if (type & USB_DEVICE_TYPE_MSC)
    {
        delegateDeviceClasses[deviceClassCount++] = &mscDeviceClass;
    }

    if (type & USB_DEVICE_TYPE_HID)
    {
        delegateDeviceClasses[deviceClassCount++] = &hidDeviceClass;
    }

    return true;
}

void HAL_PCD_SetupStageCallback(PCD_HandleTypeDef* hpcd)
{
    USBD_LL_SetupStage((USBD_HandleTypeDef*)hpcd->pData, (uint8_t*)hpcd->Setup);
}

void HAL_PCD_DataOutStageCallback(PCD_HandleTypeDef* hpcd, uint8_t epnum)
{
    USBD_LL_DataOutStage((USBD_HandleTypeDef*)hpcd->pData, epnum, hpcd->OUT_ep[epnum].xfer_buff);
}

void HAL_PCD_DataInStageCallback(PCD_HandleTypeDef* hpcd, uint8_t epnum)
{
    USBD_LL_DataInStage((USBD_HandleTypeDef*)hpcd->pData, epnum, hpcd->IN_ep[epnum].xfer_buff);
}

void HAL_PCD_SOFCallback(PCD_HandleTypeDef* hpcd)
{
    USBD_LL_SOF((USBD_HandleTypeDef*)hpcd->pData);
}

void HAL_PCD_ResetCallback(PCD_HandleTypeDef* hpcd)
{
    USBD_SpeedTypeDef speed = USBD_SPEED_FULL;

    if (hpcd->Init.speed != PCD_SPEED_FULL)
    {
        return;
    }
    /* Set Speed. */
    USBD_LL_SetSpeed((USBD_HandleTypeDef*)hpcd->pData, speed);

    /* Reset Device. */
    USBD_LL_Reset((USBD_HandleTypeDef*)hpcd->pData);
}

void HAL_PCD_SuspendCallback(PCD_HandleTypeDef* hpcd)
{
    /* Inform USB library that core enters in suspend Mode. */
    USBD_LL_Suspend((USBD_HandleTypeDef*)hpcd->pData);
    //__HAL_PCD_GATE_PHYCLOCK(hpcd);
    /* Enter in STOP mode. */
    /* USER CODE BEGIN 2 */
    if (hpcd->Init.low_power_enable)
    {
        /* Set SLEEPDEEP bit and SleepOnExit of Cortex System Control Register. */
        SCB->SCR |= (uint32_t)((uint32_t)(SCB_SCR_SLEEPDEEP_Msk | SCB_SCR_SLEEPONEXIT_Msk));
    }
    /* USER CODE END 2 */
}

void HAL_PCD_ResumeCallback(PCD_HandleTypeDef* hpcd)
{
    USBD_LL_Resume((USBD_HandleTypeDef*)hpcd->pData);
}

void HAL_PCD_ISOOUTIncompleteCallback(PCD_HandleTypeDef* hpcd, uint8_t epnum)
{
    USBD_LL_IsoOUTIncomplete((USBD_HandleTypeDef*)hpcd->pData, epnum);
}

void HAL_PCD_ISOINIncompleteCallback(PCD_HandleTypeDef* hpcd, uint8_t epnum)
{
    USBD_LL_IsoINIncomplete((USBD_HandleTypeDef*)hpcd->pData, epnum);
}

void HAL_PCD_ConnectCallback(PCD_HandleTypeDef* hpcd)
{
    USBD_LL_DevConnected((USBD_HandleTypeDef*)hpcd->pData);
}

void HAL_PCD_DisconnectCallback(PCD_HandleTypeDef* hpcd)
{
    USBD_LL_DevDisconnected((USBD_HandleTypeDef*)hpcd->pData);
}

USBD_StatusTypeDef USBD_LL_OpenEP(USBD_HandleTypeDef* pdev, uint8_t ep_addr, uint8_t ep_type, uint16_t ep_mps)
{
    HAL_StatusTypeDef hal_status = HAL_OK;
    USBD_StatusTypeDef usb_status = USBD_OK;

    hal_status = HAL_PCD_EP_Open(pdev->pData, ep_addr, ep_mps, ep_type);

    usb_status = USBD_Get_USB_Status(hal_status);

    return usb_status;
}

USBD_StatusTypeDef USBD_LL_CloseEP(USBD_HandleTypeDef* pdev, uint8_t ep_addr)
{
    HAL_StatusTypeDef hal_status = HAL_OK;
    USBD_StatusTypeDef usb_status = USBD_OK;

    hal_status = HAL_PCD_EP_Close(pdev->pData, ep_addr);

    usb_status = USBD_Get_USB_Status(hal_status);

    return usb_status;
}

USBD_StatusTypeDef USBD_LL_FlushEP(USBD_HandleTypeDef* pdev, uint8_t ep_addr)
{
    HAL_StatusTypeDef hal_status = HAL_OK;
    USBD_StatusTypeDef usb_status = USBD_OK;

    hal_status = HAL_PCD_EP_Flush(pdev->pData, ep_addr);

    usb_status = USBD_Get_USB_Status(hal_status);

    return usb_status;
}

USBD_StatusTypeDef USBD_LL_StallEP(USBD_HandleTypeDef* pdev, uint8_t ep_addr)
{
    HAL_StatusTypeDef hal_status = HAL_OK;
    USBD_StatusTypeDef usb_status = USBD_OK;

    hal_status = HAL_PCD_EP_SetStall(pdev->pData, ep_addr);

    usb_status = USBD_Get_USB_Status(hal_status);

    return usb_status;
}

USBD_StatusTypeDef USBD_LL_ClearStallEP(USBD_HandleTypeDef* pdev, uint8_t ep_addr)
{
    HAL_StatusTypeDef hal_status = HAL_OK;
    USBD_StatusTypeDef usb_status = USBD_OK;

    hal_status = HAL_PCD_EP_ClrStall(pdev->pData, ep_addr);

    usb_status = USBD_Get_USB_Status(hal_status);

    return usb_status;
}

uint8_t USBD_LL_IsStallEP(USBD_HandleTypeDef* pdev, uint8_t ep_addr)
{
    PCD_HandleTypeDef* hpcd = (PCD_HandleTypeDef*)pdev->pData;

    if ((ep_addr & 0x80) == 0x80)
    {
        return hpcd->IN_ep[ep_addr & 0x7F].is_stall;
    }
    else
    {
        return hpcd->OUT_ep[ep_addr & 0x7F].is_stall;
    }
}

USBD_StatusTypeDef USBD_LL_SetUSBAddress(USBD_HandleTypeDef* pdev, uint8_t dev_addr)
{
    HAL_StatusTypeDef hal_status = HAL_OK;
    USBD_StatusTypeDef usb_status = USBD_OK;

    hal_status = HAL_PCD_SetAddress(pdev->pData, dev_addr);

    usb_status = USBD_Get_USB_Status(hal_status);

    return usb_status;
}

USBD_StatusTypeDef USBD_LL_Transmit(USBD_HandleTypeDef* pdev, uint8_t ep_addr, uint8_t* pbuf, uint32_t size)
{
    HAL_StatusTypeDef hal_status = HAL_OK;
    USBD_StatusTypeDef usb_status = USBD_OK;

    hal_status = HAL_PCD_EP_Transmit(pdev->pData, ep_addr, pbuf, size);

    usb_status = USBD_Get_USB_Status(hal_status);

    return usb_status;
}

USBD_StatusTypeDef USBD_LL_PrepareReceive(USBD_HandleTypeDef* pdev, uint8_t ep_addr, uint8_t* pbuf, uint32_t size)
{
    HAL_StatusTypeDef hal_status = HAL_OK;
    USBD_StatusTypeDef usb_status = USBD_OK;

    hal_status = HAL_PCD_EP_Receive(pdev->pData, ep_addr, pbuf, size);

    usb_status = USBD_Get_USB_Status(hal_status);

    return usb_status;
}

uint32_t USBD_LL_GetRxDataSize(USBD_HandleTypeDef* pdev, uint8_t ep_addr)
{
    return HAL_PCD_EP_GetRxCount((PCD_HandleTypeDef*)pdev->pData, ep_addr);
}

void USBD_LL_Delay(uint32_t Delay)
{
    HAL_Delay(Delay);
}

static const Usb usbDriverDef = {stm32UsbStart, stm32UsbStop, stm32UsbSetDeviceType};
