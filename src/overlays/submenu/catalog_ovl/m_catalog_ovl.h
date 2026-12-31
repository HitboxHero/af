#ifndef M_CATALOG_OVL_H
#define M_CATALOG_OVL_H

#include "ultra64.h"
#include "unk.h"
#include "PreRender.h"
#include "overlays/actors/ovl_My_Room/ac_my_room.h"

typedef struct CatalogItem {
    /* 0x000 */ u16 itemIndex;
    /* 0x002 */ u8 unk_002[6];
    /* 0x008 */ xyz_t position;
    /* 0x014 */ u8 unk_014[0x20];
    /* 0x034 */ f32 rotationY;
    /* 0x038 */ u8 unk_038[0x740 - 0x38];
    /* 0x740 */ void* programBank;
    /* 0x744 */ void* objectBank;
    /* 0x748 */ FurnitureActorProfile* profile;
    /* 0x74C */ s32 segmentOffset;
    /* 0x750 */ s16 drawType;
    /* 0x752 */ s16 timer;
    /* 0x754 */ u32 price;
    /* 0x758 */ f32 scale;
    /* 0x75C */ f32 posY;
} CatalogItem; // size = 0x760

/* Page stride 0x3C6 from native page selection and initialization. */
typedef struct CatalogPage {
    s16 itemCount;
    s16 topIndex;
    s16 selectedRow;
    u8 completed;
    u8 unk_07;
    u16 itemList[444];
    char itemNames[7][10];
} CatalogPage;

typedef struct CatalogOverlay {
    /* 0x0000 */ u8 itemDataIndex;
    /* 0x0001 */ u8 pageNo;
    /* 0x0002 */ s16 pageTimer;
    /* 0x0004 */ u32 unk_0004;
    /* 0x0008 */ CatalogItem itemData[2];
    /* 0x0EC8 */ CatalogPage pages[9];
    /* 0x30C0 */ PreRender render;
    /* 0x3110 */ u8 pageOrder[9];
    /* 0x3119 */ u8 changed;
    /* 0x311A */ u8 counter;
    /* 0x311B */ u8 alpha;
    /* 0x311C */ u8 unk_311C[4];
} CatalogOverlay;



struct Submenu;

void mCL_catalog_ovl_construct(struct Submenu* submenu);
void mCL_catalog_ovl_destruct(struct Submenu* submenu);
void mCL_catalog_ovl_set_proc(struct Submenu* submenu);

#endif
