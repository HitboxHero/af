#include "ac_countdown.h"

/* Established GameCube role names, original native linker symbols. */
#define aCOU_set_bgOffset func_80A84D9C_jp
#include "m_actor_dlftbls.h"
#include "m_object.h"
#include "m_common_data.h"
#include "m_field_info.h"
#include "m_player_lib.h"
#include "overlays/actors/player_actor/m_player.h"
#include "macros.h"
#include "code_variables.h"
#include "overlays/gamestates/ovl_play/m_play.h"

/* Names of equivalent GameCube roles; preserve original N64 linker symbols. */
#define aCOU_actor_ct func_805ac0ac
#define aCOU_actor_dt func_805ac120
#define aCOU_actor_init func_805ac5ec
#define aCOU_actor_move func_80A8512C_jp
#define aCOU_actor_draw_before func_80A852C4_jp
#define aCOU_actor_draw func_805ac7b0
#define aCOU_anime_play func_80A84D2C_jp
#define aCOU_init_clip_area func_80A84D44_jp
#define aCOU_free_clip_area func_80A84D7C_jp
#define aCOU_wait func_80A84F9C_jp
#define aCOU_move func_80A8502C_jp
#define aCOU_happy_new_year func_80A85060_jp
#define aCOU_setup_action func_80A85088_jp

#define COUNTDOWN_CLIP ((CountdownClip*)common_data.clip.countdownClip)

typedef enum CountdownAction {
    COUNTDOWN_WAIT,
    COUNTDOWN_MOVE,
    COUNTDOWN_HAPPY_NEW_YEAR
} CountdownAction;

extern CountdownClip B_80A85780_jp;
extern CountActionFunc D_80A856B4_jp[];
extern f32 D_FLT_80A856C0_jp[], D_FLT_80A856CC_jp[];
extern BaseSkeletonR cKF_bs_r_obj_e_count01;
extern BaseAnimationR cKF_ba_r_obj_e_count01;

void aCOU_anime_play(void);
void aCOU_init_clip_area(void);
void aCOU_free_clip_area(void);
void aCOU_setup_action(Count*, s32);
void aCOU_set_bgOffset(Actor*, s32);
void aCOU_actor_move(Actor*, Game_Play*);

void func_805ac0ac(Actor* thisx, Game_Play* game_play);
void func_805ac120(Actor* thisx, Game_Play* game_play);
void func_805ac5ec(Actor* thisx, Game_Play* game_play);
void func_805ac7b0(Actor* thisx, Game_Play* game_play);

#include "m_collision_bg.h"
extern mCoBG_unkStruct2* D_80A85698_jp[2];
extern f32 D_FLT_80A856A0_jp[3], D_FLT_80A856AC_jp[2];

#if 0
ActorProfile Count_Profile = {
    /* */ ACTOR_COUNT,
    /* */ ACTOR_PART_0,
    /* */ 0,
    /* */ 0x5831,
    /* */ GAMEPLAY_KEEP,
    /* */ sizeof(Count),
    /* */ func_805ac0ac,
    /* */ func_805ac120,
    /* */ func_805ac5ec,
    /* */ func_805ac7b0,
    /* */ NULL,
};
#endif

void aCOU_actor_ct(Actor* thisx, Game_Play* play UNUSED) {
    Count* count = (Count*)thisx;
    SkeletonInfoR* skeletonInfo = &count->structureActor.skeletonInfo;
    SegmentBaseAddress[6] = OS_K0_TO_PHYSICAL(common_data.clip.structureClip->getObjectSegment(STRUCTURE_TYPE_COUNT));
    cKF_SkeletonInfo_R_ct(skeletonInfo, &cKF_bs_r_obj_e_count01, NULL,
                          count->structureActor.jointTable, count->structureActor.morphTable);
    aCOU_set_bgOffset(thisx, 1);
    aCOU_setup_action(count, COUNTDOWN_WAIT);
    cKF_SkeletonInfo_R_play(skeletonInfo);
    count->structureActor.unk_2BC = 0;
    aCOU_init_clip_area();
}

void aCOU_actor_dt(Actor* thisx, Game_Play* play UNUSED) {
    Count* count = (Count*)thisx;

    common_data.clip.structureClip->removeInstanceProc(common_data.clip.structureClip->objectSegmentTable,
        ARRAY_COUNT(common_data.clip.structureClip->objectSegmentTable), STRUCTURE_TYPE_COUNT, thisx);
    common_data.clip.structureClip->removeInstanceProc(common_data.clip.structureClip->paletteSegmentTable,
        ARRAY_COUNT(common_data.clip.structureClip->paletteSegmentTable), STRUCTURE_PALETTE_COUNT, thisx);
    common_data.clip.structureClip->removeInstanceProc(common_data.clip.structureClip->shadowSegmentTable,
        ARRAY_COUNT(common_data.clip.structureClip->shadowSegmentTable), STRUCTURE_TYPE_COUNT, thisx);
    cKF_SkeletonInfo_R_dt(&count->structureActor.skeletonInfo);
    aCOU_free_clip_area();
}

void aCOU_anime_play(void) {
    COUNTDOWN_CLIP->animePlayFlag = TRUE;
}

void aCOU_init_clip_area(void) {
    if (COUNTDOWN_CLIP == NULL) {
        common_data.clip.countdownClip = &B_80A85780_jp;
        COUNTDOWN_CLIP->animePlayProc = aCOU_anime_play;
        COUNTDOWN_CLIP->animePlayFlag = FALSE;
    }
}

void aCOU_free_clip_area(void) {
    if (COUNTDOWN_CLIP != NULL) {
        common_data.clip.countdownClip = NULL;
    }
}

void aCOU_set_bgOffset(Actor* thisx, s32 index) {
    s32 i;
    xyz_t pos;
    mCoBG_unkStruct2* offset = D_80A85698_jp[index];

    /* The native collision helper converts only X/Z to unit coordinates. */
    for (i = 0; i < 2; i++) {
        pos.z = D_FLT_80A856AC_jp[i] + thisx->home.pos.z;

        pos.x = D_FLT_80A856A0_jp[0] + thisx->home.pos.x;
        mCoBG_SetPluss5PointOffset_file(
            pos, *offset, "../ac_countdown_move.c_inc", 86);
        offset++;

        pos.x = D_FLT_80A856A0_jp[1] + thisx->home.pos.x;
        mCoBG_SetPluss5PointOffset_file(
            pos, *offset, "../ac_countdown_move.c_inc", 90);
        offset++;

        pos.x = D_FLT_80A856A0_jp[2] + thisx->home.pos.x;
        mCoBG_SetPluss5PointOffset_file(
            pos, *offset, "../ac_countdown_move.c_inc", 94);
        offset++;
    }
}

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/actors/ovl_Count/ac_countdown/func_80A84F9C_jp.s")

void aCOU_move(Count* count, Game_Play* play UNUSED) {
    if (count->structureActor.unk_1E8 == 61) {
        aCOU_setup_action(count, COUNTDOWN_HAPPY_NEW_YEAR);
    }
}

void aCOU_happy_new_year(Count* count, Game_Play* play UNUSED) {
    /* The N64 animation cycles in 30 updates, unlike the later GameCube version. */
    s32 action = count->structureActor.unk_2B4;
    count->structureActor.unk_2B4 = action >= 29 ? 0 : action + 1;
}

void aCOU_setup_action(Count* count, s32 action) {
    f32 start = D_FLT_80A856C0_jp[action];
    f32 speed = D_FLT_80A856CC_jp[action];
    cKF_SkeletonInfo_R_init(&count->structureActor.skeletonInfo, count->structureActor.skeletonInfo.skeleton,
                            &cKF_ba_r_obj_e_count01, start, 61.0f,
                            start, speed, 0.0f, ANIMATION_STOP, NULL);
    count->structureActor.process = D_80A856B4_jp[action];
    count->structureActor.unk_2B8 = action;
    count->structureActor.unk_2B4 = 0;
}

void aCOU_actor_move(Actor* thisx, Game_Play* play) {
    Count* count = (Count*)thisx;
    SkeletonInfoR* skeletonInfo = &count->structureActor.skeletonInfo;
    Actor* player = &get_player_actor_withoutCheck(play)->actor;
    s32 bx, bz, playerBx, playerBz;

    mFI_Wpos2BlockNum(&bx, &bz, thisx->world.pos);
    mFI_Wpos2BlockNum(&playerBx, &playerBz, player->world.pos);
    if (!mDemo_Check(DEMO_TYPE_SCROLL, player) && !mDemo_Check(DEMO_TYPE_SCROLL2, player) &&
        (bx != playerBx || bz != playerBz)) {
        Actor_delete(thisx);
        return;
    }
    SegmentBaseAddress[6] = OS_K0_TO_PHYSICAL(common_data.clip.structureClip->getObjectSegment(STRUCTURE_TYPE_COUNT));
    count->structureActor.unk_174 = cKF_SkeletonInfo_R_play(skeletonInfo);
    count->structureActor.unk_1E8 = count->structureActor.skeletonInfo.frameControl.currentFrame;
    ((CountActionFunc)count->structureActor.process)(count, play);
}

void aCOU_actor_init(Actor* thisx, Game_Play* play) {
    mFI_SetFG_common(0xF0FA, thisx->home.pos, FALSE);
    aCOU_actor_move(thisx, play);
    thisx->update = aCOU_actor_move;
}

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/actors/ovl_Count/ac_countdown/func_80A852C4_jp.s")

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/actors/ovl_Count/ac_countdown/func_805ac7b0.s")
