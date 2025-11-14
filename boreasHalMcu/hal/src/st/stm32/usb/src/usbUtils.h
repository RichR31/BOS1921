/*
 * All rights reserved, (c) 2023, This software was developed and is the property of BOREAS TECHNOLOGIES INC.
 * Any use, reproduction and modification of this source code must be in compliance with BOREAS TECHNOLOGIES INC.
 */

#pragma once

#include <stddef.h>
#include <stdint.h>

#ifdef __cplusplus
extern "C" {
#endif

/**
 * @breaf
 * Find the index of the UsbDeviceClass that implement a specific USB interface ID.
 *
 * @param interfaceId   Interface ID we are searching for.
 * @param deviceClasses An array of UsbDeviceClass
 * @param nbDevices     Number of entries in the array of UsbDeviceClass
 *
 * @return -1 if no device supports the interface, otherwise the index of the device.
 */
int8_t usbUtilsFindInterfaceIndex(uint8_t interfaceId, const UsbDeviceClass** deviceClasses, size_t nbDevices);

/**
 * @breaf
 * Find the index of the UsbDeviceClass that implement a specific USB endpoint ID.
 *
 * @param endpointId    Endpoint ID we are searching for.
 * @param deviceClasses Array of UsbDeviceClass
 * @param nbDevices     Number of entries in the array of UsbDeviceClass
 *
 * @return -1 if no device supports the endpoint, otherwise the index of the device.
 */
int8_t usbUtilsFindEndpointIndex(uint8_t endpointId, const UsbDeviceClass** deviceClasses, size_t nbDevices);

#ifdef __cplusplus
}
#endif
