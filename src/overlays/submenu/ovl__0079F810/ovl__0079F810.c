#include "global.h"
#include "m_submenu.h"
#include "overlays/submenu/submenu_ovl/m_submenu_ovl.h"
#include "overlays/gamestates/ovl_play/m_play.h"
#include "overlays/submenu/hand_ovl/m_hand_ovl.h"
#include "m_bgm.h"
#include "m_common_data.h"
#include "audio.h"
#include "6C97F0.h"
#include "m_cpak.h"
#include "s_cpak.h"
#include "padmgr.h"

typedef struct_8085E9B0_unk_10088 MenuInfo;


#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/submenu/ovl__0079F810/ovl__0079F810/func_808A2EA0_jp.s")

s32 func_808A2FF0_jp(s32 index) {
    PakInfo* pak = mCPk_get_pkinfo();
    OSPfsState* state = &pak->unk_94[index];
    OSMesgQueue* lock = padmgr_LockSerialMesgQ();
    s32 result = sCPk_DeleteFile(&pak->pfsInfo, state);
    padmgr_UnlockSerialMesgQ(lock);
    return result;
}

s32 func_808A3054_jp(void) {
    PakInfo* pak = mCPk_get_pkinfo();
    OSMesgQueue* lock = padmgr_LockSerialMesgQ();
    s32 result = sCPk_RepairID(&pak->pfsInfo);
    padmgr_UnlockSerialMesgQ(lock);
    return result;
}

typedef struct NativeCPManageOverlay {
    u8 unk_00[2];
    u8 unk_02, unk_03;
    u8 unk_04[2];
    s16 timer;
    f32 position, offset;
} NativeCPManageOverlay;
void func_808A309C_jp(MenuInfo* menu, NativeCPManageOverlay* state) {
    state->unk_02 = 0;
    menu->procStatus = 0;
    if (menu->unk_38 == 9) {
        state->unk_03 = 8;
        menu->nextProc = 0;
    } else {
        menu->nextProc = 4;
    }
}

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/submenu/ovl__0079F810/ovl__0079F810/func_808A30D0_jp.s")

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/submenu/ovl__0079F810/ovl__0079F810/func_808A3164_jp.s")

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/submenu/ovl__0079F810/ovl__0079F810/func_808A32B4_jp.s")

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/submenu/ovl__0079F810/ovl__0079F810/func_808A3434_jp.s")

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/submenu/ovl__0079F810/ovl__0079F810/func_808A35EC_jp.s")

void func_808A3758_jp(Submenu* submenu, MenuInfo* menu) {
    submenu->unk_2C->moveEnd(submenu, (struct_mSM_return_func_arg1*)menu);
}

extern void (*D_808A4580_jp[])(Submenu*, MenuInfo*);

void func_808A3788_jp(Submenu* submenu) {
    struct_8085E9B0* overlay = submenu->unk_2C;
    MenuInfo* menu = &overlay->unk_10088[SUBMENU_PROGRAM_18];

    menu->unk_0C(submenu);
    D_808A4580_jp[menu->procStatus](submenu, menu);
}

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/submenu/ovl__0079F810/ovl__0079F810/func_808A37F0_jp.s")

extern void func_808A37F0_jp(Submenu*, MenuInfo*, Game_Play*);

void func_808A4004_jp(Submenu* submenu, Game_Play* game) {
    MenuInfo* menu = &submenu->unk_2C->unk_10088[SUBMENU_PROGRAM_18];
    menu->unk_10(submenu, game);
    func_808A37F0_jp(submenu, menu, game);
}

extern void func_808A3788_jp(Submenu*);

void func_808A4058_jp(Submenu* submenu) {
    struct_8085E9B0* overlay = submenu->unk_2C;
    struct_8085E9B0_unk_10670* control = &overlay->unk_10670;
    control->unk_00 = func_808A3788_jp;
    control->unk_04 = func_808A4004_jp;
}

void func_808A4084_jp(Submenu* submenu, MenuInfo* menu) {
    NativeCPManageOverlay* state = submenu->unk_2C->unk_10718;

    submenu->unk_2C->animationFlag = FALSE;
    menu->procStatus = 0;

    if (menu->unk_38 == 0 || menu->unk_38 == 1 || menu->unk_38 == 2) {
        menu->nextProc = 1;
        state->timer = 15;
    } else {
        menu->nextProc = 2;
    }

    state->position = 0.0f;
    state->offset = 0.0f;
    state->unk_02 = 1;
}

extern struct_func_8085D43C_jp_arg2 D_808A45B4_jp;
extern u8 B_808A45D0_jp[];
extern void func_808A4084_jp(Submenu*, MenuInfo*);

void func_808A40F0_jp(Submenu* submenu) {
    struct_8085E9B0* overlay = submenu->unk_2C;
    if (overlay->unk_10718 == NULL) {
        submenu->unk_2C->unk_106CC(submenu, &overlay->unk_10088[SUBMENU_PROGRAM_18].resources, &D_808A45B4_jp);
        overlay->unk_10718 = B_808A45D0_jp;
    }
    func_808A4084_jp(submenu, &overlay->unk_10088[SUBMENU_PROGRAM_18]);
    func_808A4058_jp(submenu);
}

void func_808A4188_jp(Submenu* submenu) {
    submenu->unk_2C->unk_10718 = NULL;
}
