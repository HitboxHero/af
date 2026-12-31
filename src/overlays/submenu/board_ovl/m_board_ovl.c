#include "6B3DC0.h"
#include "global.h"
#include "m_mail.h"
#include "code_variables.h"
#include "gfx.h"
#include "sys_matrix.h"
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

#define mBD_set_writing_header func_80889CD8_jp
typedef struct_8085E9B0_unk_10088 BoardMenuInfo;
typedef struct BoardScrollView {
    u8 page;
    u8 centerLine;
    u8 promptState;
    u8 recipientLength;
    u8 first;
    u8 headerLength;
    u8 bodyLength;
    u8 footerLength;
    Mail_c mail;
    Mail_c* destination;
    f32 pointX;
    f32 pointY;
    void* paperResource;
    uintptr_t paperOffset;
} BoardScrollView;
#ifndef CC_CHECK
typedef char board_menu_offset[(offsetof(struct_8085E9B0, unk_10088[SUBMENU_PROGRAM_BOARD]) == 0x103E8) ? 1 : -1];
typedef char board_editor_offset[(offsetof(struct_8085E9B0, editor) == 0x106E0) ? 1 : -1];
typedef char board_pointer_offset[(offsetof(struct_8085E9B0, board) == 0x106E4) ? 1 : -1];
typedef char board_resource_offset[(offsetof(BoardScrollView, paperResource) == 0xB8) ? 1 : -1];
typedef char board_mail_offset[(offsetof(BoardScrollView, mail) == 8) ? 1 : -1];
typedef char board_mail_header_offset[(offsetof(BoardScrollView, mail.content.header) == 0x32) ? 1 : -1];
typedef char board_mail_body_offset[(offsetof(BoardScrollView, mail.content.body) == 0x3C) ? 1 : -1];
typedef char board_mail_footer_offset[(offsetof(BoardScrollView, mail.content.footer) == 0x9C) ? 1 : -1];
typedef char board_size[(sizeof(BoardScrollView) == 0xC0) ? 1 : -1];
#endif
typedef struct BoardTextColor {
    u8 r, g, b, a;
} BoardTextColor;

extern BoardScrollView B_8088AC00_jp;
extern struct_func_8085D43C_jp_arg2 D_8088ABC0_jp;
void func_8088A2D0_jp(Submenu*);
void func_8088A604_jp(Submenu*);

extern Gfx D_C000120[], D_C000158[], D_C0001C0[], D_C000040[];
extern Gfx* D_8088A7A0_jp[];
extern Gfx* D_8088A8A0_jp[];
extern BoardTextColor D_8088AAA4_jp[];
void func_80889574_jp(GraphicsContext*, BoardMenuInfo*, f32, f32, BoardScrollView*);
void func_8088973C_jp(Submenu*, Game_Play*, f32, f32);
void func_80889878_jp(Submenu*, Game_Play*, f32, f32);
void func_808899E4_jp(Submenu*, Game_Play*, f32, f32, BoardTextColor*);
void func_80889A9C_jp(Submenu*, BoardMenuInfo*, Game_Play*, f32, f32*, f32*, f32*, BoardTextColor*);
void func_80889CD8_jp(Submenu*, Game_Play*, BoardMenuInfo*, f32, f32, BoardTextColor*);
void func_80889FB0_jp(Submenu*, Game_Play*, BoardMenuInfo*, f32, f32);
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

/* GameCube mBD_set_frame_dl */
void func_80889574_jp(GraphicsContext* gfxCtx, BoardMenuInfo* info,
                      f32 x, f32 y, BoardScrollView* board) {
    s32 type = board->mail.content.paperType;

    SegmentBaseAddress[0xC] = (uintptr_t)info->resources - K0BASE;

    Matrix_scale(16.0f, 16.0f, 1.0f, MTXMODE_NEW);
    Matrix_translate(x, y, 140.0f, MTXMODE_APPLY);

    {
        OPEN_POLY_OPA_DISP(gfxCtx);

        gSPSegment(__polyOpa++, 0xC, info->resources);
        gSPMatrix(__polyOpa++, _Matrix_to_Mtx_new(gfxCtx),
                  G_MTX_NOPUSH | G_MTX_LOAD | G_MTX_MODELVIEW);
        gSPDisplayList(__polyOpa++, D_C000120);

        gSPSegment(__polyOpa++, 0xC,
                   (uintptr_t)board->paperResource - board->paperOffset);
        gSPDisplayList(__polyOpa++, D_8088A7A0_jp[type]);

        if (D_8088A8A0_jp[type] != NULL) {
            gSPSegment(__polyOpa++, 0xC, info->resources);
            gSPDisplayList(__polyOpa++, D_C000158);

            gSPSegment(__polyOpa++, 0xC,
                       (uintptr_t)board->paperResource - board->paperOffset);
            gSPDisplayList(__polyOpa++, D_8088A8A0_jp[type]);
        }

        gSPSegment(__polyOpa++, 0xC, info->resources);

        CLOSE_POLY_OPA_DISP(gfxCtx);
    }
}

/* GameCube mBD_set_point */
void func_8088973C_jp(Submenu* submenu, Game_Play* game_play, f32 x, f32 y) {
    GraphicsContext* gfxCtx = game_play->state.gfxCtx;
    BoardScrollView* board = ((BoardScrollView*)submenu->unk_2C->board);

    ((BoardScrollView*)submenu->unk_2C->board)->pointX = ((f32) (board->mail.content.headerBackStart + 3) * 12.0f) + x + -96.0f;
    board->pointY = y - -76.0f;
    Matrix_scale(16.0f, 16.0f, 1.0f, MTXMODE_NEW);
    Matrix_translate(board->pointX, board->pointY, 140.0f, MTXMODE_APPLY);

    {
        OPEN_POLY_OPA_DISP(gfxCtx);

        gSPMatrix(__polyOpa++, _Matrix_to_Mtx_new(gfxCtx), G_MTX_NOPUSH | G_MTX_LOAD | G_MTX_MODELVIEW);
        gSPDisplayList(__polyOpa++, D_C000120);
        gSPDisplayList(__polyOpa++, D_C0001C0);
        gSPDisplayList(__polyOpa++, D_C000040);

        CLOSE_POLY_OPA_DISP(gfxCtx);
    }
}

/* GameCube mBD_set_cursol */
void func_80889878_jp(Submenu* submenu, Game_Play* game_play, f32 x, f32 y) {
    Editor* editor = submenu->unk_2C->editor;
    BoardScrollView* board = ((BoardScrollView*)submenu->unk_2C->board);
    f32 pageOffsetY;
    f32 columnOffset;
    f32 rowOffset;
    s32 column;

    if (board->promptState == 1) {
        func_8088973C_jp(submenu, game_play, x, y);
        return;
    }

    column = editor->column - 1;
    if (board->page == 0) {
        if (board->promptState == 2) {
            column += 6;
        }
        columnOffset = column + 0.3f;
        rowOffset = 0.0f;
        pageOffsetY = 0.0f;
    } else if (board->page == 1) {
        columnOffset = column + 0.3f;
        pageOffsetY = 12.0f;
        rowOffset = editor->line + 1;
    } else {
        columnOffset = column - board->footerLength + 0x10 + 0.3f;
        rowOffset = 7.0f;
        pageOffsetY = 24.0f;
    }

    submenu->unk_2C->editor->drawNameCursor(submenu, game_play, 64.0f + x + (columnOffset * 12.0f), 36.0f - ((y - (rowOffset * 16.0f)) - pageOffsetY));
}

/* GameCube mBD_set_writing_footer */
void func_808899E4_jp(Submenu* submenu, Game_Play* game_play, f32 x, f32 y, BoardTextColor* color) {
    BoardScrollView* board = ((BoardScrollView*)submenu->unk_2C->board);

    x += 12.0f * (0x10 - board->footerLength);
    func_80090E98_jp(&game_play->state, board->mail.content.footer, board->footerLength, x, y, color->r, color->g, color->b, 0xFF, 0, 0, 1.0f, 1.0f, 0);
}

void func_80889A9C_jp(Submenu* submenu, BoardMenuInfo* menu,
                      Game_Play* play, f32 x, f32* y,
                      f32* endX, f32* endY, BoardTextColor* color) {
    BoardScrollView* board =
        (BoardScrollView*)submenu->unk_2C->board;
    u8* str = board->mail.content.body;
    s32 remaining = board->bodyLength;
    s32 row;
    s32 count;
    s32 newline;
    s32 displayCount;

    for (row = 0; row < 6; row++) {
        newline = FALSE;

        for (count = 0; count < 16 && count < remaining; count++) {
            if (str[count] == 0xCD) {
                count++;
                newline = TRUE;
                break;
            }
        }

        if (count != 0) {
            if (newline && menu->procStatus != 1) {
                displayCount = count - 1;
            } else {
                displayCount = count;
            }

            if (displayCount != 0) {
                func_80090E98_jp(&play->state, str, displayCount,
                                 x, *y,
                                 color->r, color->g, color->b, 255,
                                 FALSE, FALSE, 1.0f, 1.0f, 0);
            }

            remaining -= count;
            str += count;

            if (remaining == 0) {
                if (row != 5 && (newline || count == 16)) {
                    *endX = x - 160.0f;
                    *endY = 120.0f - (*y + 16.0f);
                } else {
                    *endX = count * 12.0f + x - 160.0f;
                    *endY = 120.0f - *y;
                }
            }
        }

        *y += 16.0f;
    }
}

void mBD_set_writing_header(Submenu* submenu, Game_Play* play,
                      BoardMenuInfo* menuInfo, f32 x, f32 y,
                      BoardTextColor* color) {
    BoardScrollView* board =
        (BoardScrollView*)submenu->unk_2C->board;
    MailContent* content = &board->mail.content;
    u8 header[MAIL_HEADER_LEN + PLAYER_NAME_LEN];
    s32 len;

    if (menuInfo->procStatus == 1) {
        if (board->page == 0) {
            len = PLAYER_NAME_LEN;
        } else {
            len = board->recipientLength;
        }

        func_80090E98_jp(
            &play->state, content->header,
            content->headerBackStart, x, y,
            color->r, color->g, color->b,
            255, 0, 0, 1.0f, 1.0f, 0);

        x += (f32)content->headerBackStart * 12.0f;

        func_80090E98_jp(
            &play->state,
            (u8*)board->mail.header.recipient.personalID.playerName,
            len, x, y, 185, 0, 0, 255,
            0, 0, 1.0f, 1.0f, 0);

        if (content->headerBackStart < MAIL_HEADER_LEN) {
            x += (f32)len * 12.0f;

            func_80090E98_jp(
                &play->state,
                &content->header[content->headerBackStart],
                board->headerLength - content->headerBackStart,
                x, y, color->r, color->g, color->b,
                255, 0, 0, 1.0f, 1.0f, 0);
        }
    } else {
        if (content->mailType == 2 ||
            content->mailType == 3 ||
            content->mailType == 5) {
            mem_copy(header, content->header, MAIL_HEADER_LEN);
            len = MAIL_HEADER_LEN;
        } else {
            mem_copy(header, content->header,
                     content->headerBackStart);

            mem_copy(
                &header[content->headerBackStart],
                (u8*)board->mail.header.recipient.personalID.playerName,
                board->recipientLength);

            if (content->headerBackStart < MAIL_HEADER_LEN) {
                mem_copy(
                    &header[board->recipientLength +
                            content->headerBackStart],
                    &content->header[content->headerBackStart],
                    board->headerLength -
                        content->headerBackStart);
            }

            len = board->headerLength + board->recipientLength;
        }

        func_80090E98_jp(
            &play->state, header, len, x, y,
            color->r, color->g, color->b,
            255, 0, 0, 1.0f, 1.0f, 0);
    }
}

/* GameCube mBD_set_character */
void func_80889FB0_jp(Submenu* submenu, Game_Play* game_play, BoardMenuInfo* menuInfo, f32 x, f32 y) {
    f32 textX;
    s32 paperType = ((BoardScrollView*)submenu->unk_2C->board)->mail.content.paperType;
    BoardTextColor* color;
    f32 textY;
    f32 endX;
    f32 endY;

    color = &D_8088AAA4_jp[paperType];
    textY = 36.0f - y;
    textX = 64.0f + x;

    func_80889CD8_jp(submenu, game_play, menuInfo, textX, textY, color);

    textY = textY + 28.0f;
    endX = textX - 160.0f;
    endY = 120.0f - textY;
    func_80889A9C_jp(submenu, menuInfo, game_play, textX, &textY, &endX, &endY, color);

    textY = textY + 12.0f;
    func_808899E4_jp(submenu, game_play, textX, textY, color);

    if ((menuInfo->procStatus == 1) && (submenu->unk_2C->editor != NULL)) {
        func_80889878_jp(submenu, game_play, x, y);
        submenu->unk_2C->editor->drawEditorCursor(submenu, game_play, endX, endY);
    }
}

/* GameCube mBD_set_dl */
void func_8088A15C_jp(Submenu* submenu, Game_Play* game_play, BoardMenuInfo* menuInfo) {
    GraphicsContext* gfxCtx = game_play->state.gfxCtx;
    f32 x = menuInfo->unk_18;
    f32 y = menuInfo->unk_1C;

    func_80889574_jp(gfxCtx, menuInfo, x, y, ((BoardScrollView*)submenu->unk_2C->board));
    if ((menuInfo->unk_38 == 1) || (((BoardScrollView*)submenu->unk_2C->board)->first == 0)) {
        submenu->unk_2C->setCharMatrix(gfxCtx);
        func_80889FB0_jp(submenu, game_play, menuInfo, x, y);
    }
}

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

void mBD_board_ovl_construct(Submenu* submenu) {
    struct_8085E9B0* overlay = submenu->unk_2C;

    if (overlay->board == NULL) {
        submenu->unk_2C->unk_106CC(
            submenu,
            &overlay->unk_10088[SUBMENU_PROGRAM_BOARD].resources,
            &D_8088ABC0_jp);

        overlay->board = (struct BoardOverlay*)&B_8088AC00_jp;
    }
    func_8088A2D0_jp(submenu);

    mBD_board_ovl_set_proc(submenu);
    func_8088A604_jp(submenu);
}

void mBD_board_ovl_destruct(Submenu* submenu) {
    submenu->unk_2C->board = NULL;
}
