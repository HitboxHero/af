#include "ac_depart.h"
#include "m_actor_dlftbls.h"
#include "m_object.h"
#include "overlays/gamestates/ovl_play/m_play.h"

void aDPT_actor_ct(Actor* thisx, Game_Play* game_play);
void aDPT_actor_dt(Actor* thisx, Game_Play* game_play);
void aDPT_actor_init(Actor* thisx, Game_Play* game_play);
void aDPT_actor_draw(Actor* thisx, Game_Play* game_play);

#include "m_common_data.h"
#include "m_demo.h"
#include "m_player_lib.h"
#include "m_field_info.h"
#include "m_collision_bg.h"
#include "m_event.h"
#include "m_bgm.h"
#include "audio.h"
#include "code_variables.h"

/* Established GameCube roles, retaining native linker symbols. */
#define aDPT_rewrite_out_data func_80A0229C_jp
#define aDPT_set_talk_info_close_wait func_80A024D8_jp
#define aDPT_set_bgOffset func_80A0262C_jp
#define aDPT_open_wait func_80A027D4_jp
#define aDPT_setup_action func_80A02980_jp
#define aDPT_actor_draw_before func_80A02B78_jp
#define aDPT_actor_draw_after func_80A02C0C_jp

extern s32 func_800C2578_jp(void);

void func_80A0226C_jp(Actor* thisx, u16 se);
s32 func_80A023A0_jp(Game_Play* play);
s32 func_80A023FC_jp(Actor* thisx, Game_Play* play);
void aDPT_set_talk_info_close_wait(Actor* thisx);
void func_80A025EC_jp(Actor* thisx);
void func_80A02738_jp(Actor* thisx, Game_Play* play);
void func_80A02918_jp(Actor* thisx, Game_Play* play);
void func_80A0294C_jp(Actor* thisx, Game_Play* play);
void aDPT_setup_action(Actor* thisx, s32 action);
void func_80A02A88_jp(Actor* thisx, Game_Play* play);
void aDPT_rewrite_out_data(Actor* thisx, Game_Play* play);

#include "overlays/actors/player_actor/m_player.h"
#include "m_time.h"
#include "m_rcp.h"
#include "overlays/actors/ovl_Structure/ac_structure.h"

extern s32 func_800B5F18_jp(Game_Play*);
extern DoorData D_80A02F08_jp;
extern ShadowData D_80A02EEC_jp;
extern mCoBG_unkStruct2* D_80A02FC4_jp[];
extern f32 D_FLT_80A02FCC_jp[24];
extern f32 D_FLT_80A0302C_jp[24];
extern BaseAnimationR* D_80A0308C_jp[];
extern f32 D_FLT_80A03094_jp[4];
extern f32 D_FLT_80A030A4_jp[4];
extern f32 D_FLT_80A030B4_jp[4];
extern ActorFunc D_80A030C4_jp[4];
extern Gfx* D_80A030D4_jp[];

void aDPT_set_bgOffset(Actor*, s32);
void aDPT_open_wait(Actor*, Game_Play*);

s32 aDPT_actor_draw_before(Game_Play*, SkeletonInfoR*, s32, Gfx**,
                     u8*, void*, s_xyz*, xyz_t*);
s32 aDPT_actor_draw_after(Game_Play*, SkeletonInfoR*, s32, Gfx**,
                     u8*, void*, s_xyz*, xyz_t*);
extern BaseSkeletonR* D_80A02F00_jp[2];
void aDPT_set_bgOffset(Actor*, s32);

#if 0
ActorProfile Depart_Profile = {
    /* */ ACTOR_DEPART,
    /* */ ACTOR_PART_0,
    /* */ 0,
    /* */ 0x5807,
    /* */ GAMEPLAY_KEEP,
    /* */ sizeof(Depart),
    /* */ aDPT_actor_ct,
    /* */ aDPT_actor_dt,
    /* */ aDPT_actor_init,
    /* */ aDPT_actor_draw,
    /* */ NULL,
};
#endif

void aDPT_actor_ct(Actor* thisx, Game_Play* play) {
    Depart* shop = (Depart*)thisx;
    Game_Play* game_play = play;
    Actor* player = (Actor*)get_player_actor_withoutCheck(game_play);
    s32 winter = common_data.time.season == mTM_SEASON_WINTER;
    s32 action = 0;
    s32 x;
    s32 z;
    SkeletonInfoR* skeleton = &shop->keyframe;

    SegmentBaseAddress[6] =
        (u32)common_data.clip.structureClip->getObjectSegment(11)
        + 0x80000000U;

    cKF_SkeletonInfo_R_ct(
        skeleton, D_80A02F00_jp[winter],
        NULL, shop->work, shop->morph);

    aDPT_set_bgOffset(thisx, 1);

    thisx->world.pos.x += -20.0f;
    thisx->world.pos.z += -20.0f;
    thisx->uncullZoneScale = 600.0f;
    thisx->unk_140 = 600.0f;
    thisx->unk_144 = 120.0f;

    x = (s32)(thisx->world.pos.x - 62.0f);
    z = (s32)(thisx->world.pos.z + 118.57f);

    if (x == (s32)player->world.pos.x &&
        z == (s32)player->world.pos.z) {
        action = 1;
    }

    aDPT_setup_action(thisx, action);
    shop->keyframe_state = cKF_SkeletonInfo_R_play(skeleton);
    shop->saved_frame = 1;
}

void aDPT_actor_dt(Actor* thisx, Game_Play* play) {
    Depart* shop = (Depart*)thisx;
    common_data.clip.structureClip->removeInstanceProc(common_data.clip.structureClip->objectSegmentTable, 8, 11, thisx);
    common_data.clip.structureClip->removeInstanceProc(common_data.clip.structureClip->paletteSegmentTable, 9, 40, thisx);
    common_data.clip.structureClip->removeInstanceProc(common_data.clip.structureClip->shadowSegmentTable, 8, 11, thisx);
    cKF_SkeletonInfo_R_dt(&shop->keyframe);
    thisx->world.pos.x -= -20.0f;
}

void func_80A0226C_jp(Actor* thisx, u16 se) {
    sAdo_OngenTrgStart(se, &thisx->world.pos);
}

void aDPT_rewrite_out_data(Actor* thisx, Game_Play* play) {
    CommonData* data = &common_data;
    xyz_t pos;

    if (play->unk_1EE3 == 0) {
        data->structureExitDoorData.nextSceneId = data->save.sceneNo;
        data->structureExitDoorData.exitOrientation = 7;
        data->structureExitDoorData.exitType = 0;
        data->structureExitDoorData.params = 3;

        pos.x = thisx->world.pos.x - 62.0f;
        pos.z = thisx->world.pos.z + 118.57f;
        pos.y = mCoBG_GetBgY_OnlyCenter_FromWpos2(pos, 0.0f);

        data->structureExitDoorData.exitPos.x = (s16)pos.x;
        data->structureExitDoorData.exitPos.y = (s16)pos.y;
        data->structureExitDoorData.exitPos.z = (s16)pos.z;
        data->structureExitDoorData.fgName = 0x5807;
        data->structureExitDoorData.wipeType = 1;

        mBGMPsComp_make_ps_wipe(0x28A);
    }
}

s32 func_80A023A0_jp(Game_Play* play) {
    Actor* player = (Actor*)get_player_actor_withoutCheck(play);
    s32 result = FALSE;
    if ((u16)player->world.rot.y > 0x4000 && (u16)player->world.rot.y < 0x8000 && player->speed > 0.0f) {
        result = TRUE;
    }
    return result;
}

s32 func_80A023FC_jp(Actor* thisx, Game_Play* play) {
    Actor* player = (Actor*)get_player_actor_withoutCheck(play);
    s32 result = 0;
    f32 dx, dz;
    if (player == NULL) {
        return 0;
    }
    dx = player->world.pos.x - (thisx->world.pos.x - 38.0f);
    dz = player->world.pos.z - (thisx->world.pos.z + 96.0f);
    if ((u16)player->shape.rot.y > 0x4000 && (u16)player->shape.rot.y < 0x8000 && dx * dx + dz * dz < 240.0f) {
        result = 2;
    }
    else if (dx * dx + dz * dz < 820.0f) {
        result = 1;
    }
    return result;
}

void aDPT_set_talk_info_close_wait(Actor* thisx UNUSED) {
    s32 timeSec;
    Color_RGBA8 color;
    s32 msgNum;

    timeSec = common_data.time.nowSec;

    if (func_8007D318_jp(0) != 0) {
        if (func_800C2578_jp() == 0) {
            msgNum = 0x7D4;
        } else {
            msgNum = 0x7D9;
        }
    } else if (common_data.time.rtcTime.day ==
                   lbRTC_GetDaysByMonth(common_data.time.rtcTime.year,
                                        common_data.time.rtcTime.month) &&
               timeSec >= 0x5460) {
        if (func_800C2578_jp() == 0) {
            msgNum = 0x7D6;
        } else {
            msgNum = 0x7D7;
        }
    } else if (func_800C2578_jp() == 3) {
        msgNum = 0x7D8;
    } else {
        msgNum = 0x7D0;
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

void func_80A025EC_jp(Actor* thisx) {
    Depart* shop = (Depart*)thisx;
    if (func_800C2578_jp() == 2) {
        shop->light = 1;
    }
    else {
        shop->light = 0;
    }
}

void aDPT_set_bgOffset(Actor* thisx, s32 index) {
    mCoBG_unkStruct2* offset;
    xyz_t pos;
    s32 i;

    offset = D_80A02FC4_jp[index];

    /* The native collision helper converts only X/Z to unit coordinates. */
    for (i = 0; i < 24; i++) {
        pos.z = D_FLT_80A0302C_jp[i] + thisx->home.pos.z;
        pos.x = D_FLT_80A02FCC_jp[i] + thisx->home.pos.x;

        mCoBG_SetPluss5PointOffset_file(
            pos, *offset, "../ac_depart_move.c_inc", 349);

        offset++;
    }
}

void func_80A02738_jp(Actor* thisx, Game_Play* play) {
    if (mDemo_Check(7, thisx) != TRUE) {
        if (func_800C2578_jp() == 2) {
            if (func_80A023FC_jp(thisx, play) != 0) {
                aDPT_setup_action(thisx, 3);
            }
        } else if (func_80A023FC_jp(thisx, play) == 2) {
            mDemo_Request(7, thisx, aDPT_set_talk_info_close_wait);
        }
    }
}

void aDPT_open_wait(Actor* thisx, Game_Play* play) {
    Actor* actor = thisx;
    xyz_t pos;

    if (get_player_actor_withoutCheck((Game_Play*)gamePT)
            ->unk_122C((Game_Play*)gamePT) == actor) {
        aDPT_rewrite_out_data(actor, play);
        goto_other_scene(play, &D_80A02F08_jp, 0);
    } else if (!func_800B5F18_jp(play)) {
        if (func_800C2578_jp() != 2) {
            aDPT_setup_action(actor, 2);
        } else if (func_80A023FC_jp(actor, play) != 2) {
            if (func_80A023FC_jp(actor, play) == 0) {
                aDPT_setup_action(actor, 2);
            }
        } else if (func_80A023A0_jp(play)) {
            pos.y = ((Actor*)get_player_actor_withoutCheck(play))->world.pos.y;
            pos.x = actor->world.pos.x - 45.0f;
            pos.z = actor->world.pos.z + 102.5f;
            mPlib_request_main_door_type1(play, &pos, 0x6000, 1, thisx);
        }
    }
}

void func_80A02918_jp(Actor* thisx, Game_Play* play) {
    Depart* shop = (Depart*)thisx;
    if (shop->keyframe_state == 1) {
        aDPT_setup_action(thisx, 0);
    }
}

void func_80A0294C_jp(Actor* thisx, Game_Play* play) {
    Depart* shop = (Depart*)thisx;
    if (shop->keyframe_state == 1) {
        aDPT_setup_action(thisx, 1);
    }
}

void aDPT_setup_action(Actor* thisx, s32 action) {
    f32 speed = D_FLT_80A03094_jp[action];
    s32 isWinter = common_data.time.season == mTM_SEASON_WINTER;

    cKF_SkeletonInfo_R_init(
        &((Depart*)thisx)->keyframe,
        ((Depart*)thisx)->keyframe.skeleton,
        D_80A0308C_jp[isWinter],
        1.0f,
        D_FLT_80A030B4_jp[action],
        D_FLT_80A030A4_jp[action],
        speed, 0.0f, ANIMATION_STOP, NULL);

    switch (action) {
        case 2:
            func_80A0226C_jp(thisx, 0x44C);
            break;
        case 3:
            func_80A0226C_jp(thisx, 0x44B);
            break;
    }

    ((Depart*)thisx)->action_proc = D_80A030C4_jp[action];
    ((Depart*)thisx)->action = action;
}

void func_80A02A88_jp(Actor* thisx, Game_Play* play) {
    Depart* shop = (Depart*)thisx;
    SegmentBaseAddress[6] = (u32)common_data.clip.structureClip->getObjectSegment(11) + 0x80000000U;
    shop->keyframe_state = cKF_SkeletonInfo_R_play(&shop->keyframe);
    shop->saved_frame = (s32)shop->keyframe.frameControl.currentFrame;
    shop->action_proc(thisx, play);
    func_80A025EC_jp(thisx);
}

void aDPT_actor_init(Actor* thisx, Game_Play* play) {
    mFI_SetFG_common(0xF0E6, thisx->home.pos, 0);
    func_80A02A88_jp(thisx, play);
    thisx->update = func_80A02A88_jp;
}

s32 aDPT_actor_draw_before(Game_Play* play,
                     SkeletonInfoR* skeleton UNUSED,
                     s32 jointIndex, Gfx** dlist,
                     u8* displayFlag UNUSED, void* thisx,
                     s_xyz* rotation UNUSED,
                     xyz_t* translation UNUSED) {
    Depart* self = (Depart*)thisx;
    GraphicsContext* gfxCtx = play->state.gfxCtx;

    if (jointIndex == 1) {
        OPEN_POLY_OPA_DISP(gfxCtx);
        gDPPipeSync(__polyOpa++);

        if (self->light != 0) {
            gDPSetPrimColor(__polyOpa++, 0, 0xFF,
                            0xFF, 0xFF, 0xDC, 0);
        } else {
            gDPSetPrimColor(__polyOpa++, 0, 0, 0, 0, 0, 0);
        }

        CLOSE_POLY_OPA_DISP(gfxCtx);
    } else if (jointIndex == 7) {
        *dlist = NULL;
    }

    return 1;
}

s32 aDPT_actor_draw_after(Game_Play* play,
                     SkeletonInfoR* skeleton UNUSED,
                     s32 jointIndex, Gfx** dlist UNUSED,
                     u8* displayFlag UNUSED, void* thisx,
                     s_xyz* rotation UNUSED,
                     xyz_t* translation UNUSED) {
    GraphicsContext* gfxCtx;
    Depart* self = (Depart*)thisx;
    s32 object;
    u16* palette;
    s32 isWinter;
    Mtx* mtx;

    gfxCtx = play->state.gfxCtx;

    if (jointIndex == 7) {
        mtx = _Matrix_to_Mtx_new(gfxCtx);

        if (mtx != NULL) {
            object = common_data.clip.structureClip
                         ->getObjectSegment(STRUCTURE_TYPE_DEPART);
            palette = common_data.clip.structureClip
                          ->getPalSegment(STRUCTURE_PALETTE_DEPART);
            isWinter = common_data.time.season == mTM_SEASON_WINTER;

            _texture_z_light_fog_prim_shadow(gfxCtx);

            OPEN_SHADOW_DISP(gfxCtx);
            gSPSegment(__shadow_gfx++, G_MWO_SEGMENT_8, palette);
            gSPSegment(__shadow_gfx++, G_MWO_SEGMENT_6, object);
            gDPPipeSync(__shadow_gfx++);

            if (self->light != 0) {
                gDPSetPrimColor(__shadow_gfx++, 0, 0x78,
                                0xFF, 0xFF, 0xDC, 0);
            } else {
                gDPSetPrimColor(__shadow_gfx++, 0, 0, 0, 0, 0, 0);
            }

            gSPMatrix(__shadow_gfx++, mtx,
                      G_MTX_NOPUSH | G_MTX_LOAD | G_MTX_MODELVIEW);
            gSPDisplayList(__shadow_gfx++, D_80A030D4_jp[isWinter]);
            CLOSE_SHADOW_DISP(gfxCtx);
        }
    }

    return 1;
}

void aDPT_actor_draw(Actor* thisx, Game_Play* play) {
    GraphicsContext* gfxCtx = play->state.gfxCtx;
    Depart* self = (Depart*)thisx;
    SkeletonInfoR* skeletonInfo = &self->keyframe;
    Mtx* mtx;
    s32 object;
    u16* palette;
    u8 numberOfDisplayLists = skeletonInfo->skeleton->unk01;

    mtx = GRAPH_ALLOC_NO_ALIGN(
        gfxCtx, sizeof(Mtx) * numberOfDisplayLists);

    if (mtx != NULL) {
        object = common_data.clip.structureClip
                     ->getObjectSegment(STRUCTURE_TYPE_DEPART);
        palette = common_data.clip.structureClip
                      ->getPalSegment(STRUCTURE_PALETTE_DEPART);

        _texture_z_light_fog_prim_npc(gfxCtx);

        OPEN_POLY_OPA_DISP(gfxCtx);
        gSPSegment(__polyOpa++, G_MWO_SEGMENT_8, palette);
        SegmentBaseAddress[6] = (uintptr_t)OS_PHYSICAL_TO_K0(object);
        gSPSegment(__polyOpa++, G_MWO_SEGMENT_6, object);
        CLOSE_POLY_OPA_DISP(gfxCtx);

        cKF_Si3_draw_R_SV(play, skeletonInfo, mtx,
                          aDPT_actor_draw_before, aDPT_actor_draw_after, self);

        common_data.clip.unk_074->unk_04(
            play, &D_80A02EEC_jp, STRUCTURE_TYPE_DEPART);
    }
}
