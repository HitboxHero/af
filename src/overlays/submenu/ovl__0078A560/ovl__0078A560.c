#include "global.h"
#include "m_common_data.h"
#include "m_submenu.h"
#include "overlays/submenu/submenu_ovl/m_submenu_ovl.h"
#include "overlays/gamestates/ovl_play/m_play.h"
#include "m_lib.h"
#include "6B3DC0.h"
#include "gfx.h"
#include "audio.h"
#include "sys_matrix.h"
#include "overlays/submenu/haniwaPortrait_ovl/m_haniwaPortrait_ovl.h"
#include "overlays/submenu/ovl__0078CB80/ovl__0078CB80.h"

void func_80882D08_jp(Submenu*, GraphicsContext*, Game_Play*, f32, f32);

typedef struct_8085E9B0_unk_10088 MenuInfo;



void func_808828D0_jp(Submenu* submenu, MenuInfo* menu) {
    submenu->unk_2C->moveMove(submenu, (struct_mSM_move_Move_arg1*)menu);
}

void func_80882900_jp(Submenu* submenu, MenuInfo* menu) {
    MenuInfo* editorMenu = &submenu->unk_2C->unk_10088[SUBMENU_PROGRAM_10];
    if (editorMenu->nextProc == 4) {
        submenu->unk_2C->moveChgBase((struct_mSM_move_chg_base_arg0*)menu, 4);
    }
}

void func_80882954_jp(Submenu* submenu, MenuInfo* menu) {
    submenu->unk_2C->moveEnd(submenu, (struct_mSM_return_func_arg1*)menu);
}

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/submenu/ovl__0078A560/ovl__0078A560/func_80882984_jp.s")

extern Gfx D_C000930[];
void func_80882A4C_jp(GraphicsContext* gfx, MenuInfo* menu, f32 x, f32 y) {
    SegmentBaseAddress[0xC] = (uintptr_t)menu->resources - K0BASE;
    Matrix_scale(16.0f, 16.0f, 1.0f, MTXMODE_NEW);
    Matrix_translate(x, y, 140.0f, MTXMODE_APPLY);
    OPEN_POLY_OPA_DISP(gfx);
    gSPSegment(__polyOpa++, 0xC, menu->resources);
    gSPMatrix(__polyOpa++, _Matrix_to_Mtx_new(gfx), G_MTX_NOPUSH | G_MTX_LOAD | G_MTX_MODELVIEW);
    gSPDisplayList(__polyOpa++, D_C000930);
    CLOSE_POLY_OPA_DISP(gfx);
}

void func_80882B2C_jp(Editor* editor, Game_Play* play,
                      f32 x, f32 y, f32* endX, f32* endY) {
    u8* str = editor->inputStr;
    s32 remaining = editor->nowStrLen;
    s32 row;
    s32 count;
    s32 newline;

    for (row = 0; row < 4; row++, y += 16.0f) {
        newline = FALSE;

        for (count = 0; count < 16 && count < remaining; count++) {
            if (str[count] == 0xCD) {
                count++;
                newline = TRUE;
                break;
            }
        }

        if (count != 0) {
            func_80090E98_jp(&play->state, str, count,
                             x, y, 90, 10, 130, 255,
                             FALSE, FALSE, 1.0f, 1.0f, 0);

            remaining -= count;
            str += count;

            if (remaining == 0) {
                if (row != 3 && (newline || count == 16)) {
                    *endX = x - 160.0f;
                    *endY = 120.0f - (y + 16.0f);
                } else {
                    *endX = count * 12.0f + x - 160.0f;
                    *endY = 120.0f - y;
                }
            }
        }
    }
}

/* Native visitor text/cursor rendering uses the same editor layout as letters. */
void func_80882B2C_jp(Editor*, Game_Play*, f32, f32, f32*, f32*);

void func_80882D08_jp(Submenu* submenu, GraphicsContext* gfx, Game_Play* game, f32 x, f32 y) {
    Editor* editor = submenu->unk_2C->editor;
    f32 cursorX, cursorY;

    submenu->unk_2C->setCharMatrix(gfx);
    x = 46.0f + x;
    y = 54.0f - y;
    cursorX = x - 160.0f;
    cursorY = 120.0f - y;
    func_80882B2C_jp(editor, game, x, y, &cursorX, &cursorY);
    if (editor != NULL) {
        submenu->unk_2C->editor->drawNameCursor(submenu, game,
            (editor->column - 1 + 0.3f) * 12.0f + x, editor->line * 16.0f + y);
        submenu->unk_2C->editor->drawEditorCursor(submenu, game, cursorX, cursorY);
    }
}

/* Draw the native haniwa frame, portrait and editor text. */
void func_80882E74_jp(Submenu* submenu, GraphicsContext* gfx, Game_Play* game, MenuInfo* menu) {
    f32 x = menu->unk_18;
    f32 y = menu->unk_1C;

    func_80882A4C_jp(gfx, menu, x, y);
    submenu->unk_2C->haniwaPortrait->draw(submenu, menu, gfx, game, x + 230.0f, 6.0f - y);
    if (submenu->unk_2C->editor) {
        func_80882D08_jp(submenu, gfx, game, x, y);
    }
}

void func_80882E74_jp(Submenu*, GraphicsContext*, Game_Play*,
                      MenuInfo*);

void func_80882F48_jp(Submenu* submenu, Game_Play* game_play) {
    GraphicsContext* gfxCtx = game_play->state.gfxCtx;
    MenuInfo* menu = &submenu->unk_2C->unk_10088[SUBMENU_PROGRAM_2];

    menu->unk_10(submenu, game_play);
    func_80882E74_jp(submenu, gfxCtx, game_play, menu);
}

void func_80882984_jp(Submenu*);
void func_80882F48_jp(Submenu*, Game_Play*);
void func_80882FAC_jp(Submenu* submenu) {
    struct_8085E9B0_unk_10670* control = &submenu->unk_2C->unk_10670;
    control->unk_00 = func_80882984_jp;
    control->unk_04 = func_80882F48_jp;
}

void func_80882FDC_jp(Submenu* submenu) {
    struct_8085E9B0* overlay = submenu->unk_2C;
    MenuInfo* menu = &overlay->unk_10088[SUBMENU_PROGRAM_2];
    overlay->animationFlag = FALSE;
    menu->procStatus = 0;
    menu->nextProc = 2;
    menu->transition = 5;
    mSM_open_submenu_new(submenu, SUBMENU_PROGRAM_10, 1, 16,
        (s32)SAVE_GET(homes[menu->unk_3C].haniwa.message));
}

extern struct_func_8085D43C_jp_arg2 D_80883114_jp;

void func_80882FDC_jp(Submenu*);
void func_80882FAC_jp(Submenu*);

void func_8088306C_jp(Submenu* submenu) {
    struct_8085E9B0* overlay = submenu->unk_2C;

    if (overlay->unk_10724 == 0) {
        overlay->unk_10724 = 1;
        submenu->unk_2C->unk_106CC(
            submenu,
            &overlay->unk_10088[SUBMENU_PROGRAM_2].resources,
            &D_80883114_jp);
    }

    func_80882FDC_jp(submenu);
    func_80882FAC_jp(submenu);
}

void func_808830E8_jp(Submenu* submenu) {
    submenu->unk_2C->unk_10724 = 0;
}
