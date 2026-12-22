#include "ac_npc_post_man.h"
#include "m_lib.h"
#include "m_actor_dlftbls.h"
#include "m_object.h"
#include "m_common_data.h"
#include "m_demo.h"
#include "m_kankyo.h"
#include "audio.h"
#include "m_collision_bg.h"
#include "overlays/gamestates/ovl_play/m_play.h"

void aPMAN_actor_ct(Actor* thisx, Game_Play* game_play);
void aPMAN_actor_dt(Actor* thisx, Game_Play* game_play);
void aPMAN_actor_init(Actor* thisx, Game_Play* game_play);
void aPMAN_actor_save(Actor* thisx, Game_Play* game_play);

#if 0
ActorProfile Npc_Post_Man_Profile = {
    /* */ ACTOR_NPC_POST_MAN,
    /* */ ACTOR_PART_NPC,
    /* */ ACTOR_FLAG_10,
    /* */ 0xD011,
    /* */ GAMEPLAY_KEEP,
    /* */ sizeof(Npc_Post_Man),
    /* */ aPMAN_actor_ct,
    /* */ aPMAN_actor_dt,
    /* */ aPMAN_actor_init,
    /* */ (void*)none_proc1,
    /* */ aPMAN_actor_save,
};
#endif

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/actors/ovl_Npc_Post_Man/ac_npc_post_man/aPMAN_actor_ct.s")

void aPMAN_actor_save(Actor* thisx, Game_Play* game_play) {
    extern void func_800B71D4_jp(s32);
    Npc_Post_Man* post = (Npc_Post_Man*)thisx;
    s32 index;
    if (post->deliveryIndex != -1) {
        index = post->deliveryIndex;
        if (index < 4) {
            do {
                func_800B71D4_jp(index);
                index++;
            } while (index != 4);
        }
    }
    common_data.clip.unk_040->unk_C8(thisx, game_play);
}

void aPMAN_actor_dt(Actor* thisx, Game_Play* game_play) {
    common_data.clip.unk_040->unk_C4(thisx, game_play);
}

void aPMAN_actor_init(Actor* thisx, Game_Play* game_play) {
    common_data.clip.unk_040->unk_CC(thisx, game_play);
}

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/actors/ovl_Npc_Post_Man/ac_npc_post_man/func_809C56AC_jp.s")

void func_809C56F4_jp(Npc_Post_Man* post) {
    mCoBG_BgCheckControll(NULL, &post->actor, 8.0f, 0.0f, 1, 0, 0);
    post->groundY = mCoBG_GetBgY_AngleS_FromWpos(NULL, post->actor.world.pos, 0.0f);
}

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/actors/ovl_Npc_Post_Man/ac_npc_post_man/func_809C5768_jp.s")

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/actors/ovl_Npc_Post_Man/ac_npc_post_man/func_809C5854_jp.s")

void func_809C58AC_jp(Npc_Post_Man* post, Game_Play* game_play) {
    extern void func_809C5854_jp(Actor*);
    extern void func_809C6620_jp(Npc_Post_Man*, Game_Play*, u8);
    if (post->talkPermit == 1) {
        if (mDemo_Check(7, &post->actor) == 1) {
            if (!mDemo_Check_ListenAble()) {
                func_809C6620_jp(post, game_play, 9);
            }
        } else {
            mDemo_Request(7, &post->actor, func_809C5854_jp);
        }
    }
}

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/actors/ovl_Npc_Post_Man/ac_npc_post_man/func_809C5930_jp.s")

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/actors/ovl_Npc_Post_Man/ac_npc_post_man/func_809C5A08_jp.s")

s8 func_809C5AC8_jp(Npc_Post_Man* post) {
    extern s8 D_809C688C_jp[][7];
    return D_809C688C_jp[post->deliveryIndex][post->routeIndex];
}

s32 func_809C5AF0_jp(Npc_Post_Man* post) {
    extern xyz_t D_809C67F8_jp[];
    s32 index = post->moveIndex;
    s16 angle = search_position_angleY(&post->actor.world.pos, &D_809C67F8_jp[index]);
    s16* anglePtr = &post->actor.shape.rot.y;
    s32 result = chase_angle(anglePtr, angle, 0x400);
    post->actor.world.rot.y = *anglePtr;
    return result;
}

void func_809C5B5C_jp(Npc_Post_Man* post, Game_Play* game_play) {
    s32 index = post->deliveryIndex;
    Actor* mailbox = Actor_info_fgName_search(&game_play->actorInfo, 0xA000 + index, 0);
    if (mailbox != NULL) {
        *(s32*)((u8*)mailbox + 0x31C) = 1;
    }
}

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/actors/ovl_Npc_Post_Man/ac_npc_post_man/func_809C5BA8_jp.s")

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/actors/ovl_Npc_Post_Man/ac_npc_post_man/func_809C5C90_jp.s")

void func_809C5D54_jp(Npc_Post_Man* post, Game_Play* game_play) {
    extern void func_809C6620_jp(Npc_Post_Man*, Game_Play*, u8);
    f32 height = post->actor.world.pos.y - post->groundY;
    if (height < 100.0f) {
        func_809C6620_jp(post, game_play, 2);
    }
}

void func_809C5D98_jp(Npc_Post_Man* post, Game_Play* game_play) {
    extern void func_809C6620_jp(Npc_Post_Man*, Game_Play*, u8);
    f32 height = post->actor.world.pos.y - post->groundY;
    if (height < 40.0f) {
        func_809C6620_jp(post, game_play, 3);
    }
}

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/actors/ovl_Npc_Post_Man/ac_npc_post_man/func_809C5DDC_jp.s")

void func_809C5E68_jp(Npc_Post_Man* post, Game_Play* game_play) {
    extern void func_809C6620_jp(Npc_Post_Man*, Game_Play*, u8);
    if (post->animationState == TRUE) {
        func_809C6620_jp(post, game_play, post->nextAction);
    }
}

void func_809C5E98_jp(Npc_Post_Man* post, Game_Play* game_play) {
    extern void func_809C6620_jp(Npc_Post_Man*, Game_Play*, u8);
    if (func_809C5AF0_jp(post) == TRUE) {
        post->nextAction = 6;
        func_809C6620_jp(post, game_play, 4);
    }
}

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/actors/ovl_Npc_Post_Man/ac_npc_post_man/func_809C5EDC_jp.s")

void func_809C5FA8_jp(Npc_Post_Man* post, Game_Play* game_play) {
    extern void func_809C6620_jp(Npc_Post_Man*, Game_Play*, u8);
    extern xyz_t D_809C684C_jp[];
    s32 index = post->deliveryIndex;
    s16 angle = search_position_angleY(&post->actor.world.pos, &D_809C684C_jp[index]);
    s16* anglePtr = &post->actor.shape.rot.y;
    if (chase_angle(anglePtr, angle, 0x400) == TRUE) {
        func_809C6620_jp(post, game_play, 8);
    }
    post->actor.world.rot.y = *anglePtr;
}

void func_809C602C_jp(Npc_Post_Man* post, Game_Play* game_play) {
    extern void func_809C6620_jp(Npc_Post_Man*, Game_Play*, u8);
    if (post->animationState == TRUE) {
        u8 action = 11;
        if (post->deliveryIndex != -1) {
            post->moveIndex = func_809C5AC8_jp(post);
            post->nextAction = 5;
            action = 4;
        }
        func_809C6620_jp(post, game_play, action);
    }
}

void func_809C6090_jp(Npc_Post_Man* post, Game_Play* game_play) {
    extern void func_809C6620_jp(Npc_Post_Man*, Game_Play*, u8);
    s16* anglePtr = &post->actor.shape.rot.y;
    if (chase_angle(anglePtr, post->actor.yawTowardsPlayer, 0x400) == TRUE) {
        func_809C6620_jp(post, game_play, 10);
    }
    post->actor.world.rot.y = *anglePtr;
}

void func_809C60EC_jp(Npc_Post_Man* post, Game_Play* game_play) {
    extern void func_809C6620_jp(Npc_Post_Man*, Game_Play*, u8);
    if (!mDemo_Check(7, &post->actor)) {
        u8 action = 5;
        if (post->deliveryIndex == -1) {
            action = 4;
        }
        func_809C6620_jp(post, game_play, action);
    }
}

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/actors/ovl_Npc_Post_Man/ac_npc_post_man/func_809C6144_jp.s")

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/actors/ovl_Npc_Post_Man/ac_npc_post_man/func_809C6210_jp.s")

void func_809C633C_jp(Npc_Post_Man* post) {
    post->actor.speed = 0.0f;
    post->maxSpeed = 0.0f;
    post->acceleration = 0.0f;
    post->deceleration = 0.0f;
}

void func_809C635C_jp(Npc_Post_Man* post, Game_Play* game_play UNUSED) {
    post->actor.speed = 2.0f;
    post->maxSpeed = 2.0f;
    post->acceleration = 0.2f;
    post->deceleration = 0.2f;
    post->actor.terminalVelocity = 0.0f;
    post->actor.gravity = 0.0f;
}

void func_809C6394_jp(Npc_Post_Man* post, Game_Play* game_play UNUSED) {
    post->demoFlags = 0x183;
    post->maxSpeed = 0.05f;
    post->acceleration = 0.05f;
    post->deceleration = 0.05f;
    post->actor.terminalVelocity = -8.0f;
    post->actor.gravity = 0.8f;
    sAdo_OngenTrgStart(0x12B, &post->actor.world.pos);
}

void func_809C63F4_jp(Npc_Post_Man* post, Game_Play* game_play) {
    extern void func_809C5BA8_jp(Actor*);
    post->actor.terminalVelocity = 0.0f;
    post->actor.gravity = 0.57f;
    mEnv_regist_nature(&game_play->kankyo, func_809C5BA8_jp, post);
}

void func_809C6438_jp(Npc_Post_Man* post, Game_Play* game_play UNUSED) {
    post->actor.terminalVelocity = -14.0f;
    post->actor.gravity = 1.4f;
}

void func_809C645C_jp(Npc_Post_Man* post, Game_Play* game_play UNUSED) {
    post->actor.terminalVelocity = -8.0f;
    post->actor.gravity = 0.8f;
}

void func_809C6480_jp(Npc_Post_Man* post, Game_Play* game_play UNUSED) {
    post->acceleration = 0.1f;
    post->deceleration = 0.1f;
    post->maxSpeed = 1.0f;
}

void func_809C64A8_jp(Npc_Post_Man* post, Game_Play* game_play) {
    extern void func_800B71D4_jp(s32);
    extern s8 func_809C5A08_jp(Npc_Post_Man*);
    func_809C633C_jp(post);
    func_800B71D4_jp(post->deliveryIndex);
    func_809C5B5C_jp(post, game_play);
    if (post->deliveryIndex < 3) {
        post->deliveryIndex++;
        post->deliveryIndex = func_809C5A08_jp(post);
    } else {
        post->deliveryIndex = -1;
    }
}

void func_809C6518_jp(Npc_Post_Man* post, Game_Play* game_play UNUSED) {
    extern void func_8009D1A8_jp(Actor*);
    post->talkType = 1;
    func_8009D1A8_jp(&post->actor);
    mDemo_Set_ListenAble();
}

void func_809C6548_jp(Npc_Post_Man* post, Game_Play* game_play) {
    extern void func_809C5BA8_jp(Actor*);
    mEnv_regist_nature(&game_play->kankyo, func_809C5BA8_jp, post);
    func_809C633C_jp(post);
}

void func_809C6584_jp(Npc_Post_Man* post, Game_Play* game_play) {
    extern void func_809C5BA8_jp(Actor*);
    post->demoFlags = 0x83;
    mEnv_unregist_nature(&game_play->kankyo, func_809C5BA8_jp);
    post->cullFlag = TRUE;
}

void func_809C65C8_jp(Npc_Post_Man* post, Game_Play* game_play, u8 action) {
    extern Npc_Post_ManActionFunc D_809C68CC_jp[];
    D_809C68CC_jp[action](post, game_play);
}

void func_809C6600_jp(Npc_Post_Man* post, u8 action) {
    extern u8 D_809C6900_jp[];
    post->talkPermit = D_809C6900_jp[action];
}

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/actors/ovl_Npc_Post_Man/ac_npc_post_man/func_809C6620_jp.s")

void func_809C6688_jp(Actor* thisx, Game_Play* game_play) {
    extern void func_809C5768_jp(Npc_Post_Man*, Game_Play*);
    Npc_Post_Man* post = (Npc_Post_Man*)thisx;
    common_data.clip.unk_040->unk_D4(thisx, game_play);
    func_809C56F4_jp(post);
    func_809C58AC_jp(post, game_play);
    post->actionProc(post, game_play);
    common_data.clip.unk_040->unk_D8(thisx, game_play);
    func_809C5768_jp(post, game_play);
}

void func_809C6720_jp(Actor* thisx, Game_Play* game_play) {
    common_data.clip.unk_040->unk_E4(thisx, game_play);
}
