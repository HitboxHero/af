#include "overlays/gamestates/ovl_play/m_play.h"
#include "gfx.h"
#include "sys_matrix.h"
#include "m_ledit_ovl.h"
#include "../submenu_ovl/m_submenu_ovl.h"
#include "../ovl__0078CB80/ovl__0078CB80.h"
#include "m_lib.h"
#include "m_common_data.h"
#include "m_std_dma.h"

/* Only modes whose native N64 consumers establish their roles are named. */
typedef enum LeditMode {
    LEDIT_MODE_PLAYER_NAME = 0,
    LEDIT_MODE_TOWN_NAME = 1,
    LEDIT_MODE_CATCHPHRASE = 2,
    LEDIT_MODE_SONG_REQUEST = 4
} LeditMode;

enum {
    LEDIT_SONG_COUNT = 55,
    LEDIT_SONG_NAME_LENGTH = 10,
    LEDIT_CATCHPHRASE_LENGTH = 4,
    LEDIT_FIRST_SONG_ID = 0x2A00,
    LEDIT_NO_SONG_ID = 0x2A37
};

/*
 * The initializer uses a 0x28-byte stride starting at 80884D70.
 * The draw records start at 80884D58 and place maxLength at +0x18.
 * These appear to be two views of the same underlying records.
 * Keep the original symbols and views until the data and relocations
 * have been verified for a unified declaration.
 */
typedef struct LeditWindow {
    s32 maxLength;
    u8 unk_04[0x24];
} LeditWindow;

extern LeditWindow D_80884D70_jp[];
extern u8 D_6000000[];
extern u8 D_6001628[];
extern u8 D_10F4000[];

extern u8 B_80884E60_jp[];
extern u8 B_80885088_jp[];
extern void (*D_80884E20_jp[])(Submenu*, struct_8085E9B0_unk_10088*);
extern struct_func_8085D43C_jp_arg2 D_80884E38_jp;

void func_80884514_jp(Submenu* submenu, struct Game_Play* play, struct_8085E9B0_unk_10088* menuInfo);
void func_80884B30_jp(Submenu* submenu);

/* Run the standard submenu move transition. */
void func_80884340_jp(Submenu* submenu, struct_mSM_move_Move_arg1* menuInfo) {
    submenu->unk_2C->moveMove(submenu, menuInfo);
}

/* Wait for the shared editor to finish; resolve songs or copy the catchphrase. */
void func_80884370_jp(Submenu* submenu, struct_8085E9B0_unk_10088* menuInfo) {
    struct_8085E9B0_unk_10088* editorMenu = &submenu->unk_2C->unk_10088[SUBMENU_PROGRAM_10];
    s32 end = MSM_MOVE_PROC_END;

    if (editorMenu->nextProc == end) {
        submenu->unk_2C->moveChgBase((struct_mSM_move_chg_base_arg0*)menuInfo, end);
        if (menuInfo->unk_38 == LEDIT_MODE_SONG_REQUEST) {
            Editor* editor = submenu->unk_2C->editor;
            u8* songName = B_80884E60_jp;
            s32 i;

            if (editor != NULL) {
                for (i = 0; i < LEDIT_SONG_COUNT; i++) {
                    if (mem_cmp(songName, editor->inputStr, LEDIT_SONG_NAME_LENGTH)) {
                        submenu->unk_E0 = LEDIT_FIRST_SONG_ID + i;
                        break;
                    }
                    songName += LEDIT_SONG_NAME_LENGTH;
                }
                if (i == LEDIT_SONG_COUNT) {
                    submenu->unk_E0 = LEDIT_NO_SONG_ID;
                }
            } else {
                submenu->unk_E0 = LEDIT_NO_SONG_ID;
            }
        } else if (menuInfo->unk_38 == LEDIT_MODE_CATCHPHRASE) {
            mem_copy((u8*)menuInfo->unk_40, B_80885088_jp, LEDIT_CATCHPHRASE_LENGTH);
        }
    }
}

/* Finish the standard submenu move transition. */
void func_80884484_jp(Submenu* submenu, struct_mSM_return_func_arg1* menuInfo) {
    submenu->unk_2C->moveEnd(submenu, menuInfo);
}

/* Dispatch the LEDIT movement callback and current state. */
void func_808844B4_jp(Submenu* submenu) {
    struct_8085E9B0_unk_10088* menuInfo = &submenu->unk_2C->unk_10088[SUBMENU_PROGRAM_LEDIT];

    menuInfo->unk_0C(submenu);
    D_80884E20_jp[menuInfo->procStatus](submenu, menuInfo);
}

typedef struct LeditDrawWindow {
    f32 editX, editY;
    f32 titleX, titleY;
    u8* title;
    s32 titleLength;
    s32 maxLength;
    u8 r, g, b, pad;
    Gfx* mode;
    Gfx* model;
} LeditDrawWindow;

extern LeditDrawWindow D_FLT_80884D58_jp[];
extern Gfx D_C015E60[];
extern Gfx D_C016E90[];
extern u8 D_80884E34_jp[];
const char RO_STR_80884E40_jp[20] = "../m_ledit_ovl.c";
const f32 RO_FLT_80884E54_jp[3] = {0.3f};
extern void func_80090E98_jp(struct Game_Play*, u8*, s32, f32, f32, s32, s32, s32, s32, s32, s32, f32, f32,
                            s32);

/* Draw the LEDIT panel, text, spaces and name cursor. */
void func_80884514_jp(Submenu* submenu, struct Game_Play* play, struct_8085E9B0_unk_10088* menuInfo) {
    Editor* editor = submenu->unk_2C->editor;
    LeditDrawWindow* window = &D_FLT_80884D58_jp[menuInfo->unk_38];
    GraphicsContext* gfx = play->state.gfxCtx;
    f32 x = menuInfo->unk_18;
    f32 y = menuInfo->unk_1C;
    f32 editX = window->editX + x;
    f32 editY = window->editY - y;
    s32 texX, texY;

    Matrix_scale(16.0f, 16.0f, 1.0f, 0);
    Matrix_translate(x, y, 140.0f, 1);
    OPEN_POLY_OPA_DISP(gfx);
    gSPSegment(__polyOpa++, 12, menuInfo->resources);
    gSPDisplayList(__polyOpa++, D_C015E60);
    gSPDisplayList(__polyOpa++, window->mode);
    gSPMatrix(__polyOpa++, _Matrix_to_Mtx_new(gfx), G_MTX_NOPUSH | G_MTX_LOAD | G_MTX_MODELVIEW);
    gDPTileSync(__polyOpa++);
    texX = (s32)(-submenu->unk_2C->unk_10670.unk_28 * 2.0f) & 0x7F;
    texY = (s32)(-submenu->unk_2C->unk_10670.unk_2C * 2.0f) & 0x7F;
    gDPSetTileSize(__polyOpa++, G_TX_RENDERTILE, texX, texY, texX + 124, texY + 124);
    gSPDisplayList(__polyOpa++, window->model);

    if (editor != NULL) {
        s32 i;

        struct_8085E9B0_unk_10088* editorMenu = &submenu->unk_2C->unk_10088[SUBMENU_PROGRAM_10];
        gSPSegment(__polyOpa++, 12, editorMenu->resources);
        gDPSetPrimColor(__polyOpa++, 0, 255, window->r, window->g, window->b, 255);
        /* N64 space markers occupy fixed 12-pixel cells, unlike the
         * variable-width text measurement in the later GameCube version. */
        for (i = 0; i < editor->nowStrLen; i++) {
            if (editor->inputStr[i] == ' ') {
                Matrix_push();
                Matrix_translate((editX - 160.0f) + 6.0f + (f32)i * 12.0f, -((editY - 120.0f) + 8.0f), 0.0f,
                                 1);
                Matrix_scale(0.75f, 1.0f, 1.0f, 1);
                gSPMatrix(__polyOpa++, _Matrix_to_Mtx_new(gfx), G_MTX_NOPUSH | G_MTX_LOAD | G_MTX_MODELVIEW);
                gSPDisplayList(__polyOpa++, D_C016E90);
                Matrix_pull();
            }
        }
        gSPSegment(__polyOpa++, 12, menuInfo->resources);
        gSPMatrix(__polyOpa++, _Matrix_to_Mtx_new(gfx), G_MTX_NOPUSH | G_MTX_LOAD | G_MTX_MODELVIEW);
    }
    CLOSE_POLY_OPA_DISP(gfx);

    if (editor != NULL) {
        submenu->unk_2C->setCharMatrix(gfx);
        func_80090E98_jp(play, window->title, window->titleLength, window->titleX + x, window->titleY - y, 255, 255,
                        255, 255, 0, 0, 0.875f, 0.875f, 0);
        func_80090E98_jp(play, editor->inputStr, editor->inputLength, editX, editY, window->r, window->g, window->b,
                        255, 0, 0, 1.0f, 1.0f, 0);
        if (menuInfo->unk_38 == LEDIT_MODE_TOWN_NAME) {
            func_80090E98_jp(play, D_80884E34_jp, 3, editX + 75.0f, editY, 145, 55, 0, 255, 0, 0, 0.875f, 0.875f,
                            0);
        }
        /* Preserve the native fixed-pitch cursor calculation. */
        editX += ((f32)(editor->cursorIdx - 1) + RO_FLT_80884E54_jp[0]) * 12.0f;
        submenu->unk_2C->editor->drawNameCursor(submenu, play, editX, editY);
    }
}

/* Run the pre-draw callback, then draw the LEDIT contents. */
void func_80884AAC_jp(Submenu* submenu, struct Game_Play* play) {
    struct_8085E9B0_unk_10088* menuInfo = &submenu->unk_2C->unk_10088[SUBMENU_PROGRAM_LEDIT];

    menuInfo->unk_10(submenu, play);
    func_80884514_jp(submenu, play, menuInfo);
}

void mLE_ledit_ovl_set_proc(Submenu* submenu) {
    struct_8085E9B0_unk_10670* control = &submenu->unk_2C->unk_10670;

    control->unk_00 = func_808844B4_jp;
    control->unk_04 = func_80884AAC_jp;
}

/* Select the native input buffer and start the shared editor with its per-mode length. */
void func_80884B30_jp(Submenu* submenu) {
    struct_8085E9B0* overlay = submenu->unk_2C;
    struct_8085E9B0_unk_10088* menuInfo = &overlay->unk_10088[SUBMENU_PROGRAM_LEDIT];
    s32 maxLength;
    u8* inputBuffer;

    overlay->animationFlag = 0;
    if (menuInfo->unk_38 == LEDIT_MODE_PLAYER_NAME) {
        inputBuffer = (u8*)common_data.privateInfo->playerId.playerName;
    } else if (menuInfo->unk_38 == LEDIT_MODE_TOWN_NAME) {
        inputBuffer = (u8*)common_data.save.landInfo.name;
    } else if (menuInfo->unk_38 == LEDIT_MODE_CATCHPHRASE) {
        inputBuffer = B_80885088_jp;
    } else {
        inputBuffer = (u8*)menuInfo->unk_40;
        if (menuInfo->unk_38 == LEDIT_MODE_SONG_REQUEST) {
            DmaMgr_RequestSyncDebug(B_80884E60_jp, (u32)D_6001628 - (u32)D_6000000 + (u32)D_10F4000,
                                    LEDIT_SONG_COUNT * LEDIT_SONG_NAME_LENGTH, RO_STR_80884E40_jp, 525);
        }
    }
    maxLength = D_80884D70_jp[menuInfo->unk_38].maxLength;
    mem_clear(inputBuffer, maxLength, ' ');
    menuInfo->procStatus = 0;
    menuInfo->nextProc = 2;
    menuInfo->transition = 5;
    mSM_open_submenu_new(submenu, SUBMENU_PROGRAM_10, 3, maxLength, (s32)inputBuffer);
}

void mLE_ledit_ovl_construct(Submenu* submenu) {
    struct_8085E9B0* overlay = submenu->unk_2C;

    if (!overlay->leditExists) {
        overlay->leditExists = 1;
        submenu->unk_2C->unk_106CC(submenu, &overlay->unk_10088[SUBMENU_PROGRAM_LEDIT].resources, &D_80884E38_jp);
    }
    func_80884B30_jp(submenu);
    mLE_ledit_ovl_set_proc(submenu);
}

void mLE_ledit_ovl_destruct(Submenu* submenu) {
    submenu->unk_2C->leditExists = 0;
}
