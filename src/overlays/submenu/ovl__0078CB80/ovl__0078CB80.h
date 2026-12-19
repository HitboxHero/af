#ifndef OVL__0078CB80_H
#define OVL__0078CB80_H

#include "ultra64.h"
#include "unk.h"

struct Submenu;
struct Game_Play;

typedef struct Editor {
    /* 0x00 */ u8 stickArea;
    /* 0x01 */ u8 prevStickArea;
    /* 0x02 */ u8 stickAreaChanged;
    /* 0x03 */ u8 keyScrollTimer;
    /* 0x04 */ u8 inputMode;
    /* 0x05 */ u8 keyOffset;
    /* 0x06 */ s16 selectedGroup;
    /* 0x08 */ u32 lastButtons;
    /* 0x0C */ s16 cursorOpacityStep;
    /* 0x0E */ u8 repeating;
    /* 0x0F */ u8 fastRepeatDelay;
    /* 0x10 */ u8 repeatDelay;
    /* 0x11 */ u8 command;
    /* 0x12 */ u8 unk_12;
    /* 0x13 */ u8 nowCode;
    /* 0x14 */ u8 groupTransition;
    /* 0x15 */ u8 commandProcessed;
    /* 0x16 */ s16 cursorIdx;
    /* 0x18 */ s16 inputLength;
    /* 0x1A */ s16 maxLines;
    /* 0x1C */ s16 nowStrLen;
    /* 0x1E */ s16 exchangeCode;
    /* 0x20 */ s16 column;
    /* 0x22 */ s16 line;
    /* 0x24 */ u8* inputStr;
    /* 0x28 */ void (*drawEditorCursor)(struct Submenu*, struct Game_Play*, f32, f32);
    /* 0x2C */ void (*drawNameCursor)(struct Submenu*, struct Game_Play*, f32, f32);
} Editor;

void func_808883F8_jp(struct Submenu* submenu);
void func_808884E4_jp(struct Submenu* submenu);
void func_80888354_jp(struct Submenu* submenu);

#endif
