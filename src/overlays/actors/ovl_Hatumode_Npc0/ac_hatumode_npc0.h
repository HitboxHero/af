#ifndef AC_HATUMODE_NPC0_H
#define AC_HATUMODE_NPC0_H

#include "ultra64.h"
#include "m_actor.h"
#include "c_keyframe.h"
#include "unk.h"

struct Game_Play;
struct Hatumode_Npc0;

typedef void (*Hatumode_Npc0ActionFunc)(struct Hatumode_Npc0*, struct Game_Play*);

typedef struct Hatumode_Npc0 {
    /* 0x000 */ Actor actor;
    /* 0x174 */ u8 unk_174[0x24];
    /* 0x198 */ FrameControl frame;
    /* 0x1B0 */ u8 unk_1B0[0x5F4];
    /* 0x7A4 */ void (*npc_think_proc)(Actor*, struct Game_Play*, s32);
    /* 0x7A8 */ s32 interrupt_flags;
    /* 0x7AC */ u8 unk_7AC[0x14];
    /* 0x7C0 */ void (*schedule_proc)(Actor*, struct Game_Play*, s32);
    /* 0x7C4 */ u8 unk_7C4[0x1];
    /* 0x7C5 */ u8 action_idx;
    /* 0x7C6 */ u8 step;
    /* 0x7C7 */ u8 unk_7C7[0xD];
    /* 0x7D4 */ u8 act_priority;
    /* 0x7D5 */ u8 act_idx;
    /* 0x7D6 */ u8 act_type;
    /* 0x7D7 */ u8 unk_7D7[0x1];
    /* 0x7D8 */ u16 act_args[6];
    /* 0x7E4 */ u8 unk_7E4[0x19];
    /* 0x7FD */ u8 hide_request;
    /* 0x7FE */ u8 unk_7FE[0xE];
    /* 0x80C */ s32 demo_flg;
    /* 0x810 */ u8 unk_810[0x66];
    /* 0x876 */ u8 head_lock;
    /* 0x877 */ u8 unk_877[0x35];
    /* 0x8AC */ s32 palActorIgnoreTimer;
    /* 0x8B0 */ u8 unk_8B0[0xC];
    /* 0x8BC */ f32 dst_pos_x;
    /* 0x8C0 */ f32 dst_pos_z;
    /* 0x8C4 */ u8 unk_8C4[0x18];
    /* 0x8DC */ s16 move_angle;
    /* 0x8DE */ u8 unk_8DE[0x33];
    /* 0x911 */ u8 check_kind;
    /* 0x912 */ u8 turn_flag;
    /* 0x913 */ u8 unk_913[0x9];
    /* 0x91C */ ActorFunc talk_request_proc;
    /* 0x920 */ u8 unk_920[0x18];
    /* 0x938 */ Hatumode_Npc0ActionFunc talk_proc;
    /* 0x93C */ s32 base_msg;
    /* 0x940 */ s16 timer;
    /* 0x942 */ s16 pos[2];
    /* 0x946 */ u8 think_idx;
    /* 0x947 */ u8 next_think_idx;
    /* 0x948 */ u8 move_think_idx;
    /* 0x949 */ u8 talk_idx;
    /* 0x94A */ u8 think_proc_idx;
    /* 0x94B */ u8 think_change_flag;
    /* 0x94C */ u8 root;
    /* 0x94D */ u8 player;
    /* 0x94E */ u8 unk_94E[0x2];
} Hatumode_Npc0; // size = 0x950

typedef struct HatumodeSave {
    u16 state;
    u16 flags0;
    u16 flags1;
    s16 yashiro_pos[3];
    u8 cur_npc_idx;
} HatumodeSave;

typedef struct HatumodeClip {
    void (*talk_info_proc)(Actor*, s32);
    s32 (*setup_think_proc)(Hatumode_Npc0*, struct Game_Play*);
    s32 (*set_start_proc)(Actor*);
    s32 (*player_move_proc)(struct Game_Play*, s32);
    s32 (*look_player_proc)(Actor*);
} HatumodeClip;

#endif
