// Copyright (c) 2021 Boreas Technologies All rights reserved.
//
// Permission is hereby granted, free of charge, to any person obtaining a copy
// of this software and associated documentation files (the "Software"), to deal
// in the Software without restriction, including without limitation the rights
// to use, copy, modify, merge, publish, distribute, sublicense, and/or sell
// copies of the Software, and to permit persons to whom the Software is
// furnished to do so, subject to the following conditions:
//
// The above copyright notice and this permission notice shall be included in all
// copies or substantial portions of the Software.
//
// THE SOFTWARE IS PROVIDED "AS IS", WITHOUT WARRANTY OF ANY KIND, EXPRESS OR
// IMPLIED, INCLUDING BUT NOT LIMITED TO THE WARRANTIES OF MERCHANTABILITY,
// FITNESS FOR A PARTICULAR PURPOSE AND NONINFRINGEMENT. IN NO EVENT SHALL THE
// AUTHORS OR COPYRIGHT HOLDERS BE LIABLE FOR ANY CLAIM, DAMAGES OR OTHER
// LIABILITY, WHETHER IN AN ACTION OF CONTRACT, TORT OR OTHERWISE, ARISING FROM,
// OUT OF OR IN CONNECTION WITH THE SOFTWARE OR THE USE OR OTHER DEALINGS IN THE
// SOFTWARE.
//

#include "circularBuffer.h"

#include "cmock.h"

STATIC_MOCK_INSTANCE(mock, CircularBuffer, instance,)

MOCK_C_FUNCTION(instance, CircularBuffer, CircularBufferCreate, (uint8_t * buf, size_t size), buf, size);

MOCK_C_FUNCTION(instance, void, CircularBufferFree, (CircularBuffer cBuf), cBuf);

MOCK_C_FUNCTION(instance, void, CircularBufferReset, (CircularBuffer cBuf), cBuf);

MOCK_C_FUNCTION(instance, size_t, CircularBufferGetCapacity, (CircularBuffer cBuf), cBuf);

MOCK_C_FUNCTION(instance, size_t, CircularBufferGetDataSize, (CircularBuffer cBuf), cBuf);

MOCK_C_FUNCTION(instance, size_t, CircularBufferEnqueue, (CircularBuffer cBuf, void * src, size_t length), cBuf, src,
                length);

MOCK_C_FUNCTION(instance, size_t, CircularBufferDequeue, (CircularBuffer cBuf, size_t length, void * dataOut), cBuf,
                length, dataOut);
