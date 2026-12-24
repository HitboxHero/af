#include "global.h"
#include "m_board_ovl.h"
#include "m_submenu.h"
#include "m_controller.h"
#include "m_lib.h"
#include "audio.h"
#include "libc/math.h"
#include "libc/stddef.h"
#include "overlays/submenu/submenu_ovl/m_submenu_ovl.h"
#include "overlays/submenu/ovl__0078CB80/ovl__0078CB80.h"
#include "overlays/gamestates/ovl_play/m_play.h"

typedef struct_8085E9B0_unk_10088 BoardMenuInfo;
typedef struct BoardScrollView {
    u8 page;
    u8 centerLine;
    u8 unknown02[0xB6];
    void* paperResource;
} BoardScrollView;
#ifndef CC_CHECK
typedef char board_menu_offset[(offsetof(struct_8085E9B0, unk_10088[SUBMENU_PROGRAM_BOARD]) == 0x103E8) ? 1 : -1];
typedef char board_editor_offset[(offsetof(struct_8085E9B0, editor) == 0x106E0) ? 1 : -1];
typedef char board_pointer_offset[(offsetof(struct_8085E9B0, board) == 0x106E4) ? 1 : -1];
typedef char board_resource_offset[(offsetof(BoardScrollView, paperResource) == 0xB8) ? 1 : -1];
#endif
extern void (*D_8088ABA4_jp[])(Submenu*, BoardMenuInfo*);
void func_80888E90_jp(Submenu*, BoardMenuInfo*);
void func_80889514_jp(Submenu*);
void func_8088A230_jp(Submenu*, Game_Play*);
void func_8088A15C_jp(Submenu*, Game_Play*, BoardMenuInfo*);


/* GameCube mBD_roll_control */
void func_80888E90_jp(Submenu* submenu, BoardMenuInfo* menuInfo) {
    Editor* editor = submenu->unk_2C->editor;
    BoardScrollView* board = ((BoardScrollView*)submenu->unk_2C->board);
    f32 targetY;
    f32 absDistance;
    s32 lineDistance;
    s32 line;
    f32 distance;

    if (editor == NULL) {
        return;
    }

    if (board->page == 1) {
        line = editor->line + 2;
    } else {
        line = (board->page == 0) ? 0 : 9;
    }

    lineDistance = line - board->centerLine;
    if (lineDistance < -2) {
        board->centerLine = line + 2;
        menuInfo->unk_24 = 1.0f;
    } else if (lineDistance > 2) {
        board->centerLine = line - 2;
        menuInfo->unk_24 = 1.0f;
    }

    targetY = (f32) ((board->centerLine * 0x10) - 0x20);

    distance = targetY - menuInfo->unk_1C;
    absDistance = fabsf(distance);
    if (absDistance > 0.1f) {
        if (absDistance > 9.0f) {
            menuInfo->unk_24 *= 2.0f;
            if (menuInfo->unk_24 > 4.0f) {
                menuInfo->unk_24 = 4.0f;
            }
        } else if (absDistance < 7.0f) {
            menuInfo->unk_24 *= 0.5f;
            if (menuInfo->unk_24 < 1.0f) {
                menuInfo->unk_24 = 1.0f;
            }
        }
        chase_f(&menuInfo->unk_1C, targetY, menuInfo->unk_24);
    } else {
        menuInfo->unk_1C = targetY;
    }
}

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/submenu/board_ovl/m_board_ovl/func_80889028_jp.s")

/* GameCube mBD_move_Move */
void func_8088910C_jp(Submenu* submenu, BoardMenuInfo* menuInfo) {
    submenu->unk_2C->moveMove(submenu, (struct_mSM_move_Move_arg1*)menuInfo);
}

/* GameCube mBD_move_Wait */
void func_8088913C_jp(Submenu* submenu, BoardMenuInfo* menuInfo) {
    if (getTrigger() & (A_BUTTON | B_BUTTON | START_BUTTON)) {
        submenu->unk_2C->moveChgBase((struct_mSM_move_chg_base_arg0*)menuInfo, 4);
        sAdo_SysTrgStart(0x5F);
    }
}

/* GameCube mBD_end_board */
void func_80889198_jp(Submenu* submenu, BoardMenuInfo* menuInfo) {
    BoardMenuInfo* addressMenu = &submenu->unk_2C->unk_10088[SUBMENU_PROGRAM_13];
    struct_8085E9B0* overlay = submenu->unk_2C;

    overlay->moveChgBase((struct_mSM_move_chg_base_arg0*)menuInfo, 4U);
    submenu->unk_2C->returnFunc(submenu, (struct_mSM_return_func_arg1*)addressMenu);
}

/* GameCube mBD_move_Play */
void func_8088920C_jp(Submenu* submenu, BoardMenuInfo* menuInfo) {
    BoardMenuInfo* editorMenu = &submenu->unk_2C->unk_10088[SUBMENU_PROGRAM_10];

    if (editorMenu->nextProc == 4) {
        menuInfo->procStatus = 3;
        ((BoardScrollView*)submenu->unk_2C->board)->centerLine = 2;
        mSM_open_submenu(submenu, SUBMENU_PROGRAM_15, 0, 0);
    } else {
        func_80888E90_jp(submenu, menuInfo);
    }
}

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/submenu/board_ovl/m_board_ovl/func_80889288_jp.s")

/* GameCube mBD_move_End */
void func_808894E4_jp(Submenu* submenu, BoardMenuInfo* menuInfo) {
    submenu->unk_2C->moveEnd(submenu, (struct_mSM_return_func_arg1*)menuInfo);
}

/* GameCube mBD_board_ovl_move */
void func_80889514_jp(Submenu* submenu) {
    BoardMenuInfo* menuInfo = &submenu->unk_2C->unk_10088[SUBMENU_PROGRAM_BOARD];

    menuInfo->unk_0C(submenu);

    D_8088ABA4_jp[menuInfo->procStatus](submenu, menuInfo);
}

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/submenu/board_ovl/m_board_ovl/func_80889574_jp.s")

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/submenu/board_ovl/m_board_ovl/func_8088973C_jp.s")

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/submenu/board_ovl/m_board_ovl/func_80889878_jp.s")

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/submenu/board_ovl/m_board_ovl/func_808899E4_jp.s")

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/submenu/board_ovl/m_board_ovl/func_80889A9C_jp.s")

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/submenu/board_ovl/m_board_ovl/func_80889CD8_jp.s")

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/submenu/board_ovl/m_board_ovl/func_80889FB0_jp.s")

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/submenu/board_ovl/m_board_ovl/func_8088A15C_jp.s")

/* GameCube mBD_board_ovl_draw */
void func_8088A230_jp(Submenu* submenu, struct Game_Play* game_play) {
    BoardMenuInfo* menuInfo = &submenu->unk_2C->unk_10088[SUBMENU_PROGRAM_BOARD];

    menuInfo->unk_10(submenu, game_play);
    if (((BoardScrollView*)submenu->unk_2C->board)->paperResource != NULL) {
        func_8088A15C_jp(submenu, game_play, menuInfo);
    }
}

/* GameCube mBD_board_ovl_set_proc */
void mBD_board_ovl_set_proc(Submenu* submenu) {
    struct_8085E9B0_unk_10670* proc = &submenu->unk_2C->unk_10670;

    proc->unk_00 = func_80889514_jp;
    proc->unk_04 = func_8088A230_jp;
}

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/submenu/board_ovl/m_board_ovl/func_8088A2D0_jp.s")

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/submenu/board_ovl/m_board_ovl/func_8088A604_jp.s")

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/submenu/board_ovl/m_board_ovl/mBD_board_ovl_construct.s")

void mBD_board_ovl_destruct(Submenu* submenu) {
    submenu->unk_2C->board = NULL;
}
