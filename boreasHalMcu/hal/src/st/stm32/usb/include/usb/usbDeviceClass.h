/*
 * All rights reserved, (c) 2023, This software was developed and is the property of BOREAS TECHNOLOGIES INC.
 * Any use, reproduction and modification of this source code must be in compliance with BOREAS TECHNOLOGIES INC.
 */

#pragma once

#include <stdint.h>

#include "usbd_def.h"

typedef uint8_t (*DeviceClassInit)(USBD_HandleTypeDef* pdev, uint8_t cfgidx);
typedef uint8_t (*DeviceClassDeInit)(USBD_HandleTypeDef* pdev, uint8_t cfgidx);
typedef uint8_t (*DeviceClassSetup)(USBD_HandleTypeDef* pdev, USBD_SetupReqTypedef* req);
typedef uint8_t (*DeviceClassDataIn)(USBD_HandleTypeDef* pdev, uint8_t epnum);
typedef uint8_t (*DeviceClassDataOut)(USBD_HandleTypeDef* pdev, uint8_t epnum);
typedef uint8_t (*DeviceClassEP0TxSent)(struct _USBD_HandleTypeDef* pdev);
typedef uint8_t (*DeviceClassEP0RxReady)(USBD_HandleTypeDef* pdev);
typedef uint8_t (*DeviceClassSof)(struct _USBD_HandleTypeDef* pdev);
typedef uint8_t (*DeviceClassIsoInIncomplete)(struct _USBD_HandleTypeDef* pdev, uint8_t epnum);
typedef uint8_t (*DeviceClassIsoOutIncomplete)(struct _USBD_HandleTypeDef* pdev, uint8_t epnum);
typedef uint8_t* (*DeviceClassGetConfigDescriptor)(USBD_SpeedTypeDef speed, uint16_t* length);
typedef uint8_t* (*DeviceClassGetDeviceQualifierDescriptor)(uint16_t* length);
typedef uint8_t* (*DeviceClassUsrStrDescriptor)(struct _USBD_HandleTypeDef* pdev, uint8_t index, uint16_t* length);
typedef uint8_t (*DeviceClassGetNbrInterfaces)(void);
typedef uint8_t (*DeviceClassGetInterfaceIds)(uint8_t arraySize, uint8_t* interfaceIds);
typedef uint8_t (*DeviceClassGetNbrEndpoint)(void);
typedef uint8_t (*DeviceClassGetEndpointIds)(uint8_t arraySize, uint8_t* endpointIds);

typedef struct
{
    DeviceClassInit init;
    DeviceClassDeInit deInit;

    DeviceClassSetup setup;

    DeviceClassDataIn dataIn;
    DeviceClassDataOut dataOut;

    DeviceClassEP0TxSent ep0TxSent;
    DeviceClassEP0RxReady ep0RxReady;
    DeviceClassSof sof;

    DeviceClassIsoInIncomplete isoInIncomplete;
    DeviceClassIsoOutIncomplete isoOutIncomplete;

    DeviceClassGetConfigDescriptor getConfigDescriptor;
    DeviceClassGetDeviceQualifierDescriptor getQualifierDescriptor;
    DeviceClassUsrStrDescriptor getUsrStrDescriptor;

    DeviceClassGetNbrInterfaces getNbrInterfaces;
    DeviceClassGetInterfaceIds getInterfaceIds;
    DeviceClassGetNbrEndpoint getNbrEndpoint;
    DeviceClassGetEndpointIds getEndpointIds;
} UsbDeviceClass;
