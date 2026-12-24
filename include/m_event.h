#ifndef M_EVENT_H
#define M_EVENT_H

#include "ultra64.h"
#include "unk.h"
#include "lb_rtc.h"
#include "m_private_internals.h"

struct Actor;

typedef struct EventSaveInfo {
    /* 0x00 */ char unk00[0x2C];
    /* 0x2C */ lbRTC_time_c brokerEndTime;
    /* 0x34 */ s32 brokerUsed;
    /* 0x38 */ char unk38[4];
    /* 0x3C */ u16 brokerItems[3];
    /* 0x42 */ char unk42[6];
    /* 0x48 */ PersonalID_c peddlerSpokenIds[5];
    /* 0x98 */ u32 flags;
} EventSaveInfo; // size = 0x9C

typedef struct Event {
    /* 0x00 */ u8 day;
    /* 0x01 */ u8 hour;
    /* 0x02 */ u8 unk_02;
    /* 0x03 */ u8 unk_03;
    /* 0x04 */ u8 month;
    /* 0x05 */ u8 unk_05;
    /* 0x06 */ s16 changed_num;
    /* 0x08 */ s32 block_z;
    /* 0x0C */ s32 block_x;
} Event; // size = 0x10

// void func_8007D140_jp();
// void func_8007D180_jp();
void mEv_ClearEventSaveInfo(EventSaveInfo* eventSaveInfo);
void mEv_ClearEventInfo(void);
void func_8007D25C_jp(u32 event); /* GameCube mEv_EventON */
void func_8007D2B8_jp(u32 event); /* GameCube mEv_EventOFF */
s32 func_8007D318_jp(u32 event);
// void func_8007D36C_jp();
// void func_8007D3F0_jp();
// void func_8007D408_jp();
// void func_8007D418_jp();
void func_8007D42C_jp(void);
// void func_8007D43C_jp();
// void func_8007D44C_jp();
// void func_8007D460_jp();
// void func_8007D470_jp();
// void func_8007D490_jp();
// void func_8007D4A0_jp();
// void func_8007D4C4_jp();
// void func_8007D4D0_jp();
// void func_8007D4F4_jp();
// void func_8007D52C_jp();
// void func_8007D554_jp();
// void func_8007D578_jp();
// void func_8007D58C_jp();
// void func_8007D59C_jp();
s32 mEv_CheckRealArbeit(void);
// void func_8007D650_jp();
s32 mEv_CheckFirstJob(void);
// void func_8007D734_jp();
// void func_8007D784_jp();
s32 mEv_CheckFirstIntro(void);
// void func_8007D810_jp();
void mEv_SetGateway(void);
// void func_8007D880_jp();
void mEv_UnSetGateway(void);
s32 mEv_CheckTitleDemo(void);
s32 mEv_SetTitleDemo(s32 demo);
// void func_8007D930_jp();
// void func_8007D9C8_jp();
// void func_8007DA64_jp();
void mEv_GetEventWeather(s16*,s16*);
// void func_8007DACC_jp();
// void func_8007DB20_jp();
// void func_8007DBB0_jp();
// void func_8007DD84_jp();
// void func_8007DDE8_jp();
// void func_8007DE2C_jp();
// void func_8007DF04_jp();
// void func_8007DF98_jp();
// void func_8007E0FC_jp();
// void func_8007E140_jp();
// void func_8007E184_jp();
// void func_8007E1D8_jp();
// void func_8007E22C_jp();
// void func_8007E264_jp();
// void func_8007E3E8_jp();
// void func_8007E518_jp();
// void func_8007E60C_jp();
// void func_8007E690_jp();
// void func_8007E714_jp();
// void func_8007E780_jp();
// void func_8007EB6C_jp();
// void func_8007EC28_jp();
// void func_8007EC54_jp();
// void func_8007ECA0_jp();
// void func_8007ECD4_jp();
// void func_8007ED08_jp();
// void func_8007ED70_jp();
// void func_8007EED4_jp();
// void func_8007EF18_jp();
// void func_8007F1A8_jp();
// void func_8007F28C_jp();
// void func_8007F2D8_jp();
// void func_8007F318_jp();
// void func_8007F358_jp();
// void func_8007F6A0_jp();
// void func_8007F764_jp();
void mEv_init(Event* event);
void mEv_init_force(void*);
void mEv_2nd_init(Event* event);
// void func_8007F950_jp();
void mEv_run(Event* event);
void mEv_finish(Event* event);
s32 mEv_check_schedule(s32);
// void func_8007FD40_jp();
s32 mEv_set_status(s32,s32);
// void func_8007FE0C_jp();
void mEv_clear_status(s32, s16);
// void func_8007FEBC_jp();
s32 mEv_check_status(s32, s16);
s32 mEv_check_status_edge(s16);
void func_8007FFC4_jp(s32 event);
#define mEv_set_keep func_8007FFC4_jp
void func_80080000_jp(s32 event);
#define mEv_clear_keep func_80080000_jp
// void func_80080040_jp();
u8* func_80080080_jp(s32 event, u8 id);
// void func_80080200_jp();
u8* mEv_get_save_area(s32,s32);
// void func_800804AC_jp();
// void func_800806A0_jp();
// void func_800807E0_jp();
// void func_800808E0_jp();
// void func_80080A50_jp();
// void func_80080C68_jp();
// void func_80080D68_jp();
// void func_80080F0C_jp();
// void func_8008114C_jp();
// void func_80081360_jp();
void func_80081424_jp(void);
#define mEv_clear_rumor func_80081424_jp
s32 func_80081434_jp(s32 type);
#define mEv_spread_rumor func_80081434_jp
// void func_80081460_jp();
void func_800814B8_jp(s32 event, struct Actor* actor);
s32 func_800815F0_jp(u32 player);
#define mEv_LivePlayer func_800815F0_jp
s32 func_800816C0_jp(u32 player);
#define mEv_ArbeitPlayer func_800816C0_jp
// void func_8008172C_jp();
s32 func_80081800_jp(Event* event);
#define mEv_GetMonth func_80081800_jp
s32 func_8008180C_jp(Event* event);
#define mEv_GetDay func_8008180C_jp
s32 func_80081818_jp(Event* event);
#define mEv_GetHour func_80081818_jp
// void mEv_debug_print4f();
// void mEv_sp_debug_print4f();
s32 func_80081B98_jp(Event* event);
// void func_80081BA4_jp();
// void func_80081D24_jp();
s32 func_80081E38_jp(void);
#define mEv_someone_died func_80081E38_jp
void func_80081E48_jp(s32 type);

#endif
