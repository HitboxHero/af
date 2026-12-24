#include "ac_npc_post_man.h"
#include "libc/stddef.h"
#include "../ovl_MailBox/ac_mailbox.h"
#include "m_lib.h"
#include "unknown_structs.h"
#include "libc64/qrand.h"
#include "m_actor_dlftbls.h"
#include "m_object.h"
#include "m_common_data.h"
#include "m_field_info.h"
#include "m_random_field.h"
#include "m_player_lib.h"
#include "macros.h"
#include "m_demo.h"
#include "m_kankyo.h"
#include "audio.h"
#include "m_collision_bg.h"
#include "overlays/gamestates/ovl_play/m_play.h"
#define aPMAN_landing func_809C5DDC_jp
#define aPMAN_walk func_809C5EDC_jp

#define aPMAN_check_culling func_809C5768_jp
#define aPMAN_check_delivery func_809C5930_jp
#define aPMAN_set_delivery_idx func_809C5A08_jp
#define aPMAN_enter func_809C5C90_jp
#define aPMAN_exit func_809C6210_jp
#define aPMAN_eff_wings func_809C5BA8_jp
#define aPMAN_fly_up func_809C6144_jp
#define aPMAN_set_animation func_809C56AC_jp
#define aPMAN_set_talk_info_talk_check func_809C5854_jp
#define aPMAN_setupAction func_809C6620_jp
#define aPMAN_BGcheck func_809C56F4_jp
#define aPMAN_talk_check func_809C58AC_jp
#define aPMAN_set_move_idx func_809C5AC8_jp
#define aPMAN_search_angle func_809C5AF0_jp
#define aPMAN_order_open_mailbox func_809C5B5C_jp
#define aPMAN_break func_809C5D54_jp
#define aPMAN_hover func_809C5D98_jp
#define aPMAN_kyoro func_809C5E68_jp
#define aPMAN_turn func_809C5E98_jp
#define aPMAN_delivery_turn func_809C5FA8_jp
#define aPMAN_delivery func_809C602C_jp
#define aPMAN_talk_turn func_809C6090_jp
#define aPMAN_talk_end_wait func_809C60EC_jp
#define aPMAN_clear_xz_spd func_809C633C_jp
#define aPMAN_enter_init func_809C635C_jp
#define aPMAN_break_init func_809C6394_jp
#define aPMAN_hover_init func_809C63F4_jp
#define aPMAN_landing_init func_809C6438_jp
#define aPMAN_kyoro_init func_809C645C_jp
#define aPMAN_walk_init func_809C6480_jp
#define aPMAN_delivery_init func_809C64A8_jp
#define aPMAN_talk_end_wait_init func_809C6518_jp
#define aPMAN_fly_up_init func_809C6548_jp
#define aPMAN_exit_init func_809C6584_jp
#define aPMAN_init_proc func_809C65C8_jp
#define aPMAN_set_talk_permit func_809C6600_jp
#define aPMAN_actor_move func_809C6688_jp
#define aPMAN_actor_draw func_809C6720_jp
enum {
    aPMAN_ACT_ENTER,
    aPMAN_ACT_BREAK,
    aPMAN_ACT_HOVER,
    aPMAN_ACT_LANDING,
    aPMAN_ACT_KYORO,
    aPMAN_ACT_TURN,
    aPMAN_ACT_WALK,
    aPMAN_ACT_DELIVERY_TURN,
    aPMAN_ACT_DELIVERY,
    aPMAN_ACT_TALK_TURN,
    aPMAN_ACT_TALK_END_WAIT,
    aPMAN_ACT_FLY_UP,
    aPMAN_ACT_EXIT,
    aPMAN_ACT_NUM
};

/* Original native callback and saved-state layouts; no size changes. */
typedef char PostManSizeCheck[(sizeof(Npc_Post_Man) == 0x94C) ? 1 : -1];
typedef char PostManHideFlagCheck[(offsetof(Npc_Post_Man, hideFlag) == 0x7FC) ? 1 : -1];
typedef char PostManPalTimerCheck[(offsetof(Npc_Post_Man, palActorIgnoreTimer) == 0x8AC) ? 1 : -1];
typedef char PostManCollisionCheck[(offsetof(Npc_Post_Man, collisionCheckKind) == 0x911) ? 1 : -1];
typedef char PostManFrameCheck[(offsetof(Npc_Post_Man, frameControl) == 0x198) ? 1 : -1];
typedef char PostManActionCheck[(offsetof(Npc_Post_Man, actionProc) == 0x938) ? 1 : -1];
typedef char PostManDirectionCheck[(offsetof(Npc_Post_Man, postOfficeDirection) == 0x93E) ? 1 : -1];
typedef char PostManHomeCheck[(offsetof(Save, homes) == 0x3588) ? 1 : -1];
/* Save alignment differs in the host syntax checker; assert the target ABI. */
#ifndef CC_CHECK
typedef char PostManDeliveryFlagsCheck[(offsetof(Save, mailRecipientFlags) == 0xEF68) ? 1 : -1];
typedef char PostManLeafletFlagsCheck[(offsetof(Save, leafletRecipientFlags) == 0xF3E8) ? 1 : -1];
typedef char PostManEventFlagsCheck[(offsetof(Save, eventMailFlags) == 0xF3EA) ? 1 : -1];
#endif
typedef char PostManAnimationClipCheck[(offsetof(Clip_unk_040, animation_init_proc) == 0x104) ? 1 : -1];
typedef char PostManMailboxRequestCheck[(offsetof(MailBox, request) == 0x31C) ? 1 : -1];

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

void aPMAN_actor_ct(Actor* thisx, Game_Play* play) {
    extern struct_809AEFA4 D_809C6774_jp;
    extern void aPMAN_setupAction(Npc_Post_Man*, Game_Play*, u8);
    extern s8 aPMAN_set_delivery_idx(Npc_Post_Man*);
    extern s8 aPMAN_set_move_idx(Npc_Post_Man*);
    if (common_data.clip.unk_040->unk_BC(thisx, play) == TRUE) {
        Npc_Post_Man* post = (Npc_Post_Man*)thisx;
        common_data.clip.unk_040->unk_C0(thisx, play, &D_809C6774_jp);
        post->collisionCheckKind = 2;
        post->hideFlag = FALSE;
        post->demoFlags = 0x83;
        post->routeIndex = 6;
        post->deliveryIndex = aPMAN_set_delivery_idx(post);
        post->moveIndex = aPMAN_set_move_idx(post);
        post->palActorIgnoreTimer = -1;
        thisx->colStatus.mass = MASS_HEAVY;
        thisx->world.pos.y = mCoBG_GetBgY_AngleS_FromWpos(NULL, thisx->world.pos, 0.0f) + 160.0f;
        thisx->shape.drawShadow = TRUE;
        {
            s32 bx;
            s32 bz;
            s32 pbx;
            s32 pbz;
            mFI_BlockKind2BkNum(&bx, &bz, mRF_BLOCKKIND_PLAYER);
            thisx->blockX = bx;
            thisx->blockZ = bz;
            mFI_BlockKind2BkNum(&pbx, &pbz, mRF_BLOCKKIND_POSTOFFICE);
            post->postOfficeDirection = bx < pbx;
        }
        aPMAN_setupAction(post, play, aPMAN_ACT_ENTER);
    }
}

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

typedef struct PostManAnimationInfo {
    s32 animationIndex;
    s32 talkFlag;
} PostManAnimationInfo;

void aPMAN_set_animation(Npc_Post_Man* post, u8 action) {
    extern PostManAnimationInfo D_809C6790_jp[];
    PostManAnimationInfo* info = &D_809C6790_jp[action];
    common_data.clip.unk_040->animation_init_proc(&post->actor, info->animationIndex, info->talkFlag);
}

void aPMAN_BGcheck(Npc_Post_Man* post) {
    mCoBG_BgCheckControll(NULL, &post->actor, 8.0f, 0.0f, 1, 0, 0);
    post->groundY = mCoBG_GetBgY_AngleS_FromWpos(NULL, post->actor.world.pos, 0.0f);
}

void aPMAN_check_culling(Npc_Post_Man* post, Game_Play* play) {
    if (post->cullFlag == TRUE) {
        if (!(post->actor.flags & 0x40)) {
            Actor_delete(&post->actor);
        }
    } else {
        if (post->action != aPMAN_ACT_ENTER) {
            Actor* player = (Actor*)get_player_actor_withoutCheck(play);
            s32 bx;
            s32 bz;
            if (player != NULL && mFI_Wpos2BlockNum(&bx, &bz, player->world.pos)) {
                if (ABS(bx - 3) > 1 || ABS(bz - 2) > 1) {
                    Actor_delete(&post->actor);
                }
            }
        }
    }
}

void aPMAN_set_talk_info_talk_check(Actor* thisx) {
    extern f32 D_FLT_809C687C_jp[];
    extern s32 D_809C6884_jp[];
    Npc_Post_Man* post = (Npc_Post_Man*)thisx;
    s32 type = post->talkType;
    s32 msg = D_809C6884_jp[type] + (s32)(fqrand() * D_FLT_809C687C_jp[type]);
    mDemo_Set_msg_num(msg);
}

void aPMAN_talk_check(Npc_Post_Man* post, Game_Play* game_play) {
    extern void aPMAN_set_talk_info_talk_check(Actor*);
    extern void aPMAN_setupAction(Npc_Post_Man*, Game_Play*, u8);
    if (post->talkPermit == 1) {
        if (mDemo_Check(7, &post->actor) == 1) {
            if (!mDemo_Check_ListenAble()) {
                aPMAN_setupAction(post, game_play, aPMAN_ACT_TALK_TURN);
            }
        } else {
            mDemo_Request(7, &post->actor, aPMAN_set_talk_info_talk_check);
        }
    }
}

s32 aPMAN_check_delivery(s32 house) {
    extern s32 func_80094C10_jp(s32);
    extern s32 func_800816C0_jp(s32);
    s32 deliveryFlags = common_data.save.mailRecipientFlags;
    s32 leafletFlags = common_data.save.leafletRecipientFlags;
    s32 eventFlags = common_data.save.eventMailFlags;
    s32 player = func_80094C10_jp(house);
    s32 ret = FALSE;
    if (player < PLAYER_NUM) {
        if (!func_800816C0_jp(player)) {
            if (((deliveryFlags >> house) & 1) != 0 ||
                ((leafletFlags >> house) & 1) == 0 ||
                ((eventFlags >> house) & 1) == 0) {
                ret = TRUE;
            }
        } else if ((deliveryFlags >> house) & 1) {
            ret = TRUE;
        }
    }
    return ret;
}

s8 aPMAN_set_delivery_idx(Npc_Post_Man* post) {
    s32 index = post->deliveryIndex;
    if (index != -1) {
        mHm_hs_c* home = &common_data.save.homes[index];
        s32 i;
        for (i = index; i < PLAYER_NUM; i++) {
            if (!mPr_NullCheckPersonalID(&home->ownerID) && aPMAN_check_delivery(i) == TRUE) {
                return i;
            }
            home++;
        }
    }
    return -1;
}

s8 aPMAN_set_move_idx(Npc_Post_Man* post) {
    extern s8 D_809C688C_jp[][7];
    return D_809C688C_jp[post->deliveryIndex][post->routeIndex];
}

s32 aPMAN_search_angle(Npc_Post_Man* post) {
    extern xyz_t D_809C67F8_jp[];
    s32 index = post->moveIndex;
    s16 angle = search_position_angleY(&post->actor.world.pos, &D_809C67F8_jp[index]);
    s16* anglePtr = &post->actor.shape.rot.y;
    s32 result = chase_angle(anglePtr, angle, 0x400);
    post->actor.world.rot.y = *anglePtr;
    return result;
}

void aPMAN_order_open_mailbox(Npc_Post_Man* post, Game_Play* game_play) {
    s32 index = post->deliveryIndex;
    Actor* mailbox = Actor_info_fgName_search(&game_play->actorInfo, 0xA000 + index, 0);
    if (mailbox != NULL) {
        ((MailBox*)mailbox)->request = 1;
    }
}

void aPMAN_eff_wings(Actor* thisx) {
    Kankyo* kankyo = &((Game_Play*)gamePT)->kankyo;
    Actor* wingActor = (Actor*)kankyo->nature.arg;
    if (thisx != wingActor && thisx->unk_0B4 == TRUE) {
        f32 dist = search_position_distanceXZ(&wingActor->world.pos, &thisx->world.pos);
        if (dist < 60.0f) {
            s16 angle = search_position_angleY(&wingActor->world.pos, &thisx->world.pos);
            dist = (60.0f - dist) / 60.0f;
            dist *= dist;
            dist *= 20.0f;
            thisx->velocity.x += dist * sin_s(angle);
            thisx->velocity.z += dist * cos_s(angle);
        }
    }
}

void aPMAN_enter(Npc_Post_Man* post, Game_Play* play) {
    extern xyz_t D_809C68A8_jp;
    extern void aPMAN_setupAction(Npc_Post_Man*, Game_Play*, u8);
    xyz_t* pos = &post->actor.world.pos;
    {
        s16 angle = search_position_angleY(pos, &D_809C68A8_jp);
        chase_angle(&post->actor.world.rot.y, angle, 0x400);
        post->actor.shape.rot.y = post->actor.world.rot.y;
    }
    {
        f32 dist = search_position_distanceXZ(pos, &D_809C68A8_jp);
        if (dist < 40.0f) {
            aPMAN_setupAction(post, play, aPMAN_ACT_BREAK);
        }
    }
    {
        Actor* player = (Actor*)get_player_actor_withoutCheck(play);
        if (player != NULL) {
            common_data.clip.unk_040->set_head_request_act_proc(&post->actor, 3, 1, player, NULL);
        }
    }
}

void aPMAN_break(Npc_Post_Man* post, Game_Play* game_play) {
    extern void aPMAN_setupAction(Npc_Post_Man*, Game_Play*, u8);
    f32 height = post->actor.world.pos.y - post->groundY;
    if (height < 100.0f) {
        aPMAN_setupAction(post, game_play, aPMAN_ACT_HOVER);
    }
}

void aPMAN_hover(Npc_Post_Man* post, Game_Play* game_play) {
    extern void aPMAN_setupAction(Npc_Post_Man*, Game_Play*, u8);
    f32 height = post->actor.world.pos.y - post->groundY;
    if (height < 40.0f) {
        aPMAN_setupAction(post, game_play, aPMAN_ACT_LANDING);
    }
}

void aPMAN_landing(Npc_Post_Man* post, Game_Play* play) {
    extern void aPMAN_setupAction(Npc_Post_Man*, Game_Play*, u8);
    if (post->actor.colCheck.colResult.onGround) {
        post->actor.speed = 0.0f;
        post->acceleration = 0.0f;
        post->deceleration = 0.0f;
    }
    if (post->animationState == TRUE) {
        u8 action = aPMAN_ACT_FLY_UP;
        if (post->deliveryIndex != -1) {
            action = aPMAN_ACT_TURN;
        }
        post->nextAction = action;
        aPMAN_setupAction(post, play, aPMAN_ACT_KYORO);
        mEnv_unregist_nature(&play->kankyo, aPMAN_eff_wings);
    }
}

void aPMAN_kyoro(Npc_Post_Man* post, Game_Play* game_play) {
    extern void aPMAN_setupAction(Npc_Post_Man*, Game_Play*, u8);
    if (post->animationState == TRUE) {
        aPMAN_setupAction(post, game_play, post->nextAction);
    }
}

void aPMAN_turn(Npc_Post_Man* post, Game_Play* game_play) {
    extern void aPMAN_setupAction(Npc_Post_Man*, Game_Play*, u8);
    if (aPMAN_search_angle(post) == TRUE) {
        post->nextAction = aPMAN_ACT_WALK;
        aPMAN_setupAction(post, game_play, aPMAN_ACT_KYORO);
    }
}

void aPMAN_walk(Npc_Post_Man* post, Game_Play* play) {
    extern void aPMAN_setupAction(Npc_Post_Man*, Game_Play*, u8);
    extern xyz_t D_809C67F8_jp[];
    s32 index = post->moveIndex;
    f32 dist;
    aPMAN_search_angle(post);
    dist = search_position_distanceXZ(&post->actor.world.pos, &D_809C67F8_jp[index]);
    if (ABS(dist) < 1.0f) {
        post->routeIndex = post->moveIndex;
        if (post->deliveryIndex != post->routeIndex) {
            post->moveIndex = aPMAN_set_move_idx(post);
        } else {
            aPMAN_setupAction(post, play, aPMAN_ACT_DELIVERY_TURN);
        }
    }
}

void aPMAN_delivery_turn(Npc_Post_Man* post, Game_Play* game_play) {
    extern void aPMAN_setupAction(Npc_Post_Man*, Game_Play*, u8);
    extern xyz_t D_809C684C_jp[];
    s32 index = post->deliveryIndex;
    s16 angle = search_position_angleY(&post->actor.world.pos, &D_809C684C_jp[index]);
    s16* anglePtr = &post->actor.shape.rot.y;
    if (chase_angle(anglePtr, angle, 0x400) == TRUE) {
        aPMAN_setupAction(post, game_play, aPMAN_ACT_DELIVERY);
    }
    post->actor.world.rot.y = *anglePtr;
}

void aPMAN_delivery(Npc_Post_Man* post, Game_Play* game_play) {
    extern void aPMAN_setupAction(Npc_Post_Man*, Game_Play*, u8);
    if (post->animationState == TRUE) {
        u8 action = aPMAN_ACT_FLY_UP;
        if (post->deliveryIndex != -1) {
            post->moveIndex = aPMAN_set_move_idx(post);
            post->nextAction = aPMAN_ACT_TURN;
            action = aPMAN_ACT_KYORO;
        }
        aPMAN_setupAction(post, game_play, action);
    }
}

void aPMAN_talk_turn(Npc_Post_Man* post, Game_Play* game_play) {
    extern void aPMAN_setupAction(Npc_Post_Man*, Game_Play*, u8);
    s16* anglePtr = &post->actor.shape.rot.y;
    if (chase_angle(anglePtr, post->actor.yawTowardsPlayer, 0x400) == TRUE) {
        aPMAN_setupAction(post, game_play, aPMAN_ACT_TALK_END_WAIT);
    }
    post->actor.world.rot.y = *anglePtr;
}

void aPMAN_talk_end_wait(Npc_Post_Man* post, Game_Play* game_play) {
    extern void aPMAN_setupAction(Npc_Post_Man*, Game_Play*, u8);
    if (!mDemo_Check(7, &post->actor)) {
        u8 action = aPMAN_ACT_TURN;
        if (post->deliveryIndex == -1) {
            action = aPMAN_ACT_KYORO;
        }
        aPMAN_setupAction(post, game_play, action);
    }
}

void aPMAN_fly_up(Npc_Post_Man* post, Game_Play* play) {
    extern void aPMAN_setupAction(Npc_Post_Man*, Game_Play*, u8);
    FrameControl* fc = &post->frameControl;
    f32 trigger = 8.0f;
    f32 current = fc->currentFrame;
    if (current >= trigger) {
        if (cKF_FrameControl_passCheck_now(fc, trigger) == TRUE) {
            post->actor.velocity.y = 4.0f;
            post->actor.terminalVelocity = -4.0f;
            post->actor.gravity = 0.23f;
        } else if (post->actor.velocity.y < 0.0f) {
            post->actor.terminalVelocity = 1.0f;
            post->actor.gravity = 0.1f;
        }
    }
    if (post->animationState == TRUE) {
        aPMAN_setupAction(post, play, aPMAN_ACT_EXIT);
    }
}

void aPMAN_exit(Npc_Post_Man* post, Game_Play* play) {
    extern xyz_t D_809C68B4_jp[];
    s32 i = post->postOfficeDirection;
    s32 bx;
    s32 bz;
    {
        xyz_t* pos = &post->actor.world.pos;
        s16 angle = search_position_angleY(pos, &D_809C68B4_jp[i]);
        chase_angle(&post->actor.world.rot.y, angle, 0x400);
        post->actor.shape.rot.y = post->actor.world.rot.y;
    }
    {
        f32 height;
        mFI_Wpos2BlockNum(&bx, &bz, post->actor.world.pos);
        if (bx != post->actor.blockX || bz != post->actor.blockZ) {
            post->actor.terminalVelocity = 1.0f;
        } else {
            height = post->actor.world.pos.y - post->groundY;
            if (height > 155.0f) {
                post->actor.terminalVelocity = 0.0f;
            }
            if (height > 140.0f) {
                post->acceleration = 0.2f;
                post->deceleration = 0.2f;
                post->maxSpeed = 2.0f;
            }
        }
    }
}

void aPMAN_clear_xz_spd(Npc_Post_Man* post) {
    post->actor.speed = 0.0f;
    post->maxSpeed = 0.0f;
    post->acceleration = 0.0f;
    post->deceleration = 0.0f;
}

void aPMAN_enter_init(Npc_Post_Man* post, Game_Play* game_play UNUSED) {
    post->actor.speed = 2.0f;
    post->maxSpeed = 2.0f;
    post->acceleration = 0.2f;
    post->deceleration = 0.2f;
    post->actor.terminalVelocity = 0.0f;
    post->actor.gravity = 0.0f;
}

void aPMAN_break_init(Npc_Post_Man* post, Game_Play* game_play UNUSED) {
    post->demoFlags = 0x183;
    post->maxSpeed = 0.05f;
    post->acceleration = 0.05f;
    post->deceleration = 0.05f;
    post->actor.terminalVelocity = -8.0f;
    post->actor.gravity = 0.8f;
    sAdo_OngenTrgStart(0x12B, &post->actor.world.pos);
}

void aPMAN_hover_init(Npc_Post_Man* post, Game_Play* game_play) {
    extern void aPMAN_eff_wings(Actor*);
    post->actor.terminalVelocity = 0.0f;
    post->actor.gravity = 0.57f;
    mEnv_regist_nature(&game_play->kankyo, aPMAN_eff_wings, post);
}

void aPMAN_landing_init(Npc_Post_Man* post, Game_Play* game_play UNUSED) {
    post->actor.terminalVelocity = -14.0f;
    post->actor.gravity = 1.4f;
}

void aPMAN_kyoro_init(Npc_Post_Man* post, Game_Play* game_play UNUSED) {
    post->actor.terminalVelocity = -8.0f;
    post->actor.gravity = 0.8f;
}

void aPMAN_walk_init(Npc_Post_Man* post, Game_Play* game_play UNUSED) {
    post->acceleration = 0.1f;
    post->deceleration = 0.1f;
    post->maxSpeed = 1.0f;
}

void aPMAN_delivery_init(Npc_Post_Man* post, Game_Play* game_play) {
    extern void func_800B71D4_jp(s32);
    extern s8 aPMAN_set_delivery_idx(Npc_Post_Man*);
    aPMAN_clear_xz_spd(post);
    func_800B71D4_jp(post->deliveryIndex);
    aPMAN_order_open_mailbox(post, game_play);
    if (post->deliveryIndex < 3) {
        post->deliveryIndex++;
        post->deliveryIndex = aPMAN_set_delivery_idx(post);
    } else {
        post->deliveryIndex = -1;
    }
}

void aPMAN_talk_end_wait_init(Npc_Post_Man* post, Game_Play* game_play UNUSED) {
    extern void func_8009D1A8_jp(Actor*);
    post->talkType = 1;
    func_8009D1A8_jp(&post->actor);
    mDemo_Set_ListenAble();
}

void aPMAN_fly_up_init(Npc_Post_Man* post, Game_Play* game_play) {
    extern void aPMAN_eff_wings(Actor*);
    mEnv_regist_nature(&game_play->kankyo, aPMAN_eff_wings, post);
    aPMAN_clear_xz_spd(post);
}

void aPMAN_exit_init(Npc_Post_Man* post, Game_Play* game_play) {
    extern void aPMAN_eff_wings(Actor*);
    post->demoFlags = 0x83;
    mEnv_unregist_nature(&game_play->kankyo, aPMAN_eff_wings);
    post->cullFlag = TRUE;
}

void aPMAN_init_proc(Npc_Post_Man* post, Game_Play* game_play, u8 action) {
    extern Npc_Post_ManActionFunc D_809C68CC_jp[];
    D_809C68CC_jp[action](post, game_play);
}

void aPMAN_set_talk_permit(Npc_Post_Man* post, u8 action) {
    extern u8 D_809C6900_jp[];
    post->talkPermit = D_809C6900_jp[action];
}

void aPMAN_setupAction(Npc_Post_Man* post, Game_Play* play, u8 action) {
    extern Npc_Post_ManActionFunc D_809C6910_jp[];
    post->action = action;
    post->actionProc = D_809C6910_jp[action];
    aPMAN_set_animation(post, action);
    aPMAN_init_proc(post, play, action);
    aPMAN_set_talk_permit(post, action);
}

void aPMAN_actor_move(Actor* thisx, Game_Play* game_play) {
    extern void aPMAN_check_culling(Npc_Post_Man*, Game_Play*);
    Npc_Post_Man* post = (Npc_Post_Man*)thisx;
    common_data.clip.unk_040->unk_D4(thisx, game_play);
    aPMAN_BGcheck(post);
    aPMAN_talk_check(post, game_play);
    post->actionProc(post, game_play);
    common_data.clip.unk_040->unk_D8(thisx, game_play);
    aPMAN_check_culling(post, game_play);
}

void aPMAN_actor_draw(Actor* thisx, Game_Play* game_play) {
    common_data.clip.unk_040->unk_E4(thisx, game_play);
}
