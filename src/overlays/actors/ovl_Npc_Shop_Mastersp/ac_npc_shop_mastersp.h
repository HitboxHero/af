#ifndef AC_NPC_SHOP_MASTERSP_H
#define AC_NPC_SHOP_MASTERSP_H

#include "ultra64.h"
#include "m_actor.h"
#include "unk.h"

struct Game_Play;
struct Npc_Shop_Mastersp;

typedef void (*Npc_Shop_MasterspActionFunc)(struct Npc_Shop_Mastersp*, struct Game_Play*);

typedef struct Npc_Shop_Mastersp {
    /* 0x000 */ Actor actor;
    /* 0x174 */ u8 unk_174[0x630];
    /* 0x7A4 */ void (*think_proc)(Actor*, struct Game_Play*, s32);
    /* 0x7A8 */ u8 unk_7A8[0x18];
    /* 0x7C0 */ void (*schedule_proc)(Actor*, struct Game_Play*, s32);
    /* 0x7C4 */ u8 unk_7C4[0x1];
    /* 0x7C5 */ u8 action_status;
    /* 0x7C6 */ u8 action_step;
    /* 0x7C7 */ u8 unk_7C7[0xD];
    /* 0x7D4 */ u8 act_priority;
    /* 0x7D5 */ u8 act_idx;
    /* 0x7D6 */ u8 act_type;
    /* 0x7D7 */ u8 unk_7D7[0x1];
    /* 0x7D8 */ u16 act_args[6];
    /* 0x7E4 */ u8 unk_7E4[0x19];
    /* 0x7FD */ u8 hide_request;
    /* 0x7FE */ u8 unk_7FE[0xE0];
    /* 0x8DE */ s16 turn_angle;
    /* 0x8E0 */ u8 unk_8E0[0x3C];
    /* 0x91C */ Npc_Shop_MasterspActionFunc talk_request;
    /* 0x920 */ u8 unk_920[0x10];
    /* 0x930 */ s32 melody;
    /* 0x934 */ u8 unk_934[0x4];
    /* 0x938 */ s32 think;
    /* 0x93C */ s32 next_think;
    /* 0x940 */ s32 next_state;
    /* 0x944 */ Npc_Shop_MasterspActionFunc think_main;
    /* 0x948 */ s32 talk_idx;
    /* 0x94C */ Npc_Shop_MasterspActionFunc talk_proc;
    /* 0x950 */ s16 prize_idx;
    /* 0x952 */ s16 timer;
    /* 0x954 */ s16 route;
    /* 0x956 */ s16 route_step;
    /* 0x958 */ s16 route_point;
    /* 0x95A */ u8 unk_95A[0x2];
    /* 0x95C */ s32 month;
    /* 0x960 */ s32 item_x;
    /* 0x964 */ s32 item_z;
    /* 0x968 */ s32 melody_saved;
    /* 0x96C */ s16 points[11][2];
} Npc_Shop_Mastersp; // size = 0x998

#endif
