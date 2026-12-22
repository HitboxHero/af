#ifndef AC_NPC_POLICE_H
#define AC_NPC_POLICE_H

#include "ultra64.h"
#include "m_actor.h"
#include "unk.h"

struct Game_Play;
struct Npc_Police;

typedef void (*Npc_PoliceActionFunc)(struct Npc_Police*, struct Game_Play*);

typedef struct Npc_Police {
    /* 0x000 */ Actor actor;
    /* 0x174 */ u8 unk_174[0x629];
    /* 0x79D */ u8 first_talk;
    /* 0x79E */ u8 unk_79E[0x6];
    /* 0x7A4 */ void (*think_proc)(Actor*, struct Game_Play*, s32);
    /* 0x7A8 */ u8 unk_7A8[0x18];
    /* 0x7C0 */ void (*schedule_proc)(Actor*, struct Game_Play*, s32);
    /* 0x7C4 */ u8 unk_7C4[0x2];
    /* 0x7C6 */ u8 act_step;
    /* 0x7C7 */ u8 unk_7C7[0xD];
    /* 0x7D4 */ u8 act_priority;
    /* 0x7D5 */ u8 act_idx;
    /* 0x7D6 */ u8 act_type;
    /* 0x7D7 */ u8 unk_7D7[0x1];
    /* 0x7D8 */ u16 act_args[6];
    /* 0x7E4 */ u8 unk_7E4[0x19];
    /* 0x7FD */ u8 hide_request;
    /* 0x7FE */ u8 unk_7FE[0xDE];
    /* 0x8DC */ s16 move_angle;
    /* 0x8DE */ u8 unk_8DE[0x62];
    /* 0x940 */ Npc_PoliceActionFunc talk_proc;
    /* 0x944 */ void (*setup_talk)(struct Npc_Police*, struct Game_Play*, s32);
    /* 0x948 */ s32 first_talk_done;
} Npc_Police; // size = 0x94C

#endif
