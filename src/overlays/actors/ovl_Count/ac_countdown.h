#ifndef AC_COUNTDOWN_H
#define AC_COUNTDOWN_H

#include "ultra64.h"
#include "m_actor.h"
#include "unk.h"
#include "overlays/actors/ovl_Structure/ac_structure.h"

struct Game_Play;
struct Count;

typedef void (*CountActionFunc)(struct Count*, struct Game_Play*);

typedef struct Count {
    StructureActor structureActor;
} Count; // size = 0x2D8

typedef struct CountdownClip {
    void (*animePlayProc)(void);
    s32 animePlayFlag;
} CountdownClip;

#endif
