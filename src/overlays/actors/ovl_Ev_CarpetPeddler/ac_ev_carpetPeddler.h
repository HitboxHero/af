#ifndef AC_EV_CARPETPEDDLER_H
#define AC_EV_CARPETPEDDLER_H

#include "ultra64.h"
#include "m_actor.h"
#include "unk.h"

struct Game_Play;
struct Ev_CarpetPeddler;

typedef void (*Ev_CarpetPeddlerActionFunc)(struct Ev_CarpetPeddler*, struct Game_Play*);

typedef struct Ev_CarpetPeddler {
    /* 0x000 */ Actor actor;
    /* 0x174 */ u8 unk_174[0x651];
    /* 0x7C5 */ u8 act_index;
    /* 0x7C6 */ u8 unk_7C6[0x7C];
    /* 0x842 */ u16 left_item;
    /* 0x844 */ u8 unk_844[0x1];
    /* 0x845 */ u8 present_flag;
    /* 0x846 */ u8 unk_846[0xFA];
    /* 0x940 */ Ev_CarpetPeddlerActionFunc action_proc;
    /* 0x944 */ void (*setup_action)(struct Ev_CarpetPeddler*, struct Game_Play*, s32);
    /* 0x948 */ s32 price;
    /* 0x94C */ u16 carpet;
    /* 0x94E */ u16 trade_in_item;
    /* 0x950 */ s32 next_action;
} Ev_CarpetPeddler; // size = 0x954

#endif
