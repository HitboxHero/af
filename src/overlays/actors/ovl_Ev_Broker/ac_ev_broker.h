#ifndef AC_EV_BROKER_H
#define AC_EV_BROKER_H

#include "ultra64.h"
#include "m_actor.h"
#include "unk.h"

struct Game_Play;
struct Ev_Broker;

typedef void (*Ev_BrokerActionFunc)(struct Ev_Broker*, struct Game_Play*);

typedef struct Ev_Broker {
    /* 0x000 */ Actor actor;
    /* 0x174 */ u8 unk_174[0x590];
    /* 0x704 */ s32 animation_id;
    /* 0x708 */ u8 unk_708[0x9C];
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
    /* 0x810 */ u8 unk_810[0xA0];
    /* 0x8B0 */ f32 max_speed;
    /* 0x8B4 */ f32 accel;
    /* 0x8B8 */ f32 decel;
    /* 0x8BC */ u8 unk_8BC[0x20];
    /* 0x8DC */ s16 move_angle;
    /* 0x8DE */ s16 turn_step;
    /* 0x8E0 */ u8 unk_8E0[0x3C];
    /* 0x91C */ ActorFunc talk_request;
    /* 0x920 */ u8 unk_920[0x18];
    /* 0x938 */ s32 action;
    /* 0x93C */ s32 next_action;
    /* 0x940 */ s32 action_step;
    /* 0x944 */ void (*action_proc)(struct Ev_Broker*);
    /* 0x948 */ Actor* tent_actor;
    /* 0x94C */ u8 talk_lock;
    /* 0x94D */ u8 unk_94D[0x3];
} Ev_Broker; // size = 0x950

#endif
