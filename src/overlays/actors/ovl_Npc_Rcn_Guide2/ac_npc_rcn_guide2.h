#ifndef AC_NPC_RCN_GUIDE2_H
#define AC_NPC_RCN_GUIDE2_H

#include "ultra64.h"
#include "m_actor.h"
#include "unk.h"

struct Game_Play;
struct Npc_Rcn_Guide2;

typedef void (*Npc_Rcn_Guide2ActionFunc)(struct Npc_Rcn_Guide2*, struct Game_Play*);

typedef struct Npc_Rcn_Guide2 {
    /* 0x000 */ Actor actor;
    /* 0x174 */ u8 unk_174[0x651];
    /* 0x7C5 */ u8 unk_7C5;
    /* 0x7C6 */ u8 unk_7C6;
    /* 0x7C7 */ u8 unk_7C7[0x155];
    /* 0x91C */ s32 (*listenProc)(void);
    /* 0x920 */ u8 unk_920[0x20];
    /* 0x940 */ s32 jobState;
    /* 0x944 */ void (*talkProc)(struct Npc_Rcn_Guide2*);
    /* 0x948 */ s32 talkIndex;
    /* 0x94C */ s32 demoState;
    /* 0x950 */ Npc_Rcn_Guide2ActionFunc action;
    /* 0x954 */ s32 waitTimer;
    /* 0x958 */ u8 unk_958[4];
    /* 0x95C */ s32 unk_95C;
} Npc_Rcn_Guide2; // size = 0x960

#endif
