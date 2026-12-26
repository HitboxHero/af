#include "ac_my_house.h"

/* GameCube role names, original native linker symbols. */
#define aMHS_goto_next_pl_scene func_80A0612C_jp
#define aMHS_set_demo_info func_80A0664C_jp
#include "m_actor_dlftbls.h"
#include "m_object.h"
#include "overlays/gamestates/ovl_play/m_play.h"
#include "m_collision_bg.h"

void func_80A05D50_jp(Actor* thisx, Game_Play* game_play);
void func_80A05F88_jp(Actor* thisx, Game_Play* game_play);
void func_80A06DF0_jp(Actor* thisx, Game_Play* game_play);
void func_80A071A0_jp(Actor* thisx, Game_Play* game_play);

#include "m_common_data.h"
#include "m_demo.h"
#include "m_field_info.h"
#include "audio.h"
#include "m_player_lib.h"
#include "m_bgm.h"
#include "overlays/actors/player_actor/m_player.h"
#include "code_variables.h"
extern f32 D_FLT_80A0744C_jp[];
extern u8 D_80A07470_jp[], D_80A07474_jp[];
extern u16 D_80A07478_jp[];
extern ActorFunc D_80A075E0_jp[];
extern s32 func_800B3534_jp(Game_Play*);
extern void func_80A061BC_jp(Actor*, f32);
extern s32 func_80A066B4_jp(Actor*, Game_Play*);
void func_80A05F88_jp(Actor* thisx, Game_Play* play);
void func_80A06068_jp(Actor* thisx, u16 se);
void func_80A06098_jp(Actor* thisx);
void aMHS_goto_next_pl_scene(Game_Play* play, Actor* thisx);
void aMHS_set_demo_info(Actor* thisx);
void func_80A0668C_jp(Actor* thisx);
void func_80A06AF4_jp(Actor* thisx, Game_Play* play);
void func_80A06B74_jp(Actor* thisx, Game_Play* play);
void func_80A06CD4_jp(Actor* thisx, s32 action);
void func_80A06CF0_jp(Actor* thisx, Game_Play* play);
void func_80A06DF0_jp(Actor* thisx, Game_Play* play);

#include "m_time.h"
#include "m_private.h"

extern s32 D_80A07480_jp[3];
extern s16 D_80A0748C_jp[];
extern s16 D_80A07494_jp[];
extern s32 D_80A07508_jp[2];
#if 0
ActorProfile MyHouse_Profile = {
    /* */ ACTOR_MY_HOUSE,
    /* */ ACTOR_PART_0,
    /* */ 0,
    /* */ 0x5800,
    /* */ GAMEPLAY_KEEP,
    /* */ sizeof(MyHouse),
    /* */ func_80A05D50_jp,
    /* */ func_80A05F88_jp,
    /* */ func_80A06DF0_jp,
    /* */ func_80A071A0_jp,
    /* */ NULL,
};
#endif

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/actors/ovl_MyHouse/ac_my_house/func_80A05D50_jp.s")

void func_80A05F88_jp(Actor* thisx, Game_Play* play) {
    MyHouse* house = (MyHouse*)thisx;
    s32 idx = thisx->fgName - 0x5800;
    s16 type = (s16)house->structure_type;
    common_data.clip.structureClip->removeInstanceProc(common_data.clip.structureClip->objectSegmentTable, 8, type, thisx);
    common_data.clip.structureClip->removeInstanceProc(common_data.clip.structureClip->paletteSegmentTable, 9, (s16)house->structure_pal, thisx);
    common_data.clip.structureClip->removeInstanceProc(common_data.clip.structureClip->shadowSegmentTable, 8, type, thisx);
    cKF_SkeletonInfo_R_dt(&house->keyframe);
    thisx->world.pos.x -= D_FLT_80A0744C_jp[idx & 1];
    thisx->world.pos.z -= 20.0f;
}

void func_80A06068_jp(Actor* thisx, u16 se) {
    sAdo_OngenTrgStart(se, &thisx->world.pos);
}

void func_80A06098_jp(Actor* thisx) {
    MyHouse* house = (MyHouse*)thisx;
    s32 frame = (s32)house->keyframe.frameControl.currentFrame;
    s32 direction = (s32)house->door_direction;
    s32 i;
    u8* frames;
    switch (direction) {
        case 0:
        case 3: frames = D_80A07470_jp; break;
        default: frames = D_80A07474_jp; break;
    }
    for (i = 0; i < 4; i++, frames++) {
        if (frame == *frames) {
            func_80A06068_jp(thisx, D_80A07478_jp[i]);
            break;
        }
    }
}

void aMHS_goto_next_pl_scene(Game_Play* play, Actor* thisx) {
    DoorData door;
    MyHouse* house = (MyHouse*)thisx;

    door.nextSceneId = D_80A07480_jp[house->house_type];
    door.exitOrientation = 4;
    door.exitType = 0;
    door.params = 0;
    door.exitPos.x = D_80A0748C_jp[house->house_type];
    door.exitPos.y = 0;
    door.exitPos.z = D_80A07494_jp[house->house_type];
    door.fgName = 0;
    door.wipeType = 1;

    goto_other_scene(play, &door, 0);
}

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/actors/ovl_MyHouse/ac_my_house/func_80A061BC_jp.s")

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/actors/ovl_MyHouse/ac_my_house/func_80A06284_jp.s")

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/actors/ovl_MyHouse/ac_my_house/func_80A063B4_jp.s")

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/actors/ovl_MyHouse/ac_my_house/func_80A064E0_jp.s")

void aMHS_set_demo_info(Actor* thisx) {
    MyHouse* house = (MyHouse*)thisx;
    s32 index = house->player_idx & 1;

    mDemo_Set_house_info(0.0f, D_80A07508_jp[index]);
    mDemo_Set_camera(7);
}

void func_80A0668C_jp(Actor* thisx) {
    aMHS_set_demo_info(thisx);
    mBGMPsComp_make_ps_wipe(0x28A);
}

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/actors/ovl_MyHouse/ac_my_house/func_80A066B4_jp.s")

extern s8 D_80A07510_jp[];

void aMHS_make_bgOffset(mCoBG_unkStruct2* arg0, s8 arg1, s32 arg2) {
    s32 var_v0 = (arg2 == 0) ? 0 : 0x60;
    s32 i;

    for (i = 0; i != 16; i++, arg0++) {
        arg0->unk0 = 0x64;
        arg0->unk1 = (D_80A07510_jp[var_v0 + i * 6 + 0] != 0xB) ? D_80A07510_jp[var_v0 + i * 6 + 0] : arg1;
        arg0->unk2 = (D_80A07510_jp[var_v0 + i * 6 + 1] != 0xB) ? D_80A07510_jp[var_v0 + i * 6 + 1] : arg1;
        arg0->unk3 = (D_80A07510_jp[var_v0 + i * 6 + 2] != 0xB) ? D_80A07510_jp[var_v0 + i * 6 + 2] : arg1;
        arg0->unk4 = (D_80A07510_jp[var_v0 + i * 6 + 3] != 0xB) ? D_80A07510_jp[var_v0 + i * 6 + 3] : arg1;
        arg0->unk5 = (D_80A07510_jp[var_v0 + i * 6 + 4] != 0xB) ? D_80A07510_jp[var_v0 + i * 6 + 4] : arg1;
        arg0->unk6 = D_80A07510_jp[var_v0 + i * 6 + 5];
    }
}

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/actors/ovl_MyHouse/ac_my_house/func_80A068AC_jp.s")

s32 func_80A06A58_jp(Actor* thisx) {
    s32 time = common_data.time.nowSec;
    MyHouse* house = (MyHouse*)thisx;

    if (house->light_override == 0 &&
        mPr_NullCheckPersonalID(
            &common_data.save.homes[house->player_idx].ownerID)) {
        return 0;
    }

    if (time >= 64800 || time < 18000) {
        return 1;
    }

    return 0;
}

void func_80A06AF4_jp(Actor* thisx, Game_Play* play) {
    switch (func_80A066B4_jp(thisx, play)) {
        case 1: func_80A06CD4_jp(thisx, 1); break;
        case 4:
            if (func_800B3534_jp(play)) {
                func_80A061BC_jp(thisx, 1.0f);
                func_80A06CD4_jp(thisx, 2);
            }
            break;
    }
}

void func_80A06B74_jp(Actor* thisx, Game_Play* play) {
    if (thisx == ((Player*)get_player_actor_withoutCheck((Game_Play*)gamePT))->unk_122C((Game_Play*)gamePT)) {
        mBGMPsComp_make_ps_wipe(0x28A);
        func_80A061BC_jp(thisx, 1.0f);
        func_80A06CD4_jp(thisx, 2);
    }
}

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/actors/ovl_MyHouse/ac_my_house/func_80A06BE0_jp.s")

void func_80A06CD4_jp(Actor* thisx, s32 action) {
    MyHouse* house = (MyHouse*)thisx;
    house->action_proc = D_80A075E0_jp[action];
}

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/actors/ovl_MyHouse/ac_my_house/func_80A06CF0_jp.s")

void func_80A06DF0_jp(Actor* thisx, Game_Play* play) {
    MyHouse* house = (MyHouse*)thisx;
    mFI_SetFG_common((u16)(house->player_idx + 0xF0DF), thisx->home.pos, FALSE);
    func_80A06CF0_jp(thisx, play);
    thisx->update = func_80A06CF0_jp;
}

// aMHS_actor_draw_before
#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/actors/ovl_MyHouse/ac_my_house/func_80A06E64_jp.s")

// aMHS_actor_draw_after
#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/actors/ovl_MyHouse/ac_my_house/func_80A07008_jp.s")

// aMHS_actor_draw
#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/actors/ovl_MyHouse/ac_my_house/func_80A071A0_jp.s")
