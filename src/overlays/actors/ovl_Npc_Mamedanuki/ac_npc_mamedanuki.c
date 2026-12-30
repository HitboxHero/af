#define aNSC_show_item_check func_809B93C4_jp
#include "ac_npc_mamedanuki.h"
#include "macros.h"
#define aNSC_sell_item_init func_809B9DE8_jp
#define aNSC_sell_answer0 func_809B9160_jp
#define aNSC_sell_answer0_init func_809B9CD8_jp
#define aNSC_check_buy_item func_809B79AC_jp
#define aNSC_request_Q_answer_wait func_809B8668_jp
#include "m_lib.h"
#include "m_event.h"
#include "sys_math_atan.h"
#include "m_string.h"
#include "m_shop_native.h"
#include "m_choice_main.h"
#include "libc64/qrand.h"
#include "m_actor_dlftbls.h"
#include "m_object.h"
#include "m_common_data.h"
#include "m_collision_bg.h"
#include "m_demo.h"
#include "m_msg_main.h"
#include "m_player_lib.h"
#include "m_field_info.h"
#include "m_scene.h"
#include "m_bgm.h"
#include "m_item_name.h"
#include "6B3DC0.h"
#include "overlays/gamestates/ovl_play/m_play.h"

#include "overlays/actors/player_actor/m_player.h"
extern void func_809B7E9C_jp(Npc_Mamedanuki*);

// Established GameCube names retain native linker symbols.
#define aNSC_message_ctrl_talk_request_normal_day func_809B7F8C_jp
#define aNSC_message_ctrl_talk_request_fukubiki_day func_809B80C4_jp

void aNMD_actor_ct(Actor* thisx, Game_Play* game_play);
void aNMD_actor_dt(Actor* thisx, Game_Play* game_play);
void aNMD_actor_init(Actor* thisx, Game_Play* game_play);
void aNMD_actor_save(Actor* thisx, Game_Play* game_play);

#include "m_shop_design_clip.h"
#if 0
ActorProfile Npc_Mamedanuki_Profile = {
    /* */ ACTOR_NPC_MAMEDANUKI,
    /* */ ACTOR_PART_NPC,
    /* */ 0,
    /* */ 0xD026,
    /* */ GAMEPLAY_KEEP,
    /* */ sizeof(Npc_Mamedanuki),
    /* */ aNMD_actor_ct,
    /* */ aNMD_actor_dt,
    /* */ aNMD_actor_init,
    /* */ (void*)none_proc1,
    /* */ aNMD_actor_save,
};
#endif

/* Established shared shopkeeper names; retain original Mamedanuki linker symbols. */
#define aNMD_get_zone func_809B6B58_jp
#define aNMD_get_next_zone func_809B6C34_jp
#define aNSC_getP_free_ftr_order func_809B71AC_jp
#define aNSC_set_ftr_order func_809B7238_jp
#define aNSC_set_item_str func_809B7370_jp
#define aNSC_money_check func_809B76E8_jp
#define aNSC_set_talk_info_start_wait func_809B844C_jp
#define aNSC_order_check func_809B8F3C_jp
#define aNSC_chg_cloth_end_wait func_809B95FC_jp
#define aNSC_request_show_camera func_809B6F04_jp
#define aNSC_set_last_day_str func_809B7274_jp
#define aNSC_check_buy_item_sub func_809B7904_jp
#define aNSC_setup_ticket_remain func_809B7B44_jp
#define aNSC_buy_continue_check func_809B8CE4_jp
#define aNSC_receive_check func_809B8DCC_jp
#define aNSC_sell_check func_809B909C_jp
#define aNSC_sell_item_with_ticket func_809B9310_jp
#define aNSC_set_animation func_809B6E58_jp
#define aNSC_BGcheck func_809B6E9C_jp
#define aNSC_calc_talk_start_tim func_809B6ED8_jp
#define aNSC_Set_ListenAble func_809B6F88_jp
#define aNSC_set_sell_camera func_809B6FB0_jp
#define aNSC_talk_demo_proc func_809B70D8_jp
#define aNSC_set_stop_spd func_809B7134_jp
#define aNSC_set_walk_spd func_809B7154_jp
#define aNSC_set_run_spd func_809B7180_jp
#define aNSC_set_value_str func_809B72D4_jp
#define aNSC_set_item_name_str func_809B7328_jp
#define aNSC_set_zone_data func_809B765C_jp
#define aNSC_set_player_angl func_809B76D8_jp
#define aNSC_get_sell_price func_809B78B0_jp
#define aNSC_check_item_with_ticket func_809B7AA8_jp
#define aNSC_check_same_month_ticket func_809B7B94_jp
#define aNSC_get_msg_no func_809B7BE8_jp
#define aNSC_Set_continue_msg_num func_809B7C08_jp
#define aNSC_ChangeMsgData func_809B7C38_jp
#define aNSC_set_talk_info_show_item func_809B7D78_jp
#define aNSC_set_talk_info_show_cloth func_809B7DB8_jp
#define aNSC_set_talk_info_sell_item func_809B7DF8_jp
#define aNSC_set_talk_info_request_Q_start_wait func_809B85BC_jp
#define aNSC_request_Q_end_wait func_809B87A4_jp
#define aNSC_answer_buy_item func_809B87FC_jp
#define aNSC_buy_menu_open_wait func_809B8868_jp
#define aNSC_buy_menu_close_wait func_809B88B4_jp
#define aNSC_sell_check_before func_809B904C_jp
#define aNSC_init_proc func_809B9FA0_jp
#define aNSC_setupAction func_809B9FD0_jp
#define aNMD_actor_move func_809BA024_jp
#define aNMD_actor_draw func_809BA100_jp
extern s32 func_800C165C_jp(void);
extern void func_80064178_jp(Game_Play*, xyz_t*, xyz_t*);
extern s32 func_8009DBB0_jp(MessageWindow*);
extern void func_809B73C0_jp(u16, u32);
extern void aNSC_setupAction(Npc_Mamedanuki*, Game_Play*, s32);

#define aNSC_sell_camera func_809B7030_jp

#define aNSC_buy_sum_check func_809B89AC_jp

#define aNSC_turn func_809B972C_jp

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/actors/ovl_Npc_Mamedanuki/ac_npc_mamedanuki/aNMD_actor_ct.s")

void aNMD_actor_save(Actor* actor, Game_Play* play) {
    common_data.clip.unk_040->unk_C8(actor, play);
}

void aNMD_actor_dt(Actor* actor, Game_Play* play) {
    common_data.clip.unk_040->unk_C4(actor, play);
}

void aNMD_actor_init(Actor* actor, Game_Play* play) {
    common_data.clip.unk_040->unk_CC(actor, play);
}

u8 aNMD_get_zone(Npc_Mamedanuki* self, xyz_t wpos) {
    extern u8* D_809BA584_jp[];
    u8* zone = D_809BA584_jp[self->saleType];
    s32 ux;
    s32 uz;
    mFI_Wpos2UtNum(&ux, &uz, wpos);
    ux -= 1;
    uz -= 3;
    if (ux < 0) {
        ux = 0;
    } else if (ux >= 10) {
        ux = 9;
    }
    if (uz < 0) {
        uz = 0;
    } else if (uz >= 10) {
        uz = 9;
    }
    return (&zone[uz * 16])[ux];
}

u8 aNMD_get_next_zone(Npc_Mamedanuki* self, u8 playerZone, u8 zone) {
    extern u8* D_809BC69C_jp[];
    extern s32 D_809BC6AC_jp[];
    u8 type = self->saleType;
    u8* table = D_809BC69C_jp[type];
    return *(table + D_809BC6AC_jp[type] * zone + playerZone);
}

void func_809B6C80_jp(Npc_Mamedanuki* self, Game_Play* play) {
    extern void aNSC_setupAction(Npc_Mamedanuki*, Game_Play*, s32);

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

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/actors/ovl_Npc_Mamedanuki/ac_npc_mamedanuki/func_809B6D18_jp.s")

void func_809B6E08_jp(Actor* actor) {
    extern u8 D_809BCB7C_jp[];
    s32 index;
    Actor* talk = mDemo_Get_talk_actor();

    if (talk != NULL && talk != actor) {
        index = 2;
    } else {
        index = actor->fgName == 0xD037;
    }
    actor->colStatus.mass = D_809BCB7C_jp[index];
}

void aNSC_set_animation(Actor* actor, s32 action) {
    extern s32 D_809BCB80_jp[][2];
    s32* entry = D_809BCB80_jp[action];

    common_data.clip.unk_040->animation_init_proc(actor, entry[0], entry[1]);
}

void aNSC_BGcheck(Actor* actor) {
    mCoBG_BgCheckControll(NULL, actor, 8.0f, 0.0f, TRUE, FALSE, FALSE);
}

void aNSC_calc_talk_start_tim(Npc_Mamedanuki* self) {
    s32 count = self->countdown;

    if (count < 0) {
        count = 90;
    } else if (count != 0) {
        count--;
    }
    self->countdown = count;
}

void aNSC_request_show_camera(Game_Play* play, s32 type) {
    extern xyz_t D_809BD020_jp[2][2];
    extern xyz_t D_809BD050_jp[2][2];
    s32 level = func_800C165C_jp();
    s32 idx = level == 3;

    func_80064178_jp(play, &D_809BD020_jp[idx][type], &D_809BD050_jp[idx][type]);
}

/* Native legacy listener has no formal parameters; original callers pass self. */
void aNSC_Set_ListenAble() {
    extern void func_8009D1A8_jp(void);

    func_8009D1A8_jp();
    mDemo_Set_ListenAble();
}

void aNSC_set_sell_camera(Npc_Mamedanuki* self, Game_Play* play) {
    extern void func_80061280_jp(Game_Play*, Actor*, xyz_t*, s32);
    xyz_t tile;
    Actor* player = (Actor*)get_player_actor_withoutCheck(play);

    mFI_UtNum2CenterWpos(&tile, self->offerTileX, self->offerTileZ);
    tile.y = mCoBG_GetBgY_OnlyCenter_FromWpos2(tile, -40.0f);
    func_80061280_jp(play, player, &tile, 5);
}

void aNSC_sell_camera(Npc_Mamedanuki* self, Game_Play* play) {
    Npc_Mamedanuki* actor = self;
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
    if (mDemo_Check(8, actor) == TRUE || mDemo_Check(7, actor) == TRUE) {
        common_data.clip.unk_040->unk_100(actor);
    }
}

void aNSC_set_stop_spd(Npc_Mamedanuki* self) {
    self->actor.speed = 0.0f;
    self->movementTuning.x = 0.0f;
    self->movementTuning.y = 0.0f;
    self->movementTuning.z = 0.0f;
}

void aNSC_set_walk_spd(Npc_Mamedanuki* self) {
    self->movementTuning.x = 1.0f;
    self->movementTuning.y = 0.1f;
    self->movementTuning.z = 0.2f;
}

void aNSC_set_run_spd(Npc_Mamedanuki* self) {
    self->movementTuning.x = 4.0f;
    self->movementTuning.y = 0.4f;
    self->movementTuning.z = 0.8f;
}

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

void aNSC_set_ftr_order(Npc_Mamedanuki* self) {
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

/* GameCube aNSC_set_item_str. */
void aNSC_set_item_str(Npc_Mamedanuki* actor) {
    extern u32 func_800C0194_jp(u16);
    Npc_Mamedanuki* self = actor;
    u16 item = self->offeredItem;
    u32 value;

    aNSC_set_item_name_str(item, 0);
    value = func_800C0194_jp(item);
    aNSC_set_value_str(value, 4);
    self->itemPrice = value;
}

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/actors/ovl_Npc_Mamedanuki/ac_npc_mamedanuki/func_809B73C0_jp.s")

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/actors/ovl_Npc_Mamedanuki/ac_npc_mamedanuki/func_809B7494_jp.s")

void aNSC_set_zone_data(Npc_Mamedanuki* self, Actor* player) {
    extern u8 aNMD_get_zone(Npc_Mamedanuki*, xyz_t);

    self->zone = aNMD_get_zone(self, self->actor.world.pos);
    if (player != NULL) {
        self->playerZone = aNMD_get_zone(self, player->world.pos);
    }
}

void aNSC_set_player_angl(Npc_Mamedanuki* self) {
    self->playerAngle = self->actor.yawTowardsPlayer;
}

s32 aNSC_money_check(u32 price) {
    extern u16 D_809BD0B0_jp[];
    extern u32 D_809BD0A0_jp[];
    u32 wallet = common_data.privateInfo->inventory.wallet;
    s32 result = FALSE;
    s32 i;
    if (wallet < price) {
        for (i = 0; i < 4; i++) {
            wallet += mPr_GetPossessionItemSumWithCond(common_data.privateInfo, D_809BD0B0_jp[i], 0) * D_809BD0A0_jp[i];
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

/* Consume money bags in denomination order (100, 1000, 10000, 30000). */
u32 func_809B77B8_jp(u32 wallet, u32 price) {
    extern u16 D_809BD0B0_jp[];
    extern u32 D_809BD0A0_jp[];
    s32 i;
    for (i = 0; i < 4; i++) {
        s32 count = mPr_GetPossessionItemSumWithCond(common_data.privateInfo, D_809BD0B0_jp[i], 0);
        if (count != 0) {
            do {
                s32 slot = mPr_GetPossessionItemIdxWithCond(common_data.privateInfo, D_809BD0B0_jp[i], 0);
                mPr_SetPossessionItem(common_data.privateInfo, slot, 0, 0);
                wallet += D_809BD0A0_jp[i];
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
    extern u32 func_809B77B8_jp(u32, u32);
    u32 wallet = common_data.privateInfo->inventory.wallet;

    if (wallet < price) {
        wallet = func_809B77B8_jp(wallet, price);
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
        func_809B73C0_jp(item, *count);
        result = 5;
    }
    return result;
}

s32 aNSC_check_buy_item(Npc_Mamedanuki* self,
                        Game_Play* play, u16 item) {
    extern u32 func_800C0194_jp(u16);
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
    } else if ((u32)func_800C0194_jp(item) / 4 == 0) {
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

s32 aNSC_get_msg_no(s32 index) {
    if (index < 0) {
        index = 0x82A;
    } else {
        index += 0x16FD;
    }
    return index;
}

void aNSC_Set_continue_msg_num(MessageWindow* window, Npc_Mamedanuki* self, s32 message) {
    func_8009DBA4_jp(window, message);
    self->msgNo = message;
}

void aNSC_ChangeMsgData(MessageWindow* window, Npc_Mamedanuki* self, s32 choice) {
    extern s32 func_8009E658_jp(MessageWindow*, s32);

    func_8009E658_jp(window, choice);
    self->msgNo = choice;
}

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/actors/ovl_Npc_Mamedanuki/ac_npc_mamedanuki/func_809B7C68_jp.s")

void aNSC_set_talk_info_show_item(Npc_Mamedanuki* self) {
    extern void aNSC_set_item_str(Npc_Mamedanuki*);
    extern void func_809B7C68_jp(void);

    aNSC_set_item_str(self);
    func_809B7C68_jp();
    mDemo_Set_camera(1);
    mDemo_Set_msg_num(aNSC_get_msg_no(40));
}

void aNSC_set_talk_info_show_cloth(Npc_Mamedanuki* self) {
    extern void aNSC_set_item_str(Npc_Mamedanuki*);
    extern void func_809B7C68_jp(void);

    aNSC_set_item_str(self);
    func_809B7C68_jp();
    mDemo_Set_camera(12);
    mDemo_Set_msg_num(aNSC_get_msg_no(61));
}

void aNSC_set_talk_info_sell_item(Npc_Mamedanuki* self) {
    extern void aNSC_set_item_str(Npc_Mamedanuki*);
    extern void func_809B7C68_jp(void);
    UNUSED u32 pad;
    u16 item = self->offeredItem;
    u8 camera;

    aNSC_set_item_str(self);
    func_809B7C68_jp();
    if (((item & 0xF000) >> 12) == 1 || (item >= 0x2204 && item < 0x2224)) {
        camera = 12;
    } else {
        camera = 1;
    }
    mDemo_Set_camera(camera);
    mDemo_Set_msg_num(aNSC_get_msg_no(0x1E));
}

void func_809B7E70_jp(Npc_Mamedanuki* self) {
    mDemo_Set_msg_num(aNSC_get_msg_no(0x17));
}

void func_809B7E9C_jp(Npc_Mamedanuki* self) {
    mDemo_Set_camera(1);
    mDemo_Set_msg_num(0x10E2);
}

void func_809B7EC8_jp(Npc_Mamedanuki* self, Game_Play* play) {
    extern void aNSC_setupAction(Npc_Mamedanuki*, Game_Play*, s32);

    u16 item = self->offeredItem;
    s32 action;

    if (item != 0) {
        action = 0x17;
        if (((item & 0xF000) >> 12) == 2) {
            s32 kind = (item & 0xF00) >> 8;
            if (kind == 4 || kind == 6 || kind == 7) {
                action = 0x1F;
            }
        }
        aNSC_setupAction(self, play, action);
    }
}

void func_809B7F2C_jp(Npc_Mamedanuki* self, Game_Play* play) {
    extern void aNSC_setupAction(Npc_Mamedanuki*, Game_Play*, s32);

    aNSC_setupAction(self, play, 2);
}

void func_809B7F4C_jp(Npc_Mamedanuki* self, Game_Play* play) {
    extern void aNSC_setupAction(Npc_Mamedanuki*, Game_Play*, s32);

    aNSC_setupAction(self, play, 7);
}

void func_809B7F6C_jp(Npc_Mamedanuki* self, Game_Play* play) {
    extern void aNSC_setupAction(Npc_Mamedanuki*, Game_Play*, s32);

    aNSC_setupAction(self, play, 2);
}

void aNSC_message_ctrl_talk_request_normal_day(Npc_Mamedanuki* self, Player* player) {
    self->offeredItem = 0;

    if (player->pressedAButton == TRUE) {
        u16 item;
        s32 ux;
        s32 uz;

        mFI_Wpos2UtNum(&ux, &uz, player->forwardUtPos);
        item = SHOP_DESIGN_CLIP->unitNum2ItemNo(ux, uz);

        if (item != 0 && item != 0xFFFF) {
            // Native default callback ignores the generic no-op return value.
            DemoRequestFunc request = (DemoRequestFunc)none_proc1;

            self->offeredItem = item;
            self->offerTileX = ux;
            self->offerTileZ = uz;

            switch ((item & 0xF000) >> 12) {
                case 1:
                    request =
                        (DemoRequestFunc)aNSC_set_talk_info_sell_item;
                    break;

                case 2:
                    switch ((item & 0xF00) >> 8) {
                        case 6:
                        case 7:
                            request = (DemoRequestFunc)
                                aNSC_set_talk_info_show_item;
                            break;

                        case 4:
                            request = (DemoRequestFunc)
                                aNSC_set_talk_info_show_cloth;
                            break;

                        default:
                            request = (DemoRequestFunc)
                                aNSC_set_talk_info_sell_item;
                            break;
                    }
                    break;
            }

            mDemo_Request(8, &self->actor, request);
            self->countdown = -1;
        }
    }
}

void aNSC_message_ctrl_talk_request_fukubiki_day(Npc_Mamedanuki* self, Player* player) {
    if (player->pressedAButton == TRUE) {
        u16 item;
        s32 ux;
        s32 uz;

        mFI_Wpos2UtNum(&ux, &uz, player->forwardUtPos);
        item = SHOP_DESIGN_CLIP->unitNum2ItemNo(ux, uz);

        if (item != 0 && item != 0xFFFF) {
            mDemo_Request(8, &self->actor,
                          (DemoRequestFunc)func_809B7E9C_jp);
            self->countdown = -1;
        }
    }
}

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/actors/ovl_Npc_Mamedanuki/ac_npc_mamedanuki/func_809B8168_jp.s")

extern s32 D_809BA130_jp;
extern Npc_Mamedanuki* B_809BD350_jp[];

extern s32 func_809B8168_jp(
    Npc_Mamedanuki*, Game_Play*, Player*, s32);

s32 func_809B837C_jp(Npc_Mamedanuki* self, Game_Play* play) {
    Player* player = get_player_actor_withoutCheck(play);
    s32 result = FALSE;

    if (player != NULL &&
        SHOP_DESIGN_CLIP != NULL) {
        u16 item = player->itemInFront;
        if (item == 0x4081) {
            s32 action = 0x29;

            if (self == B_809BD350_jp[D_809BA130_jp]) {
                action = 0x28;
            } else {
                action = 0x29;
            }

            aNSC_setupAction(self, play, action);
            result = TRUE;
        } else if (common_data.shop_status == 3) {
            result = func_809B8168_jp(self, play, player, TRUE);
        } else {
            result = func_809B8168_jp(self, play, player, FALSE);
        }
    }

    return result;
}

/* GameCube aNSC_set_talk_info_start_wait. */
void aNSC_set_talk_info_start_wait(Actor* actor) {
    s32 msg;
    if (func_8007D318_jp(0) == TRUE) {
        msg = 0x1722;
    } else if (common_data.shop_status == 3) {
        msg = 0x10E1;
    } else {
        msg = 0x1713;
    }
    mDemo_Set_msg_num(msg);
}

/* GameCube aNSC_say_hello_start_wait; native Mamedanuki sibling. */
void func_809B84A8_jp(Npc_Mamedanuki* self, Game_Play* play) {
    Actor* actor = &self->actor;
    if (mDemo_Check(8, actor) == TRUE) {
        if (!mDemo_Check_ListenAble()) {
            aNSC_Set_ListenAble(self);
            aNSC_setupAction(self, play, 1);
        }
    } else {
        mDemo_Request(8, actor, aNSC_set_talk_info_start_wait);
    }
}

void func_809B8520_jp(Npc_Mamedanuki* self, Game_Play* play) {
    extern void aNSC_setupAction(Npc_Mamedanuki*, Game_Play*, s32);

    if (self->actor.world.pos.z < 160.0f) {
        self->actor.world.pos.z = 160.0f;
        aNSC_setupAction(self, play, self->action + 1);
    }
}

void func_809B8564_jp(Npc_Mamedanuki* self, Game_Play* play) {
    extern void aNSC_setupAction(Npc_Mamedanuki*, Game_Play*, s32);

    if (!mDemo_Check(8, &self->actor) && !mDemo_Check(7, &self->actor)) {
        self->unk_930 = 0;
        aNSC_setupAction(self, play, 0x22);
    }
}

void aNSC_set_talk_info_request_Q_start_wait(Actor* actor UNUSED) {
    mDemo_Set_msg_num(aNSC_get_msg_no(0x17));
    mDemo_Set_talk_turn(FALSE);
}

/* GameCube aNSC_request_Q_start_wait; native Mamedanuki sibling. */
void func_809B85F0_jp(Npc_Mamedanuki* self, Game_Play* play) {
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
    Npc_Mamedanuki* self, Game_Play* play) {
    extern s32 func_8009E908_jp(MessageWindow*);
    extern u16 func_80096B2C_jp(void);
    extern s32 D_809BD0D8_jp[6];
    extern s32 D_809BD0F0_jp[6];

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
                aNSC_get_msg_no(D_809BD0D8_jp[next]));
            aNSC_setupAction(
                self, play, D_809BD0F0_jp[next]);
        }
    }
}

void aNSC_request_Q_end_wait(Npc_Mamedanuki* self, Game_Play* play) {
    extern void aNSC_setupAction(Npc_Mamedanuki*, Game_Play*, s32);

    if (!mDemo_Check(8, &self->actor) && !mDemo_Check(7, &self->actor)) {
        self->offeredItem = 0;
        aNSC_setupAction(self, play, 0x22);
    }
}

void aNSC_answer_buy_item(Npc_Mamedanuki* self, Game_Play* play) {
    extern void aNSC_setupAction(Npc_Mamedanuki*, Game_Play*, s32);

    if (mDemo_Get_OrderValue(4, 9) != 0 && func_8009E908_jp(mMsg_Get_base_window_p())) {
        mDemo_Set_OrderValue(4, 9, 0);
        aNSC_setupAction(self, play, self->action + 1);
    }
}

void aNSC_buy_menu_open_wait(Npc_Mamedanuki* self, Game_Play* play) {
    extern void aNSC_setupAction(Npc_Mamedanuki*, Game_Play*, s32);

    extern s32 func_8009D274_jp(MessageWindow*);

    if (func_8009D274_jp(mMsg_Get_base_window_p()) == TRUE) {
        aNSC_setupAction(self, play, self->action + 1);
    }
}

void aNSC_buy_menu_close_wait(Npc_Mamedanuki* self, Game_Play* play) {
    extern void aNSC_setupAction(Npc_Mamedanuki*, Game_Play*, s32);

    if (play->submenu.unk_DC == FALSE) {
        aNSC_setupAction(self, play, self->action + 1);
    }
}

/* GameCube aNSC_msg_win_open_wait; original native message map. */
void func_809B88E4_jp(Npc_Mamedanuki* self, Game_Play* play) {
    extern s32 D_809BD108_jp[];
    extern s32 D_809BD11C_jp[];
    extern void func_8009E9C0_jp(MessageWindow*);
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
            message = 0x173D;
        } else {
            message = aNSC_get_msg_no(D_809BD108_jp[action]);
        }
        aNSC_Set_continue_msg_num(window, self, message);
        func_8009E9C0_jp(window);
        aNSC_setupAction(self, play, D_809BD11C_jp[action]);
    }
}

void aNSC_buy_sum_check(Npc_Mamedanuki* self, Game_Play* play) {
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

#define aNSC_buy_check func_809B8A48_jp
#define mSP_PlusSales func_800C1498_jp
void aNSC_buy_check(Npc_Mamedanuki* self, Game_Play* play) {
    extern void mSP_PlusSales(u32);
    extern s32 func_8009E908_jp(MessageWindow*);
    extern void func_8009E9C0_jp(MessageWindow*);
    extern s32 D_809BD134_jp[3];
    extern s32 D_809BD140_jp[3];
    extern u16 D_809BD14C_jp[2];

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
                    bells += self->saleValue;
                    mSP_PlusSales(self->saleValue / 2);

                    if (self->counter == 1) {
                        if (bells >= 50000) {
                            bells -= 30000;
                            next = 0;
                        }
                        mPr_SetPossessionItem(common_data.privateInfo, play->submenu.unk_DF, D_809BD14C_jp[next], 0);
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
                            mPr_SetPossessionItem(priv, slot, D_809BD14C_jp[exchange], 0);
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
                aNSC_Set_continue_msg_num(window, self, aNSC_get_msg_no(D_809BD134_jp[next]));
                aNSC_setupAction(self, play, D_809BD140_jp[next]);
            }
        }
    }
}

void func_809B8C70_jp(Npc_Mamedanuki* self, Game_Play* play) {
    extern void aNSC_setupAction(Npc_Mamedanuki*, Game_Play*, s32);

    s32 order = mDemo_Get_OrderValue(4, 9);
    MessageWindow* window = mMsg_Get_base_window_p();

    if (order != 0 && func_8009E908_jp(window) == TRUE) {
        mDemo_Set_OrderValue(4, 9, 0);
        aNSC_setupAction(self, play, 0x10);
    }
}

void aNSC_buy_continue_check(Npc_Mamedanuki* self, Game_Play* play) {
    extern s32 D_809BD150_jp[];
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
                    aNSC_Set_continue_msg_num(window, self, aNSC_get_msg_no(0x3C));
                    result = 1;
                    break;
            }
            if (result != -1) {
                aNSC_setupAction(self, play, D_809BD150_jp[result]);
            }
        }
    }
}

void aNSC_receive_check(Npc_Mamedanuki* self, Game_Play* play) {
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

extern void func_8009E9C0_jp(MessageWindow*);
#define aNSC_msg_win_open_wait2 func_809B8E60_jp
extern s32 D_809BD158_jp[3], D_809BD164_jp[3];
void aNSC_msg_win_open_wait2(Npc_Mamedanuki* self, Game_Play* play) {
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
                           aNSC_get_msg_no(D_809BD158_jp[action]));
        func_8009E9C0_jp(window);
        aNSC_setupAction(self, play, D_809BD164_jp[action]);
    }
}


void aNSC_order_check(Npc_Mamedanuki* self, Game_Play* play) {
    extern u32 func_800C0194_jp(u16);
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

void aNSC_sell_check_before(Npc_Mamedanuki* self, Game_Play* play) {
    extern void aNSC_setupAction(Npc_Mamedanuki*, Game_Play*, s32);

    if (mDemo_Get_OrderValue(4, 9) != 0) {
        mDemo_Set_OrderValue(4, 9, 0);
        aNSC_setupAction(self, play, 0x18);
    }
}

void aNSC_sell_check(Npc_Mamedanuki* self, Game_Play* play) {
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
extern s32 D_809BD194_jp[];
extern s32 D_809BD170_jp[];

void aNSC_sell_answer0(Npc_Mamedanuki* self, Game_Play* play) {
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
                aNSC_get_msg_no(D_809BD194_jp[next]));
            mDemo_Set_OrderValue(4, 9, 0);
            aNSC_setupAction(self, play, D_809BD170_jp[next]);
        }
    }
}

void aNSC_sell_item_with_ticket(Npc_Mamedanuki* self, Game_Play* play) {
    s32 order = mDemo_Get_OrderValue(4, 9);
    MessageWindow* window = mMsg_Get_base_window_p();
    if (order && func_8009E908_jp(window)) {
        aNSC_set_last_day_str();
        aNSC_Set_continue_msg_num(window, self, aNSC_get_msg_no((s32)(fqrand() * 3.0f) + 0x35));
        mDemo_Set_OrderValue(4, 9, 0);
        aNSC_setupAction(self, play, 8);
    }
}

void aNSC_show_item_check(Npc_Mamedanuki* self, Game_Play* play) {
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
                            self->offerTileX,
                            self->offerTileZ);
                        action = 0x20;
                        message = 0x3E;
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
                        message = 0x3F;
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

/* GameCube aNSC_chg_cloth_start_wait. */
void func_809B9594_jp(Npc_Mamedanuki* self, Game_Play* play) {
    extern s32 func_800B2B60_jp(Game_Play*, u16, s32);
    s32 changing = mPlib_get_player_actor_main_index(play) == 0x63;
    if (changing != FALSE) {
        aNSC_setupAction(self, play, 0x21);
    } else {
        func_800B2B60_jp(play, self->changeCloth, TRUE);
    }
}

void aNSC_chg_cloth_end_wait(Npc_Mamedanuki* self, Game_Play* play) {
    extern void func_8009E9F8_jp(MessageWindow*);
    s32 changing = mPlib_get_player_actor_main_index(play) == 0x63;
    if (changing == FALSE) {
        func_8009E9F8_jp(mMsg_Get_base_window_p());
        aNSC_setupAction(self, play, self->nextAction);
    }
}

void func_809B9654_jp(Npc_Mamedanuki* self, Game_Play* play) {
    extern void aNSC_setupAction(Npc_Mamedanuki*, Game_Play*, s32);

    extern s32 func_809B837C_jp(Npc_Mamedanuki*, Game_Play*);
    extern s32 func_809B7494_jp(Npc_Mamedanuki*, Game_Play*);
    extern void func_809B6C80_jp(Npc_Mamedanuki*, Game_Play*);

    if (func_809B837C_jp(self, play) != TRUE) {
        s32 action = func_809B7494_jp(self, play);

        if (action != self->action) {
            aNSC_setupAction(self, play, action);
        } else {
            func_809B6C80_jp(self, play);
        }
    }
}

void func_809B96C0_jp(Npc_Mamedanuki* self, Game_Play* play) {
    extern void aNSC_setupAction(Npc_Mamedanuki*, Game_Play*, s32);

    extern s32 func_809B837C_jp(Npc_Mamedanuki*, Game_Play*);
    extern s32 func_809B7494_jp(Npc_Mamedanuki*, Game_Play*);
    extern void func_809B6D18_jp(Npc_Mamedanuki*, Game_Play*);

    if (func_809B837C_jp(self, play) != TRUE) {
        s32 action = func_809B7494_jp(self, play);

        if (action != self->action) {
            aNSC_setupAction(self, play, action);
        } else {
            func_809B6D18_jp(self, play);
        }
    }
}

void aNSC_turn(Npc_Mamedanuki* self, Game_Play* play) {
    extern s32 func_809B837C_jp(Npc_Mamedanuki*, Game_Play*);
    Actor* actor = &self->actor;

    if (func_809B837C_jp(self, play) != TRUE) {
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

/* GameCube aNSC_set_talk_info_goodbye_wait, native callback takes Actor*. */
void func_809B97C8_jp(Actor* actor UNUSED) {
    mDemo_Set_msg_num(aNSC_get_msg_no(0x23));
    mDemo_Set_camera(1);
}

/* GameCube aNSC_goodbye_wait. */
void func_809B97FC_jp(Npc_Mamedanuki* self, Game_Play* play) {
    if (mDemo_Check(8, &self->actor) == TRUE) {
        if (!mDemo_Check_ListenAble()) {
            if (chase_angle(&self->actor.shape.rot.y, self->playerAngle, 0x800) == TRUE) {
                mBGMForce_room_nonstop_start();
                aNSC_Set_ListenAble(self);
                aNSC_setupAction(self, play, 0x2A);
            }
        }
    } else {
        mDemo_Request(8, &self->actor, func_809B97C8_jp);
    }
}

void func_809B989C_jp(Npc_Mamedanuki* self, Game_Play* play) {
    chase_angle(&self->actor.shape.rot.y, self->playerAngle, 0x800);
}

void func_809B98CC_jp(Npc_Mamedanuki* self, Game_Play* play) {
    extern void aNSC_setupAction(Npc_Mamedanuki*, Game_Play*, s32);

    extern s32 func_8009EA18_jp(MessageWindow*);
    extern void func_8009D4F0_jp(MessageWindow*);
    MessageWindow* window = mMsg_Get_base_window_p();

    if (func_8009EA18_jp(window) == TRUE) {
        func_8009D4F0_jp(window);
        aNSC_setupAction(self, play, 0x2B);
    }
}

void func_809B9924_jp(Npc_Mamedanuki* self, Game_Play* play) {
    extern s32 func_8009D274_jp(MessageWindow*);
    extern DoorData D_809BD1B8_jp;

    if (func_8009D274_jp(mMsg_Get_base_window_p()) == TRUE) {
        goto_other_scene(play, &D_809BD1B8_jp, TRUE);
        if (play->unk_1EE3 == FALSE) {
            mBGMPsComp_volume_talk_end();
            mBGMPsComp_make_ps_wipe(0x428A);
        }
    }
}

void func_809B9990_jp(Npc_Mamedanuki* self, Game_Play* play) {
    aNSC_set_walk_spd(self);
}

void func_809B99B4_jp(Npc_Mamedanuki* self, Game_Play* play) {
    self->nextZone = self->zone;
    aNSC_set_stop_spd(self);
}

void func_809B99DC_jp(Npc_Mamedanuki* self, Game_Play* play) {
    mDemo_Set_OrderValue(4, 9, 0);
    aNSC_set_stop_spd(self);
}

void func_809B9A14_jp(Npc_Mamedanuki* self, Game_Play* play) {
    mDemo_Set_OrderValue(4, 9, 0);
}

void func_809B9A44_jp(Npc_Mamedanuki* self, Game_Play* play) {
    extern void func_8009D4F0_jp(MessageWindow*);

    func_8009D4F0_jp(mMsg_Get_base_window_p());
}

void func_809B9A74_jp(Npc_Mamedanuki* self, Game_Play* play) {
    mSM_open_submenu(&play->submenu, 1, 5, 0);
    self->nextAction = 12;
}

void func_809B9AB4_jp(Npc_Mamedanuki* self, Game_Play* play) {
    extern void func_8009D620_jp(MessageWindow*);

    func_8009D620_jp(mMsg_Get_base_window_p());
}

void func_809B9AE4_jp(Npc_Mamedanuki* self, Game_Play* play) {
    mDemo_Set_OrderValue(4, 9, 0);
}

/* GameCube aNSC_buy_check_init; native price table. */
void func_809B9B14_jp(Npc_Mamedanuki* self, Game_Play* play) {
    extern u16 func_80096B2C_jp(void);
    extern u32 func_800C0194_jp(u16);
    extern s32 D_809BD1CC_jp[3];
    u16 item = play->submenu.unk_E0;
    u32 value;

    if (((item & 0xF000) >> 12) == 2 &&
        ((item & 0x0F00) >> 8) == 15) {
        value = func_80096B2C_jp() *
                D_809BD1CC_jp[item - 0x2F00] * self->counter;
    } else {
        value = (func_800C0194_jp(item) / 4) *
                self->counter;
    }

    self->saleValue = value;
    aNSC_set_value_str(value, 2);
    aNSC_Set_continue_msg_num(
        mMsg_Get_base_window_p(), self, aNSC_get_msg_no(0x1B));
}

void func_809B9BF8_jp(Npc_Mamedanuki* self, Game_Play* play) {
    mDemo_Set_OrderValue(4, 9, 0);
}

void func_809B9C28_jp(Npc_Mamedanuki* self, Game_Play* play) {
    mSM_open_submenu(&play->submenu, 20, 0, 0);
    self->nextAction = 21;
}

void func_809B9C68_jp(Npc_Mamedanuki* self, Game_Play* play) {
    extern u32 func_800C0194_jp(u16);

    aNSC_set_value_str(func_800C0194_jp(self->orderItem), 3);
}

void func_809B9CA0_jp(Npc_Mamedanuki* self, Game_Play* play) {
    mDemo_Set_OrderValue(4, 9, 0);
    aNSC_set_stop_spd(self);
}

void aNSC_sell_answer0_init(
    Npc_Mamedanuki* self, Game_Play* play) {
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
                        self->offerTileX,
                        self->offerTileZ);
                }

                self->isSelling = FALSE;
                break;
        }
    }
}

void func_809B9DC0_jp(Npc_Mamedanuki* self, Game_Play* play) {
    extern void aNSC_sell_answer0_init(Npc_Mamedanuki*, Game_Play*);

    aNSC_sell_answer0_init(self, play);
    self->offeredItem = 0;
}

void aNSC_sell_item_init(Npc_Mamedanuki* self, Game_Play* play) {
    aNSC_get_sell_price(self->itemPrice);

    if (SHOP_DESIGN_CLIP != NULL) {
        SHOP_DESIGN_CLIP->reportGoodsSale(self->offerTileX, self->offerTileZ);
    }

    self->offeredItem = 0;
}

void func_809B9E40_jp(Npc_Mamedanuki* self, Game_Play* play) {
    extern void aNSC_sell_item_init(Npc_Mamedanuki*, Game_Play*);

    mDemo_Set_OrderValue(4, 9, 0);
    aNSC_sell_item_init(self, play);
}

void func_809B9E7C_jp(Npc_Mamedanuki* self, Game_Play* play) {
    self->offeredItem = 0;
}

void func_809B9E8C_jp(Npc_Mamedanuki* self, Game_Play* play) {
    aNSC_set_stop_spd(self);
}

void func_809B9EB0_jp(Npc_Mamedanuki* self, Game_Play* play) {
    extern void func_8009E9E8_jp(MessageWindow*);

    func_8009E9E8_jp(mMsg_Get_base_window_p());
}

void func_809B9EE0_jp(Npc_Mamedanuki* self, Game_Play* play) {
    aNSC_set_stop_spd(self);
}

void func_809B9F04_jp(Npc_Mamedanuki* self, Game_Play* play) {
    aNSC_set_walk_spd(self);
}

void func_809B9F28_jp(Npc_Mamedanuki* self, Game_Play* play) {
    aNSC_set_run_spd(self);
}

void func_809B9F4C_jp(Npc_Mamedanuki* self, Game_Play* play) {
    aNSC_set_stop_spd(self);
}

void func_809B9F70_jp(Npc_Mamedanuki* self, Game_Play* play) {
    extern void func_8009EA04_jp(MessageWindow*);

    func_8009EA04_jp(mMsg_Get_base_window_p());
}

void aNSC_init_proc(Npc_Mamedanuki* self, Game_Play* play, s32 action) {
    extern Npc_MamedanukiActionFunc D_809BD1DC_jp[];

    D_809BD1DC_jp[action](self, play);
}

void aNSC_setupAction(Npc_Mamedanuki* self, Game_Play* play, s32 action) {
    extern Npc_MamedanukiActionFunc D_809BD28C_jp[];

    self->action = action;
    self->process = D_809BD28C_jp[action];
    aNSC_set_animation(&self->actor, action);
    aNSC_init_proc(self, play, action);
}

void aNMD_actor_move(Actor* actor, Game_Play* play) {
    extern void aNSC_sell_camera(Npc_Mamedanuki*, Game_Play*);
    Npc_Mamedanuki* self = (Npc_Mamedanuki*)actor;
    UNUSED u32 pad;
    Actor* player = (Actor*)get_player_actor_withoutCheck(play);

    common_data.clip.unk_040->unk_D4(actor, play);
    aNSC_BGcheck(actor);
    if (actor->world.pos.z < 138.0f) {
        actor->world.pos.z = 138.0f;
    }
    aNSC_set_zone_data(self, player);
    aNSC_set_player_angl(self);
    aNSC_talk_demo_proc(actor);
    self->process(self, play);
    common_data.clip.unk_040->unk_D8(actor, play);
    func_809B6E08_jp(actor);
    func_809B7030_jp(self, play);
}

void aNMD_actor_draw(Actor* actor, Game_Play* play) {
    common_data.clip.unk_040->unk_E4(actor, play);
}
