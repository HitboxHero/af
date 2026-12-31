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
    /* 0x174 */ Actor* child;
    /* 0x178 */ ClObjPipe collider;
    /* 0x194 */ f32 unk194;
    /* 0x198 */ MtxF mtxf;
    /* 0x1D8 */ s16 action;
    /* 0x1DA */ u8 unk_1DA[2];
    /* 0x1DC */ xyz_t parabolaVec[2];
    /* 0x1F4 */ xyz_t parabolaAcc[2];
    /* 0x20C */ f32 range;
    /* 0x210 */ void (*setValue)(struct Uki*, const xyz_t*, const xyz_t*, s32, s32);
    /* 0x214 */ u16 (*getFishType)(struct Uki*);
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
    /* 0x264 */ s16 castTimer;
    s16 touchTimer;
    /* 0x268 */ xyz_t floatPos;
    /* 0x274 */ xyz_t fishPos;
    /* 0x280 */ s16 angleX;
    /* 0x282 */ s16 angleY;
    /* 0x284 */ s16 angleZ;
    /* 0x286 */ s16 oscillationPhase;
    /* 0x288 */ s32 fishCommand;
    /* 0x28C */ s32 fishStatus;
    /* 0x290 */ s32 fishType;
    /* 0x294 */ f32 fishScale;
    /* 0x298 */ s32 color[3];
    /* 0x2A4 */ u8 unk_2A4[0xC];
    /* 0x2B0 */ f32 unk_2B0;
    /* 0x2B4 */ u8 coastFlag;
    /* 0x2B5 */ u8 unk2B5;
    /* 0x2B6 */ u8 unk_2B6[2];
} Uki; // size = 0x2B8

#endif
