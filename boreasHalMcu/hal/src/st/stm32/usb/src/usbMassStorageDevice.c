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
#include "usbd_core.h"
#include "usbd_def.h"

#define MSC_DESCRIPTOR_SIZE (23)


#define MSC_INTERFACE 0x04U


#define MSC_EP_IN_ADDR 0x83U
#define MSC_EP_OUT_ADDR 0x03U


#define MSC_MAX_FS_PACKET 64U

#define BOT_GET_MAX_LUN 0xFE
#define BOT_RESET 0xFF
#define USB_MSC_CONFIG_DESC_SIZ 32

#include "boreasHalMcu/drivers/usb/usbMassStorageDevice.h"
#include "boreasUtils/data.h"
#include "usb/usbDeviceClass.h"
#include "usbd_msc.h"
#include "usbd_utils.h"


static uint8_t USB_MASS_STORAGE_DEVICE_DESC[] = {

    /* Configuration Descriptor */
    0x09, /* bLength: Configuration Descriptor size */
    USB_DESC_TYPE_CONFIGURATION, /* bDescriptorType: Configuration */
    USB_MSC_CONFIG_DESC_SIZ, /* wTotalLength:no of returned bytes */
    0x00, 0x01, /* bNumInterfaces*/
    0x01, /* bConfigurationValue: Configuration value */
    0x00, /* iConfiguration: Index of string descriptor describing the configuration */
    0x80, /* bmAttributes: bus powered */
    0xFA, /* MaxPower 500 mA */

    /********************  Mass Storage interface ********************/

    0x09, /* bLength: Interface Descriptor size */
    USB_DESC_TYPE_INTERFACE, /* bDescriptorType: */
    MSC_INTERFACE, /* bInterfaceNumber: Number of Interface */
    0x00, /* bAlternateSetting: Alternate setting */
    0x02, /* bNumEndpoints */
    0x08, /* bInterfaceClass: MSC Class */
    0x06, /* bInterfaceSubClass : SCSI transparent command set */
    0x50, /* nInterfaceProtocol */
    0x00, /* iInterface: */

    /********************  Mass Storage Endpoints ********************/
    0x07, /* Endpoint descriptor length = 7 */
    0x05, /* Endpoint descriptor type */
    MSC_EP_IN_ADDR, /* Endpoint address (IN, address 1) */
    0x02, /* Bulk endpoint type */
    LOBYTE(MSC_MAX_FS_PACKET), /* wMaxPacketSize: */
    HIBYTE(MSC_MAX_FS_PACKET), 0x00, /* Polling interval in milliseconds */

    0x07, /* Endpoint descriptor length = 7 */
    0x05, /* Endpoint descriptor type */
    MSC_EP_OUT_ADDR, /* Endpoint address (OUT, address 1) */
    0x02, /* Bulk endpoint type */
    LOBYTE(MSC_MAX_FS_PACKET), /* wMaxPacketSize: */
    HIBYTE(MSC_MAX_FS_PACKET), 0x00 /* Polling interval in milliseconds */
};

static uint8_t mscDeviceClassInit(USBD_HandleTypeDef* pdev, uint8_t cfgidx);
static uint8_t mscDeviceClassDeInit(USBD_HandleTypeDef* pdev, uint8_t cfgidx);
static uint8_t mscDeviceClassSetup(USBD_HandleTypeDef* pdev, USBD_SetupReqTypedef* req);
static uint8_t mscDeviceClassDataIn(USBD_HandleTypeDef* pdev, uint8_t epnum);
static uint8_t mscDeviceClassDataOut(USBD_HandleTypeDef* pdev, uint8_t epnum);
static uint8_t mscDeviceClassEp0TxSent(struct _USBD_HandleTypeDef* pdev);
static uint8_t mscDeviceClassEp0RxReady(USBD_HandleTypeDef* pdev);
static uint8_t mscDeviceClassSof(struct _USBD_HandleTypeDef* pdev);
static uint8_t mscDeviceClassIsoInIncomplete(struct _USBD_HandleTypeDef* pdev, uint8_t epnum);
static uint8_t mscDeviceClassIsoOutIncomplete(struct _USBD_HandleTypeDef* pdev, uint8_t epnum);
static uint8_t* mscDeviceClassGetConfigDescriptor(USBD_SpeedTypeDef speed, uint16_t* length);
static uint8_t* mscDeviceClassGetDeviceQualifierDescriptor(uint16_t* length);
static uint8_t* mscDeviceClassUsrStrDescriptor(struct _USBD_HandleTypeDef* pdev, uint8_t index, uint16_t* length);
static uint8_t mscDeviceClassGetNbrInterfaces(void);
static uint8_t mscDeviceClassGetInterfaceIds(uint8_t arraySize, uint8_t* interfaceIds);
static uint8_t mscDeviceClassGetNbrEndpoint(void);
static uint8_t mscDeviceClassGetEndpointIds(uint8_t arraySize, uint8_t* endpointIds);


static int8_t storageCallbackInit(uint8_t lun);
static int8_t storageCallbackGetCapacity(uint8_t lun, uint32_t* block_num, uint16_t* block_size);
static int8_t storageCallbackIsReady(uint8_t lun);
static int8_t storageCallbackIsWriteProtected(uint8_t lun);
static int8_t storageCallbackRead(uint8_t lun, uint8_t* buf, uint32_t blk_addr, uint16_t blk_len);
static int8_t storageCallbackWrite(uint8_t lun, uint8_t* buf, uint32_t blk_addr, uint16_t blk_len);
static int8_t storageCallbackGetMaxLun(void);


const UsbDeviceClass mscDeviceClass = {mscDeviceClassInit,
                                       mscDeviceClassDeInit,
                                       mscDeviceClassSetup,
                                       mscDeviceClassDataIn,
                                       mscDeviceClassDataOut,
                                       mscDeviceClassEp0TxSent,
                                       mscDeviceClassEp0RxReady,
                                       mscDeviceClassSof,
                                       mscDeviceClassIsoInIncomplete,
                                       mscDeviceClassIsoOutIncomplete,
                                       mscDeviceClassGetConfigDescriptor,
                                       mscDeviceClassGetDeviceQualifierDescriptor,
                                       mscDeviceClassUsrStrDescriptor,
                                       mscDeviceClassGetNbrInterfaces,
                                       mscDeviceClassGetInterfaceIds,
                                       mscDeviceClassGetNbrEndpoint,
                                       mscDeviceClassGetEndpointIds};


USBD_StorageTypeDef storageCallback = {
    storageCallbackInit, storageCallbackGetCapacity, storageCallbackIsReady,  storageCallbackIsWriteProtected,
    storageCallbackRead, storageCallbackWrite,       storageCallbackGetMaxLun};

USBD_MSC_BOT_HandleTypeDef hmsc = {0};

static const UsbStorageDef* storageClient = NULL;

static const uint8_t _interfaceIds[] = {MSC_INTERFACE};
static const uint8_t _endpointIds[] = {MSC_EP_IN_ADDR, MSC_EP_OUT_ADDR};


uint8_t mscDeviceClassSetup(USBD_HandleTypeDef* pdev, USBD_SetupReqTypedef* req)
{
    USBD_StatusTypeDef ret = USBD_OK;
    uint16_t status_info = 0U;

    switch (req->bmRequest & USB_REQ_TYPE_MASK)
    {
        /* Class request */
        case USB_REQ_TYPE_CLASS:
            switch (req->bRequest)
            {
                case BOT_GET_MAX_LUN:
                    if ((req->wValue == 0U) && (req->wLength == 1U) && ((req->bmRequest & 0x80U) == 0x80U))
                    {
                        hmsc.max_lun = (uint32_t)storageCallback.GetMaxLun();
                        (void)USBD_CtlSendData(pdev, (uint8_t*)&hmsc.max_lun, 1U);
                    }
                    else
                    {
                        USBD_CtlError(pdev, req);
                        ret = USBD_FAIL;
                    }
                    break;

                case BOT_RESET:
                    if ((req->wValue == 0U) && (req->wLength == 0U) && ((req->bmRequest & 0x80U) != 0x80U))
                    {
                        MSC_BOT_Reset(pdev);
                    }
                    else
                    {
                        USBD_CtlError(pdev, req);
                        ret = USBD_FAIL;
                    }
                    break;

                default:
                    USBD_CtlError(pdev, req);
                    ret = USBD_FAIL;
                    break;
            }
            break;
            /* Interface & Endpoint request */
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
                        (void)USBD_CtlSendData(pdev, (uint8_t*)&hmsc.interface, 1U);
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
                        hmsc.interface = (uint8_t)(req->wValue);
                    }
                    else
                    {
                        USBD_CtlError(pdev, req);
                        ret = USBD_FAIL;
                    }
                    break;

                case USB_REQ_CLEAR_FEATURE:
                    if (pdev->dev_state == USBD_STATE_CONFIGURED)
                    {
                        if (req->wValue == USB_FEATURE_EP_HALT)
                        {
                            /* Flush the FIFO */
                            (void)USBD_LL_FlushEP(pdev, (uint8_t)req->wIndex);

                            /* Handle BOT error */
                            MSC_BOT_CplClrFeature(pdev, (uint8_t)req->wIndex);
                        }
                    }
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


static uint8_t mscDeviceClassDataIn(USBD_HandleTypeDef* pdev, uint8_t epnum)
{
    MSC_BOT_DataIn(pdev, epnum);

    return (uint8_t)USBD_OK;
}

static uint8_t mscDeviceClassDataOut(USBD_HandleTypeDef* pdev, uint8_t epnum)
{
    MSC_BOT_DataOut(pdev, epnum);

    return (uint8_t)USBD_OK;
}


uint8_t mscDeviceClassInit(USBD_HandleTypeDef* pdev, uint8_t cfgidx)
{
    UNUSED(cfgidx);

    /* Open EP OUT */
    (void)USBD_LL_OpenEP(pdev, MSC_EP_OUT_ADDR, USBD_EP_TYPE_BULK, MSC_MAX_FS_PACKET);
    pdev->ep_out[MSC_EP_OUT_ADDR & 0xFU].is_used = 1U;

    /* Open EP IN */
    (void)USBD_LL_OpenEP(pdev, MSC_EP_IN_ADDR, USBD_EP_TYPE_BULK, MSC_MAX_FS_PACKET);
    pdev->ep_in[MSC_EP_IN_ADDR & 0xFU].is_used = 1U;

    /* Init the BOT  layer */
    MSC_BOT_Init(pdev);

    return (uint8_t)USBD_OK;
}

uint8_t mscDeviceClassDeInit(USBD_HandleTypeDef* pdev, uint8_t cfgidx)
{
    UNUSED(cfgidx);
    uint8_t ret = 0U;


    /* Close MSC EPs */
    (void)USBD_LL_CloseEP(pdev, MSC_EP_OUT_ADDR);
    pdev->ep_out[MSC_EP_OUT_ADDR & 0xFU].is_used = 0U;

    /* Close EP IN */
    (void)USBD_LL_CloseEP(pdev, MSC_EP_IN_ADDR);
    pdev->ep_in[MSC_EP_IN_ADDR & 0xFU].is_used = 0U;

    /* De-Init the BOT layer */
    MSC_BOT_DeInit(pdev);

    memset(&hmsc, 0, sizeof(hmsc));

    return ret;
}

static uint8_t mscDeviceClassEp0TxSent(struct _USBD_HandleTypeDef* pdev)
{
    UNUSED(pdev);

    return USBD_OK;
}

static uint8_t mscDeviceClassEp0RxReady(USBD_HandleTypeDef* pdev)
{
    UNUSED(pdev);

    return USBD_OK;
}

static uint8_t mscDeviceClassSof(struct _USBD_HandleTypeDef* pdev)
{
    UNUSED(pdev);

    return USBD_OK;
}

static uint8_t mscDeviceClassIsoInIncomplete(struct _USBD_HandleTypeDef* pdev, uint8_t epnum)
{
    UNUSED(pdev);
    UNUSED(epnum);

    return USBD_OK;
}

static uint8_t mscDeviceClassIsoOutIncomplete(struct _USBD_HandleTypeDef* pdev, uint8_t epnum)
{
    UNUSED(pdev);
    UNUSED(epnum);

    return USBD_OK;
}

static uint8_t* mscDeviceClassGetConfigDescriptor(USBD_SpeedTypeDef speed, uint16_t* length)
{
    *length = sizeof(USB_MASS_STORAGE_DEVICE_DESC);
    return USB_MASS_STORAGE_DEVICE_DESC;
}

static uint8_t* mscDeviceClassGetDeviceQualifierDescriptor(uint16_t* length)
{
    *length = 0;
    return NULL;
}

static uint8_t* mscDeviceClassUsrStrDescriptor(struct _USBD_HandleTypeDef* pdev, uint8_t index, uint16_t* length)
{
    *length = 0;
    return NULL;
}


static uint8_t mscDeviceClassGetNbrInterfaces(void)
{
    return DATA_ARRAY_LENGTH(_interfaceIds);
}

static uint8_t mscDeviceClassGetInterfaceIds(uint8_t arraySize, uint8_t* interfaceIds)
{
    uint8_t nbrIds = MIN(arraySize, DATA_ARRAY_LENGTH(_interfaceIds));

    memcpy(interfaceIds, _interfaceIds, nbrIds);

    return nbrIds;
}

static uint8_t mscDeviceClassGetNbrEndpoint(void)
{
    return DATA_ARRAY_LENGTH(_endpointIds);
}

static uint8_t mscDeviceClassGetEndpointIds(uint8_t arraySize, uint8_t* endpointIds)
{
    uint8_t nbrIds = MIN(arraySize, DATA_ARRAY_LENGTH(_endpointIds));

    memcpy(endpointIds, _endpointIds, nbrIds);

    return nbrIds;
}

const UsbDeviceClass* getUsbMscDevice(void)
{
    return &mscDeviceClass;
}

static int8_t storageCallbackInit(uint8_t lun)
{
    if (storageClient)
    {
        return storageClient->init(lun) ? USBD_OK : USBD_FAIL;
    }

    return USBD_FAIL;
}

static int8_t storageCallbackGetCapacity(uint8_t lun, uint32_t* block_num, uint16_t* block_size)
{
    if (storageClient)
    {
        return storageClient->getCapacity(lun, block_num, block_size) ? USBD_OK : USBD_FAIL;
    }

    return USBD_FAIL;
}

static int8_t storageCallbackIsReady(uint8_t lun)
{
    if (storageClient)
    {
        return storageClient->isReady(lun) ? USBD_OK : USBD_FAIL;
    }

    return USBD_FAIL;
}

static int8_t storageCallbackIsWriteProtected(uint8_t lun)
{
    if (storageClient)
    {
        return storageClient->isWriteProtected(lun) ? USBD_OK : USBD_FAIL;
    }

    return USBD_FAIL;
}

static int8_t storageCallbackRead(uint8_t lun, uint8_t* buf, uint32_t blk_addr, uint16_t blk_len)
{
    if (storageClient)
    {
        return storageClient->read(lun, buf, blk_addr, blk_len) ? USBD_OK : USBD_FAIL;
    }

    return USBD_FAIL;
}

static int8_t storageCallbackWrite(uint8_t lun, uint8_t* buf, uint32_t blk_addr, uint16_t blk_len)
{
    if (storageClient)
    {
        return storageClient->write(lun, buf, blk_addr, blk_len) ? USBD_OK : USBD_FAIL;
    }

    return USBD_FAIL;
}

static int8_t storageCallbackGetMaxLun(void)
{
    if (storageClient)
    {
        return storageClient->getMaxLun();
    }

    return 0;
}


bool usbMassStorageDeviceInit(const UsbStorageDef* def)
{
    storageClient = def;
    storageCallback.pInquiry = def->inquiry;

    return true;
}

bool usbMassStorageDeviceDeInit(void)
{
    storageClient = NULL;
    storageCallback.pInquiry = NULL;

    return true;
}
