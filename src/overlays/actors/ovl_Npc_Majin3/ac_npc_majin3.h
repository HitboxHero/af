#ifndef AC_NPC_MAJIN3_H
#define AC_NPC_MAJIN3_H

#include "ultra64.h"
#include "m_actor.h"
#include "unk.h"

struct Game_Play;
struct Npc_Majin3;

typedef void (*Npc_Majin3ActionFunc)(struct Npc_Majin3*, struct Game_Play*);

typedef struct Npc_Majin3 {
    /* 0x000 */ Actor actor;
    /* 0x174 */ u8 unk_174[0x14];
    /* 0x188 */ s32 animationState;
    /* 0x18C */ u8 unk_18C[0x578];
    /* 0x704 */ s32 animationIndex;
    /* 0x708 */ u8 unk_708[0x9C];
    /* 0x7A4 */ void (*thinkProc)(struct Npc_Majin3*, struct Game_Play*, s32);
    /* 0x7A8 */ u8 unk_7A8[0x18];
    /* 0x7C0 */ void (*scheduleProc)(struct Npc_Majin3*, struct Game_Play*, s32);
    /* 0x7C4 */ u8 unk_7C4;
    /* 0x7C5 */ u8 actionIndex;
    /* 0x7C6 */ u8 actionStep;
    /* 0x7C7 */ u8 unk_7C7[9];
    /* 0x7D0 */ void (*specialActionProc)(struct Npc_Majin3*, struct Game_Play*, s32);
    /* 0x7D4 */ u8 requestPriority;
    /* 0x7D5 */ u8 requestAction;
    /* 0x7D6 */ u8 requestType;
    /* 0x7D7 */ u8 unk_7D7[0x26];
    /* 0x7FD */ u8 hideRequest;
    /* 0x7FE */ u8 unk_7FE[0x11E];
    /* 0x91C */ ActorFunc talkRequest;
    /* 0x920 */ s32 (*talkInit)(Actor*, struct Game_Play*);
    /* 0x924 */ u8 unk_924[8];
    /* 0x92C */ s16 animTalk;
    /* 0x92E */ s16 animWait;
    /* 0x930 */ s32 melody;
    /* 0x934 */ u8 unk_934[4];
    /* 0x938 */ s32 thinkIndex;
    /* 0x93C */ s32 nextThink;
    /* 0x940 */ Npc_Majin3ActionFunc actionProc;
    /* 0x944 */ s32 talkIndex;
    /* 0x948 */ Npc_Majin3ActionFunc talkProc;
    /* 0x94C */ u8 reply[10];
    /* 0x956 */ u8 replyIndex;
    /* 0x957 */ u8 unk_957;

} Npc_Majin3; // size = 0x958

#endif
