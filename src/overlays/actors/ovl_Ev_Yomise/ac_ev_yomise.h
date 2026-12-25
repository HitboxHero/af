#ifndef AC_EV_YOMISE_H
#define AC_EV_YOMISE_H

#include "ultra64.h"
#include "m_actor.h"
#include "unk.h"

struct Game_Play;
struct Ev_Yomise;

typedef void (*Ev_YomiseActionFunc)(struct Ev_Yomise*, struct Game_Play*);

typedef struct Ev_Yomise {
    /* 0x000 */ Actor actor;
    /* 0x174 */ u8 unk_174[0x6EC];
    /* 0x860 */ struct ToolActor* demo_actor;
    /* 0x864 */ u8 unk_864[0xD4];
    /* 0x938 */ Ev_YomiseActionFunc talk_proc;
    /* 0x93C */ s32 action;
    /* 0x940 */ s32 next_action;
    /* 0x944 */ u16 item;
    /* 0x946 */ s16 start_idx;
    /* 0x948 */ s16 item_idx;
    /* 0x94A */ u8 unk_94A[0x2];
    /* 0x94C */ s32 price;
    /* 0x950 */ s16 dst_x;
    /* 0x952 */ s16 dst_z;
} Ev_Yomise; // size = 0x954

#endif
