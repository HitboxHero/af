#include "m_map_ovl.h"
#include "../submenu_ovl/m_submenu_ovl.h"
#include "audio.h"
#include "m_common_data.h"
#include "m_field_make.h"
#include "m_std_dma.h"
#include "m_lib.h"
#include "libc/math.h"
#include "sys_math.h"

// Original N64 map layout: 30 acres, 512-byte DMA textures.
#define mMP_check_bg_kind func_8088DBD0_jp
#define mMP_dma_texture func_8088DD44_jp
#define mMP_set_map_texture_pal func_8088DDA4_jp
#define mMP_GetFgBlockName func_8088DE44_jp
#define mMP_move_Move func_8088E5EC_jp
#define mMP_move_Wait func_8088E7E8_jp
#define mMP_move_End func_8088E8B0_jp
#define mMP_map_ovl_move func_8088E8E0_jp
#define mMP_get_label_cnt func_8088EA34_jp
#define mMP_map_ovl_draw func_8088FAEC_jp
#define mMP_map_ovl_init func_8088FB70_jp

enum {
    MAP_COLUMNS = 5,
    MAP_ROWS = 6,
    MAP_BLOCK_COUNT = MAP_COLUMNS * MAP_ROWS,
    MAP_TEXTURE_BYTES = 0x200,
    MAP_CURSOR_FRAMES = 18
};

typedef struct MapLabelInfo {
    /* 0x00 */ u8 unk_00[0x10];
    /* 0x10 */ s16 count;
    /* 0x12 */ s16 type;
} MapLabelInfo;

typedef struct MapOverlay {
    /* 0x0000 */ u8 selectedX;
    /* 0x0001 */ u8 selectedZ;
    /* 0x0002 */ u8 playerX;
    /* 0x0003 */ u8 playerZ;
    /* 0x0004 */ f32 cursorX;
    /* 0x0008 */ f32 cursorZ;
    /* 0x000C */ f32 targetX;
    /* 0x0010 */ f32 targetZ;
    /* 0x0014 */ s32 cursorFrame;
    /* 0x0018 */ u8 unk_0018[8];
    /* 0x0020 */ u8 mapTextures[MAP_BLOCK_COUNT][MAP_TEXTURE_BYTES];
    /* 0x3C20 */ u8 mapPalettes[MAP_BLOCK_COUNT];
    /* 0x3C3E */ u8 unk_3C3E[2];
    /* 0x3C40 */ FieldMakeComboInfo* combinationTable;
    /* 0x3C44 */ u8 unk_3C44[0xAC];
    /* 0x3CF0 */ MapLabelInfo labels[MAP_BLOCK_COUNT];
    /* 0x3F48 */ u8 unk_3F48[6];
    /* 0x3F4E */ u8 landNameLength;
    /* 0x3F4F */ u8 unk_3F4F[9];
} MapOverlay;

extern MapOverlay B_808900F0_jp;
extern void (*D_8088FE8C_jp[])(Submenu*, struct_8085E9B0_unk_10088*);
extern struct_func_8085D43C_jp_arg2 D_808900B0_jp;
extern struct_func_8085D43C_jp_arg2 D_808900B8_jp;

void func_8088E430_jp(MapOverlay* map, struct_8085E9B0_unk_10088* menu);
void func_8088E940_jp(struct_8085E9B0_unk_10088* menu);
void func_8088F8BC_jp(Submenu* submenu, struct Game_Play* play, struct_8085E9B0_unk_10088* menu);

s32 mMP_check_bg_kind(u8 kind) {
    s32 result = 1;

    if (kind <= 8 || kind == 0x3D || kind == 0x3E || kind == 9 || kind == 10) {
        result = 0;
    }
    return result;
}

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/submenu/map_ovl/m_map_ovl/func_8088DC18_jp.s")

extern u8* D_8088FCE0_jp[];
extern u8 D_18BC000[];
extern u8 D_6000000[];
void mMP_dma_texture(u8* texture, s32 type) {
    DmaMgr_RequestSyncDebug(texture, (u32)D_8088FCE0_jp[type] - (u32)D_6000000 + (u32)D_18BC000,
                            MAP_TEXTURE_BYTES, "../m_map_ovl.c", 0x121);
}

extern void func_8088DC18_jp(s32*, s32);
extern u8 D_8088FE30_jp[];
void mMP_set_map_texture_pal(MapOverlay* map) {
    s32 maxNoTable[MAP_BLOCK_COUNT];
    s32 i;
    func_8088DC18_jp(maxNoTable, MAP_BLOCK_COUNT);
    for (i = 0; i < MAP_BLOCK_COUNT; i++) {
        map->mapPalettes[i] = D_8088FE30_jp[maxNoTable[i]];
        mMP_dma_texture(map->mapTextures[i], maxNoTable[i]);
    }
}

u16 mMP_GetFgBlockName(MapOverlay* map, s32 blockX, s32 blockZ) {
    return ((FieldMakeComboInfo*)((char*)map->combinationTable + (6 * common_data.save.combinationTable[blockZ][blockX].combinationType))) [0].fgId;
}

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/submenu/map_ovl/m_map_ovl/func_8088DE88_jp.s")

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/submenu/map_ovl/m_map_ovl/func_8088E230_jp.s")

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/submenu/map_ovl/m_map_ovl/func_8088E430_jp.s")

void mMP_move_Move(Submenu* submenu, struct_mSM_move_Move_arg1* menu) {
    submenu->unk_2C->moveMove(submenu, menu);
}

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/submenu/map_ovl/m_map_ovl/func_8088E61C_jp.s")

void mMP_move_Wait(Submenu* submenu, struct_8085E9B0_unk_10088* menu) {
    MapOverlay* map = submenu->unk_2C->map;
    f32 xRemain = add_calc(&map->cursorX, map->targetX, 0.7f, 19.0f, 1.8f);
    f32 zRemain = add_calc(&map->cursorZ, map->targetZ, 0.7f, 19.0f, 1.8f);
    if (fabsf(xRemain) < 0.1f && fabsf(zRemain) < 0.1f) {
        menu->procStatus = 1;
    }
}

void mMP_move_End(Submenu* submenu, struct_mSM_return_func_arg1* menu) {
    submenu->unk_2C->moveEnd(submenu, menu);
}

void mMP_map_ovl_move(Submenu* submenu) {
    struct_8085E9B0_unk_10088* menu = &submenu->unk_2C->unk_10088[SUBMENU_PROGRAM_MAP];

    menu->unk_0C(submenu);
    D_8088FE8C_jp[menu->procStatus](submenu, menu);
}

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/submenu/map_ovl/m_map_ovl/func_8088E940_jp.s")

s32 mMP_get_label_cnt(MapLabelInfo* label) {
    s32 type = label->type;
    s32 count;

    if (type == 0 || type == 1) {
        count = label->count;
    } else {
        count = 1;
    }
    return count;
}

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/submenu/map_ovl/m_map_ovl/func_8088EA60_jp.s")

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/submenu/map_ovl/m_map_ovl/func_8088EDE0_jp.s")

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/submenu/map_ovl/m_map_ovl/func_8088EFC8_jp.s")

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/submenu/map_ovl/m_map_ovl/func_8088F110_jp.s")

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/submenu/map_ovl/m_map_ovl/func_8088F37C_jp.s")

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/submenu/map_ovl/m_map_ovl/func_8088F49C_jp.s")

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/submenu/map_ovl/m_map_ovl/func_8088F73C_jp.s")

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/submenu/map_ovl/m_map_ovl/func_8088F8BC_jp.s")

void mMP_map_ovl_draw(Submenu* submenu, struct Game_Play* play) {
    struct_8085E9B0_unk_10088* menu = &submenu->unk_2C->unk_10088[SUBMENU_PROGRAM_MAP];

    menu->unk_10(submenu, play);
    func_8088F8BC_jp(submenu, play, menu);
}

void mMP_map_ovl_set_proc(Submenu* submenu) {
    struct_8085E9B0_unk_10670* control = &submenu->unk_2C->unk_10670;

    control->unk_00 = mMP_map_ovl_move;
    control->unk_04 = mMP_map_ovl_draw;
}

void mMP_map_ovl_init(Submenu* submenu) {
    struct_8085E9B0_unk_10088* menu = &submenu->unk_2C->unk_10088[SUBMENU_PROGRAM_MAP];

    submenu->unk_2C->animationFlag = 0;
    submenu->unk_2C->moveChgBase((struct_mSM_move_chg_base_arg0*)menu, 5);
    sAdo_SysTrgStart(0x23);
    func_8088E430_jp(submenu->unk_2C->map, menu);
}

void mMP_map_ovl_construct(Submenu* submenu) {
    struct_8085E9B0* overlay = submenu->unk_2C;

    if (overlay->map == NULL) {
        struct_8085E9B0_unk_10088* menu = &overlay->unk_10088[SUBMENU_PROGRAM_MAP];

        overlay->map = &B_808900F0_jp;
        submenu->unk_2C->unk_106CC(submenu, &overlay->unk_10088[SUBMENU_PROGRAM_MAP].resources, &D_808900B0_jp);
        submenu->unk_2C->unk_106CC(submenu, (void**)&overlay->map->combinationTable, &D_808900B8_jp);
        func_8088E940_jp(menu);
    }
    mMP_map_ovl_init(submenu);
    mMP_map_ovl_set_proc(submenu);
}

void mMP_map_ovl_destruct(Submenu* submenu) {
    submenu->unk_2C->map = NULL;
}
