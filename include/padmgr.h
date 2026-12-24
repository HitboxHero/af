#ifndef PADMGR_H
#define PADMGR_H

#include "ultra64.h"
#include "libu64/pad.h"
#include "unk.h"
#include "irqmgr.h"

typedef struct Padmgr {
    /* 0x000 */ u8 connectedMask;
    /* 0x004 */ void (*rumbleRetraceCallback)(void*);
    /* 0x008 */ void* rumbleRetraceArg;
    /* 0x00C */ void (*inputRetraceCallback)(void*);
    /* 0x010 */ void* inputRetraceArg;
    /* 0x014 */ OSContStatus status[MAXCONTROLLERS];
    /* 0x024 */ OSMesg serialMsg;
    /* 0x028 */ OSMesg inputMsg;
    /* 0x02C */ OSMesg irqMsgs[8];
    /* 0x04C */ OSMesgQueue serialQueue;
    /* 0x064 */ OSMesgQueue inputQueue;
    /* 0x07C */ OSMesgQueue irqQueue;
    /* 0x094 */ IrqmgrClient irqClient;
    /* 0x09C */ u8 unk_09C[4];
    /* 0x0A0 */ OSThread thread;
    /* 0x250 */ Input inputs[MAXCONTROLLERS];
    /* 0x2B0 */ OSContPad pads[MAXCONTROLLERS];
    /* 0x2C8 */ u8 controllerCount;
    /* 0x2C9 */ u8 controllerType[MAXCONTROLLERS];
    /* 0x2CD */ u8 pakType[MAXCONTROLLERS];
    /* 0x2D1 */ u8 unk_2D1[MAXCONTROLLERS];
    /* 0x2D5 */ u8 unk_2D5[MAXCONTROLLERS];
    /* 0x2D9 */ u8 unk_2D9[0x47C - 0x2D9];
    /* 0x47C */ u8 unk_47C;
    /* 0x47D */ u8 unk_47D;
    /* 0x47E */ u8 prenmi;
    /* 0x47F */ u8 unk_47F;
} Padmgr; // size = 0x480

#define PADMGR_SET_RETRACE_CALLACK(callback, arg) \
    do {                                                  \
        padmgr_class.inputRetraceCallback = (callback);           \
        padmgr_class.inputRetraceArg = (arg);             \
    } while (0)

#define PADMGR_UNSET_RETRACE_CALLACK(callback, param) \
do { \
  Padmgr* mgr = &padmgr_class; \
  if (mgr->inputRetraceCallback == (callback) && mgr->inputRetraceArg == (param)) { \
        mgr->inputRetraceCallback = NULL; \
        mgr->inputRetraceArg = NULL; \
  } \
} while (0)


OSMesgQueue* padmgr_LockSerialMesgQ(void);
void padmgr_UnlockSerialMesgQ(OSMesgQueue*);
void padmgr_LockContData(void);
void padmgr_UnlockContData(void);
s32 func_800D6AD4_jp(s32 channel);
void func_800D6AEC_jp(void);
void func_800D6B0C_jp(s32 channel, s32 value);
// void func_800D6B34_jp();
void padmgr_PakConnectCheck(OSMesgQueue*);
void padmgr_HandleDoneReadPadMsg(void);
void padmgr_ConnectCheck(void);
void padmgr_HandleRetraceMsg(void);
void padmgr_HandlePreNMIMsg(void);
void padmgr_RequestPadData_NonLock(Input*, s32);
void padmgr_RequestPadData(Input inputs[4], s32 arg1);
void padmgr_ClearPadData(Input inputs[4]);
void padmgr_MainProc(void*);
void padmgr_Init(OSMesgQueue*, OSId, OSPri, void*);
s32 func_800D763C_jp(s32 channel);
s32 func_800D765C_jp(s32 channel);
s32 padmgr_isConnectedAnyPak(s32 arg0);

extern Padmgr padmgr_class;

#endif
