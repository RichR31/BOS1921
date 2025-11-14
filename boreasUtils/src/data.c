/*
 * All rights reserved, (c) 2023, This software was developed and is the property of BOREAS TECHNOLOGIES INC.
 * Any use, reproduction and modification of this source code must be in compliance with BOREAS TECHNOLOGIES INC.
*/

#include "boreasUtils/data.h"

#include <stdlib.h>

void hexStringToUint16Array(const char* hexString, uint16_t* data, size_t dataLength)
{
    uint16_t dataIndex = 0;
    uint16_t hexStringIndex = 0;
    for (; dataIndex < dataLength; dataIndex++)
    {
        char hexQuad[5] = {hexString[hexStringIndex++], hexString[hexStringIndex++], hexString[hexStringIndex++],
                           hexString[hexStringIndex++], '\0'};
        data[dataIndex] = (uint16_t)strtoul(hexQuad, NULL, 16);
    }
}

/*
 * Host to big endian
 */
void htoBe32(uint32_t value, uint8_t* data)
{
    data[0] = (uint8_t)((value & 0xFF000000) >> 24);
    data[1] = (value & 0x00FF0000) >> 16;
    data[2] = (value & 0x0000FF00) >> 8;
    data[3] = (value & 0x000000FF);
}

void htoLe32(uint32_t value, uint8_t* data)
{
    data[0] = (value & 0x000000FF);
    data[1] = (value >> 8) & 0x000000FF;
    data[2] = (value >> 16) & 0x000000FF;
    data[3] = (uint8_t)((value >> 24) & 0x000000FF);
}

void htoBe16(uint16_t value, uint8_t* data)
{
    data[0] = (uint8_t)((value & 0xFF00) >> 8);
    data[1] = (uint8_t)(value & 0x00FF);
}

void hToLe16(uint16_t value, uint8_t* data)
{
    data[0] = (uint8_t)(value & 0x00FF);
    data[1] = (uint8_t)((value & 0xFF00) >> 8);
}

uint32_t beToH32(uint8_t* data)
{
    uint32_t value = 0;

    value |= (uint32_t)(data[0] << 24);
    value |= (uint32_t)(data[1] << 16);
    value |= (uint32_t)(data[2] << 8);
    value |= data[3];

    return value;
}

uint32_t leToH32(uint8_t* data)
{
    uint32_t value = 0;

    value |= (uint32_t)(data[3] << 24);
    value |= (uint32_t)(data[2] << 16);
    value |= (uint32_t)(data[1] << 8);
    value |= data[0];

    return value;
}

uint16_t beToH16(uint8_t* data)
{
    uint16_t value = 0;

    value |= data[0] << 8;
    value |= data[1];

    return value;
}

uint16_t leToH16(uint8_t* data)
{
    uint16_t value = 0;

    value |= data[1] << 8;
    value |= data[0];

    return value;
}

int16_t toInt16(int16_t data, uint8_t numBit)
{

    uint16_t mask;
    int16_t res = data;

    if (numBit <= 16)
    {
        mask = (uint16_t)(1 << ((uint16_t)numBit)) - 1;
        if (data > (mask >> 1))
        {
            // Value is negative
            res = (int16_t)(((uint16_t)data) | ((uint16_t)~mask));
        }
    }

    return res;
}

int32_t toInt32(int32_t data, uint8_t numBit)
{
    int32_t mask;
    int32_t res = data;

    if (numBit <= 32)
    {
        mask = (1 << numBit) - 1;
        if (data > (mask >> 1))
        {
            // Value is negative
            res = data | ~mask;
        }
    }

    return res;
}

uint16_t endian_reverse16(uint16_t val)
{
    return ((val & 0xFF) << 8) | ((val & 0xFF00) >> 8);
}

uint32_t endian_reverse32(uint32_t val)
{
    return ((val & 0xFF) << 24) | ((val & 0xFF00) << 8) | ((val & 0xFF0000) >> 8) | ((val & 0xFF000000) >> 24);
}

uint64_t endian_reverse64(uint64_t val)
{
    return ((((val) & 0xff00000000000000ull) >> 56) |
            (((val) & 0x00ff000000000000ull) >> 40) |
            (((val) & 0x0000ff0000000000ull) >> 24) |
            (((val) & 0x000000ff00000000ull) >> 8) |
            (((val) & 0x00000000ff000000ull) << 8) |
            (((val) & 0x0000000000ff0000ull) << 24) |
            (((val) & 0x000000000000ff00ull) << 40) |
            (((val) & 0x00000000000000ffull) << 56));
}

void endian_reverse_array_enc(uint8_t* dst, uint8_t* array, uint8_t sizeInBytes)
{
    uint8_t valueIndex = sizeInBytes;
    for (uint8_t dstIndex = 0; dstIndex < sizeInBytes; dstIndex++)
    {
        dst[dstIndex] = array[--valueIndex];
    }
}

void endian_reverse_array(uint8_t* array, uint8_t sizeInBytes)
{
    uint8_t endIndex = sizeInBytes - 1;
    uint8_t value;

    for (uint8_t startIndex = 0; startIndex < endIndex; startIndex++, endIndex--)
    {
        value = array[startIndex];
        array[startIndex] = array[endIndex];
        array[endIndex] = value;
    }
}
