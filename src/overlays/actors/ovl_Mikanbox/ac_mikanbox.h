#ifndef AC_MIKANBOX_H
#define AC_MIKANBOX_H

#include "ultra64.h"
#include "m_actor.h"
#include "unk.h"

struct Game_Play;
struct Mikanbox;

typedef void (*MikanboxActionFunc)(struct Mikanbox*, struct Game_Play*);

typedef struct Mikanbox {
    /* 0x000 */ Actor actor;
    /* 0x174 */ UNK_TYPE1 unk_174[0x12C];
    /* 0x2A0 */ MikanboxActionFunc action_proc;
    /* 0x2A4 */ u8 unk_2A4[0x10];
    /* 0x2B4 */ s32 action;
    /* 0x2B8 */ u8 unk_2B8[0x20];
} Mikanbox; // size = 0x2D8

#endif
