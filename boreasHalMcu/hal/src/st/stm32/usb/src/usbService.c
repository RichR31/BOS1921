/******************************************************************************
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
 ******************************************************************************/
/*
 * This file is based on ST Middleware USB Communication Device Class.
 *
 * Boreas has reused this code and has modified it for its needs, but the original license still apply.
 */
#include "usb/usbService.h"

#include <string.h>

#include "boreasUtils/data.h"
#include "usb/usbDeviceClass.h"
#include "usbUtils.h"
#include "usbd_core.h"
#include "usbd_def.h"
#include "usbd_utils.h"

#define USB_DESCRIPTOR_HEADER_SIZE (9)
#define USB_DESCRIPTOR_SIZE_INDEX (2)
#define USB_DESCRIPTOR_NB_INTERFACE_INDEX (4)

#define DEVICE_ID1 (UID_BASE)
#define DEVICE_ID2 (UID_BASE + 0x4)
#define DEVICE_ID3 (UID_BASE + 0x8)

#define USB_STRING_SERIAL_SIZE (0x1A)

#define USB_DESCRIPTOR_MAX_SIZE (1024)

#define USBD_VID 1155
#define USBD_LANGID_STRING 1033
#define USBD_MANUFACTURER_STRING "Boreas Technologies"
#define USBD_PID_FS 22336


extern const char* USBD_PRODUCT_STRING;
const char* USBD_INTERFACE_STRING_FS = "Boreas DevKit Interface";

#define USBD_HAPTIC_CONFIG_STRING_FS "Boreas Haptic Mode"
#define USBD_AUDIO_CONFIG_STRING_FS "Boreas Audio Mode"
#define USBD_STORAGE_CONFIG_STRING_FS "Boreas Storage Mode"
#define USBD_HID_CONFIG_STRING_FS "Boreas HID Mode"

/* USB Standard Device Descriptor */
static uint8_t deviceQualifierDesc[USB_LEN_DEV_QUALIFIER_DESC] = {
    USB_LEN_DEV_QUALIFIER_DESC, /* blength */
    USB_DESC_TYPE_DEVICE_QUALIFIER, /* bDescriptorType */
    0x00, /* bcdUSB : 2.0 */
    0x02,
    0xEF, /* bDeviceClass : Multi-interface Function Code Device*/
    0x02, /* bDeviceSubClass : Common Class Sub Class*/
    0x01, /* bDeviceProtocol : Interface Association Descriptor protocol*/
    0x40, /* bMaxPacketSize0 : Maximum packet size for other speed.  */
    0x01, /* bNumConfigurations : Number of configurations at this speed. */
    0x00, /* RESERVED */
};

static uint8_t descriptorHeader[USB_DESCRIPTOR_HEADER_SIZE] = {
    0x09, /* bLength: Configuration Descriptor size */
    USB_DESC_TYPE_CONFIGURATION, /* bDescriptorType: Configuration */
    0x00, /* wTotalLength: This is a place holder. The value is define later.*/
    0x00,
    0x00, /* bNumInterfaces:  This is a place holder. The value is define later.*/
    0x01, /* bConfigurationValue: Configuration value */
    0x00, /* iConfiguration: Index of string descriptor describing the configuration */
    0x80, /* bmAttributes: Bus powered */
    0xFA /* MaxPower 500 mA */
};


/*
 * Function forward declaration section
 */

static uint8_t usbServiceInit(struct _USBD_HandleTypeDef* pdev, uint8_t cfgidx);
static uint8_t usbServiceDeInit(struct _USBD_HandleTypeDef* pdev, uint8_t cfgidx);
static uint8_t usbServiceSetup(struct _USBD_HandleTypeDef* pdev, USBD_SetupReqTypedef* req);
static uint8_t usbServiceEP0_TxSent(struct _USBD_HandleTypeDef* pdev);
static uint8_t usbServiceEP0_RxReady(struct _USBD_HandleTypeDef* pdev);
static uint8_t usbServiceDataIn(struct _USBD_HandleTypeDef* pdev, uint8_t epnum);
static uint8_t usbServiceDataOut(struct _USBD_HandleTypeDef* pdev, uint8_t epnum);
static uint8_t usbServiceSOF(struct _USBD_HandleTypeDef* pdev);
static uint8_t usbServiceIsoInIncomplete(struct _USBD_HandleTypeDef* pdev, uint8_t endpointId);
static uint8_t usbServiceIsoOutIncomplete(struct _USBD_HandleTypeDef* pdev, uint8_t endpointId);
static uint8_t* usbServiceGetConfigDescriptor(USBD_SpeedTypeDef speed, uint16_t* length);
static uint8_t* usbServiceGetDeviceQualifierDescriptor(uint16_t* length);
static uint8_t* usbServiceGetUsrStrDescriptor(struct _USBD_HandleTypeDef* pdev, uint8_t index, uint16_t* length);

static uint8_t* getUsbDeviceDescriptor(USBD_SpeedTypeDef speed, uint16_t* length);
static uint8_t* getUsbLangIDStrDescriptor(USBD_SpeedTypeDef speed, uint16_t* length);
static uint8_t* getUsbManufacturerStrDescriptor(USBD_SpeedTypeDef speed, uint16_t* length);
static uint8_t* getUsbProductStrDescriptor(USBD_SpeedTypeDef speed, uint16_t* length);
static uint8_t* getUsbSerialStrDescriptor(USBD_SpeedTypeDef speed, uint16_t* length);
static uint8_t* getUsbConfigStrDescriptor(USBD_SpeedTypeDef speed, uint16_t* length);
static uint8_t* getUsbInterfaceStrDescriptor(USBD_SpeedTypeDef speed, uint16_t* length);

static void Get_SerialNum(void);
static void IntToUnicode(uint32_t value, uint8_t* pbuf, uint8_t len);

/*
 * Private section
 */

static uint8_t usbDescriptor[USB_DESCRIPTOR_MAX_SIZE] = {0};
const UsbDeviceClass* delegateDeviceClasses[4] = {0};

extern const UsbDeviceClass audioDeviceClass;
extern const UsbDeviceClass commDeviceClass;
extern const UsbDeviceClass mscDeviceClass;
extern const UsbDeviceClass hidDeviceClass;

USBD_ClassTypeDef usbDeviceClass = {usbServiceInit,
                                    usbServiceDeInit,
                                    usbServiceSetup,
                                    usbServiceEP0_TxSent,
                                    usbServiceEP0_RxReady,
                                    usbServiceDataIn,
                                    usbServiceDataOut,
                                    usbServiceSOF,
                                    usbServiceIsoInIncomplete,
                                    usbServiceIsoOutIncomplete,
                                    usbServiceGetConfigDescriptor,
                                    usbServiceGetDeviceQualifierDescriptor,
                                    usbServiceGetUsrStrDescriptor};

USBD_DescriptorsTypeDef usbStringDescriptor = {
    getUsbDeviceDescriptor,    getUsbLangIDStrDescriptor, getUsbManufacturerStrDescriptor, getUsbProductStrDescriptor,
    getUsbSerialStrDescriptor, getUsbConfigStrDescriptor, getUsbInterfaceStrDescriptor};


/** USB standard device descriptor. */
static uint8_t usbDeviceDesc[USB_LEN_DEV_DESC] = {
    USB_LEN_DEV_DESC, /*bLength */
    USB_DESC_TYPE_DEVICE, /*bDescriptorType*/
    0x00, /*bcdUSB */
    0x02,

    // Alert OS of Interface Association Device
    0xEF, /*bDeviceClass*/
    0x02, /*bDeviceSubClass*/
    0x01, /*bDeviceProtocol*/

    USB_MAX_EP0_SIZE, /*bMaxPacketSize*/
    LOBYTE(USBD_VID), /*idVendor*/
    HIBYTE(USBD_VID), /*idVendor*/
    LOBYTE(USBD_PID_FS), /*idProduct*/
    HIBYTE(USBD_PID_FS), /*idProduct*/
    0x00, /*bcdDevice rel. 2.00*/
    0x02, USBD_IDX_MFC_STR, /*Index of manufacturer  string*/
    USBD_IDX_PRODUCT_STR, /*Index of product string*/
    USBD_IDX_SERIAL_STR, /*Index of serial number string*/
    USBD_MAX_NUM_CONFIGURATION /*bNumConfigurations*/
};


/** USB lang identifier descriptor. */
static uint8_t usbLangIDDesc[USB_LEN_LANGID_STR_DESC] = {USB_LEN_LANGID_STR_DESC, USB_DESC_TYPE_STRING,
                                                         LOBYTE(USBD_LANGID_STRING), HIBYTE(USBD_LANGID_STRING)};

/* Internal string descriptor. */
static uint8_t usbStringSerial[USB_STRING_SERIAL_SIZE] = {
    USB_STRING_SERIAL_SIZE,
    USB_DESC_TYPE_STRING,
};

static uint8_t usbStrDesc[USBD_MAX_STR_DESC_SIZ];


static uint8_t getLength(uint8_t* buf)
{
    uint8_t len = 0U;
    uint8_t* pbuff = buf;

    while (*pbuff != (uint8_t)'\0')
    {
        len++;
        pbuff++;
    }

    return len;
}

void getString(uint8_t* desc, uint8_t* unicode, uint16_t* len)
{
    uint8_t idx = 0U;
    uint8_t* pdesc;

    if (desc == NULL)
    {
        return;
    }

    pdesc = desc;
    *len = ((uint16_t)getLength(pdesc) * 2U) + 2U;

    unicode[idx] = *(uint8_t*)len;
    idx++;
    unicode[idx] = USB_DESC_TYPE_STRING;
    idx++;

    while (*pdesc != (uint8_t)'\0')
    {
        unicode[idx] = *pdesc;
        pdesc++;
        idx++;

        unicode[idx] = 0U;
        idx++;
    }
}

static bool isDeviceClassInUsed(const UsbDeviceClass* deviceClass)
{
    for (uint8_t i = 0; i < DATA_ARRAY_LENGTH(delegateDeviceClasses); i++)
    {
        const UsbDeviceClass* class = delegateDeviceClasses[i];

        if (class != NULL && class == deviceClass)
        {
            return true;
        }
    }
    return false;
}


uint8_t* getUsbDeviceDescriptor(USBD_SpeedTypeDef speed, uint16_t* length)
{
    (void)speed;

    *length = sizeof(usbDeviceDesc);
    return usbDeviceDesc;
}

uint8_t* getUsbLangIDStrDescriptor(USBD_SpeedTypeDef speed, uint16_t* length)
{
    (void)speed;

    *length = sizeof(usbLangIDDesc);
    return usbLangIDDesc;
}


uint8_t* getUsbProductStrDescriptor(USBD_SpeedTypeDef speed, uint16_t* length)
{
    (void)speed;

    getString((uint8_t*)USBD_PRODUCT_STRING, usbStrDesc, length);
    return usbStrDesc;
}

uint8_t* getUsbManufacturerStrDescriptor(USBD_SpeedTypeDef speed, uint16_t* length)
{
    (void)speed;

    getString((uint8_t*)USBD_MANUFACTURER_STRING, usbStrDesc, length);
    return usbStrDesc;
}

uint8_t* getUsbSerialStrDescriptor(USBD_SpeedTypeDef speed, uint16_t* length)
{
    (void)speed;
    *length = USB_STRING_SERIAL_SIZE;

    /* Update the serial number string descriptor with the data from the unique ID */
    Get_SerialNum();

    return usbStringSerial;
}

uint8_t* getUsbConfigStrDescriptor(USBD_SpeedTypeDef speed, uint16_t* length)
{
    if (isDeviceClassInUsed(&audioDeviceClass))
    {
        getString((uint8_t*)USBD_AUDIO_CONFIG_STRING_FS, usbStrDesc, length);
    }
    else if (isDeviceClassInUsed(&mscDeviceClass))
    {
        getString((uint8_t*)USBD_STORAGE_CONFIG_STRING_FS, usbStrDesc, length);
    }
    else
    {
        getString((uint8_t*)USBD_HAPTIC_CONFIG_STRING_FS, usbStrDesc, length);
    }

    return usbStrDesc;
}

uint8_t* getUsbInterfaceStrDescriptor(USBD_SpeedTypeDef speed, uint16_t* length)
{
    (void)speed;

    getString((uint8_t*)USBD_INTERFACE_STRING_FS, usbStrDesc, length);
    return usbStrDesc;
}

static void Get_SerialNum(void)
{
    uint32_t deviceserial0, deviceserial1, deviceserial2;

    deviceserial0 = *(uint32_t*)DEVICE_ID1;
    deviceserial1 = *(uint32_t*)DEVICE_ID2;
    deviceserial2 = *(uint32_t*)DEVICE_ID3;

    deviceserial0 += deviceserial2;

    if (deviceserial0 != 0)
    {
        IntToUnicode(deviceserial0, &usbStringSerial[2], 8);
        IntToUnicode(deviceserial1, &usbStringSerial[18], 4);
    }
}

static void IntToUnicode(uint32_t value, uint8_t* pbuf, uint8_t len)
{
    uint8_t idx = 0;

    for (idx = 0; idx < len; idx++)
    {
        if (((value >> 28)) < 0xA)
        {
            pbuf[2 * idx] = (value >> 28) + '0';
        }
        else
        {
            pbuf[2 * idx] = (value >> 28) + 'A' - 10;
        }

        value = value << 4;

        pbuf[2 * idx + 1] = 0;
    }
}

static uint8_t usbServiceInit(struct _USBD_HandleTypeDef* pdev, uint8_t cfgidx)
{
    uint8_t res = USBD_OK;

    for (uint8_t i = 0; res == USBD_OK && i < DATA_ARRAY_LENGTH(delegateDeviceClasses); i++)
    {
        const UsbDeviceClass* deviceClass = delegateDeviceClasses[i];

        if (deviceClass != NULL)
        {
            res = deviceClass->init(pdev, cfgidx);
        }
    }

    return res;
}

static uint8_t usbServiceDeInit(struct _USBD_HandleTypeDef* pdev, uint8_t cfgidx)
{
    uint8_t res = USBD_OK;

    for (uint8_t i = 0; res == USBD_OK && i < DATA_ARRAY_LENGTH(delegateDeviceClasses); i++)
    {
        const UsbDeviceClass* deviceClass = delegateDeviceClasses[i];

        if (deviceClass != NULL)
        {
            res = deviceClass->deInit(pdev, cfgidx);
        }
    }

    return res;
}


static uint8_t usbServiceSetup(struct _USBD_HandleTypeDef* pdev, USBD_SetupReqTypedef* req)
{
    uint8_t ret = USBD_OK;

    switch (req->bmRequest & USB_REQ_RECIPIENT_MASK)
    {
        case USB_REQ_RECIPIENT_INTERFACE:
        {
            uint8_t interfaceId = req->wIndex & 0x00ff;

            int8_t index = usbUtilsFindInterfaceIndex(interfaceId, delegateDeviceClasses,
                                                      DATA_ARRAY_LENGTH(delegateDeviceClasses));

            if (index > -1)
            {
                ret = delegateDeviceClasses[index]->setup(pdev, req);
            }
            break;
        }

        case USB_REQ_RECIPIENT_ENDPOINT:
        {
            uint8_t endpointId = req->wIndex & 0x000f;

            int8_t index =
                usbUtilsFindEndpointIndex(endpointId, delegateDeviceClasses, DATA_ARRAY_LENGTH(delegateDeviceClasses));

            if (index > -1)
            {
                ret = delegateDeviceClasses[index]->setup(pdev, req);
            }
            break;
        }
    }

    return ret;
}

static uint8_t usbServiceEP0_TxSent(struct _USBD_HandleTypeDef* pdev)
{
    for (uint8_t i = 0; i < DATA_ARRAY_LENGTH(delegateDeviceClasses); i++)
    {
        const UsbDeviceClass* deviceClass = delegateDeviceClasses[i];

        if (deviceClass != NULL)
        {
            deviceClass->ep0TxSent(pdev);
        }
    }

    return USBD_OK;
}

static uint8_t usbServiceEP0_RxReady(struct _USBD_HandleTypeDef* pdev)
{
    for (uint8_t i = 0; i < DATA_ARRAY_LENGTH(delegateDeviceClasses); i++)
    {
        const UsbDeviceClass* deviceClass = delegateDeviceClasses[i];

        if (deviceClass != NULL)
        {
            deviceClass->ep0RxReady(pdev);
        }
    }

    return USBD_OK;
}


static uint8_t usbServiceDataIn(struct _USBD_HandleTypeDef* pdev, uint8_t endpointId)
{
    uint8_t ret = USBD_OK;

    int8_t index =
        usbUtilsFindEndpointIndex(endpointId, delegateDeviceClasses, DATA_ARRAY_LENGTH(delegateDeviceClasses));
    if (index > -1)
    {
        ret = delegateDeviceClasses[index]->dataIn(pdev, endpointId);
    }

    return ret;
}

static uint8_t usbServiceDataOut(struct _USBD_HandleTypeDef* pdev, uint8_t endpointId)
{
    uint8_t ret = USBD_OK;

    int8_t index =
        usbUtilsFindEndpointIndex(endpointId, delegateDeviceClasses, DATA_ARRAY_LENGTH(delegateDeviceClasses));
    if (index > -1)
    {
        ret = delegateDeviceClasses[index]->dataOut(pdev, endpointId);
    }

    return ret;
}

static uint8_t usbServiceSOF(struct _USBD_HandleTypeDef* pdev)
{
    for (uint8_t i = 0; i < DATA_ARRAY_LENGTH(delegateDeviceClasses); i++)
    {
        const UsbDeviceClass* deviceClass = delegateDeviceClasses[i];

        if (deviceClass != NULL)
        {
            deviceClass->sof(pdev);
        }
    }

    return USBD_OK;
}

static uint8_t usbServiceIsoInIncomplete(struct _USBD_HandleTypeDef* pdev, uint8_t endpointId)
{
    int ret = USBD_OK;

    int8_t index =
        usbUtilsFindEndpointIndex(endpointId, delegateDeviceClasses, DATA_ARRAY_LENGTH(delegateDeviceClasses));
    if (index > -1)
    {
        ret = delegateDeviceClasses[index]->isoInIncomplete(pdev, endpointId);
    }

    return ret;
}

static uint8_t usbServiceIsoOutIncomplete(struct _USBD_HandleTypeDef* pdev, uint8_t endpointId)
{
    int ret = USBD_OK;

    int8_t index =
        usbUtilsFindEndpointIndex(endpointId, delegateDeviceClasses, DATA_ARRAY_LENGTH(delegateDeviceClasses));
    if (index > -1)
    {
        ret = delegateDeviceClasses[index]->isoOutIncomplete(pdev, endpointId);
    }

    return ret;
}


static uint8_t* usbServiceGetConfigDescriptor(USBD_SpeedTypeDef speed, uint16_t* length)
{
    size_t index = 0;
    size_t nbrInterface = 0;

    memcpy(&usbDescriptor[index], descriptorHeader, sizeof(descriptorHeader));

    index += sizeof(descriptorHeader);

    for (uint8_t i = 0; i < DATA_ARRAY_LENGTH(delegateDeviceClasses); i++)
    {
        const UsbDeviceClass* deviceClass = delegateDeviceClasses[i];

        if (deviceClass == NULL)
        {
            break;
        }

        *length = 0;

        nbrInterface += deviceClass->getNbrInterfaces();
        uint8_t* desc = deviceClass->getConfigDescriptor(speed, length);

        memcpy(&usbDescriptor[index], &desc[sizeof(descriptorHeader)], *length);

        index += (*length - sizeof(descriptorHeader));
    }

    usbDescriptor[USB_DESCRIPTOR_SIZE_INDEX] = LOBYTE(index);
    usbDescriptor[USB_DESCRIPTOR_SIZE_INDEX + 1] = HIBYTE(index);
    usbDescriptor[USB_DESCRIPTOR_NB_INTERFACE_INDEX] = nbrInterface;

    *length = index;

    return usbDescriptor;
}

static uint8_t* usbServiceGetDeviceQualifierDescriptor(uint16_t* length)
{
    *length = sizeof(deviceQualifierDesc);
    return deviceQualifierDesc;
}


static uint8_t* usbServiceGetUsrStrDescriptor(struct _USBD_HandleTypeDef* pdev, uint8_t index, uint16_t* length)
{
    *length = 0;

    uint8_t* string = NULL;

    for (uint8_t i = 0; *length == 0 && string == NULL && i < DATA_ARRAY_LENGTH(delegateDeviceClasses); i++)
    {
        const UsbDeviceClass* deviceClass = delegateDeviceClasses[i];

        if (deviceClass != NULL)
        {
            string = deviceClass->getUsrStrDescriptor(pdev, index, length);
        }
    }

    return string;
}

/************************ (C) COPYRIGHT STMicroelectronics *****END OF FILE****/
