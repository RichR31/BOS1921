/*
 * All rights reserved, (c) 2023, This software was developed and is the property of BOREAS TECHNOLOGIES INC.
 * Any use, reproduction and modification of this source code must be in compliance with BOREAS TECHNOLOGIES INC.
*/

#pragma once
#include "gmock/gmock.h"

extern "C" {

    #include "boreasUtils/circularBuffer.h"

    struct s_circularBuffer
    {
    };
}

using namespace testing;


namespace mock
{

    class CircularBuffer
    {
    public:
        CircularBuffer();
        ~CircularBuffer();

        MOCK_METHOD(::CircularBuffer, CircularBufferCreate, (uint8_t * buf, size_t size));
        MOCK_METHOD(void, CircularBufferFree, (::CircularBuffer));
        MOCK_METHOD(void, CircularBufferReset, (::CircularBuffer));
        MOCK_METHOD(size_t, CircularBufferGetCapacity, (::CircularBuffer));
        MOCK_METHOD(size_t, CircularBufferGetDataSize, (::CircularBuffer));
        MOCK_METHOD(size_t, CircularBufferEnqueue, (::CircularBuffer, void *, size_t));
        MOCK_METHOD(size_t, CircularBufferDequeue, (::CircularBuffer, size_t, void *));
    };
}