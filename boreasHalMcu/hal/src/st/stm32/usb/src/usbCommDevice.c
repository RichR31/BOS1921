/******************************************************************************
 * @author  MCD Application Team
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
 *****************************************************************************/
/*
 * This file is based on ST Middleware USB Communication Device Class.
 *
 * Boreas has reused this code and has modified it for its needs, but the original license still apply.
 */
#include "usbd_def.h"

#define CDC_CMD_INTERFACE (0x02U) /* EP1 for data IN */
#define CDC_DATA_INTERFACE (0x03U) /* EP1 for data IN */

#define CDC_DATA_IN_EP (0x81U) /* EP1 for data IN */
#define CDC_DATA_OUT_EP (0x01U) /* EP1 for data OUT */
#define CDC_CMD_IN_EP (0x82U) /* EP2 for CDC commands */

#ifndef CDC_HS_BINTERVAL
#define CDC_HS_BINTERVAL (0x10U)
#endif /* CDC_HS_BINTERVAL */

#ifndef CDC_FS_BINTERVAL
#define CDC_FS_BINTERVAL (0x10U)
#endif /* CDC_FS_BINTERVAL */

/* CDC Endpoints parameters: you can fine tune these values depending on the needed baudrates and performance. */
#define CDC_DATA_FS_MAX_PACKET_SIZE (64U) /* Endpoint IN & OUT Packet size */
#define CDC_CMD_PACKET_SIZE (64U) /* Control Endpoint Packet size */

#define USB_CDC_CONFIG_DESC_SIZ (75U)

#define CDC_DATA_FS_IN_PACKET_SIZE (CDC_DATA_FS_MAX_PACKET_SIZE)
#define CDC_DATA_FS_OUT_PACKET_SIZE (CDC_DATA_FS_MAX_PACKET_SIZE)

#include "boreasHalMcu/drivers/usb/usbCommDevice.h"
#include "boreasHalMcu/hal/boreasTime.h"
#include "boreasUtils/data.h"
#include "usb/usbDeviceClass.h"
#include "usbd_cdc.h"
#include "usbd_utils.h"

static const uint8_t _interfaceIds[] = {CDC_CMD_INTERFACE, CDC_DATA_INTERFACE};
static const uint8_t _endpointIds[] = {CDC_DATA_IN_EP, CDC_DATA_OUT_EP, CDC_CMD_IN_EP};

static uint8_t* _rxBuf = NULL;
static uint8_t _rxBufSize = 0;
static bool isInitialized = false;


/********************  Communication interface ********************/


/* USB Standard Device Descriptor */

__ALIGN_BEGIN static uint8_t USB_COMMMUNICATION_DEVICE_DESC[USB_CDC_CONFIG_DESC_SIZ] __ALIGN_END = {


    /* Configuration Descriptor */
    0x09, /* bLength: Configuration Descriptor size */
    USB_DESC_TYPE_CONFIGURATION, /* bDescriptorType: Configuration */
    USB_CDC_CONFIG_DESC_SIZ, /* wTotalLength:no of returned bytes */
    0x00, 0x02, /* bNumInterfaces: 2 interface */
    0x01, /* bConfigurationValue: Configuration value */
    0x00, /* iConfiguration: Index of string descriptor describing the configuration */
    0x80, /* bmAttributes: self powered */
    0xFA, /* MaxPower 0 mA */


    0x08, // bLength: Interface Descriptor size
    USB_DESC_TYPE_INTERFACE_ASSOCIATION, // bDescriptorType: IAD
    CDC_CMD_INTERFACE, // bFirstInterface
    0x02, // bInterfaceCount
    0x02, // bFunctionClass: CDC
    0x02, // bFunctionSubClass
    0x01, // bFunctionProtocol
    0x00, // iFunction

    /* Interface Descriptor */
    0x09, /* bLength: Interface Descriptor size */
    USB_DESC_TYPE_INTERFACE, /* bDescriptorType: Interface */
    CDC_CMD_INTERFACE, /* bInterfaceNumber: Number of Interface */
    0x00, /* bAlternateSetting: Alternate setting */
    0x01, /* bNumEndpoints: One endpoints used */
    0x02, /* bInterfaceClass: Communication Interface Class */
    0x02, /* bInterfaceSubClass: Abstract Control Model */
    0x01, /* bInterfaceProtocol: Common AT commands */
    0x00, /* iInterface: */

    /* Header Functional Descriptor */
    0x05, /* bLength: Endpoint Descriptor size */
    0x24, /* bDescriptorType: CS_INTERFACE */
    0x00, /* bDescriptorSubtype: Header Func Desc */
    0x10, /* bcdCDC: spec release number */
    0x01,

    /* Call Management Functional Descriptor */
    0x05, /* bFunctionLength */
    0x24, /* bDescriptorType: CS_INTERFACE */
    0x01, /* bDescriptorSubtype: Call Management Func Desc */
    0x00, /* bmCapabilities: D0+D1 */
    CDC_DATA_INTERFACE, /* bDataInterface: 1 */

    /* ACM Functional Descriptor */
    0x04, /* bFunctionLength */
    0x24, /* bDescriptorType: CS_INTERFACE */
    0x02, /* bDescriptorSubtype: Abstract Control Management desc */
    0x02, /* bmCapabilities */

    /* Union Functional Descriptor */
    0x05, /* bFunctionLength */
    0x24, /* bDescriptorType: CS_INTERFACE */
    0x06, /* bDescriptorSubtype: Union func desc */
    CDC_CMD_INTERFACE, /* bMasterInterface: Communication class interface */
    CDC_DATA_INTERFACE, /* bSlaveInterface0: Data Class Interface */

    /* Endpoint 2 Descriptor */
    0x07, /* bLength: Endpoint Descriptor size */
    USB_DESC_TYPE_ENDPOINT, /* bDescriptorType: Endpoint */
    CDC_CMD_IN_EP, /* bEndpointAddress */
    0x03, /* bmAttributes: Interrupt */
    LOBYTE(CDC_CMD_PACKET_SIZE), /* wMaxPacketSize: */
    HIBYTE(CDC_CMD_PACKET_SIZE), CDC_FS_BINTERVAL, /* bInterval: */
    /*---------------------------------------------------------------------------*/

    /* Data class interface descriptor */
    0x09, /* bLength: Endpoint Descriptor size */
    USB_DESC_TYPE_INTERFACE, /* bDescriptorType: */
    CDC_DATA_INTERFACE, /* bInterfaceNumber: Number of Interface */
    0x00, /* bAlternateSetting: Alternate setting */
    0x02, /* bNumEndpoints: Two endpoints used */
    0x0A, /* bInterfaceClass: CDC */
    0x00, /* bInterfaceSubClass: */
    0x00, /* bInterfaceProtocol: */
    0x00, /* iInterface: */

    /* Endpoint OUT Descriptor */
    0x07, /* bLength: Endpoint Descriptor size */
    USB_DESC_TYPE_ENDPOINT, /* bDescriptorType: Endpoint */
    CDC_DATA_OUT_EP, /* bEndpointAddress */
    0x02, /* bmAttributes: Bulk */
    LOBYTE(CDC_DATA_FS_MAX_PACKET_SIZE), /* wMaxPacketSize: */
    HIBYTE(CDC_DATA_FS_MAX_PACKET_SIZE), 0x00, /* bInterval: ignore for Bulk transfer */

    /* Endpoint IN Descriptor */
    0x07, /* bLength: Endpoint Descriptor size */
    USB_DESC_TYPE_ENDPOINT, /* bDescriptorType: Endpoint */
    CDC_DATA_IN_EP, /* bEndpointAddress */
    0x02, /* bmAttributes: Bulk */
    LOBYTE(CDC_DATA_FS_MAX_PACKET_SIZE), /* wMaxPacketSize: */
    HIBYTE(CDC_DATA_FS_MAX_PACKET_SIZE), 0x00, /* bInterval: ignore for Bulk transfer */
};

/*---------------------------------------------------------------------------*/


static uint8_t commDeviceClassInit(USBD_HandleTypeDef* pdev, uint8_t cfgidx);
static uint8_t commDeviceClassDeInit(USBD_HandleTypeDef* pdev, uint8_t cfgidx);
static uint8_t commDeviceClassSetup(USBD_HandleTypeDef* pdev, USBD_SetupReqTypedef* req);
static uint8_t commDeviceClassDataIn(USBD_HandleTypeDef* pdev, uint8_t epnum);
static uint8_t commDeviceClassDataOut(USBD_HandleTypeDef* pdev, uint8_t epnum);
static uint8_t commDeviceClassEp0TxSent(struct _USBD_HandleTypeDef* pdev);
static uint8_t commDeviceClassEp0RxReady(USBD_HandleTypeDef* pdev);
static uint8_t commDeviceClassSof(struct _USBD_HandleTypeDef* pdev);
static uint8_t commDeviceClassIsoInIncomplete(struct _USBD_HandleTypeDef* pdev, uint8_t epnum);
static uint8_t commDeviceClassIsoOutIncomplete(struct _USBD_HandleTypeDef* pdev, uint8_t epnum);
static uint8_t* commDeviceClassGetConfigDescriptor(USBD_SpeedTypeDef speed, uint16_t* length);
static uint8_t* commDeviceClassGetDeviceQualifierDescriptor(uint16_t* length);
static uint8_t* commDeviceClassUsrStrDescriptor(struct _USBD_HandleTypeDef* pdev, uint8_t index, uint16_t* length);
static uint8_t commDeviceClassGetNbrInterfaces(void);
static uint8_t commDeviceClassGetInterfaceIds(uint8_t arraySize, uint8_t* interfaceIds);
static uint8_t commDeviceClassGetNbrEndpoint(void);
static uint8_t commDeviceClassGetEndpointIds(uint8_t arraySize, uint8_t* endpointIds);

UsbDeviceClass commDeviceClass = {commDeviceClassInit,
                                  commDeviceClassDeInit,
                                  commDeviceClassSetup,
                                  commDeviceClassDataIn,
                                  commDeviceClassDataOut,
                                  commDeviceClassEp0TxSent,
                                  commDeviceClassEp0RxReady,
                                  commDeviceClassSof,
                                  commDeviceClassIsoInIncomplete,
                                  commDeviceClassIsoOutIncomplete,
                                  commDeviceClassGetConfigDescriptor,
                                  commDeviceClassGetDeviceQualifierDescriptor,
                                  commDeviceClassUsrStrDescriptor,
                                  commDeviceClassGetNbrInterfaces,
                                  commDeviceClassGetInterfaceIds,
                                  commDeviceClassGetNbrEndpoint,
                                  commDeviceClassGetEndpointIds};

static USBD_HandleTypeDef* handle = NULL;
static USBD_CDC_HandleTypeDef hcdc = {0};

static UsbCommPortListener* _listener = NULL;
static void* _cbArg;

static uint8_t commDeviceClassInit(USBD_HandleTypeDef* pdev, uint8_t cfgidx)
{
    UNUSED(cfgidx);

    /* Open EP IN */
    (void)USBD_LL_OpenEP(pdev, CDC_DATA_IN_EP, USBD_EP_TYPE_BULK, CDC_DATA_FS_IN_PACKET_SIZE);

    pdev->ep_in[CDC_DATA_IN_EP & 0xFU].is_used = 1U;

    /* Open EP OUT */
    (void)USBD_LL_OpenEP(pdev, CDC_DATA_OUT_EP, USBD_EP_TYPE_BULK, CDC_DATA_FS_OUT_PACKET_SIZE);

    pdev->ep_out[CDC_DATA_OUT_EP & 0xFU].is_used = 1U;

    /* Set bInterval for CMD Endpoint */
    pdev->ep_in[CDC_CMD_IN_EP & 0xFU].bInterval = CDC_FS_BINTERVAL;

    /* Open Command IN EP */
    (void)USBD_LL_OpenEP(pdev, CDC_CMD_IN_EP, USBD_EP_TYPE_INTR, CDC_CMD_PACKET_SIZE);

    pdev->ep_in[CDC_CMD_IN_EP & 0xFU].is_used = 1U;

    _listener->initCb(_cbArg);

    /* Init Xfer states */
    hcdc.TxState = 0U;
    hcdc.RxState = 0U;

    hcdc.RxBuffer = _rxBuf;
    hcdc.RxMaxLength = _rxBufSize;

    (void)USBD_LL_FlushEP(pdev, CDC_DATA_OUT_EP);
    (void)USBD_LL_FlushEP(pdev, CDC_DATA_IN_EP);
    (void)USBD_LL_FlushEP(pdev, CDC_CMD_IN_EP);

    /* Prepare Out endpoint to receive next packet */
    (void)USBD_LL_PrepareReceive(pdev, CDC_DATA_OUT_EP, hcdc.RxBuffer, CDC_DATA_FS_OUT_PACKET_SIZE);

    handle = pdev;

    return (uint8_t)USBD_OK;
}

static uint8_t commDeviceClassDeInit(USBD_HandleTypeDef* pdev, uint8_t cfgidx)
{
    UNUSED(cfgidx);

    if (!isInitialized)
    {
        return USBD_FAIL;
    }

    /* Close EP IN */
    (void)USBD_LL_CloseEP(pdev, CDC_DATA_IN_EP);
    pdev->ep_in[CDC_DATA_IN_EP & 0xFU].is_used = 0U;

    /* Close EP OUT */
    (void)USBD_LL_CloseEP(pdev, CDC_DATA_OUT_EP);
    pdev->ep_out[CDC_DATA_OUT_EP & 0xFU].is_used = 0U;

    /* Close Command IN EP */
    (void)USBD_LL_CloseEP(pdev, CDC_CMD_IN_EP);
    pdev->ep_in[CDC_CMD_IN_EP & 0xFU].is_used = 0U;
    pdev->ep_in[CDC_CMD_IN_EP & 0xFU].bInterval = 0U;

    /* DeInit  physical Interface components */
    _listener->deInitCb(_cbArg);

    memset(&hcdc, 0, sizeof(hcdc));

    handle = NULL;

    return USBD_OK;
}

static uint8_t commDeviceClassSetup(USBD_HandleTypeDef* pdev, USBD_SetupReqTypedef* req)
{
    uint8_t ifalt = 0U;
    uint16_t status_info = 0U;
    USBD_StatusTypeDef ret = USBD_OK;

    if (!isInitialized)
    {
        return USBD_FAIL;
    }

    switch (req->bmRequest & USB_REQ_TYPE_MASK)
    {
        case USB_REQ_TYPE_CLASS:
            if (req->wLength != 0U)
            {
                if ((req->bmRequest & 0x80U) != 0U)
                {

                    _listener->controlCb(_cbArg, req->bRequest, (uint8_t*)hcdc.data, req->wLength);

                    (void)USBD_CtlSendData(pdev, (uint8_t*)hcdc.data, req->wLength);
                }
                else
                {
                    hcdc.CmdOpCode = req->bRequest;
                    hcdc.CmdLength = (uint8_t)req->wLength;

                    (void)USBD_CtlPrepareRx(pdev, (uint8_t*)hcdc.data, req->wLength);
                }
            }
            else
            {
                _listener->controlCb(_cbArg, req->bRequest, (uint8_t*)req, 0U);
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

                case USB_REQ_GET_INTERFACE:
                    if (pdev->dev_state == USBD_STATE_CONFIGURED)
                    {
                        (void)USBD_CtlSendData(pdev, &ifalt, 1U);
                    }
                    else
                    {
                        USBD_CtlError(pdev, req);
                        ret = USBD_FAIL;
                    }
                    break;

                case USB_REQ_SET_INTERFACE:
                    if (pdev->dev_state != USBD_STATE_CONFIGURED)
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

static uint8_t commDeviceClassDataIn(USBD_HandleTypeDef* pdev, uint8_t epnum)
{
    PCD_HandleTypeDef* hpcd = pdev->pData;

    if (!isInitialized)
    {
        return (uint8_t)USBD_FAIL;
    }

    if ((pdev->ep_in[epnum].total_length > 0U) &&
        ((pdev->ep_in[epnum].total_length % hpcd->IN_ep[epnum].maxpacket) == 0U))
    {
        /* Update the packet total length */
        pdev->ep_in[epnum].total_length = 0U;

        /* Send ZLP */
        (void)USBD_LL_Transmit(pdev, epnum, NULL, 0U);
    }
    else
    {
        hcdc.TxState = 0U;
        _listener->transmitCompletedCb(_cbArg, hcdc.TxBuffer, &hcdc.TxLength, epnum);
    }

    return (uint8_t)USBD_OK;
}

static uint8_t commDeviceClassDataOut(USBD_HandleTypeDef* pdev, uint8_t epnum)
{
    if (!isInitialized)
    {
        return (uint8_t)USBD_FAIL;
    }

    /* Get the received data length */
    hcdc.RxLength = USBD_LL_GetRxDataSize(pdev, epnum);

    /* USB data will be immediately processed, this allow next USB traffic being
    NAKed till the end of the application Xfer */

    _listener->receiveCb(_cbArg, hcdc.RxBuffer, &hcdc.RxLength);

    (void)USBD_LL_PrepareReceive(pdev, CDC_DATA_OUT_EP, hcdc.RxBuffer, CDC_DATA_FS_OUT_PACKET_SIZE);

    return (uint8_t)USBD_OK;
}

static uint8_t commDeviceClassEp0TxSent(struct _USBD_HandleTypeDef* pdev)
{
    UNUSED(pdev);

    return USBD_OK;
}

static uint8_t commDeviceClassEp0RxReady(USBD_HandleTypeDef* pdev)
{
    if (_listener && (hcdc.CmdOpCode != 0xFFU))
    {
        _listener->controlCb(_cbArg, hcdc.CmdOpCode, (uint8_t*)hcdc.data, (uint16_t)hcdc.CmdLength);
        hcdc.CmdOpCode = 0xFFU;
    }

    return (uint8_t)USBD_OK;
}

static uint8_t commDeviceClassSof(struct _USBD_HandleTypeDef* pdev)
{
    UNUSED(pdev);

    return USBD_OK;
}

static uint8_t commDeviceClassIsoInIncomplete(struct _USBD_HandleTypeDef* pdev, uint8_t epnum)
{
    UNUSED(pdev);
    UNUSED(epnum);

    return USBD_OK;
}

static uint8_t commDeviceClassIsoOutIncomplete(struct _USBD_HandleTypeDef* pdev, uint8_t epnum)
{
    UNUSED(pdev);
    UNUSED(epnum);

    return USBD_OK;
}

static uint8_t* commDeviceClassGetConfigDescriptor(USBD_SpeedTypeDef speed, uint16_t* length)
{
    *length = sizeof(USB_COMMMUNICATION_DEVICE_DESC);
    return USB_COMMMUNICATION_DEVICE_DESC;
}

static uint8_t* commDeviceClassGetDeviceQualifierDescriptor(uint16_t* length)
{
    *length = 0;
    return NULL;
}

static uint8_t* commDeviceClassUsrStrDescriptor(struct _USBD_HandleTypeDef* pdev, uint8_t index, uint16_t* length)
{
    *length = 0;
    return NULL;
}

static uint8_t commDeviceClassGetNbrInterfaces(void)
{
    return DATA_ARRAY_LENGTH(_interfaceIds);
}

static uint8_t commDeviceClassGetInterfaceIds(uint8_t arraySize, uint8_t* interfaceIds)
{
    uint8_t nbrIds = MIN(arraySize, DATA_ARRAY_LENGTH(_interfaceIds));

    memcpy(interfaceIds, _interfaceIds, nbrIds);

    return nbrIds;
}

static uint8_t commDeviceClassGetNbrEndpoint(void)
{
    return DATA_ARRAY_LENGTH(_endpointIds);
}

static uint8_t commDeviceClassGetEndpointIds(uint8_t arraySize, uint8_t* endpointIds)
{
    uint8_t nbrIds = MIN(arraySize, DATA_ARRAY_LENGTH(_endpointIds));

    memcpy(endpointIds, _endpointIds, nbrIds);

    return nbrIds;
}


/*
 * Public Section
 */

bool usbCommDeviceInit(uint8_t* rxBuf, size_t rxBufSize, UsbCommPortListener* listener, void* cbArg)
{
    if (rxBuf == NULL || rxBufSize == 0 || listener == NULL)
    {
        return false;
    }

    _cbArg = cbArg;
    _listener = listener;

    _rxBuf = rxBuf;
    _rxBufSize = rxBufSize;

    isInitialized = true;

    return true;
}

bool usbCommDeviceDeInit(void)
{
    if (!isInitialized)
    {
        return false;
    }

    _listener = NULL;

    _rxBuf = NULL;
    _rxBufSize = 0;

    isInitialized = false;

    return true;
}

#define USB_MAX_WAIT_TIME_US (1000)

bool usbCommDeviceTransmit(const uint8_t* buffer, size_t size)
{
    USBD_StatusTypeDef ret = USBD_BUSY;

    uint64_t currentTime = timeGetUsCounter();
    while (hcdc.TxState == 1U && isInitialized && timeGetUsCounter() - currentTime < USB_MAX_WAIT_TIME_US)
    {
        /* Wait for previous transfer to complete */
        /* Timeout of 10ms */
    };

    if (hcdc.TxState == 0U)
    {

        hcdc.TxBuffer = (uint8_t*)buffer;
        hcdc.TxLength = size;

        /* Tx Transfer in progress */
        hcdc.TxState = 1U;

        /* Update the packet total length */
        handle->ep_in[CDC_DATA_IN_EP & 0xFU].total_length = hcdc.TxLength;

        /* Transmit next packet */
        (void)USBD_LL_Transmit(handle, CDC_DATA_IN_EP, hcdc.TxBuffer, hcdc.TxLength);

        ret = USBD_OK;
    }
    else
    {
        ret = USBD_BUSY;
    }

    return ret == USBD_OK;
}

const UsbDeviceClass* getUsbCommCommDevice(void)
{
    return &commDeviceClass;
}
