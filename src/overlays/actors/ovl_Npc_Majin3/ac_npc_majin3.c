#include "ac_npc_majin3.h"
#include "m_lib.h"
#include "m_actor_dlftbls.h"
#include "m_object.h"
#include "m_common_data.h"
#include "m_demo.h"
#include "m_bgm.h"
#include "m_player_lib.h"
#include "overlays/gamestates/ovl_play/m_play.h"

void aMJN3_actor_ct(Actor* thisx, Game_Play* game_play);
void aMJN3_actor_dt(Actor* thisx, Game_Play* game_play);
void aMJN3_actor_init(Actor* thisx, Game_Play* game_play);
void aMJN3_actor_save(Actor* thisx, Game_Play* game_play);

#if 0
ActorProfile Npc_Majin3_Profile = {
    /* */ ACTOR_NPC_MAJIN3,
    /* */ ACTOR_PART_NPC,
    /* */ ACTOR_FLAG_10 | ACTOR_FLAG_20,
    /* */ 0xD068,
    /* */ GAMEPLAY_KEEP,
    /* */ sizeof(Npc_Majin3),
    /* */ aMJN3_actor_ct,
    /* */ aMJN3_actor_dt,
    /* */ aMJN3_actor_init,
    /* */ (void*)none_proc1,
    /* */ aMJN3_actor_save,
};
#endif

void aMJN3_actor_ct(Actor* thisx, Game_Play* game_play) {
    extern struct struct_809AEFA4 D_809B5704_jp;
    extern void func_809B5684_jp(Npc_Majin3* actor, Game_Play* game_play, s32);
    Npc_Majin3* actor = (Npc_Majin3*)thisx;
    if (common_data.clip.unk_040->unk_BC(thisx, game_play) == TRUE) {
        actor->scheduleProc = func_809B5684_jp;
        common_data.clip.unk_040->unk_C0(thisx, game_play, &D_809B5704_jp);
    }
}

void aMJN3_actor_save(Actor* thisx, Game_Play* game_play) {
    common_data.clip.unk_040->unk_C8(thisx, game_play);
}

void aMJN3_actor_dt(Actor* thisx, Game_Play* game_play) {
    extern void func_800B21D0_jp(s32);
    common_data.clip.unk_040->unk_C4(thisx, game_play);
    common_data.unk_10A68 = 0;
    common_data.clip.unk_090->effect_kill_proc(0x5E, 0xFFFF);
    *((u8*)game_play + 0x1D9E) = 0;
    func_800B21D0_jp(0);
}

void aMJN3_actor_init(Actor* thisx, Game_Play* game_play) {
    common_data.clip.unk_040->unk_CC(thisx, game_play);
}

void func_809B4B40_jp(Actor* thisx, Game_Play* game_play) {
    common_data.clip.unk_040->unk_D0(thisx, game_play);
    thisx->shape.drawShadow = 0;
}

void func_809B4B78_jp(Npc_Majin3* actor, s32 index) {
    extern s16 D_809B5720_jp[];
    ((void (*)(Actor*, s32, s32))common_data.clip.unk_040->unk_104)(&actor->actor, D_809B5720_jp[index], 0);
}

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/actors/ovl_Npc_Majin3/ac_npc_majin3/func_809B4BB8_jp.s")

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/actors/ovl_Npc_Majin3/ac_npc_majin3/func_809B4C18_jp.s")

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/actors/ovl_Npc_Majin3/ac_npc_majin3/func_809B4D08_jp.s")

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/actors/ovl_Npc_Majin3/ac_npc_majin3/func_809B4D68_jp.s")

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/actors/ovl_Npc_Majin3/ac_npc_majin3/func_809B4DB8_jp.s")

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/actors/ovl_Npc_Majin3/ac_npc_majin3/func_809B4E34_jp.s")

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/actors/ovl_Npc_Majin3/ac_npc_majin3/func_809B4E84_jp.s")

void func_809B4F0C_jp(Npc_Majin3* actor, s32 index) {
    extern Npc_Majin3ActionFunc D_809B575C_jp[];
    actor->talkProc = D_809B575C_jp[index];
}

void func_809B4F28_jp(Actor* thisx) {
    typedef struct {
        s32 message;
        Npc_Majin3ActionFunc proc;
    } TalkData;
    extern TalkData D_809B5770_jp[];
    Npc_Majin3* actor = (Npc_Majin3*)thisx;
    TalkData* data = &D_809B5770_jp[actor->talkIndex];
    mDemo_Set_msg_num(data->message);
    mDemo_Set_talk_turn(TRUE);
    actor->talkProc = data->proc;
    mPlib_Set_able_hand_all_item_in_demo(TRUE);
    mBGMPsComp_make_ps_quiet(0);
}

void func_809B4F90_jp(Actor* thisx, Game_Play* game_play UNUSED) {
    extern void func_809B4F28_jp(Actor*);
    mDemo_Request(8, thisx, func_809B4F28_jp);
}

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/actors/ovl_Npc_Majin3/ac_npc_majin3/func_809B4FC4_jp.s")

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/actors/ovl_Npc_Majin3/ac_npc_majin3/func_809B5084_jp.s")

void func_809B50F0_jp(Npc_Majin3* actor) {
    actor->requestPriority = 1;
    actor->requestAction = 0x12;
    actor->requestType = 2;
}

void func_809B5110_jp(Npc_Majin3* actor, Game_Play* game_play UNUSED) {
    actor->actionStep = 0;
}

void func_809B5120_jp(Npc_Majin3* actor, Game_Play* game_play, s32 index) {
    extern void (*D_809B5778_jp[])(Npc_Majin3* actor, Game_Play* game_play, s32);
    D_809B5778_jp[index](actor, game_play, index);
}

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/actors/ovl_Npc_Majin3/ac_npc_majin3/func_809B5150_jp.s")

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/actors/ovl_Npc_Majin3/ac_npc_majin3/func_809B51BC_jp.s")

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/actors/ovl_Npc_Majin3/ac_npc_majin3/func_809B5214_jp.s")

void func_809B5300_jp(Npc_Majin3* actor, Game_Play* game_play UNUSED) {
    if (actor->animationState == 1) {
        Actor_delete(&actor->actor);
    }
}

void func_809B5334_jp(Npc_Majin3* actor, Game_Play* game_play) {
    if (actor->actionIndex == 0x12) {
        actor->actionProc(actor, game_play);
    } else if (actor->actionStep == 0xFF) {
        func_809B50F0_jp(actor);
    }
}

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/actors/ovl_Npc_Majin3/ac_npc_majin3/func_809B5388_jp.s")

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/actors/ovl_Npc_Majin3/ac_npc_majin3/func_809B549C_jp.s")

void func_809B5530_jp(Npc_Majin3* actor, Game_Play* game_play, s32 index) {
    typedef struct {
        Npc_Majin3ActionFunc action;
        Npc_Majin3ActionFunc init;
        ActorFunc request;
        u8 talk; u8 next;
    } ThinkData;
    extern ThinkData D_809B57AC_jp[];
    ThinkData* data = &D_809B57AC_jp[index];
    actor->thinkIndex = index;
    actor->actionProc = data->action;
    actor->talkRequest = data->request;
    actor->talkIndex = data->talk;
    actor->nextThink = data->next;
    func_809B4B78_jp(actor, index);
    data->init(actor, game_play);
}

void func_809B55A8_jp(Npc_Majin3* actor, Game_Play* game_play, s32 index) {
    extern void (*D_809B57FC_jp[])(Npc_Majin3* actor, Game_Play* game_play, s32);
    D_809B57FC_jp[index](actor, game_play, index);
}

void func_809B55D8_jp(Npc_Majin3* actor, Game_Play* game_play) {
    actor->thinkProc = func_809B55A8_jp;
    common_data.clip.unk_040->unk_110(&actor->actor, game_play, 8, 0);
}

void func_809B5618_jp(Npc_Majin3* actor, Game_Play* game_play) {
    if (common_data.clip.unk_040->unk_110(&actor->actor, game_play, -1, 1) == 0) {
        common_data.clip.unk_040->unk_110(&actor->actor, game_play, -1, 2);
    }
}

void func_809B5684_jp(Npc_Majin3* actor, Game_Play* game_play, s32 index) {
    extern void (*D_809B5804_jp[])(Npc_Majin3* actor, Game_Play* game_play, s32);
    D_809B5804_jp[index](actor, game_play, index);
}

void func_809B56B4_jp(Actor* thisx, Game_Play* game_play) {
    common_data.clip.unk_040->unk_E4(thisx, game_play);
}
