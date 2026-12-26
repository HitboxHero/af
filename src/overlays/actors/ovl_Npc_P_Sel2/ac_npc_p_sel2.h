#ifndef AC_NPC_P_SEL2_H
#define AC_NPC_P_SEL2_H

#include "ultra64.h"
#include "m_actor.h"
#include "unk.h"

struct Game_Play;
struct Npc_P_Sel2;

typedef void (*Npc_P_Sel2ActionFunc)(struct Npc_P_Sel2*, struct Game_Play*);

typedef struct Npc_P_Sel2 {
    /* 0x000 */ Actor actor;
    /* 0x174 */ u8 unk_174[0x630];
    /* 0x7A4 */ void (*scheduleProc)(struct Npc_P_Sel2*, struct Game_Play*, s32);
    /* 0x7A8 */ u8 unk_7A8[0x1E];
    /* 0x7C6 */ u8 scheduleState;
    /* 0x7C7 */ u8 unk_7C7[0xD];
    /* 0x7D4 */ u8 unk_7D4;
    /* 0x7D5 */ u8 unk_7D5;
    /* 0x7D6 */ u8 unk_7D6;
    /* 0x7D7 */ u8 unk_7D7[0x145];
    /* 0x91C */ Npc_P_Sel2ActionFunc talkRequest;
    /* 0x920 */ u8 unk_920[0x18];
    /* 0x938 */ s32 talkIndex;
    /* 0x93C */ Npc_P_Sel2ActionFunc talkProc;
    /* 0x940 */ s32 talkEnded;
    /* 0x944 */ s32 playerCount;
    /* 0x948 */ s32 selectedSlot;
    /* 0x94C */ s32 message;
    /* 0x950 */ u8 unk_950;
    /* 0x951 */ u8 unk_951;
    /* 0x952 */ u8 unk_952[2];
} Npc_P_Sel2; // size = 0x954

#endif
