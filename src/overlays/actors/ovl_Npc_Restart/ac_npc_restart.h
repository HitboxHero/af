#ifndef AC_NPC_RESTART_H
#define AC_NPC_RESTART_H

#include "ultra64.h"
#include "m_actor.h"
#include "unk.h"

struct Game_Play;
struct Npc_Restart;

typedef void (*Npc_RestartActionFunc)(struct Npc_Restart*, struct Game_Play*);

typedef struct Npc_Restart {
    /* 0x000 */ Actor actor;
    /* 0x174 */ u8 unk_174[0x630];
    /* 0x7A4 */ void (*thinkProc)(struct Npc_Restart*, struct Game_Play*, s32);
    u8 unk_7A8[0x1E];
    /* 0x7C6 */ u8 actionStep;
    u8 unk_7C7[0xD];
    /* 0x7D4 */ u8 requestPriority, requestAction, requestType;
    u8 unk_7D7[0x145];
    /* 0x91C */ ActorFunc talkRequest;
    u8 unk_920[0x18];
    /* 0x938 */ s32 talkIndex;
    u8 unk_93C[4];
    /* 0x940 */ Npc_RestartActionFunc talkProc;
    /* 0x944 */ s32 talkFinished;
    u8 unk_948[4];
    /* 0x94C */ s32 thinkIndex;
} Npc_Restart; // size = 0x950

#endif
