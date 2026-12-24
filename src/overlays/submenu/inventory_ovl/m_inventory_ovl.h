#ifndef M_INVENTORY_OVL_H
#define M_INVENTORY_OVL_H

#include "ultra64.h"
#include "unk.h"
#include "c_keyframe.h"
#include "PreRender.h"

struct Submenu;

typedef struct InventoryEffect {
    s32 timer;
    xyz_t pos;
    f32 scale;
    f32 speed;
} InventoryEffect; // size = 0x18

typedef struct InventoryOverlay {
    /* 0x000 */ SkeletonInfoR playerMainKeyframe;
    /* 0x070 */ SkeletonInfoR playerComKeyframe;
    /* 0x0E0 */ s_xyz playerWork[27];
    /* 0x182 */ s_xyz playerMorph[27];
    /* 0x224 */ SkeletonInfoR itemKeyframe;
    /* 0x294 */ s_xyz itemWork[7];
    /* 0x2BE */ s_xyz itemMorph[7];
    /* 0x2E8 */ MtxF itemMtx;
    /* 0x328 */ MtxF foodMtx;
    /* 0x368 */ PreRender render;
    /* 0x3B8 */ u16 selectableItemBits;
    /* 0x3BA */ u16 selectableMailBits;
    /* 0x3BC */ u32 displayMoney;
    /* 0x3C0 */ s32 displayMoneyChangeStep;
    /* 0x3C4 */ xyz_t shovelPos;
    /* 0x3D0 */ xyz_t releasePos;
    /* 0x3DC */ u8 shovelFlag;
    /* 0x3DD */ u8 releaseFlag;
    /* 0x3DE */ u8 foodIdx;
    /* 0x3DF */ u8 itemScaleType[15];
    /* 0x3EE */ u8 pageOrder[3];
    /* 0x3F1 */ u8 nextPageId;
    /* 0x3F2 */ s16 pageMoveTimer;
    /* 0x3F4 */ s16 removeTimer;
    /* 0x3F6 */ u8 unk_3F6[2];
    /* 0x3F8 */ InventoryEffect effects[20];
    /* 0x5D8 */ u16 (*setCollectItemNo)(s32, s32);
    /* 0x5DC */ u8 unk_5DC[4];
} InventoryOverlay; // size = 0x5E0


void mIV_inventory_ovl_construct(struct Submenu* submenu);
void mIV_inventory_ovl_destruct(struct Submenu* submenu);
void mIV_inventory_ovl_set_proc(struct Submenu* submenu);

#endif
