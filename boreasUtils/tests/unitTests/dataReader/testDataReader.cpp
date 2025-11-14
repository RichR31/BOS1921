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
#include "boreasUtils/dataReader.h"
}

using namespace testing;
using namespace std;


class DataReaderBaseTest : public Test
{
public:
    uint8_t buffer[10];
    DataReaderCtx readerCtx;

    DataReaderBaseTest()
    {

    }
};


class DataReaderEmptyTest : public DataReaderBaseTest
{
public:
    DataReaderEmptyTest()
    {
        dataReaderInitCtx(&readerCtx, buffer, 0);
    }
};

class DataReaderBigEndianStringTest : public DataReaderBaseTest
{
public:
    DataReaderBigEndianStringTest()
    {

    }

    void SetUp() override
    {
        buffer[0] = 0x00;
        buffer[1] = 0x08;
        buffer[2] = 0x31;
        buffer[3] = 0x32;
        buffer[4] = 0x33;
        buffer[5] = 0x34;
        buffer[6] = 0x35;
        buffer[7] = 0x36;
        buffer[8] = 0x37;
        buffer[9] = 0x38;

        dataReaderInitCtx(&readerCtx, buffer, 10);
        dataReaderSetEndianness(&readerCtx, READER_ENDIANNESS_BIG);
    }
};

class DataReaderLittleEndianStringTest : public DataReaderBaseTest
{
public:
    DataReaderLittleEndianStringTest()
    {

    }

    void SetUp() override
    {
        buffer[0] = 0x08;
        buffer[1] = 0x00;
        buffer[2] = 0x31;
        buffer[3] = 0x32;
        buffer[4] = 0x33;
        buffer[5] = 0x34;
        buffer[6] = 0x35;
        buffer[7] = 0x36;
        buffer[8] = 0x37;
        buffer[9] = 0x38;

        dataReaderInitCtx(&readerCtx, buffer, sizeof(buffer));
        dataReaderSetEndianness(&readerCtx, READER_ENDIANNESS_LITTLE);
    }
};

class DataReaderLittleEndianTest : public DataReaderBaseTest
{
public:
    DataReaderLittleEndianTest()
    {

    }

    void SetUp() override
    {
        buffer[0] = 0x0A;
        buffer[1] = 0x09;
        buffer[2] = 0x08;
        buffer[3] = 0x07;
        buffer[4] = 0x06;
        buffer[5] = 0x05;
        buffer[6] = 0x04;
        buffer[7] = 0x03;
        buffer[8] = 0x02;
        buffer[9] = 0x01;

        dataReaderInitCtx(&readerCtx, buffer, sizeof(buffer));
        dataReaderSetEndianness(&readerCtx, READER_ENDIANNESS_LITTLE);
    }
};

class DataReaderTooBigStringTest : public DataReaderBaseTest
{
public:
    DataReaderTooBigStringTest()
    {

    }


    void SetUp() override
    {
        buffer[0] = 0x00;
        buffer[1] = 0x0F;
        buffer[2] = 0x31;
        buffer[3] = 0x32;
        buffer[4] = 0x33;
        buffer[5] = 0x34;
        buffer[6] = 0x35;
        buffer[7] = 0x36;
        buffer[8] = 0x37;
        buffer[9] = 0x38;

        dataReaderInitCtx(&readerCtx, buffer, sizeof(buffer));
        dataReaderSetEndianness(&readerCtx, READER_ENDIANNESS_BIG);
    }
};

class DataReaderBigEndianTest : public DataReaderBaseTest
{
public:
    DataReaderBigEndianTest()
    {


    }

    void SetUp() override
    {
        buffer[0] = 0x01;
        buffer[1] = 0x02;
        buffer[2] = 0x03;
        buffer[3] = 0x04;
        buffer[4] = 0x05;
        buffer[5] = 0x06;
        buffer[6] = 0x07;
        buffer[7] = 0x08;
        buffer[8] = 0x09;
        buffer[9] = 0x0A;


        dataReaderInitCtx(&readerCtx, buffer, sizeof(buffer));
        dataReaderSetEndianness(&readerCtx, READER_ENDIANNESS_BIG);
    }
};


class DataReaderFromTailLittleEndianTest : public DataReaderLittleEndianTest
{
public:
    DataReaderFromTailLittleEndianTest()
    {

    }

    void SetUp() override
    {
        DataReaderLittleEndianTest::SetUp();
        dataReaderSetReadLocation(&readerCtx, READER_READ_LOCATION_TAIL);
    }
};

class DataReaderFromTailTooBigStringTest : public DataReaderTooBigStringTest
{
public:
    DataReaderFromTailTooBigStringTest()
    {

    }


    void SetUp() override
    {
        DataReaderTooBigStringTest::SetUp();
        dataReaderSetReadLocation(&readerCtx, READER_READ_LOCATION_TAIL);
    }
};

class DataReaderFromTailBigEndianTest : public DataReaderBigEndianTest
{
public:
    DataReaderFromTailBigEndianTest()
    {
    }

    void SetUp() override
    {
        DataReaderBigEndianTest::SetUp();
        dataReaderSetReadLocation(&readerCtx, READER_READ_LOCATION_TAIL);
    }
};


class DataReaderFromTailBigEndianStringTest : public DataReaderBigEndianStringTest
{
public:
    DataReaderFromTailBigEndianStringTest()
    {

    }

    void SetUp() override
    {
        DataReaderBigEndianStringTest::SetUp();
        dataReaderSetReadLocation(&readerCtx, READER_READ_LOCATION_TAIL);
    }
};


class DataReaderFromTailLittleEndianStringTest : public DataReaderLittleEndianStringTest
{
public:
    DataReaderFromTailLittleEndianStringTest()
    {

    }

    void SetUp() override
    {
        DataReaderLittleEndianStringTest::SetUp();
        dataReaderSetReadLocation(&readerCtx, READER_READ_LOCATION_TAIL);
    }
};

TEST_F(DataReaderBaseTest, dataReaderInitCtxWithNullCtx)
{
    EXPECT_EQ(dataReaderInitCtx(NULL, buffer, sizeof(buffer)), false);
}

TEST_F(DataReaderBaseTest, dataReaderInitCtxWithNullBuffer)
{
    EXPECT_EQ(dataReaderInitCtx(&readerCtx, NULL, sizeof(buffer)), false);
}

TEST_F(DataReaderBaseTest, dataReaderInitCtxWithNullBufferLenZero)
{
    EXPECT_EQ(dataReaderInitCtx(&readerCtx, NULL, 0), true);
}

TEST_F(DataReaderBaseTest, dataReaderInitCtxWithZeroSize)
{
    EXPECT_EQ(dataReaderInitCtx(&readerCtx, buffer, 0), true);
}

TEST_F(DataReaderBaseTest, dataReaderSkipWithNullContext)
{
    EXPECT_EQ(dataReaderSkip(nullptr, 1), false);
}

TEST_F(DataReaderBaseTest, dataReaderReadBoolWithNullContext)
{
    bool value = false;
    EXPECT_EQ(dataReaderReadBool(nullptr, &value), false);
}

TEST_F(DataReaderBaseTest, dataReaderReadUint8WithNullContext)
{
    uint8_t value = 0;
    EXPECT_EQ(dataReaderReadUint8(nullptr, &value), false);
}

TEST_F(DataReaderBaseTest, dataReaderReadUint16WithNullContext)
{
    uint16_t value = 0;
    EXPECT_EQ(dataReaderReadUint16(nullptr, &value), false);
}

TEST_F(DataReaderBaseTest, dataReaderReadInt16WithNullContext)
{
    int16_t value = 0;
    EXPECT_EQ(dataReaderReadInt16(nullptr, &value), false);
}

TEST_F(DataReaderBaseTest, dataReaderReadUint32WithNullContext)
{
    uint32_t value = 0;
    EXPECT_EQ(dataReaderReadUint32(nullptr, &value), false);
}

TEST_F(DataReaderBaseTest, dataReaderReadInt32WithNullContext)
{
    int32_t value = 0;
    EXPECT_EQ(dataReaderReadInt32(nullptr, &value), false);
}

TEST_F(DataReaderBaseTest, dataReaderReadStringWithNullContext)
{
    char value[10] = {0};
    EXPECT_EQ(dataReaderReadString(nullptr, value, sizeof(value)), false);
}

TEST_F(DataReaderBaseTest, dataReaderReadDataWithNullContext)
{
    uint8_t value[10] = {0};
    EXPECT_EQ(dataReaderReadData(nullptr, value, sizeof(value)), false);
}

TEST_F(DataReaderBaseTest, dataReaderReadArraySizeWithNullContext)
{
    size_t value = 0;
    EXPECT_EQ(dataReaderReadArraySize(nullptr, &value), false);
}

TEST_F(DataReaderBaseTest, dataReaderGetSizeRemainingWithNullContext)
{
    EXPECT_EQ(dataReaderGetSizeRemaining(nullptr), 0);
}

TEST_F(DataReaderBaseTest, dataReaderIsEmptyWithNullContext)
{
    EXPECT_EQ(dataReaderIsEmpty(nullptr), true);
}

TEST_F(DataReaderBaseTest, dataReaderIsSuccessWithNullContext)
{
    EXPECT_EQ(dataReaderIsSuccess(nullptr), false);
}

TEST_F(DataReaderBaseTest, dataReaderSetEndiannessWithNullContext)
{
    EXPECT_EQ(dataReaderSetEndianness(nullptr, READER_ENDIANNESS_LITTLE), false);
}

TEST_F(DataReaderEmptyTest, dataReaderSkip)
{
    EXPECT_EQ(dataReaderSkip(&readerCtx, 1), false);
}

TEST_F(DataReaderEmptyTest, dataReaderReadBool)
{
    bool value = false;
    EXPECT_EQ(dataReaderReadBool(&readerCtx, &value), false);
}

TEST_F(DataReaderEmptyTest, dataReaderReadUint8)
{
    uint8_t value = 0;
    EXPECT_EQ(dataReaderReadUint8(&readerCtx, &value), false);
}

TEST_F(DataReaderEmptyTest, dataReaderReadUint16)
{
    uint16_t value = 0;
    EXPECT_EQ(dataReaderReadUint16(&readerCtx, &value), false);
}

TEST_F(DataReaderEmptyTest, dataReaderReadInt16)
{
    int16_t value = 0;
    EXPECT_EQ(dataReaderReadInt16(&readerCtx, &value), false);
}

TEST_F(DataReaderEmptyTest, dataReaderReadUint32)
{
    uint32_t value = 0;
    EXPECT_EQ(dataReaderReadUint32(&readerCtx, &value), false);
}

TEST_F(DataReaderEmptyTest, dataReaderReadInt32)
{
    int32_t value = 0;
    EXPECT_EQ(dataReaderReadInt32(&readerCtx, &value), false);
}

TEST_F(DataReaderEmptyTest, dataReaderReadString)
{
    char value[10] = {0};
    EXPECT_EQ(dataReaderReadString(&readerCtx, value, sizeof(value)), false);
}

TEST_F(DataReaderEmptyTest, dataReaderReadData)
{
    uint8_t value[10] = {0};
    EXPECT_EQ(dataReaderReadData(&readerCtx, value, sizeof(value)), false);
}

TEST_F(DataReaderEmptyTest, dataReaderReadArraySize)
{
    size_t value = 0;
    EXPECT_EQ(dataReaderReadArraySize(&readerCtx, &value), false);
}

TEST_F(DataReaderEmptyTest, dataReaderGetSizeRemaining)
{
    EXPECT_EQ(dataReaderGetSizeRemaining(&readerCtx), 0);
}

TEST_F(DataReaderEmptyTest, dataReaderIsEmpty)
{
    EXPECT_EQ(dataReaderIsEmpty(&readerCtx), true);
}

TEST_F(DataReaderEmptyTest, dataReaderIsSuccess)
{
    EXPECT_EQ(dataReaderIsSuccess(&readerCtx), true);
}

TEST_F(DataReaderEmptyTest, dataReaderSetEndianness)
{
    EXPECT_EQ(dataReaderSetEndianness(&readerCtx, READER_ENDIANNESS_LITTLE), true);
}

TEST_F(DataReaderBigEndianTest, dataReaderReadData_allData)
{
    uint8_t value[10] = {0};
    EXPECT_TRUE(dataReaderReadData(&readerCtx, value, sizeof(value)));
    EXPECT_EQ(memcmp(value, buffer, sizeof(value)), 0);
}

TEST_F(DataReaderBigEndianTest, dataReaderReadUint8)
{
    uint8_t value = 0;
    EXPECT_EQ(dataReaderReadUint8(&readerCtx, &value), true);
    EXPECT_EQ(value, 0x01);
    EXPECT_EQ(dataReaderGetSizeRemaining(&readerCtx), sizeof(buffer) - 1);
    EXPECT_FALSE(dataReaderIsEmpty(&readerCtx));
}

TEST_F(DataReaderBigEndianTest, dataReaderReadUint16)
{
    uint16_t value = 0;
    EXPECT_EQ(dataReaderReadUint16(&readerCtx, &value), true);
    EXPECT_EQ(value, 0x0102);
    EXPECT_EQ(dataReaderGetSizeRemaining(&readerCtx), sizeof(buffer) - 2);
    EXPECT_FALSE(dataReaderIsEmpty(&readerCtx));
}

TEST_F(DataReaderBigEndianTest, dataReaderReadInt16)
{
    int16_t value = 0;
    EXPECT_EQ(dataReaderReadInt16(&readerCtx, &value), true);
    EXPECT_EQ(value, 0x0102);
    EXPECT_EQ(dataReaderGetSizeRemaining(&readerCtx), sizeof(buffer) - 2);
    EXPECT_FALSE(dataReaderIsEmpty(&readerCtx));
}

TEST_F(DataReaderBigEndianTest, dataReaderReadUint32)
{
    uint32_t value = 0;
    EXPECT_EQ(dataReaderReadUint32(&readerCtx, &value), true);
    EXPECT_EQ(value, 0x01020304);
    EXPECT_EQ(dataReaderGetSizeRemaining(&readerCtx), sizeof(buffer) - 4);
    EXPECT_FALSE(dataReaderIsEmpty(&readerCtx));
}

TEST_F(DataReaderBigEndianTest, dataReaderReadInt32)
{
    int32_t value = 0;
    EXPECT_EQ(dataReaderReadInt32(&readerCtx, &value), true);
    EXPECT_EQ(value, 0x01020304);
    EXPECT_EQ(dataReaderGetSizeRemaining(&readerCtx), sizeof(buffer) - 4);
    EXPECT_FALSE(dataReaderIsEmpty(&readerCtx));
}

TEST_F(DataReaderBigEndianTest, dataReaderSkip)
{
    int32_t value = 0;
    EXPECT_EQ(dataReaderSkip(&readerCtx, 2), true);
    EXPECT_EQ(dataReaderGetSizeRemaining(&readerCtx), sizeof(buffer) - 2);
    EXPECT_FALSE(dataReaderIsEmpty(&readerCtx));
    EXPECT_EQ(dataReaderReadInt32(&readerCtx, &value), true);
    EXPECT_EQ(value, 0x03040506);
}

TEST_F(DataReaderBigEndianStringTest, dataReaderReadString)
{
    char value[10] = {0};
    EXPECT_EQ(dataReaderReadString(&readerCtx, value, sizeof(value)), true);
    EXPECT_STREQ(value, "12345678");
    EXPECT_EQ(dataReaderGetSizeRemaining(&readerCtx), 0);
    EXPECT_TRUE(dataReaderIsEmpty(&readerCtx));
}

TEST_F(DataReaderLittleEndianTest, dataReaderReadUint16)
{
    uint16_t value = 0;
    EXPECT_EQ(dataReaderReadUint16(&readerCtx, &value), true);
    EXPECT_EQ(value, 0x090A);
    EXPECT_EQ(dataReaderGetSizeRemaining(&readerCtx), sizeof(buffer) - 2);
    EXPECT_FALSE(dataReaderIsEmpty(&readerCtx));
}

TEST_F(DataReaderLittleEndianTest, dataReaderReadInt16)
{
    int16_t value = 0;
    EXPECT_EQ(dataReaderReadInt16(&readerCtx, &value), true);
    EXPECT_EQ(value, 0x090A);
    EXPECT_EQ(dataReaderGetSizeRemaining(&readerCtx), sizeof(buffer) - 2);
    EXPECT_FALSE(dataReaderIsEmpty(&readerCtx));
}

TEST_F(DataReaderLittleEndianTest, dataReaderReadUint32)
{
    uint32_t value = 0;
    EXPECT_EQ(dataReaderReadUint32(&readerCtx, &value), true);
    EXPECT_EQ(value, 0x0708090A);
    EXPECT_EQ(dataReaderGetSizeRemaining(&readerCtx), sizeof(buffer) - 4);
    EXPECT_FALSE(dataReaderIsEmpty(&readerCtx));
}

TEST_F(DataReaderLittleEndianTest, dataReaderReadInt32)
{
    int32_t value = 0;
    EXPECT_EQ(dataReaderReadInt32(&readerCtx, &value), true);
    EXPECT_EQ(value, 0x0708090A);
    EXPECT_EQ(dataReaderGetSizeRemaining(&readerCtx), sizeof(buffer) - 4);
    EXPECT_FALSE(dataReaderIsEmpty(&readerCtx));
}

TEST_F(DataReaderLittleEndianStringTest, dataReaderReadString)
{
    char value[10] = {0};
    EXPECT_EQ(dataReaderReadString(&readerCtx, value, sizeof(value)), true);
    EXPECT_STREQ(value, "12345678");
    EXPECT_EQ(dataReaderGetSizeRemaining(&readerCtx), 0);
    EXPECT_TRUE(dataReaderIsEmpty(&readerCtx));
}

TEST_F(DataReaderTooBigStringTest, dataReaderReadString)
{
    char value[100] = {0};
    EXPECT_EQ(dataReaderReadString(&readerCtx, value, sizeof(value)), false);
}

TEST_F(DataReaderFromTailBigEndianTest, dataReaderReadData_allData)
{
    uint8_t value[10] = {0};
    EXPECT_TRUE(dataReaderReadData(&readerCtx, value, sizeof(value)));
    EXPECT_EQ(memcmp(value, buffer, sizeof(value)), 0);
}

TEST_F(DataReaderFromTailBigEndianTest, dataReaderReadUint8)
{
    uint8_t value = 0;
    EXPECT_EQ(dataReaderReadUint8(&readerCtx, &value), true);
    EXPECT_EQ(value, 0x0A);
    EXPECT_EQ(dataReaderGetSizeRemaining(&readerCtx), sizeof(buffer) - 1);
    EXPECT_FALSE(dataReaderIsEmpty(&readerCtx));
}

TEST_F(DataReaderFromTailBigEndianTest, dataReaderReadUint16)
{
    uint16_t value = 0;
    EXPECT_EQ(dataReaderReadUint16(&readerCtx, &value), true);
    EXPECT_EQ(value, 0x090A);
    EXPECT_EQ(dataReaderGetSizeRemaining(&readerCtx), sizeof(buffer) - 2);
    EXPECT_FALSE(dataReaderIsEmpty(&readerCtx));
}

TEST_F(DataReaderFromTailBigEndianTest, dataReaderReadInt16)
{
    int16_t value = 0;
    EXPECT_EQ(dataReaderReadInt16(&readerCtx, &value), true);
    EXPECT_EQ(value, 0x090A);
    EXPECT_EQ(dataReaderGetSizeRemaining(&readerCtx), sizeof(buffer) - 2);
    EXPECT_FALSE(dataReaderIsEmpty(&readerCtx));
}

TEST_F(DataReaderFromTailBigEndianTest, dataReaderReadUint32)
{
    uint32_t value = 0;
    EXPECT_EQ(dataReaderReadUint32(&readerCtx, &value), true);
    EXPECT_EQ(value, 0x0708090A);
    EXPECT_EQ(dataReaderGetSizeRemaining(&readerCtx), sizeof(buffer) - 4);
    EXPECT_FALSE(dataReaderIsEmpty(&readerCtx));
}

TEST_F(DataReaderFromTailBigEndianTest, dataReaderReadInt32)
{
    int32_t value = 0;
    EXPECT_EQ(dataReaderReadInt32(&readerCtx, &value), true);
    EXPECT_EQ(value, 0x0708090A);
    EXPECT_EQ(dataReaderGetSizeRemaining(&readerCtx), sizeof(buffer) - 4);
    EXPECT_FALSE(dataReaderIsEmpty(&readerCtx));
}

TEST_F(DataReaderFromTailBigEndianTest, dataReaderSkip)
{
    int32_t value = 0;
    EXPECT_EQ(dataReaderSkip(&readerCtx, 2), true);
    EXPECT_EQ(dataReaderGetSizeRemaining(&readerCtx), sizeof(buffer) - 2);
    EXPECT_FALSE(dataReaderIsEmpty(&readerCtx));
    EXPECT_EQ(dataReaderReadInt32(&readerCtx, &value), true);
    EXPECT_EQ(value, 0x05060708);
}

TEST_F(DataReaderFromTailBigEndianStringTest, dataReaderReadString)
{
    char value[10] = {0};
    EXPECT_EQ(dataReaderReadString(&readerCtx, value, sizeof(value)), false);
    EXPECT_EQ(dataReaderGetSizeRemaining(&readerCtx), 10);
    EXPECT_FALSE(dataReaderIsEmpty(&readerCtx));
}

TEST_F(DataReaderFromTailLittleEndianTest, dataReaderReadUint16)
{
    uint16_t value = 0;
    EXPECT_EQ(dataReaderReadUint16(&readerCtx, &value), true);
    EXPECT_EQ(value, 0x0102);
    EXPECT_EQ(dataReaderGetSizeRemaining(&readerCtx), sizeof(buffer) - 2);
    EXPECT_FALSE(dataReaderIsEmpty(&readerCtx));
}

TEST_F(DataReaderFromTailLittleEndianTest, dataReaderReadInt16)
{
    int16_t value = 0;
    EXPECT_EQ(dataReaderReadInt16(&readerCtx, &value), true);
    EXPECT_EQ(value, 0x0102);
    EXPECT_EQ(dataReaderGetSizeRemaining(&readerCtx), sizeof(buffer) - 2);
    EXPECT_FALSE(dataReaderIsEmpty(&readerCtx));
}

TEST_F(DataReaderFromTailLittleEndianTest, dataReaderReadUint32)
{
    uint32_t value = 0;
    EXPECT_EQ(dataReaderReadUint32(&readerCtx, &value), true);
    EXPECT_EQ(value, 0x01020304);
    EXPECT_EQ(dataReaderGetSizeRemaining(&readerCtx), sizeof(buffer) - 4);
    EXPECT_FALSE(dataReaderIsEmpty(&readerCtx));
}

TEST_F(DataReaderFromTailLittleEndianTest, dataReaderReadInt32)
{
    int32_t value = 0;
    EXPECT_EQ(dataReaderReadInt32(&readerCtx, &value), true);
    EXPECT_EQ(value, 0x01020304);
    EXPECT_EQ(dataReaderGetSizeRemaining(&readerCtx), sizeof(buffer) - 4);
    EXPECT_FALSE(dataReaderIsEmpty(&readerCtx));
}

TEST_F(DataReaderFromTailLittleEndianStringTest, dataReaderReadString)
{
    char value[10] = {0};
    EXPECT_EQ(dataReaderReadString(&readerCtx, value, sizeof(value)), false);
    EXPECT_EQ(dataReaderGetSizeRemaining(&readerCtx), 10);
    EXPECT_FALSE(dataReaderIsEmpty(&readerCtx));
}

TEST_F(DataReaderFromTailTooBigStringTest, dataReaderReadString)
{
    char value[100] = {0};
    EXPECT_EQ(dataReaderReadString(&readerCtx, value, sizeof(value)), false);
}
