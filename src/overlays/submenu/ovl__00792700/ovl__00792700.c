#include "global.h"
#include "m_submenu.h"
#include "overlays/submenu/submenu_ovl/m_submenu_ovl.h"
#include "overlays/gamestates/ovl_play/m_play.h"
#include "m_lib.h"
#include "6B3DC0.h"
#include "gfx.h"
#include "audio.h"
typedef struct_8085E9B0_unk_10088 MenuInfo;
typedef struct NativeAddressOverlay {
    u8 pageBitfield;
    u8 pageCount;
    u8 procIdx;
    u8 curIdx;
    u8 nextIdx;
    u8 selectedEntry;
    u8 unk_06;
    u8 pageEntryCount[3];
    u8 unk_0A[2];
    f32 posX;
    f32 speedX;
    f32 pile[3];
    f32 goalPile[3];
} NativeAddressOverlay;



#include "audio.h"

/* GameCube mAD_cancel_edit; original native behavior retained. */
void func_8088ADB0_jp(Submenu* submenu, MenuInfo* menu) {
    MenuInfo* previous =
        &submenu->unk_2C->unk_10088[menu->unk_08];

    if (previous->procStatus == 1) {
        submenu->unk_2C->returnFunc(
            submenu, (struct_mSM_return_func_arg1*)menu);

        submenu->unk_2C->moveChgBase(
            (struct_mSM_move_chg_base_arg0*)previous, 4);

        sAdo_SysTrgStart(0x1003);
    }
}

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/submenu/ovl__00792700/ovl__00792700/func_8088AE48_jp.s")

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/submenu/ovl__00792700/ovl__00792700/func_8088AEB8_jp.s")

extern s32 func_8088AE48_jp(NativeAddressOverlay*, s32, s32);
extern void func_8088AEB8_jp(NativeAddressOverlay*, f32*, s32);
/* GameCube mAD_move_between; original native behavior retained. */
void func_8088AFC8_jp(Submenu* submenu, s32 add) {
    s32 next;
    NativeAddressOverlay* address = submenu->unk_2C->addressOverlay;

    next = func_8088AE48_jp(address, address->curIdx, add);
    if (next != -1) {
        address->procIdx = 3;
        if (add == -1) {
            address->speedX = 1.0f;
        } else {
            address->speedX = -1.0f;
        }
        address->nextIdx = next;
        func_8088AEB8_jp(address, address->goalPile, next);
        sAdo_SysTrgStart(0x41C);
    }
}

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/submenu/ovl__00792700/ovl__00792700/func_8088B060_jp.s")

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/submenu/ovl__00792700/ovl__00792700/func_8088B140_jp.s")

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/submenu/ovl__00792700/ovl__00792700/func_8088B250_jp.s")

/* GameCube mAD_refuse_proc; original native behavior retained. */
void func_8088B330_jp(Submenu* submenu, MenuInfo* menu) {
    if (submenu->unk_2C->unk_10670.unk_1C & 0xD000) {
        func_8088ADB0_jp(submenu, menu);
    }
}

/* GameCube mAD_start_proc; original native behavior retained. */
void func_8088B36C_jp(Submenu* submenu, MenuInfo* menu) {
    NativeAddressOverlay* address = submenu->unk_2C->addressOverlay;
    u32 trigger = submenu->unk_2C->unk_10670.unk_1C;
    if (trigger & 0x4000) {
        func_8088ADB0_jp(submenu, menu);
    } else if (trigger & 0x9000) {
        address->procIdx = 2;
        sAdo_SysTrgStart(2);
        func_8088AEB8_jp(address, address->pile, address->curIdx);
        address->selectedEntry = 0;
    }
}

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/submenu/ovl__00792700/ovl__00792700/func_8088B3E4_jp.s")

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/submenu/ovl__00792700/ovl__00792700/func_8088B588_jp.s")

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/submenu/ovl__00792700/ovl__00792700/func_8088B708_jp.s")

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/submenu/ovl__00792700/ovl__00792700/func_8088B7C0_jp.s")

/* GameCube mAD_move_Wait; original native behavior retained. */
void func_8088B804_jp(Submenu* submenu, MenuInfo* menu) {
    typedef struct { u8 unk_00[2]; u8 headerPos; } NativeBoardHeaderState;
    NativeAddressOverlay* address = submenu->unk_2C->addressOverlay;
    NativeBoardHeaderState* board = (NativeBoardHeaderState*)submenu->unk_2C->board;
    menu->nextProc = 1;
    if (board->headerPos == 1) {
        menu->procStatus = 1;
        menu->nextProc = 2;
        address->procIdx = 2;
        address->selectedEntry = 0;
        if (address->pageEntryCount[0] != 0) {
            address->curIdx = 0;
        } else if (address->pageEntryCount[1] != 0) {
            address->curIdx = 1;
        }
        func_8088AEB8_jp(address, address->pile, address->curIdx);
    }
}

/* GameCube mAD_move_End; original native behavior retained. */
void func_8088B890_jp(Submenu* submenu, MenuInfo* menu) {
    submenu->unk_2C->moveEnd(submenu, (struct_mSM_return_func_arg1*)menu);
}

extern void (*D_8088C874_jp[])(Submenu*, MenuInfo*);
/* GameCube mAD_address_ovl_move; original native behavior retained. */
void func_8088B8C0_jp(Submenu* submenu) {
    MenuInfo* menu = &submenu->unk_2C->unk_10088[SUBMENU_PROGRAM_13];
    menu->unk_0C(submenu);
    D_8088C874_jp[menu->procStatus](submenu, menu);
}

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/submenu/ovl__00792700/ovl__00792700/func_8088B920_jp.s")

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/submenu/ovl__00792700/ovl__00792700/func_8088B9F4_jp.s")

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/submenu/ovl__00792700/ovl__00792700/func_8088BB78_jp.s")

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/submenu/ovl__00792700/ovl__00792700/func_8088BCF4_jp.s")

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/submenu/ovl__00792700/ovl__00792700/func_8088BF80_jp.s")

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/submenu/ovl__00792700/ovl__00792700/func_8088C18C_jp.s")

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/submenu/ovl__00792700/ovl__00792700/func_8088C24C_jp.s")

void func_8088B8C0_jp(Submenu*);
void func_8088C24C_jp(Submenu*, Game_Play*);
/* GameCube mAD_address_ovl_set_proc; original native behavior retained. */
void func_8088C344_jp(Submenu* submenu) {
    struct_8085E9B0_unk_10670* control = &submenu->unk_2C->unk_10670;
    control->unk_00 = func_8088B8C0_jp;
    control->unk_04 = func_8088C24C_jp;
}

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/submenu/ovl__00792700/ovl__00792700/func_8088C374_jp.s")

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/submenu/ovl__00792700/ovl__00792700/func_8088C4A0_jp.s")

/* GameCube mAD_address_ovl_destruct; original native behavior retained. */
void func_8088C548_jp(Submenu* submenu) {
    submenu->unk_2C->addressOverlay = NULL;
}
