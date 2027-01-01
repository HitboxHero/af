#include "global.h"
#include "sys_matrix.h"
#include "m_rcp.h"
#include "m_lib.h"
#include "src/overlays/actors/ovl_My_Room/ac_my_room.h"
#include "m_common_data.h"
#include "src/overlays/gamestates/ovl_play/m_play.h"

extern xyz_t D_80A9E970_jp;
extern u8 tol_tamaire_w2_tex[];

/* Native hour-hand geometry, cf. GameCube aSumHalClk01_DwAfter. */
s32 func_80A9E4E0_jp(Game_Play* play, SkeletonInfoR* skeletonInfo, s32 jointIndex, Gfx** dlist,
    u8* flags, void* arg, s_xyz* rotation, xyz_t* translation) {
    xyz_t pos;
    xyz_t origin = D_80A9E970_jp;
    RoomFurnitureEntry* furniture = arg;
    s16 angleY = (s16)((furniture->angleY * 0.01745329238f) * 10430.37793f);
    xyz_t scale;
    scale.x = furniture->scale.x * 0.01f;
    scale.y = furniture->scale.y * 0.01f;
    scale.z = furniture->scale.z * 0.01f;
    OPEN_DISPS(play->state.gfxCtx);

    if (jointIndex == 2) {
        Matrix_Position(&origin, &pos);
        Matrix_push();
        Matrix_translate(pos.x, pos.y, pos.z, MTXMODE_NEW);
        Matrix_RotateY(angleY, MTXMODE_APPLY);
        Matrix_RotateZ(0x4000 - common_data.time.radHour, MTXMODE_APPLY);
        Matrix_translate(0.0f, 0.0f, 1.0f, MTXMODE_APPLY);
        Matrix_scale(scale.x, scale.y, scale.z, MTXMODE_APPLY);
        gSPMatrix(POLY_OPA_DISP++, _Matrix_to_Mtx_new(play->state.gfxCtx), G_MTX_NOPUSH | G_MTX_LOAD | G_MTX_MODELVIEW);
        Matrix_pull();
        gSPDisplayList(POLY_OPA_DISP++, Lib_SegmentedToVirtual(tol_tamaire_w2_tex));

    }
    CLOSE_DISPS(play->state.gfxCtx);
    return TRUE;
}

s32 func_80A9E684_jp(Game_Play* play, SkeletonInfoR* skeletonInfo, s32 jointIndex, Gfx** dlist,
         u8* flags, void* arg, s_xyz* rotation, xyz_t* translation) {
    if (jointIndex == 2) {
        *dlist = NULL;
    }
    return TRUE;
}

extern u8 D_6000000[];
extern u8 cKF_ds_tol_keitai_1_keitai_off1_tbl[];
s32 func_80A9E4E0_jp(Game_Play*, SkeletonInfoR*, s32, Gfx**, u8*, void*, s_xyz*, xyz_t*);

void func_80A9E6A4_jp(FurnitureActor* furniture, Actor* room,
                      Game_Play* play, u8* data) {
    s32 frame = play->state.frameCounter & 1;

    OPEN_DISPS(play->state.gfxCtx);
    gDPLoadTextureBlockS(POLY_OPA_DISP++,
        cKF_ds_tol_keitai_1_keitai_off1_tbl,
        G_IM_FMT_I, G_IM_SIZ_8b, 64, 64, 0,
        G_TX_MIRROR, G_TX_MIRROR, 7, 7,
        G_TX_NOLOD, G_TX_NOLOD);
    gDPLoadTLUT_pal16(POLY_OPA_DISP++, 15, D_6000000);
    CLOSE_DISPS(play->state.gfxCtx);

    cKF_Si3_draw_R_SV(play, &furniture->skeletonInfo,
        furniture->matrix[frame],
        func_80A9E684_jp, func_80A9E4E0_jp, furniture);
}

// Segment 6 denotes offsets within the current furniture object.
extern BaseSkeletonR D_6000E74;
extern BaseAnimationR D_60008A4;

void func_80A9E890_jp(FurnitureActor* this, u8* data UNUSED) {
    SkeletonInfoR* skeletonInfo = &this->skeletonInfo;
    s_xyz* jointTable = this->jointTable;
    s_xyz* morphTable = this->morphTable;

    cKF_SkeletonInfo_R_ct(
        skeletonInfo,
        Lib_SegmentedToVirtual(&D_6000E74),
        Lib_SegmentedToVirtual(&D_60008A4),
        jointTable, morphTable);
    cKF_SkeletonInfo_R_init_standard_repeat(
        skeletonInfo,
        Lib_SegmentedToVirtual(&D_60008A4), NULL);
    cKF_SkeletonInfo_R_play(skeletonInfo);
    skeletonInfo->frameControl.speed = 1.0f;
}

void func_80A9E928_jp(FurnitureActor* this,
                      Actor* myRoomActor UNUSED,
                      Game_Play* game_play UNUSED,
                      u8* data UNUSED) {
    SkeletonInfoR* skeletonInfo = &this->skeletonInfo;

    cKF_SkeletonInfo_R_play(skeletonInfo);
}

/* No teardown is needed for the resident clock skeleton. */
void func_80A9E95C_jp(FurnitureActor* furniture, u8* data) {
}
