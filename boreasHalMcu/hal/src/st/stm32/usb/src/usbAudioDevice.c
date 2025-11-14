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
 ******************************************************************************/
/*
 * This file is based on ST Middleware USB Audio Device Class.
 *
 * Boreas has reused this code and has modified it for its needs, but the original license still applied.
 */
#include "boreasHalMcu/drivers/usb/usbAudioDevice.h"

#include "boreasUtils/data.h"
#include "usb/usbDeviceClass.h"
#include "usbd_def.h"
#include "usbd_utils.h"

#define AUDIO_SPEAKER_INTERFACE (0x00U)
#define AUDIO_STREAMING_INTERFACE (0x01U)

#define AUDIO_OUT_EP (0x04U)

#define USBD_AUDIO_FREQ (8000)

#define AUDIO_DESCRIPTOR_SIZE (117)

#define AUDIO_OUT_PACKET (128)

/* Number of sub-packets in the audio transfer buffer. You can modify this value but always make sure
  that it is an even number and higher than 3 */
#define AUDIO_OUT_PACKET_NUM 10U

#include "usbd_audio.h"

#ifndef AUDIO_STREAMER_NB_CHANNEL
#define AUDIO_STREAMER_NB_CHANNEL 0
#endif

static const uint8_t _interfaceIds[] = {AUDIO_SPEAKER_INTERFACE, AUDIO_STREAMING_INTERFACE};
static const uint8_t _endpointIds[] = {AUDIO_OUT_EP};

/********************  Audio interface ********************/
static uint8_t USB_AUDIO_DEVICE_DESC[AUDIO_DESCRIPTOR_SIZE] = {
    /* Configuration Descriptor */
    0x09, /* bLength: Configuration Descriptor size */
    USB_DESC_TYPE_CONFIGURATION, /* bDescriptorType: Configuration */
    AUDIO_DESCRIPTOR_SIZE, /* wTotalLength:no of returned bytes */
    0x00, 0x02, /* bNumInterfaces: 2 interface */
    0x01, /* bConfigurationValue: Configuration value */
    0x00, /* iConfiguration: Index of string descriptor describing the configuration */
    0x80, /* bmAttributes: self powered */
    0xFA, /* MaxPower 0 mA */

    // Interface association descriptor
    0x08, // bLength: Interface Descriptor size
    0x0B, // bDescriptorType: IAD
    AUDIO_SPEAKER_INTERFACE, // starting of interface
    0x02, // bInterfaceCount             //interfaces under this IAD class
    USB_DEVICE_CLASS_AUDIO, // bFunctionClass: CDC
    AUDIO_SUBCLASS_AUDIOCONTROL, // bFunctionSubClass
    AUDIO_PROTOCOL_UNDEFINED, // bFunctionProtocol
    0x00, // iFunction


    /* USB Speaker Standard interface descriptor */
    AUDIO_INTERFACE_DESC_SIZE, /* bLength */
    USB_DESC_TYPE_INTERFACE, /* bDescriptorType */
    AUDIO_SPEAKER_INTERFACE, /* bInterfaceNumber */
    0x00, /* bAlternateSetting */
    0x00, /* bNumEndpoints */
    USB_DEVICE_CLASS_AUDIO, /* bInterfaceClass */
    AUDIO_SUBCLASS_AUDIOCONTROL, /* bInterfaceSubClass */
    AUDIO_PROTOCOL_UNDEFINED, /* bInterfaceProtocol */
    0x00, /* iInterface */
    /* 09 byte*/

    /* USB Speaker Class-specific AC Interface Descriptor */
    AUDIO_INTERFACE_DESC_SIZE, /* bLength */
    AUDIO_INTERFACE_DESCRIPTOR_TYPE, /* bDescriptorType */
    AUDIO_CONTROL_HEADER, /* bDescriptorSubtype */
    0x00, /* 1.00 */ /* bcdADC */
    0x01, 0x27, /* wTotalLength = 39*/
    0x00, 0x01, /* bInCollection */
    AUDIO_STREAMING_INTERFACE, /* baInterfaceNr */
    /* 09 byte*/

    /* USB Speaker Input Terminal Descriptor */
    AUDIO_INPUT_TERMINAL_DESC_SIZE, /* bLength */
    AUDIO_INTERFACE_DESCRIPTOR_TYPE, /* bDescriptorType */
    AUDIO_CONTROL_INPUT_TERMINAL, /* bDescriptorSubtype */
    0x01, /* bTerminalID */
    0x01, /* wTerminalType AUDIO_TERMINAL_USB_STREAMING   0x0101 */
    0x01, 0x00, /* bAssocTerminal */
    0x01, /* bNrChannels */
    0x00, /* wChannelConfig 0x0000  Mono */
    0x00, 0x00, /* iChannelNames */
    0x00, /* iTerminal */
    /* 12 byte*/

    /* USB Speaker Audio Feature Unit Descriptor */
    0x09, /* bLength */
    AUDIO_INTERFACE_DESCRIPTOR_TYPE, /* bDescriptorType */
    AUDIO_CONTROL_FEATURE_UNIT, /* bDescriptorSubtype */
    AUDIO_OUT_STREAMING_CTRL, /* bUnitID */
    0x01, /* bSourceID */
    0x01, /* bControlSize */
    AUDIO_CONTROL_MUTE, /* bmaControls(0) */
    0, /* bmaControls(1) */
    0x00, /* iTerminal */
    /* 09 byte*/

    /*USB Speaker Output Terminal Descriptor */
    0x09, /* bLength */
    AUDIO_INTERFACE_DESCRIPTOR_TYPE, /* bDescriptorType */
    AUDIO_CONTROL_OUTPUT_TERMINAL, /* bDescriptorSubtype */
    0x03, /* bTerminalID */
    0x01, /* wTerminalType  0x0301*/
    0x03, 0x00, /* bAssocTerminal */
    0x02, /* bSourceID */
    0x00, /* iTerminal */
    /* 09 byte*/

    /* USB Speaker Standard AS Interface Descriptor - Audio Streaming Zero Bandwidth */
    /* Interface 1, Alternate Setting 0                                             */
    AUDIO_INTERFACE_DESC_SIZE, /* bLength */
    USB_DESC_TYPE_INTERFACE, /* bDescriptorType */
    AUDIO_STREAMING_INTERFACE, /* bInterfaceNumber */
    0x00, /* bAlternateSetting */
    0x00, /* bNumEndpoints */
    USB_DEVICE_CLASS_AUDIO, /* bInterfaceClass */
    AUDIO_SUBCLASS_AUDIOSTREAMING, /* bInterfaceSubClass */
    AUDIO_PROTOCOL_UNDEFINED, /* bInterfaceProtocol */
    0x00, /* iInterface */
    /* 09 byte*/

    /* USB Speaker Standard AS Interface Descriptor - Audio Streaming Operational */
    /* Interface 1, Alternate Setting 1                                           */
    AUDIO_INTERFACE_DESC_SIZE, /* bLength */
    USB_DESC_TYPE_INTERFACE, /* bDescriptorType */
    AUDIO_STREAMING_INTERFACE, /* bInterfaceNumber */
    0x01, /* bAlternateSetting */
    0x01, /* bNumEndpoints */
    USB_DEVICE_CLASS_AUDIO, /* bInterfaceClass */
    AUDIO_SUBCLASS_AUDIOSTREAMING, /* bInterfaceSubClass */
    AUDIO_PROTOCOL_UNDEFINED, /* bInterfaceProtocol */
    0x00, /* iInterface */
    /* 09 byte*/

    /* USB Speaker Audio Streaming Interface Descriptor */
    AUDIO_STREAMING_INTERFACE_DESC_SIZE, /* bLength */
    AUDIO_INTERFACE_DESCRIPTOR_TYPE, /* bDescriptorType */
    AUDIO_STREAMING_GENERAL, /* bDescriptorSubtype */
    0x01, /* bTerminalLink */
    0x01, /* bDelay */
    0x01, /* wFormatTag AUDIO_FORMAT_PCM  0x0001 */
    0x00,
    /* 07 byte*/

    /* USB Speaker Audio Type III Format Interface Descriptor */
    0x0B, /* bLength */
    AUDIO_INTERFACE_DESCRIPTOR_TYPE, /* bDescriptorType */
    AUDIO_STREAMING_FORMAT_TYPE, /* bDescriptorSubtype */
    AUDIO_FORMAT_TYPE_I, /* bFormatType */
    AUDIO_STREAMER_NB_CHANNEL, /* bNrChannels */
    0x02, /* bSubFrameSize :  2 Bytes per frame (16bits) */
    16, /* bBitResolution (16-bits per sample) */
    0x01, /* bSamFreqType only one frequency supported */
    AUDIO_SAMPLE_FREQ(USBD_AUDIO_FREQ), /* Audio sampling frequency coded on 3 bytes */
    /* 11 byte*/

    /* Endpoint 1 - Standard Descriptor */
    AUDIO_STANDARD_ENDPOINT_DESC_SIZE, /* bLength */
    USB_DESC_TYPE_ENDPOINT, /* bDescriptorType */
    AUDIO_OUT_EP, /* bEndpointAddress 1 out endpoint */
    USBD_EP_TYPE_ISOC, /* bmAttributes */
    AUDIO_PACKET_SZE(USBD_AUDIO_FREQ), /* wMaxPacketSize in Bytes (Freq(Samples)*2(Stereo)*2(HalfWord)) */
    AUDIO_FS_BINTERVAL, /* bInterval */
    0x00, /* bRefresh */
    0x00, /* bSynchAddress */
    /* 09 byte*/

    /* Endpoint - Audio Streaming Descriptor*/
    AUDIO_STREAMING_ENDPOINT_DESC_SIZE, /* bLength */
    AUDIO_ENDPOINT_DESCRIPTOR_TYPE, /* bDescriptorType */
    AUDIO_ENDPOINT_GENERAL, /* bDescriptor */
    0x00, /* bmAttributes */
    0x00, /* bLockDelayUnits */
    0x00, /* wLockDelay */
    0x00,
    /* 07 byte*/
};
/*---------------------------------------------------------------------------*/


static uint8_t audioDeviceClassInit(USBD_HandleTypeDef* pdev, uint8_t cfgidx);
static uint8_t audioDeviceClassDeInit(USBD_HandleTypeDef* pdev, uint8_t cfgidx);
static uint8_t audioDeviceClassSetup(USBD_HandleTypeDef* pdev, USBD_SetupReqTypedef* req);
static uint8_t audioDeviceClassDataIn(USBD_HandleTypeDef* pdev, uint8_t epnum);
static uint8_t audioDeviceClassDataOut(USBD_HandleTypeDef* pdev, uint8_t epnum);
static uint8_t audioDeviceClassEp0TxSent(struct _USBD_HandleTypeDef* pdev);
static uint8_t audioDeviceClassEp0RxReady(USBD_HandleTypeDef* pdev);
static uint8_t audioDeviceClassSof(struct _USBD_HandleTypeDef* pdev);
static uint8_t audioDeviceClassIsoInIncomplete(struct _USBD_HandleTypeDef* pdev, uint8_t epnum);
static uint8_t audioDeviceClassIsoOutIncomplete(struct _USBD_HandleTypeDef* pdev, uint8_t epnum);
static uint8_t* audioDeviceClassGetConfigDescriptor(USBD_SpeedTypeDef speed, uint16_t* length);
static uint8_t* audioDeviceClassGetDeviceQualifierDescriptor(uint16_t* length);
static uint8_t* audioDeviceClassUsrStrDescriptor(struct _USBD_HandleTypeDef* pdev, uint8_t index, uint16_t* length);
static uint8_t audioDeviceClassGetNbrInterfaces(void);
static uint8_t audioDeviceClassGetInterfaceIds(uint8_t arraySize, uint8_t* interfaceIds);
static uint8_t audioDeviceClassGetNbrEndpoint(void);
static uint8_t audioDeviceClassGetEndpointIds(uint8_t arraySize, uint8_t* endpointIds);

UsbDeviceClass audioDeviceClass = {
    audioDeviceClassInit,
    audioDeviceClassDeInit,
    audioDeviceClassSetup,
    audioDeviceClassDataIn,
    audioDeviceClassDataOut,
    audioDeviceClassEp0TxSent,
    audioDeviceClassEp0RxReady,
    audioDeviceClassSof,
    audioDeviceClassIsoInIncomplete,
    audioDeviceClassIsoOutIncomplete,
    audioDeviceClassGetConfigDescriptor,
    audioDeviceClassGetDeviceQualifierDescriptor,
    audioDeviceClassUsrStrDescriptor,
    audioDeviceClassGetNbrInterfaces,
    audioDeviceClassGetInterfaceIds,
    audioDeviceClassGetNbrEndpoint,
    audioDeviceClassGetEndpointIds,
};

static USBD_AUDIO_HandleTypeDef haudio = {0};

static const UsbAudioDeviceListener* _listener;

/**
 * @brief  Handles the GET_CUR Audio control request.
 *
 * @param  pdev: instance
 * @param  req: setup class request
 *
 * @retval status
 */
static void AUDIO_REQ_GetCurrent(USBD_HandleTypeDef* pdev, USBD_SetupReqTypedef* req)
{
    (void)memset(haudio.control.data, 0, 64U);

    /* Send the current mute state */
    (void)USBD_CtlSendData(pdev, haudio.control.data, req->wLength);
}

/**
 * @brief Handles the SET_CUR Audio control request.
 *
 * @param  pdev: instance
 * @param  req: setup class request
 *
 * @retval status
 */
static void AUDIO_REQ_SetCurrent(USBD_HandleTypeDef* pdev, USBD_SetupReqTypedef* req)
{
    if (req->wLength == 0U)
    {
        return;
    }

    /* Prepare the reception of the buffer over EP0 */
    (void)USBD_CtlPrepareRx(pdev, haudio.control.data, req->wLength);

    haudio.control.cmd = AUDIO_REQ_SET_CUR; /* Set the request value */
    haudio.control.len = (uint8_t)req->wLength; /* Set the request data length */
    haudio.control.unit = HIBYTE(req->wIndex); /* Set the request target unit */
}

static uint8_t audioDeviceClassInit(USBD_HandleTypeDef* pdev, uint8_t cfgidx)
{
    UNUSED(cfgidx);

    /* Open EP OUT */
    pdev->ep_out[AUDIO_OUT_EP & 0xFU].bInterval = AUDIO_FS_BINTERVAL;
    (void)USBD_LL_OpenEP(pdev, AUDIO_OUT_EP, USBD_EP_TYPE_ISOC, AUDIO_OUT_PACKET);
    pdev->ep_out[AUDIO_OUT_EP & 0xFU].is_used = 1U;

    haudio.alt_setting = 0U;
    haudio.offset = AUDIO_OFFSET_UNKNOWN;
    haudio.wr_ptr = 0U;
    haudio.rd_ptr = 0U;
    haudio.rd_enable = 0U;

    /* Initialize the Audio output Hardware layer */
    if (_listener)
    {
        _listener->initCb(USBD_AUDIO_FREQ, AUDIO_DEFAULT_VOLUME, 0U);
    }

    /* Prepare Out endpoint to receive 1st packet */
    (void)USBD_LL_PrepareReceive(pdev, AUDIO_OUT_EP, haudio.buffer, AUDIO_OUT_PACKET);

    return (uint8_t)USBD_OK;
}

static uint8_t audioDeviceClassDeInit(USBD_HandleTypeDef* pdev, uint8_t cfgidx)
{
    UNUSED(cfgidx);
    uint8_t ret = USBD_OK;

    /* Open EP OUT */
    (void)USBD_LL_CloseEP(pdev, AUDIO_OUT_EP);
    pdev->ep_out[AUDIO_OUT_EP & 0xFU].is_used = 0U;
    pdev->ep_out[AUDIO_OUT_EP & 0xFU].bInterval = 0U;

    /* DeInit  physical Interface components */
    if (_listener)
    {
        _listener->deInitCb(0U);
    }

    memset(&haudio, 0, sizeof(haudio));

    return ret;
}

/**
 *
 * @brief  Handle the AUDIO specific requests
 *
 * @param  pdev: instance
 * @param  req: usb requests
 *
 * @retval status
 */
static uint8_t audioDeviceClassSetup(USBD_HandleTypeDef* pdev, USBD_SetupReqTypedef* req)
{

    uint16_t len;
    uint8_t* pbuf;
    uint16_t status_info = 0U;
    USBD_StatusTypeDef ret = USBD_OK;

    switch (req->bmRequest & USB_REQ_TYPE_MASK)
    {
        case USB_REQ_TYPE_CLASS:
            switch (req->bRequest)
            {
                case AUDIO_REQ_GET_CUR:
                    AUDIO_REQ_GetCurrent(pdev, req);
                    break;

                case AUDIO_REQ_SET_CUR:
                    AUDIO_REQ_SetCurrent(pdev, req);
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
                    if ((req->wValue >> 8) == AUDIO_DESCRIPTOR_TYPE)
                    {
                        // FIXME 18 n'a pas l,air de pointer sur un descriptor type... semble être 19
                        pbuf = USB_AUDIO_DEVICE_DESC + 18;
                        len = MIN(USB_AUDIO_DESC_SIZ, req->wLength);

                        (void)USBD_CtlSendData(pdev, pbuf, len);
                    }
                    break;

                case USB_REQ_GET_INTERFACE:
                    if (pdev->dev_state == USBD_STATE_CONFIGURED)
                    {
                        (void)USBD_CtlSendData(pdev, (uint8_t*)&haudio.alt_setting, 1U);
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
                        if ((uint8_t)(req->wValue) <= USBD_MAX_NUM_INTERFACES)
                        {
                            haudio.alt_setting = (uint8_t)(req->wValue);
                        }
                        else
                        {
                            /* Call the error management function (command will be NAKed */
                            USBD_CtlError(pdev, req);
                            ret = USBD_FAIL;
                        }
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

static uint8_t audioDeviceClassDataIn(USBD_HandleTypeDef* pdev, uint8_t epnum)
{
    return (uint8_t)USBD_OK;
}

static uint8_t audioDeviceClassDataOut(USBD_HandleTypeDef* pdev, uint8_t epnum)
{
    uint16_t PacketSize;

    /* Get received data packet length */
    PacketSize = (uint16_t)USBD_LL_GetRxDataSize(pdev, epnum);

    /* Packet received Callback */
    if (_listener)
    {
        _listener->outputDataCb(&haudio.buffer[haudio.wr_ptr], PacketSize, AUDIO_OUT_TC);
    }

    /* Increment the Buffer pointer or roll it back when all buffers are full */
    haudio.wr_ptr += PacketSize;

    if (haudio.wr_ptr == AUDIO_TOTAL_BUF_SIZE)
    {
        /* All buffers are full: roll back */
        haudio.wr_ptr = 0U;

        if (haudio.offset == AUDIO_OFFSET_UNKNOWN)
        {
            if (_listener)
            {
                _listener->audioCmdCb(&haudio.buffer[0], AUDIO_TOTAL_BUF_SIZE / 2U, AUDIO_CMD_START);
            }
            haudio.offset = AUDIO_OFFSET_NONE;
        }
    }

    if (haudio.rd_enable == 0U)
    {
        if (haudio.wr_ptr == (AUDIO_TOTAL_BUF_SIZE / 2U))
        {
            haudio.rd_enable = 1U;
        }
    }

    /* Prepare Out endpoint to receive next audio packet */
    (void)USBD_LL_PrepareReceive(pdev, AUDIO_OUT_EP, &haudio.buffer[haudio.wr_ptr], AUDIO_OUT_PACKET);

    return (uint8_t)USBD_OK;
}

static uint8_t audioDeviceClassEp0TxSent(struct _USBD_HandleTypeDef* pdev)
{
    UNUSED(pdev);

    return USBD_OK;
}

/**
 * @brief Handle EP0 Rx Ready event
 *
 * @param  pdev: device instance
 *
 * @retval status
 */
static uint8_t audioDeviceClassEp0RxReady(USBD_HandleTypeDef* pdev)
{
    if (haudio.control.cmd == AUDIO_REQ_SET_CUR)
    {
        /* In this driver, to simplify code, only SET_CUR request is managed */

        if (haudio.control.unit == AUDIO_OUT_STREAMING_CTRL)
        {
            if (_listener)
            {
                _listener->muteCtlCb(haudio.control.data[0]);
            }
            haudio.control.cmd = 0U;
            haudio.control.len = 0U;
        }
    }

    return (uint8_t)USBD_OK;
}

static uint8_t audioDeviceClassSof(struct _USBD_HandleTypeDef* pdev)
{
    UNUSED(pdev);

    return USBD_OK;
}

static uint8_t audioDeviceClassIsoInIncomplete(struct _USBD_HandleTypeDef* pdev, uint8_t epnum)
{
    UNUSED(pdev);
    UNUSED(epnum);

    return USBD_OK;
}

static uint8_t audioDeviceClassIsoOutIncomplete(struct _USBD_HandleTypeDef* pdev, uint8_t epnum)
{
    UNUSED(pdev);
    UNUSED(epnum);

    return USBD_OK;
}

static uint8_t* audioDeviceClassGetConfigDescriptor(USBD_SpeedTypeDef speed, uint16_t* length)
{
    *length = sizeof(USB_AUDIO_DEVICE_DESC);
    return USB_AUDIO_DEVICE_DESC;
}

static uint8_t* audioDeviceClassGetDeviceQualifierDescriptor(uint16_t* length)
{
    *length = 0;
    return NULL;
}

static uint8_t* audioDeviceClassUsrStrDescriptor(struct _USBD_HandleTypeDef* pdev, uint8_t index, uint16_t* length)
{
    *length = 0;
    return NULL;
}

static uint8_t audioDeviceClassGetNbrInterfaces(void)
{
    return DATA_ARRAY_LENGTH(_interfaceIds);
}

static uint8_t audioDeviceClassGetInterfaceIds(uint8_t arraySize, uint8_t* interfaceIds)
{
    uint8_t nbrIds = MIN(arraySize, DATA_ARRAY_LENGTH(_interfaceIds));

    memcpy(interfaceIds, _interfaceIds, nbrIds);

    return nbrIds;
}

static uint8_t audioDeviceClassGetNbrEndpoint(void)
{
    return DATA_ARRAY_LENGTH(_endpointIds);
}

static uint8_t audioDeviceClassGetEndpointIds(uint8_t arraySize, uint8_t* endpointIds)
{
    uint8_t nbrIds = MIN(arraySize, DATA_ARRAY_LENGTH(_endpointIds));

    memcpy(endpointIds, _endpointIds, nbrIds);

    return nbrIds;
}

/*
 * Public section
 */

bool usbAudioDeviceInit(const UsbAudioDeviceListener* listener)
{
    _listener = listener;

    return true;
}

bool usbAudioDeviceDeInit(void)
{
    _listener = NULL;

    return true;
}

const UsbDeviceClass* getUsbAudioDevice(void)
{
    return &audioDeviceClass;
}
