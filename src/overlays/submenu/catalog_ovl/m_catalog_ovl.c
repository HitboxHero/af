#include "global.h"
#include "game.h"
#include "m_submenu.h"
#include "overlays/submenu/submenu_ovl/m_submenu_ovl.h"
#include "overlays/actors/ovl_My_Room/ac_my_room.h"
#include "ovlmgr.h"
#include "zurumode.h"
#include "m_std_dma.h"
#include "PreRender.h"

/* Native preview layout, distinct from later GameCube's larger buffers. */
typedef struct CatalogItem {
    /* 0x000 */ u16 itemIndex;
    /* 0x002 */ u8 unk_002[6];
    /* 0x008 */ xyz_t position;
    /* 0x014 */ u8 unk_014[0x72C];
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

typedef char CatalogPage_size_check[(sizeof(CatalogPage) == 0x3C6) ? 1 : -1];
typedef char CatalogOverlay_render_offset[(offsetof(CatalogOverlay, render) == 0x30C0) ? 1 : -1];
typedef char CatalogOverlay_pages_offset[(offsetof(CatalogOverlay, pages) == 0xEC8) ? 1 : -1];
typedef char CatalogOverlay_counter_offset[(offsetof(CatalogOverlay, counter) == 0x311A) ? 1 : -1];
typedef char CatalogOverlay_size_check[(sizeof(CatalogOverlay) == 0x3120) ? 1 : -1];


typedef struct CatalogProgram {
    RomOffset vromStart;
    RomOffset vromEnd;
    void* vramStart;
    void* vramEnd;
} CatalogProgram;

extern CatalogProgram D_808A9888_jp[947];
extern uintptr_t D_808AD3B8_jp[947];

typedef char CatalogItem_size_check[(sizeof(CatalogItem) == 0x760) ? 1 : -1];
typedef char CatalogItem_profile_offset[(offsetof(CatalogItem, profile) == 0x748) ? 1 : -1];
typedef char CatalogItem_posY_offset[(offsetof(CatalogItem, posY) == 0x75C) ? 1 : -1];
typedef char CatalogOverlay_pointer_offset[(offsetof(struct_8085E9B0, catalog) == 0x10720) ? 1 : -1];

void func_808A7118_jp(Submenu*);
void func_808A9298_jp(Submenu*, struct Game_Play*);
void func_808A917C_jp(Submenu*, struct_8085E9B0_unk_10088*, struct Game_Play*);


/* Resolve native furniture object DMA range. */
void func_808A6100_jp(FurnitureActorProfile* profile, RomOffset* start, s32* size, s32* offset) {
    RomOffset vromStart = profile->objectRomStart;
    RomOffset vromEnd = profile->objectRomEnd;
    if (vromStart != 0 && vromEnd != 0) {
        *start = vromStart;
        *size = (uintptr_t)profile->objectSegmentEnd - (uintptr_t)profile->objectSegmentStart;
        *offset = 0;
    } else {
        *start = 0;
        *size = 0;
        *offset = 0;
    }
}

/* GameCube mCL_dma_furniture_program; native loads a ROM overlay. */
void func_808A6148_jp(CatalogItem* item) {
    CatalogProgram* program = &D_808A9888_jp[item->itemIndex];
    ovlmgr_Load(program->vromStart, program->vromEnd, program->vramStart, program->vramEnd, item->programBank);
    item->profile = (FurnitureActorProfile*)((uintptr_t)item->programBank + D_808AD3B8_jp[item->itemIndex] - (uintptr_t)program->vramStart);
}

/* GameCube mCL_dma_furniture_bank; native supports DMA or an item callback. */
void func_808A61C8_jp(CatalogItem* item, u16 itemNo) {
    FurnitureActorProfile* profile = item->profile;
    RomOffset rom;
    s32 size;
    func_808A6100_jp(profile, &rom, &size, &item->segmentOffset);
    if (rom != 0) {
        DmaMgr_RequestSyncDebug(item->objectBank, rom, size, "../m_catalog_ovl.c", 0x193);
    } else if (profile->furnitureActorFunctions != NULL && profile->furnitureActorFunctions->furnitureDma != NULL) {
        profile->furnitureActorFunctions->furnitureDma(itemNo, item->objectBank);
        if (itemNo >= 0x15B0 && itemNo < 0x17AC) {
            item->segmentOffset = 0;
        }
    }
}

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/submenu/catalog_ovl/m_catalog_ovl/func_808A627C_jp.s")

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/submenu/catalog_ovl/m_catalog_ovl/func_808A6730_jp.s")

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/submenu/catalog_ovl/m_catalog_ovl/func_808A6854_jp.s")

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/submenu/catalog_ovl/m_catalog_ovl/func_808A694C_jp.s")

/* GameCube mCL_music_init; original N64 timer is 30. */
void func_808A6A44_jp(CatalogItem* item, u16 itemNo) {
    item->profile = NULL;
    item->drawType = 4;
    item->price = 0;
    item->timer = 30;
    item->scale = 0.55f;
    item->posY = -90.0f;
    item->itemIndex = itemNo - 0x2A00;
}

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/submenu/catalog_ovl/m_catalog_ovl/func_808A6A8C_jp.s")

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/submenu/catalog_ovl/m_catalog_ovl/func_808A6C54_jp.s")

/* GameCube mCL_move_Move */
void func_808A6E88_jp(Submenu* submenu, struct_mSM_move_Move_arg1* menuInfo) {
    submenu->unk_2C->moveMove(submenu, menuInfo);
}

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/submenu/catalog_ovl/m_catalog_ovl/func_808A6EB8_jp.s")

/* GameCube mCL_move_End */
void func_808A70E8_jp(Submenu* submenu, struct_mSM_return_func_arg1* menuInfo) {
    submenu->unk_2C->moveEnd(submenu, menuInfo);
}

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/submenu/catalog_ovl/m_catalog_ovl/func_808A7118_jp.s")

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/submenu/catalog_ovl/m_catalog_ovl/func_808A7250_jp.s")

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/submenu/catalog_ovl/m_catalog_ovl/func_808A75AC_jp.s")

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/submenu/catalog_ovl/m_catalog_ovl/func_808A7670_jp.s")

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/submenu/catalog_ovl/m_catalog_ovl/func_808A7710_jp.s")

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/submenu/catalog_ovl/m_catalog_ovl/func_808A77B4_jp.s")

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/submenu/catalog_ovl/m_catalog_ovl/func_808A7814_jp.s")

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/submenu/catalog_ovl/m_catalog_ovl/func_808A78E0_jp.s")

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/submenu/catalog_ovl/m_catalog_ovl/func_808A7B68_jp.s")

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/submenu/catalog_ovl/m_catalog_ovl/func_808A7C4C_jp.s")

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/submenu/catalog_ovl/m_catalog_ovl/func_808A7D58_jp.s")

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/submenu/catalog_ovl/m_catalog_ovl/func_808A7EAC_jp.s")

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/submenu/catalog_ovl/m_catalog_ovl/func_808A7F84_jp.s")

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/submenu/catalog_ovl/m_catalog_ovl/func_808A8218_jp.s")

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/submenu/catalog_ovl/m_catalog_ovl/func_808A835C_jp.s")

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/submenu/catalog_ovl/m_catalog_ovl/func_808A8DFC_jp.s")

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/submenu/catalog_ovl/m_catalog_ovl/func_808A917C_jp.s")

/* GameCube mCL_catalog_ovl_draw */
void func_808A9298_jp(Submenu* submenu, struct Game_Play* play) {
    struct_8085E9B0_unk_10088* menu = &submenu->unk_2C->unk_10088[SUBMENU_PROGRAM_CATALOG];
    menu->unk_10(submenu, play);
    func_808A917C_jp(submenu, menu, play);
}

void mCL_catalog_ovl_set_proc(Submenu* submenu) {
    struct_8085E9B0_unk_10670* control = &submenu->unk_2C->unk_10670;
    control->unk_00 = func_808A7118_jp;
    control->unk_04 = func_808A9298_jp;
}

/* GameCube mCL_check_item_collect_bit; native also has debug collection shortcut. */
s32 func_808A931C_jp(u32* bits, s32 index) {
    if (zurumode_flag >= 2 && zurumode_flag != 0 && (CONTROLLER2(gamePT)->cur.button & A_BUTTON) == A_BUTTON) {
        bits[index >> 5] |= 1U << (index & 31);
    }
    if (bits[index >> 5] & (1U << (index & 31))) {
        return TRUE;
    }
    return FALSE;
}

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/submenu/catalog_ovl/m_catalog_ovl/func_808A93A8_jp.s")

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/submenu/catalog_ovl/m_catalog_ovl/mCL_catalog_ovl_construct.s")

/* Native catalog state is statically allocated, not freed. */
void mCL_catalog_ovl_destruct(Submenu* submenu) {
    submenu->unk_2C->catalog = NULL;
}
