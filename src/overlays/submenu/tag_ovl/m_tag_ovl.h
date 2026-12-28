#ifndef tag_ovl_H
#define tag_ovl_H

#include "ultra64.h"
#include "unk.h"
#include "m_mail.h"

struct Submenu;
struct HandOverlay;
struct struct_8085E9B0_unk_10088;

typedef struct TagInfo {
    /* 0x00 */ u8 type;
    /* 0x01 */ u8 arrowDir;
    /* 0x02 */ u8 str2Type;
    /* 0x03 */ u8 flags;
    /* 0x04 */ f32 unk_04[2];
    /* 0x0C */ f32 basePos[2];
    /* 0x14 */ f32 bodyScale[2];
    /* 0x1C */ f32 arrowScale[2];
    /* 0x24 */ f32 bodyOffset[2];
    /* 0x2C */ f32 textOffset[2];
    /* 0x34 */ s32 table;
    /* 0x38 */ s32 col;
    /* 0x3C */ s32 row;
    /* 0x40 */ f32 scale;
    /* 0x44 */ u8 str0[10];
    /* 0x4E */ u8 str1[6];
} TagInfo; // size = 0x54

typedef struct TagOverlay {
    /* 0x000 */ s32 selectedTag;
    /* 0x004 */ s32 returnTag;
    /* 0x008 */ TagInfo tags[3];
    /* 0x104 */ void (*setHandPos)(struct Submenu*, f32*, s32, s32);
    /* 0x108 */ void (*unk_108)(struct Submenu*, struct struct_8085E9B0_unk_10088*);
    /* 0x10C */ void (*initItemWindow)(struct Submenu*);
    /* 0x110 */ void (*changeTag)(struct Submenu*, s32, s32, f32, f32, s32);
    /* 0x114 */ Mail_c* (*getMail)(struct Submenu*, struct HandOverlay*);
    /* 0x118 */ s32 (*getTableIndex)(TagInfo*);
    /* 0x11C */ s16 itemNameWaitTime;
    /* 0x11E */ u8 unk_11E[2];
} TagOverlay; // size = 0x120

typedef struct NativeMailboxTagState {
    u8 openFlag;
    u8 unk1;
    u8 displayFlag;
} NativeMailboxTagState;

typedef struct TagListView {
    u8 names[16][18];
    u8 occupiedBlocks[16][3];
    u8 freeBlocks[3];
    s8 entry[0x10];
    u8 count;
    u8 freeEntries;
    u8 top;
    u8 pulseFrame;
    u8 pulseAlpha;
} TagListView;

typedef struct TagCPMailView {
    u8 unk_000[2];
    u8 folderNames[8][10];
    Mail_c cardMail[160];
    u8 unk_66D2[0x2E];
    Mail_c pendingMail[10];
    u8 page;
    u8 unk_6D69[7];
    s16 pageMoveTimer;
    u8 nextPage;
    u8 pendingChanged;
} TagCPMailView;

typedef struct NativeHaniwaTagState {
    s32 currentMessage;
    s32 messageType, table, col, timer;
    s32 messageCounter;
    s32 messagePrice;
    s32 price;
    u8 messageText[0xC];
    void (*messageProc)(struct Submenu*, TagInfo*, s32);
} NativeHaniwaTagState;

void mTG_tag_ovl_construct(struct Submenu* submenu);
void mTG_tag_ovl_destruct(struct Submenu* submenu);

#endif
