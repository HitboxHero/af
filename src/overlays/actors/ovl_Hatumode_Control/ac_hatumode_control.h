#ifndef AC_HATUMODE_CONTROL_H
#define AC_HATUMODE_CONTROL_H

#include "ultra64.h"
#include "m_actor.h"
#include "overlays/actors/ovl_Hatumode_Npc0/ac_hatumode_npc0.h"
#include "unk.h"

struct Game_Play;
struct Hatumode_Control;

typedef void (*Hatumode_ControlActionFunc)(struct Hatumode_Control*, struct Game_Play*);

typedef struct Hatumode_Control {
    /* 0x000 */ Actor actor;
    /* 0x174 */ HatumodeClip clip;
    /* 0x188 */ Hatumode_ControlActionFunc move_proc;
} Hatumode_Control; // size = 0x18C

#endif
