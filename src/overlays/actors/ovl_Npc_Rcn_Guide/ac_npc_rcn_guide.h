#ifndef AC_NPC_RCN_GUIDE_H
#define AC_NPC_RCN_GUIDE_H

#include "ultra64.h"
#include "m_actor.h"
#include "unk.h"

struct Game_Play;
struct Npc_Rcn_Guide;

typedef void (*Npc_Rcn_GuideActionFunc)(struct Npc_Rcn_Guide*, struct Game_Play*);

typedef struct Npc_Rcn_Guide {
    /* 0x000 */ Actor actor;
    /* 0x174 */ u8 unk_174[0x630];
    /* 0x7A4 */ void (*scheduleProc)(struct Npc_Rcn_Guide*, struct Game_Play*, s32);
    /* 0x7A8 */ u8 unk_7A8[0x1D];
    /* 0x7C5 */ u8 unk_7C5;
    /* 0x7C6 */ u8 unk_7C6;
    /* 0x7C7 */ u8 unk_7C7[0xD];
    /* 0x7D4 */ u8 requestPriority;
    /* 0x7D5 */ u8 requestAction;
    /* 0x7D6 */ u8 requestType;
    /* 0x7D7 */ u8 unk_7D7;
    /* 0x7D8 */ u8 requestArgs[12];
    /* 0x7E4 */ u8 unk_7E4[0x19];
    /* 0x7FD */ u8 unk_7FD;
    /* 0x7FE */ u8 unk_7FE[0x11E];
    /* 0x91C */ s32 (*listenProc)(void);
    /* 0x920 */ u8 unk_920[0x18];
    /* 0x938 */ s32 thinkState;
    /* 0x93C */ s32 nextThinkState;
    /* 0x940 */ Npc_Rcn_GuideActionFunc thinkProc;
    /* 0x944 */ s32 demoState;
    /* 0x948 */ Npc_Rcn_GuideActionFunc talkProc;
    /* 0x94C */ u8 unk_94C;
    /* 0x94D */ u8 path;
    /* 0x94E */ u8 unk_94E[2];
    /* 0x950 */ s32 blockX;
    /* 0x954 */ s32 blockZ;
} Npc_Rcn_Guide; // size = 0x958

#endif
