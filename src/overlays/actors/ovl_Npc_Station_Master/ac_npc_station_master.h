#ifndef AC_NPC_STATION_MASTER_H
#define AC_NPC_STATION_MASTER_H

#include "ultra64.h"
#include "m_actor.h"
#include "unk.h"

struct Game_Play;
struct Npc_Station_Master;

typedef void (*Npc_Station_MasterActionFunc)(struct Npc_Station_Master*, struct Game_Play*);

typedef struct Npc_Station_Master {
    /* 0x000 */ Actor actor;
    /* 0x174 */ u8 unk_174[0x630];
    /* 0x7A4 */ void (*thinkProc)(struct Npc_Station_Master*, struct Game_Play*, s32);
    /* 0x7A8 */ u8 unk_7A8[0x18];
    /* 0x7C0 */ void (*scheduleProc)(struct Npc_Station_Master*, struct Game_Play*, s32);
    /* 0x7C4 */ u8 unk_7C4[2];
    /* 0x7C6 */ u8 actionStep;
    /* 0x7C7 */ u8 unk_7C7[0xD];
    /* 0x7D4 */ u8 requestPriority;
    /* 0x7D5 */ u8 requestAction;
    /* 0x7D6 */ u8 requestType;
    /* 0x7D7 */ u8 unk_7D7;
    /* 0x7D8 */ u16 requestArgs[6];
    /* 0x7E4 */ u8 unk_7E4[0x28];
    /* 0x80C */ u32 demoFlags;
    /* 0x810 */ u8 unk_810[0x9C];
    /* 0x8AC */ s32 unk_8AC;
    /* 0x8B0 */ u8 unk_8B0[0x14];
    /* 0x8C4 */ f32 avoidX;
    /* 0x8C8 */ f32 avoidZ;
    /* 0x8CC */ u8 unk_8CC[0x50];
    /* 0x91C */ ActorFunc talkRequest;
    /* 0x920 */ u8 unk_920[0x10];
    /* 0x930 */ s32 melody;
    /* 0x934 */ u8 unk_934[4];
    /* 0x938 */ Npc_Station_MasterActionFunc talkProc;
    /* 0x93C */ Actor* train;
    /* 0x940 */ f32 moveOffset;
    /* 0x944 */ u8 thinkIndex;
    /* 0x945 */ u8 nextThink;
    /* 0x946 */ u8 talkIndex;
    /* 0x947 */ u8 melodySave;
    /* 0x948 */ u8 thinkProcIndex;
    /* 0x949 */ u8 sound;
    /* 0x94A */ u8 happeningSound;
    /* 0x94B */ u8 timer;
    /* 0x94C */ u8 talkProcIndex;
    /* 0x94D */ u8 unk_94D[3];
} Npc_Station_Master; // size = 0x950

#endif
