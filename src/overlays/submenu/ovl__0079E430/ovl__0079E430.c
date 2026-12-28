#include "global.h"
#include "m_submenu.h"
#include "overlays/submenu/submenu_ovl/m_submenu_ovl.h"
#include "overlays/gamestates/ovl_play/m_play.h"
#include "overlays/submenu/hand_ovl/m_hand_ovl.h"
#include "m_bgm.h"
#include "overlays/submenu/tag_ovl/m_tag_ovl.h"
#include "overlays/submenu/haniwaPortrait_ovl/m_haniwaPortrait_ovl.h"

typedef struct_8085E9B0_unk_10088 MenuInfo;


void func_8089AD40_jp(Submenu* submenu, MenuInfo* menu) {
    submenu->unk_2C->moveMove(submenu, (struct_mSM_move_Move_arg1*)menu);
}

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/submenu/ovl__0079E430/ovl__0079E430/func_8089AD70_jp.s")

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/submenu/ovl__0079E430/ovl__0079E430/func_8089AF38_jp.s")

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/submenu/ovl__0079E430/ovl__0079E430/func_8089B088_jp.s")

void func_8089B148_jp(Submenu* submenu, MenuInfo* menu) {
    submenu->unk_2C->moveEnd(submenu, (struct_mSM_return_func_arg1*)menu);
}

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/submenu/ovl__0079E430/ovl__0079E430/func_8089B178_jp.s")

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/submenu/ovl__0079E430/ovl__0079E430/func_8089B218_jp.s")

f32 func_8089B474_jp(Submenu* submenu, MenuInfo* menu, s32 page) {
    TagCPMailView* cp = submenu->unk_2C->cpMail;
    if (cp->pageMoveTimer == 0 || cp->nextPage == page) {
        return menu->unk_1C;
    }
    return -menu->unk_1C;
}

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/submenu/ovl__0079E430/ovl__0079E430/func_8089B4B4_jp.s")

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/submenu/ovl__0079E430/ovl__0079E430/func_8089BB00_jp.s")

extern void func_8089BB00_jp(Submenu*, MenuInfo*, Game_Play*);

void func_8089BC0C_jp(Submenu* submenu, Game_Play* game) {
    MenuInfo* menu = &submenu->unk_2C->unk_10088[SUBMENU_PROGRAM_17];
    menu->unk_10(submenu, game);
    func_8089BB00_jp(submenu, menu, game);
}

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/submenu/ovl__0079E430/ovl__0079E430/func_8089BC60_jp.s")

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/submenu/ovl__0079E430/ovl__0079E430/func_8089BCE0_jp.s")

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/submenu/ovl__0079E430/ovl__0079E430/func_8089BD4C_jp.s")

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/submenu/ovl__0079E430/ovl__0079E430/func_8089BE68_jp.s")

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/submenu/ovl__0079E430/ovl__0079E430/func_8089BF10_jp.s")
