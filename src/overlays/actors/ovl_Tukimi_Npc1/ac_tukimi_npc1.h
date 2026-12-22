#ifndef AC_TUKIMI_NPC1_H
#define AC_TUKIMI_NPC1_H

#include "ultra64.h"
#include "m_actor.h"
#include "unk.h"

struct Game_Play;
struct Tukimi_Npc1;

typedef void (*Tukimi_Npc1ActionFunc)(struct Tukimi_Npc1*, struct Game_Play*);

typedef struct Tukimi_Npc1 {
    /* 0x000 */ Actor actor;
    /* 0x174 */ u8 unk_174[0x630];
    /* 0x7A4 */ void (*think_proc)(struct Tukimi_Npc1*, struct Game_Play*, s32);
    /* 0x7A8 */ u32 interrupt_flags;
    /* 0x7AC */ u8 unk_7AC[0x14];
    /* 0x7C0 */ void (*schedule_proc)(struct Tukimi_Npc1*, struct Game_Play*, s32);
    /* 0x7C4 */ u8 unk_7C4;
    /* 0x7C5 */ u8 action_idx;
    /* 0x7C6 */ u8 action_step;
    /* 0x7C7 */ u8 unk_7C7[2];
    /* 0x7C9 */ u8 action_obj;
    /* 0x7CA */ u8 unk_7CA[6];
    /* 0x7D0 */ void (*action_proc)(struct Tukimi_Npc1*, struct Game_Play*, s32);
    /* 0x7D4 */ u8 request_priority;
    /* 0x7D5 */ u8 request_idx;
    /* 0x7D6 */ u8 request_type;
    /* 0x7D7 */ u8 unk_7D7[0xF];
    /* 0x7E6 */ u8 head_priority;
    /* 0x7E7 */ u8 head_type;
    /* 0x7E8 */ u8 unk_7E8[4];
    /* 0x7EC */ xyz_t head_pos;
    /* 0x7F8 */ u8 unk_7F8[5];
    /* 0x7FD */ u8 hide_request;
    /* 0x7FE */ u8 unk_7FE[0xE];
    /* 0x80C */ u32 demo_flags;
    /* 0x810 */ u8 unk_810[0x9C];
    /* 0x8AC */ s32 pal_actor_ignore_timer;
    /* 0x8B0 */ u8 unk_8B0[0x2C];
    /* 0x8DC */ s16 movement_angle;
    /* 0x8DE */ u8 unk_8DE[0x33];
    /* 0x911 */ u8 collision_kind;
    /* 0x912 */ u8 unk_912[0x19];
    /* 0x92B */ u8 talk_turn;
    /* 0x92C */ u16 default_animation;
    /* 0x92E */ u8 unk_92E[0xA];
    /* 0x938 */ s32 event_idx;
} Tukimi_Npc1; // size = 0x93C

#endif
