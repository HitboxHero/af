#ifndef BG_XMAS_ITEM_H
#define BG_XMAS_ITEM_H

#include "ultra64.h"
#include "m_actor.h"
#include "unk.h"

struct Game_Play;
struct BgXmasItem;

typedef void (*BgXmasItemActionFunc)(struct BgXmasItem*, struct Game_Play*);

typedef struct BgXmasItem {
    /* 0x00000 */ Actor actor;
    /* 0x00174 */ UNK_TYPE1 unk_00174[0x1210];
    /* 0x01384 */ u8 itemData[0x2B34];
} BgXmasItem; // size = 0x13EB8

#endif
