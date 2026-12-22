#include "ac_uki.h"
#include "m_actor_dlftbls.h"
#include "m_object.h"
#include "audio.h"
#include "sys_math_atan.h"
#include "overlays/gamestates/ovl_play/m_play.h"

void aUKI_actor_ct(Actor* thisx, Game_Play* game_play);
void aUKI_actor_dt(Actor* thisx, Game_Play* game_play);
void aUKI_actor_move(Actor* thisx, Game_Play* game_play);
void func_80A66978_jp(Actor* thisx, Game_Play* game_play);

#if 0
ActorProfile Uki_Profile = {
    /* */ ACTOR_UKI,
    /* */ ACTOR_PART_4,
    /* */ ACTOR_FLAG_10,
    /* */ 0x8012,
    /* */ OBJECT_48,
    /* */ sizeof(Uki),
    /* */ aUKI_actor_ct,
    /* */ aUKI_actor_dt,
    /* */ aUKI_actor_move,
    /* */ func_80A66978_jp,
    /* */ NULL,
};
#endif

extern ClObjPipe_Init aUKI_CoInfoData;
extern CollisionCheck_Status_Init aUKI_StatusData;
#if 0
ClObjPipe_Init aUKI_CoInfoData = { { OC1_1 | OC1_4 | OC1_TYPE_8 | OC1_TYPE_10 | OC1_TYPE_20, OC2_TYPE_20, COLSHAPE_JNTSPH }, { ELEM_FLAG_1 }, { { 8, 8, 0, { 0, 0, 0 } } }, };
CollisionCheck_Status_Init aUKI_StatusData = { 0, 8, 8, 0, 50, };
#endif

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/actors/ovl_Uki/ac_uki/aUKI_actor_ct.s")

void aUKI_actor_dt(Actor* thisx, Game_Play* game_play) {
    Uki* uki = (Uki*)thisx;

    ClObjPipe_dt(game_play, &uki->collider);
}

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/actors/ovl_Uki/ac_uki/func_80A64B20_jp.s")

void func_80A64B68_jp(Uki* uki, const xyz_t* pos, const xyz_t* speed, s32 yawSpeed, s32 command) {
    uki->rightHandPos = *pos;
    uki->handSpeed = *speed;
    uki->handYawSpeed = yawSpeed;
    uki->command = command;
}

u16 func_80A64BAC_jp(Uki* uki) {
    extern u16 D_80A66E00_jp[];
    s32 fishType = uki->fishType;

    if (fishType >= 0 && fishType < 36) {
        return D_80A66E00_jp[fishType];
    }
    return 0;
}

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/actors/ovl_Uki/ac_uki/func_80A64BDC_jp.s")

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/actors/ovl_Uki/ac_uki/func_80A64C34_jp.s")

s16 func_80A64EB4_jp(Actor* thisx) {
    struct {
        xyz_t flow;
        f32 unused;
    } water;

    mCoBG_GetWaterFlow(&water.flow, thisx->colCheck.colResult.unk5);
    return atans_table(water.flow.z, water.flow.x);
}

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/actors/ovl_Uki/ac_uki/func_80A64EF0_jp.s")

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/actors/ovl_Uki/ac_uki/func_80A64FD0_jp.s")

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/actors/ovl_Uki/ac_uki/func_80A650B0_jp.s")

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/actors/ovl_Uki/ac_uki/func_80A65234_jp.s")

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/actors/ovl_Uki/ac_uki/func_80A65464_jp.s")

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/actors/ovl_Uki/ac_uki/func_80A655F8_jp.s")

void func_80A65714_jp(Actor* thisx, f32 height, f32 velocity, f32 gravity) {
    if (thisx->world.pos.y < height) {
        thisx->terminalVelocity = velocity;
    } else {
        thisx->terminalVelocity = -velocity;
    }
    thisx->gravity = gravity;
}

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/actors/ovl_Uki/ac_uki/func_80A65754_jp.s")

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/actors/ovl_Uki/ac_uki/func_80A65BA8_jp.s")

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/actors/ovl_Uki/ac_uki/func_80A65C84_jp.s")

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/actors/ovl_Uki/ac_uki/func_80A65D48_jp.s")

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/actors/ovl_Uki/ac_uki/func_80A65E78_jp.s")

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/actors/ovl_Uki/ac_uki/func_80A65F4C_jp.s")

void func_80A65FC4_jp(Uki* uki, Game_Play* game_play) {
    extern void func_80A655F8_jp(Uki*, s32);
    extern void func_80A64EF0_jp(Uki*, Game_Play*, s32);

    func_80A655F8_jp(uki, 1);
    if (uki->actor.colCheck.colResult.inWater) {
        uki->frameTimer = 6;
        uki->splashFlag = 1;
        func_80A64EF0_jp(uki, game_play, 3);
        uki->status = 4;
        sAdo_OngenTrgStart(0x10B, &uki->actor.world.pos);
        uki->fishStatus = 1;
        uki->action = 4;
    }
}

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/actors/ovl_Uki/ac_uki/func_80A66048_jp.s")

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/actors/ovl_Uki/ac_uki/func_80A661D8_jp.s")

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/actors/ovl_Uki/ac_uki/func_80A66288_jp.s")

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/actors/ovl_Uki/ac_uki/func_80A66434_jp.s")

void func_80A66624_jp(Uki* uki, Game_Play* game_play UNUSED) {
    uki->actor.world.pos = uki->rightHandPos;
    uki->floatPos = uki->leftHandPos;

    if (uki->command == 1) {
        uki->fishCommand = 0;
        uki->fishStatus = 8;
        uki->status = 1;
        uki->action = 0;
        uki->frameTimer = 2;
        uki->actor.velocity.y = 0.0f;
    } else if (uki->command == 5) {
        uki->fishStatus = 7;
        uki->action = 9;
    }
}

void func_80A666AC_jp(Uki* uki, Game_Play* game_play UNUSED) {
    uki->actor.world.pos = uki->rightHandPos;
    uki->floatPos = uki->leftHandPos;

    if (uki->command == 1) {
        uki->fishCommand = 0;
        uki->fishStatus = 0;
        uki->status = 1;
        uki->action = 0;
        uki->frameTimer = 2;
        uki->actor.velocity.y = 0.0f;
    }
}

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/actors/ovl_Uki/ac_uki/func_80A66714_jp.s")

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/actors/ovl_Uki/ac_uki/aUKI_actor_move.s")

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/actors/ovl_Uki/ac_uki/func_80A668AC_jp.s")

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/actors/ovl_Uki/ac_uki/func_80A66978_jp.s")
