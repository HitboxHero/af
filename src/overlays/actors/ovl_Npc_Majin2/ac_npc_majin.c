#include "ac_npc_majin.h"

/* Established GameCube role names, original native linker symbols. */
#define aMJN2_check_submenu func_809B4118_jp
#define aMJN2_wait func_809B4294_jp
#include "m_lib.h"
#include "m_actor_dlftbls.h"
#include "m_object.h"
#include "m_common_data.h"
#include "m_demo.h"
#include "m_bgm.h"
#include "m_player_lib.h"
#include "m_msg_main.h"
#include "overlays/actors/player_actor/m_player.h"

/* Native Majin roles. */
#define aMJN2_call_init func_809B44FC_jp
#define aMJN2_wait_talk_proc func_809B3DE8_jp
extern void func_809B3E5C_jp(Npc_Majin2*, s32);
#define aMJN2_set_force_talk_info func_809B3E78_jp
#define aMJN2_start_wait func_809B4200_jp
#define aMJN2_start_wait_st func_809B423C_jp
extern void func_809B4594_jp(Npc_Majin2*, Game_Play*, s32);
extern s32 func_800B5FD0_jp(Game_Play*);
extern s32 func_8009DBB0_jp(MessageWindow*);

#include "overlays/gamestates/ovl_play/m_play.h"

void aMJN2_actor_ct(Actor* thisx, Game_Play* game_play);
void aMJN2_actor_dt(Actor* thisx, Game_Play* game_play);
void aMJN2_actor_init(Actor* thisx, Game_Play* game_play);
void aMJN2_actor_save(Actor* thisx, Game_Play* game_play);

#include "m_controller.h"
extern s32 D_809B47E4_jp[];

#if 0
ActorProfile Npc_Majin2_Profile = {
    /* */ ACTOR_NPC_MAJIN2,
    /* */ ACTOR_PART_NPC,
    /* */ ACTOR_FLAG_10 | ACTOR_FLAG_20,
    /* */ 0xD065,
    /* */ GAMEPLAY_KEEP,
    /* */ sizeof(Npc_Majin2),
    /* */ aMJN2_actor_ct,
    /* */ aMJN2_actor_dt,
    /* */ aMJN2_actor_init,
    /* */ (void*)none_proc1,
    /* */ aMJN2_actor_save,
};
#endif

void aMJN2_actor_ct(Actor* thisx, Game_Play* game_play) {
    extern struct struct_809AEFA4 D_809B4784_jp;
    extern void func_809B4700_jp(Npc_Majin2* actor, Game_Play* game_play, s32);
    Npc_Majin2* actor = (Npc_Majin2*)thisx;
    if (common_data.clip.unk_040->unk_BC(thisx, game_play) == TRUE) {
        actor->scheduleProc = func_809B4700_jp;
        common_data.clip.unk_040->unk_C0(thisx, game_play, &D_809B4784_jp);
    }
}

void aMJN2_actor_save(Actor* thisx, Game_Play* game_play) {
    common_data.clip.unk_040->unk_C8(thisx, game_play);
}

void aMJN2_actor_dt(Actor* thisx, Game_Play* game_play) {
    extern void func_800B21D0_jp(s32);
    common_data.clip.unk_040->unk_C4(thisx, game_play);
    common_data.unk_10A68 = 0;
    common_data.clip.unk_090->effect_kill_proc(0x5E, 0xFFFF);
    *((u8*)game_play + 0x1D9E) = 0;
    func_800B21D0_jp(0);
}

void aMJN2_actor_init(Actor* thisx, Game_Play* game_play) {
    common_data.clip.unk_040->unk_CC(thisx, game_play);
}

void func_809B3D70_jp(Actor* thisx, Game_Play* game_play) {
    common_data.clip.unk_040->unk_D0(thisx, game_play);
    thisx->shape.drawShadow = 0;
}

void func_809B3DA8_jp(Npc_Majin2* actor, s32 index) {
    extern s16 D_809B47A0_jp[];
    common_data.clip.unk_040->animation_init_proc(&actor->actor, D_809B47A0_jp[index], 0);
}

void aMJN2_wait_talk_proc(Npc_Majin2* actor, Game_Play* play UNUSED) {
    MessageWindow* window = mMsg_Get_base_window_p();
    if (func_8009DBB0_jp(window) == 0x2364 && func_8009E908_jp(window) == TRUE) {
        if (mChoice_Get_ChoseNum(mChoice_Get_base_window_p()) == 0) {
            func_809B3E5C_jp(actor, 1);
        }
    }
}

void func_809B3E5C_jp(Npc_Majin2* actor, s32 index) {
    extern ActorFunc D_809B47B0_jp[];
    actor->extraTalk = D_809B47B0_jp[index];
}

void aMJN2_set_force_talk_info(Actor* thisx) {
    typedef struct {
        s32 message;
        ActorFunc proc;
    } TalkData;
    extern TalkData D_809B47B8_jp[];
    Npc_Majin2* actor = (Npc_Majin2*)thisx;
    TalkData* data = &D_809B47B8_jp[actor->otherTalkIndex];
    mDemo_Set_msg_num(data->message);
    mDemo_Set_talk_turn(TRUE);
    actor->extraTalk = data->proc;
    if (thisx->xzDistToPlayer > 140.0f) {
        mDemo_Set_camera(TRUE);
    }
    mPlib_Set_able_hand_all_item_in_demo(TRUE);
    mBGMPsComp_make_ps_quietField(0);
    actor->nextThink = 3;
}

void func_809B3F10_jp(Actor* thisx, Game_Play* game_play UNUSED) {
    extern void func_809B3E78_jp(Actor*);
    mDemo_Request(8, thisx, func_809B3E78_jp);
}

void func_809B3F44_jp(Actor* thisx) {
    typedef struct {
        s32 message;
        ActorFunc proc;
    } TalkData;
    extern TalkData D_809B47D0_jp[];
    Npc_Majin2* actor = (Npc_Majin2*)thisx;
    TalkData* data = &D_809B47D0_jp[actor->talkIndex];
    mDemo_Set_msg_num(data->message);
    mDemo_Set_talk_turn(TRUE);
    actor->extraTalk = data->proc;
    mPlib_Set_able_hand_all_item_in_demo(TRUE);
    mBGMPsComp_make_ps_quiet(0);
    actor->nextThink = 6;
}

void func_809B3FB4_jp(Actor* thisx, Game_Play* game_play UNUSED) {
    extern void func_809B3F44_jp(Actor*);
    mDemo_Request(7, thisx, func_809B3F44_jp);
}

s32 func_809B3FE8_jp(Npc_Majin2* actor, Game_Play* game_play UNUSED) {
    actor->talkRequest = (ActorFunc)none_proc1;
    mDemo_Set_ListenAble();
    return TRUE;
}

/* GameCube aMJN2_talk_end_chk; native reset type and action preserved. */
s32 func_809B4018_jp(Actor* actor, Game* game) {
    Npc_Majin2* self = (Npc_Majin2*)actor;
    Game_Play* play = (Game_Play*)game;
    s32 result = FALSE;
    self->extraTalk(&self->actor, play);
    if (!mDemo_Check(8, &self->actor) && !mDemo_Check(7, &self->actor)) {
        if (self->nextThink == 3) {
            mBGMPsComp_delete_ps_quietField();
        }
        common_data.unk_10A69[0] = 0;
        func_809B4594_jp(self, play, self->nextThink);
        result = TRUE;
    }
    return result;
}

void func_809B40B8_jp(Npc_Majin2* actor) {
    actor->requestPriority = 1;
    actor->requestAction = 0x12;
    actor->requestType = 2;
}

void func_809B40D8_jp(Npc_Majin2* actor, Game_Play* game_play UNUSED) {
    actor->actionStep = 0;
}

void func_809B40E8_jp(Npc_Majin2* actor, Game_Play* game_play, s32 index) {
    extern void (*D_809B47D8_jp[])(Npc_Majin2* actor, Game_Play* game_play, s32);
    D_809B47D8_jp[index](actor, game_play, index);
}

s32 aMJN2_check_submenu(Game_Play* play) {
    s32 result = FALSE;

    if (chkTrigger(0x1000) ||
        (chkTrigger(0x10) && common_data.mapFlag == 1) == TRUE) {
        result = TRUE;
    } else {
        Player* player = get_player_actor_withoutCheck(play);

        if (player != NULL && player->pressedAButton == 1) {
            s16 angle = player->actor.shape.rot.y + 0x8000;

            if ((angle >= 0 ? angle : -angle) < 0x2000) {
                u16 item = player->itemInFront;

                if (item == 7 || item == 11 ||
                    item == 12 || item == 13) {
                    result = TRUE;
                }
            }
        }
    }

    return result;
}

void aMJN2_start_wait(Npc_Majin2* actor, Game_Play* play) {
    if (!func_800B5FD0_jp(play)) {
        func_809B4594_jp(actor, play, 2);
    }
}

void aMJN2_start_wait_st(Npc_Majin2* actor, Game_Play* play) {
    Player* player = get_player_actor_withoutCheck(play);
    if (player != NULL && player->actor.world.pos.z > 970.0f) {
        func_809B4594_jp(actor, play, 2);
    }
}

void aMJN2_wait(Npc_Majin2* actor, Game_Play* play) {
    s32 resetType = (u8)common_data.unk_10A69[0];

    play->submenu.unk_E2 = TRUE;

    if (resetType == 0) {
        if (aMJN2_check_submenu(play) == TRUE) {
            resetType = 3;
        } else if (get_player_actor_withoutCheck((Game_Play*)gamePT)->unk_11B0) {
            resetType = 2;
        }
    }

    if (resetType != 0 &&
        !mDemo_Check(8, &actor->actor) &&
        !mDemo_Check(7, &actor->actor)) {
        func_809B4594_jp(actor, play, D_809B47E4_jp[resetType]);
    }
}

void func_809B4360_jp(Npc_Majin2* actor, Game_Play* game_play UNUSED) {
    if (actor->animationState == 1) {
        Actor_delete(&actor->actor);
    }
}

void func_809B4394_jp(Npc_Majin2* actor, Game_Play* game_play) {
    if (actor->actionIndex == 0x12) {
        actor->actionProc(actor, game_play);
    } else if (actor->actionStep == 0xFF) {
        func_809B40B8_jp(actor);
    }
}

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/actors/ovl_Npc_Majin2/ac_npc_majin/func_809B43E8_jp.s")

void aMJN2_call_init(Npc_Majin2* actor, Game_Play* play) {
    s16 animation = 0x4e;
    actor->hideRequest = FALSE;
    actor->animWait = animation;
    actor->animTalk = animation;
    common_data.clip.unk_090->unk_00(0x5E, actor->actor.world.pos, 3, actor->actor.shape.rot.y,
                                   (Game*)play, 0xFFFF, 1, 0);
}

void func_809B4594_jp(Npc_Majin2* actor, Game_Play* game_play, s32 index) {
    typedef struct {
        Npc_Majin2ActionFunc action;
        Npc_Majin2ActionFunc init;
        ActorFunc request;
        s8 talk; s8 otherTalk; u8 next;
    } ThinkData;
    extern ThinkData D_809B4824_jp[];
    ThinkData* data = &D_809B4824_jp[index];
    actor->thinkIndex = index;
    actor->actionProc = data->action;
    actor->talkRequest = data->request;
    if (data->talk >= 0) {
        actor->talkIndex = data->talk;
    }
    if (data->otherTalk >= 0) {
        actor->otherTalkIndex = data->otherTalk;
    }
    actor->nextThink = data->next;
    func_809B3DA8_jp(actor, index);
    data->init(actor, game_play);
}

void func_809B4624_jp(Npc_Majin2* actor, Game_Play* game_play, s32 index) {
    extern void (*D_809B4894_jp[])(Npc_Majin2* actor, Game_Play* game_play, s32);
    D_809B4894_jp[index](actor, game_play, index);
}

void func_809B4654_jp(Npc_Majin2* actor, Game_Play* game_play) {
    actor->thinkProc = func_809B4624_jp;
    common_data.clip.unk_040->unk_110(&actor->actor, game_play, 8, 0);
}

void func_809B4694_jp(Npc_Majin2* actor, Game_Play* game_play) {
    if (common_data.clip.unk_040->unk_110(&actor->actor, game_play, -1, 1) == 0) {
        common_data.clip.unk_040->unk_110(&actor->actor, game_play, -1, 2);
    }
}

void func_809B4700_jp(Npc_Majin2* actor, Game_Play* game_play, s32 index) {
    extern void (*D_809B489C_jp[])(Npc_Majin2* actor, Game_Play* game_play, s32);
    D_809B489C_jp[index](actor, game_play, index);
}

void func_809B4730_jp(Actor* thisx, Game_Play* game_play) {
    common_data.clip.unk_040->unk_E4(thisx, game_play);
}
