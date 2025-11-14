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
#include "boreasUtils/data.h"
}

using namespace testing;
using namespace std;


class BaseDataTest : public Test
{
public:
    BaseDataTest()
    {
    }
};

TEST_F(BaseDataTest, htoBe32)
{
    uint8_t data[4] = {0x00, 0x00, 0x00, 0x00};
    uint32_t value = 0x12345678;

    htoBe32(value, data);

    EXPECT_EQ(data[0], 0x12);
    EXPECT_EQ(data[1], 0x34);
    EXPECT_EQ(data[2], 0x56);
    EXPECT_EQ(data[3], 0x78);
}

TEST_F(BaseDataTest, htoLe32)
{
    uint8_t data[4] = {0x00, 0x00, 0x00, 0x00};
    uint32_t value = 0x12345678;

    htoLe32(value, &data[0]);

    EXPECT_EQ(data[3], 0x12);
    EXPECT_EQ(data[2], 0x34);
    EXPECT_EQ(data[1], 0x56);
    EXPECT_EQ(data[0], 0x78);
}

TEST_F(BaseDataTest, htoBe16)
{
    uint8_t data[2] = {0x00, 0x00};
    uint16_t value = 0x1234;

    htoBe16(value, data);

    EXPECT_EQ(data[0], 0x12);
    EXPECT_EQ(data[1], 0x34);
}

TEST_F(BaseDataTest, hToLe16)
{
    uint8_t data[2] = {0x00, 0x00};
    uint32_t value = 0x1234;

    hToLe16(value, data);

    EXPECT_EQ(data[1], 0x12);
    EXPECT_EQ(data[0], 0x34);
}

TEST_F(BaseDataTest, beToH32)
{
    uint8_t data[4] = {0x12, 0x34, 0x56, 0x78};
    uint32_t value = beToH32(data);

    EXPECT_EQ(value, 0x12345678);
}

TEST_F(BaseDataTest, leToH32)
{
    uint8_t data[4] = {0x78, 0x56, 0x34, 0x12};
    uint32_t value = leToH32(data);

    EXPECT_EQ(value, 0x12345678);
}


TEST_F(BaseDataTest, beToH16)
{
    uint8_t data[2] = {0x12, 0x34};
    uint32_t value = beToH16(data);

    EXPECT_EQ(value, 0x1234);
}

TEST_F(BaseDataTest, leToH16)
{
    uint8_t data[2] = {0x34, 0x12};
    uint32_t value = leToH16(data);

    EXPECT_EQ(value, 0x1234);
}

TEST_F(BaseDataTest, expendToInt16PositiveValue)
{
    uint16_t value = 0x07FF;

    int16_t expendedValue = toInt16(value, 12);

    EXPECT_EQ(expendedValue, 0x07FF);
}

TEST_F(BaseDataTest, expendToInt16NegativeValue)
{
    uint16_t value = 0x07FF;

    int16_t expendedValue = toInt16(value, 11);

    EXPECT_EQ(expendedValue, -1);
}

TEST_F(BaseDataTest, expendToInt32PositiveValue)
{
    uint16_t value = 0x07FF;

    uint32_t expendedValue = toInt32(value, 12);

    EXPECT_EQ(expendedValue, 0x000007FF);
}

TEST_F(BaseDataTest, expendToInt32NegativeValue)
{
    uint16_t value = 0x07FF;

    uint32_t expendedValue = toInt32(value, 11);

    EXPECT_EQ(expendedValue, -1);
}


TEST_F(BaseDataTest, endian_reverse16)
{
    uint16_t value = 0x1234;

    uint16_t reversedValue = endian_reverse16(value);

    EXPECT_EQ(reversedValue, 0x3412);
}

TEST_F(BaseDataTest, endian_reverse32)
{
    uint32_t value = 0x12345678;

    uint32_t reversedValue = endian_reverse32(value);

    EXPECT_EQ(reversedValue, 0x78563412);
}

TEST_F(BaseDataTest, endian_reverse64)
{
    uint64_t value = 0x123456789ABCDEF0;

    uint64_t reversedValue = endian_reverse64(value);

    EXPECT_EQ(reversedValue, 0xF0DEBC9A78563412);
}

TEST_F(BaseDataTest, endian_reverse_array_enc)
{
    uint8_t data[4] = {0x12, 0x34, 0x56, 0x78};
    uint8_t result[4];
    uint8_t expectedData[4] = {0x78, 0x56, 0x34, 0x12};

    endian_reverse_array_enc(result, data, 4);

    EXPECT_EQ(result[0], expectedData[0]);
    EXPECT_EQ(result[1], expectedData[1]);
    EXPECT_EQ(result[2], expectedData[2]);
    EXPECT_EQ(result[3], expectedData[3]);
}

TEST_F(BaseDataTest, endian_reverse_array)
{
    uint8_t data[4] = {0x12, 0x34, 0x56, 0x78};
    uint8_t expectedData[4] = {0x78, 0x56, 0x34, 0x12};

    endian_reverse_array(data, 4);

    EXPECT_EQ(data[0], expectedData[0]);
    EXPECT_EQ(data[1], expectedData[1]);
    EXPECT_EQ(data[2], expectedData[2]);
    EXPECT_EQ(data[3], expectedData[3]);
}
