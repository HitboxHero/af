#include "global.h"
#include "m_submenu.h"
#include "overlays/submenu/submenu_ovl/m_submenu_ovl.h"
#include "overlays/gamestates/ovl_play/m_play.h"
#include "overlays/submenu/hand_ovl/m_hand_ovl.h"
#include "m_bgm.h"
#include "overlays/submenu/tag_ovl/m_tag_ovl.h"
#include "overlays/submenu/haniwaPortrait_ovl/m_haniwaPortrait_ovl.h"

typedef struct_8085E9B0_unk_10088 MenuInfo;


void func_8088CBD0_jp(Submenu* submenu, TagInfo* tag, s32 type) {
    NativeHaniwaTagState* state = submenu->unk_2C->unk_106F0;
    state->messageType = type;
    state->table = tag->table;
    state->col = tag->col;
    state->timer = 120;
}

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/submenu/ovl__00794380/ovl__00794380/func_8088CC04_jp.s")

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/submenu/ovl__00794380/ovl__00794380/func_8088CCF4_jp.s")

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/submenu/ovl__00794380/ovl__00794380/func_8088CDA4_jp.s")

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/submenu/ovl__00794380/ovl__00794380/func_8088CE48_jp.s")

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/submenu/ovl__00794380/ovl__00794380/func_8088CFB0_jp.s")

void func_8088D0DC_jp(Submenu* submenu, MenuInfo* menu) {
    submenu->unk_2C->moveMove(submenu, (struct_mSM_move_Move_arg1*)menu);
}

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/submenu/ovl__00794380/ovl__00794380/func_8088D10C_jp.s")

void func_8088D19C_jp(Submenu* submenu, MenuInfo* menu) {
    submenu->unk_2C->moveEnd(submenu, (struct_mSM_return_func_arg1*)menu);
}

extern void (*D_8088DAC4_jp[])(Submenu*, MenuInfo*);
extern void func_8088CFB0_jp(Submenu*, MenuInfo*);

void func_8088D1CC_jp(Submenu* submenu) {
    MenuInfo* menu = &submenu->unk_2C->unk_10088[SUBMENU_PROGRAM_14];
    menu->unk_0C(submenu);
    D_8088DAC4_jp[menu->procStatus](submenu, menu);
    func_8088CFB0_jp(submenu, menu);
    switch (menu->procStatus) {
        case 1:
            submenu->unk_2C->haniwaPortrait->move(submenu);
            submenu->unk_2C->animationFlag = TRUE;
            break;
        case 0:
            submenu->unk_2C->animationFlag = FALSE;
            break;
    }
}

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/submenu/ovl__00794380/ovl__00794380/func_8088D2A0_jp.s")

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/submenu/ovl__00794380/ovl__00794380/func_8088D418_jp.s")

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/submenu/ovl__00794380/ovl__00794380/func_8088D5D0_jp.s")

extern void func_8088D2A0_jp(Submenu*, GraphicsContext*, MenuInfo*, f32, f32);
extern void func_8088D418_jp(Submenu*, GraphicsContext*, MenuInfo*, f32, f32);
extern void func_8088D5D0_jp(Submenu*, Game_Play*, MenuInfo*);

void func_8088D6C4_jp(MenuInfo* menu, Submenu* submenu, Game_Play* game) {
    GraphicsContext* gfx = game->state.gfxCtx;
    f32 x = menu->unk_18;
    f32 y = menu->unk_1C;
    func_8088D2A0_jp(submenu, gfx, menu, x, y);
    func_8088D418_jp(submenu, gfx, menu, x, y);
    submenu->unk_2C->haniwaPortrait->draw(submenu, menu, gfx, game, x + 39.0f, 19.0f - y);
    func_8088D5D0_jp(submenu, game, menu);
    submenu->unk_2C->unk_10670.unk_14(submenu, game, SUBMENU_PROGRAM_14);
}

extern void func_8088D6C4_jp(MenuInfo*, Submenu*, Game_Play*);

void func_8088D7C8_jp(Submenu* submenu, Game_Play* game) {
    MenuInfo* menu = &submenu->unk_2C->unk_10088[SUBMENU_PROGRAM_14];
    menu->unk_10(submenu, game);
    func_8088D6C4_jp(menu, submenu, game);
}

void func_8088D1CC_jp(Submenu*);
void func_8088D7C8_jp(Submenu*, Game_Play*);

void func_8088D81C_jp(Submenu* submenu) {
    struct_8085E9B0_unk_10670* control = &submenu->unk_2C->unk_10670;
    control->unk_00 = func_8088D1CC_jp;
    control->unk_04 = func_8088D7C8_jp;
    if (submenu->unk_2C->hand != NULL) {
        submenu->unk_2C->hand->setHand(submenu);
    }
}

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/submenu/ovl__00794380/ovl__00794380/func_8088D880_jp.s")

extern struct_func_8085D43C_jp_arg2 D_8088DAD8_jp;
extern NativeHaniwaTagState B_8088DAE0_jp;
extern void func_8088D880_jp(Submenu*);

void func_8088D924_jp(Submenu* submenu) {
    struct_8085E9B0* overlay = submenu->unk_2C;
    if (overlay->unk_106F0 == NULL) {
        submenu->unk_2C->unk_106CC(submenu, &overlay->unk_10088[SUBMENU_PROGRAM_14].resources, &D_8088DAD8_jp);
        overlay->unk_106F0 = &B_8088DAE0_jp;
        submenu->unk_2C->unk_106F0->messageProc = func_8088CBD0_jp;
        B_8088DAE0_jp.unk_00 = -1;
        B_8088DAE0_jp.table = 0;
        B_8088DAE0_jp.col = 0;
    }
    func_8088D880_jp(submenu);
    func_8088D81C_jp(submenu);
}

void func_8088D9D4_jp(Submenu* submenu) {
    submenu->unk_2C->unk_106F0 = NULL;
}
