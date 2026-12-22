#ifndef AC_EV_ANGLER_H
#define AC_EV_ANGLER_H

#include "ultra64.h"
#include "m_actor.h"
#include "unk.h"

struct Game_Play;
struct Ev_Angler;

typedef void (*Ev_AnglerActionFunc)(struct Ev_Angler*, struct Game_Play*);

typedef struct Ev_Angler {
    /* 0x000 */ Actor actor;
    /* 0x174 */ u8 unk_174[0x590];
    /* 0x704 */ s32 animation_id;
    /* 0x708 */ u8 unk_708[0x13A];
    /* 0x842 */ u16 hand_item;
    /* 0x844 */ u8 unk_844[0xE8];
    /* 0x92C */ u16 animation_request;
    /* 0x92E */ u8 unk_92E[0xE];
    /* 0x93C */ Ev_AnglerActionFunc action_proc;
    /* 0x940 */ void (*setup_action)(struct Ev_Angler*, struct Game_Play*, s32);
    /* 0x944 */ u16 fish;
    /* 0x946 */ u8 pocket_idx;
    /* 0x947 */ u8 unk_947[0x1];
    /* 0x948 */ s32 measured_size;
} Ev_Angler; // size = 0x94C

#endif
