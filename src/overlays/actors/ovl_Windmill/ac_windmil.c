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

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/actors/ovl_Windmill/ac_windmil/func_80A9C3C0_jp.s")

void aWIN_actor_dt(Actor* thisx, Game_Play* play) {
    StructureActor* windmill = (StructureActor*)thisx;
    common_data.clip.structureClip->removeInstanceProc(common_data.clip.structureClip->objectSegmentTable, 8, windmill->structureType, thisx);
    common_data.clip.structureClip->removeInstanceProc(common_data.clip.structureClip->paletteSegmentTable, 9, windmill->structurePalette, thisx);
    common_data.clip.structureClip->removeInstanceProc(common_data.clip.structureClip->shadowSegmentTable, 8, windmill->structureType, thisx);
    func_80A9C554_jp(thisx, 0);
    cKF_SkeletonInfo_R_dt(&windmill->skeletonInfo);
}

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/actors/ovl_Windmill/ac_windmil/func_80A9C554_jp.s")

void func_80A9C754_jp(Actor* thisx, Game_Play* play) {
    StructureActor* windmill = (StructureActor*)thisx;
    windmill->unk_2C0 = (s32)((u32)windmill->unk_2C0 + (u32)(s32)windmill->unk_2C8);
}

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/actors/ovl_Windmill/ac_windmil/func_80A9C77C_jp.s")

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

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/actors/ovl_Windmill/ac_windmil/func_80A9C8FC_jp.s")

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/actors/ovl_Windmill/ac_windmil/aWIN_actor_draw.s")
