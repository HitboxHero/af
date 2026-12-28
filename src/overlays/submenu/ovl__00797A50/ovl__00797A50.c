#include "global.h"
#include "6C97F0.h"
#include "m_submenu.h"
#include "overlays/submenu/submenu_ovl/m_submenu_ovl.h"
#include "overlays/gamestates/ovl_play/m_play.h"
#include "m_lib.h"
#include "6B3DC0.h"
#include "gfx.h"
#include "audio.h"
#include "m_quest.h"
#include "m_event.h"
#include "m_bgm.h"
#include "sys_matrix.h"

typedef struct_8085E9B0_unk_10088 MenuInfo;
typedef struct NativeNoticeOverlay {
    u8 mode;
    u8 stickArea;
    u8 pageCenter;
    u8 pageCount;
    u8 nowPage;
    u8 displayPage;
    u8 moveTime;
    u8 unk_07;
    mNtc_board_post_c post;
    f32 controlPosition;
} NativeNoticeOverlay;



#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/submenu/ovl__00797A50/ovl__00797A50/func_80894250_jp.s")

/* GameCube mNT_finish_notice_first_job. */
void func_8089429C_jp(void) {
    if (mEv_CheckFirstJob() == TRUE) {
        QuestErrand* errand = mQst_GetFirstJobData();
        if (errand != NULL && errand->base.questType == 1) {
            if (errand->base.questKind == 9 && errand->base.progress != 0) {
                errand->base.progress = 0;
            }
        }
    }
}

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/submenu/ovl__00797A50/ovl__00797A50/func_80894318_jp.s")

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/submenu/ovl__00797A50/ovl__00797A50/func_8089447C_jp.s")

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/submenu/ovl__00797A50/ovl__00797A50/func_80894560_jp.s")

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/submenu/ovl__00797A50/ovl__00797A50/func_80894814_jp.s")

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/submenu/ovl__00797A50/ovl__00797A50/func_80894A34_jp.s")

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/submenu/ovl__00797A50/ovl__00797A50/func_80894B30_jp.s")



/* GameCube mNT_move_Move; original native behavior retained. */
void func_80894C24_jp(Submenu* submenu, MenuInfo* menu) {
    submenu->unk_2C->moveMove(submenu, (struct_mSM_move_Move_arg1*)menu);
    submenu->unk_2C->noticeOverlay->controlPosition = -menu->unk_1C;
}

extern void (*D_80895BC0_jp[])(Submenu*, MenuInfo*, NativeNoticeOverlay*);

/* GameCube mNT_move_Play; original native behavior retained. */
void func_80894C80_jp(Submenu* submenu, MenuInfo* menu) {
    NativeNoticeOverlay* notice = submenu->unk_2C->noticeOverlay;
    D_80895BC0_jp[notice->mode](submenu, menu, notice);
}

void func_80894318_jp(Submenu*, MenuInfo*);

/* GameCube mNT_move_Wait; original native behavior retained. */
void func_80894CC4_jp(Submenu* submenu, MenuInfo* menu) {
    MenuInfo* editorMenu =
        &submenu->unk_2C->unk_10088[SUBMENU_PROGRAM_10];

    if (editorMenu->nextProc == 4) {
        menu->procStatus = 3;
        mSM_open_submenu(submenu, SUBMENU_PROGRAM_15, 1, 0);
    } else {
        func_80894318_jp(submenu, menu);
    }
}

extern void func_8089447C_jp(MenuInfo*);

/* GameCube mNT_move_Obey. */
void func_80894D28_jp(Submenu* submenu, MenuInfo* menu) {
    MenuInfo* checkMenu = &submenu->unk_2C->unk_10088[SUBMENU_PROGRAM_15];
    NativeNoticeOverlay* notice = submenu->unk_2C->noticeOverlay;
    func_8089447C_jp(menu);
    if (checkMenu->procStatus == 0 && checkMenu->nextProc == 4) {
        if (checkMenu->unk_3C == 0) {
            mNtc_notice_write(&notice->post);
            submenu->unk_2C->moveChgBase((struct_mSM_move_chg_base_arg0*)menu, 4);
            func_8089429C_jp();
        } else if (checkMenu->unk_3C == 1) {
            mSM_open_submenu_new(submenu, SUBMENU_PROGRAM_10, 2, 0, (s32)notice->post.message);
            menu->procStatus = 1;
        } else {
            menu->procStatus = 1;
            notice->mode = 3;
            notice->nowPage = notice->pageCount - 1;
            menu->unk_18 = -320.0f;
        }
    }
}

void func_80894E40_jp(Submenu* submenu, MenuInfo* menu) {
    submenu->unk_2C->moveEnd(submenu, (struct_mSM_return_func_arg1*)menu);
    mBGMPsComp_pause(5);
}

/* GameCube mNT_stick_area_check; native notice uses cardinal directions only. */
void func_80894E78_jp(Submenu* submenu) {
    u8* stickArea = &submenu->unk_2C->noticeOverlay->stickArea;
    if (gamePT->controller.adjustedR < 0.2f) {
        *stickArea = 8;
    } else {
        s16 angle = gamePT->controller.moveAngle;
        if (angle < -0x7000) {
            *stickArea = 0;
        } else if (angle < -0x5000) {
            *stickArea = 8;
        } else if (angle < -0x3000) {
            *stickArea = 6;
        } else if (angle < -0x1000) {
            *stickArea = 8;
        } else if (angle < 0x1000) {
            *stickArea = 4;
        } else if (angle < 0x3000) {
            *stickArea = 8;
        } else if (angle < 0x5000) {
            *stickArea = 2;
        } else if (angle < 0x7000) {
            *stickArea = 8;
        } else {
            *stickArea = 0;
        }
    }
}

void func_80894E78_jp(Submenu*);
extern void (*D_80895BD0_jp[])(Submenu*, MenuInfo*);

/* GameCube mNT_notice_ovl_move; original native behavior retained. */
void func_80894F64_jp(Submenu* submenu) {
    MenuInfo* menu = &submenu->unk_2C->unk_10088[SUBMENU_PROGRAM_6];

    func_80894E78_jp(submenu);
    menu->unk_0C(submenu);
    D_80895BD0_jp[menu->procStatus](submenu, menu);
}

extern u8* D_80895BE4_jp[9];

/* GameCube mNT_notice_draw_init; original native behavior retained. */
void func_80894FD0_jp(MenuInfo* menu) {
    u8** texture;
    s32 i;

    SegmentBaseAddress[0xC] = (uintptr_t)menu->resources - K0BASE;

    texture = D_80895BE4_jp;
    for (i = 0; i < 9; i++, texture++) {
        *texture = Lib_SegmentedToVirtual(*texture);
    }
}

extern Gfx D_C009FC0[];
/* GameCube mNT_set_frame_dl. */
void func_80895038_jp(GraphicsContext* gfx, f32 x, f32 y) {
    Matrix_scale(16.0f, 16.0f, 1.0f, MTXMODE_NEW);
    Matrix_translate(x, y, 140.0f, MTXMODE_APPLY);
    OPEN_POLY_OPA_DISP(gfx);
    gSPMatrix(__polyOpa++, _Matrix_to_Mtx_new(gfx), G_MTX_NOPUSH | G_MTX_LOAD | G_MTX_MODELVIEW);
    gSPDisplayList(__polyOpa++, D_C009FC0);
    CLOSE_POLY_OPA_DISP(gfx);
}

extern Gfx D_C0007D0[];
extern Gfx D_C000458[];
extern Gfx D_C0004C0[];
extern Gfx D_C0004D0[];
extern Gfx D_C000740[];
/* GameCube mNT_set_key_dl; original notice uses native segmented textures. */
void func_808950DC_jp(NativeNoticeOverlay* notice, GraphicsContext* gfx, f32 y) {
    Matrix_scale(16.0f, 16.0f, 1.0f, MTXMODE_NEW);
    Matrix_translate(0.0f, y, 140.0f, MTXMODE_APPLY);
    OPEN_POLY_OPA_DISP(gfx);
    gSPMatrix(__polyOpa++, _Matrix_to_Mtx_new(gfx), G_MTX_NOPUSH | G_MTX_LOAD | G_MTX_MODELVIEW);
    gSPDisplayList(__polyOpa++, D_C0007D0);
    if (notice->mode == 0) {
        gSPDisplayList(__polyOpa++, D_C000458);
        if (notice->nowPage < notice->pageCount - 1) {
            gSPDisplayList(__polyOpa++, D_C0004C0);
        }
        if (notice->nowPage > 0) {
            gSPDisplayList(__polyOpa++, D_C0004D0);
        }
    }
    if (notice->stickArea >= 3 && notice->stickArea < 6) {
        Matrix_RotateY(-0x8000, MTXMODE_APPLY);
        gSPMatrix(__polyOpa++, _Matrix_to_Mtx_new(gfx), G_MTX_NOPUSH | G_MTX_LOAD | G_MTX_MODELVIEW);
    }
    gSPSegment(__polyOpa++, 8, D_80895BE4_jp[notice->stickArea]);
    gSPDisplayList(__polyOpa++, D_C000740);
    CLOSE_POLY_OPA_DISP(gfx);
}

extern u8 D_80895C08_jp[];

/* GameCube mNT_set_num_strings_dl; original native behavior retained. */
void func_80895298_jp(Game* game, u32 pageNo, f32 x, f32 y) {
    mFont_UnintToString((char*)D_80895C08_jp, pageNo, 2, 0, 0);

    func_80090E98_jp(game, D_80895C08_jp, 5, x, y,
                     0, 0, 255, 255, 0, 0,
                     0.75f, 0.75f, 0);
}

extern u8 D_80895C10_jp[];
extern u8 D_80895C15_jp[];
extern u8 D_80895C18_jp[];
/* GameCube mNT_set_day_strings_dl; original year/month/day order. */
void func_80895328_jp(Game* game, lbRTC_time_c* time, f32 x, f32 y) {
    mFont_UnintToString((char*)D_80895C10_jp, time->year, 4, 0, 1);
    mFont_UnintToString((char*)D_80895C15_jp, time->month, 2, 0, 1);
    mFont_UnintToString((char*)D_80895C18_jp, time->day, 2, 0, 1);
    func_80090E98_jp(game, D_80895C10_jp, 10, x + 126.0f - 17.0f, y,
                    0, 0, 255, 255, 0, 0, 0.75f, 0.75f, 0);
}

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/submenu/ovl__00797A50/ovl__00797A50/func_8089542C_jp.s")

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/submenu/ovl__00797A50/ovl__00797A50/func_8089562C_jp.s")

extern void func_8089562C_jp(Submenu*, MenuInfo*, Game_Play*, GraphicsContext*, f32, f32, s32);
extern void func_808950DC_jp(NativeNoticeOverlay*, GraphicsContext*, f32);
/* GameCube mNT_set_dl. */
void func_808958A0_jp(Submenu* submenu, Game_Play* game, MenuInfo* menu) {
    NativeNoticeOverlay* notice = submenu->unk_2C->noticeOverlay;
    GraphicsContext* gfx = game->state.gfxCtx;
    f32 x = menu->unk_18;
    f32 y = menu->unk_1C;
    func_8089562C_jp(submenu, menu, game, gfx, x, y, notice->nowPage);
    if (notice->displayPage != notice->nowPage) {
        if (notice->nowPage > notice->displayPage) {
            x -= 320.0f;
        } else {
            x += 320.0f;
        }
        func_8089562C_jp(submenu, menu, game, gfx, x, y, notice->displayPage);
    }
    if (menu->procStatus != 2 && menu->procStatus != 3) {
        func_808950DC_jp(notice, gfx, notice->controlPosition);
    }
}

extern void func_808958A0_jp(Submenu*, Game_Play*, MenuInfo*);
/* GameCube mNT_notice_ovl_draw; original native behavior retained. */
void func_80895998_jp(Submenu* submenu, Game_Play* game_play) {
    GraphicsContext* gfxCtx = game_play->state.gfxCtx;
    MenuInfo* menu = &submenu->unk_2C->unk_10088[SUBMENU_PROGRAM_6];
    menu->unk_10(submenu, game_play);
    SegmentBaseAddress[0xC] = (uintptr_t)menu->resources - K0BASE;
    OPEN_POLY_OPA_DISP(gfxCtx);
    gSPSegment(__polyOpa++, 0xC, menu->resources);
    CLOSE_POLY_OPA_DISP(gfxCtx);
    func_808958A0_jp(submenu, game_play, menu);
}

void func_80895998_jp(Submenu*, Game_Play*);
/* GameCube mNT_notice_ovl_set_proc; original native behavior retained. */
void func_80895A30_jp(Submenu* submenu) {
    struct_8085E9B0_unk_10670* control = &submenu->unk_2C->unk_10670;
    control->unk_00 = func_80894F64_jp;
    control->unk_04 = func_80895998_jp;
}

extern void func_80894250_jp(NativeNoticeOverlay*, MenuInfo*);
void func_80895A60_jp(Submenu* submenu) {
    MenuInfo* menu = &submenu->unk_2C->unk_10088[SUBMENU_PROGRAM_6];
    submenu->unk_2C->animationFlag = FALSE;
    submenu->unk_2C->moveChgBase((struct_mSM_move_chg_base_arg0*)menu, 5);
    sAdo_SysTrgStart(0x23);
    func_80894250_jp(submenu->unk_2C->noticeOverlay, menu);
    submenu->unk_2C->noticeOverlay->stickArea = 8;
    mBGMPsComp_pause(3);
}

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/submenu/ovl__00797A50/ovl__00797A50/func_80895B04_jp.s")

/* GameCube mNT_notice_ovl_destruct; original native behavior retained. */
void func_80895B9C_jp(Submenu* submenu) {
    submenu->unk_2C->noticeOverlay = NULL;
}
