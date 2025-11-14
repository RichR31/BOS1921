/*
 * All rights reserved, (c) 2025, This software was developed and is the property of BOREAS TECHNOLOGIES INC.
 * Any use, reproduction and modification of this source code must be in compliance with BOREAS TECHNOLOGIES INC.
 */

#include "slotCard.h"

typedef struct
{
    const Bos1921Handle* bos1921Handle;
    uint8_t slotId;
} SlotCard;

typedef struct
{
    SlotCard slotCard[BOS1921_NBR_OF_INSTANCE];
    size_t nbrActive;
} SlotCards;

static SlotCards slotCards;


bool slotCardAddHapticDrivers(const Bos1921Handle* handle, uint8_t slotId)
{
    if (slotCards.nbrActive >= BOS1921_NBR_OF_INSTANCE || handle == NULL)
    {
        return false;
    }

    slotCards.slotCard[slotCards.nbrActive].bos1921Handle = handle;
    slotCards.slotCard[slotCards.nbrActive].slotId = slotId;
    slotCards.nbrActive++;

    return true;
}

size_t slotCardGetNbrOfHapticDriverInstance(void)
{
    return slotCards.nbrActive;
}

size_t slotCardGetNbrOfHapticDriverSupported(void)
{
    return BOS1921_NBR_OF_INSTANCE;
}

bool slotCardGetSlotIdFromHapticDriver(const Bos1921Handle* handle, uint8_t* slotId)
{
    bool res = false;

    for (size_t i = 0; i < slotCards.nbrActive; i++)
    {
        if (slotCards.slotCard[i].bos1921Handle == handle)
        {
            *slotId = slotCards.slotCard[i].slotId;
            res = true;
            break;
        }
    }

    return res;
}

const Bos1921Handle* slotCardGetHapticDriverBySlotId(uint8_t slotId)
{
    const Bos1921Handle* res = NULL;

    for (size_t i = 0; i < slotCards.nbrActive; i++)
    {
        if (slotCards.slotCard[i].slotId == slotId)
        {
            res = slotCards.slotCard[i].bos1921Handle;
            break;
        }
    }

    return res;
}

size_t slotCardGetAllActiveHapticDrivers(const Bos1921Handle** handle, size_t maxNbrHDriver)
{
    if (handle == NULL || maxNbrHDriver < slotCards.nbrActive)
    {
        return false;
    }

    for (size_t i = 0; i < slotCards.nbrActive; i++)
    {
        handle[i] = slotCards.slotCard[i].bos1921Handle;
    }

    return slotCards.nbrActive;
}
