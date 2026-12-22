#ifndef AC_EV_DOZAEMON_H
#define AC_EV_DOZAEMON_H

#include "ultra64.h"
#include "m_actor.h"
#include "unk.h"
#include "c_keyframe.h"

struct Game_Play;
struct Ev_Dozaemon;

typedef void (*Ev_DozaemonActionFunc)(struct Ev_Dozaemon*, struct Game_Play*);

typedef struct Ev_Dozaemon {
    /* 0x000 */ Actor actor;
    /* 0x174 */ u8 unk_174[0x24];
    /* 0x198 */ FrameControl frame;
    /* 0x1B0 */ u8 unk_1B0[0x5F4];
    /* 0x7A4 */ void (*think_proc)(Actor*, struct Game_Play*, s32);
    /* 0x7A8 */ u8 unk_7A8[0x18];
    /* 0x7C0 */ void (*schedule_proc)(Actor*, struct Game_Play*, s32);
    /* 0x7C4 */ u8 unk_7C4[0x1];
    /* 0x7C5 */ u8 act_index;
    /* 0x7C6 */ u8 unk_7C6[0xE];
    /* 0x7D4 */ u8 act_priority;
    /* 0x7D5 */ u8 act_idx;
    /* 0x7D6 */ u8 act_type;
    /* 0x7D7 */ u8 unk_7D7[0x1];
    /* 0x7D8 */ u16 act_args[6];
    /* 0x7E4 */ u8 unk_7E4[0x19];
    /* 0x7FD */ u8 hide_request;
    /* 0x7FE */ u8 unk_7FE[0x78];
    /* 0x876 */ u8 head_lock;
    /* 0x877 */ u8 unk_877[0x35];
    /* 0x8AC */ s32 palActorIgnoreTimer;
    /* 0x8B0 */ u8 unk_8B0[0x2C];
    /* 0x8DC */ s16 move_angle;
    /* 0x8DE */ u8 unk_8DE[0x3E];
    /* 0x91C */ ActorFunc talk_request;
    /* 0x920 */ u8 unk_920[0xB];
    /* 0x92B */ u8 request_type;
    /* 0x92C */ u16 animation_request;
    /* 0x92E */ u8 unk_92E[0x2];
    /* 0x930 */ s32 melody;
    /* 0x934 */ u8 unk_934[0x4];
    /* 0x938 */ Ev_DozaemonActionFunc action_proc;
    /* 0x93C */ Ev_DozaemonActionFunc talk_proc;
    /* 0x940 */ s16 give_item;
    /* 0x942 */ u8 unk_942[0x4];
    /* 0x946 */ u8 think_idx;
    /* 0x947 */ u8 next_think;
    /* 0x948 */ u8 unk_948[0x1];
    /* 0x949 */ u8 think_flag;
    /* 0x94A */ u8 change_think;
    /* 0x94B */ u8 melody_backup;
} Ev_Dozaemon; // size = 0x94C

#endif
