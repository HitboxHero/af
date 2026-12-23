#ifndef AC_NPC_POST_GIRL_H
#define AC_NPC_POST_GIRL_H

#include "ultra64.h"
#include "m_actor.h"
#include "unk.h"

struct Game_Play;
struct Npc_Post_Girl;

typedef void (*Npc_Post_GirlActionFunc)(struct Npc_Post_Girl*, struct Game_Play*);

typedef struct Npc_Post_Girl {
    /* 0x000 */ Actor actor;
    /* 0x174 */ u8 unk_174[0x5B0];
    /* 0x724 */ u8 messageOffset;
    /* 0x725 */ u8 unk_725[0xA0];
    /* 0x7C5 */ u8 unk_7C5;
    /* 0x7C6 */ u8 unk_7C6[0x166];
    /* 0x92C */ s16 timer;
    /* 0x92E */ u8 unk_92E[0xA];
    /* 0x938 */ s32 action;
    /* 0x93C */ s32 nextAction;
    /* 0x940 */ Npc_Post_GirlActionFunc actionProc;
    /* 0x944 */ void (*setupAction)(struct Npc_Post_Girl*, struct Game_Play*, s32);
    /* 0x948 */ u8 status;
    /* 0x949 */ u8 destinationResult;
    /* 0x94A */ u8 isDeskFull;
    /* 0x94B */ u8 unk_94B;
    /* 0x94C */ s32 unk_94C;
    /* 0x950 */ Actor* unk_950;
    /* 0x954 */ s32 msgNo;
} Npc_Post_Girl; // size = 0x958

#endif
