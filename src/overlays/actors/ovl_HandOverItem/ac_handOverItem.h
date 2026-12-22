#ifndef AC_HANDOVERITEM_H
#define AC_HANDOVERITEM_H

#include "ultra64.h"
#include "m_actor.h"
#include "unk.h"

struct Game_Play;
struct HandOverItem;

typedef void (*HandOverItemActionFunc)(struct HandOverItem*, struct Game_Play*);

typedef struct HandOverItem {
    /* 0x000 */ Actor actor;
    /* 0x174 */ u8 unk_174[0x44];
    s32 unk_1B8;
    u8 unk_1BC[0xC];
    s32 mode;
    f32 anm_cnt;
    xyz_t trans;
    f32 scale;
    u8 trans_flag, item_type, draw_type, se_set_flag;
    void* model;
    s32 item, fish_type, fish_flag;
    s32 bank;
} HandOverItem; // size = 0x1F8

#endif
