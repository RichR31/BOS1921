/*
 * All rights reserved, (c) 2023, This software was developed and is the property of BOREAS TECHNOLOGIES INC.
 * Any use, reproduction and modification of this source code must be in compliance with BOREAS TECHNOLOGIES INC.
*/

#pragma once

#include <stdint.h>
#include <string.h>
#include <stdbool.h>
#include "dataContext.h"

#ifdef __cplusplus
extern "C" {
#endif

typedef DataCtx DataWriterCtx;

#define INIT_WRITER_CTX(NAME, BUFFER, BUFFER_LEN)                               \
                              DataWriterCtx NAME = {0};                         \
                              DataWriterCtx* NAME##Ptr = &(NAME);                  \
                              do                                                \
                              {                                                 \
                                  dataWriterInitCtx(&(NAME), BUFFER, BUFFER_LEN); \
                              }                                                 \
                              while(false)

bool dataWriterInitCtx(DataWriterCtx* ctx, uint8_t* data, size_t len);

size_t dataWriterGetSize(DataWriterCtx* ctx);

size_t dataWriterGetSizeRemaining(DataWriterCtx* ctx);

bool dataWriterWriteBool(DataWriterCtx* ctx, bool value);

bool dataWriterWriteInt8(DataWriterCtx* ctx, int8_t value);

bool dataWriterWriteUint8(DataWriterCtx* ctx, uint8_t value);

bool dataWriterWriteUint16(DataWriterCtx* ctx, uint16_t value);

bool dataWriterWriteInt16(DataWriterCtx* ctx, int16_t value);

bool dataWriterWriteUint32(DataWriterCtx* ctx, uint32_t value);

bool dataWriterWriteInt32(DataWriterCtx* ctx, int32_t value);

bool dataWriterWriteString(DataWriterCtx* ctx, const char* value);

bool dataWriterWriteArraySize(DataWriterCtx* ctx, size_t value);

bool dataWriterWriteInto(DataWriterCtx* ctx, const uint8_t* value, size_t size);

uint8_t* dataWriterGetBufferAtIndex(const DataWriterCtx* ctx);

bool dataWriterIncreaseSizeWritten(DataWriterCtx* ctx, size_t value);

bool dataWriterIsSuccess(DataWriterCtx* ctx);

bool dataWriterSetEndianness(DataWriterCtx* ctx, WriterEndianness endianness);

bool dataWriterSetWriteLocation(DataWriterCtx* ctx, WriterWriteLocation writeLocation);

size_t dataWriterCopyFrom(DataCtx* dest, DataCtx* src, size_t size);

#ifdef __cplusplus
}
#endif
