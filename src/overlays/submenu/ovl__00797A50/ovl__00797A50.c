#include "global.h"
#include "m_submenu.h"
#include "overlays/submenu/submenu_ovl/m_submenu_ovl.h"
#include "overlays/gamestates/ovl_play/m_play.h"
#include "m_lib.h"
#include "6B3DC0.h"
#include "gfx.h"
#include "audio.h"
typedef struct_8085E9B0_unk_10088 MenuInfo;
typedef struct NativeNoticeOverlay {
    u8 mode;
    u8 stickArea;
    u8 pageCenter;
    u8 pageCount;
    u8 nowPage;
    u8 displayPage;
    u8 moveTime;
    u8 unk_07[0x69];
    f32 controlPosition;
} NativeNoticeOverlay;



#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/submenu/ovl__00797A50/ovl__00797A50/func_80894250_jp.s")

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/submenu/ovl__00797A50/ovl__00797A50/func_8089429C_jp.s")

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

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/submenu/ovl__00797A50/ovl__00797A50/func_80894D28_jp.s")

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/submenu/ovl__00797A50/ovl__00797A50/func_80894E40_jp.s")

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/submenu/ovl__00797A50/ovl__00797A50/func_80894E78_jp.s")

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

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/submenu/ovl__00797A50/ovl__00797A50/func_80895038_jp.s")

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/submenu/ovl__00797A50/ovl__00797A50/func_808950DC_jp.s")

extern u8 D_80895C08_jp[];

/* GameCube mNT_set_num_strings_dl; original native behavior retained. */
void func_80895298_jp(Game* game, u32 pageNo, f32 x, f32 y) {
    mFont_UnintToString((char*)D_80895C08_jp, pageNo, 2, 0, 0);

    func_80090E98_jp(game, D_80895C08_jp, 5, x, y,
                     0, 0, 255, 255, 0, 0,
                     0.75f, 0.75f, 0);
}

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/submenu/ovl__00797A50/ovl__00797A50/func_80895328_jp.s")

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/submenu/ovl__00797A50/ovl__00797A50/func_8089542C_jp.s")

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/submenu/ovl__00797A50/ovl__00797A50/func_8089562C_jp.s")

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/submenu/ovl__00797A50/ovl__00797A50/func_808958A0_jp.s")

extern void func_808958A0_jp(Submenu*, Game_Play*, MenuInfo*, GraphicsContext*);
/* GameCube mNT_notice_ovl_draw; original native behavior retained. */
void func_80895998_jp(Submenu* submenu, Game_Play* game_play) {
    GraphicsContext* gfxCtx = game_play->state.gfxCtx;
    MenuInfo* menu = &submenu->unk_2C->unk_10088[SUBMENU_PROGRAM_6];
    menu->unk_10(submenu, game_play);
    SegmentBaseAddress[0xC] = (uintptr_t)menu->resources - K0BASE;
    OPEN_POLY_OPA_DISP(gfxCtx);
    gSPSegment(__polyOpa++, 0xC, menu->resources);
    CLOSE_POLY_OPA_DISP(gfxCtx);
    func_808958A0_jp(submenu, game_play, menu, gfxCtx);
}

void func_80895998_jp(Submenu*, Game_Play*);
/* GameCube mNT_notice_ovl_set_proc; original native behavior retained. */
void func_80895A30_jp(Submenu* submenu) {
    struct_8085E9B0_unk_10670* control = &submenu->unk_2C->unk_10670;
    control->unk_00 = func_80894F64_jp;
    control->unk_04 = func_80895998_jp;
}

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/submenu/ovl__00797A50/ovl__00797A50/func_80895A60_jp.s")

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/submenu/ovl__00797A50/ovl__00797A50/func_80895B04_jp.s")

/* GameCube mNT_notice_ovl_destruct; original native behavior retained. */
void func_80895B9C_jp(Submenu* submenu) {
    submenu->unk_2C->noticeOverlay = NULL;
}
