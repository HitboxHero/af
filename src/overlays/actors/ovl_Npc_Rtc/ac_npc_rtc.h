#ifndef AC_NPC_RTC_H
#define AC_NPC_RTC_H

#include "ultra64.h"
#include "m_actor.h"
#include "unk.h"

struct Game_Play;
struct Npc_Rtc;

typedef void (*Npc_RtcActionFunc)(struct Npc_Rtc*, struct Game_Play*);

typedef struct Npc_Rtc {
    /* 0x000 */ Actor actor;
    /* 0x174 */ u8 unk_174[0x590];
    /* 0x704 */ s32 animationIndex;
    /* 0x708 */ u8 unk_708[0x22];
    /* 0x72A */ u8 unk_72A;
    u8 unk_72B[0x79];
    /* 0x7A4 */ void (*thinkProc)(struct Npc_Rtc*, struct Game_Play*, s32);
    u8 unk_7A8[0x2C];
    /* 0x7D4 */ u8 requestPriority, requestAction, requestType;
    u8 unk_7D7[0x35];
    /* 0x80C */ u32 demoFlags;
    u8 unk_810[0x10C];
    /* 0x91C */ ActorFunc talkRequest;
    u8 unk_920[0xC];
    /* 0x92C */ s16 unk_92C;
    u8 unk_92E[0xA];
    /* 0x938 */ s32 talkIndex;
    u8 unk_93C[4];
    /* 0x940 */ Npc_RtcActionFunc talkProc;
    /* 0x944 */ s32 talkReady;
    u8 unk_948[4];
    /* 0x94C */ s32 thinkIndex;
    s32 talkCounter;
    /* 0x954 */ s32 unk_954, unk_958, timer;
} Npc_Rtc; // size = 0x960

#endif
