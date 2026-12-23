#ifndef AC_GYO_KAGE_H
#define AC_GYO_KAGE_H

#include "ultra64.h"
#include "m_actor.h"
#include "overlays/actors/ovl_Gyoei/ac_gyoei.h"
#include "unk.h"

struct Game_Play;
struct Gyo_Kage;

typedef void (*Gyo_KageActionFunc)(struct Gyo_Kage*, struct Game_Play*);

typedef struct Gyo_Kage {
    /* 0x000 */ Actor actor;
    /* 0x174 */ Gyoei* gyoei;
    /* 0x178 */ u8 unk_178[4];
    /* 0x17C */ u8* segment;
    /* 0x180 */ ClObjPipe collider;
    /* 0x19C */ s32 timer;
    /* 0x1A0 */ s16 animeFrame;
    /* 0x1A2 */ u8 exists, turnFlag;
    /* 0x1A4 */ s32 alpha;
    /* 0x1A8 */ s32 bankIndex;
} Gyo_Kage; // size = 0x1AC

#endif
