/*
 * All rights reserved, (c) 2023, This software was developed and is the property of BOREAS TECHNOLOGIES INC.
 * Any use, reproduction and modification of this source code must be in compliance with BOREAS TECHNOLOGIES INC.
 */

#pragma once
#include <stdbool.h>
#include <stdint.h>
typedef enum
{
    USB_SPEED_HIGH = 0U,
    USB_SPEED_FULL = 1U,
    USB_SPEED_LOW = 2U,
} UsbSpeed;

#define USB_DEVICE_TYPE_CDC (0x01)
#define USB_DEVICE_TYPE_AUDIO (0x02)
#define USB_DEVICE_TYPE_MSC (0x04)
#define USB_DEVICE_TYPE_HID (0x08)

#define USB_DEVICE_TYPE_MASK (USB_DEVICE_TYPE_CDC | USB_DEVICE_TYPE_AUDIO | USB_DEVICE_TYPE_MSC | USB_DEVICE_TYPE_HID)


typedef struct usbStruct Usb;

/**
 * @brief
 * Starting the USB service and underlying USB driver.
 *
 * @return True if the service is started, otherwise false.
 */
typedef bool (*UsbStart)(const Usb* usb);

/**
 * @brief
 * Stopping the USB service and underlying USB driver.
 *
 * @return True if the service is stopped, otherwise false.
 */
typedef bool (*UsbStop)(const Usb* usb);

/**
 * @breaf
 * Set the type of USB devices that will be advertised by the USB descriptor. Multiple devices can be advertised
 * simultaneously.
 *
 * @param type  Bitfield of the device type to advertised.
 *
 * @return True if the all types are supported, otherwise false.
 */
typedef bool (*UsbSetDeviceType)(const Usb* usb, uint8_t type);

bool halUsbUnInit(const Usb* usb);


struct usbStruct
{
    UsbStart start;
    UsbStop stop;
    UsbSetDeviceType setDeviceType;
};
