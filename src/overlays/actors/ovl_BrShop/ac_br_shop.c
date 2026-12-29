#include "gfx.h"
#include "m_rcp.h"
#include "sys_matrix.h"
#include "m_lib.h"
#include "unknown_structs.h"
#include "overlays/actors/ovl_Structure/ac_structure.h"
#include "m_police_box.h"

/* Established GameCube role names, original native linker symbols. */
#define aBRS_set_bgOffset func_809FECD4_jp
#include "m_name_table.h"
#include "m_snowman.h"
#include "ac_br_shop.h"
#include "m_actor_dlftbls.h"
#include "m_object.h"
#include "overlays/gamestates/ovl_play/m_play.h"

void aBRS_actor_ct(Actor* thisx, Game_Play* game_play);
void aBRS_actor_dt(Actor* thisx, Game_Play* game_play);
void aBRS_actor_init(Actor* thisx, Game_Play* game_play);
void aBRS_actor_draw(Actor* thisx, Game_Play* game_play);

#include "m_common_data.h"
#include "m_field_info.h"
#include "m_player_lib.h"

#include "m_demo.h"
#include "m_event.h"
#include "m_bgm.h"
#include "code_variables.h"
#include "overlays/actors/player_actor/m_player.h"
extern DoorData D_809FF978_jp;
extern void func_809FEAEC_jp(Actor*, s32);
extern void func_8007D58C_jp(void);
extern void func_80081E48_jp(s32);
extern s32 func_809FF034_jp(Actor*);
extern void func_809FF330_jp(Actor*, s32);
extern void func_809FEED4_jp(Actor*, Game_Play*);
extern void func_809FF3EC_jp(Actor*, Game_Play*);
extern s32 func_800B5F18_jp(Game_Play*);
s32 func_809FEF90_jp(Actor* thisx, Game_Play* play);
void func_809FF0B4_jp(Actor* thisx);
void func_809FF120_jp(Actor* thisx, Game_Play* play);
void func_809FF1C8_jp(Actor* thisx, Game_Play* play);
void func_809FF2C8_jp(Actor* thisx, Game_Play* play);
void func_809FF2FC_jp(Actor* thisx, Game_Play* play);

#include "m_collision_bg.h"
extern mCoBG_unkStruct2* D_809FF9CC_jp[2];
extern f32 D_FLT_809FF9D4_jp[3], D_FLT_809FF9E0_jp[3];

#if 0
ActorProfile BrShop_Profile = {
    /* */ ACTOR_BR_SHOP,
    /* */ ACTOR_PART_0,
    /* */ 0,
    /* */ 0x5826,
    /* */ GAMEPLAY_KEEP,
    /* */ sizeof(BrShop),
    /* */ aBRS_actor_ct,
    /* */ aBRS_actor_dt,
    /* */ aBRS_actor_init,
    /* */ aBRS_actor_draw,
    /* */ NULL,
};
#endif


#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/actors/ovl_BrShop/ac_br_shop/aBRS_actor_ct.s")

void aBRS_actor_dt(Actor* thisx, Game_Play* play) {
    BrShop* shop = (BrShop*)thisx;
    common_data.clip.structureClip->removeInstanceProc(common_data.clip.structureClip->objectSegmentTable, 8, 23, thisx);
    common_data.clip.structureClip->removeInstanceProc(common_data.clip.structureClip->paletteSegmentTable, 9, 64, thisx);
    common_data.clip.structureClip->removeInstanceProc(common_data.clip.structureClip->shadowSegmentTable, 8, 23, thisx);
    func_809FEAEC_jp(thisx, FALSE);
    cKF_SkeletonInfo_R_dt(&shop->keyframe);
    func_8007D58C_jp();
    if (common_data.save.eventSaveInfo.brokerUsed >= 3) {
        func_80081E48_jp(0x3E);
    }
}

void func_809FEAEC_jp(Actor* thisx, s32 enable) {
    u16* item;
    s32 isBuriedItem;
    xyz_t pos;

    xyz_t_move(&pos, &thisx->world.pos);
    pos.z += 80.0f;
    if (enable == 0) {
        mFI_SetFG_common(0, pos, 1);
        return;
    }
    item = mFI_GetUnitFG(pos);
    if (item != NULL) {
        if (mSN_ClearSnowman(item) == 0) {
            isBuriedItem = *item >= 0x2A;
            if (!isBuriedItem || !(isBuriedItem = *item < 0x43)) {
                isBuriedItem = *item == 0x5C;
            }
            if (isBuriedItem == 1) {
                mPB_keep_item(bg_item_fg_sub_dig2take_conv(*item));
                mFI_SetFG_common(0xFFFF, pos, 1);
                mFI_Wpos2DepositOFF(pos);
                return;
            }
            mFI_Wpos2DepositOFF(pos);
            mPB_keep_item(*item);
            mFI_SetFG_common(0xFFFF, pos, 1);
            return;
        }
        mFI_SetFG_common(0xFFFF, pos, 1);
    }
}

void aBRS_set_bgOffset(Actor* thisx, s32 index) {
    s32 i;
    xyz_t pos;
    mCoBG_unkStruct2* offset = D_809FF9CC_jp[index];

    /* The native collision helper converts only X/Z to unit coordinates. */
    for (i = 0; i < 3; i++) {
        pos.z = D_FLT_809FF9E0_jp[i] + thisx->home.pos.z;

        pos.x = D_FLT_809FF9D4_jp[0] + thisx->home.pos.x;
        mCoBG_SetPluss5PointOffset_file(
            pos, *offset, "../ac_br_shop_move.c_inc", 202);
        offset++;

        pos.x = D_FLT_809FF9D4_jp[1] + thisx->home.pos.x;
        mCoBG_SetPluss5PointOffset_file(
            pos, *offset, "../ac_br_shop_move.c_inc", 206);
        offset++;

        pos.x = D_FLT_809FF9D4_jp[2] + thisx->home.pos.x;
        mCoBG_SetPluss5PointOffset_file(
            pos, *offset, "../ac_br_shop_move.c_inc", 210);
        offset++;
    }
}

/* Record the outdoor return position before entering the broker tent. */
void func_809FEED4_jp(Actor* thisx, Game_Play* play) {
    DoorData* door = &common_data.structureExitDoorData;
    if (play->unk_1EE3 == 0) {
        xyz_t pos;
        door->nextSceneId = common_data.save.sceneNo;
        door->exitOrientation = 0;
        door->exitType = 0;
        door->params = 3;
        pos.x = thisx->world.pos.x;
        pos.z = thisx->world.pos.z + 100.0f;
        pos.y = thisx->world.pos.y;
        door->exitPos.x = pos.x;
        door->exitPos.y = pos.y;
        door->exitPos.z = pos.z;
        door->fgName = 0x5826;
        door->wipeType = 1;
        mBGMPsComp_make_ps_wipe(0x28A);
    }
}

/* Check the player-facing angle and distance to the tent entrance. */
s32 func_809FEF90_jp(Actor* thisx, Game_Play* play) {
    Actor* player = (Actor*)get_player_actor_withoutCheck(play);
    s32 result = FALSE;
    f32 dx, dz;
    if (player == NULL) {
        return FALSE;
    }
    dx = player->world.pos.x - thisx->world.pos.x;
    dz = player->world.pos.z - (thisx->world.pos.z + 60.0f);
    if ((u16)player->shape.rot.y > 0x6000 && (u16)player->shape.rot.y < 0xA000 && dx * dx + dz * dz < 800.0f) {
        result = TRUE;
    }
    return result;
}

/* Check the broker event and its original closing time. */
s32 func_809FF034_jp(Actor* thisx) {
    s32 result = 1;
    lbRTC_time_c time;
    BrShop* shop = (BrShop*)thisx;
    if (func_8007D318_jp(2) != 0) {
        time = common_data.save.eventSaveInfo.brokerEndTime;
        if (shop->eventFlag != 1 || lbRTC_IsOverRTC(&time) == 0) {
            result = 2;
        }
    }
    return result;
}

void func_809FF0B4_jp(Actor* thisx) {
    Color_RGBA8 color;
    mDemo_Set_msg_num(0x7D5);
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

void func_809FF120_jp(Actor* thisx, Game_Play* play) {
    if (mDemo_Check(7, thisx) != TRUE) {
        if (func_809FF034_jp(thisx) == 2) {
            func_809FF330_jp(thisx, 3);
        } else if (mDemo_Check(7, thisx) == FALSE) {
            s32 angle = thisx->yawTowardsPlayer;

            if ((angle >= 0 ? angle : -angle) < 0x2000) {
                mDemo_Request(7, thisx, func_809FF0B4_jp);
            }
        }
    }
}


void func_809FF1C8_jp(Actor* thisx, Game_Play* play) {
    xyz_t pos;
    if (get_player_actor_withoutCheck((Game_Play*)gamePT)->unk_122C((Game_Play*)gamePT) == thisx) {
        func_809FEED4_jp(thisx, play);
        goto_other_scene(play, &D_809FF978_jp, 1);
    } else if (!func_800B5F18_jp(play)) {
        if (!func_809FEF90_jp(thisx, play)) {
            if (func_809FF034_jp(thisx) != 2) {
                func_809FF330_jp(thisx, 2);
            }
        } else {
            pos.x = thisx->world.pos.x;
            pos.y = ((Actor*)get_player_actor_withoutCheck(play))->world.pos.y;
            pos.z = thisx->world.pos.z + 64.0f;
            mPlib_request_main_door_type1(play, &pos, -0x8000, 1, thisx);
        }
    }
}

void func_809FF2C8_jp(Actor* thisx, Game_Play* play) {
    BrShop* shop = (BrShop*)thisx;
    if (shop->keyframe_state == 1) {
        func_809FF330_jp(thisx, 0);
    }
}

void func_809FF2FC_jp(Actor* thisx, Game_Play* play) {
    BrShop* shop = (BrShop*)thisx;
    if (shop->keyframe_state == 1) {
        func_809FF330_jp(thisx, 1);
    }
}

void func_809FF330_jp(Actor* thisx, s32 action) {
    extern ActorFunc D_809FF9EC_jp[];
    extern BaseAnimationR* D_809FF9FC_jp[];
    extern f32 D_FLT_809FFA04_jp[], D_FLT_809FFA14_jp[], D_FLT_809FFA24_jp[];
    s32 winter = common_data.time.season == 3;

    cKF_SkeletonInfo_R_init(&((BrShop*)thisx)->keyframe, ((BrShop*)thisx)->keyframe.skeleton,
        D_809FF9FC_jp[winter], D_FLT_809FFA04_jp[action],
        D_FLT_809FFA14_jp[action], D_FLT_809FFA04_jp[action], D_FLT_809FFA24_jp[action],
        0.0f, ANIMATION_STOP, NULL);
    ((BrShop*)thisx)->action_proc = D_809FF9EC_jp[action];
    ((BrShop*)thisx)->action = action;
}

/* Native visitor-shop update, including the local event NPC flag. */
void func_809FF3EC_jp(Actor* thisx, Game_Play* game_play2) {
    Game_Play* game_play = game_play2;
    BrShop* this = (BrShop*)thisx;
    Actor* player = (Actor*)get_player_actor_withoutCheck(game_play);
    s32 blockX;
    s32 blockZ;
    s32 playerBlockX;
    s32 playerBlockZ;

    mFI_Wpos2BlockNum(&blockX, &blockZ, thisx->world.pos);
    mFI_Wpos2BlockNum(&playerBlockX, &playerBlockZ, player->world.pos);
    if (!mDemo_Check(DEMO_TYPE_SCROLL, player) &&
        !mDemo_Check(DEMO_TYPE_SCROLL2, player) &&
        ((blockX != playerBlockX) || (blockZ != playerBlockZ))) {
        Actor_delete(thisx);
    } else {
        SegmentBaseAddress[6] =
            common_data.clip.structureClip->getObjectSegment(0x17) - 0x80000000;
        this->keyframe_state = cKF_SkeletonInfo_R_play(&this->keyframe);
        if (this->eventFlag == 0 &&
            Actor_info_fgName_search(&game_play->actorInfo, 0x2D,
                                     ACTOR_PART_NPC) != NULL) {
            this->eventFlag = 1;
        }
        this->action_proc(thisx, game_play);
    }
}


void aBRS_actor_init(Actor* thisx, Game_Play* play) {
    mFI_SetFG_common(0xF0F0, thisx->home.pos, 0);
    func_809FF3EC_jp(thisx, play);
    thisx->update = func_809FF3EC_jp;
}

s32 func_809FF59C_jp(
    Game_Play* play, SkeletonInfoR* skeleton UNUSED,
    s32 joint, Gfx** dlist, u8* displayFlag UNUSED,
    void* arg, s_xyz* rotation UNUSED,
    xyz_t* translation UNUSED) {
    GraphicsContext* gfx = play->state.gfxCtx;
    StructureActor* shop = (StructureActor*)arg;
    s32 time = common_data.time.nowSec;

    if (joint == 1) {
        OPEN_POLY_OPA_DISP(gfx);

        gDPPipeSync(__polyOpa++);

        if ((time >= 0xFD20 || time < 0x4650) &&
            shop->unk_2B4 != 0) {
            gDPSetPrimColor(__polyOpa++, 0, 120,
                            255, 255, 150, 0);
        } else {
            gDPSetPrimColor(__polyOpa++, 0, 0,
                            0, 0, 0, 0);
        }

        CLOSE_POLY_OPA_DISP(gfx);
    } else if (joint == 5) {
        *dlist = NULL;
    }

    return TRUE;
}

/* Native shop window shadow and time-of-day predicate; original N64 behavior. */
extern Gfx* D_809FFA34_jp[];

s32 func_809FF650_jp(
    Game_Play* play, SkeletonInfoR* skeleton, s32 joint,
    Gfx** dlist, u8* displayFlag, void* arg,
    s_xyz* rotation, xyz_t* translation) {
    GraphicsContext* gfx = play->state.gfxCtx;
    StructureActor* shop = (StructureActor*)arg;
    s32 time = common_data.time.nowSec;
    s32 winter;

    if (joint == 5) {
        Mtx* matrix = _Matrix_to_Mtx_new(gfx);

        if (matrix != NULL) {
            s32 object =
                common_data.clip.structureClip->getObjectSegment(0x17);
            u16* palette =
                common_data.clip.structureClip->getPalSegment(0x40);

            winter = common_data.time.season == 3;

            _texture_z_light_fog_prim_shadow(gfx);

            OPEN_SHADOW_DISP(gfx);

            gSPSegment(__shadow_gfx++, 8, palette);
            gSPSegment(__shadow_gfx++, 6, object);
            gDPPipeSync(__shadow_gfx++);

            if ((time >= 0xFD20 || time < 0x4650) &&
                shop->unk_2B4 != 0) {
                gDPSetPrimColor(__shadow_gfx++, 0, 120,
                                255, 255, 150, 0);
            } else {
                gDPSetPrimColor(__shadow_gfx++, 0, 0,
                                0, 0, 0, 0);
            }

            gSPMatrix(__shadow_gfx++, matrix,
                      G_MTX_NOPUSH | G_MTX_LOAD | G_MTX_MODELVIEW);

            gSPDisplayList(__shadow_gfx++, D_809FFA34_jp[winter]);

            CLOSE_SHADOW_DISP(gfx);
        }
    }

    return 1;
}

/* GC black-market shop renderer; original N64 behavior. */
extern ShadowData D_809FF95C_jp;

s32 func_809FF59C_jp(Game_Play*, SkeletonInfoR*, s32, Gfx**,
                     u8*, void*, s_xyz*, xyz_t*);
s32 func_809FF650_jp(Game_Play*, SkeletonInfoR*, s32, Gfx**,
                     u8*, void*, s_xyz*, xyz_t*);

void aBRS_actor_draw(Actor* thisx, Game_Play* play) {
    GraphicsContext* gfx = play->state.gfxCtx;
    StructureActor* structure = (StructureActor*)thisx;
    SkeletonInfoR* skeleton = &structure->skeletonInfo;
    Mtx* matrix;
    u8 count = skeleton->skeleton->unk01;

    matrix = GRAPH_ALLOC_NO_ALIGN(gfx, sizeof(Mtx) * count);

    if (matrix != NULL) {
        s32 object =
            common_data.clip.structureClip->getObjectSegment(0x17);
        u16* palette =
            common_data.clip.structureClip->getPalSegment(0x40);

        _texture_z_light_fog_prim(gfx);

        OPEN_POLY_OPA_DISP(gfx);

        gSPSegment(__polyOpa++, 8, palette);
        SegmentBaseAddress[6] = (uintptr_t)object - K0BASE;
        gSPSegment(__polyOpa++, 6, object);

        CLOSE_POLY_OPA_DISP(gfx);

        cKF_Si3_draw_R_SV(play, skeleton, matrix,
                          func_809FF59C_jp, func_809FF650_jp,
                          thisx);

        common_data.clip.unk_074->unk_04(
            play, &D_809FF95C_jp, 0x17);
    }
}
