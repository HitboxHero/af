#ifndef C_6A5B00_H
#define C_6A5B00_H

#include "ultra64.h"

/* GameCube source names for independently verified native equivalents. */
#define mEvMN_GetMapIdx func_80081EA0_jp
#define mEvMN_GetEventTypeMap func_80081EEC_jp
#define mEvMN_GetEventBlockKind func_80081F90_jp
#define mEvMN_GetJointNpcMax func_80081FE8_jp
#define mEvMN_GetEventSetUtInBlockMapIdx func_80082014_jp
#define mEvMN_GetEventSetUtInBlock func_800820B0_jp
#define mEvMN_GetNpcJointEv func_80082450_jp
#define mEvMN_SetNpcJointEv func_800828AC_jp
#define mEvMN_GetEventNpcName func_80082BD8_jp
#define mEvMN_GetJointEventRandomNpc func_80082DA0_jp
#define mEvMN_CheckLapPlayer func_80082E40_jp

s32 mEvMN_GetMapIdx(s32);
s32 mEvMN_GetEventTypeMap(void);
u32 mEvMN_GetEventBlockKind(s32);
s32 mEvMN_GetJointNpcMax(s32);
s32 mEvMN_GetEventSetUtInBlockMapIdx(s32*, s32*, s32, s32);
s32 mEvMN_GetEventSetUtInBlock(u16*, s32*, s32*, s32, s32);
void mEvMN_GetNpcJointEv(u8*, s32);
void mEvMN_SetNpcJointEv(u8*, s32);
void mEvMN_GetEventNpcName(u16*, s32, s32, s32);
s32 mEvMN_GetJointEventRandomNpc(u16*);
s32 mEvMN_CheckLapPlayer(s32, s32);

// void func_80081E60_jp();
// void func_80081F5C_jp();
// void func_80081FBC_jp();
// void func_80082168_jp();
// void func_800821B0_jp();
// void func_80082418_jp();
// void func_800824A4_jp();
// void func_8008256C_jp();
// void func_80082910_jp();
// void func_800829D4_jp();
// void func_80082B4C_jp();
// void func_80082C30_jp();
s32 mEvNM_CheckJointEvent(u16);

#endif
