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


#include "gtest/gtest.h"

extern "C" {
#include "boreasUtils/circularBuffer.h"
}

using namespace testing;
using namespace std;

struct Header
{
    bool isFull;
    size_t size;
    size_t dataSize;
    size_t tailOffset;
    size_t headOffset;
    uint8_t* buffer;
};


#define CIRCULAR_BUFFER_HEADER_SIZE (sizeof (struct Header))

class BaseCircularBufferTest : public Test
{
public:
    BaseCircularBufferTest()
    {
    }
};


class EmptyCircularBufferTest : public Test
{

#define BUFFER_SIZE (10000)

public:
    EmptyCircularBufferTest()
    {
    }

protected:
    uint8_t* dataBuffer;
    size_t dataBufferSize;
    uint8_t* circularBufferDataPtr;

    size_t circularBufferDataSize;
    size_t circularBufferCapacity;

    CircularBuffer circularBufferInstance;

    void allocateBuffer(void)
    {
        dataBufferSize = BUFFER_SIZE;
        dataBuffer = (uint8_t*)malloc(dataBufferSize);
    }

    void freeBuffer(void)
    {
        free(dataBuffer);
    }

    void SetUp() override
    {
        allocateBuffer();

        circularBufferDataSize = 0;
        circularBufferCapacity = dataBufferSize - CIRCULAR_BUFFER_HEADER_SIZE;
        circularBufferDataPtr = dataBuffer + CIRCULAR_BUFFER_HEADER_SIZE;

        circularBufferInstance = CircularBufferCreate(dataBuffer, dataBufferSize);
    }

    void TearDown() override
    {
        freeBuffer();
    }

    uint8_t* createDataBuffer(size_t size)
    {
        uint8_t* buffer = (uint8_t*)malloc(size);

        uint8_t value = 0;
        for (size_t index = 0; index < size; index++)
        {
            buffer[index] = value++;
        }

        return buffer;
    }

    void assertCircularBufferDataValid(size_t index, size_t size, uint8_t initialExpectedValue)
    {
        uint8_t expectedValue = initialExpectedValue;
        while (size-- > 0)
        {
            ASSERT_EQ(circularBufferDataPtr[index++], expectedValue++);
        }
    }

    void assertDataBufferContentValid(uint8_t* dataBuffer, size_t size, size_t initialExpectedValue)
    {
        uint8_t expectedValue = initialExpectedValue;
        size_t bufferIndex = 0;

        while (size-- > 0)
        {
            ASSERT_EQ(dataBuffer[bufferIndex++], expectedValue++);
        }
    }

    void assertBufferSizeValid(size_t _dataSize)
    {
        ASSERT_EQ(CircularBufferGetCapacity(circularBufferInstance), circularBufferCapacity);
        ASSERT_EQ(CircularBufferGetDataSize(circularBufferInstance), _dataSize);
        ASSERT_EQ(CircularBufferGetAvailableSpace(circularBufferInstance), circularBufferCapacity - _dataSize);
    }
};

class FreeSpaceAtEndCircularBufferTest : public EmptyCircularBufferTest
{
#define EXPECTED_DATA_SIZE (9728) //256 * 38

public:
    FreeSpaceAtEndCircularBufferTest()
    {
    }

protected:
    void SetUp() override
    {
        EmptyCircularBufferTest::SetUp();

        circularBufferDataSize = EXPECTED_DATA_SIZE;
        uint8_t* data = createDataBuffer(circularBufferDataSize);

        ASSERT_EQ(CircularBufferEnqueue(circularBufferInstance, data, circularBufferDataSize), circularBufferDataSize);
        assertBufferSizeValid(circularBufferDataSize);
        assertCircularBufferDataValid(0, circularBufferDataSize, 0);

        free(data);
    }

    void TearDown() override
    {
        EmptyCircularBufferTest::TearDown();
    }
};

class FreeSpaceAtBeginAndEndCircularBufferTest : public FreeSpaceAtEndCircularBufferTest
{

public:
    FreeSpaceAtBeginAndEndCircularBufferTest()
    {

    }

protected:
    size_t headFreeSpaceSize = 256;

    void SetUp() override
    {
        FreeSpaceAtEndCircularBufferTest::SetUp();

        uint8_t dataRead[headFreeSpaceSize];

        ASSERT_EQ(CircularBufferDequeue(circularBufferInstance, headFreeSpaceSize, dataRead), headFreeSpaceSize);
        circularBufferDataSize -= headFreeSpaceSize;

        assertDataBufferContentValid(dataRead, 0, headFreeSpaceSize);
        assertBufferSizeValid(circularBufferDataSize);

        assertCircularBufferDataValid(headFreeSpaceSize, circularBufferDataSize, headFreeSpaceSize);
    }

    void TearDown() override
    {
        FreeSpaceAtEndCircularBufferTest::TearDown();
    }
};


class FullCircularBufferTest : public FreeSpaceAtBeginAndEndCircularBufferTest
{

public:
    FullCircularBufferTest()
    {

    }

protected:
    void SetUp() override
    {
        FreeSpaceAtBeginAndEndCircularBufferTest::SetUp();

        size_t availableSize = circularBufferCapacity - circularBufferDataSize;
        uint8_t* testData = createDataBuffer(availableSize);

        ASSERT_EQ(CircularBufferEnqueue(circularBufferInstance, testData, availableSize), availableSize);
        circularBufferDataSize += availableSize;

        assertBufferSizeValid(circularBufferDataSize);
    }

    void TearDown() override
    {
        FreeSpaceAtEndCircularBufferTest::TearDown();
    }
};


class FreeSpaceAtBeginWithOneByteRolloverCircularBufferTest : public FreeSpaceAtBeginAndEndCircularBufferTest
{

public:
    FreeSpaceAtBeginWithOneByteRolloverCircularBufferTest()
    {

    }

protected:
    void SetUp() override
    {
        FreeSpaceAtBeginAndEndCircularBufferTest::SetUp();

        size_t testDataSize = (circularBufferCapacity - (headFreeSpaceSize + circularBufferDataSize)) + 1;
        uint8_t* data = createDataBuffer(testDataSize);

        ASSERT_EQ(CircularBufferEnqueue(circularBufferInstance, data, testDataSize), testDataSize);

        circularBufferDataSize += testDataSize;
        assertBufferSizeValid(circularBufferDataSize);
        assertCircularBufferDataValid(headFreeSpaceSize, circularBufferDataSize - 1, 0);
        assertCircularBufferDataValid(0, 1, testDataSize - 1);

        free(data);
    }

    void TearDown() override
    {
        FreeSpaceAtEndCircularBufferTest::TearDown();
    }
};


TEST_F(BaseCircularBufferTest, creationFailWhenNullBuffer)
{
    ASSERT_TRUE(CircularBufferCreate(NULL, 10) == NULL);
}

TEST_F(BaseCircularBufferTest, creationFailWhenSizeIsZero)
{
    uint8_t buffer[10];

    ASSERT_TRUE(CircularBufferCreate(buffer, 0) == NULL);
}

TEST_F(BaseCircularBufferTest, creationFailWhenBufferSizeTooSmall)
{
    uint8_t buffer[10];

    ASSERT_TRUE(CircularBufferCreate(buffer, 10) == NULL);
}

TEST_F(BaseCircularBufferTest, getCapacityOnNullInstance)
{
    ASSERT_EQ(CircularBufferGetCapacity(NULL), 0);
}

TEST_F(BaseCircularBufferTest, enqueuOnNullInstance)
{
    uint8_t data[100];

    ASSERT_EQ(CircularBufferEnqueue(NULL, data, 100), 0);
}

TEST_F(BaseCircularBufferTest, dequeuOnNullInstance)
{
    uint8_t data[100];

    ASSERT_EQ(CircularBufferDequeue(NULL, 100, data), 0);
}

TEST_F(BaseCircularBufferTest, getAvailableSpaceOnNullInstance)
{
    ASSERT_EQ(CircularBufferGetAvailableSpace(NULL), 0);
}

TEST_F(BaseCircularBufferTest, getDataSizeOnNullInstance)
{
    ASSERT_EQ(CircularBufferGetDataSize(NULL), 0);
}

TEST_F(BaseCircularBufferTest, resetOnNullInstance)
{
    CircularBufferReset(NULL);
}

TEST_F(EmptyCircularBufferTest, creationSucceed)
{
    ASSERT_TRUE(circularBufferInstance != NULL);
}

TEST_F(EmptyCircularBufferTest, getCapacity)
{
    ASSERT_EQ(CircularBufferGetCapacity(circularBufferInstance), circularBufferCapacity);
}

TEST_F(EmptyCircularBufferTest, getDataSize)
{
    ASSERT_EQ(CircularBufferGetDataSize(circularBufferInstance), 0);
}

TEST_F(EmptyCircularBufferTest, getAvailableSpace)
{
    ASSERT_EQ(CircularBufferGetAvailableSpace(circularBufferInstance), circularBufferCapacity);
}

TEST_F(EmptyCircularBufferTest, dequeue)
{
    uint8_t data[100];

    ASSERT_EQ(CircularBufferDequeue(circularBufferInstance, 100, data), 0);
}

TEST_F(EmptyCircularBufferTest, enqueueReturnsWithNullSrcBuffer)
{
    ASSERT_EQ(CircularBufferDequeue(circularBufferInstance, 100, NULL), 0);
}

TEST_F(EmptyCircularBufferTest, enqueueReturnsWithLengthOfZero)
{
    uint8_t data[100];

    ASSERT_EQ(CircularBufferDequeue(circularBufferInstance, 0, data), 0);
}

TEST_F(EmptyCircularBufferTest, enqueueOverCapacity)
{
    size_t availableSpace = CircularBufferGetAvailableSpace(circularBufferInstance);
    size_t capacity = CircularBufferGetCapacity(circularBufferInstance);
    size_t dataSize = availableSpace + 10;

    uint8_t* data = createDataBuffer(dataSize);
    capacity++;

    ASSERT_EQ(CircularBufferEnqueue(circularBufferInstance, data, dataSize), availableSpace);

    assertBufferSizeValid(availableSpace);
    assertCircularBufferDataValid(0, availableSpace, 0);

    free(data);
}

TEST_F(EmptyCircularBufferTest, singleEnqueue)
{
    size_t dataSize = 1000;
    uint8_t* data = createDataBuffer(dataSize);

    ASSERT_EQ(CircularBufferEnqueue(circularBufferInstance, data, dataSize), dataSize);

    assertBufferSizeValid(dataSize);
    assertCircularBufferDataValid(0, dataSize, 0);

    free(data);
}

TEST_F(EmptyCircularBufferTest, multipleEnqueue)
{
    size_t dataSize1 = 1000;
    size_t dataSize2 = 500;
    size_t dataSize3 = 250;

    uint8_t* data1 = createDataBuffer(dataSize1);
    uint8_t* data2 = createDataBuffer(dataSize2);
    uint8_t* data3 = createDataBuffer(dataSize3);

    ASSERT_EQ(CircularBufferEnqueue(circularBufferInstance, data1, dataSize1), dataSize1);
    assertBufferSizeValid(dataSize1);

    ASSERT_EQ(CircularBufferEnqueue(circularBufferInstance, data2, dataSize2), dataSize2);
    assertBufferSizeValid(dataSize1 + dataSize2);

    ASSERT_EQ(CircularBufferEnqueue(circularBufferInstance, data3, dataSize3), dataSize3);
    assertBufferSizeValid(dataSize1 + dataSize2 + dataSize3);

    assertCircularBufferDataValid(0, dataSize1, 0);
    assertCircularBufferDataValid(dataSize1, dataSize2, 0);
    assertCircularBufferDataValid(dataSize1 + dataSize2, dataSize3, 0);

    free(data1);
    free(data2);
    free(data3);
}

TEST_F(FreeSpaceAtEndCircularBufferTest, reset)
{
    CircularBufferReset(circularBufferInstance);

    assertBufferSizeValid(0);
}

TEST_F(FreeSpaceAtEndCircularBufferTest, enqueueUntilFull)
{
    size_t testDataSize = circularBufferCapacity - circularBufferDataSize;
    uint8_t* testData = createDataBuffer(testDataSize);

    ASSERT_EQ(CircularBufferEnqueue(circularBufferInstance, testData, testDataSize), testDataSize);

    assertBufferSizeValid(circularBufferDataSize + testDataSize);
    assertCircularBufferDataValid(0, circularBufferDataSize, 0);
    assertCircularBufferDataValid(circularBufferDataSize, testDataSize, 0);
}

TEST_F(FreeSpaceAtEndCircularBufferTest, enqueueOverCapacity)
{
    size_t expectedWrittenSize = circularBufferCapacity - circularBufferDataSize;
    size_t testDataSize = expectedWrittenSize + 10;
    uint8_t* testData = createDataBuffer(testDataSize);

    ASSERT_EQ(CircularBufferEnqueue(circularBufferInstance, testData, testDataSize), expectedWrittenSize);

    assertBufferSizeValid(circularBufferDataSize + expectedWrittenSize);
    assertCircularBufferDataValid(0, circularBufferDataSize, 0);
    assertCircularBufferDataValid(circularBufferDataSize, expectedWrittenSize, 0);
}

TEST_F(FreeSpaceAtEndCircularBufferTest, dequeueFailWhenNullDstBuffer)
{
    ASSERT_EQ(CircularBufferDequeue(circularBufferInstance, 100, NULL), 0);
}

TEST_F(FreeSpaceAtEndCircularBufferTest, dequeueWhenSizeEqualZero)
{
    size_t testDataSize = circularBufferDataSize;
    uint8_t testData[testDataSize];

    ASSERT_EQ(CircularBufferDequeue(circularBufferInstance, 0, testData), 0);
}

TEST_F(FreeSpaceAtEndCircularBufferTest, singleDequeueUntilEmpty)
{
    size_t testDataSize = circularBufferDataSize;
    uint8_t testData[testDataSize];

    ASSERT_EQ(CircularBufferDequeue(circularBufferInstance, testDataSize, testData), testDataSize);

    assertBufferSizeValid(0);
    assertDataBufferContentValid(testData, 0, circularBufferDataSize);
}

TEST_F(FreeSpaceAtEndCircularBufferTest, multipleDequeueUntilEmpty)
{
    size_t testDataSize1 = 1000;
    uint8_t testData1[testDataSize1];

    size_t testDataSize2 = 2000;
    uint8_t testData2[testDataSize2];

    size_t testDataSize3 = circularBufferDataSize - testDataSize1 - testDataSize2;
    uint8_t testData3[testDataSize3];

    ASSERT_EQ(CircularBufferDequeue(circularBufferInstance, testDataSize1, testData1), testDataSize1);
    assertBufferSizeValid(testDataSize2 + testDataSize3);

    ASSERT_EQ(CircularBufferDequeue(circularBufferInstance, testDataSize2, testData2), testDataSize2);
    assertBufferSizeValid(testDataSize3);

    ASSERT_EQ(CircularBufferDequeue(circularBufferInstance, testDataSize3, testData3), testDataSize3);
    assertBufferSizeValid(0);

    assertDataBufferContentValid(testData1, testDataSize1, 0);
    assertDataBufferContentValid(testData2, testDataSize2, testDataSize1);
    assertDataBufferContentValid(testData3, testDataSize3, testDataSize1 + testDataSize2);
}

TEST_F(FreeSpaceAtEndCircularBufferTest, dequeueOverDataSize)
{
    size_t testDataSize = circularBufferDataSize + 10;
    uint8_t testData[testDataSize];

    ASSERT_EQ(CircularBufferDequeue(circularBufferInstance, testDataSize, testData), circularBufferDataSize);

    assertBufferSizeValid(0);
    assertDataBufferContentValid(testData, 0, circularBufferDataSize);
}

TEST_F(FreeSpaceAtBeginAndEndCircularBufferTest, enqueueWithRolloverOfOneByte)
{
    size_t testDataSize = (circularBufferCapacity - (headFreeSpaceSize + circularBufferDataSize)) + 1;
    uint8_t* testData = createDataBuffer(testDataSize);

    ASSERT_EQ(CircularBufferEnqueue(circularBufferInstance, testData, testDataSize), testDataSize);

    assertBufferSizeValid(circularBufferDataSize + testDataSize);

    assertCircularBufferDataValid(headFreeSpaceSize + circularBufferDataSize, testDataSize - 1,
                                  headFreeSpaceSize + circularBufferDataSize);
    assertCircularBufferDataValid(0, 1, testDataSize - 1);

    free(testData);
}

TEST_F(FreeSpaceAtBeginAndEndCircularBufferTest, enqueueWithRolloverUntilFull)
{
    size_t testDataSize = circularBufferCapacity - circularBufferDataSize;
    uint8_t* testData = createDataBuffer(testDataSize);

    ASSERT_EQ(CircularBufferEnqueue(circularBufferInstance, testData, testDataSize), testDataSize);

    assertBufferSizeValid(circularBufferCapacity);
    assertCircularBufferDataValid(headFreeSpaceSize, circularBufferDataSize, headFreeSpaceSize);
}

TEST_F(FreeSpaceAtBeginWithOneByteRolloverCircularBufferTest, dequeueUntilBufferEnd)
{
    size_t testDataSize = circularBufferDataSize - 1;
    uint8_t testData[testDataSize];

    ASSERT_EQ(CircularBufferDequeue(circularBufferInstance, testDataSize, testData), testDataSize);

    assertBufferSizeValid(circularBufferDataSize - testDataSize);
    assertDataBufferContentValid(testData, 0, testDataSize);

    ASSERT_EQ(CircularBufferDequeue(circularBufferInstance, 1, testData), 1);
}

TEST_F(FullCircularBufferTest, dequeueAndComputeValidDataSize)
{
    size_t testDataSize = 10;
    uint8_t testData[testDataSize];

    ASSERT_EQ(CircularBufferDequeue(circularBufferInstance, testDataSize, testData), testDataSize);

    assertBufferSizeValid(circularBufferDataSize - testDataSize);
}
