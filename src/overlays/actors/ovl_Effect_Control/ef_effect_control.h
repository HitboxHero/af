#ifndef EF_EFFECT_CONTROL_H
#define EF_EFFECT_CONTROL_H

#include "ultra64.h"
#include "m_actor.h"
#include "unk.h"

// The original N64 controller has 80 0x58-byte effect records.
typedef struct EffectInstance {
    s16 timer;
    s16 name;
    s16 prog_idx;
    s16 arg0;
    s16 arg1;
    s16 unk_0A;
    u16 item_name;
    u8 prio;
    u8 state;
    xyz_t position;
    xyz_t velocity;
    xyz_t acceleration;
    xyz_t scale;
    xyz_t offset;
    s16 specific[6];
} EffectInstance; // size = 0x58

struct Game_Play;
struct Effect_Control;

typedef void (*Effect_ControlActionFunc)(struct Effect_Control*, struct Game_Play*);

typedef struct Effect_Control {
    /* 0x000 */ Actor actor;
    /* 0x174 */ UNK_TYPE1 unk_174[0x48];
} Effect_Control; // size = 0x1BC

#endif
