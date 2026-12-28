#define aEBR2_actor_move func_809D9858_jp
#define aEBR2_decide_next_move_act func_809D87BC_jp
#include "ac_ev_broker2.h"
#include "m_lib.h"
#include "m_actor_dlftbls.h"
#include "m_object.h"
#include "m_common_data.h"
#include "m_demo.h"
#include "m_event.h"
#include "m_msg_main.h"
#include "m_choice_main.h"
#include "m_item_name.h"
#include "m_player_lib.h"
#include "m_bgm.h"
#include "m_collision_bg.h"
#include "6B3DC0.h"
#include "unknown_structs.h"
#include "libc64/qrand.h"
#include "overlays/gamestates/ovl_play/m_play.h"

void func_809D85F8_jp(Ev_Broker2* broker);
void func_809D8718_jp(Ev_Broker2* broker);

void aEBR2_actor_ct(Actor* thisx, Game_Play* game_play);
void aEBR2_actor_dt(Actor* thisx, Game_Play* game_play);
void aEBR2_actor_init(Actor* thisx, Game_Play* game_play);
void aEBR2_actor_save(Actor* thisx, Game_Play* game_play);

typedef struct BrokerSaleRecord {
    /* 0x00 */ PersonalID_c pid[2];
    /* 0x20 */ lbRTC_time_c time;
    /* 0x28 */ s32 used;
    /* 0x2C */ u16 sold_items[2];
    /* 0x30 */ u16 items[3];
} BrokerSaleRecord;
#define BROKER_SAVE ((BrokerSaleRecord*)&common_data.save.eventSaveInfo.unk00[0xC])
#define BROKER_HIDE (*(s32*)&common_data.unk10584[0x10])
extern struct_809AEFA4 D_809D9954_jp;
extern s32 D_809D9970_jp[];
extern f32 D_FLT_809D99A4_jp[];
extern f32 D_FLT_809D99A8_jp[];
extern s32 D_809D99AC_jp[];
extern u16 D_809D99BC_jp[];
extern void (*D_809D99DC_jp[])(Ev_Broker2*);
extern Ev_Broker2ActionFunc D_809D9A10_jp[];
extern s32 func_800C0194_jp(u16);
extern void func_8009D1A8_jp(Actor*);
extern s32 func_8009D274_jp(MessageWindow*);
extern void func_8009D4F0_jp(MessageWindow*);
extern void func_8009EA04_jp(MessageWindow*);
extern s32 func_8009EA18_jp(MessageWindow*);
extern Choice* mChoice_Get_base_window_p(void);
extern s32 func_809D8C28_jp(Ev_Broker2* broker, Game_Play* game_play);
extern void func_809D944C_jp(Ev_Broker2* broker, Game_Play* game_play);
void func_809D8404_jp(Actor* thisx);
void func_809D8440_jp(Ev_Broker2* broker, s32 action);
void func_809D8480_jp(Ev_Broker2* broker);
void func_809D84A8_jp(Actor* thisx);
void func_809D8504_jp(u16 item);
void func_809D8560_jp(u16 item, s32 str_no);
void func_809D85A8_jp(BrokerSaleRecord* save, PersonalID_c* id, s32 idx);
s32 func_809D86D0_jp(u16 item);
void func_809D8738_jp(Ev_Broker2* broker);
void func_809D8764_jp(Ev_Broker2* broker);
u8 func_809D8790_jp(xyz_t pos);
u8 func_809D87A8_jp(u8 target, u8 start);
s32 aEBR2_decide_next_move_act(Ev_Broker2* broker, Game_Play* game_play);
void func_809D88C8_jp(Ev_Broker2* broker, Game_Play* game_play);
void func_809D8958_jp(Ev_Broker2* broker, Game_Play* game_play);
void func_809D8A1C_jp(Ev_Broker2* broker, Actor* player);
void func_809D8A98_jp(Ev_Broker2* broker);
void func_809D8AA8_jp(Actor* thisx);
void func_809D8B5C_jp(Actor* thisx);
s32 func_809D8DF4_jp(s32 price);
s32 func_809D8EC4_jp(s32 debt);
void func_809D8FAC_jp(s32 price);
void func_809D8FF4_jp(Ev_Broker2* broker, Game_Play* game_play);
void func_809D9060_jp(Ev_Broker2* broker, Game_Play* game_play);
void func_809D90CC_jp(Ev_Broker2* broker, Game_Play* game_play);
void func_809D9138_jp(Ev_Broker2* broker, Game_Play* game_play);
void func_809D91A4_jp(Ev_Broker2* broker, Game_Play* game_play);
void func_809D9210_jp(Ev_Broker2* broker, Game_Play* game_play);
void func_809D92A4_jp(Ev_Broker2* broker, Game_Play* game_play);
void func_809D92F0_jp(Actor* thisx);
void func_809D9314_jp(Ev_Broker2* broker, Game_Play* game_play);
void func_809D9394_jp(Ev_Broker2* broker, Game_Play* game_play);
void func_809D95EC_jp(Actor* thisx);
void func_809D9630_jp(Ev_Broker2* broker, Game_Play* game_play);
void func_809D96A4_jp(Ev_Broker2* broker, Game_Play* game_play);
void func_809D96F8_jp(Ev_Broker2* broker, Game_Play* game_play);
void func_809D97AC_jp(Ev_Broker2* broker);
void func_809D97E0_jp(Ev_Broker2* broker, s32 action);
void func_809D9810_jp(Ev_Broker2* broker, s32 action);
void aEBR2_actor_move(Actor* thisx, Game_Play* game_play);
void func_809D98FC_jp(Actor* thisx, Game_Play* game_play);

#if 0
ActorProfile Ev_Broker2_Profile = {
    /* */ ACTOR_EV_BROKER2,
    /* */ ACTOR_PART_NPC,
    /* */ 0,
    /* */ 0xD013,
    /* */ GAMEPLAY_KEEP,
    /* */ sizeof(Ev_Broker2),
    /* */ aEBR2_actor_ct,
    /* */ aEBR2_actor_dt,
    /* */ aEBR2_actor_init,
    /* */ (void*)none_proc1,
    /* */ aEBR2_actor_save,
};
#endif

void aEBR2_actor_ct(Actor* thisx, Game_Play* game_play) {
    if (common_data.clip.unk_040->unk_BC(thisx, game_play) == 1) {
        Ev_Broker2* broker = (Ev_Broker2*)thisx;
        s32 action;
        common_data.clip.unk_040->unk_C0(thisx, game_play, &D_809D9954_jp);
        broker->hide_flag = 0;
        broker->item_idx = -1;
        thisx->shape.drawShadow = 1;
        thisx->colStatus.mass = 50;
        broker->morph_counter = 0.0f;
        if (common_data.doorData.fgName == 0xFFFF) {
            broker->melody_inst = 0;
            action = 0;
        } else action = 7;
        func_809D9810_jp(broker, action);
    }
}

void aEBR2_actor_save(Actor* thisx, Game_Play* game_play) {
    common_data.clip.unk_040->unk_C8(thisx, game_play);
}

void aEBR2_actor_dt(Actor* thisx, Game_Play* game_play) {
    common_data.clip.unk_040->unk_C4(thisx, game_play);
    func_8007D42C_jp();
    BROKER_HIDE = 1;
}

void aEBR2_actor_init(Actor* thisx, Game_Play* game_play) {
    common_data.clip.unk_040->unk_CC(thisx, game_play);
}

void func_809D8404_jp(Actor* thisx) {
    mCoBG_BgCheckControll(NULL, thisx, 8.0f, 0.0f, 1, 0, 0);
}

void func_809D8440_jp(Ev_Broker2* broker, s32 action) {
    common_data.clip.unk_040->animation_init_proc(&broker->actor, D_809D9970_jp[action], 0);
}

void func_809D8480_jp(Ev_Broker2* broker) {
    func_8009D1A8_jp(&broker->actor);
    mDemo_Set_ListenAble();
}

void func_809D84A8_jp(Actor* thisx) {
    if (mDemo_Check(8, thisx) == 1 || mDemo_Check(7, thisx) == 1) {
        common_data.clip.unk_040->unk_100(thisx);
    }
}

void func_809D8504_jp(u16 item) {
    u32 price = func_800C0194_jp(item) * 4;
    char str[5];
    mFont_UnintToString(str, price, 5, 1, 0);
    mMsg_Set_free_str(mMsg_Get_base_window_p(), 0, str, 5);
}

void func_809D8560_jp(u16 item, s32 str_no) {
    char str[10];
    mIN_copy_name_str(str, item);
    mMsg_Set_item_str(mMsg_Get_base_window_p(), str_no, str, 10);
}

void func_809D85A8_jp(BrokerSaleRecord* save, PersonalID_c* id, s32 idx) {
    func_809D8560_jp(save->sold_items[idx], 1);
    mMsg_Set_free_str(mMsg_Get_base_window_p(), 1, id, 6);
}

void func_809D85F8_jp(Ev_Broker2* broker) {
    BrokerSaleRecord* save = BROKER_SAVE;
    PersonalID_c* id = save->pid;
    s32 state = 0;
    s32 i;
    for (i = 0; i < 2; i++, id++) {
        if (!mPr_NullCheckPersonalID(id)) {
            if (mPr_CheckCmpPersonalID(id, &common_data.privateInfo->playerId) == 1) {
                state |= 1;
                func_809D8560_jp(save->sold_items[i], 2);
            } else {
                state |= 2;
                func_809D85A8_jp(save, id, i);
            }
        }
    }
    broker->sold_state = state;
}

s32 func_809D86D0_jp(u16 item) {
    u16* p = common_data.save.eventSaveInfo.brokerItems;
    s32 i;
    for (i = 0; i < 3; i++, p++) { if (*p == item) return i; }
    return 0;
}

void func_809D8718_jp(Ev_Broker2* broker) {
    broker->actor.speed = 0.0f;
    broker->max_speed = 0.0f;
    broker->accel = 0.0f;
    broker->decel = 0.0f;
}

void func_809D8738_jp(Ev_Broker2* broker) {
    broker->max_speed = 1.0f;
    broker->accel = 0.1f;
    broker->decel = 0.2f;
}

void func_809D8764_jp(Ev_Broker2* broker) {
    broker->max_speed = 4.0f;
    broker->accel = 0.4f;
    broker->decel = 0.8f;
}

u8 func_809D8790_jp(xyz_t pos) {
    return 0;
}

u8 func_809D87A8_jp(u8 target, u8 start) {
    return 0;
}

// aEBR2_decide_next_move_act
s32 aEBR2_decide_next_move_act(Ev_Broker2* broker, Game_Play* play) {
    if (broker->collider.base.prop.ocFlags1 & 2) {
        return 0;
    } else {
        Actor* player = (Actor*)get_player_actor_withoutCheck(play);
        if (player == NULL) {
            return broker->action;
        } else {
            f32 dist = broker->actor.xzDistToPlayer;
            if (dist < 60.0f) {
                return 0;
            }
            {
                u8 playerZone = broker->player_zone;
                u8 curZone = broker->cur_zone;
                if (playerZone != curZone) {
                    if (broker->action != 2 && broker->action != 4) {
                        broker->next_zone = func_809D87A8_jp(playerZone, curZone);
                    }
                    if (dist < 90.0f) {
                        return 2;
                    } else {
                        return 4;
                    }
                } else {
                    broker->next_zone = curZone;
                    if (dist < 90.0f) {
                        return 1;
                    } else {
                        return 3;
                    }
                }
            }
        }
    }
}

void func_809D88C8_jp(Ev_Broker2* broker, Game_Play* game_play) {
    if (get_player_actor_withoutCheck(game_play) != NULL) {
        s16 angle = (s16)(broker->actor.shape.rot.y - broker->player_angle);
        if ((angle >= 0 ? angle : -angle) > 0x4000) func_809D9810_jp(broker, 5);
        else {
            chase_angle(&broker->actor.shape.rot.y, broker->player_angle, 0x800);
            broker->actor.world.rot.y = broker->actor.shape.rot.y;
        }
    }
}

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/actors/ovl_Ev_Broker2/ac_ev_broker2/func_809D8958_jp.s")

void func_809D8A1C_jp(Ev_Broker2* broker, Actor* player) {
    broker->cur_zone = func_809D8790_jp(broker->actor.world.pos);
    if (player != NULL) broker->player_zone = func_809D8790_jp(player->world.pos);
}

void func_809D8A98_jp(Ev_Broker2* broker) {
    broker->player_angle = broker->actor.yawTowardsPlayer;
}

void func_809D8AA8_jp(Actor* thisx) {
    Ev_Broker2* broker = (Ev_Broker2*)thisx;
    s32 idx = broker->item_idx;
    u16 item = common_data.save.eventSaveInfo.brokerItems[idx];
    func_809D8560_jp(item, 0);
    func_809D8504_jp(item);
    { s32 bit = 1 << idx; s32 msg;
      if (broker->explain_flag & bit) msg = 0x7A1;
      else { msg = 0x793 + (s32)(fqrand() * 5.0f); broker->explain_flag |= bit; }
      mDemo_Set_msg_num(msg);
    }
}

void func_809D8B5C_jp(Actor* thisx) {
    Ev_Broker2* broker = (Ev_Broker2*)thisx;
    f32 rnd = fqrand();
    s32 msg;
    if (BROKER_SAVE->used == 3) msg = 0x7A2;
    else if ((broker->sold_state & 1) && (s32)(rnd * 2.0f) == 0) msg = 0x78C;
    else if ((broker->sold_state & 2) && (s32)(rnd * 2.0f) == 0) msg = 0x790;
    else msg = 0x78D + (s32)(fqrand() * 3.0f);
    mDemo_Set_msg_num(msg);
}

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/actors/ovl_Ev_Broker2/ac_ev_broker2/func_809D8C28_jp.s")

s32 func_809D8DF4_jp(s32 price) {
    s32 money = common_data.privateInfo->inventory.wallet;
    s32 ret = 0;
    s32 i;
    if (money < price) {
        for (i = 0; i < 4; i++) {
            money += mPr_GetPossessionItemSumWithCond(common_data.privateInfo, D_809D99BC_jp[i], 0) * D_809D99AC_jp[i];
            if (money >= price) { ret = 1; break; }
        }
    } else ret = 1;
    return ret;
}

s32 func_809D8EC4_jp(s32 debt) {
    s32 i;
    for (i = 0; i < 4; i++) {
        s32 count = mPr_GetPossessionItemSumWithCond(common_data.privateInfo, D_809D99BC_jp[i], 0);
        while (count != 0) {
            s32 idx = mPr_GetPossessionItemIdxWithCond(common_data.privateInfo, D_809D99BC_jp[i], 0);
            mPr_SetPossessionItem(common_data.privateInfo, idx, 0, 0);
            debt += D_809D99AC_jp[i];
            if (debt >= 0) return debt;
            count--;
        }
    }
    return 0;
}

void func_809D8FAC_jp(s32 cost) {
    s32 money = common_data.privateInfo->inventory.wallet;
    money -= cost;
    if (money < 0) {
        money = func_809D8EC4_jp(money);
    }
    common_data.privateInfo->inventory.wallet = money;
}

void func_809D8FF4_jp(Ev_Broker2* broker, Game_Play* game_play) {
    if (func_809D8C28_jp(broker, game_play) != 1) {
        s32 action = aEBR2_decide_next_move_act(broker, game_play);
        if (action != broker->action) func_809D9810_jp(broker, action);
        else func_809D88C8_jp(broker, game_play);
    }
}

void func_809D9060_jp(Ev_Broker2* broker, Game_Play* game_play) {
    if (func_809D8C28_jp(broker, game_play) != 1) {
        s32 action = aEBR2_decide_next_move_act(broker, game_play);
        if (action != broker->action) func_809D9810_jp(broker, action);
        else func_809D88C8_jp(broker, game_play);
    }
}

void func_809D90CC_jp(Ev_Broker2* broker, Game_Play* game_play) {
    if (func_809D8C28_jp(broker, game_play) != 1) {
        s32 action = aEBR2_decide_next_move_act(broker, game_play);
        if (action != broker->action) func_809D9810_jp(broker, action);
        else func_809D8958_jp(broker, game_play);
    }
}

void func_809D9138_jp(Ev_Broker2* broker, Game_Play* game_play) {
    if (func_809D8C28_jp(broker, game_play) != 1) {
        s32 action = aEBR2_decide_next_move_act(broker, game_play);
        if (action != broker->action) func_809D9810_jp(broker, action);
        else func_809D88C8_jp(broker, game_play);
    }
}

void func_809D91A4_jp(Ev_Broker2* broker, Game_Play* game_play) {
    if (func_809D8C28_jp(broker, game_play) != 1) {
        s32 action = aEBR2_decide_next_move_act(broker, game_play);
        if (action != broker->action) func_809D9810_jp(broker, action);
        else func_809D8958_jp(broker, game_play);
    }
}

void func_809D9210_jp(Ev_Broker2* broker, Game_Play* play) {
    if (func_809D8C28_jp(broker, play) != TRUE) {
        if (get_player_actor_withoutCheck(play) != NULL) {
            s32 diff;
            s16 angle = broker->player_angle;
            chase_angle(&broker->actor.shape.rot.y, angle, 0x800);
            broker->actor.world.rot.y = broker->actor.shape.rot.y;
            diff = angle - broker->actor.shape.rot.y;
            if ((diff >= 0 ? diff : -diff) <= 0x4000) {
                func_809D9810_jp(broker, 0);
            }
        }
    }
}

void func_809D92A4_jp(Ev_Broker2* broker, Game_Play* game_play) {
    if (!mDemo_Check(8, &broker->actor) && !mDemo_Check(7, &broker->actor)) func_809D9810_jp(broker, 0);
}

void func_809D92F0_jp(Actor* thisx) {
    mDemo_Set_msg_num(0x78B);
}

void func_809D9314_jp(Ev_Broker2* broker, Game_Play* game_play) {
    if (mDemo_Check(8, &broker->actor) == 1) {
        if (!mDemo_Check_ListenAble()) {
            func_809D8480_jp(broker);
            broker->melody_inst = 0;
            func_809D9810_jp(broker, 6);
        }
    } else mDemo_Request(8, &broker->actor, func_809D92F0_jp);
}

void func_809D9394_jp(Ev_Broker2* broker, Game_Play* game_play) {
    MessageWindow* window = mMsg_Get_base_window_p();
    if (func_8009E908_jp(window) == 1) {
        switch (mChoice_Get_ChoseNum(mChoice_Get_base_window_p())) {
        case 0: func_8009DBA4_jp(window, 0x798 + (s32)(fqrand() * 5.0f)); func_809D9810_jp(broker, 9); break;
        case 1: func_8009DBA4_jp(window, 0x79D); func_809D9810_jp(broker, 6); break;
        }
    }
}

extern s32 D_809D99C4_jp[];
extern s32 D_809D99D0_jp[];

void func_809D944C_jp(Ev_Broker2* broker, Game_Play* play) {
    MessageWindow* window = mMsg_Get_base_window_p();

    if (func_8009E908_jp(window) == TRUE) {
        BrokerSaleRecord* save = BROKER_SAVE;
        s32 index = broker->item_idx;
        u16 item = save->items[index];
        s32 price = func_800C0194_jp(item) * 4;
        s32 slot;

        if (!func_809D8DF4_jp(price)) {
            func_8009DBA4_jp(window, 0x7A0);
        } else {
            slot = mPr_GetPossessionItemIdx(common_data.privateInfo, 0);

            if (slot == -1) {
                func_8009DBA4_jp(window, 0x79F);
            } else {
                mPr_SetPossessionItem(common_data.privateInfo,
                                      slot, item, 0);
                func_809D8FAC_jp(price);

                common_data.clip.brokerDesignClip->reportSales(
                    D_809D99C4_jp[index],
                    D_809D99D0_jp[index]);

                if (save->used < 2) {
                    save->sold_items[save->used] = item;
                    mPr_CopyPersonalID(
                        &save->pid[save->used],
                        &common_data.privateInfo->playerId);
                    save->used++;
                } else {
                    lbRTC_TimeCopy(&save->time,
                                   &common_data.time.rtcTime);
                    save->used = 3;
                }

                func_8009DBA4_jp(window, 0x79E);
                broker->purchased = TRUE;
            }
        }

        func_809D9810_jp(broker, 6);
    }
}

void func_809D95EC_jp(Actor* thisx) {
    Ev_Broker2* broker = (Ev_Broker2*)thisx;
    s32 msg;
    if (broker->purchased == 1) msg = 0x792;
    else msg = 0x791;
    mDemo_Set_msg_num(msg);
    mDemo_Set_camera(1);
}

void func_809D9630_jp(Ev_Broker2* broker, Game_Play* game_play) {
    if (mDemo_Check(8, &broker->actor) == 1) {
        if (!mDemo_Check_ListenAble()) {
            func_809D8480_jp(broker);
            func_809D9810_jp(broker, 11);
        }
    } else mDemo_Request(8, &broker->actor, func_809D95EC_jp);
}

void func_809D96A4_jp(Ev_Broker2* broker, Game_Play* game_play) {
    MessageWindow* window = mMsg_Get_base_window_p();
    if (func_8009EA18_jp(window) == 1) {
        func_8009D4F0_jp(window);
        func_809D9810_jp(broker, 12);
    }
}

/* GameCube role: aEBR2_exit_wait. */
void func_809D96F8_jp(Ev_Broker2* broker UNUSED, Game_Play* play) {
    if (func_8009D274_jp(mMsg_Get_base_window_p()) == TRUE) {
        goto_other_scene(play, &common_data.structureExitDoorData, TRUE);
        if (play->unk_1EE3 == 0) {
            mBGMPsComp_scene_mode(0xE);
            mBGMPsComp_make_ps_wipe(0x428A);
            mBGMPsComp_volume_talk_end();
        }
    }
}

void func_809D976C_jp(Ev_Broker2* broker) {
    mPr_CopyPersonalID((PersonalID_c*)common_data.unk10584, &common_data.privateInfo->playerId);
    func_809D85F8_jp(broker);
    func_809D8718_jp(broker);
}

void func_809D97AC_jp(Ev_Broker2* broker) {
    func_8009EA04_jp(mMsg_Get_base_window_p());
    func_809D8718_jp(broker);
}

void func_809D97E0_jp(Ev_Broker2* broker, s32 action) {
    D_809D99DC_jp[action](broker);
}

void func_809D9810_jp(Ev_Broker2* broker, s32 action) {
    broker->action = action;
    broker->action_proc = D_809D9A10_jp[action];
    func_809D97E0_jp(broker, action);
    func_809D8440_jp(broker, action);
}

// aEBR2_actor_move
void aEBR2_actor_move(Actor* thisx, Game_Play* game) {
    Ev_Broker2* broker = (Ev_Broker2*)thisx;
    Game_Play* play = game;
    Actor* player = (Actor*)get_player_actor_withoutCheck(play);
    common_data.clip.unk_040->unk_D4(thisx, game);
    func_809D8404_jp(thisx);
    func_809D8A1C_jp(broker, player);
    func_809D8A98_jp(broker);
    func_809D84A8_jp(thisx);
    broker->action_proc(broker, play);
    common_data.clip.unk_040->unk_D8(thisx, game);
}

void func_809D98FC_jp(Actor* thisx, Game_Play* game_play) {
    common_data.clip.unk_040->unk_E4(thisx, game_play);
}
