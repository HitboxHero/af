#include "gfx.h"
#include "color.h"
#include "m_rcp.h"
#include "sys_matrix.h"
#include "m_lib.h"
#include "unknown_structs.h"
#include "overlays/actors/ovl_Structure/ac_structure.h"
#include "ac_shrine.h"
#include "m_actor_dlftbls.h"
#include "m_object.h"
#include "overlays/gamestates/ovl_play/m_play.h"
#include "m_common_data.h"
#include "m_field_info.h"
#include "m_demo.h"
#include "m_player_lib.h"
#include "macros.h"

#define aSHR_talk_check func_80A0A61C_jp
#include "audio.h"
#include "code_variables.h"
#include "m_time.h"
void aSHR_actor_ct(Actor* thisx, Game_Play* game_play);
void aSHR_actor_dt(Actor* thisx, Game_Play* game_play);
void aSHR_actor_init(Actor* thisx, Game_Play* game_play);
void aSHR_actor_draw(Actor* thisx, Game_Play* game_play);


enum {
    SHRINE_ACTION_WAIT,
    SHRINE_ACTION_TALK
};

extern ShrineClip B_80A0B2D0_jp;
extern ActorFunc D_80A0B260_jp[];
extern BaseAnimationR* D_80A0B270_jp[];
extern s32 aSHR_talk_check(Actor*, Game_Play*);
s32 func_80A0A1F0_jp(s32 value);
void aSHR_actor_dt(Actor* thisx, Game_Play* play);
void func_80A0A3F8_jp(void);
void func_80A0A410_jp(void);
void func_80A0A448_jp(void);
void func_80A0A468_jp(Actor* thisx, s32 sound);
void func_80A0A6CC_jp(Actor* thisx);
void func_80A0A730_jp(Actor* thisx, Game_Play* play);
void func_80A0AB08_jp(Actor* thisx, Game_Play* play);
void func_80A0AB44_jp(Actor* thisx, s32 action);
void func_80A0AB64_jp(Actor* thisx, f32 speed);
void func_80A0ABE4_jp(Actor* thisx, Game_Play* play);
void aSHR_actor_init(Actor* thisx, Game_Play* play);


#if 0
ActorProfile Shrine_Profile = {
    /* */ ACTOR_SHRINE,
    /* */ ACTOR_PART_0,
    /* */ 0,
    /* */ 0x5825,
    /* */ GAMEPLAY_KEEP,
    /* */ sizeof(Shrine),
    /* */ aSHR_actor_ct,
    /* */ aSHR_actor_dt,
    /* */ aSHR_actor_init,
    /* */ aSHR_actor_draw,
    /* */ NULL,
};
#endif

// Select the shrine variant from the seasonal term.
s32 func_80A0A1F0_jp(s32 value) {
    if (common_data.time.termIdx == 15) return 2;
    if (common_data.time.termIdx == 16) return 2;
    if (common_data.time.termIdx == 4) return 3;
    return value;
}

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/actors/ovl_Shrine/ac_shrine/aSHR_actor_ct.s")

void aSHR_actor_dt(Actor* thisx, Game_Play* play) {
    common_data.clip.structureClip->removeInstanceProc(common_data.clip.structureClip->objectSegmentTable, 8, 0x16, thisx);
    common_data.clip.structureClip->removeInstanceProc(common_data.clip.structureClip->paletteSegmentTable, 9, 0x3F, thisx);
    common_data.clip.structureClip->removeInstanceProc(common_data.clip.structureClip->shadowSegmentTable, 8, 0x16, thisx);
    func_80A0A448_jp();
    cKF_SkeletonInfo_R_dt(&((Shrine*)thisx)->keyframe);
}

// Request the shrine animation via its shared clip.
void func_80A0A3F8_jp(void) {
    common_data.clip.shrineClip->playFlag = TRUE;
}

// Register the shrine animation callback and clear the request flag.
void func_80A0A410_jp(void) {
    if (common_data.clip.shrineClip == NULL) {
        common_data.clip.shrineClip = &B_80A0B2D0_jp;
        common_data.clip.shrineClip->notify = func_80A0A3F8_jp;
        common_data.clip.shrineClip->playFlag = FALSE;
    }
}

// Release the shared shrine callback.
void func_80A0A448_jp(void) {
    if (common_data.clip.shrineClip != NULL) common_data.clip.shrineClip = NULL;
}

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/actors/ovl_Shrine/ac_shrine/func_80A0A468_jp.s")

extern mCoBG_unkStruct2* D_80A0B240_jp[];
extern f32 D_FLT_80A0B248_jp[];
extern f32 D_FLT_80A0B250_jp[];

void func_80A0A498_jp(Actor* thisx, s32 tableIdx) {
    mCoBG_unkStruct2* offset = D_80A0B240_jp[tableIdx];
    xyz_t pos;
    s32 i;


    /* The native offset helper uses X/Z only. */
    for (i = 0; i < 4; i++) {
        pos.z = D_FLT_80A0B250_jp[i] + thisx->home.pos.z;

        pos.x = D_FLT_80A0B248_jp[0] + thisx->home.pos.x;

        mCoBG_SetPluss5PointOffset_file(
            pos, *offset, "../ac_shrine_move.c_inc", 132
        );
        offset++;

        pos.x = D_FLT_80A0B248_jp[1] + thisx->home.pos.x;

        mCoBG_SetPluss5PointOffset_file(
            pos, *offset, "../ac_shrine_move.c_inc", 136
        );
        offset++;
    }
}

s32 aSHR_talk_check(Actor* thisx, Game_Play* play) {
    Actor* player = (Actor*)get_player_actor_withoutCheck(play);
    Shrine* shrine = (Shrine*)thisx;
    s32 result = FALSE;
    if (!shrine->talkDisabled && mDemo_Get_talk_actor() == NULL && player != NULL) {
        s16 angle = search_position_angleY(&thisx->world.pos, &player->world.pos);
        if (ABS(angle - thisx->shape.rot.y) < 0x1000) {
            result = TRUE;
        }
    }
    return result;
}

// Configure the original shrine talk message, camera and window color.
void func_80A0A6CC_jp(Actor* thisx) {
    Color_RGBA8 color;
    mDemo_Set_msg_num(0x1124);
    mDemo_Set_camera(TRUE);
    mDemo_Set_talk_display_name(FALSE);
    mDemo_Set_ListenAble();
    color.r = 205;
    color.g = 80;
    color.b = 40;
    color.a = 255;
    mDemo_Set_talk_window_color(&color);
}

// Wait for talk or request a new dialogue when eligible.
void func_80A0A730_jp(Actor* thisx, Game_Play* play) {
    if (mDemo_Check(7, thisx) == TRUE) {
        mDemo_Set_ListenAble();
        func_80A0AB44_jp(thisx, SHRINE_ACTION_TALK);
    } else if (aSHR_talk_check(thisx, play)) {
        mDemo_Request(7, thisx, func_80A0A6CC_jp);
    }
}

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/actors/ovl_Shrine/ac_shrine/func_80A0A7A4_jp.s")

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/actors/ovl_Shrine/ac_shrine/func_80A0A928_jp.s")

// Return to waiting when the dialogue has ended.
void func_80A0AB08_jp(Actor* thisx, Game_Play* play) {
    if (!mDemo_Check(7, thisx)) func_80A0AB44_jp(thisx, SHRINE_ACTION_WAIT);
}

void func_80A0AB44_jp(Actor* thisx, s32 action) {
    Shrine* shrine = (Shrine*)thisx;
    shrine->action_proc = D_80A0B260_jp[action];
    shrine->action = action;
}

void func_80A0AB64_jp(Actor* thisx, f32 speed) {
    Shrine* shrine = (Shrine*)thisx;
    s32 winter = common_data.time.season == mTM_SEASON_WINTER;

    cKF_SkeletonInfo_R_init(
        &shrine->keyframe,
        shrine->keyframe.skeleton,
        D_80A0B270_jp[winter],
        1.0f,
        65.0f,
        1.0f,
        speed,
        0.0f,
        ANIMATION_STOP,
        NULL
    );
}

// Advance the keyframe and action, play the sound cue and consume the animation request.
void func_80A0ABE4_jp(Actor* thisx, Game_Play* play) {
    Shrine* shrine = (Shrine*)thisx;
    SegmentBaseAddress[6] = (u32)common_data.clip.structureClip->getObjectSegment(0x16) + 0x80000000U;
    shrine->keyframe_state = cKF_SkeletonInfo_R_play(&shrine->keyframe);
    shrine->saved_frame = shrine->keyframe.frameControl.currentFrame;
    shrine->action_proc(thisx, play);
    if (shrine->saved_frame == 18) func_80A0A468_jp(thisx, 0x14D);
    if (common_data.clip.shrineClip->playFlag != 0) {
        func_80A0AB64_jp(thisx, 1.0f);
        common_data.clip.shrineClip->playFlag = FALSE;
    }
}

void aSHR_actor_init(Actor* thisx, Game_Play* play) {
    mFI_SetFG_common(0xF0EF, thisx->home.pos, FALSE);
    func_80A0ABE4_jp(thisx, play);
    thisx->update = func_80A0ABE4_jp;
}

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/actors/ovl_Shrine/ac_shrine/func_80A0AD14_jp.s")


extern Color_RGBA8 D_80A0B290_jp;

s32 func_80A0AED8_jp(
    Game_Play* play, SkeletonInfoR* skeleton UNUSED,
    s32 joint, Gfx** dlist, u8* displayFlag UNUSED,
    void* arg UNUSED, s_xyz* rotation UNUSED,
    xyz_t* translation UNUSED) {
    GraphicsContext* gfx = play->state.gfxCtx;
    s32 time = common_data.time.nowSec;
    Color_RGBA8 color;

    OPEN_POLY_OPA_DISP(gfx);

    if (joint == 0) {
        *dlist = NULL;
    } else if (joint == 6) {
        color = D_80A0B290_jp;

        if (time >= 0x5460 && time < 0xFD20) {
            color.r = 0;
            color.g = 0;
            color.b = 0;
            color.a = 0;
        }

        gDPPipeSync(__polyOpa++);
        gDPSetEnvColor(__polyOpa++,
                       color.r, color.g, color.b, color.a);
    }

    CLOSE_POLY_OPA_DISP(gfx);

    return TRUE;
}

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/actors/ovl_Shrine/ac_shrine/func_80A0AF98_jp.s")

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/actors/ovl_Shrine/ac_shrine/aSHR_actor_draw.s")
