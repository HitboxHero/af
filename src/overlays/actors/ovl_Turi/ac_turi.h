#ifndef AC_TURI_H
#define AC_TURI_H

#include "ultra64.h"
#include "m_actor.h"
#include "unk.h"
#include "overlays/actors/ovl_Structure/ac_structure.h"

struct Game_Play;
struct Turi;

typedef void (*TuriActionFunc)(struct Turi*, struct Game_Play*);

typedef struct Turi {
    StructureActor structureActor;
} Turi; // size = 0x2D8

typedef struct AnglerFishClip {
    s32 (*getMessage)(u16);
    void (*randomTopSize)(void);
    void (*setTopName)(void);
    s32 (*fishRandomSize)(s32);
} AnglerFishClip;

#endif
