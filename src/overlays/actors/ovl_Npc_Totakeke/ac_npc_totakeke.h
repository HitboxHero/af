#ifndef AC_NPC_TOTAKEKE_H
#define AC_NPC_TOTAKEKE_H

#include "ultra64.h"
#include "m_actor.h"
#include "unk.h"

struct Game_Play;
struct Npc_Totakeke;

typedef void (*Npc_TotakekeActionFunc)(struct Npc_Totakeke*, struct Game_Play*);

typedef struct Npc_Totakeke {
    /* 0x000 */ Actor actor;
    /* 0x174 */ u8 unk_174[0x38];
    /* 0x1AC */ s32 animation_mode;
    /* 0x1B0 */ u8 unk_1B0[0x554];
    /* 0x704 */ s32 animation_id;
    /* 0x708 */ u8 unk_708[0x9C];
    /* 0x7A4 */ void (*think_proc)(Actor*, struct Game_Play*, s32);
    /* 0x7A8 */ u8 unk_7A8[0x2C];
    /* 0x7D4 */ u8 act_priority;
    /* 0x7D5 */ u8 act_idx;
    /* 0x7D6 */ u8 act_type;
    /* 0x7D7 */ u8 unk_7D7[0x26];
    /* 0x7FD */ u8 hide_request;
    /* 0x7FE */ u8 unk_7FE[0x11E];
    /* 0x91C */ void (*talk_request)(Actor*, struct Game_Play*);
    /* 0x920 */ u8 unk_920[0x10];
    /* 0x930 */ s32 melody;
    /* 0x934 */ u8 unk_934[0x4];
    /* 0x938 */ Npc_TotakekeActionFunc talk_proc;
    /* 0x93C */ s16 timer;
    /* 0x93E */ s16 performance_timer;
    /* 0x940 */ u8 unk_940[0x2];
    /* 0x942 */ u8 song;
    /* 0x943 */ u8 last_song;
    /* 0x944 */ u8 amplitude;
    /* 0x945 */ u8 talk_pending;
    /* 0x946 */ u8 performance_part;
    /* 0x947 */ u8 talk;
    /* 0x948 */ u8 think;
    /* 0x949 */ u8 next_think;
    /* 0x94A */ u8 gift_think;
    /* 0x94B */ u8 melody_inst;
    /* 0x94C */ u8 think_proc_idx;
    /* 0x94D */ u8 unk_94D;
    /* 0x94E */ u8 stop_requested;
    /* 0x94F */ u8 demo_pending;
} Npc_Totakeke; // size = 0x950

#endif
