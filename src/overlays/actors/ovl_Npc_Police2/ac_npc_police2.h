#ifndef AC_NPC_POLICE2_H
#define AC_NPC_POLICE2_H

#include "ultra64.h"
#include "m_actor.h"
#include "unk.h"

struct Game_Play;
struct Npc_Police2;

typedef void (*Npc_Police2ActionFunc)(struct Npc_Police2*, struct Game_Play*);

typedef struct Npc_Police2 {
    /* 0x000 */ Actor actor;
    /* 0x174 */ u8 unk_174[0x44];
    /* 0x1B8 */ f32 morph_counter;
    /* 0x1BC */ u8 unk_1BC[0x640];
    /* 0x7FC */ u8 hide_flag;
    /* 0x7FD */ u8 unk_7FD[0xB3];
    /* 0x8B0 */ f32 max_speed;
    /* 0x8B4 */ f32 accel;
    /* 0x8B8 */ f32 decel;
    /* 0x8BC */ u8 unk_8BC[0x34];
    /* 0x8F0 */ ClObjPipe collider;
    /* 0x90C */ u8 unk_90C[0x24];
    /* 0x930 */ s32 melody;
    /* 0x934 */ u8 unk_934[0x4];
    /* 0x938 */ s32 action;
    /* 0x93C */ Npc_Police2ActionFunc action_proc;
    /* 0x940 */ u8 greeted;
    /* 0x941 */ u8 cur_zone;
    /* 0x942 */ u8 next_zone;
    /* 0x943 */ u8 player_zone;
    /* 0x944 */ s16 player_angle;
    /* 0x946 */ s16 item_idx;
} Npc_Police2; // size = 0x948

#endif
