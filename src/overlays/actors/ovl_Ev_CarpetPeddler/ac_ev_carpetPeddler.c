#define aECPD_check_possession func_809D9DA8_jp
#define aECPD_menu_close_wait func_809DA404_jp
#include "ac_ev_carpetPeddler.h"
#include "m_lib.h"
#include "m_actor_dlftbls.h"
#include "m_object.h"
#include "overlays/gamestates/ovl_play/m_play.h"

void aECPD_actor_ct(Actor* thisx, Game_Play* game_play);
void aECPD_actor_dt(Actor* thisx, Game_Play* game_play);
void aECPD_actor_init(Actor* thisx, Game_Play* game_play);
void aECPD_actor_save(Actor* thisx, Game_Play* game_play);

#include "m_demo.h"
#include "m_event.h"
#include "m_msg_main.h"
#include "m_choice_main.h"
#include "m_submenu.h"
#include "unknown_structs.h"

extern struct_809AEFA4 D_809DAC94_jp;
extern s32 D_809DACC8_jp[], D_809DACD8_jp[], D_809DACE8_jp[], D_809DACF0_jp[], D_809DACF8_jp[];
extern Ev_CarpetPeddlerActionFunc D_809DAD00_jp[], D_809DAD3C_jp[];
extern void func_8007D42C_jp(void);
extern void func_800814B8_jp(s32, Actor*);
extern s32 func_8009D274_jp(MessageWindow*);
extern void func_8009D620_jp(MessageWindow*), func_8009E9C0_jp(MessageWindow*), func_8009E9E8_jp(MessageWindow*), func_8009E9F8_jp(MessageWindow*), func_8009D4F0_jp(MessageWindow*);
typedef struct CarpetHandover { u8 pad[0xC]; u8 request_mode; u8 pad2; u16 item; Actor* master_actor; Actor* other_actor; u8 present_flag; } CarpetHandover;
#define HANDOVER (*(CarpetHandover**)&common_data.clip.unk_084[4])
void aECPD_actor_ct(Actor* thisx, Game_Play* game_play);
void aECPD_actor_dt(Actor* thisx, Game_Play* game_play);
s32 aECPD_check_possession(void);
s32 func_809D9F10_jp(s32);
s32 func_809D9FD8_jp(s32);
void func_809DA0C0_jp(s32 price);
void func_809DA108_jp(Ev_CarpetPeddler* peddler, Game_Play* game_play);
void func_809DA158_jp(Ev_CarpetPeddler* peddler, Game_Play* game_play);
void func_809DA1BC_jp(Ev_CarpetPeddler* peddler, Game_Play* game_play);
void func_809DA24C_jp(Ev_CarpetPeddler* peddler, Game_Play* game_play);
void func_809DA340_jp(Ev_CarpetPeddler* peddler, Game_Play* game_play);
void func_809DA3B4_jp(Ev_CarpetPeddler* peddler, Game_Play* game_play);
void aECPD_menu_close_wait(Ev_CarpetPeddler* peddler, Game_Play* game_play);
void func_809DA59C_jp(Ev_CarpetPeddler* peddler, Game_Play* game_play);
void func_809DA5DC_jp(Ev_CarpetPeddler* peddler, Game_Play* game_play);
void func_809DA704_jp(Ev_CarpetPeddler* peddler, Game_Play* game_play);
void func_809DA65C_jp(Ev_CarpetPeddler* peddler, Game_Play* game_play);
void func_809DA698_jp(Ev_CarpetPeddler* peddler, Game_Play* game_play);
void func_809DA79C_jp(Ev_CarpetPeddler* peddler, Game_Play* game_play);
void func_809DA800_jp(Ev_CarpetPeddler* peddler, Game_Play* game_play);
void func_809DA928_jp(Ev_CarpetPeddler* peddler, Game_Play* game_play);
void func_809DA958_jp(Ev_CarpetPeddler* peddler, Game_Play* game_play);
void func_809DAA70_jp(Ev_CarpetPeddler* peddler, Game_Play* game_play);
void func_809DA988_jp(Ev_CarpetPeddler* peddler, Game_Play* game_play);
void func_809DAAA0_jp(Ev_CarpetPeddler* peddler, Game_Play* game_play);
void func_809DAAD0_jp(Ev_CarpetPeddler* peddler, Game_Play* game_play, s32 action);
void func_809DAB00_jp(Ev_CarpetPeddler* peddler, Game_Play* game_play, s32 action);
void func_809DAB30_jp(Actor* thisx);
void func_809DAB54_jp(Actor* thisx, Game_Play* game_play);
s32 func_809DAB88_jp(Ev_CarpetPeddler* peddler, Game_Play* game_play);
s32 func_809DABBC_jp(Ev_CarpetPeddler* peddler, Game_Play* game_play);
void func_809DAC18_jp(Actor* thisx, Game_Play* game_play);
void func_809DAC44_jp(Actor* thisx, Game_Play* game_play);



#if 0
ActorProfile Ev_CarpetPeddler_Profile = {
    /* */ ACTOR_EV_CARPET_PEDDLER,
    /* */ ACTOR_PART_NPC,
    /* */ 0,
    /* */ 0xD006,
    /* */ GAMEPLAY_KEEP,
    /* */ sizeof(Ev_CarpetPeddler),
    /* */ aECPD_actor_ct,
    /* */ aECPD_actor_dt,
    /* */ aECPD_actor_init,
    /* */ (void*)none_proc1,
    /* */ aECPD_actor_save,
};
#endif

void aECPD_actor_ct(Actor* thisx, Game_Play* game_play) {
    if (common_data.clip.unk_040->unk_BC(thisx, game_play) == 1) {
        common_data.clip.unk_040->unk_C0(thisx, game_play, &D_809DAC94_jp);
        ((Ev_CarpetPeddler*)thisx)->setup_action = func_809DAB00_jp;
    }
}

void aECPD_actor_save(Actor* thisx, Game_Play* game_play) {
    common_data.clip.unk_040->unk_C8(thisx, game_play);
}

void aECPD_actor_dt(Actor* thisx, Game_Play* game_play) {
    common_data.clip.unk_040->unk_C4(thisx, game_play);
    func_8007D42C_jp();
    func_800814B8_jp(0x42, thisx);
}

void aECPD_actor_init(Actor* thisx, Game_Play* game_play) {
    common_data.clip.unk_040->unk_CC(thisx, game_play);
}

// aECPD_check_possession
s32 aECPD_check_possession(void) {
    u16* pocket = common_data.privateInfo->inventory.pockets;
    s32 i;
    for (i = 0; i < 15; i++) {
        if (((*pocket & 0xF000) >> 12) == 2 && ((*pocket & 0xF00) >> 8) == 6) {
            return TRUE;
        }
        pocket++;
    }
    return FALSE;
}

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/actors/ovl_Ev_CarpetPeddler/ac_ev_carpetPeddler/func_809D9F10_jp.s")

s32 func_809D9FD8_jp(s32 debt) {
    extern u16 D_809DACC0_jp[4];
    extern u32 D_809DACB0_jp[4];
    s32 i;
    for (i = 0; i < 4; i++) {
        s32 count = mPr_GetPossessionItemSumWithCond(common_data.privateInfo, D_809DACC0_jp[i], 0);
        while (count != 0) {
            s32 idx = mPr_GetPossessionItemIdxWithCond(common_data.privateInfo, D_809DACC0_jp[i], 0);
            mPr_SetPossessionItem(common_data.privateInfo, idx, 0, 0);
            debt += D_809DACB0_jp[i];
            count--;
            if (debt >= 0) {
                return debt;
            }
        }
    }
    return 0;
}

void func_809DA0C0_jp(s32 cost) {
    s32 money = common_data.privateInfo->inventory.wallet;
    money -= cost;
    if (money < 0) {
        money = func_809D9FD8_jp(money);
    }
    common_data.privateInfo->inventory.wallet = money;
}

void func_809DA108_jp(Ev_CarpetPeddler* peddler, Game_Play* game_play) {
    if (mMsg_Check_not_series_main_wait(mMsg_Get_base_window_p()) == 1) {
        peddler->setup_action(peddler, game_play, peddler->next_action);
    }
}

void func_809DA158_jp(Ev_CarpetPeddler* peddler, Game_Play* game_play) {
    if (HANDOVER->request_mode == 2) {
        mDemo_Set_OrderValue(4, 1, 3);
        peddler->setup_action(peddler, game_play, peddler->next_action);
    }
}

void func_809DA1BC_jp(Ev_CarpetPeddler* peddler, Game_Play* game_play) {
    if (func_8009E908_jp(mMsg_Get_base_window_p()) == 1) {
        s32 action = -1;
        switch (mChoice_Get_ChoseNum(mChoice_Get_base_window_p())) {
        case 0: action = 4; break;
        case 1: action = 0; break;
        }
        if (action != -1) peddler->setup_action(peddler, game_play, action);
    }
}

void func_809DA24C_jp(Ev_CarpetPeddler* peddler, Game_Play* game_play) {
    MessageWindow* window = mMsg_Get_base_window_p();
    if (func_8009E908_jp(window) == 1) {
        s32 next = -1;
        switch (mChoice_Get_ChoseNum(mChoice_Get_base_window_p())) {
        case 0:
            if (!aECPD_check_possession()) next = 1;
            else if (!func_809D9F10_jp(peddler->price)) next = 2;
            else next = 3;
            break;
        case 1: next = 0; break;
        }
        if (next != -1) {
            func_8009DBA4_jp(window, D_809DACC8_jp[next]);
            func_8009E9C0_jp(window);
            peddler->setup_action(peddler, game_play, D_809DACD8_jp[next]);
        }
    }
}

void func_809DA340_jp(Ev_CarpetPeddler* peddler, Game_Play* game_play) {
    if (mDemo_Get_OrderValue(4, 9)) {
        if (func_8009E908_jp(mMsg_Get_base_window_p()) == 1) {
            mDemo_Set_OrderValue(4, 9, 0);
            peddler->setup_action(peddler, game_play, 6);
        }
    }
}

void func_809DA3B4_jp(Ev_CarpetPeddler* peddler, Game_Play* game_play) {
    if (func_8009D274_jp(mMsg_Get_base_window_p()) == 1) peddler->setup_action(peddler, game_play, 7);
}

// aECPD_menu_close_wait
void aECPD_menu_close_wait(Ev_CarpetPeddler* peddler, Game_Play* play) {
    MessageWindow* window = mMsg_Get_base_window_p();
    if (play->submenu.unk_DC == FALSE) {
        u16 item = play->submenu.unk_E0;
        if (item == 0) {
            peddler->next_action = 0;
            func_8009DBA4_jp(window, 0x490);
            peddler->setup_action(peddler, play, 1);
            func_8009E9F8_jp(window);
        } else {
            peddler->next_action = 8;
            peddler->setup_action(peddler, play, 2);
        }
    }
}

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/actors/ovl_Ev_CarpetPeddler/ac_ev_carpetPeddler/func_809DA4A4_jp.s")

void func_809DA59C_jp(Ev_CarpetPeddler* peddler, Game_Play* game_play) {
    if (HANDOVER->master_actor == NULL) {
        peddler->next_action = 10;
        peddler->setup_action(peddler, game_play, 1);
    }
}

void func_809DA5DC_jp(Ev_CarpetPeddler* peddler, Game_Play* game_play) {
    if (mDemo_Get_OrderValue(4, 1) == 2) {
        mDemo_Set_OrderValue(5, 0, peddler->carpet);
        mDemo_Set_OrderValue(5, 1, 7);
        mDemo_Set_OrderValue(5, 2, 1);
        peddler->setup_action(peddler, game_play, 11);
    }
}

void func_809DA65C_jp(Ev_CarpetPeddler* peddler, Game_Play* game_play) {
    if (HANDOVER->master_actor == &peddler->actor) peddler->setup_action(peddler, game_play, 12);
}

void func_809DA698_jp(Ev_CarpetPeddler* peddler, Game_Play* game_play) {
    if (peddler->act_index == 13) {
        if (HANDOVER->master_actor == NULL) {
            func_8009E9F8_jp(mMsg_Get_base_window_p());
            peddler->setup_action(peddler, game_play, 0);
        }
    }
}

void func_809DA704_jp(Ev_CarpetPeddler* peddler, Game_Play* game_play) {
    if (mDemo_Get_OrderValue(4, 1) == 2) {
        mDemo_Set_OrderValue(5, 0, peddler->trade_in_item);
        mDemo_Set_OrderValue(5, 1, 7);
        mDemo_Set_OrderValue(5, 2, 0);
        mPr_SetFreePossessionItem(common_data.privateInfo, peddler->trade_in_item, 0);
        peddler->setup_action(peddler, game_play, 14);
    }
}

void func_809DA79C_jp(Ev_CarpetPeddler* peddler, Game_Play* game_play) {
    if (HANDOVER->master_actor == NULL) {
        if (func_8009E908_jp(mMsg_Get_base_window_p()) == 1) peddler->setup_action(peddler, game_play, 5);
    }
}

void func_809DA800_jp(Ev_CarpetPeddler* peddler, Game_Play* game_play) {
    func_8009D620_jp(mMsg_Get_base_window_p());
}

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/actors/ovl_Ev_CarpetPeddler/ac_ev_carpetPeddler/func_809DA830_jp.s")

void func_809DA928_jp(Ev_CarpetPeddler* peddler, Game_Play* game_play) {
    func_8009E9C0_jp(mMsg_Get_base_window_p());
}

void func_809DA958_jp(Ev_CarpetPeddler* peddler, Game_Play* game_play) {
    func_8009D4F0_jp(mMsg_Get_base_window_p());
}

void func_809DA988_jp(Ev_CarpetPeddler* peddler, Game_Play* game_play) {
    mSM_open_submenu(&game_play->submenu, 1, 8, 0);
    func_8009E9E8_jp(mMsg_Get_base_window_p());
}

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/actors/ovl_Ev_CarpetPeddler/ac_ev_carpetPeddler/func_809DA9D0_jp.s")

void func_809DAA70_jp(Ev_CarpetPeddler* peddler, Game_Play* game_play) {
    func_8009E9E8_jp(mMsg_Get_base_window_p());
}

void func_809DAAA0_jp(Ev_CarpetPeddler* peddler, Game_Play* game_play) {
    Actor* master = HANDOVER->master_actor;
    HANDOVER->master_actor = HANDOVER->other_actor;
    HANDOVER->other_actor = master;
}

void func_809DAAD0_jp(Ev_CarpetPeddler* peddler, Game_Play* game_play, s32 action) {
    D_809DAD00_jp[action](peddler, game_play);
}

void func_809DAB00_jp(Ev_CarpetPeddler* peddler, Game_Play* game_play, s32 action) {
    peddler->action_proc = D_809DAD3C_jp[action];
    func_809DAAD0_jp(peddler, game_play, action);
}

void func_809DAB30_jp(Actor* thisx) {
    mDemo_Set_msg_num(0x48A);
}

void func_809DAB54_jp(Actor* thisx, Game_Play* game_play) {
    mDemo_Request(7, thisx, func_809DAB30_jp);
}

s32 func_809DAB88_jp(Ev_CarpetPeddler* peddler, Game_Play* game_play) {
    peddler->setup_action(peddler, game_play, 3);
    mDemo_Set_ListenAble();
    return 1;
}

s32 func_809DABBC_jp(Ev_CarpetPeddler* peddler, Game_Play* game) {
    Actor* actorx = &peddler->actor;
    Game_Play* game_play = game;

    s32 ret = 0;
    peddler->action_proc(peddler, game_play);
    if (!mDemo_Check(7, actorx)) {
        mEv_set_status(0x42, 0x40);
        ret = 1;
    }
    return ret;
}

void func_809DAC18_jp(Actor* thisx, Game_Play* game_play) {
    common_data.clip.unk_040->unk_D0(thisx, game_play);
}

void func_809DAC44_jp(Actor* thisx, Game_Play* game_play) {
    common_data.clip.unk_040->unk_E4(thisx, game_play);
}
