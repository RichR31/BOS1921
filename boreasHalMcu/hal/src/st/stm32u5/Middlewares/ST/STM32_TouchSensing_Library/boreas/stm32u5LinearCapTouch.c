#include <string.h>


#include "tsl.h"
#include "boreasHalMcu/utils.h"
#include "boreasHalMcu/drivers/capTouch/linearCapTouch.h"

typedef struct
{
    bool used;
    LinearCapTouch handle;
    LinearCapTouchInfo info;
    const TSL_LinRot_T* p_LinRot;
    LinearCapTouchListener listener;
}LinearSensorCtx;

static LinearSensorCtx ctx[TSLPRM_TOTAL_LNRTS];


static void updateInfo(LinearSensorCtx* sensorCtx)
{
    bool released = sensorCtx->p_LinRot->p_Data->StateId == TSL_STATEID_RELEASE;
    bool touchDetected = sensorCtx->p_LinRot->p_Data->StateId == TSL_STATEID_DETECT || sensorCtx->p_LinRot->p_Data->StateId == TSL_STATEID_TOUCH;
    bool positionIsValid = sensorCtx->p_LinRot->p_Data->PosChange==TSL_STATE_CHANGED;
    bool notifyListener = false;
    if (released && sensorCtx->info.state != RELEASED)
    {
        sensorCtx->info.state = RELEASED;
        sensorCtx->info.position = -1;
        notifyListener = true;
    }
    else if (touchDetected && positionIsValid && (sensorCtx->info.state != TOUCH || sensorCtx->info.position != sensorCtx->p_LinRot->p_Data->Position))
    {
        sensorCtx->info.state = TOUCH;
        sensorCtx->info.position = sensorCtx->p_LinRot->p_Data->Position;
        notifyListener = true;
    }

    if (notifyListener && sensorCtx->listener!= NULL)
    {
        sensorCtx->listener(&sensorCtx->handle, &sensorCtx->info);
    }
}

static bool getInfo(const LinearCapTouch* capTouch, LinearCapTouchInfo* info)
{
    if (capTouch && info)
    {
        const LinearSensorCtx* sensorCtx = container_of(capTouch, LinearSensorCtx, handle);
        memcpy(info, &sensorCtx->info, sizeof(LinearCapTouchInfo));
        return true;
    }
    return false;
}

static bool setListener(const LinearCapTouch* capTouch, LinearCapTouchListener listener)
{
    if (capTouch && listener)
    {
        LinearSensorCtx* sensorCtx = container_of(capTouch, LinearSensorCtx, handle);
        sensorCtx->listener = listener;
        return true;
    }
    return false;
}



const LinearCapTouch* stm32u5LinearCapTouchInit(const TSL_LinRot_T* linRot)
{
    if (linRot == NULL)
    {
        return NULL;
    }
    for (size_t i = 0; i < DATA_ARRAY_LENGTH(ctx); i++)
    {
        if (!ctx[i].used)
        {
            ctx[i].used = true;
            ctx[i].p_LinRot = linRot;
            ctx[i].handle.getInfo = getInfo;
            ctx[i].handle.setListener = setListener;
            ctx[i].info.state = RELEASED;
            ctx[i].info.position = -1;
            ctx[i].info.minPosition = 0;
            ctx[i].info.maxPosition = 1 << linRot->p_Param->Resolution;
            ctx[i].listener = NULL;
            return &ctx[i].handle;
        }
    }
    return NULL;
}
void stm32u5LinearCapTouchProcessData(void)
{
    for (size_t i = 0; i < DATA_ARRAY_LENGTH(ctx); i++)
    {
        if (ctx[i].used)
        {
            updateInfo(&ctx[i]);
        }
    }
}