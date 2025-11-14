/*
 * All rights reserved, (c) 2024, This software was developed and is the property of BOREAS TECHNOLOGIES INC.
 * Any use, reproduction and modification of this source code must be in compliance with BOREAS TECHNOLOGIES INC.
 */

#include "ramManager.h"

#include <bos-core/driver/bos1921Ram.h>
#include <string.h>

#include "hapticStudioImport.h"

static uint16_t currentRamAddr = 0;

bool ramManagerLoadHSFeedback(const Bos1921Handle* handle, const char* feedbackString, RamPlaybackCmdPayload* ramCtrl)
{
    if (!handle || hapticStudioImportIsValid(feedbackString) == false)
    {
        return false;
    }

    const size_t nbrOfWords = hapticStudioImportSizeInWord(feedbackString);

    if (nbrOfWords >= BOS1921_BUFFER_NB_SAMPLES)
    {
        return false;
    }

    uint16_t wave[nbrOfWords];
    memset(wave, 0, sizeof(wave));

    bool res = hapticStudioImportToBuffer(feedbackString, wave, nbrOfWords);

    const RamData ramData = {.startAddress = currentRamAddr, .data = wave, .length = nbrOfWords};

    res = res && bos1921RamWrite(handle, &ramData);

    if (res)
    {
        currentRamAddr += nbrOfWords;

        if (ramCtrl != NULL)
        {
            ramCtrl->startAddress = ramData.startAddress;
            ramCtrl->endAddress = ramData.startAddress + nbrOfWords - 1;
            ramCtrl->rpt = false;
            ramCtrl->repeatStartAddress = 0;
        }
    }

    return res;
}
