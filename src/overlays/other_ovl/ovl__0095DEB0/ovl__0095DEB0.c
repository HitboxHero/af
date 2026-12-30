#include "global.h"
#include "m_lib.h"
#include "m_common_data.h"
#include "sys_matrix.h"
#include "src/overlays/actors/ovl_My_Room/ac_my_room.h"
#include "src/overlays/gamestates/ovl_play/m_play.h"

extern Gfx D_6000CD8[];
extern Gfx D_6000AF8[];
extern xyz_t D_80A9E1D0_jp;
s32 func_80A9DC40_jp(Game_Play* play, SkeletonInfoR* skeletonInfo, s32 jointIndex, Gfx** dlist,
    u8* flags, void* arg, s_xyz* rotation, xyz_t* translation) {
    xyz_t pos;
    xyz_t origin = D_80A9E1D0_jp;
    RoomFurnitureEntry* furniture = arg;
    s16 angleY = (s16)((furniture->angleY * 0.01745329238f) * 10430.37793f);
    xyz_t scale;
    scale.x = furniture->scale.x * 0.01f;
    scale.y = furniture->scale.y * 0.01f;
    scale.z = furniture->scale.z * 0.01f;
    OPEN_DISPS(play->state.gfxCtx);

    if (jointIndex == 3) {
        Matrix_Position(&origin, &pos);
        Matrix_push();
        Matrix_translate(pos.x, pos.y, pos.z, MTXMODE_NEW);
        Matrix_RotateY(angleY, MTXMODE_APPLY);
        Matrix_RotateZ(0x4000 - common_data.time.radHour, MTXMODE_APPLY);
        Matrix_translate(0.0f, 0.0f, 1.0f, MTXMODE_APPLY);
        Matrix_scale(scale.x, scale.y, scale.z, MTXMODE_APPLY);
        gSPMatrix(POLY_OPA_DISP++, _Matrix_to_Mtx_new(play->state.gfxCtx), G_MTX_NOPUSH | G_MTX_LOAD | G_MTX_MODELVIEW);
        Matrix_pull();
        gSPDisplayList(POLY_OPA_DISP++, Lib_SegmentedToVirtual(D_6000CD8));
    } else if (jointIndex == 5) {
        Matrix_Position(&origin, &pos);
        Matrix_push();
        Matrix_translate(pos.x, pos.y, pos.z, MTXMODE_NEW);
        Matrix_RotateY(angleY, MTXMODE_APPLY);
        Matrix_RotateZ(0x4000 - common_data.time.radMin, MTXMODE_APPLY);
        Matrix_translate(0.0f, 0.0f, 1.0f, MTXMODE_APPLY);
        Matrix_scale(scale.x, scale.y, scale.z, MTXMODE_APPLY);
        gSPMatrix(POLY_OPA_DISP++, _Matrix_to_Mtx_new(play->state.gfxCtx), G_MTX_NOPUSH | G_MTX_LOAD | G_MTX_MODELVIEW);
        Matrix_pull();
        gSPDisplayList(POLY_OPA_DISP++, Lib_SegmentedToVirtual(D_6000AF8));
    }
    CLOSE_DISPS(play->state.gfxCtx);
    return TRUE;
}

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/other_ovl/ovl__0095DEB0/ovl__0095DEB0/func_80A9DEDC_jp.s")

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/other_ovl/ovl__0095DEB0/ovl__0095DEB0/func_80A9DF08_jp.s")

extern BaseSkeletonR D_6000D88;
extern BaseAnimationR D_6000854;
void func_80A9E0F4_jp(FurnitureActor* furniture, u8* data) {
    SkeletonInfoR* skeletonInfo = &furniture->skeletonInfo;
    s_xyz* joint = furniture->jointTable;
    s_xyz* morph = furniture->morphTable;
    cKF_SkeletonInfo_R_ct(skeletonInfo, Lib_SegmentedToVirtual(&D_6000D88),
        Lib_SegmentedToVirtual(&D_6000854), joint, morph);
    cKF_SkeletonInfo_R_init_standard_repeat(skeletonInfo, Lib_SegmentedToVirtual(&D_6000854), NULL);
    cKF_SkeletonInfo_R_play(skeletonInfo);
    skeletonInfo->frameControl.speed = 1.0f;
}

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/other_ovl/ovl__0095DEB0/ovl__0095DEB0/func_80A9E18C_jp.s")

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/other_ovl/ovl__0095DEB0/ovl__0095DEB0/func_80A9E1C0_jp.s")
