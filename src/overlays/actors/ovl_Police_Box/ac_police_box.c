#include "gfx.h"
#include "m_rcp.h"
#include "sys_matrix.h"
#include "code_variables.h"
#include "m_lib.h"
#include "unknown_structs.h"
#include "ac_police_box.h"
#include "m_actor_dlftbls.h"
#include "m_object.h"
#include "overlays/gamestates/ovl_play/m_play.h"
#include "m_common_data.h"
#include "m_field_info.h"
#include "overlays/actors/ovl_Structure/ac_structure.h"
#include "m_collision_bg.h"
#include "m_bgm.h"
/* Established GameCube role names, original native linker symbols. */
#define aPBOX_set_bgOffset func_80A07930_jp

/* GameCube role names, original native linker symbols. */
#define aPBOX_rewrite_out_data func_80A07B30_jp

void aPBOX_actor_ct(Actor* thisx, Game_Play* game_play);
void func_80A078A4_jp(Actor* thisx, Game_Play* game_play);
void aPBOX_actor_init(Actor* thisx, Game_Play* game_play);
void aPBOX_actor_draw(Actor* thisx, Game_Play* game_play);


extern void aPBOX_set_bgOffset(Actor*, s32);
void func_80A07CE0_jp(Actor* thisx, Game_Play* play);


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

extern Gfx* D_80A081C4_jp[];
extern Gfx* D_80A081CC_jp[];
extern ShadowData D_80A0813C_jp;

void aPBOX_actor_draw(Actor* thisx, Game_Play* play) {
    GraphicsContext* gfx = play->state.gfxCtx;
    s32 object = common_data.clip.structureClip->getObjectSegment(0x12);
    u16* palette = common_data.clip.structureClip->getPalSegment(0x3B);
    s32 winter = common_data.time.season == 3;
    s32 time = common_data.time.nowSec;

    _texture_z_light_fog_prim_npc(gfx);

    OPEN_POLY_OPA_DISP(gfx);

    gSPMatrix(__polyOpa++, _Matrix_to_Mtx_new(gfx),
              G_MTX_NOPUSH | G_MTX_LOAD | G_MTX_MODELVIEW);
    gSPSegment(__polyOpa++, 8, palette);
    SegmentBaseAddress[6] = (uintptr_t)object - K0BASE;
    gSPSegment(__polyOpa++, 6, object);
    gDPPipeSync(__polyOpa++);

    if (time >= 0x5460 && time < 0xFD20) {
        gDPSetEnvColor(__polyOpa++, 0, 0, 0, 0);
    } else {
        gDPSetEnvColor(__polyOpa++, 255, 255, 150, 120);
    }

    gSPDisplayList(__polyOpa++, D_80A081C4_jp[winter]);

    CLOSE_POLY_OPA_DISP(gfx);

    _texture_z_light_fog_prim_shadow(gfx);

    OPEN_SHADOW_DISP(gfx);

    gSPSegment(__shadow_gfx++, 8, palette);
    gSPSegment(__shadow_gfx++, 6, object);
    gDPPipeSync(__shadow_gfx++);

    if (time >= 0x5460 && time < 0xFD20) {
        gDPSetPrimColor(__shadow_gfx++, 0, 0, 0, 0, 0, 0);
    } else {
        gDPSetPrimColor(__shadow_gfx++, 0, 120, 255, 255, 150, 0);
    }

    gSPMatrix(__shadow_gfx++, _Matrix_to_Mtx_new(gfx),
              G_MTX_NOPUSH | G_MTX_LOAD | G_MTX_MODELVIEW);
    gSPDisplayList(__shadow_gfx++, D_80A081CC_jp[winter]);

    CLOSE_SHADOW_DISP(gfx);

    common_data.clip.unk_074->unk_04(play, &D_80A0813C_jp, 0x12);
}
