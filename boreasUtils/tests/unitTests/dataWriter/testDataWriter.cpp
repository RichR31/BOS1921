// Copyright (c) 2022 Boreas Technologies All rights reserved.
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
#include "boreasUtils/dataWriter.h"
#include "boreasUtils/dataReader.h"
}

using namespace testing;
using namespace std;


class DataWriterBaseTest : public Test
{
public:
    uint8_t buffer[10];
    DataWriterCtx writeCtx;

    DataWriterBaseTest()
    {

    }
};

class DataWriterOversizeBufferTest : public Test
{
public:
    uint8_t buffer[1024 * 1024];
    DataWriterCtx writeCtx;

    DataWriterOversizeBufferTest()
    {
        dataWriterInitCtx(&writeCtx, buffer, sizeof(buffer));
    }
};

class DataWriterEmptyTest : public DataWriterBaseTest
{
public:
    DataWriterEmptyTest()
    {
        dataWriterInitCtx(&writeCtx, buffer, sizeof(buffer));
    }
};

class DataWriterLittleEndianTest : public DataWriterEmptyTest
{
public:
    DataWriterLittleEndianTest()
    {
    }

    void SetUp() override
    {
        DataWriterEmptyTest::SetUp();
        dataWriterSetEndianness(&writeCtx, WRITER_ENDIANNESS_LITTLE);
    }
};

class DataWriterToHeadLittleEndianTest : public DataWriterLittleEndianTest
{
public:
    DataWriterToHeadLittleEndianTest()
    {
    }

    void SetUp() override
    {
        DataWriterLittleEndianTest::SetUp();
        dataWriterSetWriteLocation(&writeCtx, WRITER_WRITE_LOCATION_HEAD);
        writeCtx.headIndex = 10;
        writeCtx.tailIndex = 10;
    }
};


class DataWriterBigEndianTest : public DataWriterEmptyTest
{
public:
    DataWriterBigEndianTest()
    {

    }

    void SetUp() override
    {
        DataWriterEmptyTest::SetUp();
        dataWriterSetEndianness(&writeCtx, WRITER_ENDIANNESS_BIG);
    }
};

class DataWriterToHeadBigEndianTest : public DataWriterBigEndianTest
{
public:
    DataWriterToHeadBigEndianTest()
    {

    }

    void SetUp() override
    {
        DataWriterBigEndianTest::SetUp();
        dataWriterSetWriteLocation(&writeCtx, WRITER_WRITE_LOCATION_HEAD);
        writeCtx.headIndex = 10;
        writeCtx.tailIndex = 10;
    }
};

class DataWriterFullTest : public DataWriterBigEndianTest
{
public:
    uint8_t data[10] = {0x00, 0x01, 0x02, 0x03, 0x04, 0x05, 0x06, 0x07, 0x08, 0x09};

    DataWriterFullTest()
    {

    }

    void SetUp() override
    {
        DataWriterBigEndianTest::SetUp();
        dataWriterWriteInto(&writeCtx, data, sizeof(data));
    }
};

class DataWriterToHeadFullTest : public DataWriterFullTest
{
public:
    uint8_t data[10] = {0x00, 0x01, 0x02, 0x03, 0x04, 0x05, 0x06, 0x07, 0x08, 0x09};

    DataWriterToHeadFullTest()
    {

    }

    void SetUp() override
    {
        writeCtx.headIndex = 10;
        writeCtx.tailIndex = 10;
        dataWriterSetWriteLocation(&writeCtx, WRITER_WRITE_LOCATION_HEAD);
        DataWriterFullTest::SetUp();
    }
};

class DataWriterCopyBaseTest: public Test
{
public:
    uint8_t bufferA[10] = {0x00, 0x01, 0x02, 0x03, 0x04, 0x05, 0x06, 0x07, 0x08, 0x09};
    uint8_t bufferB[5] = {0x04, 0x03, 0x02, 0x01, 0x00};
    DataCtx destCxt;
    DataCtx srcCxt;

    DataWriterCopyBaseTest()
    {

    }
};

TEST_F(DataWriterBaseTest, dataWriterInitCtxWithNullContext)
{
    uint8_t buffer[10];
    EXPECT_FALSE(dataWriterInitCtx(nullptr, buffer, sizeof(buffer)));
}

TEST_F(DataWriterBaseTest, dataWriterInitCtxWithNullNuffer)
{
    EXPECT_NO_FATAL_FAILURE(dataWriterInitCtx(&writeCtx, nullptr, 0));
}


TEST_F(DataWriterBaseTest, dataWriterGetSizeWithNullContext)
{
    EXPECT_EQ(dataWriterGetSize(nullptr), 0);
}

TEST_F(DataWriterBaseTest, dataWriterGetRemainingSizeWithNullContext)
{
    EXPECT_EQ(dataWriterGetSizeRemaining(nullptr), 0);
}

TEST_F(DataWriterBaseTest, dataWriterWriteBoolWithNullContext)
{
    EXPECT_EQ(dataWriterWriteBool(nullptr, true), false);
}

TEST_F(DataWriterBaseTest, dataWriterWriteWriteInt16WithNullContext)
{
    EXPECT_EQ(dataWriterWriteInt16(NULL, 0), false);
}

TEST_F(DataWriterBaseTest, dataWriterWriteUint32WithNullContext)
{
    EXPECT_EQ(dataWriterWriteUint32(nullptr, 0), false);
}

TEST_F(DataWriterBaseTest, dataWriterWriteInt32WithNullContext)
{
    EXPECT_EQ(dataWriterWriteInt32(nullptr, 0), false);
}

TEST_F(DataWriterBaseTest, dataWriterWriteStringWithNullContext)
{
    EXPECT_EQ(dataWriterWriteString(nullptr, "test"), false);
}

TEST_F(DataWriterBaseTest, dataWriterWriteIntoWithUnititializedContext)
{
    uint8_t buffer[10] = {0};
    EXPECT_EQ(dataWriterWriteInto(nullptr, buffer, sizeof(buffer)), false);
}

TEST_F(DataWriterBaseTest, dataWriterIncreaseSizeWrittenWithNullContext)
{
    EXPECT_EQ(dataWriterIncreaseSizeWritten(NULL, 10), false);
}

TEST_F(DataWriterBaseTest, dataWriterWriteArraySizeWithNullContext)
{
    EXPECT_EQ(dataWriterWriteArraySize(nullptr, 10), false);
}

TEST_F(DataWriterBaseTest, dataWriterIsSuccessWithNullContext)
{
    EXPECT_EQ(dataWriterIsSuccess(nullptr), false);
}

TEST_F(DataWriterBaseTest, dataWriterGetBufferAtIndexWithNullContext)
{
    EXPECT_EQ(dataWriterGetBufferAtIndex(nullptr), nullptr);
}

TEST_F(DataWriterBaseTest, dataWriterSetEndiannessWithNullContext)
{
    EXPECT_EQ(dataWriterSetEndianness(nullptr, WRITER_ENDIANNESS_LITTLE), false);
}

TEST_F(DataWriterEmptyTest, dataWriterWriteUint8WhenEmpty)
{
    EXPECT_EQ(dataWriterWriteUint8(&writeCtx, 0x01), true);
    EXPECT_EQ(dataWriterGetSize(&writeCtx), 1);
    EXPECT_EQ(buffer[0], 0x01);
}


TEST_F(DataWriterEmptyTest, dataWriterWriteTrueWhenEmpty)
{
    EXPECT_EQ(dataWriterWriteBool(&writeCtx, true), true);
    EXPECT_EQ(dataWriterGetSize(&writeCtx), 1);
    EXPECT_EQ(buffer[0], 0x01);
}

TEST_F(DataWriterEmptyTest, dataWriterWriteFalseWhenEmpty)
{
    EXPECT_EQ(dataWriterWriteBool(&writeCtx, false), true);
    EXPECT_EQ(dataWriterGetSize(&writeCtx), 1);
    EXPECT_EQ(buffer[0], 0x00);
}

TEST_F(DataWriterEmptyTest, dataWriterGetSizeWhenEmpty)
{
    EXPECT_EQ(dataWriterGetSize(&writeCtx), 0);
}

TEST_F(DataWriterEmptyTest, dataWriterGetSizeRemainingWhenEmpty)
{
    EXPECT_EQ(dataWriterGetSizeRemaining(&writeCtx), sizeof(buffer));
}

TEST_F(DataWriterEmptyTest, dataWriterGetBufferAtIndexWhenEmpty)
{
    EXPECT_EQ(dataWriterGetBufferAtIndex(&writeCtx), buffer);
}

TEST_F(DataWriterEmptyTest, dataWriterIsSuccessWhenEmpty)
{
    EXPECT_EQ(dataWriterIsSuccess(&writeCtx), true);
}

TEST_F(DataWriterEmptyTest, dataWriterIncreaseSizeWrittenOfZero)
{
    EXPECT_EQ(dataWriterIncreaseSizeWritten(&writeCtx, 0), true);
    EXPECT_EQ(dataWriterGetSize(&writeCtx), 0);
    EXPECT_EQ(dataWriterGetSizeRemaining(&writeCtx), sizeof(buffer));
    EXPECT_EQ(dataWriterGetBufferAtIndex(&writeCtx), &buffer[0]);
}

TEST_F(DataWriterEmptyTest, dataWriterIncreaseSizeWrittenOfOne)
{
    EXPECT_EQ(dataWriterIncreaseSizeWritten(&writeCtx, 1), true);
    EXPECT_EQ(dataWriterGetSize(&writeCtx), 1);
    EXPECT_EQ(dataWriterGetSizeRemaining(&writeCtx), sizeof(buffer) - 1);
    EXPECT_EQ(dataWriterGetBufferAtIndex(&writeCtx), &buffer[1]);
}

TEST_F(DataWriterEmptyTest, dataWriterIncreaseSizeWrittenUntilFull)
{
    EXPECT_EQ(dataWriterIncreaseSizeWritten(&writeCtx, sizeof(buffer)), true);
    EXPECT_EQ(dataWriterGetSize(&writeCtx), sizeof(buffer));
    EXPECT_EQ(dataWriterGetSizeRemaining(&writeCtx), 0);
    EXPECT_EQ(dataWriterGetBufferAtIndex(&writeCtx), &buffer[sizeof(buffer)]);
}

TEST_F(DataWriterEmptyTest, dataWriterIncreaseSizeWrittenUntilOverflow)
{
    EXPECT_EQ(dataWriterIncreaseSizeWritten(&writeCtx, sizeof(buffer) + 1), false);
    EXPECT_EQ(dataWriterGetSize(&writeCtx), 0);
    EXPECT_EQ(dataWriterGetSizeRemaining(&writeCtx), sizeof(buffer));
    EXPECT_EQ(dataWriterGetBufferAtIndex(&writeCtx), &buffer[0]);
}

TEST_F(DataWriterEmptyTest, dataWriterWriteStringWithNullString)
{
    EXPECT_EQ(dataWriterWriteString(&writeCtx, nullptr), false);
    EXPECT_EQ(dataWriterGetSize(&writeCtx), 0);
    EXPECT_EQ(dataWriterGetSizeRemaining(&writeCtx), sizeof(buffer));
    EXPECT_EQ(dataWriterGetBufferAtIndex(&writeCtx), &buffer[0]);
}

TEST_F(DataWriterEmptyTest, dataWriterWriteStringUntilOverflow)
{
    EXPECT_EQ(dataWriterWriteString(&writeCtx, "0123456789"), false);
    EXPECT_EQ(dataWriterGetSize(&writeCtx), 0);
    EXPECT_EQ(dataWriterGetSizeRemaining(&writeCtx), sizeof(buffer));
    EXPECT_EQ(dataWriterGetBufferAtIndex(&writeCtx), &buffer[0]);
}

TEST_F(DataWriterBigEndianTest, dataWriterWriteUint16)
{
    EXPECT_EQ(dataWriterWriteUint16(&writeCtx, 0x0102), true);
    EXPECT_EQ(dataWriterGetSize(&writeCtx), 2);
    EXPECT_EQ(dataWriterGetSizeRemaining(&writeCtx), sizeof(buffer) - 2);
    EXPECT_EQ(buffer[0], 0x01);
    EXPECT_EQ(buffer[1], 0x02);
    EXPECT_EQ(dataWriterGetBufferAtIndex(&writeCtx), &buffer[2]);
}

TEST_F(DataWriterBigEndianTest, dataWriterWriteInt16)
{
    EXPECT_EQ(dataWriterWriteInt16(&writeCtx, 0x0102), true);
    EXPECT_EQ(dataWriterGetSize(&writeCtx), 2);
    EXPECT_EQ(dataWriterGetSizeRemaining(&writeCtx), sizeof(buffer) - 2);
    EXPECT_EQ(buffer[0], 0x01);
    EXPECT_EQ(buffer[1], 0x02);
    EXPECT_EQ(dataWriterGetBufferAtIndex(&writeCtx), &buffer[2]);
}

TEST_F(DataWriterBigEndianTest, dataWriterWriteUint32)
{
    EXPECT_EQ(dataWriterWriteUint32(&writeCtx, 0x01020304), true);
    EXPECT_EQ(dataWriterGetSize(&writeCtx), 4);
    EXPECT_EQ(dataWriterGetSizeRemaining(&writeCtx), sizeof(buffer) - 4);
    EXPECT_EQ(buffer[0], 0x01);
    EXPECT_EQ(buffer[1], 0x02);
    EXPECT_EQ(buffer[2], 0x03);
    EXPECT_EQ(buffer[3], 0x04);
    EXPECT_EQ(dataWriterGetBufferAtIndex(&writeCtx), &buffer[4]);
}

TEST_F(DataWriterBigEndianTest, dataWriterWriteInt32)
{
    EXPECT_EQ(dataWriterWriteInt32(&writeCtx, 0x01020304), true);
    EXPECT_EQ(dataWriterGetSize(&writeCtx), 4);
    EXPECT_EQ(dataWriterGetSizeRemaining(&writeCtx), sizeof(buffer) - 4);
    EXPECT_EQ(buffer[0], 0x01);
    EXPECT_EQ(buffer[1], 0x02);
    EXPECT_EQ(buffer[2], 0x03);
    EXPECT_EQ(buffer[3], 0x04);
    EXPECT_EQ(dataWriterGetBufferAtIndex(&writeCtx), &buffer[4]);
}

TEST_F(DataWriterBigEndianTest, dataWriterWriteStringOfZeroLength)
{
    EXPECT_EQ(dataWriterWriteString(&writeCtx, ""), true);
    EXPECT_EQ(dataWriterGetSize(&writeCtx), 2);
    EXPECT_EQ(dataWriterGetSizeRemaining(&writeCtx), sizeof(buffer) - 2);
    EXPECT_EQ(buffer[0], 0x00);
    EXPECT_EQ(buffer[1], 0x00);
    EXPECT_EQ(dataWriterGetBufferAtIndex(&writeCtx), &buffer[2]);
}

TEST_F(DataWriterBigEndianTest, dataWriterWriteStringUntilFull)
{
    EXPECT_EQ(dataWriterWriteString(&writeCtx, "01234567"), true);
    EXPECT_EQ(dataWriterGetSize(&writeCtx), 10);
    EXPECT_EQ(dataWriterGetSizeRemaining(&writeCtx), 0);
    EXPECT_EQ(buffer[0], 0x00);
    EXPECT_EQ(buffer[1], 0x08);
    EXPECT_EQ(buffer[2], '0');
    EXPECT_EQ(buffer[3], '1');
    EXPECT_EQ(buffer[4], '2');
    EXPECT_EQ(buffer[5], '3');
    EXPECT_EQ(buffer[6], '4');
    EXPECT_EQ(buffer[7], '5');
    EXPECT_EQ(buffer[8], '6');
    EXPECT_EQ(buffer[9], '7');
}

TEST_F(DataWriterLittleEndianTest, dataWriterWriteUint16)
{
    EXPECT_EQ(dataWriterWriteUint16(&writeCtx, 0x0102), true);
    EXPECT_EQ(buffer[0], 0x02);
    EXPECT_EQ(buffer[1], 0x01);
}

TEST_F(DataWriterLittleEndianTest, dataWriterWriteInt16)
{
    EXPECT_EQ(dataWriterWriteInt16(&writeCtx, 0x0102), true);
    EXPECT_EQ(dataWriterGetSize(&writeCtx), 2);

    EXPECT_EQ(buffer[0], 0x02);
    EXPECT_EQ(buffer[1], 0x01);
}

TEST_F(DataWriterLittleEndianTest, dataWriterWriteUint32)
{
    EXPECT_EQ(dataWriterWriteUint32(&writeCtx, 0x01020304), true);
    EXPECT_EQ(dataWriterGetSize(&writeCtx), 4);
    EXPECT_EQ(buffer[0], 0x04);
    EXPECT_EQ(buffer[1], 0x03);
    EXPECT_EQ(buffer[2], 0x02);
    EXPECT_EQ(buffer[3], 0x01);
}

TEST_F(DataWriterLittleEndianTest, dataWriterWriteInt32)
{
    EXPECT_EQ(dataWriterWriteInt32(&writeCtx, 0x01020304), true);
    EXPECT_EQ(dataWriterGetSize(&writeCtx), 4);
    EXPECT_EQ(buffer[0], 0x04);
    EXPECT_EQ(buffer[1], 0x03);
    EXPECT_EQ(buffer[2], 0x02);
    EXPECT_EQ(buffer[3], 0x01);
}

TEST_F(DataWriterLittleEndianTest, dataWriterWriteStringOfZeroLength)
{
    EXPECT_EQ(dataWriterWriteString(&writeCtx, ""), true);
    EXPECT_EQ(dataWriterGetSize(&writeCtx), 2);
    EXPECT_EQ(buffer[0], 0x00);
    EXPECT_EQ(buffer[1], 0x00);
}

TEST_F(DataWriterLittleEndianTest, dataWriterWriteStringUntilFull)
{
    EXPECT_EQ(dataWriterWriteString(&writeCtx, "01234567"), true);
    EXPECT_EQ(dataWriterGetSize(&writeCtx), 10);
    EXPECT_EQ(buffer[0], 0x08);
    EXPECT_EQ(buffer[1], 0x00);
    EXPECT_EQ(buffer[2], '0');
    EXPECT_EQ(buffer[3], '1');
    EXPECT_EQ(buffer[4], '2');
    EXPECT_EQ(buffer[5], '3');
    EXPECT_EQ(buffer[6], '4');
    EXPECT_EQ(buffer[7], '5');
    EXPECT_EQ(buffer[8], '6');
    EXPECT_EQ(buffer[9], '7');
}

TEST_F(DataWriterFullTest, dataWriterWriteUint8WhenFull)
{
    EXPECT_EQ(dataWriterWriteUint8(&writeCtx, 0x01), false);
    EXPECT_EQ(dataWriterGetSize(&writeCtx), 10);
    EXPECT_FALSE(dataWriterIsSuccess(&writeCtx));
}

TEST_F(DataWriterFullTest, dataWriterGetSize)
{
    EXPECT_EQ(dataWriterGetSize(&writeCtx), 10);
}

TEST_F(DataWriterFullTest, dataWriterGetSizeRemaining)
{
    EXPECT_EQ(dataWriterGetSizeRemaining(&writeCtx), 0);
}

TEST_F(DataWriterOversizeBufferTest, dataWriterWriteStringOverflowStringMaxSize)
{
    char largeString[UINT16_MAX + 10] = {0};
    memset(largeString, 'a', sizeof(largeString));
    largeString[UINT16_MAX + 9] = '\0';

    EXPECT_EQ(dataWriterWriteString(&writeCtx, largeString), false);
    EXPECT_EQ(dataWriterGetSize(&writeCtx), 0);
    EXPECT_FALSE(dataWriterIsSuccess(&writeCtx));
}

TEST_F(DataWriterToHeadBigEndianTest, dataWriterWriteUint16)
{
    EXPECT_EQ(dataWriterWriteUint16(&writeCtx, 0x0102), true);
    EXPECT_EQ(dataWriterGetSize(&writeCtx), 2);
    EXPECT_EQ(dataWriterGetSizeRemaining(&writeCtx), sizeof(buffer) - 2);
    EXPECT_EQ(buffer[8], 0x01);
    EXPECT_EQ(buffer[9], 0x02);
    EXPECT_EQ(dataWriterGetBufferAtIndex(&writeCtx), &buffer[8]);
}

TEST_F(DataWriterToHeadBigEndianTest, dataWriterWriteInt16)
{
    EXPECT_EQ(dataWriterWriteInt16(&writeCtx, 0x0102), true);
    EXPECT_EQ(dataWriterGetSize(&writeCtx), 2);
    EXPECT_EQ(dataWriterGetSizeRemaining(&writeCtx), sizeof(buffer) - 2);
    EXPECT_EQ(buffer[8], 0x01);
    EXPECT_EQ(buffer[9], 0x02);
    EXPECT_EQ(dataWriterGetBufferAtIndex(&writeCtx), &buffer[8]);
}

TEST_F(DataWriterToHeadBigEndianTest, dataWriterWriteUint32)
{
    EXPECT_EQ(dataWriterWriteUint32(&writeCtx, 0x01020304), true);
    EXPECT_EQ(dataWriterGetSize(&writeCtx), 4);
    EXPECT_EQ(dataWriterGetSizeRemaining(&writeCtx), sizeof(buffer) - 4);
    EXPECT_EQ(buffer[6], 0x01);
    EXPECT_EQ(buffer[7], 0x02);
    EXPECT_EQ(buffer[8], 0x03);
    EXPECT_EQ(buffer[9], 0x04);
    EXPECT_EQ(dataWriterGetBufferAtIndex(&writeCtx), &buffer[6]);
}

TEST_F(DataWriterToHeadBigEndianTest, dataWriterWriteInt32)
{
    EXPECT_EQ(dataWriterWriteInt32(&writeCtx, 0x01020304), true);
    EXPECT_EQ(dataWriterGetSize(&writeCtx), 4);
    EXPECT_EQ(dataWriterGetSizeRemaining(&writeCtx), sizeof(buffer) - 4);
    EXPECT_EQ(buffer[6], 0x01);
    EXPECT_EQ(buffer[7], 0x02);
    EXPECT_EQ(buffer[8], 0x03);
    EXPECT_EQ(buffer[9], 0x04);
    EXPECT_EQ(dataWriterGetBufferAtIndex(&writeCtx), &buffer[6]);
}

TEST_F(DataWriterToHeadBigEndianTest, dataWriterWriteStringOfZeroLength)
{
    EXPECT_EQ(dataWriterWriteString(&writeCtx, ""), true);
    EXPECT_EQ(dataWriterGetSize(&writeCtx), 2);
    EXPECT_EQ(dataWriterGetSizeRemaining(&writeCtx), sizeof(buffer) - 2);
    EXPECT_EQ(buffer[8], 0x00);
    EXPECT_EQ(buffer[9], 0x00);
    EXPECT_EQ(dataWriterGetBufferAtIndex(&writeCtx), &buffer[8]);
}

TEST_F(DataWriterToHeadBigEndianTest, dataWriterWriteStringUntilFull)
{
    EXPECT_EQ(dataWriterWriteString(&writeCtx, "01234567"), true);
    EXPECT_EQ(dataWriterGetSize(&writeCtx), 10);
    EXPECT_EQ(dataWriterGetSizeRemaining(&writeCtx), 0);
    EXPECT_EQ(buffer[0], 0x00);
    EXPECT_EQ(buffer[1], 0x08);
    EXPECT_EQ(buffer[2], '0');
    EXPECT_EQ(buffer[3], '1');
    EXPECT_EQ(buffer[4], '2');
    EXPECT_EQ(buffer[5], '3');
    EXPECT_EQ(buffer[6], '4');
    EXPECT_EQ(buffer[7], '5');
    EXPECT_EQ(buffer[8], '6');
    EXPECT_EQ(buffer[9], '7');
}

TEST_F(DataWriterToHeadLittleEndianTest, dataWriterWriteUint16)
{
    EXPECT_EQ(dataWriterWriteUint16(&writeCtx, 0x0102), true);
    EXPECT_EQ(buffer[8], 0x02);
    EXPECT_EQ(buffer[9], 0x01);
}

TEST_F(DataWriterToHeadLittleEndianTest, dataWriterWriteInt16)
{
    EXPECT_EQ(dataWriterWriteInt16(&writeCtx, 0x0102), true);
    EXPECT_EQ(dataWriterGetSize(&writeCtx), 2);

    EXPECT_EQ(buffer[8], 0x02);
    EXPECT_EQ(buffer[9], 0x01);
}

TEST_F(DataWriterToHeadLittleEndianTest, dataWriterWriteUint32)
{
    EXPECT_EQ(dataWriterWriteUint32(&writeCtx, 0x01020304), true);
    EXPECT_EQ(dataWriterGetSize(&writeCtx), 4);
    EXPECT_EQ(buffer[6], 0x04);
    EXPECT_EQ(buffer[7], 0x03);
    EXPECT_EQ(buffer[8], 0x02);
    EXPECT_EQ(buffer[9], 0x01);
}

TEST_F(DataWriterToHeadLittleEndianTest, dataWriterWriteInt32)
{
    EXPECT_EQ(dataWriterWriteInt32(&writeCtx, 0x01020304), true);
    EXPECT_EQ(dataWriterGetSize(&writeCtx), 4);
    EXPECT_EQ(buffer[6], 0x04);
    EXPECT_EQ(buffer[7], 0x03);
    EXPECT_EQ(buffer[8], 0x02);
    EXPECT_EQ(buffer[9], 0x01);
}

TEST_F(DataWriterToHeadLittleEndianTest, dataWriterWriteStringOfZeroLength)
{
    EXPECT_EQ(dataWriterWriteString(&writeCtx, ""), true);
    EXPECT_EQ(dataWriterGetSize(&writeCtx), 2);
    EXPECT_EQ(buffer[8], 0x00);
    EXPECT_EQ(buffer[9], 0x00);
}

TEST_F(DataWriterToHeadLittleEndianTest, dataWriterWriteStringUntilFull)
{
    EXPECT_EQ(dataWriterWriteString(&writeCtx, "01234567"), true);
    EXPECT_EQ(dataWriterGetSize(&writeCtx), 10);
    EXPECT_EQ(buffer[0], 0x08);
    EXPECT_EQ(buffer[1], 0x00);
    EXPECT_EQ(buffer[2], '0');
    EXPECT_EQ(buffer[3], '1');
    EXPECT_EQ(buffer[4], '2');
    EXPECT_EQ(buffer[5], '3');
    EXPECT_EQ(buffer[6], '4');
    EXPECT_EQ(buffer[7], '5');
    EXPECT_EQ(buffer[8], '6');
    EXPECT_EQ(buffer[9], '7');
}

TEST_F(DataWriterToHeadFullTest, dataWriterWriteUint8WhenFull)
{
    EXPECT_EQ(dataWriterWriteUint8(&writeCtx, 0x01), false);
    EXPECT_EQ(dataWriterGetSize(&writeCtx), 10);
    EXPECT_FALSE(dataWriterIsSuccess(&writeCtx));
}

TEST_F(DataWriterToHeadFullTest, dataWriterGetSize)
{
    EXPECT_EQ(dataWriterGetSize(&writeCtx), 10);
}

TEST_F(DataWriterToHeadFullTest, dataWriterGetSizeRemaining)
{
    EXPECT_EQ(dataWriterGetSizeRemaining(&writeCtx), 0);
}

TEST_F(DataWriterCopyBaseTest, dataWriterCopyFromDestSizeGreaterThanSrc)
{
    EXPECT_EQ(dataWriterInitCtx(&destCxt, bufferA, 10), true);
    EXPECT_EQ(dataReaderInitCtx(&srcCxt, bufferB, 5), true);

    EXPECT_EQ(dataWriterCopyFrom(&destCxt, &srcCxt, 5), 5);
    EXPECT_EQ(bufferA[0], 0x04);
    EXPECT_EQ(bufferA[1], 0x03);
    EXPECT_EQ(bufferA[2], 0x02);
    EXPECT_EQ(bufferA[3], 0x01);
    EXPECT_EQ(bufferA[4], 0x00);
}

TEST_F(DataWriterCopyBaseTest, dataWriterCopyFromDestSizeSmallerThanSrc)
{
    EXPECT_EQ(dataWriterInitCtx(&destCxt, bufferB, 5), true);
    EXPECT_EQ(dataReaderInitCtx(&srcCxt, bufferA, 10), true);

    EXPECT_EQ(dataWriterCopyFrom(&destCxt, &srcCxt, 10), 5);
    EXPECT_EQ(bufferB[0], 0x00);
    EXPECT_EQ(bufferB[1], 0x01);
    EXPECT_EQ(bufferB[2], 0x02);
    EXPECT_EQ(bufferB[3], 0x03);
    EXPECT_EQ(bufferB[4], 0x04);
}

TEST_F(DataWriterCopyBaseTest, dataWriterCopyFromSizeHigherThanBothCtx)
{
    EXPECT_EQ(dataWriterInitCtx(&destCxt, bufferB, 5), true);
    EXPECT_EQ(dataReaderInitCtx(&srcCxt, bufferA, 10), true);

    EXPECT_EQ(dataWriterCopyFrom(&destCxt, &srcCxt, 20), 5);
    EXPECT_EQ(bufferB[0], 0x00);
    EXPECT_EQ(bufferB[1], 0x01);
    EXPECT_EQ(bufferB[2], 0x02);
    EXPECT_EQ(bufferB[3], 0x03);
    EXPECT_EQ(bufferB[4], 0x04);
}

TEST_F(DataWriterCopyBaseTest, dataWriterCopyFromReaderTailCorrect)
{
    EXPECT_EQ(dataWriterInitCtx(&destCxt, bufferA, 10), true);
    EXPECT_EQ(dataReaderInitCtx(&srcCxt, bufferB, 5), true);
    EXPECT_EQ(dataReaderSetReadLocation(&srcCxt, READER_READ_LOCATION_TAIL), true);

    EXPECT_EQ(dataWriterCopyFrom(&destCxt, &srcCxt, 5), 5);
    EXPECT_EQ(bufferA[0], 0x04);
    EXPECT_EQ(bufferA[1], 0x03);
    EXPECT_EQ(bufferA[2], 0x02);
    EXPECT_EQ(bufferA[3], 0x01);
    EXPECT_EQ(bufferA[4], 0x00);
    EXPECT_EQ(srcCxt.tailIndex, 0);
    EXPECT_EQ(dataReaderGetSizeRemaining(&srcCxt), 0);
}

TEST_F(DataWriterCopyBaseTest, dataWriterCopyFromReaderHeadCorrect)
{
    EXPECT_EQ(dataWriterInitCtx(&destCxt, bufferA, 10), true);
    EXPECT_EQ(dataReaderInitCtx(&srcCxt, bufferB, 5), true);
    EXPECT_EQ(dataReaderSetReadLocation(&srcCxt, READER_READ_LOCATION_HEAD), true);

    EXPECT_EQ(dataWriterCopyFrom(&destCxt, &srcCxt, 5), 5);
    EXPECT_EQ(bufferA[0], 0x04);
    EXPECT_EQ(bufferA[1], 0x03);
    EXPECT_EQ(bufferA[2], 0x02);
    EXPECT_EQ(bufferA[3], 0x01);
    EXPECT_EQ(bufferA[4], 0x00);
    EXPECT_EQ(srcCxt.headIndex, 5);
    EXPECT_EQ(dataReaderGetSizeRemaining(&srcCxt), 0);
}

TEST_F(DataWriterCopyBaseTest, dataWriterCopyFromReaderTailFailWrite)
{
    EXPECT_EQ(dataWriterInitCtx(&destCxt, bufferA, 10), true);
    EXPECT_EQ(dataWriterWriteInto(&destCxt, bufferA, 10), true);
    EXPECT_EQ(dataReaderInitCtx(&srcCxt, bufferB, 5), true);
    EXPECT_EQ(dataReaderSetReadLocation(&srcCxt, READER_READ_LOCATION_TAIL), true);

    EXPECT_EQ(dataWriterCopyFrom(&destCxt, &srcCxt, 5), 0);
}

TEST_F(DataWriterCopyBaseTest, dataWriterCopyFromReaderHeadFailWrite)
{
    EXPECT_EQ(dataWriterInitCtx(&destCxt, bufferA, 10), true);
    EXPECT_EQ(dataWriterWriteInto(&destCxt, bufferA, 10), true);
    EXPECT_EQ(dataReaderInitCtx(&srcCxt, bufferB, 5), true);
    EXPECT_EQ(dataReaderSetReadLocation(&srcCxt, READER_READ_LOCATION_HEAD), true);

    EXPECT_EQ(dataWriterCopyFrom(&destCxt, &srcCxt, 5), 0);
}




