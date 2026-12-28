#include "ac_ev_kabuPeddler.h"
#include "m_lib.h"
#include "m_actor_dlftbls.h"
#include "m_object.h"
#include "m_msg_main.h"
#include "6B3DC0.h"
#include "m_event.h"
#include "m_choice_main.h"
#include "unknown_structs.h"
#include "overlays/actors/ovl_HandOverItem/ac_handOverItem.h"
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

extern struct_809AEFA4 D_809E5544_jp;
extern u32 D_809E5570_jp[];
extern u16 D_809E5580_jp[], D_809E5588_jp[];
void func_809E533C_jp(Ev_KabuPeddler*, Game_Play*, s32);
s32 func_809E4C9C_jp(s32 price);
s32 func_809E4D6C_jp(s32 debt);
void func_809E4E9C_jp(s32 slot, s32 choice);
void func_809E51E8_jp(Ev_KabuPeddler* peddler, Game_Play* play);
void func_809E526C_jp(Ev_KabuPeddler* peddler, Game_Play* play);
void func_809E54E8_jp(Actor* thisx, Game_Play* play);

extern void func_8009E9F8_jp(MessageWindow*);
extern void func_8009E9E8_jp(MessageWindow*);
extern s32 func_800B25F4_jp(Game_Play*, u16, s32, s32, s32);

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

void aEKPD_actor_ct(Actor* thisx, Game_Play* play) {
    Ev_KabuPeddler* peddler = (Ev_KabuPeddler*)thisx;
    if (common_data.clip.unk_040->unk_BC(thisx, play) == TRUE) {
        common_data.clip.unk_040->unk_C0(thisx, play, &D_809E5544_jp);
        peddler->setupTalk = func_809E533C_jp;
    }
}

void aEKPD_actor_save(Actor* thisx, Game_Play* game_play) {
    common_data.clip.unk_040->unk_C8(thisx, game_play);
}

void aEKPD_actor_dt(Actor* thisx, Game_Play* play) {
    common_data.clip.unk_040->unk_C4(thisx, play);
    func_800814B8_jp(0x1F, thisx);
}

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

s32 func_809E4C9C_jp(s32 price) {
    s32 money = common_data.privateInfo->inventory.wallet;
    s32 result = FALSE;
    s32 i;
    if (money < price) {
        for (i = 0; i < 4; i++) {
            money += mPr_GetPossessionItemSumWithCond(common_data.privateInfo, D_809E5580_jp[i], 0) * D_809E5570_jp[i];
            if (money >= price) {
                result = TRUE;
                break;
            }
        }
    } else {
        result = TRUE;
    }
    return result;
}

s32 func_809E4D6C_jp(s32 debt) {
    s32 i;
    for (i = 0; i < 4; i++) {
        s32 count = mPr_GetPossessionItemSumWithCond(common_data.privateInfo, D_809E5580_jp[i], 0);
        while (count != 0) {
            s32 idx = mPr_GetPossessionItemIdxWithCond(common_data.privateInfo, D_809E5580_jp[i], 0);
            mPr_SetPossessionItem(common_data.privateInfo, idx, 0, 0);
            debt += D_809E5570_jp[i];
            count--;
            if (debt >= 0) {
                return debt;
            }
        }
    }
    return 0;
}

void func_809E4E54_jp(s32 cost) {
    s32 money = common_data.privateInfo->inventory.wallet;
    money -= cost;
    if (money < 0) {
        money = func_809E4D6C_jp(money);
    }
    common_data.privateInfo->inventory.wallet = money;
}

void func_809E4E9C_jp(s32 slot, s32 choice) {
    mPr_SetPossessionItem(common_data.privateInfo, slot, D_809E5588_jp[choice], 0);
}

#define aEKPD_sell_check func_809E4EE4_jp
extern s32 D_809E5590_jp[4];

void aEKPD_sell_check(Ev_KabuPeddler* peddler, Game_Play* play) {
    if (mDemo_Get_OrderValue(4, 9) != 0 &&
        func_8009E908_jp(mMsg_Get_base_window_p()) == TRUE) {
        s32 idx;
        s32 choice = mChoice_Get_ChoseNum(mChoice_Get_base_window_p());

        switch (choice) {
            case 0:
            case 1:
            case 2:
                if (peddler->talkAction == 1) {
                    idx = 1;
                } else {
                    idx = 2;
                }
                break;

            case 3:
                idx = 3;
                break;

            default:
                idx = 0;
                break;
        }

        if (idx != 0) {
            peddler->setupTalk(peddler, play, D_809E5590_jp[idx]);
            mDemo_Set_OrderValue(4, 9, 0);
            peddler->selectedQuantity = choice;
        }
    }
}

extern s32 D_809E55A0_jp[4], D_809E55B0_jp[3], D_809E55BC_jp[3], D_809E55C8_jp[3];

/* GameCube role: aEKPD_sell_check_after. Keep native purchase message and action tables. */
void func_809E4FD8_jp(Ev_KabuPeddler* peddler, Game_Play* play) {
    if (func_8009E908_jp(mMsg_Get_base_window_p()) == TRUE) {
        s32 result;
        s32 slot = func_809E4C74_jp();
        if (slot != -1) {
            s32 cost = common_data.save.kabuDailyPrice[0] * D_809E55A0_jp[peddler->selectedQuantity];
            if (func_809E4C9C_jp(cost) == TRUE) {
                func_809E4E54_jp(cost);
                func_809E4E9C_jp(slot, peddler->selectedQuantity);
                result = 0;
            } else {
                result = 1;
            }
        } else {
            result = 2;
        }
        if (peddler->talkAction == 2) {
            func_8009DBA4_jp(mMsg_Get_base_window_p(), D_809E55B0_jp[result]);
        } else {
            func_8009DBA4_jp(mMsg_Get_base_window_p(), D_809E55BC_jp[result]);
        }
        peddler->setupTalk(peddler, play, D_809E55C8_jp[result]);
    }
}

void func_809E5128_jp(Ev_KabuPeddler* peddler, Game_Play* play) {
    if (common_data.clip.handoverClip->request_mode == 2) {
        mDemo_Set_OrderValue(4, 1, 3);
        peddler->setupTalk(peddler, play, 6);
    }
}

void func_809E518C_jp(Ev_KabuPeddler* peddler, Game_Play* play) {
    if (common_data.clip.handoverClip->master == NULL) {
        func_8009E9F8_jp(mMsg_Get_base_window_p());
        peddler->setupTalk(peddler, play, 7);
    }
}

void func_809E51E8_jp(Ev_KabuPeddler* peddler, Game_Play* play) {
    if (mDemo_Get_OrderValue(4, 1) == 2) {
        peddler->setupTalk(peddler, play, 3);
    }
}

void func_809E5234_jp(Ev_KabuPeddler* peddler, Game_Play* play) {
    func_809E4C04_jp();
    mDemo_Set_OrderValue(4, 9, 0);
}

void func_809E526C_jp(Ev_KabuPeddler* peddler, Game_Play* play) {
    mDemo_Set_OrderValue(5, 0, (u16)((u32)peddler->selectedQuantity + 0x2F00u));
    mDemo_Set_OrderValue(5, 1, 7);
    mDemo_Set_OrderValue(5, 2, FALSE);
}

void func_809E52C4_jp(Ev_KabuPeddler* peddler, Game_Play* play) {
    func_8009E9E8_jp(mMsg_Get_base_window_p());
    func_800B25F4_jp(play, 0x2101, 7, 0, 0);
}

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

/* GameCube aEKPD_talk_end_chk. */
s32 func_809E5460_jp(Actor* thisx, Game_Play* game_play) {
    Ev_KabuPeddler* peddler = (Ev_KabuPeddler*)thisx;
    Game_Play* play = game_play;
    s32 ret = FALSE;

    peddler->talkActionFunc(peddler, play);
    if (mDemo_Check(7, thisx) == FALSE) {
        mEv_set_status(0x1F, 0x40);
        ret = TRUE;
    }
    return ret;
}


s32 func_809E54BC_jp(Actor* actor, Game_Play* play) {
    return common_data.clip.unk_040->unk_D0(actor, play);
}

void func_809E54E8_jp(Actor* thisx, Game_Play* play) {
    common_data.clip.unk_040->unk_E4(thisx, play);
}
