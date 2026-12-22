#include "ac_npc_rcn_guide2.h"
#include "m_lib.h"
#include "m_actor_dlftbls.h"
#include "m_object.h"
#include "m_common_data.h"
#include "m_quest.h"
#include "m_npc.h"
#include "m_msg_main.h"
#include "m_demo.h"
#include "overlays/gamestates/ovl_play/m_play.h"

void aNRG2_actor_ct(Actor* thisx, Game_Play* game_play);
void aNRG2_actor_dt(Actor* thisx, Game_Play* game_play);
void aNRG2_actor_init(Actor* thisx, Game_Play* game_play);
void aNRG2_actor_save(Actor* thisx, Game_Play* game_play);

#if 0
ActorProfile Npc_Rcn_Guide2_Profile = {
    /* */ ACTOR_NPC_RCN_GUIDE2,
    /* */ ACTOR_PART_NPC,
    /* */ 0,
    /* */ 0xD019,
    /* */ GAMEPLAY_KEEP,
    /* */ sizeof(Npc_Rcn_Guide2),
    /* */ aNRG2_actor_ct,
    /* */ aNRG2_actor_dt,
    /* */ aNRG2_actor_init,
    /* */ (void*)none_proc1,
    /* */ aNRG2_actor_save,
};
#endif

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/actors/ovl_Npc_Rcn_Guide2/ac_npc_rcn_guide2/aNRG2_actor_ct.s")

void aNRG2_actor_save(Actor* thisx, Game_Play* game_play) {
    common_data.clip.unk_040->unk_C8(thisx, game_play);
}

void aNRG2_actor_dt(Actor* thisx, Game_Play* game_play) {
    common_data.clip.unk_040->unk_C4(thisx, game_play);
}

void aNRG2_actor_init(Actor* thisx, Game_Play* game_play) {
    common_data.clip.unk_040->unk_CC(thisx, game_play);
}

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/actors/ovl_Npc_Rcn_Guide2/ac_npc_rcn_guide2/func_809C8130_jp.s")

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/actors/ovl_Npc_Rcn_Guide2/ac_npc_rcn_guide2/func_809C8190_jp.s")

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/actors/ovl_Npc_Rcn_Guide2/ac_npc_rcn_guide2/func_809C81F0_jp.s")

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/actors/ovl_Npc_Rcn_Guide2/ac_npc_rcn_guide2/func_809C8248_jp.s")

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/actors/ovl_Npc_Rcn_Guide2/ac_npc_rcn_guide2/func_809C834C_jp.s")

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/actors/ovl_Npc_Rcn_Guide2/ac_npc_rcn_guide2/func_809C83B0_jp.s")

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/actors/ovl_Npc_Rcn_Guide2/ac_npc_rcn_guide2/func_809C83F4_jp.s")

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/actors/ovl_Npc_Rcn_Guide2/ac_npc_rcn_guide2/func_809C8564_jp.s")

void func_809C8600_jp(void) {
    extern void func_800BBE78_jp(QuestErrand*, u16);
    func_800BBE78_jp(mQst_GetFirstJobData(), 0x2410);
}

void func_809C862C_jp(void) {
    extern void func_800BBEE0_jp(QuestErrand*);
    func_800BBEE0_jp(mQst_GetFirstJobData());
}

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/actors/ovl_Npc_Rcn_Guide2/ac_npc_rcn_guide2/func_809C8654_jp.s")

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/actors/ovl_Npc_Rcn_Guide2/ac_npc_rcn_guide2/func_809C86E4_jp.s")

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/actors/ovl_Npc_Rcn_Guide2/ac_npc_rcn_guide2/func_809C8760_jp.s")

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/actors/ovl_Npc_Rcn_Guide2/ac_npc_rcn_guide2/func_809C87EC_jp.s")

void func_809C8864_jp(void) {
    extern void func_800BC394_jp(QuestErrand*);
    func_800BC394_jp(mQst_GetFirstJobData());
}

void func_809C888C_jp(void) {
    extern void func_800BBF3C_jp(QuestErrand*);
    func_800BBF3C_jp(mQst_GetFirstJobData());
}

void func_809C88B4_jp(void) {
    extern void func_800BC14C_jp(QuestErrand*);
    func_800BC14C_jp(mQst_GetFirstJobData());
}

void func_809C88DC_jp(Npc_Rcn_Guide2* guide, s32 job) {
    extern void (*D_809C9F68_jp[])(s32, Npc_Rcn_Guide2*);
    extern void func_809C83B0_jp(void);
    if (mQst_GetFirstJobData()->base.progress == 1) {
        D_809C9F68_jp[job](job, guide);
        func_809C83B0_jp();
    }
}

void func_809C8940_jp(s32 job) {
    extern s32 D_809C9F94_jp[];
    QuestErrand* errand = mQst_GetFirstJobData();

    errand->base.questKind = D_809C9F94_jp[job];
    errand->base.progress = 1;
}

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/actors/ovl_Npc_Rcn_Guide2/ac_npc_rcn_guide2/func_809C899C_jp.s")

void func_809C8AA8_jp(Npc_Rcn_Guide2* guide) {
    extern void func_809C9224_jp(Npc_Rcn_Guide2*, s32);
    func_8009DBA4_jp(mMsg_Get_base_window_p(), 0x837);
    func_809C9224_jp(guide, 2);
}

void func_809C8AE4_jp(Npc_Rcn_Guide2* guide) {
    extern s32 func_8009DBB0_jp(MessageWindow*);
    extern void func_809C899C_jp(Npc_Rcn_Guide2*);
    if (func_8009DBB0_jp(mMsg_Get_base_window_p()) == 0x837) {
        func_809C899C_jp(guide);
    }
}

void func_809C8B24_jp(Npc_Rcn_Guide2* guide) {
    extern void func_809C9224_jp(Npc_Rcn_Guide2*, s32);
    if (mQst_GetFirstJobData()->base.progress == 1) {
        guide->jobState = 5;
    } else {
        guide->jobState = 4;
    }
    func_809C9224_jp(guide, 4);
}

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/actors/ovl_Npc_Rcn_Guide2/ac_npc_rcn_guide2/func_809C8B78_jp.s")

void func_809C8C18_jp(Npc_Rcn_Guide2* guide) {
    extern void func_8009E9F8_jp(MessageWindow*);
    extern void func_809C9224_jp(Npc_Rcn_Guide2*, s32);
    if (guide->unk_7C5 == 10 && (*(s32**)((u8*)&common_data + 0x10094))[4] == 0) {
        func_8009E9F8_jp(mMsg_Get_base_window_p());
        func_809C9224_jp(guide, 4);
    }
}

void func_809C8C78_jp(Npc_Rcn_Guide2* guide) {
    extern void func_809C83F4_jp(void);
    extern void func_809C9224_jp(Npc_Rcn_Guide2*, s32);
    QuestErrand* errand = mQst_GetFirstJobData();
    s32 action;

    func_809C88DC_jp(guide, errand->base.questKind - 3);
    func_809C83F4_jp();
    if (errand->base.questKind == 12 || errand->base.questKind == 13) {
        action = 4;
    } else {
        action = 5;
    }
    func_809C9224_jp(guide, action);
    guide->jobState = 4;
}

void func_809C8CF4_jp(Npc_Rcn_Guide2* guide) {
    extern s32 D_809CA02C_jp[];
    extern void func_809C9224_jp(Npc_Rcn_Guide2*, s32);
    QuestErrand* errand = mQst_GetFirstJobData();
    s32 job;

    if (errand->base.questKind == 4 && !mNpc_CheckFriendAllAnimal(&common_data.privateInfo->playerId)) {
        job = 9;
    } else {
        job = D_809CA02C_jp[errand->base.questKind];
    }
    func_809C8940_jp(job);
    func_809C9224_jp(guide, 0);
}

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/actors/ovl_Npc_Rcn_Guide2/ac_npc_rcn_guide2/func_809C8D78_jp.s")

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/actors/ovl_Npc_Rcn_Guide2/ac_npc_rcn_guide2/func_809C8E0C_jp.s")

void func_809C8EE0_jp(Npc_Rcn_Guide2* guide) {
    extern void func_809C9224_jp(Npc_Rcn_Guide2*, s32);
    if ((*(u8**)((u8*)&common_data + 0x10094))[0xC] == 2) {
        mDemo_Set_OrderValue(4, 1, 3);
        func_809C9224_jp(guide, 12);
    }
}

void func_809C8F30_jp(Npc_Rcn_Guide2* guide) {
    extern void func_8009E9F8_jp(MessageWindow*);
    if ((*(s32**)((u8*)&common_data + 0x10094))[4] == 0) {
        func_8009E9F8_jp(mMsg_Get_base_window_p());
        func_809C8C78_jp(guide);
    }
}

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/actors/ovl_Npc_Rcn_Guide2/ac_npc_rcn_guide2/func_809C8F78_jp.s")

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/actors/ovl_Npc_Rcn_Guide2/ac_npc_rcn_guide2/func_809C8FEC_jp.s")

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/actors/ovl_Npc_Rcn_Guide2/ac_npc_rcn_guide2/func_809C9090_jp.s")

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/actors/ovl_Npc_Rcn_Guide2/ac_npc_rcn_guide2/func_809C9114_jp.s")

void func_809C91FC_jp(Npc_Rcn_Guide2* guide) {
    extern void func_809C9224_jp(Npc_Rcn_Guide2*, s32);
    guide->jobState = 6;
    func_809C9224_jp(guide, 4);
}

void func_809C9224_jp(Npc_Rcn_Guide2* guide, s32 action) {
    extern Npc_Rcn_Guide2ActionFunc D_809CA064_jp[];
    guide->action = D_809CA064_jp[action];
}

void func_809C9240_jp(Npc_Rcn_Guide2* guide) {
    s32 msg = 0x81C;
    if (*(s32*)((u8*)&common_data + 0x10AA4) == 3) {
        msg = 0x833;
    }
    mDemo_Set_msg_num(msg);
    mDemo_Set_talk_turn(1);
    guide->action = (Npc_Rcn_Guide2ActionFunc)none_proc1;
}

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/actors/ovl_Npc_Rcn_Guide2/ac_npc_rcn_guide2/func_809C9298_jp.s")

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/actors/ovl_Npc_Rcn_Guide2/ac_npc_rcn_guide2/func_809C9374_jp.s")

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/actors/ovl_Npc_Rcn_Guide2/ac_npc_rcn_guide2/func_809C93D8_jp.s")

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/actors/ovl_Npc_Rcn_Guide2/ac_npc_rcn_guide2/func_809C9430_jp.s")

void func_809C94EC_jp(Npc_Rcn_Guide2* guide, Game_Play* game_play UNUSED) {
    extern void func_809C9430_jp(Actor*);
    mDemo_Request(8, &guide->actor, func_809C9430_jp);
    guide->demoState = 0;
}

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/actors/ovl_Npc_Rcn_Guide2/ac_npc_rcn_guide2/func_809C9524_jp.s")

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/actors/ovl_Npc_Rcn_Guide2/ac_npc_rcn_guide2/func_809C95B8_jp.s")

s32 func_809C9654_jp(Npc_Rcn_Guide2* guide, Game_Play* game_play UNUSED) {
    guide->listenProc = none_proc1;
    mDemo_Set_ListenAble();
    return TRUE;
}

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/actors/ovl_Npc_Rcn_Guide2/ac_npc_rcn_guide2/func_809C9684_jp.s")

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/actors/ovl_Npc_Rcn_Guide2/ac_npc_rcn_guide2/func_809C96FC_jp.s")

s32 func_809C9768_jp(Npc_Rcn_Guide2* guide) {
    s32 result = 0x15;
    if (guide->unk_95C == 1) {
        result = 0x2B;
    }
    return result;
}

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/actors/ovl_Npc_Rcn_Guide2/ac_npc_rcn_guide2/func_809C978C_jp.s")

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/actors/ovl_Npc_Rcn_Guide2/ac_npc_rcn_guide2/func_809C97EC_jp.s")

s32 func_809C9870_jp(Npc_Rcn_Guide2* guide UNUSED) {
    extern s32 func_800BBD90_jp(QuestErrand*);
    QuestErrand* errand = mQst_GetFirstJobData();
    s32 result = 0x1B;

    if (func_800BBD90_jp(errand) == 1) {
        result = 0x1C;
    }
    return result;
}

s32 func_809C98B8_jp(Npc_Rcn_Guide2* guide) {
    extern s32 func_800BBD90_jp(QuestErrand*);
    QuestErrand* errand = mQst_GetFirstJobData();
    s32 result = 0x1D;

    if (func_800BBD90_jp(errand) == TRUE) {
        result = 0x1E;
    } else if (guide->unk_95C == TRUE) {
        result = 0x2B;
    }
    return result;
}

s32 func_809C9918_jp(Npc_Rcn_Guide2* guide) {
    s32 result = 0x1F;
    if (guide->unk_95C == 1) {
        result = 0x2B;
    }
    return result;
}

s32 func_809C993C_jp(Npc_Rcn_Guide2* guide UNUSED) {
    return 0x20;
}

s32 func_809C994C_jp(Npc_Rcn_Guide2* guide UNUSED) {
    return 0x21;
}

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/actors/ovl_Npc_Rcn_Guide2/ac_npc_rcn_guide2/func_809C995C_jp.s")

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/actors/ovl_Npc_Rcn_Guide2/ac_npc_rcn_guide2/func_809C99AC_jp.s")

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/actors/ovl_Npc_Rcn_Guide2/ac_npc_rcn_guide2/func_809C9A20_jp.s")

void func_809C9A9C_jp(Npc_Rcn_Guide2* guide, Game_Play* game_play) {
    extern void func_809C9D00_jp(Npc_Rcn_Guide2*, Game_Play*, s32);
    if (game_play->unk_1EE3 == 0) {
        if (++guide->waitTimer >= 31) {
            func_809C9D00_jp(guide, game_play, 3);
        }
    }
}

void func_809C9ADC_jp(Npc_Rcn_Guide2* guide) {
    if (guide->unk_7C6 == 0xFF) {
        guide->talkProc(guide);
    }
}

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/actors/ovl_Npc_Rcn_Guide2/ac_npc_rcn_guide2/func_809C9B10_jp.s")

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/actors/ovl_Npc_Rcn_Guide2/ac_npc_rcn_guide2/func_809C9C38_jp.s")

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/actors/ovl_Npc_Rcn_Guide2/ac_npc_rcn_guide2/func_809C9C74_jp.s")

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/actors/ovl_Npc_Rcn_Guide2/ac_npc_rcn_guide2/func_809C9C94_jp.s")

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/actors/ovl_Npc_Rcn_Guide2/ac_npc_rcn_guide2/func_809C9CB4_jp.s")

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/actors/ovl_Npc_Rcn_Guide2/ac_npc_rcn_guide2/func_809C9D00_jp.s")

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/actors/ovl_Npc_Rcn_Guide2/ac_npc_rcn_guide2/func_809C9DA8_jp.s")

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/actors/ovl_Npc_Rcn_Guide2/ac_npc_rcn_guide2/func_809C9DD8_jp.s")

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/actors/ovl_Npc_Rcn_Guide2/ac_npc_rcn_guide2/func_809C9E18_jp.s")

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/actors/ovl_Npc_Rcn_Guide2/ac_npc_rcn_guide2/func_809C9E84_jp.s")

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/actors/ovl_Npc_Rcn_Guide2/ac_npc_rcn_guide2/func_809C9EB4_jp.s")
