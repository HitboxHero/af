#include "global.h"
#include "m_submenu.h"
#include "overlays/submenu/submenu_ovl/m_submenu_ovl.h"
#include "overlays/gamestates/ovl_play/m_play.h"
#include "overlays/submenu/hand_ovl/m_hand_ovl.h"
#include "m_bgm.h"

typedef struct_8085E9B0_unk_10088 MenuInfo;


#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/submenu/ovl__0079A290/ovl__0079A290/func_80896B20_jp.s")

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/submenu/ovl__0079A290/ovl__0079A290/func_80896BA8_jp.s")

void func_80896C9C_jp(Submenu* submenu, MenuInfo* menu) {
    submenu->unk_2C->moveEnd(submenu, (struct_mSM_return_func_arg1*)menu);
}

extern void (*D_808973B8_jp[])(Submenu*, MenuInfo*);

void func_80896CCC_jp(Submenu* submenu) {
    MenuInfo* menu = &submenu->unk_2C->unk_10088[SUBMENU_PROGRAM_16];
    menu->unk_0C(submenu);
    D_808973B8_jp[menu->procStatus](submenu, menu);
    switch (menu->procStatus) {
        case 1:
            submenu->unk_2C->animationFlag = TRUE;
            break;
        case 0:
            submenu->unk_2C->animationFlag = FALSE;
            break;
    }
}

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/submenu/ovl__0079A290/ovl__0079A290/func_80896D70_jp.s")

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/submenu/ovl__0079A290/ovl__0079A290/func_8089700C_jp.s")

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/submenu/ovl__0079A290/ovl__0079A290/func_808971D8_jp.s")

extern void func_808971D8_jp(Submenu*, Game_Play*, MenuInfo*);

void func_80897238_jp(Submenu* submenu, Game_Play* game) {
    MenuInfo* menu = &submenu->unk_2C->unk_10088[SUBMENU_PROGRAM_16];
    menu->unk_10(submenu, game);
    func_808971D8_jp(submenu, game, menu);
}

void func_80896CCC_jp(Submenu*);
void func_80897238_jp(Submenu*, Game_Play*);

void func_8089728C_jp(Submenu* submenu) {
    struct_8085E9B0_unk_10670* control = &submenu->unk_2C->unk_10670;
    control->unk_00 = func_80896CCC_jp;
    control->unk_04 = func_80897238_jp;
}

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/submenu/ovl__0079A290/ovl__0079A290/func_808972BC_jp.s")

extern struct_func_8085D43C_jp_arg2 D_8089784C_jp;
extern u8 B_80897860_jp[];
void func_808972BC_jp(Submenu*);

void func_8089730C_jp(Submenu* submenu) {
    struct_8085E9B0* overlay = submenu->unk_2C;
    if (overlay->unk_106FC == NULL) {
        submenu->unk_2C->unk_106CC(submenu, &overlay->unk_10088[SUBMENU_PROGRAM_16].resources, &D_8089784C_jp);
        overlay->unk_106FC = B_80897860_jp;
    }
    func_808972BC_jp(submenu);
    func_8089728C_jp(submenu);
}

void func_80897394_jp(Submenu* submenu) {
    submenu->unk_2C->unk_106FC = NULL;
}
