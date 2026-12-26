#include "ovl_Npc_Majin.h"

/* Established GameCube role names, original native linker symbols. */
#define aMJN_talk_end_chk func_809B34C4_jp
#include "m_lib.h"
#include "m_actor_dlftbls.h"
#include "m_object.h"
#include "m_common_data.h"
#include "m_demo.h"
#include "m_bgm.h"
#include "m_player_lib.h"
#include "overlays/actors/player_actor/m_player.h"

/* Native Majin roles. */
#define aMJN_talk_init func_809B3464_jp
#define aMJN_start_wait_st func_809B3630_jp
#define aMJN_start_wait func_809B3590_jp
#define aMJN_call_init func_809B3884_jp
extern void func_809B38A0_jp(Npc_Majin*, Game_Play*, s32);
extern s32 func_800B5FD0_jp(Game_Play*);

#include "overlays/gamestates/ovl_play/m_play.h"

void aMJN_actor_ct(Actor* thisx, Game_Play* game_play);
void aMJN_actor_dt(Actor* thisx, Game_Play* game_play);
void aMJN_actor_init(Actor* thisx, Game_Play* game_play);
void aMJN_actor_save(Actor* thisx, Game_Play* game_play);

#if 0
ActorProfile Npc_Majin_Profile = {
    /* */ ACTOR_NPC_MAJIN,
    /* */ ACTOR_PART_NPC,
    /* */ ACTOR_FLAG_10 | ACTOR_FLAG_20,
    /* */ 0xD03E,
    /* */ GAMEPLAY_KEEP,
    /* */ sizeof(Npc_Majin),
    /* */ aMJN_actor_ct,
    /* */ aMJN_actor_dt,
    /* */ aMJN_actor_init,
    /* */ (void*)none_proc1,
    /* */ aMJN_actor_save,
};
#endif

void aMJN_actor_ct(Actor* thisx, Game_Play* game_play) {
    extern struct struct_809AEFA4 D_809B3A74_jp;
    extern void func_809B39F4_jp(Npc_Majin* actor, Game_Play* game_play, s32);
    Npc_Majin* actor = (Npc_Majin*)thisx;
    if (common_data.clip.unk_040->unk_BC(thisx, game_play) == TRUE) {
        actor->scheduleProc = func_809B39F4_jp;
        common_data.clip.unk_040->unk_C0(thisx, game_play, &D_809B3A74_jp);
    }
}

void aMJN_actor_save(Actor* thisx, Game_Play* game_play) {
    common_data.clip.unk_040->unk_C8(thisx, game_play);
}

void aMJN_actor_dt(Actor* thisx, Game_Play* game_play) {
    extern void func_800B21D0_jp(s32);
    common_data.clip.unk_040->unk_C4(thisx, game_play);
    common_data.unk_10A68 = 0;
    common_data.clip.unk_090->effect_kill_proc(0x5E, 0xFFFF);
    *((u8*)game_play + 0x1D9E) = 0;
    func_800B21D0_jp(0);
}

void aMJN_actor_init(Actor* thisx, Game_Play* game_play) {
    common_data.clip.unk_040->unk_CC(thisx, game_play);
}

void func_809B3350_jp(Actor* thisx, Game_Play* game_play) {
    common_data.clip.unk_040->unk_D0(thisx, game_play);
    thisx->shape.drawShadow = 0;
}

void func_809B3388_jp(Npc_Majin* actor, s32 index) {
    extern s16 D_809B3A90_jp[];
    common_data.clip.unk_040->animation_init_proc(&actor->actor, D_809B3A90_jp[index], 0);
}

void func_809B33C8_jp(Actor* thisx) {
    typedef struct {
        s32 message;
        Npc_MajinActionFunc proc;
    } TalkData;
    extern TalkData D_809B3A98_jp[];
    Npc_Majin* actor = (Npc_Majin*)thisx;
    TalkData* data = &D_809B3A98_jp[actor->talkIndex];
    mDemo_Set_msg_num(data->message);
    mDemo_Set_talk_turn(TRUE);
    actor->talkProc = data->proc;
    mPlib_Set_able_hand_all_item_in_demo(TRUE);
    mBGMPsComp_make_ps_quiet(0);
}

void func_809B3430_jp(Actor* thisx, Game_Play* game_play UNUSED) {
    extern void func_809B33C8_jp(Actor*);
    mDemo_Request(8, thisx, func_809B33C8_jp);
}

s32 aMJN_talk_init(Actor* thisx, Game_Play* play UNUSED) {
    Npc_Majin* actor = (Npc_Majin*)thisx;
    s32 result = FALSE;
    if (actor->animationIndex == 0x4F && actor->animationState == 1) {
        s16 animation = 0x4E;
        actor->animWait = animation;
        actor->animTalk = animation;
        actor->talkRequest = (ActorFunc)none_proc1;
        mDemo_Set_ListenAble();
        result = TRUE;
    }
    return result;
}

s32 aMJN_talk_end_chk(Actor* thisx, Game_Play* play) {
    Npc_Majin* actor = (Npc_Majin*)thisx;
    Game_Play* game_play = play;
    s32 result = FALSE;

    actor->talkProc(actor, game_play);

    if (!mDemo_Check(8, thisx)) {
        func_809B38A0_jp(actor, game_play, actor->nextThink);
        result = TRUE;
    }

    return result;
}

void func_809B3530_jp(Npc_Majin* actor) {
    actor->requestPriority = 1;
    actor->requestAction = 0x12;
    actor->requestType = 2;
}

void func_809B3550_jp(Npc_Majin* actor, Game_Play* game_play UNUSED) {
    actor->actionStep = 0;
}

void func_809B3560_jp(Npc_Majin* actor, Game_Play* game_play, s32 index) {
    extern void (*D_809B3AA0_jp[])(Npc_Majin* actor, Game_Play* game_play, s32);
    D_809B3AA0_jp[index](actor, game_play, index);
}

void aMJN_start_wait(Npc_Majin* actor, Game_Play* play) {
    if (!func_800B5FD0_jp(play)) {
        common_data.clip.unk_090->unk_00(0x5E, actor->actor.world.pos, 3, actor->actor.shape.rot.y,
                                       (Game*)play, 0xFFFF, 0, 0);
        func_809B38A0_jp(actor, play, 2);
    }
}

void aMJN_start_wait_st(Npc_Majin* actor, Game_Play* play) {
    Player* player = get_player_actor_withoutCheck(play);
    if (player != NULL && player->actor.world.pos.z > 970.0f) {
        common_data.clip.unk_090->unk_00(0x5E, actor->actor.world.pos, 3, actor->actor.shape.rot.y,
                                       (Game*)play, 0xFFFF, 0, 0);
        func_809B38A0_jp(actor, play, 2);
    }
}

void func_809B36E8_jp(Npc_Majin* actor, Game_Play* game_play UNUSED) {
    if (actor->animationState == 1) {
        Actor_delete(&actor->actor);
    }
}

void func_809B371C_jp(Npc_Majin* actor, Game_Play* game_play) {
    if (actor->actionIndex == 0x12) {
        actor->actionProc(actor, game_play);
    } else if (actor->actionStep == 0xFF) {
        func_809B3530_jp(actor);
    }
}

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/actors/ovl_Npc_Majin/ovl_Npc_Majin/func_809B3770_jp.s")

void aMJN_call_init(Npc_Majin* actor, Game_Play* play UNUSED) {
    s16 animation = 0x4F;
    actor->hideRequest = FALSE;
    actor->animWait = animation;
    actor->animTalk = animation;
}

void func_809B38A0_jp(Npc_Majin* actor, Game_Play* game_play, s32 index) {
    typedef struct {
        Npc_MajinActionFunc action;
        Npc_MajinActionFunc init;
        ActorFunc request;
        u8 talk; u8 next;
    } ThinkData;
    extern ThinkData D_809B3AD4_jp[];
    ThinkData* data = &D_809B3AD4_jp[index];
    actor->thinkIndex = index;
    actor->actionProc = data->action;
    actor->talkRequest = data->request;
    actor->talkIndex = data->talk;
    actor->nextThink = data->next;
    func_809B3388_jp(actor, index);
    data->init(actor, game_play);
}

void func_809B3918_jp(Npc_Majin* actor, Game_Play* game_play, s32 index) {
    extern void (*D_809B3B14_jp[])(Npc_Majin* actor, Game_Play* game_play, s32);
    D_809B3B14_jp[index](actor, game_play, index);
}

void func_809B3948_jp(Npc_Majin* actor, Game_Play* game_play) {
    actor->thinkProc = func_809B3918_jp;
    common_data.clip.unk_040->unk_110(&actor->actor, game_play, 8, 0);
}

void func_809B3988_jp(Npc_Majin* actor, Game_Play* game_play) {
    if (common_data.clip.unk_040->unk_110(&actor->actor, game_play, -1, 1) == 0) {
        common_data.clip.unk_040->unk_110(&actor->actor, game_play, -1, 2);
    }
}

void func_809B39F4_jp(Npc_Majin* actor, Game_Play* game_play, s32 index) {
    extern void (*D_809B3B1C_jp[])(Npc_Majin* actor, Game_Play* game_play, s32);
    D_809B3B1C_jp[index](actor, game_play, index);
}

void func_809B3A24_jp(Actor* thisx, Game_Play* game_play) {
    common_data.clip.unk_040->unk_E4(thisx, game_play);
}
