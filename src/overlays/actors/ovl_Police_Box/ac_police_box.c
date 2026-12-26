#include "ac_police_box.h"

/* GameCube role names, original native linker symbols. */
#define aPBOX_rewrite_out_data func_80A07B30_jp
#include "m_actor_dlftbls.h"
#include "m_object.h"
#include "overlays/gamestates/ovl_play/m_play.h"

void aPBOX_actor_ct(Actor* thisx, Game_Play* game_play);
void func_80A078A4_jp(Actor* thisx, Game_Play* game_play);
void aPBOX_actor_init(Actor* thisx, Game_Play* game_play);
void aPBOX_actor_draw(Actor* thisx, Game_Play* game_play);

#include "m_common_data.h"
#include "m_field_info.h"

#include "overlays/actors/ovl_Structure/ac_structure.h"
extern void func_80A07930_jp(Actor*, s32);
void func_80A07CE0_jp(Actor* thisx, Game_Play* play);

#include "m_collision_bg.h"
#include "m_bgm.h"

#if 0
ActorProfile Police_Box_Profile = {
    /* */ ACTOR_POLICE_BOX,
    /* */ ACTOR_PART_0,
    /* */ 0,
    /* */ 0x580C,
    /* */ GAMEPLAY_KEEP,
    /* */ sizeof(Police_Box),
    /* */ aPBOX_actor_ct,
    /* */ func_80A078A4_jp,
    /* */ aPBOX_actor_init,
    /* */ aPBOX_actor_draw,
    /* */ NULL,
};
#endif

void aPBOX_actor_ct(Actor* thisx, Game_Play* play) {
    func_80A07930_jp(thisx, 0);
}

void func_80A078A4_jp(Actor* thisx, Game_Play* play) {
    common_data.clip.structureClip->removeInstanceProc(common_data.clip.structureClip->objectSegmentTable, 8, STRUCTURE_TYPE_POLICE_BOX, thisx);
    common_data.clip.structureClip->removeInstanceProc(common_data.clip.structureClip->paletteSegmentTable, 9, STRUCTURE_PALETTE_POLICE_BOX, thisx);
    common_data.clip.structureClip->removeInstanceProc(common_data.clip.structureClip->shadowSegmentTable, 8, STRUCTURE_TYPE_POLICE_BOX, thisx);
}

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/actors/ovl_Police_Box/ac_police_box/func_80A07930_jp.s")

void aPBOX_rewrite_out_data(Actor* thisx, Game_Play* play) {
    CommonData* data = &common_data;
    xyz_t pos;

    if (play->unk_1EE3 == 0) {
        data->structureExitDoorData.nextSceneId = data->save.sceneNo;
        data->structureExitDoorData.exitOrientation = 1;
        data->structureExitDoorData.exitType = 0;
        data->structureExitDoorData.params = 3;

        pos.x = thisx->home.pos.x + 60.0f;
        pos.z = thisx->home.pos.z + 60.0f;
        pos.y = mCoBG_GetBgY_OnlyCenter_FromWpos2(pos, 0.0f);

        data->structureExitDoorData.exitPos.x = (s16)pos.x;
        data->structureExitDoorData.exitPos.y = (s16)pos.y;
        data->structureExitDoorData.exitPos.z = (s16)pos.z;
        data->structureExitDoorData.fgName = 0x580C;
        data->structureExitDoorData.wipeType = 1;

        mBGMPsComp_make_ps_wipe(0x28A);
    }
}

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/actors/ovl_Police_Box/ac_police_box/func_80A07C2C_jp.s")

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/actors/ovl_Police_Box/ac_police_box/func_80A07CE0_jp.s")

void aPBOX_actor_init(Actor* thisx, Game_Play* play) {
    mFI_SetFG_common(0xF0ED, thisx->home.pos, 0);
    func_80A07CE0_jp(thisx, play);
    thisx->update = func_80A07CE0_jp;
}

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/actors/ovl_Police_Box/ac_police_box/aPBOX_actor_draw.s")
