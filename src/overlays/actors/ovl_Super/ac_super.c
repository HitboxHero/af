#include "ac_super.h"
#include "m_actor_dlftbls.h"
#include "m_object.h"
#include "overlays/gamestates/ovl_play/m_play.h"

void aSPR_actor_ct(Actor* thisx, Game_Play* game_play);
void aSPR_actor_dt(Actor* thisx, Game_Play* game_play);
void aSPR_actor_init(Actor* thisx, Game_Play* game_play);
void aSPR_actor_draw(Actor* thisx, Game_Play* game_play);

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

void func_80A0B61C_jp(Actor* thisx, u16 se);
s32 func_80A0B750_jp(Game_Play* play);
s32 func_80A0B7AC_jp(Actor* thisx, Game_Play* play);
void func_80A0B888_jp(Actor* thisx);
void func_80A0B99C_jp(Actor* thisx);
void func_80A0BAE8_jp(Actor* thisx, Game_Play* play);
void func_80A0BCC8_jp(Actor* thisx, Game_Play* play);
void func_80A0BCFC_jp(Actor* thisx, Game_Play* play);
void func_80A0BD30_jp(Actor* thisx, s32 action);
void func_80A0BE38_jp(Actor* thisx, Game_Play* play);
void func_80A0B64C_jp(Actor* thisx, Game_Play* play);

#if 0
ActorProfile Super_Profile = {
    /* */ ACTOR_SUPER,
    /* */ ACTOR_PART_0,
    /* */ 0,
    /* */ 0x5806,
    /* */ GAMEPLAY_KEEP,
    /* */ sizeof(Super),
    /* */ aSPR_actor_ct,
    /* */ aSPR_actor_dt,
    /* */ aSPR_actor_init,
    /* */ aSPR_actor_draw,
    /* */ NULL,
};
#endif

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/actors/ovl_Super/ac_super/aSPR_actor_ct.s")

void aSPR_actor_dt(Actor* thisx, Game_Play* play) {
    Super* shop = (Super*)thisx;
    common_data.clip.structureClip->removeInstanceProc(common_data.clip.structureClip->objectSegmentTable, 8, 10, thisx);
    common_data.clip.structureClip->removeInstanceProc(common_data.clip.structureClip->paletteSegmentTable, 9, 39, thisx);
    common_data.clip.structureClip->removeInstanceProc(common_data.clip.structureClip->shadowSegmentTable, 8, 10, thisx);
    cKF_SkeletonInfo_R_dt(&shop->keyframe);
    thisx->world.pos.x -= -20.0f;
}

void func_80A0B61C_jp(Actor* thisx, u16 se) {
    sAdo_OngenTrgStart(se, &thisx->world.pos);
}

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/actors/ovl_Super/ac_super/func_80A0B64C_jp.s")

s32 func_80A0B750_jp(Game_Play* play) {
    Actor* player = (Actor*)get_player_actor_withoutCheck(play);
    s32 result = FALSE;
    if ((u16)player->world.rot.y > 0x4000 && (u16)player->world.rot.y < 0x8000 && player->speed > 0.0f) {
        result = TRUE;
    }
    return result;
}

s32 func_80A0B7AC_jp(Actor* thisx, Game_Play* play) {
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

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/actors/ovl_Super/ac_super/func_80A0B888_jp.s")

void func_80A0B99C_jp(Actor* thisx) {
    Super* shop = (Super*)thisx;
    if (func_800C2578_jp() == 2) {
        shop->light = 1;
    }
    else {
        shop->light = 0;
    }
}

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/actors/ovl_Super/ac_super/func_80A0B9DC_jp.s")

void func_80A0BAE8_jp(Actor* thisx, Game_Play* play) {
    if (mDemo_Check(7, thisx) != TRUE) {
        if (func_800C2578_jp() == 2) {
            if (func_80A0B7AC_jp(thisx, play) != 0) {
                func_80A0BD30_jp(thisx, 3);
            }
        } else if (func_80A0B7AC_jp(thisx, play) == 2) {
            mDemo_Request(7, thisx, func_80A0B888_jp);
        }
    }
}

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/actors/ovl_Super/ac_super/func_80A0BB84_jp.s")

void func_80A0BCC8_jp(Actor* thisx, Game_Play* play) {
    Super* shop = (Super*)thisx;
    if (shop->keyframe_state == 1) {
        func_80A0BD30_jp(thisx, 0);
    }
}

void func_80A0BCFC_jp(Actor* thisx, Game_Play* play) {
    Super* shop = (Super*)thisx;
    if (shop->keyframe_state == 1) {
        func_80A0BD30_jp(thisx, 1);
    }
}

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/actors/ovl_Super/ac_super/func_80A0BD30_jp.s")

void func_80A0BE38_jp(Actor* thisx, Game_Play* play) {
    Super* shop = (Super*)thisx;
    SegmentBaseAddress[6] = (u32)common_data.clip.structureClip->getObjectSegment(10) + 0x80000000U;
    shop->keyframe_state = cKF_SkeletonInfo_R_play(&shop->keyframe);
    shop->saved_frame = (s32)shop->keyframe.frameControl.currentFrame;
    shop->action_proc(thisx, play);
    func_80A0B99C_jp(thisx);
}

void aSPR_actor_init(Actor* thisx, Game_Play* play) {
    mFI_SetFG_common(0xF0E5, thisx->home.pos, 0);
    func_80A0BE38_jp(thisx, play);
    thisx->update = func_80A0BE38_jp;
}

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/actors/ovl_Super/ac_super/func_80A0BF28_jp.s")

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/actors/ovl_Super/ac_super/func_80A0BFBC_jp.s")

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/actors/ovl_Super/ac_super/aSPR_actor_draw.s")
