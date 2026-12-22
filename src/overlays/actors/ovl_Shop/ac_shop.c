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

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/actors/ovl_Shop/ac_shop/aSHOP_actor_ct.s")

void aSHOP_actor_dt(Actor* thisx, Game_Play* play) {
    Shop* shop = (Shop*)thisx;
    common_data.clip.structureClip->removeInstanceProc(common_data.clip.structureClip->objectSegmentTable, 8, 8, thisx);
    common_data.clip.structureClip->removeInstanceProc(common_data.clip.structureClip->paletteSegmentTable, 9, 37, thisx);
    common_data.clip.structureClip->removeInstanceProc(common_data.clip.structureClip->shadowSegmentTable, 8, 8, thisx);
    cKF_SkeletonInfo_R_dt(&shop->keyframe);
    thisx->world.pos.x -= -20.0f;
    thisx->world.pos.z -= 20.0f;
}

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/actors/ovl_Shop/ac_shop/func_80A0DD54_jp.s")

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/actors/ovl_Shop/ac_shop/func_80A0DED4_jp.s")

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

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/actors/ovl_Shop/ac_shop/func_80A0E0DC_jp.s")

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/actors/ovl_Shop/ac_shop/func_80A0E1F0_jp.s")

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

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/actors/ovl_Shop/ac_shop/func_80A0E4A8_jp.s")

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

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/actors/ovl_Shop/ac_shop/func_80A0E654_jp.s")

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/actors/ovl_Shop/ac_shop/func_80A0E6E8_jp.s")

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/actors/ovl_Shop/ac_shop/aSHOP_actor_draw.s")
