/*
 * All rights reserved, (c) 2023, This software was developed and is the property of BOREAS TECHNOLOGIES INC.
 * Any use, reproduction and modification of this source code must be in compliance with BOREAS TECHNOLOGIES INC.
 */

#include <stddef.h>
#include <stdint.h>

#include "usb/usbDeviceClass.h"

int8_t usbUtilsFindInterfaceIndex(uint8_t interfaceId, const UsbDeviceClass** deviceClasses, size_t nbDevices)
{
    int8_t index = 0;

    if (deviceClasses == NULL || nbDevices == 0)
    {
        return -1;
    }

    for (uint8_t i = 0; i < nbDevices; i++)
    {
        const UsbDeviceClass* deviceClass = deviceClasses[i];

        if (deviceClass == NULL)
        {
            index++;
            continue;
        }

        uint8_t nbIfs = deviceClass->getNbrInterfaces();
        uint8_t ifIds[nbIfs];

        nbIfs = deviceClass->getInterfaceIds(nbIfs, ifIds);

        for (uint8_t j = 0; j < nbIfs; j++)
        {
            uint8_t interface = ifIds[j];

            if (interface == interfaceId)
            {
                return index;
            }
        }
        index++;
    }

    return -1;
}

int8_t usbUtilsFindEndpointIndex(uint8_t endpointId, const UsbDeviceClass** deviceClasses, size_t nbDevices)
{
    int8_t index = 0;

    if (deviceClasses == NULL || nbDevices == 0)
    {
        return -1;
    }

    for (uint8_t i = 0; i < nbDevices; i++)
    {
        const UsbDeviceClass* deviceClass = deviceClasses[i];

        if (deviceClass == NULL)
        {
            index++;
            continue;
        }

        uint8_t nbEndpoints = deviceClass->getNbrEndpoint();
        uint8_t endpointIds[nbEndpoints];

        nbEndpoints = deviceClass->getEndpointIds(nbEndpoints, endpointIds);

        for (uint8_t j = 0; j < nbEndpoints; j++)
        {
            uint8_t id = endpointIds[j];

            if ((id & 0x0f) == endpointId)
            {
                return index;
            }
        }

        index++;
    }
    return -1;
}
