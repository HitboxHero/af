#include "gfx.h"
#include "m_rcp.h"
#include "sys_matrix.h"
#include "m_lib.h"
#include "unknown_structs.h"
#include "ac_windmil.h"
#include "m_actor_dlftbls.h"
#include "m_object.h"
#include "overlays/gamestates/ovl_play/m_play.h"

void func_80A9C3C0_jp(Actor* thisx, Game_Play* game_play);
void aWIN_actor_dt(Actor* thisx, Game_Play* game_play);
void aWIN_actor_init(Actor* thisx, Game_Play* game_play);
void aWIN_actor_draw(Actor* thisx, Game_Play* game_play);

#include "m_common_data.h"
#include "m_field_info.h"

#include "overlays/actors/ovl_Structure/ac_structure.h"
extern void func_80A9C554_jp(Actor*, s32);
void func_80A9C754_jp(Actor* thisx, Game_Play* play);
void func_80A9C81C_jp(Actor* thisx, Game_Play* play);

#include "code_variables.h"



#if 0
ActorProfile Windmill_Profile = {
    /* */ ACTOR_WINDMILL,
    /* */ ACTOR_PART_0,
    /* */ 0,
    /* */ 0x583B,
    /* */ GAMEPLAY_KEEP,
    /* */ sizeof(Windmill),
    /* */ func_80A9C3C0_jp,
    /* */ aWIN_actor_dt,
    /* */ aWIN_actor_init,
    /* */ aWIN_actor_draw,
    /* */ NULL,
};
#endif

extern BaseSkeletonR* D_80A9CB80_jp[2];
extern BaseAnimationR* D_80A9CC28_jp[2];
extern ActorFunc D_80A9CC30_jp[];
void func_80A9C77C_jp(Actor*, s32);

/* Native windmill constructor; foreground ID selects the palette before structure setup. */
void func_80A9C3C0_jp(Actor* thisx, Game_Play* play UNUSED) {
    StructureActor* windmill = (StructureActor*)thisx;
    s32 winter = common_data.time.season == 3;
    SkeletonInfoR* skeleton = &windmill->skeletonInfo;

    windmill->unk_2B8 = thisx->fgName - 0x583B;
    windmill->structurePalette = windmill->unk_2B8 + 0x52;
    windmill->structureType = STRUCTURE_TYPE_WINDMILL;

    SegmentBaseAddress[6] =
        (u32)common_data.clip.structureClip
            ->getObjectSegment(STRUCTURE_TYPE_WINDMILL)
        + 0x80000000U;

    cKF_SkeletonInfo_R_ct(skeleton, D_80A9CB80_jp[winter],
                          NULL, windmill->jointTable,
                          windmill->morphTable);
    func_80A9C554_jp(thisx, 1);
    windmill->unk_2BC = 0xEAAA;
    windmill->unk_2C0 = 0;
    windmill->unk_2C8 = 12.0f;
    func_80A9C77C_jp(thisx, 0);
    windmill->unk_174 = cKF_SkeletonInfo_R_play(skeleton);
}


void aWIN_actor_dt(Actor* thisx, Game_Play* play) {
    StructureActor* windmill = (StructureActor*)thisx;
    common_data.clip.structureClip->removeInstanceProc(common_data.clip.structureClip->objectSegmentTable, 8, windmill->structureType, thisx);
    common_data.clip.structureClip->removeInstanceProc(common_data.clip.structureClip->paletteSegmentTable, 9, windmill->structurePalette, thisx);
    common_data.clip.structureClip->removeInstanceProc(common_data.clip.structureClip->shadowSegmentTable, 8, windmill->structureType, thisx);
    func_80A9C554_jp(thisx, 0);
    cKF_SkeletonInfo_R_dt(&windmill->skeletonInfo);
}

#include "m_collision_bg.h"
extern mCoBG_unkStruct2* D_80A9CC08_jp[];
extern f32 D_FLT_80A9CC1C_jp[3], D_FLT_80A9CC10_jp[3];
void func_80A9C554_jp(Actor* thisx, s32 heightTableIndex) {
    s32 i;
    mCoBG_unkStruct2* offsetTable = D_80A9CC08_jp[heightTableIndex];
    xyz_t pos;

    for (i = 0; i < 3; i++) {
        pos.z = D_FLT_80A9CC1C_jp[i] + thisx->home.pos.z;
        pos.x = D_FLT_80A9CC10_jp[0] + thisx->home.pos.x;
        mCoBG_SetPluss5PointOffset_file(pos, *offsetTable, "../ac_windmill_move.c_inc", 85);
        offsetTable++;
        pos.x = D_FLT_80A9CC10_jp[1] + thisx->home.pos.x;
        mCoBG_SetPluss5PointOffset_file(pos, *offsetTable, "../ac_windmill_move.c_inc", 89);
        offsetTable++;
        pos.x = D_FLT_80A9CC10_jp[2] + thisx->home.pos.x;
        mCoBG_SetPluss5PointOffset_file(pos, *offsetTable, "../ac_windmill_move.c_inc", 93);
        offsetTable++;
    }
}

void func_80A9C754_jp(Actor* thisx, Game_Play* play) {
    StructureActor* windmill = (StructureActor*)thisx;
    windmill->unk_2C0 = (s32)((u32)windmill->unk_2C0 + (u32)(s32)windmill->unk_2C8);
}

/* Native windmill animation and process setup; sibling structure actors assign process first. */
void func_80A9C77C_jp(Actor* thisx, s32 action) {
    StructureActor* windmill = (StructureActor*)thisx;
    s32 winter = common_data.time.season == 3;

    cKF_SkeletonInfo_R_init(
        &windmill->skeletonInfo,
        windmill->skeletonInfo.skeleton,
        D_80A9CC28_jp[winter],
        1.0f, 61.0f, 1.0f, 0.0f, 0.0f,
        ANIMATION_REPEAT, NULL);
    windmill->process = D_80A9CC30_jp[action];
    windmill->unk_2B4 = action;
}


/* Native structure segment setup and update dispatch. */
void func_80A9C81C_jp(Actor* thisx, Game_Play* play) {
    StructureActor* windmill = (StructureActor*)thisx;

    SegmentBaseAddress[6] =
        (u32)common_data.clip.structureClip
            ->getObjectSegment(STRUCTURE_TYPE_WINDMILL)
        + 0x80000000U;

    windmill->unk_174 =
        cKF_SkeletonInfo_R_play(&windmill->skeletonInfo);

    ((ActorFunc)windmill->process)(thisx, play);
}

void aWIN_actor_init(Actor* thisx, Game_Play* play) {
    StructureActor* windmill = (StructureActor*)thisx;
    mFI_SetFG_common((u16)(windmill->unk_2B8 + 0xF102), thisx->home.pos, 0);
    func_80A9C81C_jp(thisx, play);
    thisx->update = func_80A9C81C_jp;
}

extern Color_RGBA8 D_80A9CC34_jp;

s32 func_80A9C8FC_jp(Game_Play* play,
                      SkeletonInfoR* skeleton UNUSED,
                      s32 joint,
                      Gfx** displayList UNUSED,
                      u8* flags UNUSED,
                      void* arg,
                      s_xyz* rotation UNUSED,
                      xyz_t* translation UNUSED) {
    GraphicsContext* gfx = play->state.gfxCtx;
    StructureActor* windmill = (StructureActor*)arg;
    s32 time = common_data.time.nowSec;

    Color_RGBA8 color;

    OPEN_POLY_OPA_DISP(gfx);

    if (joint == 1) {
        color = D_80A9CC34_jp;

        if (time >= 21600 && time < 64800) {
            color.r = 0;
            color.g = 0;
            color.b = 0;
            color.a = 0;
        }

        gDPSetEnvColor(__polyOpa++,
                       color.r, color.g, color.b, color.a);
    } else if (joint == 2) {
        Matrix_RotateX((s16)windmill->unk_2BC, 1);
    } else if (joint == 3) {
        Matrix_RotateZ((s16)windmill->unk_2C0, 1);
    }

    CLOSE_POLY_OPA_DISP(gfx);

    return TRUE;
}

/* GC windmill renderer; original N64 behavior. */
extern ShadowData D_80A9CB6C_jp;

s32 func_80A9C8FC_jp(Game_Play*, SkeletonInfoR*, s32, Gfx**,
                     u8*, void*, s_xyz*, xyz_t*);

void aWIN_actor_draw(Actor* thisx, Game_Play* play) {
    GraphicsContext* gfx = play->state.gfxCtx;
    StructureActor* windmill = (StructureActor*)thisx;
    SkeletonInfoR* skeleton = &windmill->skeletonInfo;
    Mtx* matrix;
    s32 object;
    u16* palette;

    matrix = GRAPH_ALLOC_NO_ALIGN(
        gfx, sizeof(Mtx) * skeleton->skeleton->unk01);

    if (matrix != NULL) {
        object = common_data.clip.structureClip->getObjectSegment(
            (s16)windmill->structureType);

        palette = common_data.clip.structureClip->getPalSegment(
            (s16)windmill->structurePalette);

        _texture_z_light_fog_prim(gfx);

        OPEN_POLY_OPA_DISP(gfx);

        gSPSegment(__polyOpa++, 8, palette);
        SegmentBaseAddress[6] = (uintptr_t)object - K0BASE;
        gSPSegment(__polyOpa++, 6, object);

        CLOSE_POLY_OPA_DISP(gfx);

        cKF_Si3_draw_R_SV(play, skeleton, matrix,
                          func_80A9C8FC_jp, NULL, thisx);

        common_data.clip.unk_074->unk_04(
            play, &D_80A9CB6C_jp, windmill->structureType);
    }
}
