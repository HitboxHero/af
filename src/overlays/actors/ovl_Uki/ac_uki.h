#ifndef AC_UKI_H
#define AC_UKI_H

#include "ultra64.h"
#include "m_actor.h"
#include "m_collision_obj.h"
#include "unk.h"

struct Game_Play;
struct Uki;

typedef void (*UkiActionFunc)(struct Uki*, struct Game_Play*);

typedef struct Uki {
    /* 0x000 */ Actor actor;
    /* 0x174 */ UNK_TYPE1 unk_174[0x4];
    /* 0x178 */ ClObjPipe collider;
    /* 0x194 */ u8 unk_194[0x44];
    /* 0x1D8 */ s16 action;
    /* 0x1DA */ u8 unk_1DA[0x3E];
    /* 0x218 */ xyz_t rightHandPos;
    /* 0x224 */ xyz_t handSpeed;
    /* 0x230 */ s32 handYawSpeed;
    /* 0x234 */ s32 command;
    /* 0x238 */ s32 status;
    /* 0x23C */ xyz_t castGoalPoint;
    /* 0x248 */ u8 unk_248[0xC];
    /* 0x254 */ xyz_t leftHandPos;
    /* 0x260 */ u8 unk_260;
    /* 0x261 */ u8 splashFlag;
    /* 0x262 */ s16 frameTimer;
    /* 0x264 */ u8 unk_264[4];
    /* 0x268 */ xyz_t floatPos;
    /* 0x274 */ u8 unk_274[0x14];
    /* 0x288 */ s32 fishCommand;
    /* 0x28C */ s32 fishStatus;
    /* 0x290 */ s32 fishType;
    /* 0x294 */ u8 unk_294[0x24];
} Uki; // size = 0x2B8

#endif
