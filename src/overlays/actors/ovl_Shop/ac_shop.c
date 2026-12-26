#include "ac_shop.h"
#include "m_actor_dlftbls.h"
#include "m_object.h"
#include "overlays/gamestates/ovl_play/m_play.h"

void aSHOP_actor_ct(Actor* thisx, Game_Play* game_play);
void aSHOP_actor_dt(Actor* thisx, Game_Play* game_play);
void aSHOP_actor_init(Actor* thisx, Game_Play* game_play);
void aSHOP_actor_draw(Actor* thisx, Game_Play* game_play);

#include "m_common_data.h"
#include "m_demo.h"
#include "m_player_lib.h"
#include "m_field_info.h"
#include "m_collision_bg.h"
#include "m_event.h"
#include "m_bgm.h"
#include "audio.h"
#include "code_variables.h"

extern s32 func_800C2578_jp(void);
extern void func_80A0E1F0_jp(Actor*);

s32 func_80A0DFD0_jp(Game_Play* play);
s32 func_80A0E02C_jp(Actor* thisx, Game_Play* play);
void func_80A0E0DC_jp(Actor* thisx);
void func_80A0E2B4_jp(Actor* thisx, Game_Play* play);
void func_80A0E440_jp(Actor* thisx, Game_Play* play);
void func_80A0E474_jp(Actor* thisx, Game_Play* play);
void func_80A0E4A8_jp(Actor* thisx, s32 action);
void func_80A0E564_jp(Actor* thisx, Game_Play* play);
void func_80A0DED4_jp(Actor* thisx, Game_Play* play);

#include "overlays/actors/player_actor/m_player.h"
extern DoorData D_80A0E9E8_jp;

#include "m_time.h"
#include "m_rcp.h"
#include "overlays/actors/ovl_Structure/ac_structure.h"
extern s32 func_8007D650_jp(void);
extern mCoBG_unkStruct2* D_80A0EA6C_jp[];
extern f32 D_FLT_80A0EA74_jp[4];
extern f32 D_80A0EA84_jp[4];
extern ShadowData D_80A0E9CC_jp;
extern BaseAnimationR* D_80A0EA94_jp[];
extern f32 D_FLT_80A0EA9C_jp[], D_FLT_80A0EAAC_jp[], D_FLT_80A0EABC_jp[];
extern ActorFunc D_80A0EACC_jp[];
extern Gfx* D_80A0EADC_jp[];
void func_80A0DD54_jp(Actor*, s32);
s32 func_80A0E654_jp(Game_Play*, SkeletonInfoR*, s32, Gfx**, u8*, void*, s_xyz*, xyz_t*);
s32 func_80A0E6E8_jp(Game_Play*, SkeletonInfoR*, s32, Gfx**, u8*, void*, s_xyz*, xyz_t*);

extern BaseSkeletonR* D_80A0E9E0_jp[2];

#if 0
ActorProfile Shop_Profile = {
    /* */ ACTOR_SHOP,
    /* */ ACTOR_PART_0,
    /* */ 0,
    /* */ 0x5804,
    /* */ GAMEPLAY_KEEP,
    /* */ sizeof(Shop),
    /* */ aSHOP_actor_ct,
    /* */ aSHOP_actor_dt,
    /* */ aSHOP_actor_init,
    /* */ aSHOP_actor_draw,
    /* */ NULL,
};
#endif

void aSHOP_actor_ct(Actor* thisx, Game_Play* play) {
    Shop* shop = (Shop*)thisx;
    Game_Play* game_play = play;
    Actor* player = (Actor*)get_player_actor_withoutCheck(game_play);
    s32 winter = common_data.time.season == mTM_SEASON_WINTER;
    s32 action = 1;
    s32 x;
    s32 z;
    SkeletonInfoR* skeleton = &shop->keyframe;

    SegmentBaseAddress[6] =
        (u32)common_data.clip.structureClip->getObjectSegment(8)
        + 0x80000000U;

    cKF_SkeletonInfo_R_ct(skeleton, D_80A0E9E0_jp[winter],
                          NULL, shop->work, shop->morph);

    func_80A0DD54_jp(thisx, 1);

    thisx->world.pos.x += -20.0f;
    thisx->world.pos.z += 20.0f;
    thisx->uncullZoneScale = 550.0f;
    thisx->unk_140 = 550.0f;
    thisx->unk_144 = 80.0f;

    if (func_800C2578_jp() != 2) {
        action = 0;
    }

    x = (s32)(thisx->world.pos.x - 68.29f);
    z = (s32)(thisx->world.pos.z + 68.29f);

    if (x == (s32)player->world.pos.x &&
        z == (s32)player->world.pos.z) {
        action = 1;
    }

    func_80A0E4A8_jp(thisx, action);
    shop->keyframe_state = cKF_SkeletonInfo_R_play(skeleton);
    shop->saved_frame = 1;
}

void aSHOP_actor_dt(Actor* thisx, Game_Play* play) {
    Shop* shop = (Shop*)thisx;
    common_data.clip.structureClip->removeInstanceProc(common_data.clip.structureClip->objectSegmentTable, 8, 8, thisx);
    common_data.clip.structureClip->removeInstanceProc(common_data.clip.structureClip->paletteSegmentTable, 9, 37, thisx);
    common_data.clip.structureClip->removeInstanceProc(common_data.clip.structureClip->shadowSegmentTable, 8, 8, thisx);
    cKF_SkeletonInfo_R_dt(&shop->keyframe);
    thisx->world.pos.x -= -20.0f;
    thisx->world.pos.z -= 20.0f;
}

/* GameCube counterpart: aSHOP_set_bgOffset. */
void func_80A0DD54_jp(Actor* thisx, s32 heightTableIndex) {
    s32 i;
    s32 j;
    mCoBG_unkStruct2* offsetTable;
    xyz_t pos;

    offsetTable = D_80A0EA6C_jp[heightTableIndex];

    for (i = 0; i < 4; i++) {
        pos.z = D_80A0EA84_jp[i] + thisx->home.pos.z;

        for (j = 0; j < 4; j++) {
            if (i * 4 + j != 0 && i * 4 + j != 3 && i * 4 + j != 12 && i * 4 + j != 15) {
                pos.x = thisx->home.pos.x + D_FLT_80A0EA74_jp[j];
                mCoBG_SetPluss5PointOffset_file(pos, *offsetTable, "../ac_shop_move.c_inc", 162);
            }

            offsetTable++;
        }
    }
}

/* GameCube counterpart: aSHOP_rewrite_out_data. */
void func_80A0DED4_jp(Actor* thisx, Game_Play* game_play) {
    CommonData* data = &common_data;
    xyz_t pos;

    if (game_play->unk_1EE3 == 0) {
        data->structureExitDoorData.nextSceneId = data->save.sceneNo;
        data->structureExitDoorData.exitOrientation = 7;
        data->structureExitDoorData.exitType = 0;
        data->structureExitDoorData.params = 3;

        pos.x = thisx->world.pos.x - 68.29f;
        pos.z = thisx->world.pos.z + 68.29f;
        pos.y = mCoBG_GetBgY_OnlyCenter_FromWpos2(pos, 0.0f);

        data->structureExitDoorData.exitPos.x = (s16)pos.x;
        data->structureExitDoorData.exitPos.y = (s16)pos.y;
        data->structureExitDoorData.exitPos.z = (s16)pos.z;
        data->structureExitDoorData.fgName = 0x5804;
        data->structureExitDoorData.wipeType = 1;

        mBGMPsComp_make_ps_wipe(0x28A);
    }
}

s32 func_80A0DFD0_jp(Game_Play* play) {
    Actor* player = (Actor*)get_player_actor_withoutCheck(play);
    s32 result = FALSE;
    if ((u16)player->world.rot.y > 0x4000 && (u16)player->world.rot.y < 0x8000 && player->speed > 0.0f) {
        result = TRUE;
    }
    return result;
}

s32 func_80A0E02C_jp(Actor* thisx, Game_Play* play) {
    Actor* player = (Actor*)get_player_actor_withoutCheck(play);
    s32 result = 0;
    f32 dx, dz;
    if (player == NULL) {
        return 0;
    }
    dx = player->world.pos.x - (thisx->world.pos.x - 38.0f);
    dz = player->world.pos.z - (thisx->world.pos.z + 42.0f);
    if ((u16)player->shape.rot.y > 0x4000 && (u16)player->shape.rot.y < 0x8000 && dx * dx + dz * dz < 550.0f) {
        result = 1;
    }
    return result;
}

/* GameCube counterpart: aSHOP_set_talk_info_close_wait. */
void func_80A0E0DC_jp(Actor* thisx UNUSED) {
    s32 timeSec;
    Color_RGBA8 color;
    s32 msgNum;

    timeSec = common_data.time.nowSec;

    if (func_8007D318_jp(0) != 0) {
        if (func_800C2578_jp() == 0) {
            msgNum = 0x7D1;
        } else {
            msgNum = 0x7D9;
        }
    } else if ((common_data.time.rtcTime.day ==
                lbRTC_GetDaysByMonth(common_data.time.rtcTime.year, common_data.time.rtcTime.month)) &&
               timeSec >= 0x5460) {
        if (func_800C2578_jp() == 0) {
            msgNum = 0x7D6;
        } else {
            msgNum = 0x7D7;
        }
    } else if (func_800C2578_jp() == 3) {
        msgNum = 0x7D8;
    } else {
        msgNum = 0x7CD;
    }

    mDemo_Set_msg_num(msgNum);
    mDemo_Set_talk_display_name(0);
    mDemo_Set_camera(1);
    mPlib_Set_able_hand_all_item_in_demo(1);
    mDemo_Set_ListenAble();

    color.r = 0x91;
    color.g = 0x3C;
    color.b = 0x28;
    color.a = 0xFF;

    mDemo_Set_talk_window_color(&color);
}

/* Native light update; GameCube aSHOP_ctrl_light returns the light decision instead. */
void func_80A0E1F0_jp(Actor* thisx) {
    s32 timeSec = common_data.time.nowSec;
    Shop* this = (Shop*)thisx;

    if (func_8007D650_jp() == 1) {
        this->light = 0;

        if (func_800C2578_jp() == 2 && ((timeSec >= mTM_TIME_TO_SEC(18, 0, 0) || timeSec < mTM_TIME_TO_SEC(5, 0, 0)))) {
            this->light = 1;
        }
    } else if (timeSec < mTM_TIME_TO_SEC(18, 0, 0) || timeSec >= mTM_TIME_TO_SEC(22, 0, 0)) {
        this->light = 0;
    } else if (func_800C2578_jp() == 2) {
        this->light = 1;
    } else {
        this->light = 0;
    }
}

void func_80A0E2B4_jp(Actor* thisx, Game_Play* play) {
    if (mDemo_Check(7, thisx) != TRUE) {
        if (func_800C2578_jp() == 2) {
            func_80A0E4A8_jp(thisx, 3);
        }
        else if (func_80A0E02C_jp(thisx, play) != 0) {
            mDemo_Request(7, thisx, func_80A0E0DC_jp);
        }
    }
}

void func_80A0E334_jp(Actor* thisx, Game_Play* play) {
    xyz_t pos;
    if (get_player_actor_withoutCheck((Game_Play*)gamePT)->unk_122C((Game_Play*)gamePT) == thisx) {
        func_80A0DED4_jp(thisx, play);
        goto_other_scene(play, &D_80A0E9E8_jp, 0);
    } else if (func_80A0E02C_jp(thisx, play) == 0 || func_80A0DFD0_jp(play) == 0) {
        if (func_800C2578_jp() != 2) {
            func_80A0E4A8_jp(thisx, 2);
        }
    } else {
        pos.x = thisx->world.pos.x - 50.0f;
        pos.y = ((Actor*)get_player_actor_withoutCheck(play))->world.pos.y;
        pos.z = thisx->world.pos.z + 50.0f;
        mPlib_request_main_door_type1(play, &pos, 0x6000, 1, thisx);
    }
}

void func_80A0E440_jp(Actor* thisx, Game_Play* play) {
    Shop* shop = (Shop*)thisx;
    if (shop->keyframe_state == 1) {
        func_80A0E4A8_jp(thisx, 0);
    }
}

void func_80A0E474_jp(Actor* thisx, Game_Play* play) {
    Shop* shop = (Shop*)thisx;
    if (shop->keyframe_state == 1) {
        func_80A0E4A8_jp(thisx, 1);
    }
}

/* GameCube counterpart: aSHOP_setup_action. */
void func_80A0E4A8_jp(Actor* thisx, s32 processIndex) {
    f32 speed = D_FLT_80A0EA9C_jp[processIndex];
    s32 isWinter = common_data.time.season == mTM_SEASON_WINTER;

    cKF_SkeletonInfo_R_init(&((Shop*)thisx)->keyframe, ((Shop*)thisx)->keyframe.skeleton,
                            D_80A0EA94_jp[isWinter], 1.0f, D_FLT_80A0EABC_jp[processIndex],
                            D_FLT_80A0EAAC_jp[processIndex], speed, 0.0f, ANIMATION_STOP, NULL);

    ((Shop*)thisx)->action_proc = D_80A0EACC_jp[processIndex];
    ((Shop*)thisx)->action = processIndex;
}

void func_80A0E564_jp(Actor* thisx, Game_Play* play) {
    Shop* shop = (Shop*)thisx;
    SegmentBaseAddress[6] = (u32)common_data.clip.structureClip->getObjectSegment(8) + 0x80000000U;
    shop->keyframe_state = cKF_SkeletonInfo_R_play(&shop->keyframe);
    shop->saved_frame = (s32)shop->keyframe.frameControl.currentFrame;
    shop->action_proc(thisx, play);
    func_80A0E1F0_jp(thisx);
}

void aSHOP_actor_init(Actor* thisx, Game_Play* play) {
    mFI_SetFG_common(0xF0E3, thisx->home.pos, 0);
    func_80A0E564_jp(thisx, play);
    thisx->update = func_80A0E564_jp;
}

/* GameCube counterpart: aSHOP_actor_draw_before. */
s32 func_80A0E654_jp(Game_Play* game_play, SkeletonInfoR* skeletonInfo UNUSED, s32 jointIndex, Gfx** dlist,
                            u8* displayBufferFlag UNUSED, void* thisx, s_xyz* rotation UNUSED,
                            xyz_t* translation UNUSED) {
    Shop* this = (Shop*)thisx;
    GraphicsContext* gfxCtx = game_play->state.gfxCtx;

    if (jointIndex == 5) {
        OPEN_POLY_OPA_DISP(gfxCtx);
        gDPPipeSync(__polyOpa++);

        if (this->light != 0) {
            gDPSetEnvColor(__polyOpa++, 0xFF, 0xFF, 0x96, 0x78);
        } else {
            gDPSetEnvColor(__polyOpa++, 0x00, 0x00, 0x00, 0x00);
        }

        CLOSE_POLY_OPA_DISP(gfxCtx);
    } else if (jointIndex == 6) {
        *dlist = NULL;
    }

    return 1;
}

/* GameCube counterpart: aSHOP_actor_draw_after. */
s32 func_80A0E6E8_jp(Game_Play* game_play, SkeletonInfoR* skeletonInfo UNUSED, s32 jointIndex, Gfx** dlist UNUSED,
                           u8* displayBufferFlag UNUSED, void* thisx, s_xyz* rotation UNUSED,
                           xyz_t* translation UNUSED) {
    GraphicsContext* gfxCtx;
    Shop* this = (Shop*)thisx;
    s32 object;
    u16* palette;
    s32 isWinter;
    Mtx* mtx;

    gfxCtx = game_play->state.gfxCtx;

    if (jointIndex == 6) {
        mtx = _Matrix_to_Mtx_new(gfxCtx);

        if (mtx != NULL) {
            object = common_data.clip.structureClip->getObjectSegment(STRUCTURE_TYPE_SHOP);
            palette = common_data.clip.structureClip->getPalSegment(STRUCTURE_PALETTE_SHOP);
            isWinter = common_data.time.season == mTM_SEASON_WINTER;

            _texture_z_light_fog_prim_shadow(gfxCtx);

            OPEN_SHADOW_DISP(gfxCtx);
            gSPSegment(__shadow_gfx++, G_MWO_SEGMENT_8, palette);
            gSPSegment(__shadow_gfx++, G_MWO_SEGMENT_6, object);
            gDPPipeSync(__shadow_gfx++);

            if (this->light != 0) {
                gDPSetPrimColor(__shadow_gfx++, 0, 0x78, 0xFF, 0xFF, 0x96, 0x00);
            } else {
                gDPSetPrimColor(__shadow_gfx++, 0, 0, 0x00, 0x00, 0x00, 0x00);
            }

            gSPMatrix(__shadow_gfx++, mtx, G_MTX_NOPUSH | G_MTX_LOAD | G_MTX_MODELVIEW);
            gSPDisplayList(__shadow_gfx++, D_80A0EADC_jp[isWinter]);
            CLOSE_SHADOW_DISP(gfxCtx);
        }
    }

    return 1;
}

void aSHOP_actor_draw(Actor* thisx, Game_Play* game_play) {
    GraphicsContext* gfxCtx = game_play->state.gfxCtx;
    Shop* this = (Shop*)thisx;
    SkeletonInfoR* skeletonInfo = &this->keyframe;
    Mtx* mtx;
    s32 object;
    u16* palette;
    u8 numberOfDisplayLists = skeletonInfo->skeleton->unk01;

    mtx = GRAPH_ALLOC_NO_ALIGN(gfxCtx, sizeof(Mtx) * numberOfDisplayLists);

    if (mtx != NULL) {
        object = common_data.clip.structureClip->getObjectSegment(STRUCTURE_TYPE_SHOP);
        palette = common_data.clip.structureClip->getPalSegment(STRUCTURE_PALETTE_SHOP);

        _texture_z_light_fog_prim_npc(gfxCtx);

        OPEN_POLY_OPA_DISP(gfxCtx);
        gSPSegment(__polyOpa++, G_MWO_SEGMENT_8, palette);
        SegmentBaseAddress[6] = (uintptr_t)OS_PHYSICAL_TO_K0(object);
        gSPSegment(__polyOpa++, G_MWO_SEGMENT_6, object);
        CLOSE_POLY_OPA_DISP(gfxCtx);

        cKF_Si3_draw_R_SV(game_play, skeletonInfo, mtx, func_80A0E654_jp, func_80A0E6E8_jp, this);

        common_data.clip.unk_074->unk_04(game_play, &D_80A0E9CC_jp, STRUCTURE_TYPE_SHOP);
    }
}
