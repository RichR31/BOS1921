/*
* All rights reserved, (c) 2023, This software was developed and is the property of BOREAS TECHNOLOGIES INC.
* Any use, reproduction and modification of this source code must be in compliance with BOREAS TECHNOLOGIES INC.
*/

#include <math.h>
#include <stdint.h>

uint64_t isqrt(uint64_t value)
{
    if (value <= 1)
    {
        return value;
    }

    uint64_t result = 0;
    uint64_t left = 1;
    uint64_t right = value;

    while (left <= right)
    {
        uint64_t mid = left + (right - left) / 2;
        if (mid <= value / mid)
        {
            left = mid + 1;
            result = mid;
        }
        else
        {
            right = mid - 1;
        }
    }

    return result;
}

uint64_t ipow(uint64_t base, uint8_t exponent)
{
    uint64_t res = 1;

    for (uint32_t i = 0; i < exponent; i++)
    {
        res *= base;
    }

    return res;
}

int64_t imean(const int64_t* values, uint32_t length)
{
    int64_t sum = 0;

    for (uint32_t i = 0; i < length; i++)
    {
        sum += values[i];
    }

    return sum / length;
}

uint64_t istddev(const int64_t* values, uint32_t length)
{
    const int64_t mean = imean(values, length);
    uint64_t sumSquaredDifferences = 0;

    for (uint32_t i = 0; i < length; i++)
    {
        sumSquaredDifferences += ipow((uint64_t)(values[i] - mean), 2);
    }

    return isqrt(sumSquaredDifferences / length);
}
