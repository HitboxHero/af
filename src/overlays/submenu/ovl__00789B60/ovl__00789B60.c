#include "global.h"
#include "m_common_data.h"
#include "m_mail.h"
#include "overlays/submenu/tag_ovl/m_tag_ovl.h"
#include "m_submenu.h"
#include "overlays/submenu/submenu_ovl/m_submenu_ovl.h"
#include "overlays/gamestates/ovl_play/m_play.h"
#include "m_lib.h"
#include "6B3DC0.h"
#include "gfx.h"
#include "audio.h"
#include "overlays/submenu/hand_ovl/m_hand_ovl.h"

typedef struct_8085E9B0_unk_10088 MenuInfo;



/* GameCube mMB_get_last_mail_idx; original native behavior retained. */
s32 func_80881EC0_jp(void) {
    Mail_c* mail = &common_data.nowHome->mailbox[HOME_MAILBOX_SIZE];
    s32 i = 10;

    do {
        i--;
        mail--;
        if (mMl_check_not_used_mail(mail) == FALSE) {
            break;
        }
    } while (i != 0);
    return i;
}

/* GameCube mMB_move_Move; original native behavior retained. */
void func_80881F18_jp(Submenu* submenu, MenuInfo* menu) {
    submenu->unk_2C->moveMove(submenu, (struct_mSM_move_Move_arg1*)menu);
}

/* GameCube mMB_move_Play; original native behavior retained. */
void func_80881F48_jp(Submenu* submenu, MenuInfo* menu) {
    if (*(s32*)menu->unk_2C == 0) {
        s32 index = func_80881EC0_jp();
        submenu->unk_2C->tag->changeTag(submenu, 5, 0, 0.0f, 0.0f, index);
        *(s32*)menu->unk_2C = 1;
    }
    submenu->unk_2C->unk_10670.tagMove(submenu, menu);
}

/* GameCube mMB_move_Wait, native board and receipt transitions. */
void func_80881FE0_jp(Submenu* submenu, MenuInfo* menu) {
    MenuInfo* next = &submenu->unk_2C->unk_10088[menu->unk_14];
    NativeMailboxTagState* mailbox = submenu->unk_2C->mailbox;
    if (next->procStatus == 0 && next->nextProc == 4) {
        if (next->unk_00 == SUBMENU_PROGRAM_BOARD) {
            submenu->unk_2C->moveChgBase((struct_mSM_move_chg_base_arg0*)menu, 3);
        } else if (next->unk_3C == 0) {
            menu->procStatus = 1;
            menu->nextProc = 1;
            mailbox->openFlag = FALSE;
        } else {
            submenu->unk_2C->moveChgBase((struct_mSM_move_chg_base_arg0*)menu, 2);
            sAdo_SysTrgStart(5);
        }
    }
}

extern void func_800B21A0_jp(void);
/* GameCube mMB_move_End; original native behavior retained. */
void func_808820AC_jp(Submenu* submenu, MenuInfo* menu) {
    func_800B21A0_jp();
    submenu->unk_2C->moveEnd(submenu, (struct_mSM_return_func_arg1*)menu);
}

/* GameCube mMB_mailbox_ovl_move. */
void func_808820F4_jp(Submenu* submenu) {
    extern void (*D_80882830_jp[])(Submenu*, MenuInfo*);
    struct_8085E9B0* ovl = submenu->unk_2C;
    MenuInfo* menu;
    menu = &ovl->unk_10088[SUBMENU_PROGRAM_11];
    menu->unk_0C(submenu);
    D_80882830_jp[menu->procStatus](submenu, menu);
    switch (menu->procStatus) {
        case 1:
            ovl->animationFlag = TRUE;
            break;
        case 0:
            ovl->animationFlag = FALSE;
            break;
    }
}

/* Native mailbox backdrop, scrolling texture and optional indicator. */
void func_80882198_jp(Submenu* submenu, GraphicsContext* gfx, MenuInfo* menu, f32 x, f32 y) {
    extern Gfx D_C000DF0[], D_C000E88[], D_C004CB0[];
    s32 s;
    s32 t;
    Matrix_scale(16.0f, 16.0f, 1.0f, MTXMODE_NEW);
    Matrix_translate(x, y, 140.0f, MTXMODE_APPLY);
    {
        OPEN_POLY_OPA_DISP(gfx);
        gSPSegment(__polyOpa++, 0xC, menu->resources);
        gSPDisplayList(__polyOpa++, D_C000DF0);
        gSPMatrix(__polyOpa++, _Matrix_to_Mtx_new(gfx), G_MTX_NOPUSH | G_MTX_LOAD | G_MTX_MODELVIEW);
        gDPTileSync(__polyOpa++);
        s = (s32)(-submenu->unk_2C->unk_10670.unk_28 * 2.0f) & 0x7F;
        t = (s32)(-submenu->unk_2C->unk_10670.unk_2C * 2.0f) & 0x7F;
        gDPSetTileSize(__polyOpa++, G_TX_RENDERTILE, s, t, s + 124, t + 124);
        gSPDisplayList(__polyOpa++, D_C000E88);
        if (submenu->unk_2C->mailbox->displayFlag) {
            Matrix_translate(20.0f, 10.0f, 0.0f, MTXMODE_APPLY);
            gSPMatrix(__polyOpa++, _Matrix_to_Mtx_new(gfx), G_MTX_NOPUSH | G_MTX_LOAD | G_MTX_MODELVIEW);
            gSPDisplayList(__polyOpa++, D_C004CB0);
        }
        CLOSE_POLY_OPA_DISP(gfx);
    }
}

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/submenu/ovl__00789B60/ovl__00789B60/func_80882398_jp.s")

void func_80882198_jp(Submenu*, GraphicsContext*, MenuInfo*,
                      f32, f32);
void func_80882398_jp(Submenu*, GraphicsContext*, f32, f32);

/* GameCube mMB_set_dl; original native behavior retained. */
void func_808825BC_jp(GraphicsContext* gfxCtx, MenuInfo* menu,
                      Submenu* submenu, Game_Play* game_play) {
    f32 x = menu->unk_18;
    f32 y = menu->unk_1C;

    func_80882198_jp(submenu, gfxCtx, menu, x, y);
    func_80882398_jp(submenu, gfxCtx, x, y);
    submenu->unk_2C->unk_10670.unk_14(
        submenu, game_play, SUBMENU_PROGRAM_11);
}

/* GameCube mMB_mailbox_ovl_draw; original native behavior retained. */
void func_8088264C_jp(Submenu* submenu, Game_Play* game_play) {
    GraphicsContext* gfxCtx = game_play->state.gfxCtx;
    MenuInfo* menu = &submenu->unk_2C->unk_10088[SUBMENU_PROGRAM_11];

    menu->unk_10(submenu, game_play);
    func_808825BC_jp(gfxCtx, menu, submenu, game_play);
}

extern void func_808820F4_jp(Submenu*);
/* GameCube mMB_mailbox_ovl_set_proc. */
void func_808826B8_jp(Submenu* submenu) {
    struct_8085E9B0* overlay = submenu->unk_2C;
    overlay->unk_10670.unk_00 = func_808820F4_jp;
    overlay->unk_10670.unk_04 = func_8088264C_jp;
    if (overlay->hand != NULL && overlay->unk_10088[SUBMENU_PROGRAM_11].nextProc != 4) {
        submenu->unk_2C->hand->setHand(submenu);
    }
}

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/submenu/ovl__00789B60/ovl__00789B60/func_80882738_jp.s")

extern struct_func_8085D43C_jp_arg2 D_80882844_jp;
void func_80882738_jp(Submenu*);

typedef struct {
    NativeMailboxTagState tag;
    u8 unk_03[5];
    s32 (*getLastMailIndex)(void);
} MailboxOverlayView;

/* Native mailbox prefix: callback at +0x08, remaining BSS words unresolved. */

extern MailboxOverlayView B_80882850_jp;

void func_80882778_jp(Submenu* submenu) {
    struct_8085E9B0* overlay = submenu->unk_2C;

    if (overlay->mailbox == NULL) {
        submenu->unk_2C->unk_106CC(
            submenu, &overlay->unk_10088[SUBMENU_PROGRAM_11].resources,
            &D_80882844_jp);
        overlay->mailbox = &B_80882850_jp.tag;
        ((MailboxOverlayView*)submenu->unk_2C->mailbox)->getLastMailIndex =
            func_80881EC0_jp;
    }
    func_80882738_jp(submenu);
    func_808826B8_jp(submenu);
}

/* GameCube mMB_mailbox_ovl_destruct; original native behavior retained. */
void func_80882818_jp(Submenu* submenu) {
    submenu->unk_2C->mailbox = NULL;
}
