#ifndef C_6B3DC0_H
#define C_6B3DC0_H

#include "ultra64.h"
#include "unk.h"
#include "z64math.h"
#include "color.h"

struct GraphicsContext;
struct Game;

/* Native counterparts of GameCube mFontChar and mFontSentence. */
typedef struct FontChar {
    /* 0x00 */ u8* str;
    /* 0x04 */ u8 size;
    /* 0x05 */ u8 flags;
    /* 0x08 */ xy_t pos;
    /* 0x10 */ xy_t scale;
    /* 0x18 */ xy_t invScale;
    /* 0x20 */ xy_t totalScale;
    /* 0x28 */ xy_t totalInvScale;
    /* 0x30 */ f32 lineOffset;
    /* 0x34 */ Color_RGBA8 color;
    /* 0x38 */ u8 colorCtr;
    /* 0x3C */ f32 width;
} FontChar; // size = 0x40

typedef struct FontSentence {
    /* 0x00 */ u8* str;
    /* 0x04 */ s32 len;
    /* 0x08 */ u32 flags;
    /* 0x0C */ xy_t pos;
    /* 0x14 */ s32 lineType;
    /* 0x18 */ Color_RGBA8 color;
    /* 0x1C */ xy_t scale;
    /* 0x24 */ xy_t invScale;
    /* 0x2C */ s32 idx;
    /* 0x30 */ f32 yOffset;
    /* 0x34 */ f32 width;
    /* 0x38 */ f32 lineScale;
    /* 0x3C */ f32 invLineScale;
    /* 0x40 */ s32 voicePos;
    /* 0x44 */ s16 voiceCharacterId;
    /* 0x46 */ u8 voiceIdx;
    /* 0x48 */ FontChar character;
} FontSentence; // size = 0x88

typedef void (*FontCharControl)(FontChar*, Gfx**);
typedef void (*FontSentenceControl)(FontSentence*, Gfx**);

s32 func_80090120_jp(void);
void func_80090130_jp(s32 arg0);
f32 func_80090140_jp(s32 code);
// void func_80090178_jp();
// void func_80090188_jp();
s32 func_8009028C_jp(s32 code, s32 cut);
s32 mFont_GetStringWidth(char*, s32, s32);
s32 func_8009034C_jp(u8* str);
s32 func_800903A8_jp(char* str, s32 index);
s32 func_800903CC_jp(s32 code);
// void func_800903E4_jp();
// void func_8009040C_jp();
// void func_80090470_jp();
// void func_800904B8_jp();
// void func_80090504_jp();
// void func_80090564_jp();
// void func_800905D4_jp();
// void func_80090648_jp();
// void func_8009069C_jp();
// void func_80090848_jp();
// void func_8009087C_jp();
// void func_80090CC0_jp();
f32 mFont_SetLineStrings_AndSpace(struct Game*, char*, s32, f32 x, f32 y, s32, s32, s32, s32, s32, s32, s32, f32, f32,s32);
f32 func_80090E98_jp(struct Game* game, u8* str, s32 len, f32 x, f32 y, s32 r, s32 g,
                     s32 b, s32 a, s32 revert, s32 cut, f32 sx, f32 sy, s32 mode);
void mFont_SetMatrix(struct GraphicsContext* gfxCtx, s32 type);
void mFont_UnSetMatrix(struct GraphicsContext* gfxCtx, s32 type);
void func_80091074_jp(struct GraphicsContext* gfxCtx);
// void func_80091094_jp();
// void func_80091104_jp();
// void func_8009113C_jp();
// void func_800911E8_jp();
// void func_800913D4_jp();
// void func_80091470_jp();
// void func_800914FC_jp();
// void func_80091554_jp();
// void func_800915A4_jp();
// void func_800915D8_jp();
// void func_8009167C_jp();
// void func_800917C8_jp();
// void func_800918A8_jp();
// void func_800918E8_jp();
// void func_80091900_jp();
// void func_8009193C_jp();
// void func_80091980_jp();
// void func_800919D0_jp();
// void func_80091A18_jp();
// void func_80091AB0_jp();
// void func_80091C00_jp();
// void func_80091C98_jp();
// void func_80091DFC_jp();
// void func_80091E0C_jp();
// void func_80091E90_jp();
// void func_80091EC4_jp();
// void func_80091F98_jp();
// void func_80091FCC_jp();
// void func_80092000_jp();
// void func_80092034_jp();
f32 mFont_SetMarkChar(struct Game*, u8, f32, f32, s32, s32, s32, s32, s32, f32, f32, s32);
// void func_80092440_jp();
// void func_80092468_jp();
void func_800924CC_jp(UNK_PTR arg0, OSMesgQueue arg1[], UNK_PTR arg2);
// void func_80092538_jp();
s32 mFont_UnintToString(char*, u32, s32, s32, s32);

#endif
