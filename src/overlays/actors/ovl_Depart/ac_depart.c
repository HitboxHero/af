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

extern s32 func_800C2578_jp(void);

void func_80A0226C_jp(Actor* thisx, u16 se);
s32 func_80A023A0_jp(Game_Play* play);
s32 func_80A023FC_jp(Actor* thisx, Game_Play* play);
void func_80A024D8_jp(Actor* thisx);
void func_80A025EC_jp(Actor* thisx);
void func_80A02738_jp(Actor* thisx, Game_Play* play);
void func_80A02918_jp(Actor* thisx, Game_Play* play);
void func_80A0294C_jp(Actor* thisx, Game_Play* play);
void func_80A02980_jp(Actor* thisx, s32 action);
void func_80A02A88_jp(Actor* thisx, Game_Play* play);
void func_80A0229C_jp(Actor* thisx, Game_Play* play);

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

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/actors/ovl_Depart/ac_depart/aDPT_actor_ct.s")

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

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/actors/ovl_Depart/ac_depart/func_80A0229C_jp.s")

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

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/actors/ovl_Depart/ac_depart/func_80A024D8_jp.s")

void func_80A025EC_jp(Actor* thisx) {
    Depart* shop = (Depart*)thisx;
    if (func_800C2578_jp() == 2) {
        shop->light = 1;
    }
    else {
        shop->light = 0;
    }
}

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/actors/ovl_Depart/ac_depart/func_80A0262C_jp.s")

void func_80A02738_jp(Actor* thisx, Game_Play* play) {
    if (mDemo_Check(7, thisx) != TRUE) {
        if (func_800C2578_jp() == 2) {
            if (func_80A023FC_jp(thisx, play) != 0) {
                func_80A02980_jp(thisx, 3);
            }
        } else if (func_80A023FC_jp(thisx, play) == 2) {
            mDemo_Request(7, thisx, func_80A024D8_jp);
        }
    }
}

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/actors/ovl_Depart/ac_depart/func_80A027D4_jp.s")

void func_80A02918_jp(Actor* thisx, Game_Play* play) {
    Depart* shop = (Depart*)thisx;
    if (shop->keyframe_state == 1) {
        func_80A02980_jp(thisx, 0);
    }
}

void func_80A0294C_jp(Actor* thisx, Game_Play* play) {
    Depart* shop = (Depart*)thisx;
    if (shop->keyframe_state == 1) {
        func_80A02980_jp(thisx, 1);
    }
}

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/actors/ovl_Depart/ac_depart/func_80A02980_jp.s")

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

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/actors/ovl_Depart/ac_depart/func_80A02B78_jp.s")

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/actors/ovl_Depart/ac_depart/func_80A02C0C_jp.s")

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/actors/ovl_Depart/ac_depart/aDPT_actor_draw.s")
