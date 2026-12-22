#ifndef AC_TAMAIRE_NPC1_H
#define AC_TAMAIRE_NPC1_H

#include "ultra64.h"
#include "m_actor.h"
#include "c_keyframe.h"
#include "unk.h"

struct Game_Play;
struct Tamaire_Npc1;

typedef void (*Tamaire_Npc1ActionFunc)(struct Tamaire_Npc1*, struct Game_Play*);

typedef struct Tamaire_Npc1 {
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
    /* 0x810 */ u8 unk_810[0x38];
    /* 0x848 */ Actor* left_tool;
    /* 0x84C */ u8 unk_84C[0x14];
    /* 0x860 */ Actor* right_tool;
    /* 0x864 */ u8 unk_864[0x12];
    /* 0x876 */ u8 head_lock;
    /* 0x877 */ u8 unk_877[0x35];
    /* 0x8AC */ s32 palActorIgnoreTimer;
    /* 0x8B0 */ u8 unk_8B0[0xC];
    /* 0x8BC */ f32 dst_pos_x;
    /* 0x8C0 */ f32 dst_pos_z;
    /* 0x8C4 */ u8 unk_8C4[0x18];
    /* 0x8DC */ s16 move_angle;
    /* 0x8DE */ s16 turn_step;
    /* 0x8E0 */ u8 unk_8E0[0x1E];
    /* 0x8FE */ s16 collider_radius;
    /* 0x900 */ u8 unk_900[0x10];
    /* 0x910 */ u8 collision_flag;
    /* 0x911 */ u8 check_kind;
    /* 0x912 */ u8 unk_912[0xA];
    /* 0x91C */ ActorFunc talk_request_proc;
    /* 0x920 */ u8 unk_920[0x18];
    /* 0x938 */ Tamaire_Npc1ActionFunc think_proc;
    /* 0x93C */ Tamaire_Npc1ActionFunc talk_proc;
    /* 0x940 */ s32 base_msg;
    /* 0x944 */ s16 timer;
    /* 0x946 */ s16 move_pos[2];
    /* 0x94A */ s16 yasiro_pos[2];
    /* 0x94E */ u8 think_idx;
    /* 0x94F */ u8 next_think_idx;
    /* 0x950 */ u8 unk_950[0x1];
    /* 0x951 */ u8 talk_idx;
    /* 0x952 */ u8 change_flag;
    /* 0x953 */ u8 left;
    /* 0x954 */ u8 right;
    /* 0x955 */ u8 unk_955[0x3];
} Tamaire_Npc1; // size = 0x958

#endif
