#include "global.h"
#include "m_submenu.h"
#include "overlays/submenu/submenu_ovl/m_submenu_ovl.h"
#include "overlays/gamestates/ovl_play/m_play.h"
#include "overlays/submenu/hand_ovl/m_hand_ovl.h"
#include "m_bgm.h"

typedef struct_8085E9B0_unk_10088 MenuInfo;


void func_808988F0_jp(Submenu* submenu, MenuInfo* menu) {
    submenu->unk_2C->moveMove(submenu, (struct_mSM_move_Move_arg1*)menu);
}

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/submenu/ovl__0079C020/ovl__0079C020/func_80898920_jp.s")

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/submenu/ovl__0079C020/ovl__0079C020/func_80898C20_jp.s")

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/submenu/ovl__0079C020/ovl__0079C020/func_80898CEC_jp.s")

void func_80898EA4_jp(Submenu* submenu, MenuInfo* menu) {
    submenu->unk_2C->moveEnd(submenu, (struct_mSM_return_func_arg1*)menu);
}

extern void (*D_8089A110_jp[])(Submenu*, MenuInfo*);

void func_80898ED4_jp(Submenu* submenu) {
    MenuInfo* menu = &submenu->unk_2C->unk_10088[SUBMENU_PROGRAM_8];
    menu->unk_0C(submenu);
    D_8089A110_jp[menu->procStatus](submenu, menu);
}

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/submenu/ovl__0079C020/ovl__0079C020/func_80898F34_jp.s")

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/submenu/ovl__0079C020/ovl__0079C020/func_80899088_jp.s")

extern void func_80899088_jp(Submenu*, MenuInfo*, Game_Play*);

void func_80899D30_jp(Submenu* submenu, Game_Play* game) {
    MenuInfo* menu = &submenu->unk_2C->unk_10088[SUBMENU_PROGRAM_8];
    menu->unk_10(submenu, game);
    func_80899088_jp(submenu, menu, game);
}

void func_80898ED4_jp(Submenu*);
void func_80899D30_jp(Submenu*, Game_Play*);

void func_80899D84_jp(Submenu* submenu) {
    struct_8085E9B0_unk_10670* control = &submenu->unk_2C->unk_10670;
    control->unk_00 = func_80898ED4_jp;
    control->unk_04 = func_80899D30_jp;
}

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/submenu/ovl__0079C020/ovl__0079C020/func_80899DB4_jp.s")

extern struct_func_8085D43C_jp_arg2 D_8089A148_jp;
extern struct_func_8085D43C_jp_arg2 D_8089A150_jp;
extern u8 B_8089A180_jp[];
extern void* B_8089A1A4_jp;
void func_80898F34_jp(MenuInfo*);
void func_80899DB4_jp(Submenu*);

void func_80899E34_jp(Submenu* submenu) {
    struct_8085E9B0* overlay = submenu->unk_2C;

    if (overlay->unk_10704 == NULL) {
        submenu->unk_2C->unk_106CC(
            submenu, &overlay->unk_10088[SUBMENU_PROGRAM_8].resources,
            &D_8089A148_jp);
        submenu->unk_2C->unk_106CC(
            submenu, &B_8089A1A4_jp, &D_8089A150_jp);
        overlay->unk_10704 = B_8089A180_jp;
        func_80898F34_jp(&overlay->unk_10088[SUBMENU_PROGRAM_8]);
    }
    func_80899DB4_jp(submenu);
    func_80899D84_jp(submenu);
    mBGMPsComp_pause(2);
}

void func_80899F00_jp(Submenu* submenu) {
    submenu->unk_2C->unk_10704 = NULL;
    mBGMPsComp_pause(5);
}
