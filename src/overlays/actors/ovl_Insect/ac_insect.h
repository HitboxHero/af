#ifndef AC_INSECT_H
#define AC_INSECT_H

#include "ultra64.h"
#include "m_actor.h"
#include "m_collision_obj.h"
#include "m_lights.h"
#include "unk.h"

struct Game_Play;
struct Insect;

typedef void (*InsectActionFunc)(struct Insect*, struct Game_Play*);

typedef struct InsectSlot {
    /* 0x000 */ Actor actor;
    /* 0x174 */ u8 unk_174[0x54];
    /* 0x1C8 */ s32 active;
    /* 0x1CC */ s32 type;
    /* 0x1D0 */ u8 unk_1D0[0x18];
    /* 0x1E8 */ f32 speedStep;
    /* 0x1EC */ f32 targetSpeed;
    /* 0x1F0 */ u8 unk_1F0[4];
    /* 0x1F4 */ f32 patience;
    /* 0x1F8 */ ClObjPipe collider;
    /* 0x214 */ f32 collisionRadius;
    /* 0x218 */ s32 collisionMode;
    /* 0x21C */ u8 unk_21C[0x38];
    /* 0x254 */ void* bank;
    /* 0x258 */ u8 unk_258[0x1C];
    /* 0x274 */ LightNode* light;
    /* 0x278 */ s32 hasLight;
    /* 0x27C */ u8 unk_27C[4];
} InsectSlot;

typedef struct Insect {
    /* 0x000 */ Actor actor;
    /* 0x174 */ InsectSlot slots[3];
    /* 0x8F4 */ s32 objectBank;
} Insect; // size = 0x8F8

#endif
