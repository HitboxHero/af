#ifndef AC_PSNOWMAN_H
#define AC_PSNOWMAN_H

#include "ultra64.h"
#include "m_actor.h"
#include "unk.h"

struct Game_Play;
struct Psnowman;

typedef void (*PsnowmanActionFunc)(struct Psnowman*, struct Game_Play*);

typedef struct Psnowman {
    /* 0x000 */ Actor actor;
    /* 0x174 */ UNK_TYPE1 unk_174[4];
    /* 0x178 */ s32 messageNum;
    /* 0x17C */ UNK_TYPE1 unk_17C[0x1C];
} Psnowman; // size = 0x198

#endif
