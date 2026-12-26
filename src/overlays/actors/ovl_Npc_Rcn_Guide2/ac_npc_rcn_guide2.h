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
    /* 0x174 */ u8 unk_174[0x630];
    /* 0x7A4 */ void (*thinkProc)(struct Npc_Rcn_Guide2*, struct Game_Play*, s32);
    /* 0x7A8 */ u8 unk_7A8[0x1D];
    /* 0x7C5 */ u8 actionIndex;
    /* 0x7C6 */ u8 actionStep;
    /* 0x7C7 */ u8 unk_7C7[0x36];
    /* 0x7FD */ u8 hideRequest;
    /* 0x7FE */ u8 unk_7FE[0x11E];
    /* 0x91C */ s32 (*listenProc)(void);
    /* 0x920 */ u8 unk_920[0x20];
    /* 0x940 */ s32 jobState;
    /* 0x944 */ void (*talkProc)(struct Npc_Rcn_Guide2*);
    /* 0x948 */ s32 talkIndex;
    /* 0x94C */ s32 demoState;
    /* 0x950 */ Npc_Rcn_Guide2ActionFunc action;
    /* 0x954 */ s32 waitTimer;
    /* 0x958 */ s32 dailySpeakFlag;
    /* 0x95C */ s32 canAskAgain;
} Npc_Rcn_Guide2; // size = 0x960

#endif
