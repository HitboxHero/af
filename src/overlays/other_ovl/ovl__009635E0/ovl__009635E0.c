#include "global.h"
#include "sys_matrix.h"
#include "m_rcp.h"
#include "m_lib.h"
#include "src/overlays/actors/ovl_My_Room/ac_my_room.h"
#include "m_common_data.h"
#include "src/overlays/gamestates/ovl_play/m_play.h"

extern Gfx D_6000CE0[];
extern Gfx D_6000B08[];
extern xyz_t D_80AA3AC0_jp;
s32 func_80AA3390_jp(Game_Play* play, SkeletonInfoR* skeletonInfo, s32 jointIndex, Gfx** dlist,
    u8* flags, void* arg, s_xyz* rotation, xyz_t* translation) {
    xyz_t pos;
    xyz_t origin = D_80AA3AC0_jp;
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
        Matrix_translate(0.0f, 0.0f, 0.0f, MTXMODE_APPLY);
        Matrix_scale(scale.x, scale.y, scale.z, MTXMODE_APPLY);
        gSPMatrix(POLY_OPA_DISP++, _Matrix_to_Mtx_new(play->state.gfxCtx), G_MTX_NOPUSH | G_MTX_LOAD | G_MTX_MODELVIEW);
        Matrix_pull();
        gSPDisplayList(POLY_OPA_DISP++, Lib_SegmentedToVirtual(D_6000CE0));
    } else if (jointIndex == 5) {
        Matrix_Position(&origin, &pos);
        Matrix_push();
        Matrix_translate(pos.x, pos.y, pos.z, MTXMODE_NEW);
        Matrix_RotateY(angleY, MTXMODE_APPLY);
        Matrix_RotateZ(0x4000 - common_data.time.radMin, MTXMODE_APPLY);
        Matrix_translate(0.0f, 0.0f, 0.0f, MTXMODE_APPLY);
        Matrix_scale(scale.x, scale.y, scale.z, MTXMODE_APPLY);
        gSPMatrix(POLY_OPA_DISP++, _Matrix_to_Mtx_new(play->state.gfxCtx), G_MTX_NOPUSH | G_MTX_LOAD | G_MTX_MODELVIEW);
        Matrix_pull();
        gSPDisplayList(POLY_OPA_DISP++, Lib_SegmentedToVirtual(D_6000B08));
    }
    CLOSE_DISPS(play->state.gfxCtx);
    return TRUE;
}

s32 func_80AA362C_jp(Game_Play* play, SkeletonInfoR* skeletonInfo, s32 jointIndex, Gfx** dlist,
         u8* flags, void* arg, s_xyz* rotation, xyz_t* translation) {
    if (jointIndex == 3 || jointIndex == 5) {
        *dlist = NULL;
    }
    return TRUE;
}

extern u8 D_6000000[];

void func_80AA3658_jp(FurnitureActor* furniture, Actor* room,
                      Game_Play* play, u8* data) {
    s32 frame = play->state.frameCounter & 1;

    _texture_z_light_fog_prim(play->state.gfxCtx);
    _texture_z_light_fog_prim_xlu(play->state.gfxCtx);

    OPEN_DISPS(play->state.gfxCtx);

    gDPPipeSync(POLY_OPA_DISP++);
    gDPLoadTextureBlockS(POLY_OPA_DISP++, D_6000000 + 0x40,
        G_IM_FMT_I, G_IM_SIZ_8b, 64, 64, 0,
        G_TX_MIRROR, G_TX_MIRROR, 7, 7,
        G_TX_NOLOD, G_TX_NOLOD);
    gDPLoadTLUT_pal16(POLY_OPA_DISP++, 15, D_6000000);

    gDPSetPrimColor(POLY_XLU_DISP++, 0, 60,
                    255, 255, 255, 70);
    gDPPipeSync(POLY_XLU_DISP++);
    gDPLoadTextureBlockS(POLY_XLU_DISP++, D_6000000 + 0x40,
        G_IM_FMT_I, G_IM_SIZ_8b, 64, 64, 0,
        G_TX_MIRROR, G_TX_MIRROR, 7, 7,
        G_TX_NOLOD, G_TX_NOLOD);
    gDPLoadTLUT_pal16(POLY_XLU_DISP++, 15, D_6000000);

    CLOSE_DISPS(play->state.gfxCtx);

    cKF_Si3_draw_R_SV(play, &furniture->skeletonInfo,
        furniture->matrix[frame],
        func_80AA362C_jp, func_80AA3390_jp, furniture);
}

// Segment 6 denotes offsets within the current furniture object.
extern BaseSkeletonR int_sum_hal_chest01_door_model;
extern BaseAnimationR D_6000874;

void func_80AA39DC_jp(FurnitureActor* this, u8* data UNUSED) {
    SkeletonInfoR* skeletonInfo = &this->skeletonInfo;
    s_xyz* jointTable = this->jointTable;
    s_xyz* morphTable = this->morphTable;

    cKF_SkeletonInfo_R_ct(
        skeletonInfo,
        Lib_SegmentedToVirtual(
            &int_sum_hal_chest01_door_model),
        Lib_SegmentedToVirtual(&D_6000874),
        jointTable, morphTable);
    cKF_SkeletonInfo_R_init_standard_repeat(
        skeletonInfo,
        Lib_SegmentedToVirtual(&D_6000874), NULL);
    cKF_SkeletonInfo_R_play(skeletonInfo);
    skeletonInfo->frameControl.speed = 1.0f;
}

void func_80AA3A74_jp(FurnitureActor* this,
                      Actor* myRoomActor UNUSED,
                      Game_Play* game_play UNUSED,
                      u8* data UNUSED) {
    SkeletonInfoR* skeletonInfo = &this->skeletonInfo;

    cKF_SkeletonInfo_R_play(skeletonInfo);
}

/* No teardown is needed for the resident furniture skeleton. */
void func_80AA3AA8_jp(FurnitureActor* furniture, u8* data) {
}
