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

/* Native Controller Pak editor play state. */
void func_808A49A8_jp(Submenu* submenu, MenuInfo* menu) {
    if (*(s32*)menu->unk_2C == 0) {
        mSM_open_submenu(submenu, SUBMENU_PROGRAM_18, 0, 0);
        menu->procStatus = 3;
        *(s32*)menu->unk_2C = 1;
        submenu->unk_2C->tag->changeTag(submenu, 12, 0, 0.0f, 0.0f, 0);
    } else {
        submenu->unk_2C->unk_10670.tagMove(submenu, menu);
    }
}

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/submenu/ovl__007A10E0/ovl__007A10E0/func_808A4A58_jp.s")

extern void func_808A4840_jp(Submenu*);

void func_808A4B94_jp(Submenu* submenu, MenuInfo* menu) {
    MenuInfo* next = &submenu->unk_2C->unk_10088[
        SUBMENU_PROGRAM_18];

    if (next->procStatus == 0 && next->nextProc == 4) {
        if (next->unk_38 == 0 && next->unk_3C == 0) {
            func_808A4840_jp(submenu);
            menu->procStatus = 1;
        } else {
            menu->procStatus = 1;
        }
    }
}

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

extern void func_808A4C40_jp(Submenu*);

void func_808A5C28_jp(Submenu* submenu) {
    struct_8085E9B0* overlay = submenu->unk_2C;
    struct_8085E9B0_unk_10670* control = &overlay->unk_10670;
    control->unk_00 = func_808A4C40_jp;
    control->unk_04 = func_808A5BD4_jp;
    if (overlay->hand != NULL && overlay->unk_10088[SUBMENU_PROGRAM_19].nextProc != 4) {
        submenu->unk_2C->hand->setHand(submenu);
    }
}

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/submenu/ovl__007A10E0/ovl__007A10E0/func_808A5C94_jp.s")

extern struct_func_8085D43C_jp_arg2 D_808A5EB0_jp;
extern TagListView B_808A5EC0_jp;
extern void func_808A5C94_jp(Submenu*, MenuInfo*);

void func_808A5D7C_jp(Submenu* submenu) {
    struct_8085E9B0* overlay = submenu->unk_2C;
    if (overlay->tagList == NULL) {
        submenu->unk_2C->unk_106CC(submenu, &overlay->unk_10088[SUBMENU_PROGRAM_19].resources, &D_808A5EB0_jp);
        overlay->tagList = &B_808A5EC0_jp;
    }
    func_808A5C94_jp(submenu, &overlay->unk_10088[SUBMENU_PROGRAM_19]);
    func_808A5C28_jp(submenu);
}

void func_808A5E14_jp(Submenu* submenu) {
    submenu->unk_2C->tagList = NULL;
}
