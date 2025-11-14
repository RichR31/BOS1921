/*
 * All rights reserved, (c) 2023, This software was developed and is the property of BOREAS TECHNOLOGIES INC.
 * Any use, reproduction and modification of this source code must be in compliance with BOREAS TECHNOLOGIES INC.
 */

#pragma once
#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>

#ifdef __cplusplus
extern "C" {
#endif


#define USB_CDC_CMD_SEND_ENCAPSULATED_COMMAND 0x00U
#define USB_CDC_CMD_GET_ENCAPSULATED_RESPONSE 0x01U
#define USB_CDC_CMD_SET_COMM_FEATURE 0x02U
#define USB_CDC_CMD_GET_COMM_FEATURE 0x03U
#define USB_CDC_CMD_CLEAR_COMM_FEATURE 0x04U
#define USB_CDC_CMD_SET_LINE_CODING 0x20U
#define USB_CDC_CMD_GET_LINE_CODING 0x21U
#define USB_CDC_CMD_SET_CONTROL_LINE_STATE 0x22U
#define USB_CDC_CMD_SEND_BREAK 0x23U

typedef bool (*UsbCommPortInitCallback)(void* cbArg);
typedef bool (*UsbCommPortDeInitCallback)(void* cbArg);
typedef bool (*UsbCommPortControlCallback)(void* cbArg, uint8_t cmd, uint8_t* buffer, uint16_t length);
typedef void (*UsbCommPortReceiveCallback)(void* cbArg, uint8_t* buffer, uint32_t* length);
typedef bool (*UsbCommPortTransmitCompleted)(void* cbArg, uint8_t* buffer, uint32_t* length, uint8_t usbEndPointId);

typedef struct
{
    UsbCommPortInitCallback initCb;
    UsbCommPortDeInitCallback deInitCb;
    UsbCommPortControlCallback controlCb;
    UsbCommPortReceiveCallback receiveCb;
    UsbCommPortTransmitCompleted transmitCompletedCb;
} UsbCommPortListener;

bool usbCommDeviceInit(uint8_t* rxBuf, size_t rxBufSize, UsbCommPortListener* listener, void* listenerArg);

bool usbCommDeviceDeInit(void);

bool usbCommDeviceTransmit(const uint8_t* buffer, size_t size);

#ifdef __cplusplus
}
#endif
