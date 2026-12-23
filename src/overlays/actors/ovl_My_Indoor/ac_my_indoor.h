#ifndef AC_MY_INDOOR_H
#define AC_MY_INDOOR_H

#include "ultra64.h"
#include "m_actor.h"
#include "m_clip.h"
#include "unk.h"

struct Game_Play;
struct My_Indoor;

typedef void (*My_IndoorActionFunc)(struct My_Indoor*, struct Game_Play*);


typedef struct My_Indoor {
    /* 0x000 */ Actor actor;
    /* 0x174 */ s16 floorIdx, wallIdx, floorBank, wallBank;
    /* 0x17C */ void* modelData;
    /* 0x180 */ void* floorData[2];
    /* 0x188 */ void* wallData[2];
    /* 0x190 */ Clip_unk_09C clip;
    /* 0x1A4 */ s16 roomKind;
    u8 unk_1A6[2];
    /* 0x1A8 */ s32 wallPending;
    /* 0x1AC */ u16 wallItem;
    u8 unk_1AE[2];
    /* 0x1B0 */ s32 floorPending;
    /* 0x1B4 */ u16 floorItem;
    u8 unk_1B6[2];
} My_Indoor; // size = 0x1B8

#endif
