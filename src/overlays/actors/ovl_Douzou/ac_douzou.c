#include "ac_douzou.h"
#include "m_actor_dlftbls.h"
#include "m_object.h"
#include "overlays/gamestates/ovl_play/m_play.h"

void aDOU_actor_ct(Actor* thisx, Game_Play* game_play);
void aDOU_actor_dt(Actor* thisx, Game_Play* game_play);
void aDOU_actor_init(Actor* thisx, Game_Play* game_play);
void aDOU_actor_draw(Actor* thisx, Game_Play* game_play);

#include "m_common_data.h"
#include "m_field_info.h"
#include "m_land.h"
#include "m_event.h"
#include "m_private.h"
#include "m_police_box.h"
#include "m_lib.h"
#include "m_demo.h"
#include "m_msg_main.h"
#include "m_player_lib.h"
#include "code_variables.h"
#include "sys_matrix.h"
#include "libc64/qrand.h"
#include "libc/stddef.h"

extern BaseSkeletonR* D_80AA6EE0_jp[];
extern xyz_t D_80AA6EE8_jp[], D_FLT_80AA6F18_jp[];
#ifndef CC_CHECK
typedef char house_flags_size[(sizeof(HomeBitfield) == 2) ? 1 : -1];
typedef char house_flags_offset[(offsetof(mHm_hs_c, unk_022) == 0x22) ? 1 : -1];
typedef char house_next_offset[(offsetof(mHm_hs_c, unk_024) == 0x24) ? 1 : -1];
typedef char house_native_size[(sizeof(mHm_hs_c) == 0xB48) ? 1 : -1];
typedef char douzou_size[(sizeof(Douzou) == 0x2D8) ? 1 : -1];
typedef char douzou_skeleton_offset[(offsetof(Douzou, keyframe) == 0x178) ? 1 : -1];
typedef char douzou_joints_offset[(offsetof(Douzou, joints) == 0x1EC) ? 1 : -1];
typedef char douzou_action_offset[(offsetof(Douzou, action_proc) == 0x2A0) ? 1 : -1];
typedef char douzou_statue_index_offset[(offsetof(Douzou, statueIdx) == 0x2C0) ? 1 : -1];
#endif

extern s32 func_80094C10_jp(s32);
extern f32 D_FLT_80AA6EB4_jp[], D_FLT_80AA6EA4_jp[];
extern BaseAnimationR* D_80AA6F68_jp[];
extern ActorFunc D_80AA6F70_jp[];
extern void func_80AA6164_jp(Actor*, Game_Play*);
void aDOU_actor_dt(Actor* thisx, Game_Play* play);
s32 func_80AA5C30_jp(s32 houseNo);
s32 func_80AA5D94_jp(s32 houseNo);
void func_80AA5E28_jp(xyz_t pos);
void func_80AA5ED8_jp(Actor* thisx);
void func_80AA6304_jp(Actor* thisx, s32 height);
void func_80AA63E4_jp(Actor* thisx);
void func_80AA6744_jp(Actor* thisx, s32 action);
void func_80AA67DC_jp(Actor* thisx, Game_Play* play);
void aDOU_actor_init(Actor* thisx, Game_Play* play);

#if 0
ActorProfile Douzou_Profile = {
    /* */ ACTOR_DOUZOU,
    /* */ ACTOR_PART_0,
    /* */ 0,
    /* */ 0x5842,
    /* */ GAMEPLAY_KEEP,
    /* */ sizeof(Douzou),
    /* */ aDOU_actor_ct,
    /* */ aDOU_actor_dt,
    /* */ aDOU_actor_init,
    /* */ aDOU_actor_draw,
    /* */ NULL,
};
#endif

void aDOU_actor_ct(Actor* thisx, Game_Play* game_play UNUSED) {
    Douzou* this = (Douzou*)thisx;
    s32 winter;
    xyz_t pos;


    winter = common_data.time.season == 3;
    SegmentBaseAddress[6] = (uintptr_t)common_data.clip.structureClip->getObjectSegment(0x2C) + K0BASE;
    cKF_SkeletonInfo_R_ct(&this->keyframe, D_80AA6EE0_jp[winter], NULL, this->joints, this->morph);
    func_80AA6304_jp(thisx, 1);
    pos.x = D_FLT_80AA6EB4_jp[0] + this->actor.world.pos.x;
    pos.y = this->actor.world.pos.y;
    pos.z = D_FLT_80AA6EA4_jp[0] + this->actor.world.pos.z;
    this->actor.world.pos.y = mCoBG_GetBgY_OnlyCenter_FromWpos2(pos, 0.0f);
    this->actor.uncullZoneScale = 850.0f;
    this->actor.unk_140 = 850.0f;
    func_80AA6744_jp(thisx, 0);
    cKF_SkeletonInfo_R_play(&this->keyframe);
    func_80AA5ED8_jp(thisx);
}

void aDOU_actor_dt(Actor* thisx, Game_Play* play UNUSED) {
    common_data.clip.structureClip->removeInstanceProc(common_data.clip.structureClip->objectSegmentTable, 8, 0x2C, thisx);
    common_data.clip.structureClip->removeInstanceProc(common_data.clip.structureClip->paletteSegmentTable, 9, 0x59, thisx);
    common_data.clip.structureClip->removeInstanceProc(common_data.clip.structureClip->shadowSegmentTable, 8, 0x2C, thisx);
    cKF_SkeletonInfo_R_dt(&((Douzou*)thisx)->keyframe);
}

// Check whether the resident has an eligible statue at this house.
s32 func_80AA5C30_jp(s32 houseNo) {
    s32 playerNo = func_80094C10_jp(houseNo);
    PrivateInfo* priv = &common_data.save.saveFilePrivateInfo[playerNo];
    mHm_hs_c* house;
    if (mEv_CheckTitleDemo() != 0 && mEv_CheckTitleDemo() != -1 && mEv_CheckTitleDemo() != -9) return FALSE;
    if (mLd_PlayerManKindCheckNo(playerNo) || !mPr_CheckPrivate(priv)) return FALSE;
    house = &common_data.save.homes[houseNo];
    if (!mPr_NullCheckPersonalID(&house->ownerID) && house->unk_022.unk_22_2 == 3) return TRUE;
    return FALSE;
}

u32 func_80AA5D54_jp(s32 houseNo) {
    return common_data.save.homes[houseNo].unk_022.statueType;
}

// Select the statue model using the resident sex and face.
s32 func_80AA5D94_jp(s32 houseNo) {
    s32 playerNo = func_80094C10_jp(houseNo);
    PrivateInfo* priv = &common_data.save.saveFilePrivateInfo[playerNo];
    s8 sex = 0, face = 0;
    if (!mLd_PlayerManKindCheckNo(playerNo) && mPr_CheckPrivate(priv)) {
        sex = priv->gender;
        face = priv->face;
    }
    return sex * 8 + face;
}

// Move an obstructing ground item to lost-and-found.
void func_80AA5E28_jp(xyz_t pos) {
    u16* item = mFI_GetUnitFG(pos);
    if (item != NULL) {
        mFI_Wpos2DepositOFF(pos);
        mPB_keep_item(*item);
        mFI_SetFG_common(0, pos, TRUE);
    }
}

// Clear the ground beneath each eligible statue.
void func_80AA5ED8_jp(Actor* thisx) {
    xyz_t pos;
    s32 i;
    for (i = 0; i < 4; i++) {
        if (func_80AA5C30_jp(i)) {
            xyz_t_move(&pos, &thisx->world.pos);
            pos.x = D_FLT_80AA6EB4_jp[i] + pos.x;
            pos.z = D_FLT_80AA6EA4_jp[i] + pos.z;
            func_80AA5E28_jp(pos);
        }
    }
}

s32 func_80AA5FAC_jp(Douzou* this, Game_Play* game_play, s32 houseNo, s32 colorIndex) {
    xyz_t effectPos;
    xyz_t worldEffectPos;
    xyz_t statuePos;
    f32 rand;

    Matrix_push();
    xyz_t_move(&statuePos, &this->actor.world.pos);
    statuePos.x = statuePos.x + D_FLT_80AA6EB4_jp[houseNo];
    statuePos.z = statuePos.z + D_FLT_80AA6EA4_jp[houseNo];
    Matrix_translate(statuePos.x, statuePos.y, statuePos.z, 0);

    xyz_t_move(&effectPos, &D_80AA6EE8_jp[colorIndex]);

    rand = (fqrand() - 0.5f);
    effectPos.x = effectPos.x + D_FLT_80AA6F18_jp[colorIndex].x * rand;
    rand = (fqrand() - 0.5f);
    effectPos.y = effectPos.y + D_FLT_80AA6F18_jp[colorIndex].y * rand;
    rand = (fqrand() - 0.5f);
    effectPos.z = effectPos.z + D_FLT_80AA6F18_jp[colorIndex].z * rand;
    Matrix_Position(&effectPos, &worldEffectPos);
    common_data.clip.unk_090->unk_00(0x66, worldEffectPos, 1, 0, &game_play->state, 0x5842, colorIndex, 0);
    Matrix_pull();
    return 1;
}

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/actors/ovl_Douzou/ac_douzou/func_80AA6164_jp.s")

// Set collision height offsets beneath each eligible statue.
void func_80AA6304_jp(Actor* thisx, s32 height) {
    xyz_t pos;
    s16 offset = height == 0 ? 9 : 9;
    s32 i;
    for (i = 0; i < 4; i++) {
        if (func_80AA5C30_jp(i)) {
            xyz_t_move(&pos, &thisx->home.pos);
            pos.x += D_FLT_80AA6EB4_jp[i];
            pos.z += D_FLT_80AA6EA4_jp[i];
            mCoBG_SetPlussOffset(pos, offset, 100);
        }
    }
}

/* Native statue-owner dialogue, preserving the original six-character name substitution. */
void func_80AA63E4_jp(Actor* actor) {
    MessageWindow* window = mMsg_Get_base_window_p();
    char name[10];
    Color_RGBA8 color;
    s32 playerNo = func_80094C10_jp(((Douzou*)actor)->statueIdx);

    if (mLd_PlayerManKindCheckNo(playerNo) == FALSE &&
        mPr_GetPlayerName(name, playerNo)) {
        mMsg_Set_free_str(window, 0, name, 6);
    }

    mDemo_Set_talk_turn(FALSE);
    mDemo_Set_msg_num(0x136B);
    mDemo_Set_talk_display_name(FALSE);
    mDemo_Set_camera(TRUE);
    mPlib_Set_able_hand_all_item_in_demo(TRUE);
    mDemo_Set_ListenAble();

    color.r = 185;
    color.g = 60;
    color.b = 40;
    color.a = 255;
    mDemo_Set_talk_window_color(&color);
}


#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/actors/ovl_Douzou/ac_douzou/func_80AA64A4_jp.s")

void func_80AA6744_jp(Actor* thisx, s32 action) {
    Douzou* this = (Douzou*)thisx;
    s32 winter;

    winter = common_data.time.season == 3;
    cKF_SkeletonInfo_R_init(&this->keyframe, this->keyframe.skeleton, D_80AA6F68_jp[winter], 1.0f, 1.0f, 1.0f, 1.0f, 0.0f, ANIMATION_REPEAT, NULL);
    this->action_proc = D_80AA6F70_jp[action];
    this->action = action;
}

// Refresh the statue segment, advance animation, run action and effects.
void func_80AA67DC_jp(Actor* thisx, Game_Play* play) {
    Douzou* statue = (Douzou*)thisx;
    SegmentBaseAddress[6] = (u32)common_data.clip.structureClip->getObjectSegment(0x2C) + 0x80000000U;
    statue->keyframe_state = cKF_SkeletonInfo_R_play(&statue->keyframe);
    statue->saved_frame = statue->keyframe.frameControl.currentFrame;
    statue->action_proc(thisx, play);
    func_80AA6164_jp(thisx, play);
}

void aDOU_actor_init(Actor* thisx, Game_Play* play) {
    mFI_SetFG_common(0xF109, thisx->home.pos, FALSE);
    func_80AA67DC_jp(thisx, play);
    thisx->update = func_80AA67DC_jp;
}

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/actors/ovl_Douzou/ac_douzou/func_80AA68D0_jp.s")

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/actors/ovl_Douzou/ac_douzou/aDOU_actor_draw.s")
