#include "6B3DC0.h"
#include "gfx.h"
#include "sys_matrix.h"
#include "ovl__0078CB80.h"
#include "../submenu_ovl/m_submenu_ovl.h"
#include "m_submenu.h"
#include "audio.h"
#include "m_controller.h"
#include "m_lib.h"
#include "overlays/gamestates/ovl_play/m_play.h"

/* Established corresponding GameCube editor roles. The native fixed-width
 * limits, radial keyboard, glyph encoding, timing, and signatures are retained;
 * these aliases preserve original N64 linker symbols and audit provenance.
 */
#define mED_edit_func_letter func_80886674_jp
#define mED_StringsDrawCheck_forRingOut func_80886C78_jp
#define mED_editor_ovl_construct func_808883F8_jp
#define mED_StringsDraw_ornament func_80887DF0_jp
#define mED_cursol_draw func_808881C0_jp
#define mED_editor_ovl_draw func_80888294_jp
#define mED_init func_8088587C_jp
#define mED_set_se func_8088596C_jp
#define mED_output_code func_80885D2C_jp
#define mED_input_single_line func_80885D94_jp
#define mED_input_multi_line func_80885DD4_jp
#define mED_move_cursol_right func_80885EC8_jp
#define mED_move_cursol_left func_80885F4C_jp
#define mED_move_cursol_upper func_80885F6C_jp
#define mED_move_cursol_lower func_80885FCC_jp
#define mED_end_edit_func func_808860A0_jp
#define mED_backspace_func func_808860FC_jp
#define mED_get_exchange_code func_80886168_jp
#define mED_exchange_code_func func_808861AC_jp
#define mED_all_space_check func_808861E0_jp
#define mED_edit_func_multi_line func_808862EC_jp
#define mED_edit_func_single_line func_808863B8_jp
#define mED_edit_func_letter_header func_80886490_jp
#define mED_move_letter_table func_80886588_jp
#define mED_move_Move func_808866F4_jp
#define mED_move_Play func_80886724_jp
#define mED_move_End func_808869C0_jp
#define mED_editor_ovl_move func_80886A00_jp
#define mED_set_dl func_80888024_jp
#define mED_endCode_draw func_808880E4_jp
#define mED_editor_ovl_set_proc func_80888354_jp
#define mED_editor_ovl_init func_80888384_jp
#define mED_editor_ovl_destruct func_808884E4_jp

struct BoardOverlay {
    /* 0x00 */ u8 page;
    /* 0x01 */ u8 unk_01;
    /* 0x02 */ u8 promptState;
    /* 0x03 */ u8 unk_03[2];
    /* 0x05 */ u8 lengths[3];
    /* 0x08 */ u8 unk_08[0x27];
    /* 0x2F */ u8 headerCursor;
    /* 0x30 */ u8 unk_30[2];
    /* 0x32 */ u8 header[10];
    /* 0x3C */ u8 body[0x60];
    /* 0x9C */ u8 footer[1]; // start of footer buffer; full extent not yet known
};

extern s32 D_808885B4_jp[];
extern u8* D_808885C8_jp[];
extern s32 D_808885DC_jp[];
extern s16 D_808885F0_jp[];
extern u8 D_80888710_jp[];

extern s16 D_80888810_jp[];
extern void (*D_80888818_jp[])(Submenu*, struct_8085E9B0_unk_10088*);
void mED_move_letter_table(Editor*, struct BoardOverlay*);

extern void (*D_80888824_jp[])(Submenu*, struct_8085E9B0_unk_10088*);

void func_808851D8_jp(Submenu* submenu);
void mED_set_se(Submenu* submenu);
void mED_editor_ovl_move(Submenu* submenu);
void mED_editor_ovl_draw(Submenu* submenu, struct Game_Play* play);

s32 func_80885140_jp(Editor* editor, s32 group, s32 key, s32 preview) {
    s32 mode = editor->inputMode;
    s32 idx;

    if (mode == 0 || mode == 2) {
        if (preview) {
            idx = (group + key) * 5;
        } else {
            idx = group * 5 + key;
        }
    } else {
        idx = group + key;
    }

    idx %= D_808885DC_jp[mode];
    return D_808885C8_jp[mode][idx];
}

void func_808851D8_jp(Submenu* submenu) {
    Editor* editor = submenu->unk_2C->editor;
    f32 radius = gamePT->controller.adjustedR;
    s16 angle;

    editor->prevStickArea = editor->stickArea;
    if (radius < 0.2f) {
        editor->stickArea = 8;
    } else {
        angle = gamePT->controller.moveAngle;
        if (angle < -0x7000) {
            editor->stickArea = 0;
        } else if (angle >= -0x7000 && angle < -0x5000) {
            editor->stickArea = 7;
        } else if (angle < -0x3000) {
            editor->stickArea = 6;
        } else if (angle < -0x1000) {
            editor->stickArea = 5;
        } else if (angle < 0x1000) {
            editor->stickArea = 4;
        } else if (angle < 0x3000) {
            editor->stickArea = 3;
        } else if (angle < 0x5000) {
            editor->stickArea = 2;
        } else if (angle < 0x7000) {
            editor->stickArea = 1;
        } else {
            editor->stickArea = 0;
        }
    }

    // Keep the same separate stick-area reads as the original.
    if (((volatile Editor*)editor)->stickArea != editor->prevStickArea) {
        editor->stickAreaChanged = 1;
        if (editor->stickArea != 8 && editor->stickArea != 7 &&
            editor->stickArea != 5 && editor->stickArea != 6) {
            if ((editor->inputMode != 0 && editor->inputMode != 2) || editor->selectedGroup != -1) {
                sAdo_SysTrgStart(0x40F);
            } else {
                sAdo_SysTrgStart(0x411);
            }
        }
    } else {
        editor->stickAreaChanged = 0;
    }
}

s32 func_8088537C_jp(Editor* editor) {
    u32 buttons = (getButton() | getTrigger()) & (B_BUTTON | L_CBUTTONS | R_CBUTTONS | U_CBUTTONS | D_CBUTTONS);

    if (buttons == 0 || (editor->selectedGroup != -1 && (buttons & B_BUTTON))) {
        editor->lastButtons = buttons;
        editor->repeatDelay = 15;
        editor->fastRepeatDelay = 13;
        editor->repeating = 0;
        return 0;
    } else {
        if (buttons == editor->lastButtons) {
            if (editor->repeating == 1 && editor->fastRepeatDelay > 0) {
                editor->fastRepeatDelay--;
            }
            if (editor->repeatDelay > 0) {
                editor->repeatDelay--;
                return 9;
            }
            if (editor->fastRepeatDelay == 0) {
                editor->repeatDelay = 1;
            } else {
                editor->repeatDelay = 3;
                editor->repeating = 1;
            }
        } else {
            editor->lastButtons = buttons;
            editor->repeatDelay = 15;
            editor->fastRepeatDelay = 13;
            editor->repeating = 0;
        }

        if (buttons & B_BUTTON) {
            return 6;
        } else if (buttons & L_CBUTTONS) {
            return 2;
        } else if (buttons & D_CBUTTONS) {
            return 4;
        } else if (buttons & U_CBUTTONS) {
            return 3;
        } else if (buttons & R_CBUTTONS) {
            return 1;
        }
    }
    return 0;
}

s32 func_808854CC_jp(Editor* editor) {
    if (chkTrigger(Z_TRIG)) {
        editor->inputMode++;
        editor->keyOffset = 0;
        editor->selectedGroup = -1;
        if (editor->inputMode >= 5) {
            editor->inputMode = 0;
        }
        return 1;
    }
    return 0;
}

s32 func_80885530_jp(Editor* editor) {
    if ((editor->stickArea == 6 && (chkTrigger(A_BUTTON) || editor->stickAreaChanged)) ||
        (editor->selectedGroup != -1 && chkTrigger(B_BUTTON))) {
        if (editor->selectedGroup == -1) {
            editor->keyOffset += 3;
            editor->keyScrollTimer = 3;
        } else {
            editor->selectedGroup = -1;
        }
        return 1;
    }
    return 0;
}

s32 func_808855DC_jp(Editor* editor) {
    s32 area = editor->stickArea;

    if (area < 0 || area >= 5) {
        return -1;
    }
    return editor->keyOffset + area;
}

s32 func_80885608_jp(Editor* editor) {
    s32 group;

    if ((editor->inputMode == 0 || editor->inputMode == 2) && editor->selectedGroup == -1) {
        group = func_808855DC_jp(editor);
        if (group != -1 && chkTrigger(A_BUTTON)) {
            editor->selectedGroup = group;
            return 1;
        }
    }
    return 0;
}

s32 func_80885690_jp(Editor* editor) {
    s32 area = editor->stickArea;
    s32 mode = editor->inputMode;
    s32 group;

    if (area < 0 || area >= 5 || ((mode == 0 || mode == 2) && editor->selectedGroup == -1)) {
        return -1;
    }
    if (editor->selectedGroup == -1) {
        group = editor->keyOffset;
    } else {
        group = editor->selectedGroup;
    }
    return func_80885140_jp(editor, group, area, 0);
}

s32 func_80885708_jp(Editor* editor) {
    s32 code;

    if (chkTrigger(A_BUTTON)) {
        code = func_80885690_jp(editor);
        if (code != -1) {
            editor->nowCode = code;
            editor->selectedGroup = -1;
            return 1;
        }
    }
    return 0;
}

s32 func_80885760_jp(Editor* editor) {
    if (func_808854CC_jp(editor)) {
        sAdo_SysTrgStart(0x37);
    } else if (func_80885530_jp(editor)) {
        sAdo_SysTrgStart(0x38);
    } else if (func_80885608_jp(editor)) {
        sAdo_SysTrgStart(0x32);
    } else if (func_80885708_jp(editor)) {
        return 8;
    }
    return 0;
}

void func_808857F8_jp(Submenu* submenu) {
    Editor* editor = submenu->unk_2C->editor;

    if (chkTrigger(START_BUTTON)) {
        editor->command = 5;
    } else if (chkTrigger(R_TRIG)) {
        editor->command = 7;
    } else {
        editor->command = func_8088537C_jp(editor);
        if (editor->command == 0) {
            editor->command = func_80885760_jp(editor);
        }
    }
}

void mED_init(Submenu* submenu, struct_8085E9B0_unk_10088* menuInfo) {
    Editor* editor = submenu->unk_2C->editor;

    editor->stickArea = 8;
    editor->prevStickArea = 8;
    editor->stickAreaChanged = 0;
    editor->inputMode = 0;
    editor->keyOffset = 0;
    editor->selectedGroup = -1;
    editor->command = 0;
    editor->nowCode = 0;
    editor->groupTransition = 0;
    editor->maxLines = D_808885F0_jp[menuInfo->unk_38];
    editor->inputStr = (u8*)menuInfo->unk_40;

    if (menuInfo->unk_3C > 0) {
        editor->inputLength = menuInfo->unk_3C;
        editor->nowStrLen = mMl_strlen((char*)editor->inputStr, editor->inputLength * editor->maxLines, ' ');
    } else if (menuInfo->unk_38 == 0) {
        editor->inputLength = 16;
        editor->nowStrLen = submenu->unk_2C->board->lengths[1];
    }

    editor->cursorIdx = 0;
    editor->column = 0;
    editor->line = 0;
    editor->exchangeCode = -1;
}

extern u16 D_808885FC_jp[];
extern u8 D_80888610_jp[];
s32 func_8009F730_jp(s32 code);

void mED_set_se(Submenu* submenu) {
    Editor* editor = submenu->unk_2C->editor;
    s32 command = editor->command;
    s32 voice;
    s32 code;

    if (command == 8) {
        voice = func_8009F730_jp(editor->nowCode);
        if (voice == 0x52 || voice == 0x50 || voice == 0x4F || voice == 0x51 ||
            voice == 0x54 || voice == 0x55 || voice == -1) {
            voice = 0x4E;
        }
        sAdo_VoiceSe(voice, 0, 0x20);
    } else if (command == 7) {
        code = editor->exchangeCode;
        if (code != -1 && D_80888610_jp[code] != 0) {
            sAdo_VoiceSe(func_8009F730_jp(code), 0, 0x20);
        } else {
            sAdo_SysTrgStart(0x36);
        }
    } else {
        sAdo_SysTrgStart(D_808885FC_jp[command]);
    }
}

void func_80885A74_jp(Editor* editor) {
    u8* str = editor->inputStr;
    s32 line = editor->line;
    s32 column = editor->column;
    s32 i;

    editor->cursorIdx = 0;
    while (line != 0) {
        for (i = 0; i < editor->inputLength; i++) {
            if (*str == 0xCD) {
                str++;
                i++;
                break;
            }
            str++;
        }
        editor->cursorIdx += i;
        line--;
    }
    editor->cursorIdx += column;
}

void func_80885AEC_jp(Editor* editor, s16* column, s16* line, s32 len) {
    u8* str = editor->inputStr;
    s32 lastColumn = 0;
    s32 i;

    *line = 0;
    *column = 0;
    for (i = 0; i < len; i++, str++) {
        if (*str == 0xCD || *column + 1 == editor->inputLength) {
            (*line)++;
            lastColumn = *column;
            *column = -1;
        }
        (*column)++;
    }
    if (*column == 0 && *line == editor->maxLines) {
        (*line)--;
        *column = lastColumn + 1;
    }
}

s32 func_80885CBC_jp(Editor* editor) {
    u8* str = editor->inputStr;
    s32 remaining = editor->nowStrLen;
    s32 line = editor->line;
    s32 i;

    do {
        for (i = 0; i < editor->inputLength && i < remaining; i++) {
            if (*str == 0xCD) {
                str++;
                i++;
                break;
            }
            str++;
        }
        remaining -= i;
    } while (--line >= 0);
    return i;
}

void mED_output_code(Editor* editor) {
    u8* dst = editor->inputStr + editor->nowStrLen;
    s32 i;

    for (i = editor->nowStrLen; i > editor->cursorIdx; i--) {
        dst[0] = dst[-1];
        dst--;
    }

    editor->cursorIdx++;
    editor->nowStrLen++;
    dst[0] = editor->nowCode;
    editor->commandProcessed = 1;
}

void mED_input_single_line(Editor* editor) {
    if (editor->nowCode != 0xCD && editor->nowStrLen != editor->inputLength) {
        mED_output_code(editor);
    }
}

void mED_input_multi_line(Editor* editor) {
    u8 buf[100];
    u8* src;
    u8* dst;
    u8* input;
    s32 i;
    s32 capacity = editor->inputLength * editor->maxLines;
    s16 line;
    s16 column;

    if (capacity != editor->nowStrLen) {
        src = editor->inputStr;
        dst = buf;
        for (i = 0; i < editor->cursorIdx; i++) {
            *dst++ = *src++;
        }
        *dst++ = editor->nowCode;
        for (; i < capacity; i++) {
            *dst++ = *src++;
        }

        input = editor->inputStr;
        editor->inputStr = buf;
        func_80885AEC_jp(editor, &column, &line, editor->nowStrLen + 1);
        editor->inputStr = input;
        if (line < editor->maxLines) {
            mED_output_code(editor);
        }
    }
}

void mED_move_cursol_right(Editor* editor, s32 multiLine) {
    s16 cursor = editor->cursorIdx;
    s16 len = editor->nowStrLen;

    if (cursor < len && len > 0) {
        editor->cursorIdx = cursor + 1;
        editor->commandProcessed = 1;
    } else if (len == cursor) {
        editor->nowCode = ' ';
        if (multiLine) {
            mED_input_multi_line(editor);
        } else {
            mED_input_single_line(editor);
        }
        if (editor->commandProcessed) {
            editor->command = 8;
        }
    }
}

void mED_move_cursol_left(Editor* editor) {
    if (editor->cursorIdx > 0) {
        editor->cursorIdx--;
        editor->commandProcessed = 1;
    }
}

void mED_move_cursol_upper(Editor* editor) {
    s32 len;

    if (editor->line > 0) {
        editor->line--;
        len = func_80885CBC_jp(editor);
        if (editor->column >= len) {
            editor->column = len - 1;
        }
        func_80885A74_jp(editor);
        editor->commandProcessed = 1;
    }
}

void mED_move_cursol_lower(Editor* editor) {
    s16 column;
    s16 line;
    s32 len;

    func_80885AEC_jp(editor, &column, &line, editor->nowStrLen);
    if (editor->line < line) {
        editor->line++;
        len = func_80885CBC_jp(editor);
        if (editor->column >= len) {
            if (editor->line == line) {
                editor->column = len;
            } else {
                editor->column = len - 1;
            }
        }
        func_80885A74_jp(editor);
        editor->commandProcessed = 1;
    } else if (editor->cursorIdx == editor->nowStrLen) {
        editor->nowCode = 0xCD;
        mED_input_multi_line(editor);
        if (editor->commandProcessed) {
            editor->command = 8;
        }
    }
}

void mED_end_edit_func(Submenu* submenu, struct_8085E9B0_unk_10088* menuInfo) {
    submenu->unk_2C->moveChgBase((struct_mSM_move_chg_base_arg0*)menuInfo, 6);
    submenu->unk_2C->editor->commandProcessed = 1;
}

void mED_backspace_func(Editor* editor) {
    u8* str;
    s32 i;

    if (editor->cursorIdx != 0) {
        editor->cursorIdx--;
        editor->nowStrLen--;
        str = editor->inputStr + editor->cursorIdx;
        for (i = editor->cursorIdx; i < editor->nowStrLen; i++) {
            str[0] = str[1];
            str++;
        }
        str[0] = ' ';
        editor->commandProcessed = 1;
    }
}

s32 mED_get_exchange_code(Editor* editor) {
    s32 code;
    s32 ornament;

    if (editor->cursorIdx == 0) {
        return -1;
    }
    code = editor->inputStr[editor->cursorIdx - 1];
    ornament = D_80888710_jp[code];
    if (code == ornament) {
        return -1;
    }
    return ornament;
}

s32 mED_exchange_code_func(Editor* editor) {
    if (editor->exchangeCode != -1) {
        editor->commandProcessed = 1;
        editor->inputStr[editor->cursorIdx - 1] = editor->exchangeCode;
    }

    return editor->commandProcessed;
}

s32 mED_all_space_check(Submenu* submenu, Editor* editor, struct_8085E9B0_unk_10088* menuInfo) {
    struct_8085E9B0_unk_10088* ledit;
    u8* str;
    s32 clear;
    s32 i;

    if (menuInfo->unk_38 != 3) {
        return 0;
    }

    ledit = &submenu->unk_2C->unk_10088[SUBMENU_PROGRAM_LEDIT];
    str = editor->inputStr;
    if (ledit->unk_38 == 2) {
        if (mem_cmp((u8*)ledit->unk_40, str, editor->inputLength) == 0) {
            clear = 0;
        } else {
            clear = 1;
        }
    } else {
        clear = 0;
    }

    if (!clear) {

        for (i = 0; i < editor->nowStrLen; i++) {
            if (str[i] != ' ') {
                return 0;
            }
        }
    }

    for (i = 0; i < editor->inputLength; i++) {
        *str++ = ' ';
    }
    editor->nowStrLen = 0;
    editor->column = 0;
    editor->cursorIdx = 0;
    return 1;
}

void mED_edit_func_multi_line(Submenu* submenu, struct_8085E9B0_unk_10088* menuInfo) {
    Editor* editor = submenu->unk_2C->editor;

    switch (editor->command) {
        case 2:
            mED_move_cursol_left(editor);
            break;
        case 4:
            mED_move_cursol_lower(editor);
            break;
        case 3:
            mED_move_cursol_upper(editor);
            break;
        case 1:
            mED_move_cursol_right(editor, 1);
            break;
        case 5:
            mED_end_edit_func(submenu, menuInfo);
            break;
        case 6:
            mED_backspace_func(editor);
            break;
        case 7:
            mED_exchange_code_func(editor);
            break;
        case 8:
            mED_input_multi_line(editor);
            break;
    }
}

void mED_edit_func_single_line(Submenu* submenu, struct_8085E9B0_unk_10088* menuInfo) {
    Editor* editor = submenu->unk_2C->editor;

    switch (editor->command) {
        case 2:
            mED_move_cursol_left(editor);
            break;
        case 1:
            mED_move_cursol_right(editor, 0);
            break;
        case 5:
            if (mED_all_space_check(submenu, editor, menuInfo)) {
                sAdo_SysTrgStart(0x1003);
            } else {
                mED_end_edit_func(submenu, menuInfo);
            }
            break;
        case 6:
            mED_backspace_func(editor);
            break;
        case 7:
            mED_exchange_code_func(editor);
            break;
        case 8:
            mED_input_single_line(editor);
            break;
    }
}

void mED_edit_func_letter_header(Submenu* submenu, struct_8085E9B0_unk_10088* menuInfo) {
    Editor* editor = submenu->unk_2C->editor;
    struct BoardOverlay* board = submenu->unk_2C->board;

    if (board->promptState != 1) {
        s32 prevLength = editor->nowStrLen;

        if (board->headerCursor == editor->cursorIdx &&
            ((board->promptState == 0 && editor->command == 1) ||
             (board->promptState == 2 && (editor->command == 2 || editor->command == 6)))) {
            board->promptState = 1;
            editor->commandProcessed = 1;
        } else {
            mED_edit_func_single_line(submenu, menuInfo);
            if (board->promptState == 0) {
                if (editor->nowStrLen < prevLength) {
                    board->headerCursor--;
                } else if (editor->nowStrLen > prevLength) {
                    board->headerCursor++;
                }
            }
        }
    }
}

void mED_move_letter_table(Editor* editor, struct BoardOverlay* board) {
    s32 section = board->page;
    s32 nextSection;
    s32 up;
    if (section == 0 && board->promptState == 1) return;
    if (editor->command == 3) {
        up = 1;
        nextSection = section - 1;
    } else {
        up = 0;
        if (editor->command != 4) return;
        nextSection = section + 1;
    }
    if (nextSection >= 0 && nextSection < 3) {
        editor->commandProcessed = 1;
        board->page = nextSection;
        board->promptState = 0;
        editor->inputLength = D_80888810_jp[nextSection];
        if (nextSection == 1) {
            editor->maxLines = 6;
            editor->inputStr = board->body;
            if (up == 1) editor->cursorIdx = -1;
            else editor->cursorIdx = 0;
        } else {
            editor->maxLines = 1;
            editor->cursorIdx = 0;
            if (nextSection == 0) editor->inputStr = board->header;
            else editor->inputStr = board->footer;
        }
        editor->nowStrLen = board->lengths[nextSection];
        if (editor->cursorIdx == -1) editor->cursorIdx = editor->nowStrLen;
    }
}

void mED_edit_func_letter(Submenu* submenu, struct_8085E9B0_unk_10088* menuInfo) {
    s32 tableKind;
    struct BoardOverlay* board;
    Editor* editor;
    tableKind = submenu->unk_2C->board->page;
    board = submenu->unk_2C->board;
    editor = submenu->unk_2C->editor;
    (*D_80888818_jp[tableKind])(submenu, menuInfo);
    board->lengths[tableKind] = editor->nowStrLen;
    if (editor->commandProcessed == 0) {
        mED_move_letter_table(editor, board);
    }
}

void mED_move_Move(Submenu* submenu, struct_mSM_move_Move_arg1* menuInfo) {
    submenu->unk_2C->moveMove(submenu, menuInfo);
}

void mED_move_Play(Submenu* submenu, struct_8085E9B0_unk_10088* menuInfo) {
    Editor* editor = submenu->unk_2C->editor;

    editor->commandProcessed = 0;
    if (submenu->unk_2C->addressOverlay != NULL && submenu->unk_2C->unk_10088[SUBMENU_PROGRAM_13].nextProc == 2) {
        editor->stickArea = 8;
        editor->stickAreaChanged = 0;
        editor->command = 0;
        editor->lastButtons = B_BUTTON;
        editor->repeatDelay = 15;
        editor->fastRepeatDelay = 13;
        editor->repeating = 0;
    } else {
        editor->cursorOpacityStep++;
        if (editor->cursorOpacityStep == 20) {
            editor->cursorOpacityStep = 0;
        }

        func_808851D8_jp(submenu);
        if (editor->keyScrollTimer > 0) {
            if (editor->stickAreaChanged && editor->stickArea != 8) {
                editor->keyScrollTimer = 0;
                while (editor->keyOffset % 5 != 0) {
                    editor->keyOffset++;
                }
                if (editor->keyOffset == D_808885B4_jp[editor->inputMode]) {
                    editor->keyOffset = 0;
                }
            } else {
                editor->keyScrollTimer--;
                if (editor->keyScrollTimer == 1) {
                    editor->keyOffset += 2;
                    if (editor->keyOffset == D_808885B4_jp[editor->inputMode]) {
                        editor->keyOffset = 0;
                    }
                }
                return;
            }
        }

        func_808857F8_jp(submenu);
        D_80888824_jp[menuInfo->unk_38](submenu, menuInfo);
        if (editor->selectedGroup == -1) {
            if (editor->groupTransition > 0) {
                editor->groupTransition--;
            }
        } else if (editor->groupTransition < 2) {
            editor->groupTransition++;
        }

        if (editor->commandProcessed) {
            mED_set_se(submenu);
            editor->exchangeCode = mED_get_exchange_code(editor);
            if (editor->command == 1 || editor->command == 2 || editor->command == 3 || editor->command == 4 ||
                editor->command == 6 || editor->command == 8) {
                editor->cursorOpacityStep = 0;
            }
        }
    }

    func_80885AEC_jp(editor, &editor->column, &editor->line, editor->cursorIdx);
}

void mED_move_End(Submenu* submenu, struct_mSM_return_func_arg1* menuInfo) {
    submenu->unk_2C->editor->column = 0;
    submenu->unk_2C->moveEnd(submenu, menuInfo);
}

extern void (*D_80888838_jp[])(Submenu*, struct_8085E9B0_unk_10088*);

void mED_editor_ovl_move(Submenu* submenu) {
    struct_8085E9B0_unk_10088* menuInfo = &submenu->unk_2C->unk_10088[SUBMENU_PROGRAM_10];

    menuInfo->unk_0C(submenu);
    D_80888838_jp[menuInfo->procStatus](submenu, menuInfo);
}

typedef struct EditorAssetBaseView {
    u8 unk_00[0x28];
    void* segmentBase;
} EditorAssetBaseView;

extern uintptr_t SegmentBaseAddress[];
extern void* D_808888A8_jp[9];
extern void* D_8088889C_jp[3];
extern void* D_8088884C_jp[2];
extern void* D_80888854_jp[2];
extern void* D_80888864_jp[2];
extern void* D_8088885C_jp[2];
extern void* D_8088886C_jp[2];
extern void* D_80888874_jp[2];
extern void* D_8088887C_jp[2];
extern void* D_80888884_jp[2];
extern void* D_8088888C_jp[2];
extern void* D_80888894_jp[2];

void func_80886A60_jp(EditorAssetBaseView* menu) {
    void** asset;
    s32 i;

    SegmentBaseAddress[12] = (uintptr_t)menu->segmentBase - K0BASE;

    asset = D_808888A8_jp;
    for (i = 0; i < 9; i++, asset++) {
        *asset = Lib_SegmentedToVirtual(*asset);
    }

    asset = D_8088889C_jp;
    for (i = 0; i < 3; i++, asset++) {
        *asset = Lib_SegmentedToVirtual(*asset);
    }

    asset = D_8088884C_jp;
    for (i = 0; i < 2; i++, asset++) {
        *asset = Lib_SegmentedToVirtual(*asset);
    }

    asset = D_80888854_jp;
    for (i = 0; i < 2; i++, asset++) {
        *asset = Lib_SegmentedToVirtual(*asset);
    }

    asset = D_80888864_jp;
    for (i = 0; i < 2; i++, asset++) {
        *asset = Lib_SegmentedToVirtual(*asset);
    }

    asset = D_8088885C_jp;
    for (i = 0; i < 2; i++, asset++) {
        *asset = Lib_SegmentedToVirtual(*asset);
    }

    asset = D_8088886C_jp;
    for (i = 0; i < 2; i++, asset++) {
        *asset = Lib_SegmentedToVirtual(*asset);
    }

    asset = D_80888874_jp;
    for (i = 0; i < 2; i++, asset++) {
        *asset = Lib_SegmentedToVirtual(*asset);
    }

    asset = D_8088887C_jp;
    for (i = 0; i < 2; i++, asset++) {
        *asset = Lib_SegmentedToVirtual(*asset);
    }

    asset = D_80888884_jp;
    for (i = 0; i < 2; i++, asset++) {
        *asset = Lib_SegmentedToVirtual(*asset);
    }

    asset = D_8088888C_jp;
    for (i = 0; i < 2; i++, asset++) {
        *asset = Lib_SegmentedToVirtual(*asset);
    }

    asset = D_80888894_jp;
    for (i = 0; i != 2; i++, asset++) {
        *asset = Lib_SegmentedToVirtual(*asset);
    }
}

s32 mED_StringsDrawCheck_forRingOut(Editor* editor) {
    if (!((editor->inputMode == 0 || editor->inputMode == 2) &&
          (editor->selectedGroup != -1 || editor->stickArea < 5))) {
        return FALSE;
    }
    return TRUE;
}

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/submenu/ovl__0078CB80/ovl__0078CB80/func_80886CC4_jp.s")

extern Color_RGBA8 D_80888934_jp[];
extern Gfx D_C016E90[];

#define mED_StringsDraw_RingSingle func_80887768_jp

void mED_StringsDraw_RingSingle(struct Game_Play* play, u8* glyph, f32 x, f32 y, f32 scale, s32 color, s32 variant) {
    Color_RGBA8* rgb = &D_80888934_jp[color];

    if (*glyph != ' ') {
        func_80090E98_jp(&play->state, glyph, 1, x, y, rgb->r, rgb->g, rgb->b, 255, 0, 0, scale, scale, 0);
    } else {
        GraphicsContext* gfx = play->state.gfxCtx;

        OPEN_POLY_OPA_DISP(gfx);
        Matrix_scale(16.0f, 16.0f, 1.0f, 0);
        Matrix_translate(x - 160.0f, -(y - 120.0f), 0.0f, 1);
        if (variant != 0) {
            Matrix_scale(scale, scale, 1.0f, 1);
        } else {
            Matrix_scale(scale * 0.75f, scale, 1.0f, 1);
        }
        Matrix_translate(7.0f, -9.0f, 0.0f, 1);
        gSPMatrix(__polyOpa++, _Matrix_to_Mtx_new(gfx), G_MTX_NOPUSH | G_MTX_LOAD | G_MTX_MODELVIEW);
        gDPSetPrimColor(__polyOpa++, 0, 255, rgb->r, rgb->g, rgb->b, 255);
        gSPDisplayList(__polyOpa++, D_C016E90);
        gSPMatrix(__polyOpa++, &Mtx_clear, G_MTX_NOPUSH | G_MTX_LOAD | G_MTX_MODELVIEW);
        CLOSE_POLY_OPA_DISP(gfx);
    }
}

extern f32 D_FLT_8088894C_jp[3][2];
extern u8 D_80888964_jp[3];

void func_8088798C_jp(struct Game_Play* play, f32 x, f32 y) {
    f32 (*pos)[2] = D_FLT_8088894C_jp;
    u8* glyph = D_80888964_jp;
    s32 i;

    for (i = 0; i != 3; i++, pos++, glyph++) {
        func_80090E98_jp(&play->state, glyph, 1, (*pos)[0] + x, (*pos)[1] - y, 225, 135, 225,
                         255, 0, 0, 0.875f, 0.875f, 0);
    }
}

extern f32 D_FLT_80888968_jp[10][2];
extern f32 D_FLT_808889B8_jp[10][2];

#define mED_StringsDraw_forRingIn func_80887A78_jp

void mED_StringsDraw_forRingIn(Editor* editor, struct Game_Play* play, f32 x, f32 y) {
    u8 glyphs[10];
    f32 (*point)[2];
    s32 i;
    s32 color;
    f32 scale;

    if (editor->keyScrollTimer == 0 || (editor->keyScrollTimer >= 2 && editor->keyScrollTimer < 3)) {
        point = D_FLT_80888968_jp;
    } else {
        point = D_FLT_808889B8_jp;
    }
    for (i = 0; i != 10; i++) {
        glyphs[i] = func_80885140_jp(editor, editor->keyOffset, i, 1);
    }
    for (i = 0; i != 10; i++, point++) {
        if ((*point)[1] > D_FLT_80888968_jp[0][1]) {
            color = 1;
            scale = 0.75f;
        } else {
            scale = 1.125f;
            if (i == editor->stickArea) {
                color = 0;
            } else {
                color = 2;
            }
        }
        mED_StringsDraw_RingSingle(play, &glyphs[i], (*point)[0] + x, (*point)[1] - y, scale, color, 1);
    }
}

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/submenu/ovl__0078CB80/ovl__0078CB80/func_80887BF4_jp.s")

void func_80887D5C_jp(Submenu* submenu, struct Game_Play* play, f32 x, f32 y) {
    s32 code = func_80885690_jp(submenu->unk_2C->editor);
    u8 glyph;

    if (code != -1) {
        glyph = code;
        mED_StringsDraw_RingSingle(play, &glyph, 239.0f + x, 182.0f - y, 1.0f, 0, 0);
    }
}

void mED_StringsDraw_ornament(Editor* editor, struct Game_Play* play, f32 x, f32 y) {
    if (editor->exchangeCode != -1) {
        u8 code;
        code = editor->exchangeCode;
        y = 120.0f - (y + 8.0f - 6.0f);
        x = x + 51.0f + 160.0f;
        func_80090E98_jp(&play->state, editor->inputStr + editor->cursorIdx - 1, 1, x + 8.0f, y,
            200, 200, 200, 255, FALSE, FALSE, 1.0f, 1.0f, FALSE);
        func_80090E98_jp(&play->state, &code, 1, x + 18.0f + 16.0f, y, 255, 255, 255,
            255, FALSE, FALSE, 1.0f, 1.0f, FALSE);
    }
}

s32 mED_StringsDrawCheck_forRingOut(Editor* editor);
void func_80887BF4_jp(Editor* editor, struct Game_Play* play, f32 x, f32 y);
void mED_StringsDraw_ornament(Editor* editor, struct Game_Play* play, f32 x, f32 y);

void func_80887F48_jp(Submenu* submenu, Editor* editor, struct Game_Play* play, f32 x, f32 y) {
    submenu->unk_2C->setCharMatrix(play->state.gfxCtx);
    if (editor->selectedGroup == -1) {
        mED_StringsDraw_forRingIn(editor, play, x, y);
    } else {
        func_8088798C_jp(play, x, y);
    }
    if (func_80886C78_jp(editor)) {
        func_80887BF4_jp(editor, play, x, y);
    }
    func_80887D5C_jp(submenu, play, x, y);
    func_80887DF0_jp(editor, play, x, y);
}

void func_80886CC4_jp(Editor* editor, GraphicsContext* gfx, f32 x, f32 y);

void mED_set_dl(Submenu* submenu, struct_8085E9B0_unk_10088* menu, struct Game_Play* play) {
    Editor* editor = submenu->unk_2C->editor;
    GraphicsContext* gfx = play->state.gfxCtx;

    SegmentBaseAddress[12] = (uintptr_t)menu->resources - K0BASE;
    OPEN_POLY_OPA_DISP(gfx);
    gSPSegment(__polyOpa++, 12, menu->resources);
    CLOSE_POLY_OPA_DISP(gfx);
    func_80886CC4_jp(editor, gfx, menu->unk_18, menu->unk_1C);
    func_80887F48_jp(submenu, editor, play, menu->unk_18, menu->unk_1C);
}

extern Gfx D_C000040[];

void mED_endCode_draw(Submenu* submenu, struct Game_Play* play, f32 x, f32 y) {
    GraphicsContext* gfx = play->state.gfxCtx;
    struct_8085E9B0_unk_10088* menuInfo = &submenu->unk_2C->unk_10088[SUBMENU_PROGRAM_10];

    Matrix_scale(16.0f, 16.0f, 1.0f, 0);
    Matrix_translate(x, y, 140.0f, 1);
    OPEN_POLY_OPA_DISP(gfx);
    gSPSegment(__polyOpa++, 12, menuInfo->resources);
    gSPMatrix(__polyOpa++, _Matrix_to_Mtx_new(gfx), G_MTX_NOPUSH | G_MTX_LOAD | G_MTX_MODELVIEW);
    gSPDisplayList(__polyOpa++, D_C000040);
    CLOSE_POLY_OPA_DISP(gfx);
}

void mED_cursol_draw(Submenu* submenu, struct Game_Play* play, f32 x, f32 y) {
    extern f32 mFont_SetMarkChar(struct Game*, u8, f32, f32, s32, s32, s32, s32, s32, f32, f32, s32);
    Editor* editor = submenu->unk_2C->editor;
    s32 alpha;
    if (editor->cursorOpacityStep >= 11) {
        alpha = 20 - editor->cursorOpacityStep;
    } else {
        alpha = editor->cursorOpacityStep;
    }
    alpha = (10 - alpha) * 255 / 10;
    mFont_SetMarkChar(&play->state, 2, x, y, 0xC3, 0x50, 0x50, alpha, FALSE, 1.0f, 1.0f, 0);
}

void mED_editor_ovl_draw(Submenu* submenu, struct Game_Play* play) {
    typedef struct EditorAddressDrawView {
        u8 unk_00[0x194];
        Gfx* displayList;
    } EditorAddressDrawView;
    struct_8085E9B0_unk_10088* menuInfo = &submenu->unk_2C->unk_10088[SUBMENU_PROGRAM_10];
    menuInfo->unk_10(submenu, play);
    mED_set_dl(submenu, menuInfo, play);
    if (menuInfo->unk_08 == 13) {
        if (((EditorAddressDrawView*)submenu->unk_2C->addressOverlay)->displayList != NULL) {
            OPEN_DISPS(play->state.gfxCtx);
            gSPDisplayList(POLY_OPA_DISP++, ((EditorAddressDrawView*)submenu->unk_2C->addressOverlay)->displayList);
            CLOSE_DISPS(play->state.gfxCtx);
        }
    }
}

void mED_editor_ovl_set_proc(Submenu* submenu) {
    struct_8085E9B0_unk_10670* control = &submenu->unk_2C->unk_10670;

    control->unk_00 = mED_editor_ovl_move;
    control->unk_04 = func_80888294_jp;
}

void mED_editor_ovl_init(Submenu* submenu) {
    struct_8085E9B0_unk_10088* menuInfo = &submenu->unk_2C->unk_10088[SUBMENU_PROGRAM_10];

    submenu->unk_2C->moveChgBase((struct_mSM_move_chg_base_arg0*)menuInfo, 7);
    if (menuInfo->unk_38 == 4 || menuInfo->unk_38 == 3 || menuInfo->unk_38 == 1) {
        sAdo_SysTrgStart(0x59);
    }
}

/* Native mED_editor_ovl_construct role; assembly until exact C is recovered. */
void mED_editor_ovl_construct(Submenu* submenu) {
    extern Editor B_80888AF0_jp;
    extern struct_func_8085D43C_jp_arg2 D_80888A8C_jp;
    extern void mED_cursol_draw(Submenu*, struct Game_Play*, f32, f32);
    struct_8085E9B0* overlay = submenu->unk_2C;
    struct_8085E9B0_unk_10088* menuInfo = &overlay->unk_10088[SUBMENU_PROGRAM_10];
    if (overlay->editor == NULL) {
        submenu->unk_2C->unk_106CC(submenu, &menuInfo->resources, &D_80888A8C_jp);
        overlay->editor = &B_80888AF0_jp;
        func_80886A60_jp((EditorAssetBaseView*)menuInfo);
    }
    mED_init(submenu, menuInfo);
    mED_editor_ovl_init(submenu);
    mED_editor_ovl_set_proc(submenu);
    submenu->unk_2C->editor->drawEditorCursor = mED_endCode_draw;
    submenu->unk_2C->editor->drawNameCursor = func_808881C0_jp;
}

void mED_editor_ovl_destruct(Submenu* submenu) {
    submenu->unk_2C->editor = NULL;
}
