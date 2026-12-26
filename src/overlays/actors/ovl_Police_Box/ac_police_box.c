#include "ac_police_box.h"

/* Established GameCube role names, original native linker symbols. */
#define aPBOX_set_bgOffset func_80A07930_jp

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
extern void aPBOX_set_bgOffset(Actor*, s32);
void func_80A07CE0_jp(Actor* thisx, Game_Play* play);

#include "m_collision_bg.h"
#include "m_bgm.h"

#include "m_collision_bg.h"
extern mCoBG_unkStruct2* D_80A081A4_jp[2];
extern f32 D_FLT_80A081AC_jp[3], D_FLT_80A081B8_jp[3];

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
    aPBOX_set_bgOffset(thisx, 0);
}

void func_80A078A4_jp(Actor* thisx, Game_Play* play) {
    common_data.clip.structureClip->removeInstanceProc(common_data.clip.structureClip->objectSegmentTable, 8, STRUCTURE_TYPE_POLICE_BOX, thisx);
    common_data.clip.structureClip->removeInstanceProc(common_data.clip.structureClip->paletteSegmentTable, 9, STRUCTURE_PALETTE_POLICE_BOX, thisx);
    common_data.clip.structureClip->removeInstanceProc(common_data.clip.structureClip->shadowSegmentTable, 8, STRUCTURE_TYPE_POLICE_BOX, thisx);
}

void aPBOX_set_bgOffset(Actor* thisx, s32 index) {
    s32 i;
    xyz_t pos;
    mCoBG_unkStruct2* offset = D_80A081A4_jp[index];

    /* The native collision helper converts only X/Z to unit coordinates. */
    for (i = 0; i < 3; i++) {
        pos.z = D_FLT_80A081B8_jp[i] + thisx->home.pos.z;

        pos.x = D_FLT_80A081AC_jp[0] + thisx->home.pos.x;
        mCoBG_SetPluss5PointOffset_file(
            pos, *offset, "../ac_police_box_move.c_inc", 118);
        offset++;

        pos.x = D_FLT_80A081AC_jp[1] + thisx->home.pos.x;
        mCoBG_SetPluss5PointOffset_file(
            pos, *offset, "../ac_police_box_move.c_inc", 122);
        offset++;

        pos.x = D_FLT_80A081AC_jp[2] + thisx->home.pos.x;
        mCoBG_SetPluss5PointOffset_file(
            pos, *offset, "../ac_police_box_move.c_inc", 126);
        offset++;
    }
}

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
