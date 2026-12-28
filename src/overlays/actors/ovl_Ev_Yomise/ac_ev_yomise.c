#include "overlays/actors/ovl_Tools/ac_tools.h"
#include "ac_ev_yomise.h"
#include "m_lib.h"
#include "m_actor_dlftbls.h"
#include "m_object.h"
#include "overlays/gamestates/ovl_play/m_play.h"

void aEYMS_actor_ct(Actor* thisx, Game_Play* game_play);
void aEYMS_actor_dt(Actor* thisx, Game_Play* game_play);
void aEYMS_actor_init(Actor* thisx, Game_Play* game_play);
void aEYMS_actor_save(Actor* thisx, Game_Play* game_play);

#include "m_common_data.h"
#include "m_collision_bg.h"
#include "overlays/actors/ovl_Npc/ac_npc.h"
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

extern u32 D_80A73AC8_jp[];
extern u16 D_80A73AD8_jp[],D_80A73AE0_jp[],D_80A73AE8_jp[];
extern Ev_YomiseActionFunc D_80A73AF0_jp[];
extern void func_80A72BD8_jp(void);
extern s32 func_80A72DB8_jp(s32,s32);
void aEYMS_actor_dt(Actor* thisx, Game_Play* game_play);
u16* func_80A72AE8_jp(void);
s32 func_80A72B0C_jp(s32 start);
void func_80A72D78_jp(void);
void func_80A72FA4_jp(u32 value,s32 idx);
s32 func_80A72FF8_jp(s32 price);
s32 func_80A730C8_jp(s32 balance);
void func_80A731B0_jp(s32 price);
void func_80A7325C_jp(Ev_Yomise* actor);
s32 func_80A732E0_jp(Ev_Yomise* actor,s32 idx);
void func_80A73360_jp(Ev_Yomise* actor, Game_Play* game_play);
void func_80A73420_jp(Ev_Yomise* actor, Game_Play* game_play);
void func_80A736B0_jp(Ev_Yomise* actor, Game_Play* game_play);
void func_80A73758_jp(Ev_Yomise* actor, Game_Play* game_play);
void func_80A737F8_jp(Actor* thisx);
void func_80A7389C_jp(Actor* thisx, Game_Play* game_play);
s32 func_80A73914_jp(Ev_Yomise* actor, Game_Play* game_play);
s32 func_80A73944_jp(Ev_Yomise* actor, Game_Play* game_play);
extern void func_80A731F8_jp(Actor*,Game_Play*);
void func_80A739D0_jp(Actor* thisx, Game_Play* game_play);
void func_80A73A18_jp(Ev_Yomise* actor,s32 idx);
void func_80A73A38_jp(Actor* thisx, Game_Play* game_play);

#if 0
ActorProfile Ev_Yomise_Profile = {
    /* */ ACTOR_EV_YOMISE,
    /* */ ACTOR_PART_NPC,
    /* */ 0,
    /* */ 0xD02C,
    /* */ GAMEPLAY_KEEP,
    /* */ sizeof(Ev_Yomise),
    /* */ aEYMS_actor_ct,
    /* */ aEYMS_actor_dt,
    /* */ aEYMS_actor_init,
    /* */ (void*)none_proc1,
    /* */ aEYMS_actor_save,
};
#endif

extern struct_809AEFA4 D_80A73A94_jp;

void aEYMS_actor_ct(Actor* thisx, Game_Play* game_play) {
    Ev_Yomise* yomise = (Ev_Yomise*)thisx;
    Npc* npc = (Npc*)thisx;

    if (common_data.clip.unk_040->unk_BC(
            thisx, game_play) == TRUE) {
        common_data.clip.unk_040->unk_C0(
            thisx, game_play, &D_80A73A94_jp);

        npc->mainMorphCounter = 0.0f;
        npc->hideFlag = FALSE;
        npc->palActorIgnoreTimer = -1;
        thisx->colStatus.mass = 0xFF;

        mEv_check_status(11, 4);
        npc->collisionCheckKind = 0;

        thisx->world.pos.y =
            mCoBG_GetBgY_OnlyCenter_FromWpos2(
                thisx->world.pos, 0.0f);
        thisx->velocity.y = 0.0f;
        thisx->gravity = 0.0f;
        thisx->terminalVelocity = 0.0f;

        func_80A72D78_jp();
        func_80A73A18_jp(yomise, 4);

        yomise->dst_z = thisx->world.pos.z + 50.0f;

        if (thisx->fgName == 0xD02C) {
            yomise->dst_x = thisx->world.pos.x + 50.0f;
        } else {
            yomise->dst_x = thisx->world.pos.x - 50.0f;
        }

        common_data.clip.unk_040->unk_10C(
            thisx, yomise->dst_x, yomise->dst_z);
    }
}

void aEYMS_actor_save(Actor* thisx, Game_Play* game_play) {
    common_data.clip.unk_040->unk_C8(thisx, game_play);
}

void aEYMS_actor_dt(Actor* thisx, Game_Play* game_play) {
    if(mEv_check_status(0xB,4))func_800814B8_jp(0xB,thisx);
    common_data.clip.unk_040->unk_C4(thisx,game_play);
}

void aEYMS_actor_init(Actor* thisx, Game_Play* game_play) {
    common_data.clip.unk_040->unk_CC(thisx, game_play);
}

u16* func_80A72AE8_jp(void) {
    return (u16*)mEv_get_save_area(0xB,0);
}

s32 func_80A72B0C_jp(s32 start) {
    u16* save=func_80A72AE8_jp();
    s32 count=0,i;
    for(i=start;i<8;i++)if(save[i]!=0)count++;
    return count;
}

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/actors/ovl_Ev_Yomise/ac_ev_yomise/func_80A72BD8_jp.s")

void func_80A72D78_jp(void) {
    if (func_80A72AE8_jp() == NULL) {
        func_80080080_jp(0xB, 0);
        func_80A72AE8_jp();
        func_80A72BD8_jp();
    }
}

#include "m_item_name.h"

extern u8 D_80A73ABC_jp[];
extern u8 D_80A73AC0_jp[];

s32 func_80A72DB8_jp(s32 start, s32 max) {
    u16* goods = func_80A72AE8_jp();
    Choice* choice = mChoice_Get_base_window_p();
    u8 buf[40];
    char* str[4];
    s32 i;
    s32 j;

    mem_clear(buf, sizeof(buf), 0x20);

    for (i = 0; i < 4; i++) {
        str[i] = NULL;
    }

    i = 0;
    for (j = start; i < max && j < 8; j++) {
        if (goods[j] != 0) {
            str[i] = (char*)&buf[i * 10];
            mIN_copy_name_str(str[i], goods[j]);
            i++;
        }
    }

    if (max == 3) {
        for (i = 0; i < 4; i++) {
            if (str[i] == NULL) {
                if (j == 8) {
                    mem_copy(&buf[i * 10], D_80A73ABC_jp, 4);
                } else {
                    mem_copy(&buf[i * 10], D_80A73AC0_jp, 8);
                }
                str[i] = (char*)&buf[i * 10];
                i = 4;
            }
        }
    }

    mChoice_Set_choice_data(choice,
                            str[0], 10, str[1], 10,
                            str[2], 10, str[3], 10);
    return j;
}

void func_80A72FA4_jp(u32 value,s32 idx) {
    char text[8];
    mFont_UnintToString(text,value,5,1,0);
    mMsg_Set_free_str(mMsg_Get_base_window_p(),idx,text,5);
}

s32 func_80A72FF8_jp(s32 price) {
    s32 money = common_data.privateInfo->inventory.wallet;
    s32 result = FALSE;
    s32 i;
    if (money < price) {
        for (i = 0; i < 4; i++) {
            money += mPr_GetPossessionItemSumWithCond(common_data.privateInfo, D_80A73AD8_jp[i], 0) * D_80A73AC8_jp[i];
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

s32 func_80A730C8_jp(s32 debt) {
    s32 i;
    for (i = 0; i < 4; i++) {
        s32 count = mPr_GetPossessionItemSumWithCond(common_data.privateInfo, D_80A73AD8_jp[i], 0);
        while (count != 0) {
            s32 idx = mPr_GetPossessionItemIdxWithCond(common_data.privateInfo, D_80A73AD8_jp[i], 0);
            mPr_SetPossessionItem(common_data.privateInfo, idx, 0, 0);
            debt += D_80A73AC8_jp[i];
            count--;
            if (debt >= 0) {
                return debt;
            }
        }
    }
    return 0;
}

void func_80A731B0_jp(s32 cost) {
    s32 money = common_data.privateInfo->inventory.wallet;
    money -= cost;
    if (money < 0) {
        money = func_80A730C8_jp(money);
    }
    common_data.privateInfo->inventory.wallet = money;
}

void func_80A731F8_jp(Actor* thisx, Game_Play* game_play) {
    Ev_Yomise* actor = (Ev_Yomise*)thisx;
    if (actor->demo_actor == NULL) {
        ToolActor* tool = common_data.clip.toolClip->aTOL_birth_proc(0x21, 3, (ToolActor*)thisx, game_play, -1, NULL);
        if (tool != NULL) {
            actor->demo_actor = tool;
        }
    }
}

void func_80A7325C_jp(Ev_Yomise* actor) {
    s32 count=func_80A72B0C_jp(actor->start_idx);
    actor->item_idx=func_80A72DB8_jp(actor->start_idx,3);
    if(count<4)func_8009DBA4_jp(mMsg_Get_base_window_p(),0x1761);else func_8009DBA4_jp(mMsg_Get_base_window_p(),0x1762);
}

s32 func_80A732E0_jp(Ev_Yomise* actor,s32 idx) {
    u16* save=func_80A72AE8_jp();
    s32 i;
    if(idx==3)return -1;
    for(i=actor->start_idx;i<8;i++){if(save[i]!=0){if(idx==0)return i;idx--;}}
    return -1;
}

#define aEYMS_talk_give func_80A73360_jp
void aEYMS_talk_give(Ev_Yomise* actor, Game_Play* game_play) {
    if (mDemo_Get_OrderValue(4, 1) == 2) {
        mDemo_Set_OrderValue(5, 0, actor->item);
        mDemo_Set_OrderValue(5, 1, 7);
        mDemo_Set_OrderValue(5, 2, 0);

        func_80A73A18_jp(actor, actor->next_action);

        switch (actor->next_action) {
            case 4:
                func_8009DBA4_jp(mMsg_Get_base_window_p(), 0x1765);
                break;

            case 0:
                func_8009DBA4_jp(mMsg_Get_base_window_p(), 0x1766);
                break;
        }
    }
}

void func_80A73420_jp(Ev_Yomise* actor, Game_Play* game_play) {
    if(func_8009E908_jp(mMsg_Get_base_window_p()))func_80A73A18_jp(actor,actor->action+1);
}

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/actors/ovl_Ev_Yomise/ac_ev_yomise/func_80A73464_jp.s")

void func_80A736B0_jp(Ev_Yomise* actor, Game_Play* game_play) {
    if(mDemo_Get_OrderValue(4,9)==1){mDemo_Set_OrderValue(4,9,0);switch(mChoice_Get_ChoseNum(mChoice_Get_base_window_p())){case 0:func_8009DBA4_jp(mMsg_Get_base_window_p(),0x175C);func_80A73A18_jp(actor,3);func_80A72DB8_jp(0,4);break;case 1:func_80A73A18_jp(actor,4);break;}}
}

void func_80A73758_jp(Ev_Yomise* actor, Game_Play* game_play) {
    if(mDemo_Get_OrderValue(4,9)==1){mDemo_Set_OrderValue(4,9,0);switch(mChoice_Get_ChoseNum(mChoice_Get_base_window_p())){case 0:func_80A72FA4_jp(actor->price,0);func_80A7325C_jp(actor);func_80A73A18_jp(actor,3);break;case 1:func_80A73A18_jp(actor,4);break;}}
}

/* GameCube aEYMS_set_talk_info; preserve native N64 constants and flow. */
void func_80A737F8_jp(Actor* thisx) {
    s32 message;
    u16* save = func_80A72AE8_jp();
    Ev_Yomise* actor = (Ev_Yomise*)thisx;

    if (func_80A72B0C_jp(0) == 0) {
        message = 0x1757;
        actor->next_action = 4;
    } else {
        message = (s16)D_80A73AE0_jp[(s16)save[9]];

        if ((s16)save[9] == 2) {
            actor->next_action = 2;
        } else {
            actor->next_action = 1;
        }

        actor->price = D_80A73AE8_jp[(s16)save[9]];
        actor->start_idx = 0;
    }

    mDemo_Set_msg_num(message);
    mDemo_Set_camera(9);
}

/* GameCube aEYMS_talk_request; preserve native N64 constants and flow. */
void func_80A7389C_jp(Actor* thisx, Game_Play* game_play) {
    if (Actor_player_look_direction_check(thisx, 0x2000, game_play)) {
        s16 diff = thisx->yawTowardsPlayer - thisx->shape.rot.y;

        if ((diff >= 0 ? diff : -diff) < 0x2000) {
            mDemo_Request(7, thisx, func_80A737F8_jp);
        }
    }
}

s32 func_80A73914_jp(Ev_Yomise* actor, Game_Play* game_play) {
    func_80A73A18_jp(actor,actor->next_action);
    mDemo_Set_ListenAble();return 1;
}

s32 func_80A73944_jp(Ev_Yomise* actor, Game_Play* game) {
    Actor* actorx = &actor->actor;
    Game_Play* game_play = game;
    s32 ret = 0;
    actor->talk_proc(actor, game_play);
    if (!mDemo_Check(7, actorx)) {
        ret = 1;
        common_data.clip.unk_040->unk_10C(actorx, actor->dst_x, actor->dst_z);
    }
    return ret;
}

void func_80A739D0_jp(Actor* thisx, Game_Play* game_play) {
    func_80A731F8_jp(thisx,game_play);
    common_data.clip.unk_040->unk_D0(thisx,game_play);
}

void func_80A73A18_jp(Ev_Yomise* actor, s32 idx) {
    actor->action = idx;
    actor->talk_proc = D_80A73AF0_jp[idx];
}

void func_80A73A38_jp(Actor* thisx, Game_Play* game_play) {
    common_data.clip.unk_040->unk_E4(thisx,game_play);
}
