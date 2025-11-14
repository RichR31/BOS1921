/*
 * All rights reserved, (c) 2023, This software was developed and is the property of BOREAS TECHNOLOGIES INC.
 * Any use, reproduction and modification of this source code must be in compliance with BOREAS TECHNOLOGIES INC.
*/

#include <stdio.h>

#include "boreasUtils/data.h"
#include "boreasUtils/dataWriter.h"
#include "boreasUtils/dataReader.h"

static bool writeHead(DataWriterCtx* ctx, void* value, size_t size)
{
    const bool res = ctx->headIndex >= size;

    if (res)
    {
        ctx->headIndex -= size;
        memcpy(ctx->data + ctx->headIndex, value, size);
    }

    if (!res)
    {
        ctx->error = true;
    }

    return res;
}

static bool writeTail(DataWriterCtx* ctx, void* value, size_t size)
{
    const bool res = ctx->tailIndex + size <= ctx->maxLen;

    if (res)
    {
        memcpy(ctx->data + ctx->tailIndex, value, size);
        ctx->tailIndex += size;
    }

    if (!res)
    {
        ctx->error = true;
    }

    return res;
}

static bool writeInto(DataWriterCtx* ctx, void* value, size_t size)
{
    if (ctx == NULL)
    {
        return false;
    }

    bool res = false;

    if (ctx->writeLocation == WRITER_WRITE_LOCATION_HEAD)
    {
        res = writeHead(ctx, value, size);
    }
    else
    {
        res = writeTail(ctx, value, size);
    }

    return res;
}

bool dataWriterInitCtx(DataWriterCtx* ctx, uint8_t* data, size_t len)
{
    if (!ctx || !data)
    {
        return false;
    }

    ctx->data = data;
    ctx->maxLen = len;
    ctx->headIndex = 0;
    ctx->tailIndex = 0;
    ctx->error = false;
    ctx->targetEndianness = WRITER_ENDIANNESS_BIG;
    ctx->writeLocation = WRITER_WRITE_LOCATION_TAIL;

    return true;
}

size_t dataWriterGetSize(DataWriterCtx* ctx)
{
    return ctx ? ctx->tailIndex - ctx->headIndex : 0;
}

size_t dataWriterGetSizeRemaining(DataWriterCtx* ctx)
{
    if (ctx == NULL)
    {
        return 0;
    }

    if (ctx->writeLocation == WRITER_WRITE_LOCATION_HEAD)
    {
        return ctx->headIndex;
    }

    return ctx->maxLen - ctx->tailIndex;
}

bool dataWriterWriteInt8(DataWriterCtx* ctx, int8_t value)
{
    return writeInto(ctx, &value, sizeof(value));
}

bool dataWriterWriteUint8(DataWriterCtx* ctx, uint8_t value)
{
    return writeInto(ctx, &value, sizeof(value));
}

bool dataWriterWriteBool(DataWriterCtx* ctx, bool value)
{
    return dataWriterWriteUint8(ctx, value ? 1 : 0);
}

bool dataWriterWriteUint16(DataWriterCtx* ctx, uint16_t value)
{
    if (ctx)
    {
        if (ctx->targetEndianness == WRITER_ENDIANNESS_LITTLE)
        {
            value = htole16(value);
        }
        else if (ctx->targetEndianness == WRITER_ENDIANNESS_BIG)
        {
            value = htobe16(value);
        }
        return writeInto(ctx, &value, sizeof(value));
    }
    return false;
}

bool dataWriterWriteInt16(DataWriterCtx* ctx, int16_t value)
{
    if (ctx)
    {
        if (ctx->targetEndianness == WRITER_ENDIANNESS_LITTLE)
        {
            value = htole16(value);
        }
        else if (ctx->targetEndianness == WRITER_ENDIANNESS_BIG)
        {
            value = (int16_t)htobe16((uint16_t)value);
        }
        return writeInto(ctx, &value, sizeof(value));
    }
    return false;
}

bool dataWriterWriteUint32(DataWriterCtx* ctx, uint32_t value)
{
    if (ctx)
    {
        if (ctx->targetEndianness == WRITER_ENDIANNESS_LITTLE)
        {
            value = htole32(value);
        }
        else if (ctx->targetEndianness == WRITER_ENDIANNESS_BIG)
        {
            value = htobe32(value);
        }
        return writeInto(ctx, &value, sizeof(value));
    }
    return false;
}

bool dataWriterWriteInt32(DataWriterCtx* ctx, int32_t value)
{
    if (ctx)
    {
        if (ctx->targetEndianness == WRITER_ENDIANNESS_LITTLE)
        {
            value = htole32(value);
        }
        else if (ctx->targetEndianness == WRITER_ENDIANNESS_BIG)
        {
            value = (int32_t)htobe32((uint32_t)value);
        }
        return writeInto(ctx, &value, sizeof(value));
    }

    return false;
}

bool dataWriterWriteString(DataWriterCtx* ctx, const char* value)
{
    if (ctx == NULL)
    {
        return false;
    }

    if (value)
    {
        size_t len = strlen(value);
        bool res = dataWriterGetSizeRemaining(ctx) >= (len + sizeof(uint16_t));

        if (ctx->writeLocation == WRITER_WRITE_LOCATION_HEAD)
        {
            res = res && writeInto(ctx, (void*)value, len);
            res = res && dataWriterWriteArraySize(ctx, len);
        }
        else
        {
            res = res && dataWriterWriteArraySize(ctx, len);
            res = res && writeInto(ctx, (void*)value, len);
        }

        return res;
    }
    return false;
}

bool dataWriterWriteInto(DataWriterCtx* ctx, const uint8_t* value, size_t size)
{
    return writeInto(ctx, (void*)value, size);
}

bool dataWriterIncreaseSizeWritten(DataWriterCtx* ctx, size_t size)
{
    if (ctx == NULL)
    {
        return false;
    }

    bool res = false;

    if (ctx->writeLocation == WRITER_WRITE_LOCATION_HEAD)
    {
        if (ctx->headIndex + size <= ctx->maxLen)
        {
            ctx->headIndex += size;
            res = true;
        }
    }
    else
    {
        if (ctx->tailIndex + size <= ctx->maxLen)
        {
            ctx->tailIndex += size;
            res = true;
        }
    }

    return res;
}

bool dataWriterWriteArraySize(DataWriterCtx* ctx, size_t arraySize)
{
    if (arraySize > UINT16_MAX)
    {
        ctx->error = true;
        return false;
    }
    return dataWriterWriteUint16(ctx, (uint16_t)arraySize);
}

bool dataWriterIsSuccess(DataWriterCtx* ctx)
{
    return ctx != NULL && ctx->error == 0;
}

uint8_t* dataWriterGetBufferAtIndex(const DataWriterCtx* ctx)
{
    if (ctx == NULL)
    {
        return NULL;
    }

    if (ctx->writeLocation == WRITER_WRITE_LOCATION_HEAD)
    {
        return ctx->data + ctx->headIndex;
    }

    return ctx->data + ctx->tailIndex;
}

bool dataWriterSetEndianness(DataWriterCtx* ctx, WriterEndianness endianness)
{
    if (ctx == NULL)
    {
        return false;
    }

    ctx->targetEndianness = endianness;

    return true;
}

bool dataWriterSetWriteLocation(DataWriterCtx* ctx, WriterWriteLocation writeLocation)
{
    if (ctx == NULL)
    {
        return false;
    }

    ctx->writeLocation = writeLocation;

    return true;
}

size_t dataWriterCopyFrom(DataCtx* dest, DataCtx* src, size_t size)
{
    if (dest == NULL || src == NULL)
    {
        return 0;
    }

    size_t destSize = dataWriterGetSizeRemaining(dest);
    size_t srcSize = dataReaderGetSizeRemaining(src);
    size_t minSize = destSize < srcSize ? destSize : srcSize;

    if (minSize < size)
    {
        size = minSize;
    }

    if (src->readLocation == READER_READ_LOCATION_TAIL)
    {
        src->tailIndex -= size;
        if (!dataWriterWriteInto(dest, src->data + src->tailIndex, size))
        {
            src->tailIndex += size;
            size = 0;
        }
    }
    else
    {
        if (dataWriterWriteInto(dest, src->data + src->headIndex, size))
        {
            src->headIndex += size;
        }
        else
        {
            size = 0;
        }
    }

    return size;
}