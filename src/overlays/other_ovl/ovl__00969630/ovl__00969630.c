#include "global.h"
#include "sys_matrix.h"
#include "gfx.h"
#include "m_lib.h"
#include "src/overlays/actors/ovl_My_Room/ac_my_room.h"
#include "m_common_data.h"
#include "src/overlays/gamestates/ovl_play/m_play.h"

// Segment 6 denotes offsets within the current furniture object.
extern BaseSkeletonR D_6000BB4;
extern BaseAnimationR cKF_ds_int_sum_hal_chest02_tbl;

void func_80AA94C0_jp(FurnitureActor* this, u8* data UNUSED) {
    SkeletonInfoR* skeletonInfo = &this->skeletonInfo;
    s_xyz* jointTable = this->jointTable;
    s_xyz* morphTable = this->morphTable;

    cKF_SkeletonInfo_R_ct(
        skeletonInfo,
        Lib_SegmentedToVirtual(&D_6000BB4),
        Lib_SegmentedToVirtual(
            &cKF_ds_int_sum_hal_chest02_tbl),
        jointTable, morphTable);
    cKF_SkeletonInfo_R_init_standard_repeat(
        skeletonInfo,
        Lib_SegmentedToVirtual(
            &cKF_ds_int_sum_hal_chest02_tbl), NULL);
    skeletonInfo->frameControl.speed = 1.0f;
    cKF_SkeletonInfo_R_play(skeletonInfo);
}

void func_80AA9558_jp(FurnitureActor* this,
                      Actor* myRoomActor UNUSED,
                      Game_Play* game_play UNUSED,
                      u8* data UNUSED) {
    SkeletonInfoR* skeletonInfo = &this->skeletonInfo;

    cKF_SkeletonInfo_R_play(skeletonInfo);
    skeletonInfo->frameControl.speed = 1.0f;
}

extern Gfx D_6000B28[];
extern xyz_t D_80AA9940_jp;

s32 func_80AA95A0_jp(Game_Play* play, SkeletonInfoR* skeletonInfo,
                     s32 jointIndex, Gfx** dlist, u8* flags,
                     void* arg, s_xyz* rotation, xyz_t* translation) {
    f32 factor = 0.01f;
    xyz_t pos;
    xyz_t origin = D_80AA9940_jp;

    RoomFurnitureEntry* furniture = arg;
    xyz_t scale;

    if (jointIndex == 1) {

        scale.x = furniture->scale.x * factor;
        scale.y = furniture->scale.y * factor;
        scale.z = furniture->scale.z * factor;

        OPEN_DISPS(play->state.gfxCtx);

        Matrix_Position(&origin, &pos);
        Matrix_push();
        Matrix_translate(pos.x, pos.y, pos.z, MTXMODE_NEW);
        Matrix_mult(&play->billboardMtxF, MTXMODE_APPLY);
        Matrix_RotateY(-0x4000, MTXMODE_APPLY);
        Matrix_scale(scale.x, scale.y, scale.z, MTXMODE_APPLY);

        gSPMatrix(POLY_OPA_DISP++,
                  _Matrix_to_Mtx_new(play->state.gfxCtx),
                  G_MTX_NOPUSH | G_MTX_LOAD | G_MTX_MODELVIEW);

        Matrix_pull();
        gSPDisplayList(POLY_OPA_DISP++, D_6000B28);

        CLOSE_DISPS(play->state.gfxCtx);
    }

    return TRUE;
}

s32 func_80AA96E8_jp(Game_Play* play, SkeletonInfoR* skeletonInfo, s32 jointIndex, Gfx** dlist,
         u8* flags, void* arg, s_xyz* rotation, xyz_t* translation) {
    if (jointIndex == 1) {
        *dlist = NULL;
    }
    return TRUE;
}

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/other_ovl/ovl__00969630/ovl__00969630/func_80AA9708_jp.s")

/* Native resident furniture skeleton requires no teardown. */
void func_80AA9928_jp(FurnitureActor* furniture, u8* data) {
}
