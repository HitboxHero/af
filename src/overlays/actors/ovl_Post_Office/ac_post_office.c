#include "gfx.h"
#include "m_lib.h"
#include "unknown_structs.h"
#include "ac_post_office.h"

/* GameCube role names, original native linker symbols. */
#define aPOFF_rewrite_out_data func_80A08574_jp
#define aPOFF_check_open func_80A08734_jp
#define aPOFF_ctrl_light func_80A08A08_jp
#define aPOFF_actor_draw_before func_80A08CF8_jp
#define aPOFF_actor_draw_after func_80A08D80_jp
#include "m_actor_dlftbls.h"
#include "m_object.h"
#include "overlays/gamestates/ovl_play/m_play.h"

void aPOFF_actor_ct(Actor* thisx, Game_Play* game_play);
void aPOFF_actor_dt(Actor* thisx, Game_Play* game_play);
void aPOFF_actor_init(Actor* thisx, Game_Play* game_play);
void aPOFF_actor_draw(Actor* thisx, Game_Play* game_play);

#include "m_common_data.h"
#include "m_controller.h"
#include "m_demo.h"
#include "m_field_info.h"
#include "audio.h"
#include "m_player_lib.h"
#include "overlays/actors/player_actor/m_player.h"
#include "code_variables.h"
extern s32 D_80A090C4_jp[], D_80A090D4_jp[];
extern u16 D_80A090E4_jp[];
extern ActorFunc D_80A091C4_jp[];
extern DoorData D_80A090B0_jp;
extern void aPOFF_rewrite_out_data(Actor*, Game_Play*);
void aPOFF_actor_ct(Actor* thisx, Game_Play* play);
void aPOFF_actor_dt(Actor* thisx, Game_Play* play);
void func_80A084B8_jp(Actor* thisx, u16 se);
void func_80A084E8_jp(Actor* thisx);
s32 func_80A08670_jp(Actor* thisx, Game_Play* play);
s32 aPOFF_check_open(Actor* thisx, Game_Play* play);
void func_80A0890C_jp(Actor* thisx, f32 speed);
void func_80A089D4_jp(Actor* thisx);
void aPOFF_ctrl_light(Actor* thisx);
void func_80A08A40_jp(Actor* thisx, Game_Play* play);
void func_80A08B0C_jp(Actor* thisx, Game_Play* play);
void func_80A08B74_jp(Actor* thisx, Game_Play* play);
void func_80A08C08_jp(Actor* thisx, s32 action);
void func_80A08C24_jp(Actor* thisx, Game_Play* play);
void aPOFF_actor_init(Actor* thisx, Game_Play* play);

#include "m_collision_bg.h"
#include "m_bgm.h"
#include "m_time.h"
#include "m_rcp.h"
#include "sys_matrix.h"
#include "overlays/actors/ovl_Structure/ac_structure.h"

extern BaseSkeletonR* D_80A090A8_jp[2];
extern s32 D_80A090E8_jp[];
extern Gfx* D_80A091D4_jp[];

void func_80A0878C_jp(Actor* thisx, s32 index);
#if 0
ActorProfile Post_Office_Profile = {
    /* */ ACTOR_POST_OFFICE,
    /* */ ACTOR_PART_0,
    /* */ 0,
    /* */ 0x5808,
    /* */ GAMEPLAY_KEEP,
    /* */ sizeof(Post_Office),
    /* */ aPOFF_actor_ct,
    /* */ aPOFF_actor_dt,
    /* */ aPOFF_actor_init,
    /* */ aPOFF_actor_draw,
    /* */ NULL,
};
#endif

void aPOFF_actor_ct(Actor* thisx, Game_Play* play) {
    Post_Office* office = (Post_Office*)thisx;
    s32 winter = common_data.time.season == mTM_SEASON_WINTER;
    SkeletonInfoR* skeleton = &office->keyframe;

    SegmentBaseAddress[6] =
        (u32)common_data.clip.structureClip->getObjectSegment(12)
        + 0x80000000U;

    cKF_SkeletonInfo_R_ct(skeleton, D_80A090A8_jp[winter],
                          NULL, office->work, office->morph);

    func_80A0878C_jp(thisx, 1);

    thisx->world.pos.x += -20.0f;
    thisx->world.pos.z += 20.0f;
    thisx->uncullZoneScale = 500.0f;
    thisx->unk_13C = 500.0f;
    office->request_type = 0;

    func_80A0890C_jp(thisx, 0.0f);
    func_80A08C08_jp(thisx, 0);

    office->keyframe_state = cKF_SkeletonInfo_R_play(skeleton);
    office->saved_frame = 1;
}

void aPOFF_actor_dt(Actor* thisx, Game_Play* play) {
    Post_Office* office = (Post_Office*)thisx;
    common_data.clip.structureClip->removeInstanceProc(common_data.clip.structureClip->objectSegmentTable, 8, 12, thisx);
    common_data.clip.structureClip->removeInstanceProc(common_data.clip.structureClip->paletteSegmentTable, 9, 41, thisx);
    common_data.clip.structureClip->removeInstanceProc(common_data.clip.structureClip->shadowSegmentTable, 8, 12, thisx);
    cKF_SkeletonInfo_R_dt(&office->keyframe);
    thisx->world.pos.x -= -20.0f;
    thisx->world.pos.z -= 20.0f;
}

void func_80A084B8_jp(Actor* thisx, u16 se) {
    sAdo_OngenTrgStart(se, &thisx->world.pos);
}

void func_80A084E8_jp(Actor* thisx) {
    Post_Office* office = (Post_Office*)thisx;
    s32 frame = (s32)office->keyframe.frameControl.currentFrame;
    s32 i;
    s32* frames;
    switch (office->request_type) {
        case 1:
        case 3: frames = D_80A090C4_jp; break;
        default: frames = D_80A090D4_jp; break;
    }
    for (i = 0; i < 4; i++, frames++) {
        if (frame == *frames) {
            func_80A084B8_jp(thisx, D_80A090E4_jp[i]);
            break;
        }
    }
}

void aPOFF_rewrite_out_data(Actor* thisx, Game_Play* play) {
    CommonData* data = &common_data;
    xyz_t pos;

    if (play->unk_1EE3 == 0) {
        data->structureExitDoorData.nextSceneId = data->save.sceneNo;
        data->structureExitDoorData.exitOrientation = 7;
        data->structureExitDoorData.exitType = 0;
        data->structureExitDoorData.params = 2;

        pos.x = thisx->world.pos.x - 64.0f;
        pos.z = thisx->world.pos.z + 64.0f;
        pos.y = mCoBG_GetBgY_OnlyCenter_FromWpos2(pos, 0.0f);

        data->structureExitDoorData.exitPos.x = (s16)pos.x;
        data->structureExitDoorData.exitPos.y = (s16)pos.y;
        data->structureExitDoorData.exitPos.z = (s16)pos.z;
        data->structureExitDoorData.fgName = 0x5808;
        data->structureExitDoorData.wipeType = 1;

        mBGMPsComp_make_ps_wipe(0x28A);
    }
}

s32 func_80A08670_jp(Actor* thisx, Game_Play* play) {
    Actor* player = (Actor*)get_player_actor_withoutCheck(play);
    s32 result = 0;
    f32 dx, dz;
    if (player == NULL) return 0;
    dx = player->world.pos.x - (thisx->world.pos.x - 40.0f);
    dz = player->world.pos.z - (thisx->world.pos.z + 50.0f);
    if ((u16)player->shape.rot.y > 0x4000 && (u16)player->shape.rot.y < 0x8000 && dx * dx + dz * dz < 360.0f && chkTrigger(0x8000)) result = 2;
    return result;
}

s32 aPOFF_check_open(Actor* thisx, Game_Play* play) {
    Post_Office* office = (Post_Office*)thisx;
    s32 result;
    s32 request = office->request_type;

    switch (request) {
        case 0:
            result = func_80A08670_jp(thisx, play);
            break;

        case 5:
            result = 0;
            break;

        default:
            /* Original table is addressed with the request itself, not request - 1. */
            result = D_80A090E8_jp[request];
            break;
    }

    return result;
}

extern mCoBG_unkStruct2* D_80A0916C_jp[];
extern f32 D_80A09184_jp[4], D_FLT_80A09174_jp[4];
void func_80A0878C_jp(Actor* thisx, s32 heightTableIndex) {
    s32 i;
    xyz_t pos;
    s32 j;
    mCoBG_unkStruct2* offsetTable;

    offsetTable = D_80A0916C_jp[heightTableIndex];

    for (i = 0; i < 4; i++) {
        pos.z = D_80A09184_jp[i] + thisx->home.pos.z;

        for (j = 0; j < 4; j++) {
            if (i * 4 + j != 0 && i * 4 + j != 3 && i * 4 + j != 12 && i * 4 + j != 15) {
                pos.x = thisx->home.pos.x + D_FLT_80A09174_jp[j];
                mCoBG_SetPluss5PointOffset_file(pos, *offsetTable, "../ac_post_office_move.c_inc", 300);
            }

            offsetTable++;
        }
    }
}

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/actors/ovl_Post_Office/ac_post_office/func_80A0890C_jp.s")

void func_80A089D4_jp(Actor* thisx) {
    mDemo_Set_house_info(40.0f, 5);
    mDemo_Set_camera(7);
}

void aPOFF_ctrl_light(Actor* thisx) {
    Post_Office* office = (Post_Office*)thisx;
    s32 time = common_data.time.nowSec;

    if (time >= 64800 || time <= 18000) {
        office->light = 1;
    } else {
        office->light = 0;
    }
}

void func_80A08A40_jp(Actor* thisx, Game_Play* play) {
    Post_Office* office = (Post_Office*)thisx;
    s32 request = office->request_type;
    s32 check;
    if (mDemo_Check(3, thisx)) {
        if (request == 4) func_80A0890C_jp(thisx, 1.0f);
        func_80A08C08_jp(thisx, 1);
    } else {
        check = aPOFF_check_open(thisx, play);
        if (check == 2) mDemo_Request(3, thisx, func_80A089D4_jp);
        else if (check == 3) {
            if (request == 4) func_80A0890C_jp(thisx, 1.0f);
            func_80A08C08_jp(thisx, 2);
        }
    }
}

void func_80A08B0C_jp(Actor* thisx, Game_Play* play) {
    Post_Office* office = (Post_Office*)thisx;
    if (thisx == ((Player*)get_player_actor_withoutCheck((Game_Play*)gamePT))->unk_122C((Game_Play*)gamePT)) {
        office->request_type = 3;
        func_80A0890C_jp(thisx, 1.0f);
        func_80A08C08_jp(thisx, 2);
    }
}

void func_80A08B74_jp(Actor* thisx, Game_Play* play) {
    Post_Office* office = (Post_Office*)thisx;
    if (cKF_SkeletonInfo_R_play(&office->keyframe) == 1) {
        if (office->request_type == 3) {
            aPOFF_rewrite_out_data(thisx, play);
            goto_other_scene(play, &D_80A090B0_jp, FALSE);
            func_80A08C08_jp(thisx, 3);
            mDemo_End(thisx);
        } else {
            func_80A08C08_jp(thisx, 0);
        }
        office->request_type = 0;
    }
}

void func_80A08C08_jp(Actor* thisx, s32 action) {
    Post_Office* office = (Post_Office*)thisx;
    office->action_proc = D_80A091C4_jp[action];
}

void func_80A08C24_jp(Actor* thisx, Game_Play* play) {
    Post_Office* office = (Post_Office*)thisx;
    SegmentBaseAddress[6] = (u32)common_data.clip.structureClip->getObjectSegment(12) + 0x80000000U;
    func_80A084E8_jp(thisx);
    office->action_proc(thisx, play);
    aPOFF_ctrl_light(thisx);
}

void aPOFF_actor_init(Actor* thisx, Game_Play* play) {
    mFI_SetFG_common(0xF0EB, thisx->home.pos, 0);
    func_80A08C24_jp(thisx, play);
    thisx->update = func_80A08C24_jp;
}

s32 aPOFF_actor_draw_before(Game_Play* play,
                     SkeletonInfoR* skeleton,
                     s32 jointIndex, Gfx** dlist,
                     u8* displayFlag, void* thisx,
                     s_xyz* rotation, xyz_t* translation) {
    Post_Office* self = (Post_Office*)thisx;
    GraphicsContext* gfxCtx = play->state.gfxCtx;

    if (jointIndex == 1) {
        OPEN_POLY_OPA_DISP(gfxCtx);
        gDPPipeSync(__polyOpa++);

        if (self->light != 0) {
            gDPSetPrimColor(__polyOpa++, 0, 0x78,
                            0xFF, 0xFF, 0x96, 0);
        } else {
            gDPSetPrimColor(__polyOpa++, 0, 0, 0, 0, 0, 0);
        }

        CLOSE_POLY_OPA_DISP(gfxCtx);
    }

    if (jointIndex == 7) {
        *dlist = NULL;
    }

    return 1;
}

s32 aPOFF_actor_draw_after(Game_Play* play,
                     SkeletonInfoR* skeleton,
                     s32 jointIndex, Gfx** dlist,
                     u8* displayFlag, void* thisx,
                     s_xyz* rotation, xyz_t* translation) {
    GraphicsContext* gfxCtx;
    Post_Office* self = (Post_Office*)thisx;
    s32 object;
    u16* palette;
    s32 winter;
    Mtx* mtx;

    gfxCtx = play->state.gfxCtx;

    if (jointIndex == 7) {
        mtx = _Matrix_to_Mtx_new(gfxCtx);

        if (mtx != NULL) {
            object = common_data.clip.structureClip
                         ->getObjectSegment(12);
            palette = common_data.clip.structureClip
                          ->getPalSegment(41);
            winter = common_data.time.season == mTM_SEASON_WINTER;

            _texture_z_light_fog_prim_shadow(gfxCtx);

            OPEN_SHADOW_DISP(gfxCtx);
            gSPSegment(__shadow_gfx++, G_MWO_SEGMENT_8, palette);
            gSPSegment(__shadow_gfx++, G_MWO_SEGMENT_6, object);
            gDPPipeSync(__shadow_gfx++);

            if (self->light != 0) {
                gDPSetPrimColor(__shadow_gfx++, 0, 0x78,
                                0xFF, 0xFF, 0x96, 0);
            } else {
                gDPSetPrimColor(__shadow_gfx++, 0, 0, 0, 0, 0, 0);
            }

            gSPMatrix(__shadow_gfx++, mtx,
                      G_MTX_NOPUSH | G_MTX_LOAD | G_MTX_MODELVIEW);
            gSPDisplayList(__shadow_gfx++, D_80A091D4_jp[winter]);
            CLOSE_SHADOW_DISP(gfxCtx);
        }
    }

    return 1;
}

/* GC post office renderer; original N64 behavior. */
extern ShadowData D_80A09094_jp;

void aPOFF_actor_draw(Actor* thisx, Game_Play* play) {
    GraphicsContext* gfx = play->state.gfxCtx;
    StructureActor* office = (StructureActor*)thisx;
    SkeletonInfoR* skeleton = &office->skeletonInfo;
    Mtx* matrix;
    s32 object;
    u16* palette;
    u8 count = skeleton->skeleton->unk01;

    matrix = GRAPH_ALLOC_NO_ALIGN(gfx, sizeof(Mtx) * count);

    if (matrix != NULL) {
        object = common_data.clip.structureClip->getObjectSegment(0xC);
        palette = common_data.clip.structureClip->getPalSegment(0x29);

        if (matrix != NULL) {
            _texture_z_light_fog_prim(gfx);

            OPEN_POLY_OPA_DISP(gfx);

            gSPSegment(__polyOpa++, 8, palette);
            SegmentBaseAddress[6] = (uintptr_t)object - K0BASE;
            gSPSegment(__polyOpa++, 6, object);

            CLOSE_POLY_OPA_DISP(gfx);

            cKF_Si3_draw_R_SV(play, skeleton, matrix,
                              aPOFF_actor_draw_before,
                              aPOFF_actor_draw_after, thisx);

            Matrix_translate(0.0f, 60.0f, 0.0f, 1);

            common_data.clip.unk_074->unk_04(
                play, &D_80A09094_jp, 0xC);
        }
    }
}
