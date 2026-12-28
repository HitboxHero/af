#include "global.h"
#include "m_submenu.h"
#include "overlays/submenu/submenu_ovl/m_submenu_ovl.h"
#include "overlays/gamestates/ovl_play/m_play.h"
#include "overlays/submenu/hand_ovl/m_hand_ovl.h"
#include "m_bgm.h"

typedef struct_8085E9B0_unk_10088 MenuInfo;


#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/submenu/ovl__0079B120/ovl__0079B120/func_808979C0_jp.s")

void func_80897AE8_jp(Submenu* submenu, MenuInfo* menu) {
    submenu->unk_2C->moveMove(submenu, (struct_mSM_move_Move_arg1*)menu);
}

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/submenu/ovl__0079B120/ovl__0079B120/func_80897B18_jp.s")

void func_80897E98_jp(Submenu* submenu, MenuInfo* menu) {
    submenu->unk_2C->moveEnd(submenu, (struct_mSM_return_func_arg1*)menu);
}

extern void (*D_80898760_jp[])(Submenu*, MenuInfo*);

void func_80897EC8_jp(Submenu* submenu) {
    MenuInfo* menu = &submenu->unk_2C->unk_10088[SUBMENU_PROGRAM_7];
    menu->unk_0C(submenu);
    D_80898760_jp[menu->procStatus](submenu, menu);
}

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/submenu/ovl__0079B120/ovl__0079B120/func_80897F28_jp.s")

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/submenu/ovl__0079B120/ovl__0079B120/func_8089808C_jp.s")

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/submenu/ovl__0079B120/ovl__0079B120/func_80898128_jp.s")

extern void func_80897F28_jp(Submenu*, GraphicsContext*, MenuInfo*, f32, f32);
extern void func_80898128_jp(Submenu*, Game_Play*, f32, f32);

void func_8089844C_jp(Submenu* submenu, Game_Play* game, MenuInfo* menu) {
    GraphicsContext* gfx = game->state.gfxCtx;
    f32 x = menu->unk_18;
    f32 y = menu->unk_1C;
    func_80897F28_jp(submenu, gfx, menu, x, y);
    submenu->unk_2C->setCharMatrix(gfx);
    func_80898128_jp(submenu, game, x, y);
}

extern void func_8089844C_jp(Submenu*, Game_Play*, MenuInfo*);

void func_808984CC_jp(Submenu* submenu, Game_Play* game) {
    MenuInfo* menu = &submenu->unk_2C->unk_10088[SUBMENU_PROGRAM_7];
    menu->unk_10(submenu, game);
    func_8089844C_jp(submenu, game, menu);
}

void func_80897EC8_jp(Submenu*);
void func_808984CC_jp(Submenu*, Game_Play*);

void func_80898520_jp(Submenu* submenu) {
    struct_8085E9B0_unk_10670* control = &submenu->unk_2C->unk_10670;
    control->unk_00 = func_80897EC8_jp;
    control->unk_04 = func_808984CC_jp;
}

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/submenu/ovl__0079B120/ovl__0079B120/func_80898550_jp.s")

extern struct_func_8085D43C_jp_arg2 D_80898798_jp;
extern u8 B_808987B0_jp[];
void func_80898550_jp(Submenu*);

void func_80898688_jp(Submenu* submenu) {
    struct_8085E9B0* overlay = submenu->unk_2C;
    if (overlay->unk_10700 == NULL) {
        submenu->unk_2C->unk_106CC(submenu, &overlay->unk_10088[SUBMENU_PROGRAM_7].resources, &D_80898798_jp);
        overlay->unk_10700 = B_808987B0_jp;
    }
    func_80898550_jp(submenu);
    func_80898520_jp(submenu);
}

void func_80898710_jp(Submenu* submenu) {
    submenu->unk_2C->unk_10700 = NULL;
}
