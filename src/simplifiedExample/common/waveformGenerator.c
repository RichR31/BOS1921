/*
* All rights reserved, (c) 2024, This software was developed and is the property of BOREAS TECHNOLOGIES INC.
 * Any use, reproduction and modification of this source code must be in compliance with BOREAS TECHNOLOGIES INC.
*/

#include "waveformGenerator.h"

#include <math.h>

#include "bos1921.h"

size_t generateSinWave(uint16_t* buffer, size_t bufferInputMaxLength, int16_t maxV, int16_t minV, uint16_t freqHz, Bos1921SamplingRate samplingRate)
{
    if (!buffer || bufferInputMaxLength == 0 || maxV <= minV || freqHz <= 0 || maxV > MAX_AMPLITUDE || minV < MIN_AMPLITUDE)
    {
        return false;
    }

    // calculate nb of points per segment
    uint16_t nbSine = getSamplingRateFromEnum(samplingRate) / freqHz;

    if (nbSine > bufferInputMaxLength || nbSine == 0)
    {
        return 0;
    }

    float amplMv = ((maxV - minV) / 2);
    float offsetMv = ((maxV + minV) / 2);
    double theta0 = 2 * M_PI / nbSine;


    uint16_t index = 0;
    double phaseShift;

    // calculate phase
    if (minV >= 0)
    {
        phaseShift = -M_PI;
    }
    else if (maxV <= 0)
    {
        phaseShift = 0;
    }
    else if (offsetMv >= 0)
    {
        phaseShift = -M_PI - acosf(fabsf(offsetMv) / amplMv);
    }
    else
    {
        return false;
    }

    for (uint16_t iter = 0; iter < nbSine; iter++)
    {
        double radValue = cos((double)(theta0 * iter + phaseShift));
        buffer[index++] = volt2Reference((int32_t)((radValue * amplMv + offsetMv) * 1000000));
    }


    return index;
}
