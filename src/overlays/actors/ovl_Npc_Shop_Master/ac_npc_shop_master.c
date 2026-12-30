#define aNSC_show_item_check func_809CD3B0_jp
#include "ac_npc_shop_master.h"
#define aNSC_turn func_809CD718_jp
#define aNSC_buy_sum_check func_809CC998_jp
#define aNSC_set_talk_info_sell_item func_809CBA04_jp
#define aNSC_sell_camera func_809CAC8C_jp
#include "m_shop_design_clip.h"
#include "m_lib.h"
#include "m_event.h"
#include "m_house.h"
#include "libc64/qrand.h"
#include "m_house.h"
#include "libc64/qrand.h"
#include "sys_math_atan.h"
#include "m_string.h"
#include "m_choice_main.h"
#include "m_bgm.h"
#include "m_scene.h"
#include "m_actor_dlftbls.h"
#include "m_object.h"
#include "m_field_info.h"
#include "m_player_lib.h"
#include "m_common_data.h"
#include "m_shop_native.h"
#include "m_collision_bg.h"
#include "m_demo.h"
#include "m_msg_main.h"
#include "m_item_name.h"
#include "6B3DC0.h"
#include "overlays/gamestates/ovl_play/m_play.h"
extern void func_8009E9C0_jp(MessageWindow* window);
extern s32 D_809CE720_jp[5];
extern s32 D_809CE734_jp[6];

void aNSM_actor_ct(Actor* thisx, Game_Play* game_play);
void aNSM_actor_dt(Actor* thisx, Game_Play* game_play);
void aNSM_actor_init(Actor* thisx, Game_Play* game_play);
void aNSM_actor_save(Actor* thisx, Game_Play* game_play);

#include "macros.h"
#include "sys_math_atan.h"

#if 0
ActorProfile Npc_Shop_Master_Profile = {
    /* */ ACTOR_NPC_SHOP_MASTER,
    /* */ ACTOR_PART_NPC,
    /* */ 0,
    /* */ 0xD008,
    /* */ GAMEPLAY_KEEP,
    /* */ sizeof(Npc_Shop_Master),
    /* */ aNSM_actor_ct,
    /* */ aNSM_actor_dt,
    /* */ aNSM_actor_init,
    /* */ (void*)none_proc1,
    /* */ aNSM_actor_save,
};
#endif

#define aNSC_check_buy_item func_809CB5A8_jp
#define aNSC_msg_win_open_wait func_809CC8D0_jp
#define aNSC_check_roof_col_order func_809CC364_jp
#define aNSC_buy_check_init func_809CDB38_jp
#define aNSC_request_Q_answer_wait func_809CC654_jp
/* Established GameCube source names; preserve original N64 linker identities. */
#define aNSC_request_show_camera func_809CAB60_jp
#define aNSC_check_buy_item_sub func_809CB500_jp
#define aNSC_setup_ticket_remain func_809CB740_jp
#define aNSC_Set_continue_msg_num func_809CB814_jp
#define aNSC_wait func_809CD640_jp
#define aNSC_walk_pl_other_zone func_809CD6AC_jp
#define aNSC_exit_wait func_809CD8D8_jp
#define aNSC_sell_item_with_ticket_init func_809CDE64_jp
#define aNSC_set_talk_info_start_wait1 func_809CC048_jp
#define aNSC_check_roof_col_order2 func_809CC4A8_jp
#define aNSC_buy_continue_check func_809CCCD0_jp
#define aNSC_receive_check func_809CCDB8_jp
#define aNSC_sell_check func_809CD088_jp
#define aNSC_sell_item_with_ticket func_809CD2FC_jp
#define aNSC_sell_answer1_init func_809CDDE4_jp
#define aNSM_get_next_zone func_809CA8EC_jp
#define aNSM_search_player2 func_809CA9B0_jp
#define aNSC_set_animation func_809CAAB4_jp
#define aNSC_BGcheck func_809CAAF8_jp
#define aNSC_calc_talk_start_tim func_809CAB34_jp
#define aNSC_Set_ListenAble func_809CABE4_jp
#define aNSC_set_sell_camera func_809CAC0C_jp
#define aNSC_talk_demo_proc func_809CAD34_jp
#define aNSC_set_stop_spd func_809CAD90_jp
#define aNSC_set_walk_spd func_809CADB0_jp
#define aNSC_set_run_spd func_809CADDC_jp
#define aNSC_set_rehouse_order_date func_809CAE08_jp
#define aNSC_set_last_day_str func_809CAEF8_jp
#define aNSC_set_value_str func_809CAF58_jp
#define aNSC_set_item_name_str func_809CAFAC_jp
#define aNSC_set_item_str func_809CAFF4_jp
#define aNSC_set_buy_sum_str func_809CB044_jp
#define aNSC_decide_next_move_act func_809CB118_jp
#define aNSC_set_zone_data func_809CB258_jp
#define aNSC_set_player_angl func_809CB2D4_jp
#define aNSC_get_sell_price func_809CB4AC_jp
#define aNSC_check_item_with_ticket func_809CB6A4_jp
#define aNSC_check_same_month_ticket func_809CB790_jp
#define aNSC_get_msg_no func_809CB7E4_jp
#define aNSC_ChangeMsgData func_809CB844_jp
#define aNSC_set_player_angle func_809CB874_jp
#define aNSC_set_talk_info_show_item func_809CB984_jp
#define aNSC_set_talk_info_show_cloth func_809CB9C4_jp
#define aNSC_message_ctrl func_809CBAD4_jp
#define aNSC_say_hello_approach func_809CC2CC_jp
#define aNSC_say_hello_end_wait func_809CC30C_jp
#define aNSC_set_talk_info_request_Q_start_wait func_809CC5A8_jp
#define aNSC_request_Q_end_wait func_809CC790_jp
#define aNSC_answer_buy_item func_809CC7E8_jp
#define aNSC_buy_menu_open_wait func_809CC854_jp
#define aNSC_buy_menu_close_wait func_809CC8A0_jp
#define aNSC_sell_check_before func_809CD038_jp
#define aNSC_set_talk_info_goodbye_wait func_809CD7B4_jp
#define aNSC_say_goodbye func_809CD880_jp
#define aNSC_sell_check_before_init func_809CDCC4_jp
#define aNSC_sell_answer0 func_809CD14C_jp
#define aNSC_sell_answer0_init func_809CDCFC_jp
#define aNSC_sell_item_init func_809CDE0C_jp
#define aNSC_init_proc func_809CDFC4_jp
#define aNSC_setupAction func_809CDFF4_jp
#define aNSM_actor_move func_809CE048_jp
#define aNSM_actor_draw func_809CE0FC_jp
extern s32 func_800C165C_jp(void);
extern void func_80064178_jp(Game_Play*, xyz_t*, xyz_t*);
extern u32 func_800C0194_jp(u16);
extern void func_8009DBA4_jp(MessageWindow*, s32);
extern s32 func_8009D274_jp(MessageWindow*);
void func_809CA918_jp(Npc_Shop_Master*,Game_Play*);
void aNSM_search_player2(Npc_Shop_Master*,Game_Play*);
void aNSC_set_buy_sum_str(u16,u32);
s32 aNSC_decide_next_move_act(Npc_Shop_Master*,Game_Play*);
s32 aNSC_message_ctrl(Npc_Shop_Master*,Game_Play*);
void aNSC_sell_item_init(Npc_Shop_Master*,Game_Play*);
void aNSC_setupAction(Npc_Shop_Master*,Game_Play*,s32);
void aNSC_request_show_camera(Game_Play* play, s32 type);
s32 aNSC_check_buy_item_sub(u32* count, u16 item);
void aNSC_setup_ticket_remain(void);
void aNSC_Set_continue_msg_num(MessageWindow* window, Npc_Shop_Master* self, s32 message);
void aNSC_wait(Npc_Shop_Master* self, Game_Play* play);
void aNSC_walk_pl_other_zone(Npc_Shop_Master* self, Game_Play* play);
void aNSC_exit_wait(Npc_Shop_Master* self, Game_Play* play);
void aNSC_sell_item_with_ticket_init(Npc_Shop_Master* self, Game_Play* play);
extern s32 func_8009DBB0_jp(MessageWindow*);
void aNSM_actor_save(Actor* actor, Game_Play* play);
void aNSM_actor_dt(Actor* actor, Game_Play* play);
void aNSM_actor_init(Actor* actor, Game_Play* play);
void aNSC_set_rehouse_order_date(mHm_hs_c*);
void aNSC_set_last_day_str(void);
s32 aNSC_get_msg_no(s32);
void aNSC_sell_answer0_init(Npc_Shop_Master*,Game_Play*);
void aNSC_set_talk_info_start_wait1(Actor* actor);
void aNSC_check_roof_col_order2(Npc_Shop_Master* self, Game_Play* play);
void aNSC_buy_continue_check(Npc_Shop_Master* self, Game_Play* play);
void aNSC_receive_check(Npc_Shop_Master* self, Game_Play* play);
void aNSC_sell_check(Npc_Shop_Master* self, Game_Play* play);
void aNSC_sell_item_with_ticket(Npc_Shop_Master* self, Game_Play* play);
void aNSC_sell_answer1_init(Npc_Shop_Master* self, Game_Play* play);
u8 aNSM_get_next_zone(u8 target, u8 zone);

void aNSM_actor_ct(Actor* actor, Game_Play* play) {
    extern struct struct_809AEFA4 D_809CE154_jp;
    Npc_Shop_Master* self = (Npc_Shop_Master*)actor;
    s32 action;

    common_data.clip.unk_040->unk_C0(actor, play, &D_809CE154_jp);
    self->mainMorphCounter = 0.0f;
    self->offeredItem = 0;
    self->hideFlag = FALSE;
    self->countdown = -1;
    actor->shape.drawShadow = TRUE;
    if (common_data.doorData.fgName == 0xFFFF) {
        self->melody = 0;
        action = 0x22;
    } else {
        action = 0;
    }
    aNSC_setupAction(self, play, action);
}


void aNSM_actor_save(Actor* actor, Game_Play* play) {
    common_data.clip.unk_040->unk_C8(actor, play);
}

void aNSM_actor_dt(Actor* actor, Game_Play* play) {
    common_data.clip.unk_040->unk_C4(actor, play);
}

void aNSM_actor_init(Actor* actor, Game_Play* play) {
    common_data.clip.unk_040->unk_CC(actor, play);
}

s32 func_809CA864_jp(xyz_t position) {
    s32 zone;

    if (position.x < 120.0f) {
        if (position.z < 180.0f) {
            zone = 1;
        } else {
            zone = 2;
        }
    } else if (position.z < 160.0f) {
        zone = 0;
    } else {
        zone = 3;
    }
    return zone;
}

u8 aNSM_get_next_zone(u8 target, u8 zone) {
    extern u8 D_809CE170_jp[4][4];

    return D_809CE170_jp[zone][target];
}

void func_809CA918_jp(Npc_Shop_Master* self, Game_Play* play) {
    if (get_player_actor_withoutCheck(play) != NULL) {
        s16 delta = self->actor.shape.rot.y - self->playerAngle;

        if ((delta >= 0 ? delta : -delta) > 0x4000) {
            aNSC_setupAction(self, play, 0x27);
        } else {
            chase_angle(&self->actor.shape.rot.y, self->playerAngle, 0x800);
            self->actor.world.rot.y = self->actor.shape.rot.y;
        }
    }
}

void aNSM_search_player2(Npc_Shop_Master* self, Game_Play* play) {
    extern f32 D_FLT_809CE180_jp[4];
    extern f32 D_FLT_809CE190_jp[4];
    Actor* player = (Actor*)get_player_actor_withoutCheck(play);
    s32 nextZone;
    f32 dx;
    f32 dz;

    if (player != NULL) {
        nextZone = self->nextZone;
        dx = D_FLT_809CE180_jp[nextZone] - self->actor.world.pos.x;
        dz = D_FLT_809CE190_jp[nextZone] - self->actor.world.pos.z;
        chase_angle(&self->actor.shape.rot.y, atans_table(dz, dx), 0x800);
        self->actor.world.rot.y = self->actor.shape.rot.y;

        if (dx * dx + dz * dz < 200.0f) {
            self->nextZone = aNSM_get_next_zone(self->playerZone, self->zone);
        }
    }
}

s32 func_809CAA74_jp(Npc_Shop_Master* self, Actor* player) {
    s32 result = FALSE;

    if (player->world.pos.z > 280.0f && self->zone == 3) {
        result = TRUE;
    }
    return result;
}

void aNSC_set_animation(Npc_Shop_Master* self, s32 action) {
    extern s32 D_809CE1A0_jp[][2];
    s32* entry = D_809CE1A0_jp[action];

    common_data.clip.unk_040->animation_init_proc(&self->actor, entry[0], entry[1]);
}

void aNSC_BGcheck(Actor* actor) {
    mCoBG_BgCheckControll(NULL, actor, 8.0f, 0.0f, TRUE, FALSE, FALSE);
}

void aNSC_calc_talk_start_tim(Npc_Shop_Master* self) {
    s32 count = self->countdown;

    if (count < 0) {
        count = 90;
    } else if (count != 0) {
        count--;
    }
    self->countdown = count;
}

void aNSC_request_show_camera(Game_Play* play, s32 type) {
    extern xyz_t D_809CE638_jp[2][2];
    extern xyz_t D_809CE668_jp[2][2];
    s32 level = func_800C165C_jp();
    s32 idx = level == 3;

    func_80064178_jp(play, &D_809CE638_jp[idx][type], &D_809CE668_jp[idx][type]);
}

void aNSC_Set_ListenAble(Npc_Shop_Master* self) {
    extern void func_8009D1A8_jp(Actor*);

    func_8009D1A8_jp(&self->actor);
    mDemo_Set_ListenAble();
}

void aNSC_set_sell_camera(Npc_Shop_Master* self, Game_Play* play) {
    extern void func_80061280_jp(Game_Play*, struct Player*, xyz_t*, s32);
    xyz_t position;
    struct Player* player = get_player_actor_withoutCheck(play);

    mFI_UtNum2CenterWpos(&position, self->destinationTileX, self->destinationTileZ);
    position.y = mCoBG_GetBgY_OnlyCenter_FromWpos2(position, -40.0f);
    func_80061280_jp(play, player, &position, 5);
}

void aNSC_sell_camera(Npc_Shop_Master* self, Game_Play* play) {
    Npc_Shop_Master* actor = self;
    s32 action = actor->action;
    if (action >= 0x17 && action <= 0x21) {
        u16 item = actor->offeredItem;
        switch ((item & 0xF000) >> 12) {
            case 1:
                aNSC_set_sell_camera(actor, play);
                break;

            case 2:
                switch ((item & 0xF00) >> 8) {
                    case 2:
                        if (item >= 0x2204 &&
                            item < 0x2224) {
                            break;
                        }
                        return;
                    case 4:
                        break;
                    default:
                        return;
                }
                aNSC_set_sell_camera(actor, play);
                break;
        }
    }
}

void aNSC_talk_demo_proc(Actor* actor) {
    if (mDemo_Check(DEMO_TYPE_SPEAK, actor) == TRUE || mDemo_Check(DEMO_TYPE_TALK, actor) == TRUE) {
        common_data.clip.unk_040->unk_100(actor);
    }
}

void aNSC_set_stop_spd(Npc_Shop_Master* self) {
    self->actor.speed = 0.0f;
    self->movementTuning.x = 0.0f;
    self->movementTuning.y = 0.0f;
    self->movementTuning.z = 0.0f;
}

void aNSC_set_walk_spd(Npc_Shop_Master* self) {
    self->movementTuning.x = 1.0f;
    self->movementTuning.y = 0.1f;
    self->movementTuning.z = 0.2f;
}

void aNSC_set_run_spd(Npc_Shop_Master* self) {
    self->movementTuning.x = 4.0f;
    self->movementTuning.y = 0.4f;
    self->movementTuning.z = 0.8f;
}

void aNSC_set_rehouse_order_date(mHm_hs_c* home) {
    home->renovationYear = common_data.time.rtcTime.year;
    home->renovationMonth = common_data.time.rtcTime.month;
    home->renovationDay = common_data.time.rtcTime.day;
}

#define aNSC_getP_free_ftr_order func_809CAE30_jp

ShopCatalogOrder* aNSC_getP_free_ftr_order(void) {
    ShopCatalogOrder* order = (ShopCatalogOrder*)common_data.privateInfo->unk_A94;
    s32 i;
    for (i = 0; i < 5; i++, order++) {
        if (order->item == 0) {
            return order;
        }
    }
    return NULL;
}

#define aNSC_set_ftr_order func_809CAEBC_jp

void aNSC_set_ftr_order(Npc_Shop_Master* self) {
    ShopCatalogOrder* order = aNSC_getP_free_ftr_order();
    order->item = self->orderItem;
    order->shopLevel = SHOP_NATIVE.shopInfo.level;
}

void aNSC_set_last_day_str(void) {
    char daysText[2];
    lbRTC_day_t days = lbRTC_GetDaysByMonth(common_data.time.rtcTime.year, common_data.time.rtcTime.month);

    mFont_UnintToString(daysText, days, sizeof(daysText), TRUE, FALSE);
    mMsg_Set_free_str(mMsg_Get_base_window_p(), 5, daysText, sizeof(daysText));
}

void aNSC_set_value_str(u32 value, s32 slot) {
    char text[10];

    mFont_UnintToString(text, value, sizeof(text), TRUE, FALSE);
    mMsg_Set_free_str(mMsg_Get_base_window_p(), slot, text, sizeof(text));
}

void aNSC_set_item_name_str(u16 item, s32 slot) {
    char name[10];

    mIN_copy_name_str(name, item);
    mMsg_Set_item_str(mMsg_Get_base_window_p(), slot, name, sizeof(name));
}

void aNSC_set_item_str(Npc_Shop_Master* actor) {
    Npc_Shop_Master* self = actor;
    u16 item = self->offeredItem;
    u32 value;

    aNSC_set_item_name_str(item, 0);
    value = func_800C0194_jp(item);
    aNSC_set_value_str(value, 4);
    self->itemPrice = value;
}

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/actors/ovl_Npc_Shop_Master/ac_npc_shop_master/func_809CB044_jp.s")

s32 aNSC_decide_next_move_act(Npc_Shop_Master* self,
                              Game_Play* play) {
    s32 result;
    Actor* player;

    if ((u8)self->unk_8BC[0x3C] & 2) {
        result = 0x22;
    } else {
        player = (Actor*)get_player_actor_withoutCheck(play);

        if (player == NULL) {
            result = self->action;
        } else if (func_809CAA74_jp(self, player) == TRUE) {
            result = 0x22;
        } else {
            f32 distance = self->actor.xzDistToPlayer;

            if (distance < 60.0f ||
                self->countdown == 0) {
                result = 0x22;
            } else {
                u8 playerZone = self->playerZone;
                u8 zone = self->zone;

                if (playerZone != zone) {
                    if (self->action != 0x24 &&
                        self->action != 0x26) {
                        self->nextZone =
                            aNSM_get_next_zone(playerZone, zone);
                    }

                    if (distance < 90.0f) {
                        result = 0x24;
                    } else {
                        result = 0x26;
                    }
                } else {
                    self->nextZone = zone;

                    if (distance < 90.0f) {
                        result = 0x23;
                    } else {
                        result = 0x25;
                    }
                }
            }
        }
    }

    return result;
}

void aNSC_set_zone_data(Npc_Shop_Master* self, Actor* player) {
    extern s32 func_809CA864_jp(xyz_t position);
    Actor* actor = &self->actor;

    self->zone = func_809CA864_jp(actor->world.pos);
    if (player != NULL) {
        self->playerZone = func_809CA864_jp(player->world.pos);
    }
}

void aNSC_set_player_angl(Npc_Shop_Master* self) {
    self->playerAngle = self->actor.yawTowardsPlayer;
}

#define aNSC_money_check func_809CB2E4_jp

s32 aNSC_money_check(u32 price) {
    extern u16 D_809CE6C8_jp[];
    extern u32 D_809CE6B8_jp[];
    u32 wallet = common_data.privateInfo->inventory.wallet;
    s32 result = FALSE;
    s32 i;
    if (wallet < price) {
        for (i = 0; i < 4; i++) {
            wallet += mPr_GetPossessionItemSumWithCond(common_data.privateInfo, D_809CE6C8_jp[i], 0) * D_809CE6B8_jp[i];
            if (wallet >= price) {
                result = TRUE;
                break;
            }
        }
    } else {
        result = TRUE;
    }
    return result;
}

u32 func_809CB3B4_jp(u32 wallet, u32 price) {
    extern u16 D_809CE6C8_jp[];
    extern u32 D_809CE6B8_jp[];
    s32 i;
    for (i = 0; i < 4; i++) {
        s32 count = mPr_GetPossessionItemSumWithCond(common_data.privateInfo, D_809CE6C8_jp[i], 0);
        if (count != 0) {
            do {
                s32 slot = mPr_GetPossessionItemIdxWithCond(common_data.privateInfo, D_809CE6C8_jp[i], 0);
                mPr_SetPossessionItem(common_data.privateInfo, slot, 0, 0);
                wallet += D_809CE6B8_jp[i];
                count--;
                if (wallet >= price) {
                    return wallet - price;
                }
            } while (count != 0);
        }
    }
    return 0;
}

void aNSC_get_sell_price(u32 price) {
    extern u32 func_809CB3B4_jp(u32 total, u32 price);
    u32 wallet = common_data.privateInfo->inventory.wallet;

    if (wallet < price) {
        wallet = func_809CB3B4_jp(wallet, price);
    } else {
        wallet -= price;
    }
    common_data.privateInfo->inventory.wallet = wallet;
}

s32 aNSC_check_buy_item_sub(u32* count, u16 item) {
    u16* pocket = common_data.privateInfo->inventory.pockets;
    s32 result = 0;
    s32 i;

    for (i = 0; i < mPr_POCKETS_SLOT_COUNT; i++) {
        if (*pocket == item) {
            u32 cond = mPr_GET_ITEM_COND(common_data.privateInfo->inventory.item_conditions, i);
            if (!(cond & mPr_ITEM_COND_QUEST) && !(cond & mPr_ITEM_COND_PRESENT)) {
                (*count)++;
            }
        }
        pocket++;
    }

    if (*count > 1) {
        aNSC_set_buy_sum_str(item, *count);
        result = 5;
    }
    return result;
}

s32 aNSC_check_buy_item(Npc_Shop_Master* self,
                        Game_Play* play, u16 item) {
    s32 result;
    u32 count = 0;

    if (mPr_GET_ITEM_COND(
            common_data.privateInfo->inventory.item_conditions,
            play->submenu.unk_DF) & 2) {
        result = 3;
    } else if (((item & 0xF000) >> 12) == 2 &&
               ((item & 0x0F00) >> 8) == 0xF) {
        if (item == 0x2F03) {
            count = 1;
            result = 4;
        } else if (common_data.time.rtcTime.weekday == 0) {
            result = 2;
        } else {
            result = aNSC_check_buy_item_sub(&count, item);
        }
    } else if (func_800C0194_jp(item) / 4 == 0) {
        count = 1;
        result = 4;
    } else {
        result = aNSC_check_buy_item_sub(&count, item);
    }

    self->counter = count;
    return result;
}

s32 aNSC_check_item_with_ticket(u16 item) {
    s32 result = FALSE;
    switch ((item & 0xF000) >> 12) {
        case 1:
            result = TRUE;
            break;
        case 2:
            switch ((item & 0xF00) >> 8) {
                case 4:
                case 6:
                case 7:
                    result = TRUE;
                    break;
                case 2:
                    if (item != 0x2200 && item != 0x2201 && item != 0x2202 && item != 0x2203) {
                        result = TRUE;
                    }
                    break;
            }
            break;
    }
    return result;
}

void aNSC_setup_ticket_remain(void) {
    s32 tickets = common_data.privateInfo->inventory.lotto_ticket_mail_storage;

    if (common_data.time.rtcTime.month != common_data.privateInfo->inventory.lotto_ticket_expiry_month) {
        tickets = 0;
        common_data.privateInfo->inventory.lotto_ticket_expiry_month = common_data.time.rtcTime.month;
    }
    tickets++;
    if (tickets > 255) {
        tickets = 255;
    }
    common_data.privateInfo->inventory.lotto_ticket_mail_storage = tickets;
}

s32 aNSC_check_same_month_ticket(u16 item) {
    extern s32 func_800B37AC_jp(u16*);
    UNUSED u32 pad;
    s32 result = FALSE;
    s32 slot = func_800B37AC_jp(&item);

    if (slot != -1) {
        mPr_SetPossessionItem(common_data.privateInfo, slot, item, mPr_ITEM_COND_NORMAL);
        result = TRUE;
    }
    return result;
}

s32 aNSC_get_msg_no(s32 message) {
    if (message < 0) {
        message = 0x82A;
    } else if (message >= 100) {
        message += 0x2BAF;
    } else {
        message += 0x107B;
    }
    return message;
}

void aNSC_Set_continue_msg_num(MessageWindow* window, Npc_Shop_Master* self, s32 message) {
    func_8009DBA4_jp(window, message);
    self->msgNo = message;
}

void aNSC_ChangeMsgData(MessageWindow* window, Npc_Shop_Master* self, s32 choice) {
    extern s32 func_8009E658_jp(MessageWindow*, s32);

    func_8009E658_jp(window, choice);
    self->msgNo = choice;
}

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/actors/ovl_Npc_Shop_Master/ac_npc_shop_master/func_809CB874_jp.s")

void aNSC_set_talk_info_show_item(Npc_Shop_Master* self) {
    extern void aNSC_set_item_str(Npc_Shop_Master* self);
    extern void aNSC_set_player_angle(void);
    extern s32 aNSC_get_msg_no(s32 message);

    aNSC_set_item_str(self);
    aNSC_set_player_angle();
    mDemo_Set_camera(1);
    mDemo_Set_msg_num(aNSC_get_msg_no(40));
}

void aNSC_set_talk_info_show_cloth(Npc_Shop_Master* self) {
    extern void aNSC_set_item_str(Npc_Shop_Master* self);
    extern void aNSC_set_player_angle(void);
    extern s32 aNSC_get_msg_no(s32 message);

    aNSC_set_item_str(self);
    aNSC_set_player_angle();
    mDemo_Set_camera(12);
    mDemo_Set_msg_num(aNSC_get_msg_no(18));
}

void aNSC_set_talk_info_sell_item(Npc_Shop_Master* self) {
    extern void aNSC_set_item_str(Npc_Shop_Master*);
    extern void aNSC_set_player_angle(void);
    s32 msgNo = 0x1E;
    u16 item = self->offeredItem;
    u8 camera;

    aNSC_set_item_str(self);
    aNSC_set_player_angle();

    if (((item & 0xF000) >> 12) == 1 ||
        (item >= 0x2204 && item < 0x2224)) {
        camera = 12;
    } else {
        camera = 1;
    }

    mDemo_Set_camera(camera);
    mDemo_Set_msg_num(aNSC_get_msg_no(msgNo));
}

void func_809CBA7C_jp(Npc_Shop_Master* unused) {
    extern s32 aNSC_get_msg_no(s32 message);

    mDemo_Set_msg_num(aNSC_get_msg_no(23));
}

void func_809CBAA8_jp(Npc_Shop_Master* unused) {
    extern s32 aNSC_get_msg_no(s32 message);

    mDemo_Set_msg_num(aNSC_get_msg_no(17));
}

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/actors/ovl_Npc_Shop_Master/ac_npc_shop_master/func_809CBAD4_jp.s")

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/actors/ovl_Npc_Shop_Master/ac_npc_shop_master/func_809CBDF4_jp.s")

void aNSC_set_talk_info_start_wait1(Actor* actor) {
    extern s32 D_809CE6E8_jp[];
    mDemo_Set_msg_num(aNSC_get_msg_no(D_809CE6E8_jp[common_data.save.homes[mHS_get_arrange_idx(common_data.playerNumber)].unk_022.unk_22_0]));
}

#define aNSC_set_talk_info_start_wait func_809CC0C0_jp

void aNSC_set_talk_info_start_wait(Actor* actor) {
    Npc_Shop_Master* self = (Npc_Shop_Master*)actor;
    s32 msg;
    if (func_8007D318_jp(0) == TRUE) {
        if (actor->fgName == 0xD00B) {
            msg = 0x10;
        } else {
            msg = 0x25;
        }
    } else {
        msg = 0x16;
    }
    mDemo_Set_msg_num(aNSC_get_msg_no(msg));
    self->nextAction = 1;
}

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/actors/ovl_Npc_Shop_Master/ac_npc_shop_master/func_809CC12C_jp.s")

void aNSC_say_hello_approach(Npc_Shop_Master* self, Game_Play* play) {
    extern void aNSC_setupAction(Npc_Shop_Master*, Game_Play*, s32);

    if (self->actor.world.pos.z > 260.0f) {
        self->actor.world.pos.z = 260.0f;
        aNSC_setupAction(self, play, 0x2);
    }
}

void aNSC_say_hello_end_wait(Npc_Shop_Master* self, Game_Play* play) {
    extern void aNSC_setupAction(Npc_Shop_Master*, Game_Play*, s32);

    if (!mDemo_Check(8, &self->actor) && !mDemo_Check(7, &self->actor)) {
        self->melody = 0;
        aNSC_setupAction(self, play, 0x22);
    }
}

void aNSC_check_roof_col_order(Npc_Shop_Master* self,
                               Game_Play* play) {
    extern s32 func_8009E908_jp(MessageWindow*);
    s32 order = mDemo_Get_OrderValue(4, 9);

    if (self->actor.world.pos.z > 260.0f) {
        self->actor.world.pos.z = 260.0f;
        aNSC_set_stop_spd(self);
        common_data.clip.unk_040->animation_init_proc(
            &self->actor, 5, 1);
    }

    if (order != 0 &&
        func_8009E908_jp(mMsg_Get_base_window_p()) == TRUE) {
        mHm_hs_c* home =
            &common_data.save.homes[
                mHS_get_arrange_idx(common_data.playerNumber)];
        s32 action;
        s32 choice =
            mChoice_Get_ChoseNum(mChoice_Get_base_window_p());

        switch (choice) {
            case 0:
            case 1:
            case 2:
                home->nextOutlookColor = choice;
                action = 2;
                aNSC_set_rehouse_order_date(home);
                break;

            default:
                action = 5;
                break;
        }

        mDemo_Set_OrderValue(4, 9, 0);
        aNSC_setupAction(self, play, action);
    }
}

void aNSC_check_roof_col_order2(Npc_Shop_Master* self, Game_Play* play) {
    if (func_8009E908_jp(mMsg_Get_base_window_p()) == TRUE) {
        mHm_hs_c* home = &common_data.save.homes[mHS_get_arrange_idx(common_data.playerNumber)];
        s32 action;
        s32 choice = mChoice_Get_ChoseNum(mChoice_Get_base_window_p());
        s32 order = mDemo_Get_OrderValue(4, 9);
        switch (choice) {
            case 0:
            case 1:
            case 2:
                home->nextOutlookColor = order * 3 + choice;
                action = 2;
                aNSC_set_rehouse_order_date(home);
                break;
            default:
                action = 5;
                break;
        }
        mDemo_Set_OrderValue(4, 9, 0);
        aNSC_setupAction(self, play, action);
    }
}

void aNSC_set_talk_info_request_Q_start_wait(Actor* actor) {
    mDemo_Set_msg_num(aNSC_get_msg_no(0x17));
    mDemo_Set_talk_turn(0);
}

/* GameCube aNSC_request_Q_start_wait. */
void func_809CC5DC_jp(Npc_Shop_Master* self, Game_Play* play) {
    Actor* actor = &self->actor;
    if (mDemo_Check(DEMO_TYPE_TALK, actor) == TRUE) {
        if (!mDemo_Check_ListenAble()) {
            aNSC_Set_ListenAble(self);
            aNSC_setupAction(self, play, 7);
        }
    } else {
        mDemo_Request(DEMO_TYPE_TALK, actor, aNSC_set_talk_info_request_Q_start_wait);
    }
}

void aNSC_request_Q_answer_wait(
    Npc_Shop_Master* self, Game_Play* play) {
    extern s32 func_8009E908_jp(MessageWindow*);
    extern u16 func_80096B2C_jp(void);
    extern s32 D_809CE6F0_jp[6];
    extern s32 D_809CE708_jp[6];

    s32 order = mDemo_Get_OrderValue(4, 9);
    MessageWindow* window = mMsg_Get_base_window_p();

    if (order != 0) {
        if (func_8009E908_jp(window) == TRUE) {
            s32 next;

            switch (mChoice_Get_ChoseNum(
                        mChoice_Get_base_window_p())) {
                case 0:
                    if (common_data.time.rtcTime.weekday == 0) {
                        next = 0;
                    } else {
                        aNSC_set_value_str(
                            func_80096B2C_jp(), 1);
                        next = 1;
                    }
                    break;

                case 1:
                    next = 2;
                    break;

                case 2:
                    if (aNSC_getP_free_ftr_order() == NULL) {
                        next = 3;
                    } else {
                        next = 4;
                    }
                    break;

                default:
                    next = 5;
                    break;
            }

            mDemo_Set_OrderValue(4, 9, 0);
            aNSC_Set_continue_msg_num(
                window, self,
                aNSC_get_msg_no(D_809CE6F0_jp[next]));
            aNSC_setupAction(
                self, play, D_809CE708_jp[next]);
        }
    }
}

void aNSC_request_Q_end_wait(Npc_Shop_Master* self, Game_Play* play) {
    extern void aNSC_setupAction(Npc_Shop_Master*, Game_Play*, s32);

    if (!mDemo_Check(8, &self->actor) && !mDemo_Check(7, &self->actor)) {
        self->offeredItem = 0;
        aNSC_setupAction(self, play, 0x22);
    }
}

void aNSC_answer_buy_item(Npc_Shop_Master* self, Game_Play* play) {
    extern void aNSC_setupAction(Npc_Shop_Master*, Game_Play*, s32);

    extern s32 func_8009E908_jp(MessageWindow*);

    if (mDemo_Get_OrderValue(4, 9) != 0 && func_8009E908_jp(mMsg_Get_base_window_p())) {
        mDemo_Set_OrderValue(4, 9, 0);
        aNSC_setupAction(self, play, self->action + 1);
    }
}

void aNSC_buy_menu_open_wait(Npc_Shop_Master* self, Game_Play* play) {
    extern void aNSC_setupAction(Npc_Shop_Master*, Game_Play*, s32);

    extern s32 func_8009D274_jp(MessageWindow*);

    if (func_8009D274_jp(mMsg_Get_base_window_p()) == TRUE) {
        aNSC_setupAction(self, play, self->action + 1);
    }
}

void aNSC_buy_menu_close_wait(Npc_Shop_Master* self, Game_Play* play) {
    extern void aNSC_setupAction(Npc_Shop_Master*, Game_Play*, s32);

    if (play->submenu.unk_DC == FALSE) {
        aNSC_setupAction(self, play, self->action + 1);
    }
}

void aNSC_msg_win_open_wait(Npc_Shop_Master* self,
                            Game_Play* play) {
    MessageWindow* window = mMsg_Get_base_window_p();

    if (mMsg_Check_not_series_main_wait(window) == TRUE) {
        s32 action;
        Submenu* submenu = &play->submenu;
        u16 item = submenu->unk_E0;
        s32 message;

        if (item == 0) {
            action = 1;
        } else {
            action = aNSC_check_buy_item(self, play, item);
        }

        if (action == 5) {
            message = 0x108A;
        } else {
            message = aNSC_get_msg_no(D_809CE720_jp[action]);
        }

        aNSC_Set_continue_msg_num(window, self, message);
        func_8009E9C0_jp(window);
        aNSC_setupAction(self, play, D_809CE734_jp[action]);
    }
}

void aNSC_buy_sum_check(Npc_Shop_Master* self, Game_Play* play) {
    if (mDemo_Get_OrderValue(4, 9)) {
        Choice* window;
        s32 result = -1;
        s32 choice;
        window = mChoice_Get_base_window_p();
        choice = mChoice_Get_ChoseNum(window);

        switch (choice) {
            case 0:
                result = 0;
                break;

            case 1:
                self->counter = 1;
                result = 1;
                break;
        }

        if (result != -1) {
            mDemo_Set_OrderValue(4, 9, 0);
            aNSC_setupAction(self, play, 0xE);
        }
    }
}

#define aNSC_buy_check func_809CCA34_jp
#define mSP_PlusSales func_800C1498_jp
void aNSC_buy_check(Npc_Shop_Master* self, Game_Play* play) {
    extern void mSP_PlusSales(u32);
    extern s32 func_8009E908_jp(MessageWindow*);
    extern void func_8009E9C0_jp(MessageWindow*);
    extern s32 D_809CE74C_jp[3];
    extern s32 D_809CE758_jp[3];
    extern u16 D_809CE764_jp[2];

    MessageWindow* window = mMsg_Get_base_window_p();
    s32 message = aNSC_get_msg_no(0x1B);
    s32 next;

    if (func_8009DBB0_jp(window) == message) {
        if (func_8009E908_jp(window)) {
            next = -1;

            switch (mChoice_Get_ChoseNum(mChoice_Get_base_window_p())) {
                case 0: {
                    u32 bells = common_data.privateInfo->inventory.wallet;

                    next = 1;
                    bells += self->money;
                    mSP_PlusSales(self->money / 2);

                    if (self->counter == 1) {
                        if (bells >= 50000) {
                            bells -= 30000;
                            next = 0;
                        }
                        mPr_SetPossessionItem(common_data.privateInfo, play->submenu.unk_DF, D_809CE764_jp[next], 0);
                    } else {
                        u32 counter = self->counter;
                        PrivateInfo* priv = common_data.privateInfo;
                        u16 item = priv->inventory.pockets[play->submenu.unk_DF];
                        for (; counter != 0; counter--) {
                            s32 exchange;
                            s32 slot;

                            if (bells >= 50000) {
                                bells -= 30000;
                                exchange = 0;
                                next = 0;
                            } else {
                                exchange = 1;
                            }
                            slot = mPr_GetPossessionItemIdxWithCond(priv, item, 0);
                            mPr_SetPossessionItem(priv, slot, D_809CE764_jp[exchange], 0);
                        }
                    }
                    {
                        PrivateInfo* priv = common_data.privateInfo;
                        priv->inventory.wallet = bells;
                    }
                    break;
                }
                case 1:
                    next = 2;
                    break;
            }
            if (next != -1) {
                func_8009E9C0_jp(window);
                aNSC_Set_continue_msg_num(window, self, aNSC_get_msg_no(D_809CE74C_jp[next]));
                aNSC_setupAction(self, play, D_809CE758_jp[next]);
            }
        }
    }
}

void func_809CCC5C_jp(Npc_Shop_Master* self, Game_Play* play) {
    extern void aNSC_setupAction(Npc_Shop_Master*, Game_Play*, s32);

    extern s32 func_8009E908_jp(MessageWindow*);

    s32 order = mDemo_Get_OrderValue(4, 9);
    MessageWindow* window = mMsg_Get_base_window_p();

    if (order != 0 && func_8009E908_jp(window) == TRUE) {
        mDemo_Set_OrderValue(4, 9, 0);
        aNSC_setupAction(self, play, 0x10);
    }
}

void aNSC_buy_continue_check(Npc_Shop_Master* self, Game_Play* play) {
    extern s32 D_809CE768_jp[];
    MessageWindow* window = mMsg_Get_base_window_p();
    s32 msgA = aNSC_get_msg_no(0x1C);
    s32 msgB = aNSC_get_msg_no(0x1D);
    s32 message = func_8009DBB0_jp(window);

    if (message == msgA || message == msgB) {
        if (func_8009E908_jp(window)) {
            s32 result = -1;
            switch (mChoice_Get_ChoseNum(mChoice_Get_base_window_p())) {
                case 0:
                    result = 0;
                    break;
                case 1:
                    aNSC_Set_continue_msg_num(window, self, aNSC_get_msg_no(0x15));
                    result = 1;
                    break;
            }
            if (result != -1) {
                aNSC_setupAction(self, play, D_809CE768_jp[result]);
            }
        }
    }
}

void aNSC_receive_check(Npc_Shop_Master* self, Game_Play* play) {
    MessageWindow* window = mMsg_Get_base_window_p();
    if (func_8009DBB0_jp(window) == self->msgNo) {
        if (func_8009E908_jp(window)) {
            if (mChoice_Get_ChoseNum(mChoice_Get_base_window_p()) == 0) {
                mPr_SetPossessionItem(common_data.privateInfo, play->submenu.unk_DF, 0, 0);
            }
            aNSC_setupAction(self, play, 7);
        }
    }
}

#define aNSC_msg_win_open_wait2 func_809CCE4C_jp
extern s32 D_809CE770_jp[3], D_809CE77C_jp[3];
void aNSC_msg_win_open_wait2(Npc_Shop_Master* self, Game_Play* play) {
    MessageWindow* window = mMsg_Get_base_window_p();

    if (mMsg_Check_not_series_main_wait(window) == TRUE) {
        Submenu* submenu = &play->submenu;
        u16 item = submenu->unk_E0;
        s32 action;

        if (item == 0) {
            action = 0;
        } else {
            action = submenu->unk_DF != 0 ? 2 : 1;
            aNSC_set_item_name_str(item, 1);
            self->orderItem = item;
        }

        aNSC_ChangeMsgData(window, self,
                           aNSC_get_msg_no(D_809CE770_jp[action]));
        func_8009E9C0_jp(window);
        aNSC_setupAction(self, play, D_809CE77C_jp[action]);
    }
}


#define aNSC_order_check func_809CCF28_jp

void aNSC_order_check(Npc_Shop_Master* self, Game_Play* play) {
    extern void func_800C1498_jp(u32);
    extern void func_8009E9C0_jp(MessageWindow*);
    MessageWindow* window = mMsg_Get_base_window_p();
    if (func_8009DBB0_jp(window) == self->msgNo) {
        if (func_8009E908_jp(window)) {
            s32 result = -1;
            u32 price;
            switch (mChoice_Get_ChoseNum(mChoice_Get_base_window_p())) {
                case 0:
                    price = func_800C0194_jp(self->orderItem);
                    if (!aNSC_money_check(price)) {
                        result = 0x30;
                    } else {
                        result = 0x2F;
                        aNSC_set_ftr_order(self);
                        aNSC_get_sell_price(price);
                        func_800C1498_jp(price);
                    }
                    break;
                case 1:
                    result = 0x2E;
                    break;
            }
            if (result != -1) {
                func_8009E9C0_jp(window);
                aNSC_Set_continue_msg_num(window, self, aNSC_get_msg_no(result));
                aNSC_setupAction(self, play, 7);
            }
        }
    }
}

void aNSC_sell_check_before(Npc_Shop_Master* self, Game_Play* play) {
    extern void aNSC_setupAction(Npc_Shop_Master*, Game_Play*, s32);

    if (mDemo_Get_OrderValue(4, 9) != 0) {
        mDemo_Set_OrderValue(4, 9, 0);
        aNSC_setupAction(self, play, 0x18);
    }
}

void aNSC_sell_check(Npc_Shop_Master* self, Game_Play* play) {
    if (func_8009E908_jp(mMsg_Get_base_window_p())) {
        s32 action = -1;
        switch (mChoice_Get_ChoseNum(mChoice_Get_base_window_p())) {
            case 0:
                action = 0x19;
                break;
            case 1:
                action = 0x1A;
                break;
        }
        if (action != -1) {
            if (self->isSelling == TRUE && ((self->offeredItem & 0xF00) >> 8) == 4) {
                self->nextAction = action;
                action = 0x20;
                self->changeCloth = self->playerCloth;
            }
            aNSC_setupAction(self, play, action);
        }
    }
}

extern s32 func_8009E94C_jp(MessageWindow*);
extern s32 D_809CE7AC_jp[];
extern s32 D_809CE788_jp[];

void aNSC_sell_answer0(Npc_Shop_Master* self, Game_Play* play) {
    s32 order = mDemo_Get_OrderValue(4, 9);
    if (order) {
        MessageWindow* window = mMsg_Get_base_window_p();

        if (func_8009E94C_jp(window) == TRUE) {
            s32 next = 0;

            if (!aNSC_money_check(self->itemPrice)) {
                next = 3;
            } else {
                s32 slot = mPr_GetPossessionItemIdx(
                    common_data.privateInfo, 0);
                if (slot == -1) {
                    next = 4;
                } else {
                    u16 item = self->offeredItem;
                    mPr_SetPossessionItem(common_data.privateInfo,
                                          slot, item, 0);
                    if (aNSC_check_item_with_ticket(item) == TRUE) {
                        u16 ticket = common_data.time.rtcTime.month * 8
                                     + 0x2BF8;
                        if (aNSC_check_same_month_ticket(ticket) == TRUE) {
                            next = 1;
                        } else {
                            aNSC_setup_ticket_remain();
                            next = 2;
                        }
                    } else {
                        switch (item) {
                            case 0x2200: next = 5; break;
                            case 0x2201: next = 6; break;
                            case 0x2202: next = 7; break;
                            case 0x2203: next = 8; break;
                        }
                    }
                }
            }
            aNSC_Set_continue_msg_num(window, self,
                aNSC_get_msg_no(D_809CE7AC_jp[next]));
            mDemo_Set_OrderValue(4, 9, 0);
            aNSC_setupAction(self, play, D_809CE788_jp[next]);
        }
    }
}

void aNSC_sell_item_with_ticket(Npc_Shop_Master* self, Game_Play* play) {
    s32 order = mDemo_Get_OrderValue(4, 9);
    MessageWindow* window = mMsg_Get_base_window_p();
    if (order && func_8009E908_jp(window)) {
        aNSC_set_last_day_str();
        aNSC_Set_continue_msg_num(window, self, aNSC_get_msg_no((s32)(fqrand() * 3.0f) + 0x35));
        mDemo_Set_OrderValue(4, 9, 0);
        aNSC_setupAction(self, play, 8);
    }
}

void aNSC_show_item_check(Npc_Shop_Master* self, Game_Play* play) {
    extern s32 func_8009E908_jp(MessageWindow*);
    extern void func_8009E9C0_jp(MessageWindow*);
    MessageWindow* window = mMsg_Get_base_window_p();

    if (func_8009E908_jp(window)) {
        u16 item = self->offeredItem;
        s32 action = 0x17;
        s32 message = -1;

        switch (mChoice_Get_ChoseNum(mChoice_Get_base_window_p())) {
            case 0:
                switch ((item & 0xF00) >> 8) {
                    case 7:
                        common_data.clip.unk_070->changeWall(item);
                        message = 0x29;
                        aNSC_request_show_camera(play, 0);
                        break;

                    case 6:
                        common_data.clip.unk_070->changeCarpet(item);
                        message = 0x29;
                        aNSC_request_show_camera(play, 1);
                        break;

                    default:
                        common_data.clip.unk_060->changeToNaked(
                            self->destinationTileX,
                            self->destinationTileZ);
                        action = 0x20;
                        message = 0x13;
                        self->nextAction = 0x17;
                        self->playerCloth = common_data.privateInfo->cloth.item;
                        self->changeCloth = self->offeredItem;
                        break;
                }
                self->isSelling = TRUE;
                break;

            case 1:
                switch ((item & 0xF00) >> 8) {
                    case 6:
                    case 7:
                        message = 0x2A;
                        break;

                    default:
                        message = 0x14;
                        break;
                }
                break;

            case 2:
                action = 0x1A;
                message = 0x1F;
                break;
        }

        if (message != -1) {
            aNSC_Set_continue_msg_num(
                window, self, aNSC_get_msg_no(message));
            func_8009E9C0_jp(window);
            aNSC_setupAction(self, play, action);
        }
    }
}

/* GameCube aNSC_chg_cloth_start_wait; original native change request. */
void func_809CD580_jp(Npc_Shop_Master* self, Game_Play* play) {
    extern s32 func_800B2B60_jp(Game_Play*, u16, s32);
    s32 changing = mPlib_get_player_actor_main_index(play) == 0x63;

    if (changing != FALSE) {
        aNSC_setupAction(self, play, 0x21);
    } else {
        func_800B2B60_jp(play, self->changeCloth, TRUE);
    }
}

#define aNSC_chg_cloth_end_wait func_809CD5E8_jp

void aNSC_chg_cloth_end_wait(Npc_Shop_Master* self, Game_Play* play) {
    extern void func_8009E9F8_jp(MessageWindow*);
    s32 changing = mPlib_get_player_actor_main_index(play) == 0x63;
    if (changing == FALSE) {
        func_8009E9F8_jp(mMsg_Get_base_window_p());
        aNSC_setupAction(self, play, self->nextAction);
    }
}

void aNSC_wait(Npc_Shop_Master* self, Game_Play* play) {
    if (aNSC_message_ctrl(self, play) != TRUE) {
        s32 action = aNSC_decide_next_move_act(self, play);
        if (action != self->action) {
            aNSC_setupAction(self, play, action);
        } else {
            func_809CA918_jp(self, play);
        }
    }
}

void aNSC_walk_pl_other_zone(Npc_Shop_Master* self, Game_Play* play) {
    if (aNSC_message_ctrl(self, play) != TRUE) {
        s32 action = aNSC_decide_next_move_act(self, play);
        if (action != self->action) {
            aNSC_setupAction(self, play, action);
        } else {
            aNSM_search_player2(self, play);
        }
    }
}

void aNSC_turn(Npc_Shop_Master* self, Game_Play* play) {
    Actor* actor = &self->actor;

    if (aNSC_message_ctrl(self, play) != TRUE) {
        if (get_player_actor_withoutCheck(play) != NULL) {
            s16 playerAngle = self->playerAngle;

            chase_angle(&actor->shape.rot.y, playerAngle, 0x800);
            actor->world.rot.y = actor->shape.rot.y;
            if (ABS(playerAngle - actor->shape.rot.y) <= 0x4000) {
                aNSC_setupAction(self, play, 0x22);
            }
        }
    }
}

void aNSC_set_talk_info_goodbye_wait(Actor* self) {
    mDemo_Set_msg_num(aNSC_get_msg_no(0x23));
    mDemo_Set_camera(0x1);
}

void func_809CD7E8_jp(Npc_Shop_Master* self, Game_Play* play) {
    Actor* actor = &self->actor;
    if (mDemo_Check(DEMO_TYPE_SPEAK, actor) == TRUE) {
        if (!mDemo_Check_ListenAble()) {
            if (chase_angle(&actor->shape.rot.y, self->playerAngle, 0x800) == TRUE) {
                aNSC_Set_ListenAble(self);
                aNSC_setupAction(self, play, 0x29);
            }
        }
    } else {
        mDemo_Request(DEMO_TYPE_SPEAK, actor, aNSC_set_talk_info_goodbye_wait);
    }
}

void aNSC_say_goodbye(Npc_Shop_Master* self, Game_Play* play) {
    extern void aNSC_setupAction(Npc_Shop_Master*, Game_Play*, s32);

    extern s32 func_8009EA18_jp(MessageWindow*);
    extern void func_8009D4F0_jp(MessageWindow*);
    MessageWindow* window = mMsg_Get_base_window_p();

    if (func_8009EA18_jp(window) == TRUE) {
        func_8009D4F0_jp(window);
        aNSC_setupAction(self, play, 0x2A);
    }
}

void aNSC_exit_wait(Npc_Shop_Master* self, Game_Play* play) {
    if (func_8009D274_jp(mMsg_Get_base_window_p()) == TRUE) {
        goto_other_scene(play, &common_data.structureExitDoorData, TRUE);
        if (play->unk_1EE3 == 0) {
            mBGMPsComp_scene_mode(0xE);
            mBGMPsComp_volume_talk_end();
            mBGMPsComp_make_ps_wipe(0x428A);
        }
    }
}

void func_809CD94C_jp(Npc_Shop_Master* self, Game_Play* play) {
    aNSC_set_walk_spd(self);
}

void func_809CD970_jp(Npc_Shop_Master* self, Game_Play* play) {
    self->nextZone = self->zone;
    aNSC_set_stop_spd(self);
}

void func_809CD998_jp(Npc_Shop_Master* self, Game_Play* play) {
    mDemo_Set_OrderValue(4, 9, 0);
    aNSC_set_walk_spd(self);
}

void func_809CD9D0_jp(Npc_Shop_Master* self, Game_Play* play) {
    mDemo_Set_OrderValue(4, 9, 0);
}

void func_809CDA00_jp(Npc_Shop_Master* self, Game_Play* play) {
    mDemo_Set_OrderValue(4, 9, 0);
    aNSC_set_stop_spd(self);
}

void func_809CDA38_jp(Npc_Shop_Master* self, Game_Play* play) {
    mDemo_Set_OrderValue(4, 9, 0);
}

void func_809CDA68_jp(Npc_Shop_Master* self, Game_Play* play) {
    extern void func_8009D4F0_jp(MessageWindow* window);

    func_8009D4F0_jp(mMsg_Get_base_window_p());
}

void func_809CDA98_jp(Npc_Shop_Master* self, Game_Play* play) {
    mSM_open_submenu(&play->submenu, SUBMENU_PROGRAM_1, 5, 0);
    self->nextAction = 0xC;
}

void func_809CDAD8_jp(Npc_Shop_Master* self, Game_Play* play) {
    extern void func_8009D620_jp(MessageWindow* window);

    func_8009D620_jp(mMsg_Get_base_window_p());
}

void func_809CDB08_jp(Npc_Shop_Master* self, Game_Play* play) {
    mDemo_Set_OrderValue(4, 9, 0);
}

void aNSC_buy_check_init(Npc_Shop_Master* self,
                         Game_Play* play) {
    extern u16 func_80096B2C_jp(void);
    extern u32 func_800C0194_jp(u16);
    extern s32 D_809CE7AC_jp[13];
    u16 item = play->submenu.unk_E0;
    u32 value;

    if (((item & 0xF000) >> 12) == 2 &&
        ((item & 0x0F00) >> 8) == 15) {
        value = func_80096B2C_jp() *
                D_809CE7AC_jp[9 + item - 0x2F00] * self->counter;
    } else {
        value = (func_800C0194_jp(item) / 4) *
                self->counter;
    }

    self->money = value;
    aNSC_set_value_str(value, 2);
    aNSC_Set_continue_msg_num(
        mMsg_Get_base_window_p(), self, aNSC_get_msg_no(0x1B));
}

void func_809CDC1C_jp(Npc_Shop_Master* self, Game_Play* play) {
    mDemo_Set_OrderValue(4, 9, 0);
}

void func_809CDC4C_jp(Npc_Shop_Master* self, Game_Play* play) {
    mSM_open_submenu(&play->submenu, SUBMENU_PROGRAM_CATALOG, 0, 0);
    self->nextAction = 0x15;
}

void func_809CDC8C_jp(Npc_Shop_Master* self, Game_Play* play) {
    extern u32 func_800C0194_jp(u16 item);

    aNSC_set_value_str(func_800C0194_jp(self->orderItem), 3);
}

void aNSC_sell_check_before_init(Npc_Shop_Master* self, Game_Play* play) {
    mDemo_Set_OrderValue(4, 9, 0);
    aNSC_set_stop_spd(self);
}

void aNSC_sell_answer0_init(
    Npc_Shop_Master* self, Game_Play* play) {
    extern s32 func_800641CC_jp(Game_Play*);

    mDemo_Set_OrderValue(4, 9, 0);

    if (self->isSelling == TRUE) {
        switch ((self->offeredItem & 0x0F00) >> 8) {
            case 6:
            case 7:
                if (common_data.clip.unk_070 != NULL) {
                    common_data.clip.unk_070->restoreDefaults();
                    func_800641CC_jp(play);
                    self->isSelling = FALSE;
                }
                break;

            case 4:
                if (!aNSC_money_check(self->itemPrice) ||
                    !mPr_GetPossessionItemSum(
                        common_data.privateInfo, 0) ||
                    self->action == 0x1A) {
                    common_data.clip.unk_060->changeToCloth(
                        self->destinationTileX,
                        self->destinationTileZ);
                }

                self->isSelling = FALSE;
                break;
        }
    }
}

void aNSC_sell_answer1_init(Npc_Shop_Master* self, Game_Play* play) {
    aNSC_sell_answer0_init(self, play);
    self->offeredItem = 0;
}

void aNSC_sell_item_init(Npc_Shop_Master* self, Game_Play* play) {
    aNSC_get_sell_price(self->itemPrice);

    if (SHOP_DESIGN_CLIP != NULL) {
        SHOP_DESIGN_CLIP->reportGoodsSale(self->destinationTileX, self->destinationTileZ);
    }

    self->offeredItem = 0;
}

void aNSC_sell_item_with_ticket_init(Npc_Shop_Master* self, Game_Play* play) {
    mDemo_Set_OrderValue(4, 9, 0);
    aNSC_sell_item_init(self, play);
}

void func_809CDEA0_jp(Npc_Shop_Master* self, Game_Play* play) {
    self->offeredItem = 0;
}

void func_809CDEB0_jp(Npc_Shop_Master* self, Game_Play* play) {
    aNSC_set_stop_spd(self);
}

void func_809CDED4_jp(Npc_Shop_Master* self, Game_Play* play) {
    extern void func_8009E9E8_jp(MessageWindow* window);

    func_8009E9E8_jp(mMsg_Get_base_window_p());
}

void func_809CDF04_jp(Npc_Shop_Master* self, Game_Play* play) {
    aNSC_set_stop_spd(self);
}

void func_809CDF28_jp(Npc_Shop_Master* self, Game_Play* play) {
    aNSC_set_walk_spd(self);
}

void func_809CDF4C_jp(Npc_Shop_Master* self, Game_Play* play) {
    aNSC_set_run_spd(self);
}

void func_809CDF70_jp(Npc_Shop_Master* self, Game_Play* play) {
    aNSC_set_stop_spd(self);
}

void func_809CDF94_jp(Npc_Shop_Master* self, Game_Play* play) {
    extern void func_8009EA04_jp(MessageWindow* window);

    func_8009EA04_jp(mMsg_Get_base_window_p());
}

void aNSC_init_proc(Npc_Shop_Master* self, Game_Play* play, s32 action) {
    extern Npc_Shop_MasterActionFunc D_809CE7E0_jp[];

    D_809CE7E0_jp[action](self, play);
}

void aNSC_setupAction(Npc_Shop_Master* self, Game_Play* play, s32 action) {
    extern Npc_Shop_MasterActionFunc D_809CE88C_jp[];
    extern void aNSC_set_animation(Npc_Shop_Master*, s32);

    self->action = action;
    self->actionFunc = D_809CE88C_jp[action];
    aNSC_set_animation(self, action);
    aNSC_init_proc(self, play, action);
}

void aNSM_actor_move(Npc_Shop_Master* self, Game_Play* game) {
    Actor* actor = &self->actor;
    Game_Play* play = game;
    extern void aNSC_sell_camera(Npc_Shop_Master*, Game_Play*);
    Actor* player = (Actor*)get_player_actor_withoutCheck(play);

    common_data.clip.unk_040->unk_D4(actor, play);
    aNSC_BGcheck(actor);
    aNSC_set_zone_data(self, player);
    aNSC_set_player_angl(self);
    aNSC_talk_demo_proc(actor);
    self->actionFunc(self, play);
    common_data.clip.unk_040->unk_D8(actor, play);
    aNSC_sell_camera(self, play);
}

void aNSM_actor_draw(Actor* actor, Game_Play* play) {
    common_data.clip.unk_040->unk_E4(actor, play);
}
