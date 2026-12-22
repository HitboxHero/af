#ifndef AC_TAISOU_NPC0_H
#define AC_TAISOU_NPC0_H

#include "ultra64.h"
#include "m_actor.h"
#include "unk.h"

struct Game_Play;
struct Taisou_Npc0;

typedef void (*Taisou_Npc0ActionFunc)(struct Taisou_Npc0*, struct Game_Play*);

typedef struct Taisou_Npc0 {
    /* 0x000 */ Actor actor;
    /* 0x174 */ u8 unk_174[0x14];
    /* 0x188 */ s32 animation_state;
    /* 0x18C */ u8 unk_18C[0xC];
    /* 0x198 */ f32 start_frame;
    /* 0x19C */ f32 end_frame;
    /* 0x1A0 */ u8 unk_1A0[0x8];
    /* 0x1A8 */ f32 current_frame;
    /* 0x1AC */ s32 frame_mode;
    /* 0x1B0 */ u8 unk_1B0[0x8];
    /* 0x1B8 */ f32 morph_counter;
    /* 0x1BC */ u8 unk_1BC[0x548];
    /* 0x704 */ s32 animation_id;
    /* 0x708 */ u8 unk_708[0x22];
    /* 0x72A */ u8 anim_speed_type;
    /* 0x72B */ u8 unk_72B[0x1];
    /* 0x72C */ s16 effect_pattern;
    /* 0x72E */ s16 effect_type;
    /* 0x730 */ u8 unk_730[0xC];
    /* 0x73C */ f32 frame_speed;
    /* 0x740 */ u8 unk_740[0x64];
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
    /* 0x810 */ u8 unk_810[0x9C];
    /* 0x8AC */ s32 palActorIgnoreTimer;
    /* 0x8B0 */ u8 unk_8B0[0x2C];
    /* 0x8DC */ s16 move_angle;
    /* 0x8DE */ u8 unk_8DE[0x33];
    /* 0x911 */ u8 check_kind;
    /* 0x912 */ u8 unk_912[0x19];
    /* 0x92B */ u8 talk_turn;
    /* 0x92C */ u16 default_animation;
    /* 0x92E */ u8 unk_92E[0xA];
    /* 0x938 */ s8 action;
    /* 0x939 */ u8 anim_initialized;
    /* 0x93A */ u8 gymnastic_state;
    /* 0x93B */ u8 delay_cnt;
    /* 0x93C */ s8 measure;
    /* 0x93D */ u8 unk_93D[0x3];
    /* 0x940 */ f32 measure_progress;
    /* 0x944 */ s32 anime_dir;
    /* 0x948 */ f32 current_ratio;
    /* 0x94C */ u32 frame;
} Taisou_Npc0; // size = 0x950

#endif
