// Copyright (c) 2024 Boreas Technologies All rights reserved.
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

#include "application.h"

#include <assert.h>
#include <boreasHalMcu/utils.h>
#include <bos-core/driver/bos1921Output.h>
#include <bos-core/driver/bosOutputEvent.h>
#include <bos-core/event/eventBus.h>
#include <bos-core/stream/bosIcStream.h>
#include <stdint.h>
#include <stdlib.h>

#include "hapticStudioImport.h"

#define SAMPLING_RATE_KSPS (8)
#define FIFO_START_ADDRESS (0)
#define AMPLTITUDE_PERCENTAGE (100)

/*****************  CONFIGURATION - EDITED BY USER *****************/
// Sweep, Samples count: 737, Sample rate: 8ksps
static const char* HAPTIC_STUDIO_WAVEFORM_EXPORT =
    "00020009001400230036004D0069008800AA00D000F901240152018101B201E50217024B027D02B002E00310033E0369039103B603D903F604"
    "100425043604420449044B0448044004330421040A03EE03CE03AA03820357032902F802C50290025A022401ED01B70182014F011D00EE00C2"
    "009A00760055003A00240013000700010001000700120023003900550076009C00C500F301240158018E01C70200023A027302AC02E4031903"
    "4D037C03A803CF03F2040F042804390445044B0449044304340421040703E703C2039703690336030002C7028C0250021301D6019A01600127"
    "00F300C10096006D004C002F001A000A0002000100070014002800430064008B00B800E9011F0158019501D302140252029302D0030D034503"
    "7A03AA03D503FA0419043004410449044B04440435041F040203DE03B30382034D031302D502950253021001CE018C014D011100D900A60079"
    "00520032001A000900020002000B001C00350056007F00AE00E3011D015C019E01E20227026D02B102F30332036D03A303D203FA041B043404"
    "44044B0449043D0429040C03E703BA0386034D030E02CB0285023E01F501AE0168012700E800B0007E00540031001800070001000400110028"
    "0047007000A000D801160159019F01E90233027D02C7030C034F038A03C103EE041404300443044B0448043C0424040403D903A7036C032C02"
    "E6029C0250020301B6016C012500E300A8007400490027001000030001000B0020003F0068009B00D60117015F01AB01F90248029802E4032D"
    "037003AC03E0040B042B0441044B0448043B042103FD03CE03960356030F02C30273022201D00180013400ED00AD007600480025000D000100"
    "030010002A004F008000BA00FC0147019501E8023B028F02E0032D037403B303E8041404330446044B0444042F040E03E103A90368031F02D0"
    "027C022601D0017C012C00E200A10068003B001A000700000009001E0041007000AA00EF013A018D01E3023B029302E80338038103C103F704"
    "20043C044A0449043A041D03F203BB0379032E02DB0284022A01D00178012500D80095005C00310012000300020011002F005A009300D70125"
    "017901D3022F028B02E40338038403C603FD04260440044B04460431040D03DB039B035102FE02A5024801E9018C013400E3009C005F003100"
    "120002000300150037006700A600EF0143019D01FD025D02BC0316036903B203EE041D043C044A04470433040E03DA0398034B02F302960233"
    "01D20172011800C800810049001F00080001000C00290057009400DE0133019001F2025602B90316036D03B703F504230440044B0443042A03"
    "FD03C20377032302C4026001FA0196013600DF009300540026000A0000000B00270056009600E3013C019E0204026C02D10330038603CF0409"
    "04320447044A0437041303DB0394033F02E0027A021001A8014400E800980057002700090001000C002D006000A400F7015501BC0227029102"
    "F8035703AA03EF04210441044B0440042103ED03A8035402F3028B021E01B2014A00EB0098005400240007000100110035006E00B801110176"
    "01E1025002BD0324038003D0040C043604490447042E03FE03BC03690308029E022E01BE015300EF009A00540023000600020014003D007B00"
    "CA012A01930204027502E4034A03A403EE04230443044B043B041303D70386032702BC024A01D7016600FF00A4005B0025000700010014003F"
    "007F00D3013601A40218028D02FD036403BC0401043104480448042C03FA03B2035702EE027C02050190012200C0006E0032000C0001000F00"
    "36007600C9012E019E0215028D0300036903C204080435044A0444042403EB039B033A02CA025301D9016300F60099004F001C000300050023"
    "005A00A80109017901F1026D02E4035303B203FD043104490446042703EE039D033A02C7024D01D0015800EA008D004400150001000A002F00"
    "6F00C5012F01A5022202A00317038203D9041B0441044B0437040703BD035D02ED027101F101750101009E0050001A0003";

// If true waveform will run continuously, else it will run only once
static const bool PLAY_CONTINUOUSLY = true;
/*******************************************************************/

/*****************  HW PROFILE CONFIGURATION - EDITED BY USER *****************/

// This file is auto-generated by Haptic Studio. Do not edit manually.

const HSRegister defaultHsRegisters[] = {};

const HSHwProfile profile = {.registers = defaultHsRegisters, .nbrRegisters = DATA_ARRAY_LENGTH(defaultHsRegisters)};
/*************************  PRIVATE SECTION *************************/

static bool loadHwProfileRegs(const ApplicationContext* ctx)
{
    bool res = true;
    for (size_t i = 0; res && i < DATA_ARRAY_LENGTH(ctx->bos1921Handle); i++)
    {
        const Bos1921Handle* driver = ctx->bos1921Handle[i];
        if (!driver)
        {
            continue;
        }
        res = hapticStudioImportHwProfile(driver, &profile);
    }
    return res;
}

static FifoBuffer fifoBuffer;

typedef struct
{
    const Bos1921Handle* handle;
    const Button* userButton;
    const RgbLed* led;
    const BosStream* stream;
    bool playing;
} FifoContext;

static FifoContext fifoCtx;

static void manageLed(void)
{
    if (fifoCtx.led != NULL)
    {
        fifoCtx.playing ? fifoCtx.led->turnOn(fifoCtx.led, RGB_LED_COLOR_BLUE) : fifoCtx.led->turnOff(fifoCtx.led);
    }
}

static void userButtonCallback(const Button* button, void* arg, ButtonState newState)
{
    (void)button;
    (void)arg;
    onUserBtnEvent(newState == BUTTON_STATE_PRESS);
}

bool initUserButton(const Button* btn)
{
    bool res = false;
    if (btn)
    {
        res = btn->registerCallback(btn, userButtonCallback, NULL);
    }
    return res;
}

static bool start()
{
    if (fifoCtx.playing || fifoCtx.stream != NULL)
    {
        return false;
    }

    fifoCtx.stream =
        bosIcStreamCreate(fifoBuffer.data, fifoBuffer.contentSize, AMPLTITUDE_PERCENTAGE, SAMPLING_RATE_KSPS,
                          &bos1921GetIoDescriptoWithPiezoLimits(fifoCtx.handle)->out, STREAM_DATA_FORMAT_BOS_IC_FIFO);

    if (fifoCtx.stream == NULL)
    {
        return false;
    }

    FifoCtrl fifoCtrl;
    fifoCtrl.isContinuous = PLAY_CONTINUOUSLY ? true : false;
    fifoCtrl.stream = fifoCtx.stream;

    fifoCtx.playing = bos1921OutputPlayFifo(fifoCtx.handle, SAMPLING_RATE_KSPS, &fifoCtrl);

    return fifoCtx.playing;
}

static bool stop()
{
    return bos1921OutputStopFifo(fifoCtx.handle);
    ;
}

static void onBos1921OutputEvent(EventType type, uint32_t eventId, const void* data, size_t length, void* arg)
{
    (void)arg;

    if (length != sizeof(BosOutputEvent) || data == NULL)
    {
        return;
    }

    if (type == EVENT_TYPE_BOS_IC_OUTPUT && eventId == BOS_OUTPUT_EVENT_ID_HAPTIC_DONE)
    {
        bos1921SetPowerState(fifoCtx.handle, BOS_POWER_STATE_IDLE);
        fifoCtx.playing = false;
        if (fifoCtx.stream != NULL)
        {
            fifoCtx.stream->close(fifoCtx.stream);
            fifoCtx.stream = NULL;
        }
        manageLed();
    }
}

/*************************  PUBLIC SECTION *************************/
bool applicationInit(const ApplicationContext* ctx)
{
    fifoCtx.playing = false;
    fifoCtx.handle = ctx->bos1921Handle[BOS1921_SLOT_A];
    fifoCtx.led = ctx->rgbLed[RGB_LED_BOS1921_SLOT_A];
    fifoCtx.userButton = ctx->userButton;

    bool res = fifoCtx.handle != NULL;
    res = res && initUserButton(fifoCtx.userButton);
    res = res && eventBusSubscribe(onBos1921OutputEvent, EVENT_TYPE_BOS_IC_OUTPUT);
    res = res && loadHwProfileRegs(ctx);
    res = res && hapticStudioImportToFifo(HAPTIC_STUDIO_WAVEFORM_EXPORT, &fifoBuffer);

    return res;
}

void onUserBtnEvent(bool isPressed)
{
    if (isPressed)
    {
        if (fifoCtx.playing)
        {
            stop();
            manageLed();
        }
        if (!fifoCtx.playing)
        {
            start();
            manageLed();
        }
    }
}
