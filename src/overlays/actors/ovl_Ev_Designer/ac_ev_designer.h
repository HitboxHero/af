#ifndef AC_EV_DESIGNER_H
#define AC_EV_DESIGNER_H

#include "ultra64.h"
#include "m_actor.h"
#include "unk.h"

struct Game_Play;
struct Ev_Designer;

typedef void (*Ev_DesignerActionFunc)(struct Ev_Designer*, struct Game_Play*);

typedef struct Ev_Designer {
    /* 0x000 */ Actor actor;
    /* 0x174 */ u8 unk_174[0x630];
    /* 0x7A4 */ void (*think_proc)(Actor*, struct Game_Play*, s32);
    /* 0x7A8 */ u8 unk_7A8[0x18];
    /* 0x7C0 */ void (*schedule_proc)(Actor*, struct Game_Play*, s32);
    /* 0x7C4 */ u8 unk_7C4[0x1];
    /* 0x7C5 */ u8 act_index;
    /* 0x7C6 */ u8 act_step;
    /* 0x7C7 */ u8 unk_7C7[0xD];
    /* 0x7D4 */ u8 act_priority;
    /* 0x7D5 */ u8 act_idx;
    /* 0x7D6 */ u8 act_type;
    /* 0x7D7 */ u8 unk_7D7[0x1];
    /* 0x7D8 */ u16 act_args[6];
    /* 0x7E4 */ u8 unk_7E4[0x19];
    /* 0x7FD */ u8 hide_request;
    /* 0x7FE */ u8 unk_7FE[0xAE];
    /* 0x8AC */ s32 palActorIgnoreTimer;
    /* 0x8B0 */ u8 unk_8B0[0x2C];
    /* 0x8DC */ s16 movementAngle;
    /* 0x8DE */ u8 unk_8DE[0x3E];
    /* 0x91C */ ActorFunc talk_request;
    /* 0x920 */ u8 unk_920[0x10];
    /* 0x930 */ s32 melody;
    /* 0x934 */ u8 unk_934[0x4];
    /* 0x938 */ u8 think_idx;
    /* 0x939 */ u8 next_think;
    /* 0x93A */ u8 talk_idx;
    /* 0x93B */ u8 melody_backup;
    /* 0x93C */ Ev_DesignerActionFunc think_action;
    /* 0x940 */ Ev_DesignerActionFunc talk_proc;
    /* 0x944 */ u16 item;
    /* 0x946 */ u8 msg_idx;
    /* 0x947 */ u8 ended;
    /* 0x948 */ s16 timer;
    /* 0x94A */ u8 camera_flag;
    /* 0x94B */ u8 talk_lock;
    /* 0x94C */ f32 wait_counter;
    /* 0x950 */ s32* event_area;
    /* 0x954 */ Actor* tent_actor;
} Ev_Designer; // size = 0x958

#endif
