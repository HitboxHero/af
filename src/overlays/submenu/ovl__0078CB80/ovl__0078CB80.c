#include "ovl__0078CB80.h"

typedef struct Editor {
    /* 0x00 */ u8 unk_00[0x13];
    /* 0x13 */ u8 nowCode;
    /* 0x14 */ u8 unk_14;
    /* 0x15 */ u8 commandProcessed;
    /* 0x16 */ s16 cursorIdx;
    /* 0x18 */ s16 inputLength;
    /* 0x1A */ s16 maxLines;
    /* 0x1C */ s16 nowStrLen;
    /* 0x1E */ s16 exchangeCode;
    /* 0x20 */ s16 column;
    /* 0x22 */ s16 line;
    /* 0x24 */ u8* inputStr;
} Editor;

extern u8 D_80888710_jp[];

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/submenu/ovl__0078CB80/ovl__0078CB80/func_80885140_jp.s")

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/submenu/ovl__0078CB80/ovl__0078CB80/func_808851D8_jp.s")

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/submenu/ovl__0078CB80/ovl__0078CB80/func_8088537C_jp.s")

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/submenu/ovl__0078CB80/ovl__0078CB80/func_808854CC_jp.s")

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/submenu/ovl__0078CB80/ovl__0078CB80/func_80885530_jp.s")

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/submenu/ovl__0078CB80/ovl__0078CB80/func_808855DC_jp.s")

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/submenu/ovl__0078CB80/ovl__0078CB80/func_80885608_jp.s")

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/submenu/ovl__0078CB80/ovl__0078CB80/func_80885690_jp.s")

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/submenu/ovl__0078CB80/ovl__0078CB80/func_80885708_jp.s")

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/submenu/ovl__0078CB80/ovl__0078CB80/func_80885760_jp.s")

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/submenu/ovl__0078CB80/ovl__0078CB80/func_808857F8_jp.s")

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/submenu/ovl__0078CB80/ovl__0078CB80/func_8088587C_jp.s")

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/submenu/ovl__0078CB80/ovl__0078CB80/func_8088596C_jp.s")

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/submenu/ovl__0078CB80/ovl__0078CB80/func_80885A74_jp.s")

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/submenu/ovl__0078CB80/ovl__0078CB80/func_80885AEC_jp.s")

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/submenu/ovl__0078CB80/ovl__0078CB80/func_80885CBC_jp.s")

void func_80885D2C_jp(Editor* editor) {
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

void func_80885D94_jp(Editor* editor) {
    if (editor->nowCode != 0xCD && editor->nowStrLen != editor->inputLength) {
        func_80885D2C_jp(editor);
    }
}

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/submenu/ovl__0078CB80/ovl__0078CB80/func_80885DD4_jp.s")

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/submenu/ovl__0078CB80/ovl__0078CB80/func_80885EC8_jp.s")

void func_80885F4C_jp(Editor* editor) {
    if (editor->cursorIdx > 0) {
        editor->cursorIdx--;
        editor->commandProcessed = 1;
    }
}

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/submenu/ovl__0078CB80/ovl__0078CB80/func_80885F6C_jp.s")

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/submenu/ovl__0078CB80/ovl__0078CB80/func_80885FCC_jp.s")

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/submenu/ovl__0078CB80/ovl__0078CB80/func_808860A0_jp.s")

void func_808860FC_jp(Editor* editor) {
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

s32 func_80886168_jp(Editor* editor) {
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

s32 func_808861AC_jp(Editor* editor) {
    if (editor->exchangeCode != -1) {
        editor->commandProcessed = 1;
        editor->inputStr[editor->cursorIdx - 1] = editor->exchangeCode;
    }

    return editor->commandProcessed;
}

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/submenu/ovl__0078CB80/ovl__0078CB80/func_808861E0_jp.s")

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/submenu/ovl__0078CB80/ovl__0078CB80/func_808862EC_jp.s")

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/submenu/ovl__0078CB80/ovl__0078CB80/func_808863B8_jp.s")

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/submenu/ovl__0078CB80/ovl__0078CB80/func_80886490_jp.s")

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/submenu/ovl__0078CB80/ovl__0078CB80/func_80886588_jp.s")

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/submenu/ovl__0078CB80/ovl__0078CB80/func_80886674_jp.s")

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/submenu/ovl__0078CB80/ovl__0078CB80/func_808866F4_jp.s")

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/submenu/ovl__0078CB80/ovl__0078CB80/func_80886724_jp.s")

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/submenu/ovl__0078CB80/ovl__0078CB80/func_808869C0_jp.s")

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/submenu/ovl__0078CB80/ovl__0078CB80/func_80886A00_jp.s")

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/submenu/ovl__0078CB80/ovl__0078CB80/func_80886A60_jp.s")

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/submenu/ovl__0078CB80/ovl__0078CB80/func_80886C78_jp.s")

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/submenu/ovl__0078CB80/ovl__0078CB80/func_80886CC4_jp.s")

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/submenu/ovl__0078CB80/ovl__0078CB80/func_80887768_jp.s")

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/submenu/ovl__0078CB80/ovl__0078CB80/func_8088798C_jp.s")

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/submenu/ovl__0078CB80/ovl__0078CB80/func_80887A78_jp.s")

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/submenu/ovl__0078CB80/ovl__0078CB80/func_80887BF4_jp.s")

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/submenu/ovl__0078CB80/ovl__0078CB80/func_80887D5C_jp.s")

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/submenu/ovl__0078CB80/ovl__0078CB80/func_80887DF0_jp.s")

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/submenu/ovl__0078CB80/ovl__0078CB80/func_80887F48_jp.s")

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/submenu/ovl__0078CB80/ovl__0078CB80/func_80888024_jp.s")

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/submenu/ovl__0078CB80/ovl__0078CB80/func_808880E4_jp.s")

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/submenu/ovl__0078CB80/ovl__0078CB80/func_808881C0_jp.s")

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/submenu/ovl__0078CB80/ovl__0078CB80/func_80888294_jp.s")

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/submenu/ovl__0078CB80/ovl__0078CB80/func_80888354_jp.s")

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/submenu/ovl__0078CB80/ovl__0078CB80/func_80888384_jp.s")

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/submenu/ovl__0078CB80/ovl__0078CB80/func_808883F8_jp.s")

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/submenu/ovl__0078CB80/ovl__0078CB80/func_808884E4_jp.s")
