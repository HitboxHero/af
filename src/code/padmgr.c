#include "global.h"
#include "padmgr.h"
#include "irqmgr.h"
#include "padsetup.h"

/* The original BSS allocation is 0x480; initialization also clears its
 * following 0x10-byte alignment region. Preserve both boundaries. */
typedef char PadmgrSizeCheck[(sizeof(Padmgr) == 0x480) ? 1 : -1];
typedef char PadmgrInputCheck[(offsetof(Padmgr, inputs) == 0x250) ? 1 : -1];
typedef char PadmgrPadsCheck[(offsetof(Padmgr, pads) == 0x2B0) ? 1 : -1];
typedef char PadmgrQueueCheck[(offsetof(Padmgr, serialQueue) == 0x4C) ? 1 : -1];
typedef char PadmgrCountCheck[(offsetof(Padmgr, controllerCount) == 0x2C8) ? 1 : -1];

extern Padmgr* D_8010F3F0_jp;
extern u32 D_8010F3F4_jp;

OSMesgQueue* padmgr_LockSerialMesgQ(void) {
    OSMesg msg;
    osRecvMesg(&D_8010F3F0_jp->serialQueue, &msg, OS_MESG_BLOCK);
    return (OSMesgQueue*)msg;
}

void padmgr_UnlockSerialMesgQ(OSMesgQueue* mq) {
    osSendMesg(&D_8010F3F0_jp->serialQueue, (OSMesg)mq, OS_MESG_BLOCK);
}

void padmgr_LockContData(void) {
    osRecvMesg(&D_8010F3F0_jp->inputQueue, NULL, OS_MESG_BLOCK);
}

void padmgr_UnlockContData(void) {
    osSendMesg(&D_8010F3F0_jp->inputQueue, NULL, OS_MESG_BLOCK);
}

s32 func_800D6AD4_jp(s32 channel) {
    return D_8010F3F0_jp->pakType[channel];
}

void func_800D6AEC_jp(void) {
    D_8010F3F0_jp->unk_47C = D_8010F3F0_jp->controllerCount * 3;
}

void func_800D6B0C_jp(s32 channel, s32 value) {
    D_8010F3F0_jp->unk_2D1[channel] = value;
    D_8010F3F0_jp->unk_47D = 240;
}

#pragma GLOBAL_ASM("asm/jp/nonmatchings/code/padmgr/func_800D6B34_jp.s")

#pragma GLOBAL_ASM("asm/jp/nonmatchings/code/padmgr/padmgr_PakConnectCheck.s")

#include "m_debug.h"
#include "fault.h"
extern char RO_STR_80117F58_jp[];

void padmgr_HandleDoneReadPadMsg(void) {
    Input* input = D_8010F3F0_jp->inputs;
    OSContPad* pad = D_8010F3F0_jp->pads;
    s32 i;
    s32 trigger;
    for (i = 0; i < D_8010F3F0_jp->controllerCount; i++) {
        input->prev = input->cur;
        if (D_8010F3F0_jp->controllerType[i] == 1) {
            switch (pad->errno) {
                case 0:
                    input->cur = *pad;
                    if (D_8010F3F0_jp->controllerType[i] == 0) {
                        D_8010F3F0_jp->controllerType[i] = 1;
                    }
                    break;
                case 4:
                    input->cur = input->prev;
                    break;
                case 8:
                    input->cur.button = 0;
                    input->cur.stick_x = 0;
                    input->cur.stick_y = 0;
                    input->cur.errno = pad->errno;
                    if (D_8010F3F0_jp->controllerType[i] != 0) {
                        D_8010F3F0_jp->controllerType[i] = 0;
                        D_8010F3F0_jp->pakType[i] = 0;
                        D_8010F3F0_jp->unk_2D5[i] = 0xFF;
                    }
                    break;
                default:
                    fault_AddHungupAndCrash(RO_STR_80117F58_jp, 358);
                    break;
            }
        } else {
            input->cur.button = 0;
            input->cur.stick_x = 0;
            input->cur.stick_y = 0;
            input->cur.errno = pad->errno;
        }
        trigger = input->prev.button ^ input->cur.button;
        trigger |= SREG(16 + i);
        input->press.button |= (u16)(trigger & input->cur.button);
        input->rel.button |= (u16)(trigger & input->prev.button);
        pad_correct_stick(input);
        input->press.stick_x += (s8)(input->cur.stick_x - input->prev.stick_x);
        input->press.stick_y += (s8)(input->cur.stick_y - input->prev.stick_y);
        input++;
        pad++;
    }
}

/* Classify connected hardware from the native controller query response. */
void padmgr_ConnectCheck(void) {
    s32 i;
    u32 mask = 0;
    for (i = 0; i < D_8010F3F0_jp->controllerCount; i++) {
        if (D_8010F3F0_jp->status[i].errno == 0) {
            switch (D_8010F3F0_jp->status[i].type & CONT_TYPE_MASK) {
                case CONT_TYPE_NORMAL:
                    mask |= 1 << i;
                    if (!D_8010F3F0_jp->controllerType[i]) {
                        D_8010F3F0_jp->controllerType[i] = 1;
                    }
                    break;
                case CONT_TYPE_MOUSE:
                    if (!D_8010F3F0_jp->controllerType[i]) {
                        D_8010F3F0_jp->controllerType[i] = 3;
                    }
                    break;
                case CONT_TYPE_VOICE:
                    if (!D_8010F3F0_jp->controllerType[i]) {
                        D_8010F3F0_jp->controllerType[i] = 4;
                        D_8010F3F0_jp->pakType[i] = 0;
                    }
                    break;
                default:
                    if (!D_8010F3F0_jp->controllerType[i]) {
                        D_8010F3F0_jp->controllerType[i] = 255;
                    }
                    break;
            }
        } else if (D_8010F3F0_jp->controllerType[i] != 0) {
            if (D_8010F3F0_jp->controllerType[i] == 1) {
                D_8010F3F0_jp->pakType[i] = 0;
                D_8010F3F0_jp->unk_2D5[i] = 255;
            }
            D_8010F3F0_jp->controllerType[i] = 0;
        }
    }
    D_8010F3F0_jp->connectedMask = mask;
}

/* Read pads, query status, and publish the sampled input under the original locks. */
void padmgr_HandleRetraceMsg(void) {
    OSMesgQueue* mq = padmgr_LockSerialMesgQ();
    osContStartReadData(mq);
    if (D_8010F3F0_jp->rumbleRetraceCallback != NULL) {
        D_8010F3F0_jp->rumbleRetraceCallback(D_8010F3F0_jp->rumbleRetraceArg);
    }
    osRecvMesg(mq, NULL, OS_MESG_BLOCK);
    osContGetReadData(D_8010F3F0_jp->pads);
    bzero(&D_8010F3F0_jp->pads[2], sizeof(OSContPad) * 2);
    if (D_8010F3F0_jp->prenmi) {
        bzero(D_8010F3F0_jp->pads, sizeof(D_8010F3F0_jp->pads));
    }
    osContStartQuery(mq);
    osRecvMesg(mq, NULL, OS_MESG_BLOCK);
    osContGetQuery(D_8010F3F0_jp->status);
    padmgr_UnlockSerialMesgQ(mq);
    padmgr_ConnectCheck();
    padmgr_LockContData();
    padmgr_HandleDoneReadPadMsg();
    if (D_8010F3F0_jp->inputRetraceCallback != NULL) {
        D_8010F3F0_jp->inputRetraceCallback(D_8010F3F0_jp->inputRetraceArg);
    }
    padmgr_UnlockContData();
    mq = padmgr_LockSerialMesgQ();
    padmgr_PakConnectCheck(mq);
    padmgr_UnlockSerialMesgQ(mq);
    D_8010F3F4_jp++;
}

void padmgr_HandlePreNMIMsg(void) {
    D_8010F3F0_jp->prenmi = 1;
}

void padmgr_RequestPadData_NonLock(Input inputs[4], s32 flag) {
    s32 i;
    Input* source = D_8010F3F0_jp->inputs;
    Input* input = inputs;
    s32 trigger;

    for (i = 0; i < D_8010F3F0_jp->controllerCount; i++) {
        if (flag) {
            *input = *source;
            source->press.button = 0;
            source->press.stick_x = 0;
            source->press.stick_y = 0;
            source->rel.button = 0;
        } else {
            input->prev = input->cur;
            input->cur = source->cur;
            trigger = input->prev.button ^ input->cur.button;
            input->press.button = trigger & input->cur.button;
            input->rel.button = trigger & input->prev.button;
            pad_correct_stick(input);
            input->press.stick_x += (s8)(input->cur.stick_x - input->prev.stick_x);
            input->press.stick_y += (s8)(input->cur.stick_y - input->prev.stick_y);
        }

        source++;
        input++;
    }
}

void padmgr_RequestPadData(Input inputs[4], s32 arg1) {
    padmgr_LockContData();
    padmgr_RequestPadData_NonLock(inputs, arg1);
    padmgr_UnlockContData();
}

/* Retain the prior snapshot and error state; clear current buttons and stick. */
void padmgr_ClearPadData(Input inputs[4]) {
    s32 i;
    Input* input = inputs;
    for (i = 0; i < D_8010F3F0_jp->controllerCount; i++, input++) {
        input->prev = input->cur;
        input->cur.button = 0;
        input->cur.stick_x = 0;
        input->cur.stick_y = 0;
        input->press = input->cur;
        input->rel = input->cur;
    }
}

#pragma GLOBAL_ASM("asm/jp/nonmatchings/code/padmgr/padmgr_MainProc.s")

void padmgr_Init(OSMesgQueue* mq, OSId id, OSPri priority, void* stack) {
    bzero(D_8010F3F0_jp, 0x490);
    osCreateMesgQueue(&D_8010F3F0_jp->irqQueue, D_8010F3F0_jp->irqMsgs, 8);
    irqmgr_AddClient(&D_8010F3F0_jp->irqClient, &D_8010F3F0_jp->irqQueue);
    osCreateMesgQueue(&D_8010F3F0_jp->serialQueue, &D_8010F3F0_jp->serialMsg, 1);
    padmgr_UnlockSerialMesgQ(mq);
    osCreateMesgQueue(&D_8010F3F0_jp->inputQueue, &D_8010F3F0_jp->inputMsg, 1);
    padmgr_UnlockContData();
    PadSetup_Init(mq, &D_8010F3F0_jp->connectedMask, D_8010F3F0_jp->status);
    D_8010F3F0_jp->controllerCount = MAXCONTROLLERS;
    osContSetCh(D_8010F3F0_jp->controllerCount);
    osCreateThread(&D_8010F3F0_jp->thread, id, padmgr_MainProc, D_8010F3F0_jp, stack, priority);
    osStartThread(&D_8010F3F0_jp->thread);
}

s32 func_800D763C_jp(s32 channel) {
    return D_8010F3F0_jp->pakType[channel] == 3;
}

s32 func_800D765C_jp(s32 channel) {
    return D_8010F3F0_jp->pakType[channel] != 0;
}

s32 padmgr_isConnectedAnyPak(s32 channel) {
    return D_8010F3F0_jp->controllerType[channel] == 1;
}
