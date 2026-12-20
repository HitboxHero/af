#include "ac_ev_kabuPeddler.h"
#include "m_lib.h"
#include "m_actor_dlftbls.h"
#include "m_object.h"
#include "m_msg_main.h"
#include "6B3DC0.h"
#include "overlays/gamestates/ovl_play/m_play.h"

s32 func_809E4B30_jp(void);
void func_809E4BB0_jp(u32 price, s32 slot);
void func_809E5370_jp(Actor* actor);
void func_809E4C04_jp(void);
void func_809E530C_jp(Ev_KabuPeddler* peddler, Game_Play* play, s32 action);

extern u32 D_809E5560_jp[];
extern Ev_KabuPeddlerActionFunc D_809E55D4_jp[];
extern Ev_KabuPeddlerActionFunc D_809E55F4_jp[];

void aEKPD_actor_ct(Actor* thisx, Game_Play* game_play);
void aEKPD_actor_dt(Actor* thisx, Game_Play* game_play);
void aEKPD_actor_init(Actor* thisx, Game_Play* game_play);
void aEKPD_actor_save(Actor* thisx, Game_Play* game_play);

#if 0
ActorProfile Ev_KabuPeddler_Profile = {
    /* */ ACTOR_EV_KABU_PEDDLER,
    /* */ ACTOR_PART_NPC,
    /* */ 0,
    /* */ 0xD007,
    /* */ GAMEPLAY_KEEP,
    /* */ sizeof(Ev_KabuPeddler),
    /* */ aEKPD_actor_ct,
    /* */ aEKPD_actor_dt,
    /* */ aEKPD_actor_init,
    /* */ (void*)none_proc1,
    /* */ aEKPD_actor_save,
};
#endif

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/actors/ovl_Ev_KabuPeddler/ac_ev_kabuPeddler/aEKPD_actor_ct.s")

void aEKPD_actor_save(Actor* thisx, Game_Play* game_play) {
    common_data.clip.unk_040->unk_C8(thisx, game_play);
}

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/actors/ovl_Ev_KabuPeddler/ac_ev_kabuPeddler/aEKPD_actor_dt.s")

void aEKPD_actor_init(Actor* thisx, Game_Play* game_play) {
    common_data.clip.unk_040->unk_CC(thisx, game_play);
}

s32 func_809E4B30_jp(void) {
    PersonalID_c* pid = common_data.save.eventSaveInfo.peddlerSpokenIds;
    s32 i;

    for (i = 0; i < PLAYER_NUM; i++, pid++) {
        if (mPr_CheckCmpPersonalID(pid, &common_data.privateInfo->playerId) == TRUE) {
            return TRUE;
        }
    }
    return FALSE;
}

void func_809E4BB0_jp(u32 price, s32 slot) {
    char priceText[5];

    mFont_UnintToString(priceText, price, sizeof(priceText), TRUE, FALSE);
    mMsg_Set_free_str(mMsg_Get_base_window_p(), slot, (u8*)priceText, sizeof(priceText));
}

void func_809E4C04_jp(void) {
    u32 price = common_data.save.kabuDailyPrice[0];
    s32 i;

    for (i = 0; i < 4; i++) {
        func_809E4BB0_jp(D_809E5560_jp[i] * price, i);
    }
}

s32 func_809E4C74_jp(void) {
    return mPr_GetPossessionItemIdx(common_data.privateInfo, 0);
}

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/actors/ovl_Ev_KabuPeddler/ac_ev_kabuPeddler/func_809E4C9C_jp.s")

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/actors/ovl_Ev_KabuPeddler/ac_ev_kabuPeddler/func_809E4D6C_jp.s")

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/actors/ovl_Ev_KabuPeddler/ac_ev_kabuPeddler/func_809E4E54_jp.s")

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/actors/ovl_Ev_KabuPeddler/ac_ev_kabuPeddler/func_809E4E9C_jp.s")

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/actors/ovl_Ev_KabuPeddler/ac_ev_kabuPeddler/func_809E4EE4_jp.s")

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/actors/ovl_Ev_KabuPeddler/ac_ev_kabuPeddler/func_809E4FD8_jp.s")

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/actors/ovl_Ev_KabuPeddler/ac_ev_kabuPeddler/func_809E5128_jp.s")

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/actors/ovl_Ev_KabuPeddler/ac_ev_kabuPeddler/func_809E518C_jp.s")

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/actors/ovl_Ev_KabuPeddler/ac_ev_kabuPeddler/func_809E51E8_jp.s")

void func_809E5234_jp(Ev_KabuPeddler* peddler, Game_Play* play) {
    func_809E4C04_jp();
    mDemo_Set_OrderValue(4, 9, 0);
}

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/actors/ovl_Ev_KabuPeddler/ac_ev_kabuPeddler/func_809E526C_jp.s")

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/actors/ovl_Ev_KabuPeddler/ac_ev_kabuPeddler/func_809E52C4_jp.s")

void func_809E530C_jp(Ev_KabuPeddler* peddler, Game_Play* play, s32 action) {
    D_809E55D4_jp[action](peddler, play);
}

void func_809E533C_jp(Ev_KabuPeddler* peddler, Game_Play* play, s32 action) {
    peddler->talkAction = action;
    peddler->talkActionFunc = D_809E55F4_jp[action];
    func_809E530C_jp(peddler, play, action);
}

void func_809E5370_jp(Actor* actor) {
    s32 msg;
    if (func_809E4B30_jp() == TRUE) {
        msg = 0x718;
    } else {
        msg = 0x6FD;
    }
    mDemo_Set_msg_num(msg);
}

s32 func_809E53B0_jp(Actor* actor, Game_Play* play) {
    return mDemo_Request(7, actor, func_809E5370_jp);
}

s32 func_809E53E4_jp(Ev_KabuPeddler* peddler, Game_Play* play) {
    if (!func_809E4B30_jp()) {
        mPr_CopyPersonalID(&common_data.save.eventSaveInfo.peddlerSpokenIds[common_data.playerNumber],
                           &common_data.privateInfo->playerId);
    }
    peddler->setupTalk(peddler, play, 1);
    mDemo_Set_ListenAble();
    return TRUE;
}

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/actors/ovl_Ev_KabuPeddler/ac_ev_kabuPeddler/func_809E5460_jp.s")

s32 func_809E54BC_jp(Actor* actor, Game_Play* play) {
    return common_data.clip.unk_040->unk_D0(actor, play);
}

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/actors/ovl_Ev_KabuPeddler/ac_ev_kabuPeddler/func_809E54E8_jp.s")
