#include "global.h"
#include "m_lib.h"
#include "m_common_data.h"
#include "sys_matrix.h"
#include "src/overlays/actors/ovl_My_Room/ac_my_room.h"
#include "src/overlays/gamestates/ovl_play/m_play.h"

void func_80A489A0_jp(SkeletonInfoR* skeleton, BaseAnimationR* animation, f32 speed) {
    cKF_SkeletonInfo_R_init_standard_stop(skeleton, Lib_SegmentedToVirtual(animation), NULL);
    skeleton->frameControl.speed = speed;
    cKF_SkeletonInfo_R_play(skeleton);
}

/* This clock has a signed state field after the shared skeleton and matrices. */
typedef struct ClockFurnitureActor {
    FurnitureActor base;
    u8 unk_710[0x1A];
    s16 state;
} ClockFurnitureActor;
typedef char ClockStateCheck[(offsetof(ClockFurnitureActor, state) == 0x72A) ? 1 : -1];
extern BaseSkeletonR D_6001284;
extern BaseAnimationR D_600093C;
void func_80A489E8_jp(FurnitureActor* furniture, u8* data) {
    SkeletonInfoR* skeleton = &furniture->skeletonInfo;
    s_xyz* joint = furniture->jointTable;
    s_xyz* morph = furniture->morphTable;
    cKF_SkeletonInfo_R_ct(skeleton, Lib_SegmentedToVirtual(&D_6001284),
        Lib_SegmentedToVirtual(&D_600093C), joint, morph);
    func_80A489A0_jp(skeleton, &D_600093C, 1.0f);
    ((ClockFurnitureActor*)furniture)->state = 0;
}

extern Gfx D_6001038[];
extern Gfx D_6000E50[];
extern xyz_t D_80A49290_jp;
s32 func_80A48A60_jp(Game_Play* play, SkeletonInfoR* skeletonInfo, s32 jointIndex, Gfx** dlist,
    u8* flags, void* arg, s_xyz* rotation, xyz_t* translation) {
    xyz_t pos;
    xyz_t origin = D_80A49290_jp;
    RoomFurnitureEntry* furniture = arg;
    s16 angleY = (s16)((furniture->angleY * 0.01745329238f) * 10430.37793f);
    xyz_t scale;
    scale.x = furniture->scale.x * 0.01f;
    scale.y = furniture->scale.y * 0.01f;
    scale.z = furniture->scale.z * 0.01f;
    OPEN_DISPS(play->state.gfxCtx);

    if (jointIndex == 7) {
        Matrix_Position(&origin, &pos);
        Matrix_push();
        Matrix_translate(pos.x, pos.y, pos.z, MTXMODE_NEW);
        Matrix_RotateY(angleY, MTXMODE_APPLY);
        Matrix_RotateZ(0x4000 - common_data.time.radHour, MTXMODE_APPLY);
        Matrix_translate(0.0f, 0.0f, 1.0f, MTXMODE_APPLY);
        Matrix_scale(scale.x, scale.y, scale.z, MTXMODE_APPLY);
        gSPMatrix(POLY_OPA_DISP++, _Matrix_to_Mtx_new(play->state.gfxCtx), G_MTX_NOPUSH | G_MTX_LOAD | G_MTX_MODELVIEW);
        Matrix_pull();
        gSPDisplayList(POLY_OPA_DISP++, Lib_SegmentedToVirtual(D_6001038));
    } else if (jointIndex == 8) {
        Matrix_Position(&origin, &pos);
        Matrix_push();
        Matrix_translate(pos.x, pos.y, pos.z, MTXMODE_NEW);
        Matrix_RotateY(angleY, MTXMODE_APPLY);
        Matrix_RotateZ(0x4000 - common_data.time.radMin, MTXMODE_APPLY);
        Matrix_translate(0.0f, 0.0f, 1.0f, MTXMODE_APPLY);
        Matrix_scale(scale.x, scale.y, scale.z, MTXMODE_APPLY);
        gSPMatrix(POLY_OPA_DISP++, _Matrix_to_Mtx_new(play->state.gfxCtx), G_MTX_NOPUSH | G_MTX_LOAD | G_MTX_MODELVIEW);
        Matrix_pull();
        gSPDisplayList(POLY_OPA_DISP++, Lib_SegmentedToVirtual(D_6000E50));
    }
    CLOSE_DISPS(play->state.gfxCtx);
    return TRUE;
}

s32 func_80A48CFC_jp(Game_Play* play, SkeletonInfoR* skeletonInfo, s32 jointIndex, Gfx** dlist,
        u8* flags, void* arg, s_xyz* rotation, xyz_t* translation) {
    if (jointIndex == 7 || jointIndex == 8) {
        *dlist = NULL;
    }
    return TRUE;
}

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/other_ovl/ovl__00910440/ovl__00910440/func_80A48D28_jp.s")

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/other_ovl/ovl__00910440/ovl__00910440/func_80A4905C_jp.s")

/* No teardown is needed for this clock's resident skeleton. */
void func_80A49280_jp(FurnitureActor* furniture, u8* data) {
}
