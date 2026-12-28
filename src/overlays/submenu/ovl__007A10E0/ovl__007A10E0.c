#include "global.h"
#include "m_submenu.h"
#include "overlays/submenu/submenu_ovl/m_submenu_ovl.h"
#include "overlays/gamestates/ovl_play/m_play.h"
#include "overlays/submenu/hand_ovl/m_hand_ovl.h"
#include "m_bgm.h"
#include "overlays/submenu/tag_ovl/m_tag_ovl.h"
#include "overlays/submenu/haniwaPortrait_ovl/m_haniwaPortrait_ovl.h"

typedef struct_8085E9B0_unk_10088 MenuInfo;


#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/submenu/ovl__007A10E0/ovl__007A10E0/func_808A4780_jp.s")

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/submenu/ovl__007A10E0/ovl__007A10E0/func_808A4840_jp.s")

void func_808A4978_jp(Submenu* submenu, MenuInfo* menu) {
    submenu->unk_2C->moveMove(submenu, (struct_mSM_move_Move_arg1*)menu);
}

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/submenu/ovl__007A10E0/ovl__007A10E0/func_808A49A8_jp.s")

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/submenu/ovl__007A10E0/ovl__007A10E0/func_808A4A58_jp.s")

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/submenu/ovl__007A10E0/ovl__007A10E0/func_808A4B94_jp.s")

void func_808A4C10_jp(Submenu* submenu, MenuInfo* menu) {
    submenu->unk_2C->moveEnd(submenu, (struct_mSM_return_func_arg1*)menu);
}

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/submenu/ovl__007A10E0/ovl__007A10E0/func_808A4C40_jp.s")

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/submenu/ovl__007A10E0/ovl__007A10E0/func_808A4DB0_jp.s")

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/submenu/ovl__007A10E0/ovl__007A10E0/func_808A5034_jp.s")

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/submenu/ovl__007A10E0/ovl__007A10E0/func_808A5594_jp.s")

extern void func_808A5594_jp(Submenu*, MenuInfo*, Game_Play*);

void func_808A5BD4_jp(Submenu* submenu, Game_Play* game) {
    MenuInfo* menu = &submenu->unk_2C->unk_10088[SUBMENU_PROGRAM_19];
    menu->unk_10(submenu, game);
    func_808A5594_jp(submenu, menu, game);
}

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/submenu/ovl__007A10E0/ovl__007A10E0/func_808A5C28_jp.s")

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/submenu/ovl__007A10E0/ovl__007A10E0/func_808A5C94_jp.s")

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/submenu/ovl__007A10E0/ovl__007A10E0/func_808A5D7C_jp.s")

void func_808A5E14_jp(Submenu* submenu) {
    submenu->unk_2C->tagList = NULL;
}
