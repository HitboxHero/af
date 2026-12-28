#include "gfx.h"
#include "sys_matrix.h"
#include "6B3DC0.h"
#include "global.h"
#include "m_submenu.h"
#include "overlays/submenu/submenu_ovl/m_submenu_ovl.h"
#include "overlays/gamestates/ovl_play/m_play.h"
#include "overlays/submenu/hand_ovl/m_hand_ovl.h"
#include "m_bgm.h"

typedef struct_8085E9B0_unk_10088 MenuInfo;
typedef struct EditEndCheckWindow {
    /* 0x00 */ s32 answerCount;
    /* 0x04 */ Gfx* windowModel;
    /* 0x08 */ Gfx* characterModel;
    /* 0x0C */ f32 characterX;
    /* 0x10 */ f32 characterY;
    /* 0x14 */ f32 answerX;
    /* 0x18 */ f32 answerY;
    /* 0x1C */ f32 questionX;
    /* 0x20 */ f32 questionY;
} EditEndCheckWindow; /* 0x24 */

typedef struct EditEndCheckOverlay {
    /* 0x00 */ u8 movingIn;
    /* 0x01 */ u8 selectedAnswer;
    /* 0x02 */ u8 questionAlphaStep;
    /* 0x03 */ u8 questionAlpha;
    /* 0x04 */ f32 scale;
} EditEndCheckOverlay; /* 0x08 */
extern EditEndCheckWindow D_80896950_jp[4];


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

/* GameCube mEE_set_dl, native resource ABI. */


extern void func_8089610C_jp(
    Submenu*, GraphicsContext*, MenuInfo*, f32, f32);

extern void func_80896264_jp(
    Submenu*, GraphicsContext*, MenuInfo*, f32, f32,
    EditEndCheckWindow*);

extern void func_8089652C_jp(
    Submenu*, GraphicsContext*, Game*, f32, f32,
    EditEndCheckWindow*);
void func_808966A0_jp(
    Submenu* submenu, Game_Play* play, MenuInfo* menu) {
    EditEndCheckWindow* data = &D_80896950_jp[menu->unk_38];
    GraphicsContext* graph = play->state.gfxCtx;
    f32 x;
    f32 y;

    x = data->questionX + menu->unk_18;
    y = data->questionY + menu->unk_1C;

    func_8089610C_jp(submenu, graph, menu, x, y);
    func_8089646C_jp(submenu, graph, &play->state, x, y);

    if (((EditEndCheckOverlay*)
             submenu->unk_2C->unk_106F8)->movingIn == TRUE) {
        x = data->answerX + menu->unk_18;
        y = data->answerY + menu->unk_1C;

        func_80896264_jp(submenu, graph, menu, x, y, data);
        func_8089652C_jp(
            submenu, graph, &play->state, x, y, data);
    }
}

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

/* GameCube mEE_editEndChk_ovl_init. */
void func_80896860_jp(Submenu* submenu) {
    MenuInfo* menu = &submenu->unk_2C->unk_10088[SUBMENU_PROGRAM_15];
    submenu->unk_2C->animationFlag = FALSE;
    menu->procStatus = 0;
    menu->transition = 7;
    menu->nextProc = 1;
}

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/submenu/ovl__00799580/ovl__00799580/func_80896898_jp.s")

void func_80896938_jp(Submenu* submenu) {
    submenu->unk_2C->unk_106F8 = NULL;
}
