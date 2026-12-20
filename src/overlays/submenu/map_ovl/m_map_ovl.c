#include "m_map_ovl.h"
#include "../submenu_ovl/m_submenu_ovl.h"
#include "audio.h"
#include "m_common_data.h"
#include "m_field_make.h"

typedef struct MapOverlay {
    /* 0x0000 */ u8 unk_0000[0x3C40];
    /* 0x3C40 */ FieldMakeComboInfo* combinationTable;
    /* 0x3C44 */ u8 unk_3C44[0x314];
} MapOverlay;

typedef struct MapLabelInfo {
    /* 0x00 */ u8 unk_00[0x10];
    /* 0x10 */ s16 count;
    /* 0x12 */ s16 type;
} MapLabelInfo;

extern MapOverlay B_808900F0_jp;
extern void (*D_8088FE8C_jp[])(Submenu*, struct_8085E9B0_unk_10088*);
extern struct_func_8085D43C_jp_arg2 D_808900B0_jp;
extern struct_func_8085D43C_jp_arg2 D_808900B8_jp;

void func_8088E430_jp(MapOverlay* map, struct_8085E9B0_unk_10088* menu);
void func_8088E940_jp(struct_8085E9B0_unk_10088* menu);
void func_8088F8BC_jp(Submenu* submenu, struct Game_Play* play, struct_8085E9B0_unk_10088* menu);

s32 func_8088DBD0_jp(u8 kind) {
    s32 result = 1;

    if (kind <= 8 || kind == 0x3D || kind == 0x3E || kind == 9 || kind == 10) {
        result = 0;
    }
    return result;
}

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/submenu/map_ovl/m_map_ovl/func_8088DC18_jp.s")

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/submenu/map_ovl/m_map_ovl/func_8088DD44_jp.s")

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/submenu/map_ovl/m_map_ovl/func_8088DDA4_jp.s")

u16 func_8088DE44_jp(MapOverlay* map, s32 blockX, s32 blockZ) {
    return ((FieldMakeComboInfo*)((char*)map->combinationTable + (6 * common_data.save.combinationTable[blockZ][blockX].combinationType))) [0].fgId;
}

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/submenu/map_ovl/m_map_ovl/func_8088DE88_jp.s")

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/submenu/map_ovl/m_map_ovl/func_8088E230_jp.s")

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/submenu/map_ovl/m_map_ovl/func_8088E430_jp.s")

void func_8088E5EC_jp(Submenu* submenu, struct_mSM_move_Move_arg1* menu) {
    submenu->unk_2C->moveMove(submenu, menu);
}

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/submenu/map_ovl/m_map_ovl/func_8088E61C_jp.s")

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/submenu/map_ovl/m_map_ovl/func_8088E7E8_jp.s")

void func_8088E8B0_jp(Submenu* submenu, struct_mSM_return_func_arg1* menu) {
    submenu->unk_2C->moveEnd(submenu, menu);
}

void func_8088E8E0_jp(Submenu* submenu) {
    struct_8085E9B0_unk_10088* menu = &submenu->unk_2C->unk_10088[SUBMENU_PROGRAM_MAP];

    menu->unk_0C(submenu);
    D_8088FE8C_jp[menu->procStatus](submenu, menu);
}

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/submenu/map_ovl/m_map_ovl/func_8088E940_jp.s")

s32 func_8088EA34_jp(MapLabelInfo* label) {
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

void func_8088FAEC_jp(Submenu* submenu, struct Game_Play* play) {
    struct_8085E9B0_unk_10088* menu = &submenu->unk_2C->unk_10088[SUBMENU_PROGRAM_MAP];

    menu->unk_10(submenu, play);
    func_8088F8BC_jp(submenu, play, menu);
}

void mMP_map_ovl_set_proc(Submenu* submenu) {
    struct_8085E9B0_unk_10670* control = &submenu->unk_2C->unk_10670;

    control->unk_00 = func_8088E8E0_jp;
    control->unk_04 = func_8088FAEC_jp;
}

void func_8088FB70_jp(Submenu* submenu) {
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
    func_8088FB70_jp(submenu);
    mMP_map_ovl_set_proc(submenu);
}

void mMP_map_ovl_destruct(Submenu* submenu) {
    submenu->unk_2C->map = NULL;
}
