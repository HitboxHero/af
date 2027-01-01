#include "global.h"
#include "m_lib.h"
#include "m_actor.h"
#include "m_rcp.h"
#include "sys_matrix.h"
#include "gfx.h"
#include "src/overlays/actors/ovl_My_Room/ac_my_room.h"
#include "m_common_data.h"
#include "src/overlays/gamestates/ovl_play/m_play.h"

/* Draw the clock glass and hands using the current furniture object's segment 6. */
s32 func_80A6A8B0_jp(Game_Play* play, SkeletonInfoR* skeletonInfo UNUSED,
                       s32 jointIndex, Gfx** dlist UNUSED, u8* flags UNUSED,
                       void* arg, s_xyz* rotation UNUSED, xyz_t* translation UNUSED) {
    extern xyz_t D_80A6B170_jp;
    // Shared segment labels describe offsets, not unique furniture model identities.
    extern Gfx D_6000C20[], int_sum_hal_chest01_door_model[], D_6000BB8[];
    RoomFurnitureEntry* entry = (RoomFurnitureEntry*)arg;
    xyz_t pos;
    xyz_t savePos = D_80A6B170_jp;
    Game* game = &play->state;
    s16 angle = (s16)((entry->angleY * 0.01745329238f) * 10430.37793f);
    xyz_t scale;

    scale.x = entry->scale.x * 0.01f;
    scale.y = entry->scale.y * 0.01f;
    scale.z = entry->scale.z * 0.01f;

    OPEN_DISPS(game->gfxCtx);
    if (jointIndex == 6) {
        _texture_z_light_fog_prim_xlu(game->gfxCtx);
        Setpos_HiliteReflect_xlu_init(&entry->position, play);
        Matrix_Position(&savePos, &pos);
        Matrix_push();
        Matrix_translate(pos.x, pos.y, pos.z, MTXMODE_NEW);
        Matrix_RotateY(angle, MTXMODE_APPLY);
        Matrix_RotateZ(0x4000, MTXMODE_APPLY);
        Matrix_scale(scale.x, scale.y, scale.z, MTXMODE_APPLY);

        gSPMatrix(POLY_XLU_DISP++, _Matrix_to_Mtx_new(game->gfxCtx),
                  G_MTX_NOPUSH | G_MTX_LOAD | G_MTX_MODELVIEW);
        Matrix_pull();
        gSPDisplayList(POLY_XLU_DISP++, Lib_SegmentedToVirtual(D_6000C20));
    } else if (jointIndex == 5) {
        Matrix_Position(&savePos, &pos);
        Matrix_push();
        Matrix_translate(pos.x, pos.y, pos.z, MTXMODE_NEW);
        Matrix_RotateY(angle, MTXMODE_APPLY);
        Matrix_RotateZ(0x4000 - common_data.time.radHour, MTXMODE_APPLY);
        Matrix_translate(0.0f, 0.0f, 1.0f, MTXMODE_APPLY);
        Matrix_scale(scale.x, scale.y, scale.z, MTXMODE_APPLY);

        gSPMatrix(POLY_OPA_DISP++, _Matrix_to_Mtx_new(game->gfxCtx),
                  G_MTX_NOPUSH | G_MTX_LOAD | G_MTX_MODELVIEW);
        Matrix_pull();
        gSPDisplayList(POLY_OPA_DISP++, Lib_SegmentedToVirtual(int_sum_hal_chest01_door_model));
    } else if (jointIndex == 7) {
        Matrix_Position(&savePos, &pos);
        Matrix_push();
        Matrix_translate(pos.x, pos.y, pos.z, MTXMODE_NEW);
        Matrix_RotateY(angle, MTXMODE_APPLY);
        Matrix_RotateZ(0x4000 - common_data.time.radMin, MTXMODE_APPLY);
        Matrix_translate(0.0f, 0.0f, 1.0f, MTXMODE_APPLY);
        Matrix_scale(scale.x, scale.y, scale.z, MTXMODE_APPLY);

        gSPMatrix(POLY_OPA_DISP++, _Matrix_to_Mtx_new(game->gfxCtx),
                  G_MTX_NOPUSH | G_MTX_LOAD | G_MTX_MODELVIEW);
        Matrix_pull();
        gSPDisplayList(POLY_OPA_DISP++, Lib_SegmentedToVirtual(D_6000BB8));
    }
    CLOSE_DISPS(game->gfxCtx);
    return TRUE;
}

s32 func_80A6AC34_jp(Game_Play* play, SkeletonInfoR* skeletonInfo, s32 jointIndex, Gfx** dlist,
         u8* flags, void* arg, s_xyz* rotation, xyz_t* translation) {
    if (jointIndex == 5 || jointIndex == 7 || jointIndex == 6) {
        *dlist = NULL;
    }
    return TRUE;
}

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/other_ovl/ovl__0092AB50/ovl__0092AB50/func_80A6AC68_jp.s")

// Segment 6 denotes offsets within the current furniture object.
extern BaseSkeletonR D_6000EC0;
extern BaseAnimationR D_6000894;

void func_80A6AFC4_jp(FurnitureActor* this, u8* data UNUSED) {
    SkeletonInfoR* skeletonInfo = &this->skeletonInfo;
    s_xyz* jointTable = this->jointTable;
    s_xyz* morphTable = this->morphTable;

    cKF_SkeletonInfo_R_ct(
        skeletonInfo,
        Lib_SegmentedToVirtual(&D_6000EC0),
        Lib_SegmentedToVirtual(&D_6000894),
        jointTable, morphTable);
    cKF_SkeletonInfo_R_init_standard_repeat(
        skeletonInfo,
        Lib_SegmentedToVirtual(&D_6000894), NULL);
    cKF_SkeletonInfo_R_play(skeletonInfo);
    skeletonInfo->frameControl.speed = 1.0f;
}

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/other_ovl/ovl__0092AB50/ovl__0092AB50/func_80A6B05C_jp.s")

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/other_ovl/ovl__0092AB50/ovl__0092AB50/func_80A6B158_jp.s")
