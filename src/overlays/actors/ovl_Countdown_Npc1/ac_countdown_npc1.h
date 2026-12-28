#ifndef AC_COUNTDOWN_NPC1_H
#define AC_COUNTDOWN_NPC1_H

#include "ultra64.h"
#include "m_actor.h"
#include "unk.h"

struct Game_Play;
struct Countdown_Npc1;

typedef void (*Countdown_Npc1ActionFunc)(struct Countdown_Npc1*, struct Game_Play*);

typedef void (*Countdown_Npc1ScheduleFunc)(Actor*, struct Game_Play*, s32);

typedef struct Countdown_Npc1 {
    /* 0x000 */ Actor actor;
    /* 0x174 */ u8 unk_174[0x14];
    /* 0x188 */ s32 animation_state;
    /* 0x18C */ u8 unk_18C[0x59F];
    /* 0x72B */ u8 animation_timer;
    /* 0x72C */ u8 unk_72C[0x78];
    /* 0x7A4 */ Countdown_Npc1ScheduleFunc think_proc;
    /* 0x7A8 */ s32 interrupt_flags;
    /* 0x7AC */ u8 unk_7AC[0x14];
    /* 0x7C0 */ Countdown_Npc1ScheduleFunc schedule_proc;
    /* 0x7C4 */ u8 actionPriority;
    /* 0x7C5 */ u8 actionIndex;
    /* 0x7C6 */ u8 step;
    /* 0x7C7 */ u8 unk_7C7[0x2];
    /* 0x7C9 */ u8 act_obj;
    /* 0x7CA */ u8 unk_7CA[0x6];
    /* 0x7D0 */ Countdown_Npc1ScheduleFunc act_proc;
    /* 0x7D4 */ u8 act_priority;
    /* 0x7D5 */ u8 act_idx;
    /* 0x7D6 */ u8 act_type;
    /* 0x7D7 */ u8 unk_7D7[0x26];
    /* 0x7FD */ u8 hide_request;
    /* 0x7FE */ u8 unk_7FE[0xE];
    /* 0x80C */ s32 demo_flg;
    /* 0x810 */ u8 unk_810[0x9C];
    /* 0x8AC */ s32 palActorIgnoreTimer;
    /* 0x8B0 */ u8 unk_8B0[0x1C];
    /* 0x8CC */ s16 move_timer;
    /* 0x8CE */ u8 unk_8CE[0xE];
    /* 0x8DC */ s16 move_angle;
    /* 0x8DE */ u8 unk_8DE[0x32];
    /* 0x910 */ u8 move_flag;
    /* 0x911 */ u8 check_kind;
    /* 0x912 */ u8 unk_912[0xA];
    /* 0x91C */ ActorFunc talk_request_proc;
    /* 0x920 */ u8 unk_920[0xC];
    /* 0x92C */ s16 default_animation;
    /* 0x92E */ u8 unk_92E[0xA];
    /* 0x938 */ s32 action;
    /* 0x93C */ s32 next_action;
    /* 0x940 */ void (*action_proc)(struct Countdown_Npc1*);
    /* 0x944 */ s32 term;
    /* 0x948 */ s32 timer;
    /* 0x94C */ s32 event_idx;
    /* 0x950 */ s16 base_angle;
    /* 0x952 */ u8 unk_952[2];
} Countdown_Npc1; // size = 0x954

#endif
