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
    /* 0x174 */ u8 unk_174[4];
    /* 0x178 */ MtxF itemMatrix;
    s32 unk_1B8; /* matrix initialized flag */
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

typedef struct HandoverClip {
    Actor* (*birth)(u16, s32, s32, Actor*);
    Actor* (*change_master)(Actor*);
    s32 (*change_mode)(Actor*, s32);
    u8 request_mode, after_mode;
    u16 item;
    Actor* master;
    Actor* target;
    u8 present, master_changed;
    HandOverItem* actor;
    void (*rebuild)(void*, HandOverItem*);
} HandoverClip;

#endif
