/*
 * All rights reserved, (c) 2023, This software was developed and is the property of BOREAS TECHNOLOGIES INC.
 * Any use, reproduction and modification of this source code must be in compliance with BOREAS TECHNOLOGIES INC.
 */

#include "boreasUtils/dataReader.h"

#include <string.h>

#include "boreasUtils/data.h"

static void setErrorFlag(DataReaderCtx* ctx)
{
    if (ctx)
    {
        ctx->error = true;
    }
}

static bool readHead(DataReaderCtx* ctx, void* dest, size_t size)
{
    bool res = false;

    if (ctx->tailIndex - ctx->headIndex >= size)
    {
        memcpy(dest, ctx->data + ctx->headIndex, size);
        ctx->headIndex += size;
        res = true;
    }
    else
    {
        setErrorFlag(ctx);
    }

    return res;
}

static bool readTail(DataReaderCtx* ctx, void* dest, size_t size)
{
    bool res = false;

    if (ctx->tailIndex - ctx->headIndex >= size)
    {
        ctx->tailIndex -= size;
        memcpy(dest, ctx->data + ctx->tailIndex, size);
        res = true;
    }
    else
    {
        setErrorFlag(ctx);
    }

    return res;
}

static bool readFrom(DataReaderCtx* ctx, void* dest, size_t size)
{
    if (ctx == NULL || dest == NULL)
    {
        return false;
    }

    if (ctx->readLocation == READER_READ_LOCATION_TAIL)
    {
        return readTail(ctx, dest, size);
    }

    return readHead(ctx, dest, size);
}

bool dataReaderInitCtx(DataReaderCtx* ctx, const uint8_t* data, size_t len)
{
    if (!ctx || (data == NULL && len > 0))
    {
        return false;
    }

    ctx->data = (uint8_t*) data;
    ctx->headIndex = 0;
    ctx->tailIndex = len;
    ctx->error = false;
    ctx->sourceEndianness = READER_ENDIANNESS_BIG;
    ctx->readLocation = READER_READ_LOCATION_HEAD;

    return true;
}

bool dataReaderSkip(DataReaderCtx* ctx, size_t len)
{
    if (ctx == NULL)
    {
        return false;
    }

    if (ctx->tailIndex - ctx->headIndex < len)
    {
        setErrorFlag(ctx);
        return false;
    }

    if (ctx->readLocation == READER_READ_LOCATION_TAIL)
    {
        ctx->tailIndex -= len;
    }
    else
    {
        ctx->headIndex += len;
    }

    return true;
}

bool dataReaderReadBool(DataReaderCtx* ctx, bool* dest)
{
    return readFrom(ctx, dest, sizeof(*dest));
}

bool dataReaderReadUint8(DataReaderCtx* ctx, uint8_t* dest)
{
    return readFrom(ctx, dest, sizeof(*dest));
}

bool dataReaderReadInt8(DataReaderCtx* ctx, int8_t* dest)
{
    return readFrom(ctx, dest, sizeof(*dest));
}

bool dataReaderReadUint16(DataReaderCtx* ctx, uint16_t* dest)
{
    bool res = readFrom(ctx, dest, sizeof(*dest));
    if (res)
    {
        if (ctx->sourceEndianness == READER_ENDIANNESS_LITTLE)
        {
            *dest = le16toh(*dest);
        }
        else if (ctx->sourceEndianness == READER_ENDIANNESS_BIG)
        {
            *dest = be16toh(*dest);
        }
    }
    return res;
}

bool dataReaderReadInt16(DataReaderCtx* ctx, int16_t* dest)
{
    bool res = readFrom(ctx, dest, sizeof(*dest));
    if (res)
    {
        if (ctx->sourceEndianness == READER_ENDIANNESS_LITTLE)
        {
            *dest = le16toh(*dest);
        }
        else if (ctx->sourceEndianness == READER_ENDIANNESS_BIG)
        {
            *dest = (int16_t)be16toh((uint16_t)*dest);
        }
    }
    return res;
}

bool dataReaderReadUint32(DataReaderCtx* ctx, uint32_t* dest)
{
    bool res = readFrom(ctx, dest, sizeof(*dest));
    if (res)
    {
        if (ctx->sourceEndianness == READER_ENDIANNESS_LITTLE)
        {
            *dest = le32toh(*dest);
        }
        else if (ctx->sourceEndianness == READER_ENDIANNESS_BIG)
        {
            *dest = be32toh(*dest);
        }
    }
    return res;
}

bool dataReaderReadInt32(DataReaderCtx* ctx, int32_t* dest)
{
    bool res = readFrom(ctx, dest, sizeof(*dest));
    if (res)
    {
        if (ctx->sourceEndianness == READER_ENDIANNESS_LITTLE)
        {
            *dest = le32toh(*dest);
        }
        else if (ctx->sourceEndianness == READER_ENDIANNESS_BIG)
        {
            *dest = (int32_t)be32toh((uint32_t)*dest);
        }
    }
    return res;
}

bool dataReaderReadString(DataReaderCtx* ctx, char* dest, size_t maxLen)
{
    if (ctx && ctx->readLocation == READER_READ_LOCATION_TAIL)
    {
        return false;
    }

    uint16_t len;
    bool res = dataReaderReadUint16(ctx, &len);
    res = res && (len < maxLen);
    if (res)
    {
        res = readFrom(ctx, dest, len);
        dest[len] = '\0';
    }
    return res;
}

bool dataReaderReadData(DataReaderCtx* ctx, void* dest, size_t len)
{
    return readFrom(ctx, dest, len);
}

bool dataReaderReadArraySize(DataReaderCtx* ctx, size_t* arraySize)
{
    uint16_t temp;
    bool res = dataReaderReadUint16(ctx, &temp);
    if (res && arraySize)
    {
        *arraySize = temp;
    }
    else
    {
        setErrorFlag(ctx);
    }
    return res;
}

size_t dataReaderGetSizeRemaining(DataReaderCtx* ctx)
{
    if (!ctx)
    {
        return 0;
    }

    return ctx->tailIndex - ctx->headIndex;
}

bool dataReaderIsEmpty(DataReaderCtx* ctx)
{
    return dataReaderGetSizeRemaining(ctx) == 0;
}

bool dataReaderIsSuccess(DataReaderCtx* ctx)
{
    return ctx != NULL && ctx->error == 0;
}

bool dataReaderSetEndianness(DataReaderCtx* ctx, ReaderEndianness endianness)
{
    if (ctx == NULL)
    {
        return false;
    }
    ctx->sourceEndianness = endianness;
    return true;
}

bool dataReaderSetReadLocation(DataReaderCtx* ctx, ReaderReadLocation readLocation)
{
    if (ctx == NULL)
    {
        return false;
    }

    ctx->readLocation = readLocation;

    return true;
}
