#include "ac_count02.h"
#include "m_actor_dlftbls.h"
#include "m_object.h"
#include "overlays/gamestates/ovl_play/m_play.h"

void func_805ab8b8(Actor* thisx, Game_Play* game_play);
void func_805ab988(Actor* thisx, Game_Play* game_play);
void func_805abdac(Actor* thisx, Game_Play* game_play);
void func_805abe88(Actor* thisx, Game_Play* game_play);

#include "m_common_data.h"
#include "m_field_info.h"

#include "overlays/actors/ovl_Structure/ac_structure.h"
extern ActorFunc D_80A8BC74_jp[];
extern BaseAnimationR cKF_ba_r_obj_e_count02_cl;
s32 func_80A8B3C8_jp(StructureActor* st);
void func_80A8B754_jp(StructureActor* st, s32 action);
void func_80A8B7E8_jp(Actor* thisx, Game_Play* play);

#if 0
ActorProfile Count02_Profile = {
    /* */ ACTOR_COUNT02,
    /* */ ACTOR_PART_0,
    /* */ ACTOR_FLAG_10 | ACTOR_FLAG_20,
    /* */ 0x5832,
    /* */ GAMEPLAY_KEEP,
    /* */ sizeof(Count02),
    /* */ func_805ab8b8,
    /* */ func_805ab988,
    /* */ func_805abdac,
    /* */ func_805abe88,
    /* */ NULL,
};
#endif

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/actors/ovl_Count02/ac_count02/func_805ab8b8.s")

void func_805ab988(Actor* thisx, Game_Play* play) {
    common_data.clip.structureClip->removeInstanceProc(common_data.clip.structureClip->objectSegmentTable, 8, 0x22, thisx);
    common_data.clip.structureClip->removeInstanceProc(common_data.clip.structureClip->paletteSegmentTable, 9, 0x4B, thisx);
    common_data.clip.structureClip->removeInstanceProc(common_data.clip.structureClip->shadowSegmentTable, 8, 0x22, thisx);
    cKF_SkeletonInfo_R_dt(&((StructureActor*)thisx)->skeletonInfo);
}

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/actors/ovl_Count02/ac_count02/func_80A8B3C8_jp.s")

s32 func_80A8B430_jp(s32 now, s32 digit) {
    s32 result = 0;
    switch (digit) {
        case 0:
            result = now % 60 % 10;
            break;
        case 1:
            result = now % 60 / 10;
            break;
        case 2:
            result = now / 60 % 60 % 10;
            break;
        case 3:
            result = now / 60 % 60 / 10;
            break;
    }
    return result;
}

void func_80A8B5DC_jp(StructureActor* st, Game_Play* play) {
    st->unk_2BC = func_80A8B3C8_jp(st);
    st->unk_2CC = 0.0f;
    st->unk_2C0 = 0;
    func_80A8B754_jp(st, 1);
}

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/actors/ovl_Count02/ac_count02/func_80A8B61C_jp.s")

void func_80A8B754_jp(StructureActor* st, s32 action) {
    if (action == 0) {
        cKF_SkeletonInfo_R_init(&st->skeletonInfo, st->skeletonInfo.skeleton, &cKF_ba_r_obj_e_count02_cl,
                                1.0f, 10.0f, 1.0f, 1.0f, 0.0f, 0, NULL);
    }
    st->process = D_80A8BC74_jp[action];
    st->unk_2B4 = action;
}

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/actors/ovl_Count02/ac_count02/func_80A8B7E8_jp.s")

void func_805abdac(Actor* thisx, Game_Play* play) {
    mFI_SetFG_common(0xF0FB, thisx->home.pos, 0);
    func_80A8B7E8_jp(thisx, play);
    thisx->update = func_80A8B7E8_jp;
}

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/actors/ovl_Count02/ac_count02/func_80A8B938_jp.s")

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/actors/ovl_Count02/ac_count02/func_805abe88.s")
