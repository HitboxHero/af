#define aHC_DrawClock func_80A912A8_jp
#include "gfx.h"
#include "sys_matrix.h"
#include "code_variables.h"
#include "m_lib.h"
#include "unknown_structs.h"
#include "ac_house_clock.h"
#include "m_actor_dlftbls.h"
#include "m_object.h"
#include "m_malloc.h"
#include "m_std_dma.h"
#include "m_common_data.h"
#include "m_rcp.h"
#include "c_keyframe.h"
#include "overlays/gamestates/ovl_play/m_play.h"
typedef struct HouseClockPosition {
    s32 scene;
    xyz_t position;
} HouseClockPosition;

typedef struct HouseClockDrawInfo {
    BaseSkeletonR* skeleton;
    BaseAnimationR* animation;
    s16 hourJoint;
    s16 minuteJoint;
    Gfx* hourModel;
    Gfx* minuteModel;
    s16 envMapType;
} HouseClockDrawInfo;

extern HouseClockPosition D_80A91630_jp[];
extern HouseClockDrawInfo D_80A91588_jp[];

void House_Clock_Actor_ct(Actor* thisx, Game_Play* game_play);
void House_Clock_Actor_dt(Actor* thisx, Game_Play* game_play);
void House_Clock_Actor_move(Actor* thisx, Game_Play* game_play);
void House_Clock_Actor_draw(Actor* thisx, Game_Play* game_play);

#if 0
ActorProfile House_Clock_Profile = {
    /* */ ACTOR_HOUSE_CLOCK,
    /* */ ACTOR_PART_5,
    /* */ ACTOR_FLAG_10 | ACTOR_FLAG_20,
    /* */ 0x0000,
    /* */ GAMEPLAY_KEEP,
    /* */ sizeof(House_Clock),
    /* */ House_Clock_Actor_ct,
    /* */ House_Clock_Actor_dt,
    /* */ House_Clock_Actor_move,
    /* */ House_Clock_Actor_draw,
    /* */ NULL,
};
#endif

void func_80A90B70_jp(Actor* thisx UNUSED, Game_Play* game_play UNUSED) {
}

void func_80A90B80_jp(Actor* thisx UNUSED, Game_Play* game_play UNUSED) {
}

s32 func_80A90B90_jp(Actor* thisx) {
    House_Clock* clock = (House_Clock*)thisx;
    s32 scene = common_data.save.sceneNo;
    s32 i;

    clock->clock.clockIndex = 0;

    for (i = 0; i < 7; i++) {
        if (scene == D_80A91630_jp[i].scene) {
            clock->clock.clockIndex = i;
            clock->clock.position =
                D_80A91630_jp[clock->clock.clockIndex].position;
            return TRUE;
        }
    }

    thisx->update = func_80A90B80_jp;
    thisx->draw = func_80A90B80_jp;
    thisx->dt = func_80A90B80_jp;

    return FALSE;
}

s32 func_80A90CAC_jp(s16 index) {
    extern uintptr_t D_80A91550_jp[][2];

    return D_80A91550_jp[index][1] - D_80A91550_jp[index][0] - 8;
}

uintptr_t func_80A90CE0_jp(s16 index) {
    extern uintptr_t D_80A91550_jp[][2];
    extern u8 D_6000000[];

    return D_80A91550_jp[index][0] - (uintptr_t)D_6000000 + 8;
}

uintptr_t func_80A90D14_jp(s16 index) {
    extern uintptr_t func_80A90CE0_jp(s16);
    extern u8 D_13EC000[];

    return func_80A90CE0_jp(index) + (uintptr_t)D_13EC000;
}

/* Native clock-object DMA allocation; no GameCube equivalent needed. */
s32 func_80A90D4C_jp(Actor* thisx) {
    House_Clock* actor = (House_Clock*)thisx;
    HouseClockData* clock = &actor->clock;
    s16 idx = clock->clockIndex;
    s32 size = func_80A90CAC_jp(idx);
    RomOffset start;
    uintptr_t rom = func_80A90D14_jp(idx);
    start = rom;
    clock->bank = zelda_malloc(size);
    if (clock->bank != NULL) {
        DmaMgr_RequestSyncDebug(clock->bank, start, size, "../ac_house_clock.c", 0x10C);
        return TRUE;
    }
    return FALSE;
}

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/actors/ovl_House_Clock/ac_house_clock/func_80A90DCC_jp.s")

void House_Clock_Actor_ct(Actor* thisx, Game_Play* game_play UNUSED) {
    extern s32 func_80A90B90_jp(Actor*);
    extern s32 func_80A90D4C_jp(Actor*);
    extern void func_80A90DCC_jp(Actor*);
    House_Clock* clock = (House_Clock*)thisx;

    if (func_80A90B90_jp(thisx)) {
        func_80A90D4C_jp(thisx);
        func_80A90DCC_jp(thisx);
        clock->clock.position = D_80A91630_jp[clock->clock.clockIndex].position;
        if (*(s32*)((u8*)&common_data + 0x10AA4) == 3) {
            thisx->draw = func_80A90B70_jp;
        }
    }
}

void House_Clock_Actor_dt(Actor* thisx, Game_Play* game_play UNUSED) {
    House_Clock* clock = (House_Clock*)thisx;

    if (clock->clock.bank != NULL) {
        zelda_free(clock->clock.bank);
    }
}

void func_80A90F80_jp(Actor* thisx, Game_Play* game_play) {
    House_Clock* clock = (House_Clock*)thisx;

    switch (D_80A91588_jp[clock->clock.clockIndex].envMapType) {
        case 1:
            _texture_z_light_fog_prim(game_play->state.gfxCtx);
            Setpos_HiliteReflect_init(&clock->clock.position, game_play);
            break;
        case 2:
            _texture_z_light_fog_prim_xlu(game_play->state.gfxCtx);
            Setpos_HiliteReflect_xlu_init(&clock->clock.position, game_play);
            break;
    }
}

s32 func_80A9101C_jp(Game_Play* play UNUSED,
                     SkeletonInfoR* skeleton UNUSED,
                     s32 jointIndex,
                     Gfx** dlist,
                     u8* displayBufferFlag UNUSED,
                     void* arg,
                     s_xyz* rotation UNUSED,
                     xyz_t* translation UNUSED) {
    House_Clock* clock = (House_Clock*)arg;
    s16 idx = clock->clock.clockIndex;
    HouseClockDrawInfo* info = &D_80A91588_jp[idx];

    if (jointIndex == info->hourJoint ||
        jointIndex == info->minuteJoint) {
        *dlist = NULL;
    }

    return TRUE;
}

extern xyz_t D_80A916C4_jp;

s32 func_80A9106C_jp(Game_Play* play,
                     SkeletonInfoR* skeleton UNUSED,
                     s32 jointIndex,
                     Gfx** dlist UNUSED,
                     u8* displayBufferFlag UNUSED,
                     void* arg,
                     s_xyz* rotation UNUSED,
                     xyz_t* translation UNUSED) {
    House_Clock* clock = (House_Clock*)arg;
    s16 idx = clock->clock.clockIndex;
    xyz_t position;
    xyz_t origin = D_80A916C4_jp;
    GraphicsContext* gfx;
    HouseClockDrawInfo* info = &D_80A91588_jp[idx];

    if (jointIndex == info->hourJoint) {
        gfx = play->state.gfxCtx;

        Matrix_Position(&origin, &position);
        Matrix_push();
        Matrix_translate(position.x, position.y, position.z,
                         MTXMODE_NEW);
        Matrix_RotateZ(0x4000 - common_data.time.radHour,
                       MTXMODE_APPLY);
        Matrix_scale(0.01f, 0.01f, 0.01f, MTXMODE_APPLY);

        gSPMatrix(gfx->polyOpa.p++,
                  _Matrix_to_Mtx_new(play->state.gfxCtx),
                  G_MTX_NOPUSH | G_MTX_LOAD | G_MTX_MODELVIEW);

        Matrix_pull();

        gSPDisplayList(gfx->polyOpa.p++,
                       Lib_SegmentedToVirtual(info->hourModel));

    } else if (jointIndex == info->minuteJoint) {
        OPEN_DISPS(play->state.gfxCtx);

        Matrix_Position(&origin, &position);
        Matrix_push();
        Matrix_translate(position.x, position.y, position.z,
                         MTXMODE_NEW);
        Matrix_RotateZ(0x4000 - common_data.time.radMin,
                       MTXMODE_APPLY);
        Matrix_scale(0.01f, 0.01f, 0.01f, MTXMODE_APPLY);

        gSPMatrix(POLY_OPA_DISP++,
                  _Matrix_to_Mtx_new(play->state.gfxCtx),
                  G_MTX_NOPUSH | G_MTX_LOAD | G_MTX_MODELVIEW);

        Matrix_pull();

        gSPDisplayList(POLY_OPA_DISP++,
                       Lib_SegmentedToVirtual(info->minuteModel));

        CLOSE_DISPS(play->state.gfxCtx);
    }

    return TRUE;
}

extern s32 func_80A9106C_jp(Game_Play*, SkeletonInfoR*, s32, Gfx**, u8*, void*, s_xyz*, xyz_t*);
void aHC_DrawClock(Actor* thisx, Game_Play* play) {
    House_Clock* clock = (House_Clock*)thisx;
    s32 frame = play->state.frameCounter & 1;
    Mtx* mtx = clock->clock.matrices[frame];
    _texture_z_light_fog_prim(play->state.gfxCtx);
    {
        OPEN_DISPS(play->state.gfxCtx);
        Matrix_translate(clock->clock.position.x, clock->clock.position.y, clock->clock.position.z, 0);
        Matrix_scale(0.01f, 0.01f, 0.01f, 1);
        gSPMatrix(POLY_OPA_DISP++, _Matrix_to_Mtx_new(play->state.gfxCtx), G_MTX_NOPUSH | G_MTX_LOAD | G_MTX_MODELVIEW);
        CLOSE_DISPS(play->state.gfxCtx);
    }
    cKF_Si3_draw_R_SV(play, &clock->clock.keyframe, mtx,
                       func_80A9101C_jp, func_80A9106C_jp, thisx);
}

extern void func_80A912A8_jp(Actor*, Game_Play*);

void House_Clock_Actor_draw(Actor* thisx,
                            Game_Play* game_play) {
    House_Clock* clock = (House_Clock*)thisx;
    uintptr_t offset = func_80A90CE0_jp(clock->clock.clockIndex);
    uintptr_t object = (uintptr_t)clock->clock.bank - offset;

    SegmentBaseAddress[6] = object - 0x80000000U;

    OPEN_DISPS(game_play->state.gfxCtx);

    gSPSegment(POLY_OPA_DISP++, 6, object);

    CLOSE_DISPS(game_play->state.gfxCtx);

    func_80A90F80_jp(thisx, game_play);
    func_80A912A8_jp(thisx, game_play);
}

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/actors/ovl_House_Clock/ac_house_clock/func_80A9140C_jp.s")

extern void func_80A9140C_jp(
    Actor* thisx, Game_Play* game_play);

void House_Clock_Actor_move(
    Actor* thisx, Game_Play* game_play) {
    s16 clockIndex = ((House_Clock*)thisx)->clock.clockIndex;
    uintptr_t offset = func_80A90CE0_jp(clockIndex);
    uintptr_t object =
        (uintptr_t)((House_Clock*)thisx)->clock.bank - offset;
    SkeletonInfoR* keyframe = &((House_Clock*)thisx)->clock.keyframe;

    SegmentBaseAddress[6] = object - 0x80000000U;
    cKF_SkeletonInfo_R_play(keyframe);
    keyframe->frameControl.speed = 1.0f;
    func_80A9140C_jp(thisx, game_play);
}
