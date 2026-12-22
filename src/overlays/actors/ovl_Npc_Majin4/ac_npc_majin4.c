#include "ac_npc_majin4.h"
#include "m_lib.h"
#include "m_actor_dlftbls.h"
#include "m_object.h"
#include "m_common_data.h"
#include "m_demo.h"
#include "m_bgm.h"
#include "m_player_lib.h"
#include "overlays/gamestates/ovl_play/m_play.h"

void aMJN4_actor_ct(Actor* thisx, Game_Play* game_play);
void aMJN4_actor_dt(Actor* thisx, Game_Play* game_play);
void aMJN4_actor_init(Actor* thisx, Game_Play* game_play);
void aMJN4_actor_save(Actor* thisx, Game_Play* game_play);

#if 0
ActorProfile Npc_Majin4_Profile = {
    /* */ ACTOR_NPC_MAJIN4,
    /* */ ACTOR_PART_NPC,
    /* */ ACTOR_FLAG_10 | ACTOR_FLAG_20,
    /* */ 0xD069,
    /* */ GAMEPLAY_KEEP,
    /* */ sizeof(Npc_Majin4),
    /* */ aMJN4_actor_ct,
    /* */ aMJN4_actor_dt,
    /* */ aMJN4_actor_init,
    /* */ (void*)none_proc1,
    /* */ aMJN4_actor_save,
};
#endif

void aMJN4_actor_ct(Actor* thisx, Game_Play* game_play) {
    extern struct struct_809AEFA4 D_809B6704_jp;
    extern void func_809B6364_jp(Npc_Majin4* actor, Game_Play* game_play, s32);
    Npc_Majin4* actor = (Npc_Majin4*)thisx;
    if (common_data.clip.unk_040->unk_BC(thisx, game_play) == TRUE) {
        actor->scheduleProc = func_809B6364_jp;
        common_data.clip.unk_040->unk_C0(thisx, game_play, &D_809B6704_jp);
    }
}

void aMJN4_actor_save(Actor* thisx, Game_Play* game_play) {
    common_data.clip.unk_040->unk_C8(thisx, game_play);
}

void aMJN4_actor_dt(Actor* thisx, Game_Play* game_play) {
    extern void func_800B21D0_jp(s32);
    common_data.clip.unk_040->unk_C4(thisx, game_play);
    common_data.unk_10A68 = 0;
    common_data.clip.unk_090->effect_kill_proc(0x5E, 0xFFFF);
    *((u8*)game_play + 0x1D9E) = 0;
    func_800B21D0_jp(0);
}

void aMJN4_actor_init(Actor* thisx, Game_Play* game_play) {
    common_data.clip.unk_040->unk_CC(thisx, game_play);
}

void func_809B5AD0_jp(Actor* thisx, Game_Play* game_play) {
    common_data.clip.unk_040->unk_D0(thisx, game_play);
    thisx->shape.drawShadow = 0;
}

void func_809B5B08_jp(Npc_Majin4* actor, s32 index) {
    extern s16 D_809B6720_jp[];
    ((void (*)(Actor*, s32, s32))common_data.clip.unk_040->unk_104)(&actor->actor, D_809B6720_jp[index], 0);
}

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/actors/ovl_Npc_Majin4/ac_npc_majin4/func_809B5B48_jp.s")

void func_809B5BC0_jp(Actor* thisx, Game_Play* game_play UNUSED) {
    extern void func_809B5B48_jp(Actor*);
    mDemo_Request(8, thisx, func_809B5B48_jp);
}

s32 func_809B5BF4_jp(Npc_Majin4* actor, Game_Play* game_play UNUSED) {
    actor->talkRequest = (ActorFunc)none_proc1;
    mDemo_Set_ListenAble();
    return TRUE;
}

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/actors/ovl_Npc_Majin4/ac_npc_majin4/func_809B5C24_jp.s")

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/actors/ovl_Npc_Majin4/ac_npc_majin4/func_809B5C80_jp.s")

void func_809B5D00_jp(Npc_Majin4* actor) {
    actor->requestPriority = 1;
    actor->requestAction = 0x12;
    actor->requestType = 2;
}

void func_809B5D20_jp(Npc_Majin4* actor, Game_Play* game_play UNUSED) {
    actor->actionStep = 0;
}

void func_809B5D30_jp(Npc_Majin4* actor, Game_Play* game_play, s32 index) {
    extern void (*D_809B6740_jp[])(Npc_Majin4* actor, Game_Play* game_play, s32);
    D_809B6740_jp[index](actor, game_play, index);
}

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/actors/ovl_Npc_Majin4/ac_npc_majin4/func_809B5D60_jp.s")

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/actors/ovl_Npc_Majin4/ac_npc_majin4/func_809B5E00_jp.s")

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/actors/ovl_Npc_Majin4/ac_npc_majin4/func_809B5EB8_jp.s")

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/actors/ovl_Npc_Majin4/ac_npc_majin4/func_809B5F60_jp.s")

void func_809B5FA4_jp(Npc_Majin4* actor, Game_Play* game_play UNUSED) {
    if (actor->animationState == 1) {
        Actor_delete(&actor->actor);
    }
}

void func_809B5FD8_jp(Npc_Majin4* actor, Game_Play* game_play) {
    if (actor->actionIndex == 0x12) {
        actor->actionProc(actor, game_play);
    } else if (actor->actionStep == 0xFF) {
        func_809B5D00_jp(actor);
    }
}

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/actors/ovl_Npc_Majin4/ac_npc_majin4/func_809B602C_jp.s")

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/actors/ovl_Npc_Majin4/ac_npc_majin4/func_809B6140_jp.s")

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/actors/ovl_Npc_Majin4/ac_npc_majin4/func_809B615C_jp.s")

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/actors/ovl_Npc_Majin4/ac_npc_majin4/func_809B61CC_jp.s")

void func_809B6210_jp(Npc_Majin4* actor, Game_Play* game_play, s32 index) {
    typedef struct {
        Npc_Majin4ActionFunc action;
        Npc_Majin4ActionFunc init;
        ActorFunc request;
        u8 talk; u8 next;
    } ThinkData;
    extern ThinkData D_809B6774_jp[];
    ThinkData* data = &D_809B6774_jp[index];
    actor->thinkIndex = index;
    actor->actionProc = data->action;
    actor->talkRequest = data->request;
    actor->talkIndex = data->talk;
    actor->nextThink = data->next;
    func_809B5B08_jp(actor, index);
    data->init(actor, game_play);
}

void func_809B6288_jp(Npc_Majin4* actor, Game_Play* game_play, s32 index) {
    extern void (*D_809B67E4_jp[])(Npc_Majin4* actor, Game_Play* game_play, s32);
    D_809B67E4_jp[index](actor, game_play, index);
}

void func_809B62B8_jp(Npc_Majin4* actor, Game_Play* game_play) {
    actor->thinkProc = func_809B6288_jp;
    common_data.clip.unk_040->unk_110(&actor->actor, game_play, 8, 0);
}

void func_809B62F8_jp(Npc_Majin4* actor, Game_Play* game_play) {
    if (common_data.clip.unk_040->unk_110(&actor->actor, game_play, -1, 1) == 0) {
        common_data.clip.unk_040->unk_110(&actor->actor, game_play, -1, 2);
    }
}

void func_809B6364_jp(Npc_Majin4* actor, Game_Play* game_play, s32 index) {
    extern void (*D_809B67EC_jp[])(Npc_Majin4* actor, Game_Play* game_play, s32);
    D_809B67EC_jp[index](actor, game_play, index);
}

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/actors/ovl_Npc_Majin4/ac_npc_majin4/func_809B6394_jp.s")

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/actors/ovl_Npc_Majin4/ac_npc_majin4/func_809B6690_jp.s")
