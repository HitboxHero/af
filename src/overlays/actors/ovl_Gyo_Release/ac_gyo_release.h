#ifndef AC_GYO_RELEASE_H
#define AC_GYO_RELEASE_H

#include "ultra64.h"
#include "m_actor.h"
#include "overlays/actors/ovl_Gyoei/ac_gyoei.h"
#include "unk.h"

struct Game_Play;
struct Gyo_Release;

typedef void (*Gyo_ReleaseActionFunc)(struct Gyo_Release*, struct Game_Play*);

typedef struct Gyo_Release {
    /* 0x000 */ Actor actor;
    /* 0x174 */ Gyoei* gyoei;
    /* 0x178 */ s32 fishType;
    /* 0x17C */ s16 sizeType;
    /* 0x17E */ u8 unk_17E[2];
    /* 0x180 */ s32 animeFrame;
    /* 0x184 */ s32 segmentIndex;
    /* 0x188 */ u8* segment;
    /* 0x18C */ ClObjPipe collider;
    /* 0x1A8 */ s16 angleXZ, angleY, angleYAdd, timer;
    /* 0x1B0 */ f32 bounceSpeed, shadowScale;
    /* 0x1B8 */ u8 exists, bounceFlag;
    /* 0x1BA */ u8 unk_1BA[2];
} Gyo_Release; // size = 0x1BC

#endif
