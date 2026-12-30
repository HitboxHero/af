#include "global.h"
#include "m_lib.h"
#include "m_common_data.h"
#include "sys_matrix.h"
#include "src/overlays/actors/ovl_My_Room/ac_my_room.h"
#include "src/overlays/gamestates/ovl_play/m_play.h"

extern Gfx D_6000C78[];
extern Gfx D_6000AD0[];
extern xyz_t D_80AA7750_jp;
s32 func_80AA71A0_jp(Game_Play* play, SkeletonInfoR* skeletonInfo, s32 jointIndex, Gfx** dlist,
    u8* flags, void* arg, s_xyz* rotation, xyz_t* translation) {
    xyz_t pos;
    xyz_t origin = D_80AA7750_jp;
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
        gSPDisplayList(POLY_OPA_DISP++, Lib_SegmentedToVirtual(D_6000C78));
    } else if (jointIndex == 4) {
        Matrix_Position(&origin, &pos);
        Matrix_push();
        Matrix_translate(pos.x, pos.y, pos.z, MTXMODE_NEW);
        Matrix_RotateY(angleY, MTXMODE_APPLY);
        Matrix_RotateZ(0x4000 - common_data.time.radMin, MTXMODE_APPLY);
        Matrix_translate(0.0f, 0.0f, 1.0f, MTXMODE_APPLY);
        Matrix_scale(scale.x, scale.y, scale.z, MTXMODE_APPLY);
        gSPMatrix(POLY_OPA_DISP++, _Matrix_to_Mtx_new(play->state.gfxCtx), G_MTX_NOPUSH | G_MTX_LOAD | G_MTX_MODELVIEW);
        Matrix_pull();
        gSPDisplayList(POLY_OPA_DISP++, Lib_SegmentedToVirtual(D_6000AD0));
    }
    CLOSE_DISPS(play->state.gfxCtx);
    return TRUE;
}

s32 func_80AA743C_jp(Game_Play* play, SkeletonInfoR* skeletonInfo, s32 jointIndex, Gfx** dlist,
        u8* flags, void* arg, s_xyz* rotation, xyz_t* translation) {
    if (jointIndex == 3 || jointIndex == 4) {
        *dlist = NULL;
    }
    return TRUE;
}

extern u8 cKF_ds_tol_keitai_1_keitai_off1_tbl[];
extern u8 D_6000000[];
void func_80AA7468_jp(FurnitureActor* furniture, Actor* room, Game_Play* play, u8* data) {
    s32 frame = play->state.frameCounter & 1;
    OPEN_DISPS(play->state.gfxCtx);
    gDPPipeSync(POLY_OPA_DISP++);
    gDPLoadTextureBlockS(POLY_OPA_DISP++, cKF_ds_tol_keitai_1_keitai_off1_tbl, G_IM_FMT_I, G_IM_SIZ_8b,
        64, 64, 0, G_TX_MIRROR, G_TX_MIRROR, 7, 7, G_TX_NOLOD, G_TX_NOLOD);
    gDPLoadTLUT_pal16(POLY_OPA_DISP++, 15, D_6000000);
    CLOSE_DISPS(play->state.gfxCtx);
    cKF_Si3_draw_R_SV(play, &furniture->skeletonInfo, furniture->matrix[frame],
        func_80AA743C_jp, func_80AA71A0_jp, furniture);
}

extern BaseSkeletonR cKF_ds_int_sum_blue_bureau01_tbl;
extern BaseAnimationR D_600084C;
void func_80AA7668_jp(FurnitureActor* furniture, u8* data) {
    SkeletonInfoR* skeletonInfo = &furniture->skeletonInfo;
    s_xyz* joint = furniture->jointTable;
    s_xyz* morph = furniture->morphTable;
    cKF_SkeletonInfo_R_ct(skeletonInfo, Lib_SegmentedToVirtual(&cKF_ds_int_sum_blue_bureau01_tbl),
        Lib_SegmentedToVirtual(&D_600084C), joint, morph);
    cKF_SkeletonInfo_R_init_standard_repeat(skeletonInfo, Lib_SegmentedToVirtual(&D_600084C), NULL);
    cKF_SkeletonInfo_R_play(skeletonInfo);
    skeletonInfo->frameControl.speed = 1.0f;
}

void func_80AA7700_jp(FurnitureActor* furniture, Actor* room, Game_Play* play, u8* data) {
    cKF_SkeletonInfo_R_play(&furniture->skeletonInfo);
}

/* No teardown is needed for this clock's resident skeleton. */
void func_80AA7734_jp(FurnitureActor* furniture, u8* data) {
}
