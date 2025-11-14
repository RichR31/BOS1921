/*
 * All rights reserved, (c) 2024, This software was developed and is the property of BOREAS TECHNOLOGIES INC.
 * Any use, reproduction and modification of this source code must be in compliance with BOREAS TECHNOLOGIES INC.
 */

#include "hapticStudioImport.h"

#include <boreasUtils/data.h>
#include <stdint.h>
#include <stdlib.h>
#include <string.h>

bool hapticStudioImportIsValid(const char* hapticStudioHexString)
{
    if (hapticStudioHexString == NULL || strlen(hapticStudioHexString) == 0 || strlen(hapticStudioHexString) % 4 != 0)
    {
        return false;
    }

    return true;
}

size_t hapticStudioImportSizeInWord(const char* hapticStudioHexString)
{
    return strlen(hapticStudioHexString) / 4;
}

bool hapticStudioImportToFifo(const char* feedbackString, FifoBuffer* fifoBuffer)
{
    if (!hapticStudioImportIsValid(feedbackString) || fifoBuffer == NULL)
    {
        return false;
    }

    if (fifoBuffer->data != NULL)
    {
        free(fifoBuffer->data);
    }

    const size_t nbSamples = hapticStudioImportSizeInWord(feedbackString);
    fifoBuffer->data = calloc(nbSamples, sizeof(uint16_t));

    if (fifoBuffer->data == NULL)
    {
        return false;
    }

    hexStringToUint16Array(feedbackString, fifoBuffer->data, nbSamples);
    fifoBuffer->contentSize = nbSamples;

    return true;
}

bool hapticStudioImportToBuffer(const char* feedbackString, uint16_t* buffer, size_t bufferSize)
{
    if (!hapticStudioImportIsValid(feedbackString) || buffer == NULL)
    {
        return false;
    }

    const size_t nbSamples = hapticStudioImportSizeInWord(feedbackString);

    if (nbSamples > bufferSize)
    {
        return false;
    }

    hexStringToUint16Array(feedbackString, buffer, nbSamples);

    return true;
    ;
}

bool hapticStudioImportHwProfile(Bos1921Handle handle, const HSHwProfile* hwProfile)
{

    if (handle == NULL || hwProfile == NULL || hwProfile->registers == NULL || hwProfile->nbrRegisters < 0)
    {
        return false;
    }

    bool res = true;

    if (hwProfile->nbrRegisters == 0)
    {
        return res;
    }

    uint8_t addresses[hwProfile->nbrRegisters];
    uint16_t data[hwProfile->nbrRegisters];

    for (size_t index = 0; index < hwProfile->nbrRegisters; index++)
    {
        addresses[index] = hwProfile->registers[index].address;
    }

    res = bos1921GetRegisters(handle, addresses, data, hwProfile->nbrRegisters);

    for (size_t i = 0; i < hwProfile->nbrRegisters && res; i++)
    {
        data[i] = data[i] & (~hwProfile->registers[i].mask);
        data[i] |= (hwProfile->registers[i].reg & hwProfile->registers[i].mask);
    }

    res = res && bos1921SetRegisters(handle, addresses, data, hwProfile->nbrRegisters);

    return res;
}
