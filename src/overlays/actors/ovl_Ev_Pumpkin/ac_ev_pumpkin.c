#include "ac_ev_pumpkin.h"

/* Established GameCube role names, original native linker symbols. */
#define aEPK_get_trick_type func_809E6530_jp
#include "m_lib.h"
#include "m_actor_dlftbls.h"
#include "m_object.h"
#include "overlays/gamestates/ovl_play/m_play.h"

void aEPK_actor_ct(Actor* thisx, Game_Play* game_play);
void aEPK_actor_dt(Actor* thisx, Game_Play* game_play);
void aEPK_actor_init(Actor* thisx, Game_Play* game_play);
void aEPK_actor_save(Actor* thisx, Game_Play* game_play);

#include "m_common_data.h"
#include "m_event.h"
#include "m_demo.h"
#include "m_msg_main.h"
#include "m_choice_main.h"
#include "m_player_lib.h"
#include "m_private.h"
#include "unknown_structs.h"
#include "6B3DC0.h"
#include "6E3240.h"
#include "libc64/qrand.h"
extern void func_8009D620_jp(MessageWindow*),func_8009D4F0_jp(MessageWindow*),func_8009E9C0_jp(MessageWindow*),func_8009E9F8_jp(MessageWindow*),func_8009E9E8_jp(MessageWindow*);
extern s32 func_8009D274_jp(MessageWindow*);
extern s32 func_8009E658_jp(MessageWindow*,s32);
#define HANDOVER_BUSY ((*(s32**)((u8*)&common_data+0x10094))[4])

extern struct_809AEFA4 D_809E7044_jp;
extern Ev_PumpkinActionFunc D_809E7068_jp[];
extern s32 aEPK_get_trick_type(void);
extern s32 func_800B2B60_jp(Game_Play*, u16, s32);
void aEPK_actor_ct(Actor* thisx, Game_Play* game_play);
void aEPK_actor_dt(Actor* thisx, Game_Play* game_play);
void func_809E6504_jp(Actor* thisx, Game_Play* game_play);
void func_809E6FE8_jp(Actor* thisx, Game_Play* game_play);
void func_809E66CC_jp(s32 msg);
void func_809E6718_jp(Ev_Pumpkin* actor);
void func_809E67AC_jp(Ev_Pumpkin* actor, Game_Play* game_play);
void func_809E67EC_jp(Ev_Pumpkin* actor, Game_Play* game_play);
void func_809E6880_jp(Ev_Pumpkin* actor, Game_Play* game_play);
void func_809E68E8_jp(Ev_Pumpkin* actor, Game_Play* game_play);
void func_809E69E0_jp(Ev_Pumpkin* actor, Game_Play* game_play);
void func_809E6A70_jp(Ev_Pumpkin* actor, Game_Play* game_play);
void func_809E6AF4_jp(Ev_Pumpkin* actor, Game_Play* game_play);
void func_809E6B54_jp(Ev_Pumpkin* actor, Game_Play* game_play);
void func_809E6BE0_jp(Ev_Pumpkin* actor, Game_Play* game_play);
void func_809E6C38_jp(Ev_Pumpkin* actor, Game_Play* game_play);
void func_809E6C98_jp(Ev_Pumpkin* actor, Game_Play* game_play);
void func_809E6CFC_jp(Ev_Pumpkin* actor, Game_Play* game_play);
void func_809E6D4C_jp(Ev_Pumpkin* actor, Game_Play* game_play);
void func_809E6DF8_jp(Ev_Pumpkin* actor, Game_Play* game_play);
void func_809E6E58_jp(Ev_Pumpkin* actor,s32 idx);
void func_809E6E74_jp(Actor* thisx);
void func_809E6EFC_jp(Actor* thisx, Game_Play* game_play);
s32 func_809E6F30_jp(Actor* thisx, Game_Play* game_play);
s32 func_809E6F5C_jp(Ev_Pumpkin* actor, Game_Play* game_play);

#if 0
ActorProfile Ev_Pumpkin_Profile = {
    /* */ ACTOR_EV_PUMPKIN,
    /* */ ACTOR_PART_NPC,
    /* */ 0,
    /* */ 0x0000,
    /* */ GAMEPLAY_KEEP,
    /* */ sizeof(Ev_Pumpkin),
    /* */ aEPK_actor_ct,
    /* */ aEPK_actor_dt,
    /* */ aEPK_actor_init,
    /* */ (void*)none_proc1,
    /* */ aEPK_actor_save,
};
#endif

void aEPK_actor_ct(Actor* thisx, Game_Play* game_play) {
    Ev_Pumpkin* actor=(Ev_Pumpkin*)thisx;
    if(common_data.clip.unk_040->unk_BC(thisx,game_play)==1){common_data.clip.unk_040->unk_C0(thisx,game_play,&D_809E7044_jp);actor->ignore_timer=-1;}
}

void aEPK_actor_save(Actor* thisx, Game_Play* game_play) {
    common_data.clip.unk_040->unk_C8(thisx, game_play);
}

void aEPK_actor_dt(Actor* thisx, Game_Play* game_play) {
    func_800814B8_jp(0xD,thisx);
    common_data.clip.unk_040->unk_C4(thisx,game_play);
}

void aEPK_actor_init(Actor* thisx, Game_Play* game_play) {
    common_data.clip.unk_040->unk_CC(thisx, game_play);
}

void func_809E6504_jp(Actor* thisx, Game_Play* game_play) {
    common_data.clip.unk_040->unk_D0(thisx,game_play);
}

s32 aEPK_get_trick_type(void) {
    s32 count = 0;
    s32 indices[mPr_POCKETS_SLOT_COUNT];
    u16* pocket = common_data.privateInfo->inventory.pockets;
    s32 i;
    s32 result = 0;

    for (i = 0; i < mPr_POCKETS_SLOT_COUNT; i++) {
        switch ((*pocket & 0xF000) >> 12) {
            case 1:
                if ((mPr_GET_ITEM_COND(
                        common_data.privateInfo->inventory.item_conditions,
                        i) & 2) == 0) {
                    s32 furniture = (*pocket - 0x1000) >> 2;

                    if (furniture != 0x127 && furniture != 0x131) {
                        indices[count++] = i;
                    }
                }
                break;

            case 2:
                if (((*pocket & 0x0F00) >> 8) != 2 &&
                    (mPr_GET_ITEM_COND(
                        common_data.privateInfo->inventory.item_conditions,
                        i) & 2) == 0) {
                    indices[count++] = i;
                }
                break;
        }

        pocket++;
    }

    if (count > 0 && fqrand() < 0.5f) {
        u16 newItem;

        mSP_SelectRandomItem_New(NULL, &newItem, 1, NULL, 0, 0, 11);
        mPr_SetPossessionItem(
            common_data.privateInfo,
            indices[(s32)(fqrand() * count)],
            newItem, 0);
        mDemo_Set_OrderValue(0, 0, 0xFD);
        result = 1;
    }

    return result;
}

void func_809E66CC_jp(s32 msg) {
    MessageWindow* window=mMsg_Get_base_window_p();
    func_8009D620_jp(window);
    func_8009E658_jp(window,msg);
    func_8009E9C0_jp(window);
    func_8009E9F8_jp(window);
}

void func_809E6718_jp(Ev_Pumpkin* actor) {
    u16 present;
    switch((s32)(fqrand()*12.0f)){case 0:present=0x2611;break;case 1:present=0x2711;break;default:mSP_SelectRandomItem_New(NULL,&present,1,NULL,0,0,6);break;}
    actor->present=present;
}

void func_809E67AC_jp(Ev_Pumpkin* actor, Game_Play* game_play) {
    func_8009DBA4_jp(mMsg_Get_base_window_p(),0x9B5);
    func_809E6E58_jp(actor,1);
}

void func_809E67EC_jp(Ev_Pumpkin* actor, Game_Play* game_play) {
    MessageWindow* window=mMsg_Get_base_window_p();
    if(mDemo_Get_OrderValue(4,9)!=0&&func_8009E908_jp(window)==1){s32 next;if(mChoice_Get_ChoseNum(mChoice_Get_base_window_p())==0){func_8009D4F0_jp(window);next=2;}else next=7;func_809E6E58_jp(actor,next);mDemo_Set_OrderValue(4,9,0);}
}

void func_809E6880_jp(Ev_Pumpkin* actor, Game_Play* game_play) {
    MessageWindow* window=mMsg_Get_base_window_p();
    if(func_8009D274_jp(window)==1){mSM_open_submenu(&game_play->submenu,SUBMENU_PROGRAM_1,6,0);func_8009E9E8_jp(window);func_809E6E58_jp(actor,3);}
}

#include "m_player_lib.h"
#include "m_msg_main.h"
extern void func_8009E9F8_jp(MessageWindow*);
extern s32 func_8009E658_jp(MessageWindow*, s32);
void func_809E6E58_jp(Ev_Pumpkin*, s32);
#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/actors/ovl_Ev_Pumpkin/ac_ev_pumpkin/func_809E68E8_jp.s")

void func_809E69E0_jp(Ev_Pumpkin* actor, Game_Play* game_play) {
    if(HANDOVER_BUSY==0){s32 next=7;u16 item=actor->item;s32 msg=0x9B8;if(((item&0xF000)>>12)==2&&((item&0xF00)>>8)==2){mDemo_Set_OrderValue(4,1,0);msg=0x9BB;next=5;}func_809E66CC_jp(msg);func_809E6E58_jp(actor,next);}
}

void func_809E6A70_jp(Ev_Pumpkin* actor, Game_Play* game_play) {
    if(mDemo_Get_OrderValue(4,1)==2){mDemo_Set_OrderValue(5,0,actor->item);mDemo_Set_OrderValue(5,1,7);mDemo_Set_OrderValue(5,2,1);func_8009E9E8_jp(mMsg_Get_base_window_p());func_809E6E58_jp(actor,6);}
}

void func_809E6AF4_jp(Ev_Pumpkin* actor, Game_Play* game_play) {
    if(mDemo_Get_OrderValue(4,1)==0&&HANDOVER_BUSY==0){func_8009E9F8_jp(mMsg_Get_base_window_p());func_809E6E58_jp(actor,7);}
}

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/actors/ovl_Ev_Pumpkin/ac_ev_pumpkin/func_809E6B54_jp.s")

void func_809E6BE0_jp(Ev_Pumpkin* actor, Game_Play* game_play) {
    if ((mPlib_get_player_actor_main_index(game_play) == 0x63) != FALSE) {
        func_809E6E58_jp(actor, 9);
    } else {
        func_800B2B60_jp(game_play, 0x2411, 0);
    }
}

void func_809E6C38_jp(Ev_Pumpkin* actor, Game_Play* game_play) {
    if ((mPlib_get_player_actor_main_index(game_play) == 0x63) == FALSE) {
        MessageWindow* window = mMsg_Get_base_window_p();

        func_8009E9F8_jp(window);
        func_8009E658_jp(window, 0x9B7);
        func_809E6E58_jp(actor, 14);
    }
}

void func_809E6C98_jp(Ev_Pumpkin* actor, Game_Play* game_play) {
    if(mDemo_Get_OrderValue(4,1)==3&&HANDOVER_BUSY!=0){func_8009E9E8_jp(mMsg_Get_base_window_p());func_809E6E58_jp(actor,11);}
}

void func_809E6CFC_jp(Ev_Pumpkin* actor, Game_Play* game_play) {
    if(HANDOVER_BUSY==0){func_8009E9F8_jp(mMsg_Get_base_window_p());func_809E6E58_jp(actor,12);}
}

void func_809E6D4C_jp(Ev_Pumpkin* actor, Game_Play* game_play) {
    if (mDemo_Get_OrderValue(4, 1) == 2) {
        mDemo_Set_OrderValue(5, 0, 0x251C);
        mDemo_Set_OrderValue(5, 1, 7);
        mDemo_Set_OrderValue(5, 2, 1);
        func_8009E9E8_jp(mMsg_Get_base_window_p());
        mPr_SetFreePossessionItem(common_data.privateInfo, actor->present, 1);
    }

    if (HANDOVER_BUSY) {
        func_809E6E58_jp(actor, 13);
    }
}


void func_809E6DF8_jp(Ev_Pumpkin* actor, Game_Play* game_play) {
    if(HANDOVER_BUSY==0){MessageWindow* window=mMsg_Get_base_window_p();func_8009E9F8_jp(window);func_8009DBA4_jp(window,0x9BA);func_809E6E58_jp(actor,14);}
}

void func_809E6E58_jp(Ev_Pumpkin* actor,s32 idx) {
    actor->talk_proc=D_809E7068_jp[idx];
}

void func_809E6E74_jp(Actor* thisx) {
    Ev_Pumpkin* actor=(Ev_Pumpkin*)thisx;
    s32 msg,next;
    mEv_set_status(0xD,0x40);
    if(!actor->talked){actor->talked=1;msg=0x98A;next=0;}else{msg=(s32)(fqrand()*6.0f)+0x9BC;next=14;}
    mDemo_Set_msg_num(msg);func_809E6E58_jp(actor,next);
}

void func_809E6EFC_jp(Actor* thisx, Game_Play* game_play) {
    mDemo_Request(7,thisx,func_809E6E74_jp);
}

s32 func_809E6F30_jp(Actor* thisx, Game_Play* game_play) {
    mDemo_Set_ListenAble();return 1;
}

s32 func_809E6F5C_jp(Ev_Pumpkin* actor, Game_Play* game) {
    Actor* actorx = &actor->actor;
    Game_Play* game_play = game;
    s32 ret = 0;
    actor->talk_proc(actor, game_play);
    if (!mDemo_Check(8, actorx) && !mDemo_Check(7, actorx)) {
        ((void (*)(Actor*, Game_Play*, s32))(*(void**)&common_data.clip.unk_040->unk_108))(actorx, game_play, 4);
        ret = 1;
    }
    return ret;
}

void func_809E6FE8_jp(Actor* thisx, Game_Play* game_play) {
    common_data.clip.unk_040->unk_E4(thisx,game_play);
}
