#include "6B3DC0.h"
#include "global.h"
#include "m_submenu.h"
#include "overlays/submenu/submenu_ovl/m_submenu_ovl.h"
#include "overlays/gamestates/ovl_play/m_play.h"
#include "overlays/submenu/hand_ovl/m_hand_ovl.h"
#include "m_bgm.h"

typedef struct_8085E9B0_unk_10088 MenuInfo;


void func_80895E00_jp(Submenu* submenu, MenuInfo* menu) {
    submenu->unk_2C->moveMove(submenu, (struct_mSM_move_Move_arg1*)menu);
}

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/submenu/ovl__00799580/ovl__00799580/func_80895E30_jp.s")

void func_8089607C_jp(Submenu* submenu, MenuInfo* menu) {
    submenu->unk_2C->moveEnd(submenu, (struct_mSM_return_func_arg1*)menu);
}

extern void (*D_808969E0_jp[])(Submenu*, MenuInfo*);

void func_808960AC_jp(Submenu* submenu) {
    MenuInfo* menu = &submenu->unk_2C->unk_10088[SUBMENU_PROGRAM_15];
    menu->unk_0C(submenu);
    D_808969E0_jp[menu->procStatus](submenu, menu);
}

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/submenu/ovl__00799580/ovl__00799580/func_8089610C_jp.s")

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/submenu/ovl__00799580/ovl__00799580/func_80896264_jp.s")

/* GameCube mEE_set_question_character, native text positioning and flags. */
extern u8 D_808969F4_jp[9];

void func_8089646C_jp(Submenu* submenu, GraphicsContext* graph, Game* game, f32 x, f32 y) {
    submenu->unk_2C->setCharMatrix(graph);
    y -= 194.0f;
    func_80090E98_jp(game, D_808969F4_jp, sizeof(D_808969F4_jp), x + 96.0f, -y,
                     80, 80, 230, 255, FALSE, FALSE, 1.0f, 1.0f, 0);
}

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/submenu/ovl__00799580/ovl__00799580/func_8089652C_jp.s")

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/submenu/ovl__00799580/ovl__00799580/func_808966A0_jp.s")

extern void func_808966A0_jp(Submenu*, Game_Play*, MenuInfo*);

void func_808967DC_jp(Submenu* submenu, Game_Play* game) {
    MenuInfo* menu = &submenu->unk_2C->unk_10088[SUBMENU_PROGRAM_15];
    menu->unk_10(submenu, game);
    func_808966A0_jp(submenu, game, menu);
}

void func_808960AC_jp(Submenu*);
void func_808967DC_jp(Submenu*, Game_Play*);

void func_80896830_jp(Submenu* submenu) {
    struct_8085E9B0_unk_10670* control = &submenu->unk_2C->unk_10670;
    control->unk_00 = func_808960AC_jp;
    control->unk_04 = func_808967DC_jp;
}

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/submenu/ovl__00799580/ovl__00799580/func_80896860_jp.s")

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/submenu/ovl__00799580/ovl__00799580/func_80896898_jp.s")

void func_80896938_jp(Submenu* submenu) {
    submenu->unk_2C->unk_106F8 = NULL;
}
