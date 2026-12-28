#include "ac_count02.h"
#include "m_actor_dlftbls.h"
#include "m_object.h"
#include "overlays/gamestates/ovl_play/m_play.h"

void func_805ab8b8(Actor* thisx, Game_Play* game_play);
void func_805ab988(Actor* thisx, Game_Play* game_play);
void func_805abdac(Actor* thisx, Game_Play* game_play);
void func_805abe88(Actor* thisx, Game_Play* game_play);

#include "m_common_data.h"
#include "m_field_info.h"
#include "overlays/actors/ovl_Count/ac_countdown.h"
#include "macros.h"
#include "code_variables.h"
#include "sys_matrix.h"

#include "overlays/actors/ovl_Structure/ac_structure.h"
/* Native counterparts of GameCube countdown-number actor roles. */
#define aCOU_setNowTime func_80A8B3C8_jp
#define aCOU_getTime func_80A8B430_jp
#define aCOU_init func_80A8B5DC_jp
#define aCOU_wait func_80A8B61C_jp
#define aCOU_setup_action func_80A8B754_jp
#define aCOU_actor_move func_80A8B7E8_jp
#define aCOU_actor_ct func_805ab8b8
#define aCOU_actor_dt func_805ab988
#define aCOU_actor_init func_805abdac
#define aCOU_actor_draw_before func_80A8B938_jp

enum { COUNTDOWN_EVENT = 6, COUNTDOWN_PLAY_SOUND = 8 };

extern BaseSkeletonR cKF_bs_r_obj_e_count02_cl;
extern ActorFunc D_80A8BC74_jp[];
extern BaseAnimationR cKF_ba_r_obj_e_count02_cl;
s32 func_80A8B3C8_jp(StructureActor* st);
void func_80A8B754_jp(StructureActor* st, s32 action);
void func_80A8B7E8_jp(Actor* thisx, Game_Play* play);

#if 0
ActorProfile Count02_Profile = {
    /* */ ACTOR_COUNT02,
    /* */ ACTOR_PART_0,
    /* */ ACTOR_FLAG_10 | ACTOR_FLAG_20,
    /* */ 0x5832,
    /* */ GAMEPLAY_KEEP,
    /* */ sizeof(Count02),
    /* */ func_805ab8b8,
    /* */ func_805ab988,
    /* */ func_805abdac,
    /* */ func_805abe88,
    /* */ NULL,
};
#endif

void aCOU_actor_ct(Actor* thisx, Game_Play* play UNUSED) {
    StructureActor* st = (StructureActor*)thisx;
    lbRTC_time_c* time = &common_data.time.rtcTime;
    SkeletonInfoR* skeletonInfo = &st->skeletonInfo;
    SegmentBaseAddress[6] = OS_K0_TO_PHYSICAL(common_data.clip.structureClip->getObjectSegment(STRUCTURE_TYPE_COUNT02));
    cKF_SkeletonInfo_R_ct(skeletonInfo, &cKF_bs_r_obj_e_count02_cl, NULL, st->jointTable, st->morphTable);
    if (time->month == lbRTC_DECEMBER && time->day == 31 && time->hour == 23 && time->min == 59) {
        st->unk_2D0 = 1.0f;
    } else {
        st->unk_2D0 = 0.0f;
    }
    aCOU_setup_action(st, 0);
    thisx->world.pos.z += 40.0f;
    cKF_SkeletonInfo_R_play(skeletonInfo);
}

void aCOU_actor_dt(Actor* thisx, Game_Play* play UNUSED) {
    common_data.clip.structureClip->removeInstanceProc(common_data.clip.structureClip->objectSegmentTable, 8, 0x22, thisx);
    common_data.clip.structureClip->removeInstanceProc(common_data.clip.structureClip->paletteSegmentTable, 9, 0x4B, thisx);
    common_data.clip.structureClip->removeInstanceProc(common_data.clip.structureClip->shadowSegmentTable, 8, 0x22, thisx);
    cKF_SkeletonInfo_R_dt(&((StructureActor*)thisx)->skeletonInfo);
}

s32 aCOU_setNowTime(StructureActor* st) {
    lbRTC_time_c* time = &common_data.time.rtcTime;
    s32 now = common_data.time.nowSec;
    if (time->month == lbRTC_DECEMBER && now >= 23 * 60 * 60) {
        st->unk_2B8 = 24 * 60 * 60 - now;
    } else if (time->month != lbRTC_DECEMBER) {
        st->unk_2B8 = 0;
    } else {
        st->unk_2B8 = 60 * 60 - 1;
    }
    return st->unk_2B8;
}

s32 aCOU_getTime(s32 now, s32 digit) {
    s32 result = 0;
    switch (digit) {
        case 0:
            result = now % 60 % 10;
            break;
        case 1:
            result = now % 60 / 10;
            break;
        case 2:
            result = now / 60 % 60 % 10;
            break;
        case 3:
            result = now / 60 % 60 / 10;
            break;
    }
    return result;
}

void aCOU_init(StructureActor* st, Game_Play* play) {
    st->unk_2BC = aCOU_setNowTime(st);
    st->unk_2CC = 0.0f;
    st->unk_2C0 = 0;
    aCOU_setup_action(st, 1);
}

void aCOU_wait(StructureActor* st, Game_Play* play UNUSED) {
    s32 digitBits = 0xF;
    s32 i;

    if ((s32)st->unk_2CC == 0) {
        aCOU_setNowTime(st);
    } else {
        return;
    }
    if (common_data.clip.countdownClip != NULL &&
        ((CountdownClip*)common_data.clip.countdownClip)->animePlayFlag == FALSE && st->unk_2B8 < 3) {
        ((CountdownClip*)common_data.clip.countdownClip)->animePlayProc();
    }
    if (st->unk_2BC != st->unk_2B8) {
        if ((s32)st->unk_2D0 == 0 && mEv_check_status(COUNTDOWN_EVENT, COUNTDOWN_PLAY_SOUND)) {
            st->unk_2D0 = 1.0f;
        }
        for (i = 0; i < 4; i++) {
            if (aCOU_getTime(st->unk_2B8, 3 - i) != aCOU_getTime(st->unk_2BC, 3 - i)) {
                break;
            }
            digitBits >>= 1;
        }
        st->unk_2C0 = digitBits;
    }
}

void aCOU_setup_action(StructureActor* st, s32 action) {
    if (action == 0) {
        cKF_SkeletonInfo_R_init(&st->skeletonInfo, st->skeletonInfo.skeleton, &cKF_ba_r_obj_e_count02_cl,
                                1.0f, 10.0f, 1.0f, 1.0f, 0.0f, 0, NULL);
    }
    st->process = D_80A8BC74_jp[action];
    st->unk_2B4 = action;
}

#include "m_demo.h"
#include "m_player_lib.h"

void func_80A8B7E8_jp(Actor* thisx, Game_Play* game) {
    Game_Play* play = game;
    StructureActor* structure = (StructureActor*)thisx;
    Actor* player = (Actor*)get_player_actor_withoutCheck(play);
    s32 bx, bz;
    s32 playerBx, playerBz;

    mFI_Wpos2BlockNum(&bx, &bz, thisx->world.pos);
    mFI_Wpos2BlockNum(&playerBx, &playerBz, player->world.pos);

    if (!mDemo_Check(1, player) && !mDemo_Check(5, player) &&
        (bx != playerBx || bz != playerBz)) {
        Actor_delete(thisx);
    } else {
        ((ActorFunc)structure->process)(thisx, play);
    }
}

void aCOU_actor_init(Actor* thisx, Game_Play* play) {
    mFI_SetFG_common(0xF0FB, thisx->home.pos, 0);
    aCOU_actor_move(thisx, play);
    thisx->update = aCOU_actor_move;
}

s32 aCOU_actor_draw_before(Game_Play* play UNUSED, SkeletonInfoR* skeletonInfo UNUSED, s32 jointIndex,
                      Gfx** dlist UNUSED, u8* displayBufferFlag UNUSED, void* arg, s_xyz* rotation UNUSED,
                      xyz_t* translation UNUSED) {
    StructureActor* st = arg;
    if (jointIndex == 2 && (s32)st->unk_2C8 != 0) {
        Matrix_RotateZ((s16)((s16)st->unk_2CC * 4096), MTXMODE_APPLY);
    }
    return TRUE;
}

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/actors/ovl_Count02/ac_count02/func_805abe88.s")
