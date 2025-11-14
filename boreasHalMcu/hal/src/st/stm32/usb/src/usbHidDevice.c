/**
 ******************************************************************************
 * @file    usbd_hid.c
 * @author  MCD Application Team
 * @brief   This file provides the HID core functions.
 *
 * @verbatim
 *
 *          ===================================================================
 *                                HID Class  Description
 *          ===================================================================
 *           This module manages the HID class V1.11 following the "Device Class Definition
 *           for Human Interface Devices (HID) Version 1.11 Jun 27, 2001".
 *           This driver implements the following aspects of the specification:
 *             - The Boot Interface Subclass
 *             - The Mouse protocol
 *             - Usage Page : Generic Desktop
 *             - Usage : Joystick
 *             - Collection : Application
 *
 * @note     In HS mode and when the DMA is used, all variables and data structures
 *           dealing with the DMA during the transaction process should be 32-bit aligned.
 *
 *
 *  @endverbatim
 *
 ******************************************************************************
 * @attention
 *
 * <h2><center>&copy; Copyright (c) 2015 STMicroelectronics.
 * All rights reserved.</center></h2>
 *
 * This software component is licensed by ST under Ultimate Liberty license
 * SLA0044, the "License"; You may not use this file except in compliance with
 * the License. You may obtain a copy of the License at:
 *                      www.st.com/SLA0044
 *
 ******************************************************************************
 */

/* BSPDependencies
- "stm32xxxxx_{eval}{discovery}{nucleo_144}.c"
- "stm32xxxxx_{eval}{discovery}_io.c"
EndBSPDependencies */

/* Includes ------------------------------------------------------------------*/
#include "boreasUtils/data.h"
#include "usb/usbDeviceClass.h"
#include "usbd_def.h"
#include "usbd_hid.h"
#include "usbd_utils.h"


/** @addtogroup STM32_USB_DEVICE_LIBRARY
 * @{
 */

/**
 * @}
 */

/** @defgroup USBD_HID_Private_Variables
 * @{
 */

#define HID_INTERFACE 0x00U

#define HID_IN_EP 0x83U
#define HID_KEYBOARD_IN_EP_SIZE 0x08U

#define USB_HID_CONFIG_DESC_SIZ 34U
#define USB_HID_DESC_SIZ 9U
#define HID_MOUSE_REPORT_DESC_SIZE 74U
#define HID_KEYBOARD_REPORT_DESC_SIZE 45U

#define HID_DESCRIPTOR_TYPE 0x21U
#define HID_REPORT_DESC 0x22U

static const uint8_t _interfaceIds[] = {HID_INTERFACE};
static const uint8_t _endpointIds[] = {HID_IN_EP};

static uint8_t hidDeviceClassInit(USBD_HandleTypeDef* pdev, uint8_t cfgidx);
static uint8_t hidDeviceClassDeInit(USBD_HandleTypeDef* pdev, uint8_t cfgidx);
static uint8_t hidDeviceClassSetup(USBD_HandleTypeDef* pdev, USBD_SetupReqTypedef* req);
static uint8_t hidDeviceClassDataIn(USBD_HandleTypeDef* pdev, uint8_t epnum);
static uint8_t hidDeviceClassDataOut(USBD_HandleTypeDef* pdev, uint8_t epnum);
static uint8_t hidDeviceClassEp0TxSent(struct _USBD_HandleTypeDef* pdev);
static uint8_t hidDeviceClassEp0RxReady(USBD_HandleTypeDef* pdev);
static uint8_t hidDeviceClassSof(struct _USBD_HandleTypeDef* pdev);
static uint8_t hidDeviceClassIsoInIncomplete(struct _USBD_HandleTypeDef* pdev, uint8_t epnum);
static uint8_t hidDeviceClassIsoOutIncomplete(struct _USBD_HandleTypeDef* pdev, uint8_t epnum);
static uint8_t* hidDeviceClassGetConfigDescriptor(USBD_SpeedTypeDef speed, uint16_t* length);
static uint8_t* hidDeviceClassGetDeviceQualifierDescriptor(uint16_t* length);
static uint8_t* hidDeviceClassUsrStrDescriptor(struct _USBD_HandleTypeDef* pdev, uint8_t index, uint16_t* length);
static uint8_t hidDeviceClassGetNbrInterfaces(void);
static uint8_t hidDeviceClassGetInterfaceIds(uint8_t arraySize, uint8_t* interfaceIds);
static uint8_t hidDeviceClassGetNbrEndpoint(void);
static uint8_t hidDeviceClassGetEndpointIds(uint8_t arraySize, uint8_t* endpointIds);


UsbDeviceClass hidDeviceClass = {
    hidDeviceClassInit,
    hidDeviceClassDeInit,
    hidDeviceClassSetup,
    hidDeviceClassDataIn,
    hidDeviceClassDataOut,
    hidDeviceClassEp0TxSent,
    hidDeviceClassEp0RxReady,
    hidDeviceClassSof,
    hidDeviceClassIsoInIncomplete,
    hidDeviceClassIsoOutIncomplete,
    hidDeviceClassGetConfigDescriptor,
    hidDeviceClassGetDeviceQualifierDescriptor,
    hidDeviceClassUsrStrDescriptor,
    hidDeviceClassGetNbrInterfaces,
    hidDeviceClassGetInterfaceIds,
    hidDeviceClassGetNbrEndpoint,
    hidDeviceClassGetEndpointIds,
};


/* USB HID device FS Configuration Descriptor */
static uint8_t USB_HID_DEVICE_DESC[USB_HID_CONFIG_DESC_SIZ] = {

    0x09, /* bLength: Configuration Descriptor size */
    USB_DESC_TYPE_CONFIGURATION, /* bDescriptorType: Configuration */
    USB_HID_CONFIG_DESC_SIZ, /* wTotalLength: Bytes returned */
    0x00, 0x01, /* bNumInterfaces: 1 interface */
    0x01, /* bConfigurationValue: Configuration value */
    0x00, /* iConfiguration: Index of string descriptor describing the configuration */
    0x80, /* bmAttributes: Bus Powered according to user configuration */
    0xFA,

    /************** Descriptor of Joystick Mouse interface ****************/
    /* 09 */
    0x09, /* bLength: Interface Descriptor size */
    USB_DESC_TYPE_INTERFACE, /* bDescriptorType: Interface descriptor type */
    HID_INTERFACE, /* bInterfaceNumber: Number of Interface */
    0x00, /* bAlternateSetting: Alternate setting */
    0x01, /* bNumEndpoints */
    0x03, /* bInterfaceClass: HID */
    0x01, /* bInterfaceSubClass : 1=BOOT, 0=no boot */
    0x01, /* nInterfaceProtocol : 0=none, 1=keyboard, 2=mouse */
    0x00, /* iInterface: Index of string descriptor */

    /******************** Descriptor of HID (Keyboard) ********************/
    /* 18 */
    0x09, /* bLength: HID Descriptor size */
    HID_DESCRIPTOR_TYPE, /* bDescriptorType: HID */
    0x11, /* bcdHID: HID Class Spec release number */
    0x01, 0x00, /* bCountryCode: Hardware target country */
    0x01, /* bNumDescriptors: Number of HID class descriptors to follow */
    0x22, /* bDescriptorType */
    HID_KEYBOARD_REPORT_DESC_SIZE, /* wItemLength: Total length of Report descriptor */
    0x00,

    /******************** Descriptor of endpoint (Keyboard) ********************/
    /* 27 */
    0x07, /* bLength: Endpoint Descriptor size */
    USB_DESC_TYPE_ENDPOINT, /* bDescriptorType:*/

    HID_IN_EP, /* bEndpointAddress: Endpoint Address (IN) */
    0x03, /* bmAttributes: Interrupt endpoint */
    HID_KEYBOARD_IN_EP_SIZE, /* wMaxPacketSize: 8 Byte max */
    0x00, HID_FS_BINTERVAL, /* bInterval: Polling Interval */
    /* 34 */
};

/* USB HID device Configuration Descriptor */
static uint8_t USBD_HID_Desc[USB_HID_DESC_SIZ] = {
    /* 18 */
    0x09, /* bLength: HID Descriptor size */
    HID_DESCRIPTOR_TYPE, /* bDescriptorType: HID */
    0x11, /* bcdHID: HID Class Spec release number */
    0x01,
    0x00, /* bCountryCode: Hardware target country */
    0x01, /* bNumDescriptors: Number of HID class descriptors to follow */
    0x22, /* bDescriptorType */
    HID_KEYBOARD_REPORT_DESC_SIZE, /* wItemLength: Total length of Report descriptor */
    0x00};


/*__ALIGN_BEGIN static uint8_t HID_MOUSE_ReportDesc[HID_MOUSE_REPORT_DESC_SIZE] __ALIGN_END =
    {
        0x05, 0x01,
        0x09, 0x02,
        0xA1, 0x01,
        0x09, 0x01,

        0xA1, 0x00,
        0x05, 0x09,
        0x19, 0x01,
        0x29, 0x03,

        0x15, 0x00,
        0x25, 0x01,
        0x95, 0x03,
        0x75, 0x01,

        0x81, 0x02,
        0x95, 0x01,
        0x75, 0x05,
        0x81, 0x01,

        0x05, 0x01,
        0x09, 0x30,
        0x09, 0x31,
        0x09, 0x38,

        0x15, 0x81,
        0x25, 0x7F,
        0x75, 0x08,
        0x95, 0x03,

        0x81, 0x06,
        0xC0, 0x09,
        0x3c, 0x05,
        0xff, 0x09,

        0x01, 0x15,
        0x00, 0x25,
        0x01, 0x75,
        0x01, 0x95,

        0x02, 0xb1,
        0x22, 0x75,
        0x06, 0x95,
        0x01, 0xb1,

        0x01, 0xc0
    };
*/
/*
static uint8_t HID_Keyboard_ReportDesc[HID_KEYBOARD_REPORT_DESC_SIZE] = {
    0x05, 0x01,                    // USAGE_PAGE (Generic Desktop)
    0x09, 0x06,                    // USAGE (Keyboard)
    0xa1, 0x01,                    // COLLECTION (Application)
    0x05, 0x07,                    //   USAGE_PAGE (Keyboard)
    0x19, 0xe0,                    //   USAGE_MINIMUM (Keyboard LeftControl)
    0x29, 0xe7,                    //   USAGE_MAXIMUM (Keyboard Right GUI)
    0x15, 0x00,                    //   LOGICAL_MINIMUM (0)
    0x25, 0x01,                    //   LOGICAL_MAXIMUM (1)
    0x75, 0x01,                    //   REPORT_SIZE (1)
    0x95, 0x08,                    //   REPORT_COUNT (8)
    0x81, 0x02,                    //   INPUT (Data,Var,Abs)
    0x95, 0x01,                    //   REPORT_COUNT (1)
    0x75, 0x08,                    //   REPORT_SIZE (8)
    0x81, 0x03,                    //   INPUT (Cnst,Var,Abs)
    0x95, 0x05,                    //   REPORT_COUNT (5)
    0x75, 0x01,                    //   REPORT_SIZE (1)
    0x05, 0x08,                    //   USAGE_PAGE (LEDs)
    0x19, 0x01,                    //   USAGE_MINIMUM (Num Lock)
    0x29, 0x05,                    //   USAGE_MAXIMUM (Kana)
    0x91, 0x02,                    //   OUTPUT (Data,Var,Abs)
    0x95, 0x01,                    //   REPORT_COUNT (1)
    0x75, 0x03,                    //   REPORT_SIZE (3)
    0x91, 0x03,                    //   OUTPUT (Cnst,Var,Abs)
    0x95, 0x06,                    //   REPORT_COUNT (6)
    0x75, 0x08,                    //   REPORT_SIZE (8)
    0x15, 0x00,                    //   LOGICAL_MINIMUM (0)
    0x25, 0x65,                    //   LOGICAL_MAXIMUM (101)
    0x05, 0x07,                    //   USAGE_PAGE (Keyboard)
    0x19, 0x00,                    //   USAGE_MINIMUM (Reserved (no event indicated))
    0x29, 0x65,                    //   USAGE_MAXIMUM (Keyboard Application)
    0x81, 0x00,                    //   INPUT (Data,Ary,Abs)
    0xc0                           // END_COLLECTION
};*/

static uint8_t HID_Keyboard_ReportDesc[HID_KEYBOARD_REPORT_DESC_SIZE] = {
    0x05, 0x01, // USAGE_PAGE (Generic Desktop)
    0x09, 0x06, // USAGE (Keyboard)
    0xa1, 0x01, // COLLECTION (Application)
    0x05, 0x07, // USAGE_PAGE (Keyboard)
    0x19, 0xe0, // USAGE_MINIMUM (Keyboard LeftControl)
    0x29, 0xe7, // USAGE_MAXIMUM (Keyboard Right GUI)
    0x15, 0x00, // LOGICAL_MINIMUM (0)
    0x25, 0x01, // LOGICAL_MAXIMUM (1)
    0x75, 0x01, // REPORT_SIZE (1)
    0x95, 0x08, // REPORT_COUNT (8)
    0x81, 0x02, // INPUT (Data,Var,Abs) //1 byte

    0x95, 0x01, // REPORT_COUNT (1)
    0x75, 0x08, // REPORT_SIZE (8)
    0x81, 0x03, // INPUT (Cnst,Var,Abs) //1 byte

    0x95, 0x06, // REPORT_COUNT (6)
    0x75, 0x08, // REPORT_SIZE (8)
    0x15, 0x00, // LOGICAL_MINIMUM (0)
    0x25, 0x65, // LOGICAL_MAXIMUM (101)
    0x05, 0x07, // USAGE_PAGE (Keyboard)
    0x19, 0x00, // USAGE_MINIMUM (Reserved (no event indicated))
    0x29, 0x65, // USAGE_MAXIMUM (Keyboard Application)
    0x81, 0x00, // INPUT (Data,Ary,Abs) //6 bytes
    0xc0 // END_COLLECTION
};

static USBD_HID_HandleTypeDef hhid;


/**
 * @}
 */

/** @defgroup USBD_HID_Private_Functions
 * @{
 */

/**
 * @brief  USBD_HID_Init
 *         Initialize the HID interface
 * @param  pdev: device instance
 * @param  cfgidx: Configuration index
 * @retval status
 */

static USBD_HandleTypeDef* handler;

static uint8_t hidDeviceClassInit(USBD_HandleTypeDef* pdev, uint8_t cfgidx)
{
    UNUSED(cfgidx);

    if (pdev->dev_speed == USBD_SPEED_HIGH)
    {
        pdev->ep_in[HID_IN_EP & 0xFU].bInterval = HID_HS_BINTERVAL;
    }
    else /* LOW and FULL-speed endpoints */
    {
        pdev->ep_in[HID_IN_EP & 0xFU].bInterval = HID_FS_BINTERVAL;
    }


    /* Open EP IN */
    (void)USBD_LL_OpenEP(pdev, HID_IN_EP, USBD_EP_TYPE_INTR, HID_KEYBOARD_IN_EP_SIZE);
    pdev->ep_in[HID_IN_EP & 0xFU].is_used = 1U;

    hhid.state = HID_IDLE;

    handler = pdev;

    return (uint8_t)USBD_OK;
}

/**
 * @brief  USBD_HID_DeInit
 *         DeInitialize the HID layer
 * @param  pdev: device instance
 * @param  cfgidx: Configuration index
 * @retval status
 */
static uint8_t hidDeviceClassDeInit(USBD_HandleTypeDef* pdev, uint8_t cfgidx)
{
    UNUSED(cfgidx);

    /* Close HID EPs */
    (void)USBD_LL_CloseEP(pdev, HID_IN_EP);
    pdev->ep_in[HID_IN_EP & 0xFU].is_used = 0U;
    pdev->ep_in[HID_IN_EP & 0xFU].bInterval = 0U;

    return (uint8_t)USBD_OK;
}

/**
 * @brief  USBD_HID_Setup
 *         Handle the HID specific requests
 * @param  pdev: instance
 * @param  req: usb requests
 * @retval status
 */
static uint8_t hidDeviceClassSetup(USBD_HandleTypeDef* pdev, USBD_SetupReqTypedef* req)
{

    USBD_StatusTypeDef ret = USBD_OK;
    uint16_t len;
    uint8_t* pbuf;
    uint16_t status_info = 0U;

    switch (req->bmRequest & USB_REQ_TYPE_MASK)
    {
        case USB_REQ_TYPE_CLASS:
            switch (req->bRequest)
            {
                case HID_REQ_SET_PROTOCOL:
                    hhid.Protocol = (uint8_t)(req->wValue);
                    break;

                case HID_REQ_GET_PROTOCOL:
                    (void)USBD_CtlSendData(pdev, (uint8_t*)&hhid.Protocol, 1U);
                    break;

                case HID_REQ_SET_IDLE:
                    hhid.IdleState = (uint8_t)(req->wValue >> 8);
                    break;

                case HID_REQ_GET_IDLE:
                    (void)USBD_CtlSendData(pdev, (uint8_t*)&hhid.IdleState, 1U);
                    break;

                default:
                    USBD_CtlError(pdev, req);
                    ret = USBD_FAIL;
                    break;
            }
            break;
        case USB_REQ_TYPE_STANDARD:
            switch (req->bRequest)
            {
                case USB_REQ_GET_STATUS:
                    if (pdev->dev_state == USBD_STATE_CONFIGURED)
                    {
                        (void)USBD_CtlSendData(pdev, (uint8_t*)&status_info, 2U);
                    }
                    else
                    {
                        USBD_CtlError(pdev, req);
                        ret = USBD_FAIL;
                    }
                    break;

                case USB_REQ_GET_DESCRIPTOR:
                    if ((req->wValue >> 8) == HID_REPORT_DESC)
                    {
                        len = MIN(HID_KEYBOARD_REPORT_DESC_SIZE, req->wLength);
                        pbuf = HID_Keyboard_ReportDesc;
                    }
                    else if ((req->wValue >> 8) == HID_DESCRIPTOR_TYPE)
                    {
                        pbuf = USBD_HID_Desc;
                        len = MIN(USB_HID_DESC_SIZ, req->wLength);
                    }
                    else
                    {
                        USBD_CtlError(pdev, req);
                        ret = USBD_FAIL;
                        break;
                    }
                    (void)USBD_CtlSendData(pdev, pbuf, len);
                    break;

                case USB_REQ_GET_INTERFACE:
                    if (pdev->dev_state == USBD_STATE_CONFIGURED)
                    {
                        (void)USBD_CtlSendData(pdev, (uint8_t*)&hhid.AltSetting, 1U);
                    }
                    else
                    {
                        USBD_CtlError(pdev, req);
                        ret = USBD_FAIL;
                    }
                    break;

                case USB_REQ_SET_INTERFACE:
                    if (pdev->dev_state == USBD_STATE_CONFIGURED)
                    {
                        hhid.AltSetting = (uint8_t)(req->wValue);
                    }
                    else
                    {
                        USBD_CtlError(pdev, req);
                        ret = USBD_FAIL;
                    }
                    break;

                case USB_REQ_CLEAR_FEATURE:
                    break;

                default:
                    USBD_CtlError(pdev, req);
                    ret = USBD_FAIL;
                    break;
            }
            break;

        default:
            USBD_CtlError(pdev, req);
            ret = USBD_FAIL;
            break;
    }

    return (uint8_t)ret;
}

/**
 * @brief  USBD_HID_GetPollingInterval
 *         return polling interval from endpoint descriptor
 * @param  pdev: device instance
 * @retval polling interval
 */
uint32_t USBD_HID_GetPollingInterval(USBD_HandleTypeDef* pdev)
{
    uint32_t polling_interval;

    /* HIGH-speed endpoints */
    if (pdev->dev_speed == USBD_SPEED_HIGH)
    {
        /* Sets the data transfer polling interval for high speed transfers.
         Values between 1..16 are allowed. Values correspond to interval
         of 2 ^ (bInterval-1). This option (8 ms, corresponds to HID_HS_BINTERVAL */
        polling_interval = (((1U << (HID_HS_BINTERVAL - 1U))) / 8U);
    }
    else /* LOW and FULL-speed endpoints */
    {
        /* Sets the data transfer polling interval for low and full
        speed transfers */
        polling_interval = HID_FS_BINTERVAL;
    }

    return ((uint32_t)(polling_interval));
};
;


/**
 * @brief  USBD_HID_GetCfgFSDesc
 *         return FS configuration descriptor
 * @param  speed : current device speed
 * @param  length : pointer data length
 * @retval pointer to descriptor buffer
 */
static uint8_t* hidDeviceClassGetConfigDescriptor(USBD_SpeedTypeDef speed, uint16_t* length)
{
    *length = (uint16_t)sizeof(USB_HID_DEVICE_DESC);

    return USB_HID_DEVICE_DESC;
}

/**
 * @brief  USBD_HID_DataIn
 *         handle data IN Stage
 * @param  pdev: device instance
 * @param  epnum: endpoint index
 * @retval status
 */
static uint8_t hidDeviceClassDataIn(USBD_HandleTypeDef* pdev, uint8_t epnum)
{
    UNUSED(epnum);
    /* Ensure that the FIFO is empty before a new transfer, this condition could
    be caused by  a new transfer before the end of the previous transfer */
    hhid.state = HID_IDLE;

    return (uint8_t)USBD_OK;
}

static uint8_t hidDeviceClassDataOut(USBD_HandleTypeDef* pdev, uint8_t epnum)
{
    UNUSED(pdev);
    UNUSED(epnum);

    return (uint8_t)USBD_OK;
}


static uint8_t hidDeviceClassEp0TxSent(struct _USBD_HandleTypeDef* pdev)
{
    UNUSED(pdev);

    return (uint8_t)USBD_OK;
}

static uint8_t hidDeviceClassEp0RxReady(USBD_HandleTypeDef* pdev)
{
    UNUSED(pdev);

    return (uint8_t)USBD_OK;
}

static uint8_t hidDeviceClassSof(struct _USBD_HandleTypeDef* pdev)
{
    UNUSED(pdev);

    return (uint8_t)USBD_OK;
}

static uint8_t hidDeviceClassIsoInIncomplete(struct _USBD_HandleTypeDef* pdev, uint8_t epnum)
{
    UNUSED(pdev);
    UNUSED(epnum);

    return (uint8_t)USBD_OK;
}

static uint8_t hidDeviceClassIsoOutIncomplete(struct _USBD_HandleTypeDef* pdev, uint8_t epnum)
{
    UNUSED(pdev);
    UNUSED(epnum);

    return (uint8_t)USBD_OK;
}

static uint8_t* hidDeviceClassGetDeviceQualifierDescriptor(uint16_t* length)
{
    *length = 0;
    return NULL;
}

static uint8_t* hidDeviceClassUsrStrDescriptor(struct _USBD_HandleTypeDef* pdev, uint8_t index, uint16_t* length)
{
    *length = 0;
    return NULL;
}

static uint8_t hidDeviceClassGetNbrInterfaces(void)
{
    return DATA_ARRAY_LENGTH(_interfaceIds);
}

static uint8_t hidDeviceClassGetInterfaceIds(uint8_t arraySize, uint8_t* interfaceIds)
{
    uint8_t nbrIds = MIN(arraySize, DATA_ARRAY_LENGTH(_interfaceIds));

    memcpy(interfaceIds, _interfaceIds, nbrIds);

    return nbrIds;
}

static uint8_t hidDeviceClassGetNbrEndpoint(void)
{
    return DATA_ARRAY_LENGTH(_endpointIds);
}

static uint8_t hidDeviceClassGetEndpointIds(uint8_t arraySize, uint8_t* endpointIds)
{
    uint8_t nbrIds = MIN(arraySize, DATA_ARRAY_LENGTH(_endpointIds));

    memcpy(endpointIds, _endpointIds, nbrIds);

    return nbrIds;
}


uint8_t usbHidDeviceSendReport(uint8_t* report, uint16_t len)
{
    if (handler == NULL)
    {
        return USBD_FAIL;
    }

    if (handler->dev_state == USBD_STATE_CONFIGURED)
    {
        if (hhid.state == HID_IDLE)
        {
            hhid.state = HID_BUSY;
            (void)USBD_LL_Transmit(handler, HID_IN_EP, report, len);
        }
    }

    return (uint8_t)USBD_OK;
}

/************************ (C) COPYRIGHT STMicroelectronics *****END OF FILE****/
