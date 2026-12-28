#ifndef AC_NPC_P_SEL_H
#define AC_NPC_P_SEL_H

#include "ultra64.h"
#include "m_actor.h"
#include "unk.h"

struct Game_Play;
struct Npc_P_Sel;

typedef void (*Npc_P_SelActionFunc)(struct Npc_P_Sel*, struct Game_Play*);

typedef struct Npc_P_Sel {
    /* 0x000 */ Actor actor;
    /* 0x174 */ u8 unk_174[0x590];
    /* 0x704 */ s32 animationIndex;
    /* 0x708 */ u8 unk_708[0x22];
    /* 0x72A */ u8 unk_72A;
    u8 unk_72B[0x79];
    /* 0x7A4 */ void (*thinkProc)(struct Npc_P_Sel*, struct Game_Play*, s32);
    u8 unk_7A8[0x2C];
    /* 0x7D4 */ u8 requestPriority, requestAction, requestType;
    u8 unk_7D7[0x145];
    /* 0x91C */ ActorFunc talkRequest;
    u8 unk_920[0xC];
    /* 0x92C */ s16 unk_92C;
    u8 unk_92E[0xA];
    /* 0x938 */ s32 talkIndex, afterVoice;
    /* 0x940 */ Npc_P_SelActionFunc talkProc;
    s32 unk_944, talkCounter;
    s32 timer, unk_950;
} Npc_P_Sel; // size = 0x954

#endif
