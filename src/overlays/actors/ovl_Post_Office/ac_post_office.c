#include "ac_post_office.h"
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
extern void func_80A08574_jp(Actor*, Game_Play*);
void aPOFF_actor_ct(Actor* thisx, Game_Play* play);
void aPOFF_actor_dt(Actor* thisx, Game_Play* play);
void func_80A084B8_jp(Actor* thisx, u16 se);
void func_80A084E8_jp(Actor* thisx);
s32 func_80A08670_jp(Actor* thisx, Game_Play* play);
s32 func_80A08734_jp(Actor* thisx, Game_Play* play);
void func_80A0890C_jp(Actor* thisx, f32 speed);
void func_80A089D4_jp(Actor* thisx);
void func_80A08A08_jp(Actor* thisx);
void func_80A08A40_jp(Actor* thisx, Game_Play* play);
void func_80A08B0C_jp(Actor* thisx, Game_Play* play);
void func_80A08B74_jp(Actor* thisx, Game_Play* play);
void func_80A08C08_jp(Actor* thisx, s32 action);
void func_80A08C24_jp(Actor* thisx, Game_Play* play);
void aPOFF_actor_init(Actor* thisx, Game_Play* play);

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

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/actors/ovl_Post_Office/ac_post_office/aPOFF_actor_ct.s")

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

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/actors/ovl_Post_Office/ac_post_office/func_80A08574_jp.s")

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

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/actors/ovl_Post_Office/ac_post_office/func_80A08734_jp.s")

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/actors/ovl_Post_Office/ac_post_office/func_80A0878C_jp.s")

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/actors/ovl_Post_Office/ac_post_office/func_80A0890C_jp.s")

void func_80A089D4_jp(Actor* thisx) {
    mDemo_Set_house_info(40.0f, 5);
    mDemo_Set_camera(7);
}

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/actors/ovl_Post_Office/ac_post_office/func_80A08A08_jp.s")

void func_80A08A40_jp(Actor* thisx, Game_Play* play) {
    Post_Office* office = (Post_Office*)thisx;
    s32 request = office->request_type;
    s32 check;
    if (mDemo_Check(3, thisx)) {
        if (request == 4) func_80A0890C_jp(thisx, 1.0f);
        func_80A08C08_jp(thisx, 1);
    } else {
        check = func_80A08734_jp(thisx, play);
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
            func_80A08574_jp(thisx, play);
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
    func_80A08A08_jp(thisx);
}

void aPOFF_actor_init(Actor* thisx, Game_Play* play) {
    mFI_SetFG_common(0xF0EB, thisx->home.pos, 0);
    func_80A08C24_jp(thisx, play);
    thisx->update = func_80A08C24_jp;
}

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/actors/ovl_Post_Office/ac_post_office/func_80A08CF8_jp.s")

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/actors/ovl_Post_Office/ac_post_office/func_80A08D80_jp.s")

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/actors/ovl_Post_Office/ac_post_office/aPOFF_actor_draw.s")
