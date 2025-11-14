//  CircularBuffer.c
//  Created by 罗亮富(Roen zxllf23@163.com) on 14-1-14.
//  Copyright (c) 2014年 All rights reserved.
#include <string.h>
#include "boreasUtils/circularBuffer.h"
#include "boreasUtils/mathUtils.h"

struct s_circularBuffer
{
    bool isFull;
    size_t size;
    size_t dataSize;
    size_t tailOffset;
    size_t headOffset;
    uint8_t* buffer;
};

static size_t computeDataSize(CircularBuffer cBuf)
{
    if (cBuf->isFull)
    {
        return cBuf->size;
    }
    else if (cBuf->headOffset <= cBuf->tailOffset)
    {
        return cBuf->tailOffset - cBuf->headOffset;
    }
    else
    {
        return (cBuf->size - cBuf->headOffset) + cBuf->tailOffset;
    }
}

static size_t computeAvailableSize(CircularBuffer cBuf)
{
    return cBuf->size - computeDataSize(cBuf);
}

static size_t computeDataSizeAtEnd(CircularBuffer cBuf)
{
    size_t frg1Len;

    if (cBuf->headOffset == cBuf->tailOffset)
    {
        frg1Len = cBuf->isFull ? cBuf->size - cBuf->headOffset : 0;
    }
    else if (cBuf->headOffset < cBuf->tailOffset)
    {
        frg1Len = cBuf->tailOffset - cBuf->headOffset;
    }
    else
    {
        frg1Len = cBuf->size - cBuf->headOffset;
    }

    return MIN(frg1Len, cBuf->dataSize);
}

CircularBuffer CircularBufferCreate(uint8_t* buf, size_t size)
{
    if (buf == NULL || size <= sizeof(struct s_circularBuffer))
    {
        return NULL;
    }

    CircularBuffer buffer = (CircularBuffer)buf;

    buffer->buffer = buf + sizeof(struct s_circularBuffer);
    buffer->size = size - sizeof(struct s_circularBuffer);

    CircularBufferReset(buffer);

    return buffer;
}

void CircularBufferReset(CircularBuffer cBuf)
{
    if (cBuf == NULL)
    {
        return;
    }

    cBuf->headOffset = 0;
    cBuf->tailOffset = 0;
    cBuf->dataSize = 0;
    cBuf->isFull = false;
}

size_t CircularBufferGetCapacity(CircularBuffer cBuf)
{
    if (cBuf == NULL)
    {
        return 0;
    }

    return cBuf->size;
}

size_t CircularBufferGetDataSize(CircularBuffer cBuf)
{
    if (cBuf == NULL)
    {
        return 0;
    }

    return cBuf->dataSize;
}

size_t CircularBufferGetAvailableSpace(CircularBuffer cBuf)
{
    if (cBuf == NULL)
    {
        return 0;
    }

    return computeAvailableSize(cBuf);
}

size_t CircularBufferEnqueue(CircularBuffer cBuf, void* src, size_t length)
{
    if (cBuf == NULL || src == NULL || length == 0)
    {
        return 0;
    }

    size_t writableLen = MIN(cBuf->size - cBuf->dataSize, length);

    if (cBuf->tailOffset + writableLen <= cBuf->size)
    {
        memcpy(&cBuf->buffer[cBuf->tailOffset], src, writableLen);
        cBuf->tailOffset += writableLen;
    }
    else
    {
        size_t frg1Len = cBuf->size - cBuf->tailOffset;
        memcpy(&cBuf->buffer[cBuf->tailOffset], src, frg1Len);
        cBuf->tailOffset += frg1Len;

        size_t frg2len = writableLen - frg1Len;

        if (frg2len)
        {
            memcpy(cBuf->buffer, src + frg1Len, frg2len);
            cBuf->tailOffset = frg2len;
        }
    }

    cBuf->isFull = cBuf->tailOffset == cBuf->headOffset;
    cBuf->dataSize = computeDataSize(cBuf);
    cBuf->isFull = cBuf->dataSize == cBuf->size;

    return writableLen;
}

size_t CircularBufferDequeue(CircularBuffer cBuf, size_t length, void* dataOut)
{
    if (cBuf == NULL || dataOut == NULL || length == 0 || cBuf->dataSize == 0)
    {
        return 0;
    }

    size_t rdLen = MIN(cBuf->dataSize, length);

    size_t frg1Len = MIN(computeDataSizeAtEnd(cBuf), rdLen);
    size_t frg2len = rdLen - frg1Len;

    memcpy(dataOut, &cBuf->buffer[cBuf->headOffset], frg1Len);
    cBuf->headOffset += frg1Len;

    if (frg2len)
    {
        memcpy(dataOut + frg1Len, cBuf->buffer, frg2len);
        cBuf->headOffset = frg2len;
    }

    if (cBuf->isFull)
    {
        cBuf->isFull = (rdLen == 0);
    }

    cBuf->dataSize = computeDataSize(cBuf);

    return rdLen;
}
