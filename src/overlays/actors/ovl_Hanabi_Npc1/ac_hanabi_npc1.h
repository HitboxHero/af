#ifndef AC_HANABI_NPC1_H
#define AC_HANABI_NPC1_H

#include "ultra64.h"
#include "m_actor.h"
#include "unk.h"

struct Game_Play;
struct Hanabi_Npc1;

typedef void (*Hanabi_Npc1ActionFunc)(struct Hanabi_Npc1*, struct Game_Play*);

typedef struct Hanabi_Npc1 {
    /* 0x000 */ Actor actor;
    /* 0x174 */ u8 unk_174[0x14];
    /* 0x188 */ s32 animation_state;
    /* 0x18C */ u8 unk_18C[0x59D];
    /* 0x729 */ u8 sub_anim_type;
    /* 0x72A */ u8 unk_72A[0x1];
    /* 0x72B */ u8 animation_timer;
    /* 0x72C */ u8 unk_72C[0x78];
    /* 0x7A4 */ void (*think_proc)(Actor*, struct Game_Play*, s32);
    /* 0x7A8 */ s32 interrupt_flags;
    /* 0x7AC */ u8 unk_7AC[0x14];
    /* 0x7C0 */ void (*schedule_proc)(Actor*, struct Game_Play*, s32);
    /* 0x7C4 */ u8 unk_7C4[0x1];
    /* 0x7C5 */ u8 act_index;
    /* 0x7C6 */ u8 step;
    /* 0x7C7 */ u8 unk_7C7[0x2];
    /* 0x7C9 */ u8 act_obj;
    /* 0x7CA */ u8 unk_7CA[0x6];
    /* 0x7D0 */ void (*act_proc)(Actor*, struct Game_Play*, s32);
    /* 0x7D4 */ u8 act_priority;
    /* 0x7D5 */ u8 act_idx;
    /* 0x7D6 */ u8 act_type;
    /* 0x7D7 */ u8 unk_7D7[0x26];
    /* 0x7FD */ u8 hide_request;
    /* 0x7FE */ u8 unk_7FE[0xE];
    /* 0x80C */ s32 demo_flg;
    /* 0x810 */ u8 unk_810[0x50];
    /* 0x860 */ struct ToolActor* right_hand;
    /* 0x864 */ u8 unk_864[0x48];
    /* 0x8AC */ s32 palActorIgnoreTimer;
    /* 0x8B0 */ f32 max_speed;
    /* 0x8B4 */ f32 accel;
    /* 0x8B8 */ f32 decel;
    /* 0x8BC */ u8 unk_8BC[0x10];
    /* 0x8CC */ s16 move_timer;
    /* 0x8CE */ u8 unk_8CE[0xE];
    /* 0x8DC */ s16 move_angle;
    /* 0x8DE */ s16 turn_step;
    /* 0x8E0 */ u8 unk_8E0[0x30];
    /* 0x910 */ u8 move_flag;
    /* 0x911 */ u8 check_kind;
    /* 0x912 */ u8 unk_912[0x26];
    /* 0x938 */ s32 action;
    /* 0x93C */ void (*action_proc)(struct Hanabi_Npc1*);
    /* 0x940 */ s16 dst_x;
    /* 0x942 */ s16 dst_z;
    /* 0x944 */ s32 npc_idx;
    /* 0x948 */ u8 clap_sound;
    /* 0x949 */ u8 unk_949[0x3];
} Hanabi_Npc1; // size = 0x94C

#endif
