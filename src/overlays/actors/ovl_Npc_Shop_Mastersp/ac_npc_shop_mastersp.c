#define aSHM_think_init_proc func_80A6DFA0_jp
#include "ac_npc_shop_mastersp.h"
#include "m_lib.h"
#include "macros.h"
#include "m_actor_dlftbls.h"
#include "m_object.h"
#include "overlays/gamestates/ovl_play/m_play.h"

#include "m_land.h"

// Established GameCube names retain native linker symbols.
#define aSHM_set_start_think func_80A6D8F4_jp
#define aSHM_wait_player2 func_80A6DCD0_jp

void aSHM_actor_ct(Actor* thisx, Game_Play* game_play);
void aSHM_actor_dt(Actor* thisx, Game_Play* game_play);
void aSHM_actor_init(Actor* thisx, Game_Play* game_play);
void aSHM_actor_save(Actor* thisx, Game_Play* game_play);

#include "m_common_data.h"
#include "unknown_structs.h"
#include "m_demo.h"
#include "m_msg_main.h"
#include "m_choice_main.h"
#include "m_player_lib.h"
#include "overlays/actors/player_actor/m_player.h"
#include "m_field_info.h"
#include "m_room_type.h"
#include "m_private.h"
#include "m_event.h"
#include "m_item_name.h"
#include "libc64/qrand.h"
#include "m_scene.h"
#include "m_bgm.h"

/* GameCube source names for corresponding native raffle routines. */
#define aSHM_actor_draw func_80A6E374_jp
#define aSHM_schedule_proc func_80A6E344_jp
#define aSHM_schedule_main_proc func_80A6E2D8_jp
#define aSHM_schedule_init_proc func_80A6E298_jp
#define aSHM_think_proc func_80A6E268_jp
#define aSHM_setup_think_proc func_80A6E210_jp
#define aSHM_happy_academy2_init func_80A6E1C4_jp
#define aSHM_happy_academy_init func_80A6E198_jp
#define aSHM_fade_out_init func_80A6E12C_jp
#define aSHM_normal_turn_init func_80A6E034_jp
#define aSHM_normal_wait_init func_80A6DFF8_jp
#define aSHM_think_main_proc func_80A6DF00_jp
#define aSHM_hirou func_80A6DE00_jp
#define aSHM_wait_player4 func_80A6DDC0_jp
#define aSHM_wait_player3 func_80A6DD64_jp
#define aSHM_move_turn func_80A6DBD4_jp
#define aSHM_move func_80A6DB74_jp
#define aSHM_normal_turn func_80A6DB44_jp
#define aSHM_normal_wait_common func_80A6D9B4_jp
#define aSHM_talk_end_chk func_80A6D868_jp
#define aSHM_talk_init func_80A6D828_jp
#define aSHM_norm_talk_request func_80A6D7F4_jp
#define aSHM_set_norm_talk_info func_80A6D78C_jp
#define aSHM_force_talk_request func_80A6D758_jp
#define aSHM_set_force_talk_info func_80A6D6C4_jp
#define aSHM_change_talk_proc func_80A6D658_jp
#define aSHM_say_goodbye func_80A6D590_jp
#define aSHM_talk_tamakesi func_80A6D534_jp
#define aSHM_give_player func_80A6D450_jp
#define aSHM_talk_retry func_80A6D320_jp
#define aSHM_talk_hazure func_80A6D280_jp
#define aSHM_talk_try func_80A6D1A8_jp
#define fukubiki_before_process func_80A6D0DC_jp
#define uketori_lottery_ticket_amari func_80A6CD00_jp
#define check_lottery_ticket func_80A6CC98_jp
#define aSHM_actor_move func_80A6CA90_jp
#define aSHM_set_next_avoid_pos func_80A6C998_jp
#define aSHM_set_start_avoid_pos func_80A6C968_jp

#define aSHM_get_Fgitem_pos func_80A6CE1C_jp
#define aSHM_remove_gift func_80A6CF7C_jp
#define to_atari func_80A6D008_jp
#define player_buy func_80A6CB0C_jp
void aSHM_get_Fgitem_pos(u16 item, s32* x, s32* z);
void aSHM_remove_gift(Npc_Shop_Mastersp* actor, u16 item);
s32 to_atari(Npc_Shop_Mastersp* actor);
s32 player_go_away(Game_Play* game_play);
s32 check_null_lottery(void);
s32 player_buy(Npc_Shop_Mastersp* actor, Game_Play* game_play);
#define aSHM_ftr_revise_x func_80A6C6B8_jp
#define aSHM_ftr_revise_z func_80A6C6EC_jp
#define aSHM_set_avoid_pos func_80A6C93C_jp
#define aSHM_set_request_act func_80A6C9F4_jp
#define player_go_away func_80A6CABC_jp
#define check_null_lottery func_80A6CBDC_jp
#define aSHM_exit_wait func_80A6D5E4_jp
extern s32 func_8009D274_jp(MessageWindow*);
s32 aSHM_ftr_revise_x(u16 item);
s32 aSHM_ftr_revise_z(u16 item);
void aSHM_set_avoid_pos(Npc_Shop_Mastersp* actor);
s32 aSHM_set_request_act(Npc_Shop_Mastersp* actor, u8 priority, u8 idx, u8 type, u16 arg, s16 x, s16 z);
void aSHM_exit_wait(Npc_Shop_Mastersp* actor, Game_Play* game_play);

typedef struct ShopTalkData {
    s32 msg;
    s32 proc;
    u8 turn;
    u8 camera;
    u8 pad[2];
} ShopTalkData;
typedef struct ShopThinkData {
    Npc_Shop_MasterspActionFunc main, init, talk;
    u8 talk_idx, next;
    u8 pad[2];
} ShopThinkData;
extern ShopThinkData D_80A6E51C_jp[];
typedef struct ShopItemClip {
    void* unk_0;
    u16 (*get_item)(s32, s32);
} ShopItemClip;
typedef struct LotteryClip {
    void* unk_0;
    void (*start)(s16);
    void (*stop)(void);
} LotteryClip;
#define SHOP_CLIP (*(ShopItemClip**)((u8*)&common_data + 0x10060))
#define LOTTERY_CLIP (*(LotteryClip**)((u8*)&common_data + 0x100C8))
#define LOTTERY_PRIZES (common_data.save.lotteryItems)

extern struct_809AEFA4 D_80A6E3C4_jp;
extern u8* D_80A6E414_jp[];
extern s16 D_80A6E43C_jp[];
extern Npc_Shop_MasterspActionFunc D_80A6E450_jp[], D_80A6E46C_jp[], D_80A6E6AC_jp[], D_80A6E6B4_jp[];
extern void func_80A6C724_jp(Actor*, Game_Play*);
extern s32 func_800B2C3C_jp(Game_Play*, s32, void*);
extern void func_800B2908_jp(Game_Play*, xyz_t*, s32);
extern s32 func_800B5598_jp(void);
extern s32 func_8009EA18_jp(MessageWindow*);
extern void func_8009EA04_jp(MessageWindow*), func_8009D4F0_jp(MessageWindow*);
extern void func_8007D2B8_jp(u32);
extern void func_8008A81C_jp(u16, s32, s32, s32);
void aSHM_actor_ct(Actor* thisx, Game_Play* game_play);
void aSHM_actor_dt(Actor* thisx, Game_Play* game_play);
void aSHM_actor_init(Actor* thisx, Game_Play* game_play);
void aSHM_actor_move(Actor* thisx, Game_Play* game_play);
void aSHM_actor_draw(Actor* thisx, Game_Play* game_play);
s32 aSHM_ftr_revise_x(u16 item);
s32 aSHM_ftr_revise_z(u16 item);
void aSHM_set_avoid_pos(Npc_Shop_Mastersp* actor);
void aSHM_set_start_avoid_pos(Npc_Shop_Mastersp* actor, s16 route);
s32 aSHM_set_next_avoid_pos(Npc_Shop_Mastersp* actor);
s32 aSHM_set_request_act(Npc_Shop_Mastersp* actor, u8 priority, u8 idx, u8 type, u16 arg, s16 x, s16 z);
s32 player_go_away(Game_Play* game_play);
s32 player_buy(Npc_Shop_Mastersp* actor, Game_Play* game_play);
s32 check_null_lottery(void);
s32 func_80A6CC24_jp(s32 slot, s32 month);
s32 check_lottery_ticket(s32 month);
void uketori_lottery_ticket_amari(s32 slot, s32 count, s32 month);
void func_80A6CD68_jp(s32 month);
s32 to_atari(Npc_Shop_Mastersp* actor);
void fukubiki_before_process(Npc_Shop_Mastersp* actor);
void aSHM_talk_try(Npc_Shop_Mastersp* actor, Game_Play* game_play);
void aSHM_talk_hazure(Npc_Shop_Mastersp* actor, Game_Play* game_play);
void aSHM_talk_retry(Npc_Shop_Mastersp* actor, Game_Play* game_play);
void func_80A6D3D4_jp(Npc_Shop_Mastersp* actor, Game_Play* game_play);
void aSHM_give_player(Npc_Shop_Mastersp* actor, Game_Play* game_play);
void aSHM_talk_tamakesi(Npc_Shop_Mastersp* actor, Game_Play* game_play);
void aSHM_say_goodbye(Npc_Shop_Mastersp* actor, Game_Play* game_play);
s32 aSHM_change_talk_proc(Npc_Shop_Mastersp* actor, s32 idx);
extern ShopTalkData D_80A6E474_jp[];
void aSHM_set_force_talk_info(Actor* thisx);
extern ShopTalkData D_80A6E4F8_jp[];
void aSHM_set_norm_talk_info(Actor* thisx);
void aSHM_force_talk_request(Actor* thisx, Game_Play* game_play);
void aSHM_norm_talk_request(Actor* thisx, Game_Play* game_play);
s32 aSHM_talk_init(Actor* thisx, Game_Play* game_play);
s32 aSHM_talk_end_chk(Npc_Shop_Mastersp* actor, Game_Play* game_play);
void func_80A6D8F4_jp(Npc_Shop_Mastersp* actor, Game_Play* game_play);
void aSHM_normal_wait_common(Npc_Shop_Mastersp* actor, Game_Play* game_play);
void func_80A6DA18_jp(Npc_Shop_Mastersp* actor, Game_Play* game_play);
void func_80A6DADC_jp(Npc_Shop_Mastersp* actor, Game_Play* game_play);
void func_80A6DA80_jp(Npc_Shop_Mastersp* actor, Game_Play* game_play);
void aSHM_normal_turn(Npc_Shop_Mastersp* actor, Game_Play* game_play);
void aSHM_move(Npc_Shop_Mastersp* actor, Game_Play* game_play);
void aSHM_move_turn(Npc_Shop_Mastersp* actor, Game_Play* game_play);
void func_80A6DC04_jp(Npc_Shop_Mastersp* actor, Game_Play* game_play);
void func_80A6DC8C_jp(Npc_Shop_Mastersp* actor, Game_Play* game_play);
void func_80A6DCD0_jp(Npc_Shop_Mastersp* actor, Game_Play* game_play);
void aSHM_wait_player3(Npc_Shop_Mastersp* actor, Game_Play* game_play);
void aSHM_wait_player4(Npc_Shop_Mastersp* actor, Game_Play* game_play);
void aSHM_hirou(Npc_Shop_Mastersp* actor, Game_Play* game_play);
void func_80A6DEAC_jp(Npc_Shop_Mastersp* actor, Game_Play* game_play);
void aSHM_think_main_proc(Npc_Shop_Mastersp* actor, Game_Play* game_play);
void aSHM_normal_wait_init(Npc_Shop_Mastersp* actor, Game_Play* game_play);
void aSHM_normal_turn_init(Npc_Shop_Mastersp* actor, Game_Play* game_play);
void func_80A6E094_jp(Npc_Shop_Mastersp* actor, Game_Play* game_play);
void func_80A6E0E0_jp(Npc_Shop_Mastersp* actor, Game_Play* game_play);
void aSHM_fade_out_init(Npc_Shop_Mastersp* actor, Game_Play* game_play);
void func_80A6E13C_jp(Npc_Shop_Mastersp* actor, Game_Play* game_play);
void aSHM_happy_academy_init(Npc_Shop_Mastersp* actor, Game_Play* game_play);
void aSHM_happy_academy2_init(Npc_Shop_Mastersp* actor, Game_Play* game_play);
void aSHM_setup_think_proc(Npc_Shop_Mastersp* actor, Game_Play* game_play, s32 idx);
void aSHM_think_proc(Actor* thisx, Game_Play* game_play, s32 idx);
void aSHM_schedule_proc(Actor* thisx, Game_Play* game_play, s32 idx);
void aSHM_schedule_init_proc(Actor* thisx, Game_Play* game_play);
void aSHM_schedule_main_proc(Actor* thisx, Game_Play* game_play);
extern void aSHM_remove_gift(Npc_Shop_Mastersp*, u16);

#if 0
ActorProfile Npc_Shop_Mastersp_Profile = {
    /* */ ACTOR_NPC_SHOP_MASTERSP,
    /* */ ACTOR_PART_NPC,
    /* */ 0,
    /* */ 0xD01E,
    /* */ GAMEPLAY_KEEP,
    /* */ sizeof(Npc_Shop_Mastersp),
    /* */ aSHM_actor_ct,
    /* */ aSHM_actor_dt,
    /* */ aSHM_actor_init,
    /* */ (void*)none_proc1,
    /* */ aSHM_actor_save,
};
#endif

void aSHM_actor_ct(Actor* thisx, Game_Play* game_play) {
    Npc_Shop_Mastersp* actor = (Npc_Shop_Mastersp*)thisx;
    if (common_data.clip.unk_040->unk_BC(thisx, game_play) == 1) {
        actor->schedule_proc = aSHM_schedule_proc;
        common_data.clip.unk_040->unk_C0(thisx, game_play, &D_80A6E3C4_jp);
        func_80A6C724_jp(thisx, game_play);
        actor->melody_saved = 0;
    }
}

void aSHM_actor_save(Actor* thisx, Game_Play* game_play UNUSED) {
    mNpc_RenewalSetNpc(thisx);
}

void aSHM_actor_dt(Actor* thisx, Game_Play* game_play) {
    common_data.clip.unk_040->unk_C4(thisx, game_play);
}

void aSHM_actor_init(Actor* thisx, Game_Play* game_play) {
    common_data.clip.unk_040->unk_CC(thisx, game_play);
}

s32 aSHM_ftr_revise_x(u16 item) {
    if (mRmTp_ItemNo2FtrSize(item) == 0) {
        return -20;
    }
    return 0;
}

s32 aSHM_ftr_revise_z(u16 item) {
    if (mRmTp_ItemNo2FtrSize(item) == 2) {
        return 0;
    }
    return -40;
}

extern s32 func_800C165C_jp(void);
extern s16 D_80A6E3E0_jp[4];
extern s16 D_80A6E3E8_jp[4];

#define aSHM_set_base_position func_80A6C724_jp

void aSHM_set_base_position(Actor* thisx, Game_Play* game_play) {
    Npc_Shop_Mastersp* actor = (Npc_Shop_Mastersp*)thisx;
    s32 level = func_800C165C_jp();
    u16* item_p = LOTTERY_PRIZES;
    Actor* player = &get_player_actor_withoutCheck(game_play)->actor;
    s16* baseX = &D_80A6E3E0_jp[level];
    s16* baseZ = &D_80A6E3E8_jp[level];

    actor->points[0][0] = *baseX;
    actor->points[0][1] = *baseZ;
    thisx->world.pos.x = actor->points[0][0];
    thisx->world.pos.z = actor->points[0][1];

    actor->points[1][0] = *baseX;
    actor->points[1][1] = *baseZ - 2;
    actor->points[1][0] += aSHM_ftr_revise_x(item_p[0]);
    actor->points[1][1] += aSHM_ftr_revise_z(item_p[0]);

    actor->points[2][0] = *baseX + 80;
    actor->points[2][1] = *baseZ - 2;
    actor->points[2][0] += aSHM_ftr_revise_x(item_p[1]);
    actor->points[2][1] += aSHM_ftr_revise_z(item_p[1]);

    actor->points[3][0] = *baseX - 80;
    actor->points[3][1] = *baseZ - 2;
    actor->points[3][0] += aSHM_ftr_revise_x(item_p[2]);
    actor->points[3][1] += aSHM_ftr_revise_z(item_p[2]);

    actor->points[4][0] = actor->points[0][0] - 80;
    actor->points[4][1] = actor->points[0][1];
    actor->points[5][0] = actor->points[4][0];
    actor->points[5][1] = actor->points[4][1] + 80;
    actor->points[6][0] = actor->points[5][0] + 40;
    actor->points[6][1] = actor->points[5][1];
    actor->points[7][0] = actor->points[0][0] + 80;
    actor->points[7][1] = actor->points[0][1];
    actor->points[8][0] = actor->points[7][0];
    actor->points[8][1] = actor->points[7][1] + 80;
    actor->points[9][0] = actor->points[8][0] - 40;
    actor->points[9][1] = actor->points[8][1];
    actor->points[10][0] = player->world.pos.x;
    actor->points[10][1] = player->world.pos.z - 60.0f;
}

void aSHM_set_avoid_pos(Npc_Shop_Mastersp* actor) {
    u8* route = D_80A6E414_jp[actor->route];
    actor->route_point = route[actor->route_step];
}

void aSHM_set_start_avoid_pos(Npc_Shop_Mastersp* actor, s16 route) {
    actor->route = route;
    actor->route_step = 0;
    aSHM_set_avoid_pos(actor);
}

s32 aSHM_set_next_avoid_pos(Npc_Shop_Mastersp* actor) {
    actor->route_step++;
    if (actor->route_step < D_80A6E43C_jp[actor->route]) {
        aSHM_set_avoid_pos(actor);
        return 0;
    }
    return 1;
}

s32 aSHM_set_request_act(Npc_Shop_Mastersp* actor, u8 priority, u8 idx, u8 type, u16 arg, s16 x, s16 z) {
    s32 ret = FALSE;
    if (priority >= actor->act_priority) {
        u16 args[6];
        bzero(args, sizeof(args));
        args[0] = arg;
        args[2] = x;
        args[3] = z;
        actor->act_priority = priority;
        actor->act_idx = idx;
        actor->act_type = type;
        mem_copy((u8*)actor->act_args, (u8*)args, sizeof(args));
        ret = TRUE;
    }
    return ret;
}

void aSHM_actor_move(Actor* thisx, Game_Play* game_play) {
    common_data.clip.unk_040->unk_D0(thisx, game_play);
}

s32 player_go_away(Game_Play* game_play) {
    Player* player = get_player_actor_withoutCheck(game_play);
    if (player != NULL && SHOP_CLIP != NULL) {
        u16 front = player->itemInFront;
        if (front == 0x4081) {
            return TRUE;
        }
    }
    return FALSE;
}

s32 player_buy(Npc_Shop_Mastersp* actor, Game_Play* game_play) {
    Player* player = get_player_actor_withoutCheck(game_play);
    s32 x;
    s32 z;
    u16 item;
    if (actor->timer > 0) {
        actor->timer--;
        return FALSE;
    }
    if (player != NULL) {
        if (player->pressedAButton == TRUE) {
            mFI_Wpos2UtNum(&x, &z, player->forwardUtPos);
            item = SHOP_CLIP->get_item(x, z);
            if (item != 0 && item != 0x1F36 && item != 0xFFFF) {
                actor->timer = 10;
                return TRUE;
            }
        }
    }
    return FALSE;
}

s32 check_null_lottery(void) {
    u16* item = LOTTERY_PRIZES;
    s32 i;
    for (i = 0; i < 3; i++) {
        if (item[i] != 0 && item[i] != 0x1F36) {
            return FALSE;
        }
    }
    return TRUE;
}

#define search_lottery_ticket func_80A6CC24_jp

s32 search_lottery_ticket(s32 slot, s32 month) {
    u16 item = common_data.privateInfo->inventory.pockets[slot];
    if (mPr_GET_ITEM_COND(common_data.privateInfo->inventory.item_conditions, slot) == 0 &&
        ((item & 0xF000) >> 12) == 2 &&
        (((item - 0x2000) & 0xF00) >> 8) == 12 &&
        month == ((item >> 3) & 0xF) + 1) {
        return (item & 7) + 1;
    }
    return 0;
}

s32 check_lottery_ticket(s32 month) {
    s32 count = 0, i = 0;
    do {
        count += func_80A6CC24_jp(i, month);
        i++;
    } while (i < 15 && count < 5);
    return count >= 5;
}

void uketori_lottery_ticket_amari(s32 slot, s32 count, s32 month) {
    u16 item = common_data.privateInfo->inventory.pockets[slot];
    mPr_SetPossessionItem(common_data.privateInfo, slot, ((month - 1) << 3) | 0x2C00 | ((item & 7) - count), 0);
}

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/actors/ovl_Npc_Shop_Mastersp/ac_npc_shop_mastersp/func_80A6CD68_jp.s")

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/actors/ovl_Npc_Shop_Mastersp/ac_npc_shop_mastersp/func_80A6CE1C_jp.s")

void aSHM_remove_gift(Npc_Shop_Mastersp* actor, u16 item) {
    s32 x;
    s32 z;
    s32 furnitureId;
    aSHM_get_Fgitem_pos(item, &x, &z);
    if (common_data.clip.myRoomClip != NULL && common_data.clip.myRoomClip->getFurniture(NULL, &furnitureId, x, z, 0)) {
        common_data.clip.myRoomClip->removeFurniture(furnitureId);
    }
    actor->item_x = x;
    actor->item_z = z;
}

s32 to_atari(Npc_Shop_Mastersp* actor) {
    char name[10];
    u16* item = LOTTERY_PRIZES;
    if (item[actor->prize_idx] == 0x1F36 || item[actor->prize_idx] == 0) {
        return FALSE;
    }
    mIN_copy_name_str(name, item[actor->prize_idx]);
    mMsg_Set_item_str(mMsg_Get_base_window_p(), 0, name, 10);
    mPr_SetFreePossessionItem(common_data.privateInfo, item[actor->prize_idx], 1);
    aSHM_set_start_avoid_pos(actor, actor->prize_idx * 3);
    actor->next_state = 0x15;
    return TRUE;
}

void fukubiki_before_process(Npc_Shop_Mastersp* actor) {
    s32 value = (s32)(fqrand() * 100.0f);
    func_80A6CD68_jp(actor->month);
    aSHM_change_talk_proc(actor, 3);
    actor->next_think = 0x10;
    if (value < 5)
        actor->prize_idx = 0;
    else if (value < 15)
        actor->prize_idx = 1;
    else if (value < 35)
        actor->prize_idx = 2;
    else
        actor->prize_idx = 3;
    if (actor->prize_idx != 3 && !to_atari(actor))
        actor->prize_idx = 3;
}

void aSHM_talk_try(Npc_Shop_Mastersp* actor, Game_Play* game_play) {
    if (func_8009E908_jp(mMsg_Get_base_window_p())) {
        actor->prize_idx = mChoice_Get_ChoseNum(mChoice_Get_base_window_p());
        switch (actor->prize_idx) {
            case 0:
                if (check_lottery_ticket(actor->month)) {
                    func_8009DBA4_jp(mMsg_Get_base_window_p(), 0x10D4);
                    fukubiki_before_process(actor);
                } else {
                    func_8009DBA4_jp(mMsg_Get_base_window_p(), 0x10D3);
                    aSHM_change_talk_proc(actor, 6);
                }
                break;
            case 1:
                aSHM_change_talk_proc(actor, 6);
                break;
        }
    }
}

void aSHM_talk_hazure(Npc_Shop_Mastersp* actor, Game_Play* game_play) {
    if (mDemo_Get_OrderValue(4, 9) == 3) {
        mDemo_Set_OrderValue(4, 9, 0);
        if (check_lottery_ticket(actor->month)) {
            func_8009DBA4_jp(mMsg_Get_base_window_p(), 0x10D7);
            aSHM_change_talk_proc(actor, 2);
        } else {
            func_8009DBA4_jp(mMsg_Get_base_window_p(), 0x10D6);
            aSHM_change_talk_proc(actor, 5);
        }
    }
}

void aSHM_talk_retry(Npc_Shop_Mastersp* actor, Game_Play* game_play) {
    if (mDemo_Get_OrderValue(4, 9) == 2) {
        if (LOTTERY_CLIP != NULL)
            LOTTERY_CLIP->stop();
        actor->prize_idx = mChoice_Get_ChoseNum(mChoice_Get_base_window_p());
        mDemo_Set_OrderValue(4, 9, 0);
        switch (actor->prize_idx) {
            case 0:
                fukubiki_before_process(actor);
                break;
            case 1:
                aSHM_change_talk_proc(actor, 6);
                break;
        }
    }
}

#define aSHM_stop_player func_80A6D3D4_jp

void aSHM_stop_player(Npc_Shop_Mastersp* actor, Game_Play* play) {
    if (!mDemo_Check(7, &actor->actor) && !mDemo_Check(8, &actor->actor)) {
        s32 waiting = mPlib_get_player_actor_main_index(play) == 0x49;
        if (waiting == FALSE) {
            func_800B2C3C_jp(play, FALSE, NULL);
        } else {
            aSHM_change_talk_proc(actor, 6);
        }
    }
}

void aSHM_give_player(Npc_Shop_Mastersp* actor, Game_Play* game_play) {
    mDemo_Set_OrderValue(4, 1, 2);
    mDemo_Set_OrderValue(5, 0, LOTTERY_PRIZES[actor->prize_idx]);
    mDemo_Set_OrderValue(5, 1, 7);
    mDemo_Set_OrderValue(5, 2, 0);
    LOTTERY_PRIZES[actor->prize_idx] = 0x1F36;
    aSHM_change_talk_proc(actor, 3);
    aSHM_set_start_avoid_pos(actor, actor->route + 1);
    if (check_null_lottery() || !check_lottery_ticket(actor->month))
        actor->next_state = 11;
    else
        actor->next_state = 12;
}

void aSHM_talk_tamakesi(Npc_Shop_Mastersp* actor, Game_Play* game_play) {
    if (!mDemo_Check(8, &actor->actor) && !mDemo_Check(7, &actor->actor) && LOTTERY_CLIP != NULL)
        LOTTERY_CLIP->stop();
}

void aSHM_say_goodbye(Npc_Shop_Mastersp* actor, Game_Play* game_play) {
    MessageWindow* window = mMsg_Get_base_window_p();
    if (func_8009EA18_jp(window) == 1) {
        func_8009D4F0_jp(window);
        aSHM_change_talk_proc(actor, 8);
    }
}

void aSHM_exit_wait(Npc_Shop_Mastersp* actor, Game_Play* game_play) {
    if (func_8009D274_jp(mMsg_Get_base_window_p()) == TRUE) {
        goto_other_scene(game_play, &common_data.structureExitDoorData, TRUE);
        if (game_play->unk_1EE3 == 0) {
            mBGMPsComp_scene_mode(0xE);
            mBGMPsComp_volume_talk_end();
            mBGMPsComp_make_ps_wipe(0x428A);
        }
    }
}

s32 aSHM_change_talk_proc(Npc_Shop_Mastersp* actor, s32 idx) {
    Npc_Shop_MasterspActionFunc* proc = &D_80A6E450_jp[idx];
    actor->talk_proc = *proc;
    if (idx == 3)
        mDemo_Set_talk_return_demo_wait(1);
    if (proc == D_80A6E46C_jp)
        func_8009EA04_jp(mMsg_Get_base_window_p());
    return 1;
}

void aSHM_set_force_talk_info(Actor* thisx) {
    Npc_Shop_Mastersp* actor = (Npc_Shop_Mastersp*)thisx;
    ShopTalkData* data = &D_80A6E474_jp[actor->talk_idx];
    mDemo_Set_msg_num(data->msg);
    mDemo_Set_talk_turn(data->turn);
    mDemo_Set_camera(data->camera);
    aSHM_change_talk_proc(actor, data->proc);
    if (actor->talk_idx != 0 && actor->talk_idx != 1) {
        if (actor->melody != 0)
            actor->melody_saved = actor->melody;
        actor->melody = 0;
    }
}

void aSHM_force_talk_request(Actor* thisx, Game_Play* game_play) {
    mDemo_Request(8, thisx, aSHM_set_force_talk_info);
}

void aSHM_set_norm_talk_info(Actor* thisx) {
    Npc_Shop_Mastersp* actor = (Npc_Shop_Mastersp*)thisx;
    ShopTalkData* data = &D_80A6E4F8_jp[actor->talk_idx];
    mDemo_Set_msg_num(data->msg);
    mDemo_Set_talk_turn(data->turn);
    mDemo_Set_camera(data->camera);
    aSHM_change_talk_proc(actor, data->proc);
}

void aSHM_norm_talk_request(Actor* thisx, Game_Play* game_play) {
    mDemo_Request(7, thisx, aSHM_set_norm_talk_info);
}

s32 aSHM_talk_init(Actor* thisx, Game_Play* game_play) {
    Npc_Shop_Mastersp* actor = (Npc_Shop_Mastersp*)thisx;
    actor->talk_request = (Npc_Shop_MasterspActionFunc)none_proc1;
    mDemo_Set_ListenAble();
    mDemo_Start(thisx);
    return 1;
}

s32 aSHM_talk_end_chk(Npc_Shop_Mastersp* actor, Game_Play* game) {
    Actor* actorx = &actor->actor;
    Game_Play* game_play = game;

    s32 ret = 0;
    actor->talk_proc(actor, game_play);
    if (!mDemo_Check(8, actorx) && !mDemo_Check(7, actorx)) {
        aSHM_setup_think_proc(actor, game_play, actor->next_think);
        ret = 1;
        if (actor->melody_saved)
            actor->melody = actor->melody_saved;
    }
    return ret;
}

void aSHM_set_start_think(Npc_Shop_Mastersp* self, Game_Play* play) {
    s32 state;
    Actor* actor = &self->actor;

    if (!mLd_PlayerManKindCheck() &&
        func_8007D318_jp(0x2000000E + common_data.playerNumber)
            == TRUE) {
        state = 0x16;
    } else {
        actor->unk_144 = 55.0f;

        if (check_null_lottery()) {
            state = 1;
        } else if (ABS(actor->yawTowardsPlayer) < 4000) {
            actor->unk_144 = 100.0f;
            state = 0;
        } else {
            state = 2;
        }
    }

    aSHM_setup_think_proc(self, play, state);
}

void aSHM_normal_wait_common(Npc_Shop_Mastersp* actor, Game_Play* game_play) {
    if (player_go_away(game_play))
        aSHM_setup_think_proc(actor, game_play, 4);
    else if (player_buy(actor, game_play))
        aSHM_setup_think_proc(actor, game_play, 5);
}

#define aSHM_normal_wait func_80A6DA18_jp

void aSHM_normal_wait(Npc_Shop_Mastersp* actor, Game_Play* play) {
    Actor* actorx = &actor->actor;
    if (ABS(actorx->yawTowardsPlayer) > 4000) {
        aSHM_setup_think_proc(actor, play, 2);
        actorx->unk_144 = 55.0f;
    }
    aSHM_normal_wait_common(actor, play);
}

#define aSHM_normal_wait2 func_80A6DA80_jp

void aSHM_normal_wait2(Npc_Shop_Mastersp* actor, Game_Play* play) {
    Actor* actorx = &actor->actor;
    if (ABS(actorx->yawTowardsPlayer) > 4000) {
        actorx->unk_144 = 55.0f;
    } else {
        actorx->unk_144 = 100.0f;
    }
    aSHM_normal_wait_common(actor, play);
}

#define aSHM_normal_wait3 func_80A6DADC_jp

void aSHM_normal_wait3(Npc_Shop_Mastersp* actor, Game_Play* play) {
    Actor* actorx = &actor->actor;
    if (ABS(actorx->yawTowardsPlayer) < 4000) {
        aSHM_setup_think_proc(actor, play, 0);
        actorx->unk_144 = 100.0f;
    }
    aSHM_normal_wait_common(actor, play);
}

void aSHM_normal_turn(Npc_Shop_Mastersp* actor, Game_Play* game_play) {
    if (actor->action_status == 3)
        func_80A6D8F4_jp(actor, game_play);
}

void aSHM_move(Npc_Shop_Mastersp* actor, Game_Play* game_play) {
    if (actor->action_status == 2 || actor->action_status == 0) {
        if (aSHM_set_next_avoid_pos(actor))
            aSHM_setup_think_proc(actor, game_play, actor->next_state);
        else
            aSHM_setup_think_proc(actor, game_play, 13);
    }
}

void aSHM_move_turn(Npc_Shop_Mastersp* actor, Game_Play* game_play) {
    if (actor->action_status == 3)
        aSHM_setup_think_proc(actor, game_play, 13);
}

#define aSHM_move_player func_80A6DC04_jp

void aSHM_move_player(Npc_Shop_Mastersp* actor, Game_Play* play) {
    s32 walking = mPlib_get_player_actor_main_index(play) == 0x4A;
    if (walking == FALSE) {
        func_800B2C80_jp(play, (f32)actor->points[0][0], (f32)(actor->points[0][1] + 80), 2.0f, FALSE);
    } else {
        aSHM_setup_think_proc(actor, play, 0x11);
    }
}

#define aSHM_wait_player func_80A6DC8C_jp

void aSHM_wait_player(Npc_Shop_Mastersp* actor, Game_Play* play) {
    s32 walking = mPlib_get_player_actor_main_index(play) == 0x4A;
    if (walking == FALSE) {
        aSHM_setup_think_proc(actor, play, 0x12);
    }
}

void aSHM_wait_player2(Npc_Shop_Mastersp* self, Game_Play* play) {
    xyz_t pos;
    s32 rotating = mPlib_get_player_actor_main_index(play) == 0x54;

    if (rotating == FALSE) {
        pos.x = self->points[0][0];
        pos.y = self->actor.world.pos.y;
        pos.z = self->points[0][1] + 78;
        func_800B2908_jp(play, &pos, -0x8000);
    } else {
        aSHM_setup_think_proc(self, play, 0x13);
    }
}

void aSHM_wait_player3(Npc_Shop_Mastersp* actor, Game_Play* game_play) {
    if (func_800B5598_jp()) {
        aSHM_setup_think_proc(actor, game_play, 20);
        if (LOTTERY_CLIP != NULL)
            LOTTERY_CLIP->start(actor->prize_idx);
    }
}

void aSHM_wait_player4(Npc_Shop_Mastersp* actor, Game_Play* game_play) {
    if (!func_800B5598_jp())
        aSHM_setup_think_proc(actor, game_play, actor->prize_idx + 6);
}

void aSHM_hirou(Npc_Shop_Mastersp* actor, Game_Play* game_play) {
    if (actor->timer == 10)
        aSHM_remove_gift(actor, LOTTERY_PRIZES[actor->prize_idx]);
    if (actor->timer > 0)
        actor->timer--;
    else {
        func_8008A81C_jp(0x1F36, actor->item_x, actor->item_z, 0);
        aSHM_set_start_avoid_pos(actor, actor->route + 1);
        actor->next_state = 10;
        aSHM_setup_think_proc(actor, game_play, 14);
    }
}

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/actors/ovl_Npc_Shop_Mastersp/ac_npc_shop_mastersp/func_80A6DEAC_jp.s")

void aSHM_think_main_proc(Npc_Shop_Mastersp* actor, Game_Play* game_play) {
    if (actor->think == 24)
        actor->think_main(actor, game_play);
    else if (actor->think == 0 || actor->think == 1 || actor->think == 2)
        actor->think_main(actor, game_play);
    else if (actor->action_step == 255)
        actor->think_main(actor, game_play);
    else if (actor->action_status == 2)
        actor->turn_angle = 0x1000;
}

void aSHM_think_init_proc(Npc_Shop_Mastersp* actor, Game_Play* game_play) {
    Npc_Shop_Mastersp* self = actor;
    lbRTC_time_c time = common_data.time.rtcTime;

    self->actor.colStatus.mass = 0xFE;
    self->hide_request = FALSE;
    aSHM_set_start_think(self, game_play);
    self->month = time.month;
}

void aSHM_normal_wait_init(Npc_Shop_Mastersp* actor, Game_Play* game_play) {
    aSHM_set_request_act(actor, 4, 0, 2, 1, 0, 0);
}

void aSHM_normal_turn_init(Npc_Shop_Mastersp* actor, Game_Play* game_play) {
    aSHM_set_request_act(actor, 4, 3, 3, 0, (s32)actor->actor.world.pos.x, (s32)(actor->actor.world.pos.z + 10.0f));
}

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/actors/ovl_Npc_Shop_Mastersp/ac_npc_shop_mastersp/func_80A6E094_jp.s")

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/actors/ovl_Npc_Shop_Mastersp/ac_npc_shop_mastersp/func_80A6E0E0_jp.s")

void aSHM_fade_out_init(Npc_Shop_Mastersp* actor, Game_Play* game_play) {
}

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/actors/ovl_Npc_Shop_Mastersp/ac_npc_shop_mastersp/func_80A6E13C_jp.s")

void aSHM_happy_academy_init(Npc_Shop_Mastersp* actor, Game_Play* game_play) {
    actor->next_state = 23;
    aSHM_set_start_avoid_pos(actor, 9);
}

void aSHM_happy_academy2_init(Npc_Shop_Mastersp* actor, Game_Play* game_play) {
    func_8007D2B8_jp(common_data.playerNumber + 0x2000000E);
    actor->next_state = 24;
    aSHM_set_start_avoid_pos(actor, 5);
}

void aSHM_setup_think_proc(Npc_Shop_Mastersp* actor, Game_Play* game_play, s32 idx) {
    ShopThinkData* data = &D_80A6E51C_jp[idx];
    actor->think = idx;
    actor->think_main = data->main;
    actor->talk_request = data->talk;
    actor->talk_idx = data->talk_idx;
    actor->next_think = data->next;
    data->init(actor, game_play);
}

void aSHM_think_proc(Actor* thisx, Game_Play* game_play, s32 idx) {
    D_80A6E6AC_jp[idx]((Npc_Shop_Mastersp*)thisx, game_play);
}

void aSHM_schedule_init_proc(Actor* thisx, Game_Play* game_play) {
    ((Npc_Shop_Mastersp*)thisx)->think_proc = aSHM_think_proc;
    common_data.clip.unk_040->unk_110(thisx, game_play, 6, 0);
}

void aSHM_schedule_main_proc(Actor* thisx, Game_Play* game_play) {
    if (!common_data.clip.unk_040->unk_110(thisx, game_play, -1, 1))
        common_data.clip.unk_040->unk_110(thisx, game_play, -1, 2);
}

void aSHM_schedule_proc(Actor* thisx, Game_Play* game_play, s32 idx) {
    D_80A6E6B4_jp[idx]((Npc_Shop_Mastersp*)thisx, game_play);
}

void aSHM_actor_draw(Actor* thisx, Game_Play* game_play) {
    common_data.clip.unk_040->unk_E4(thisx, game_play);
}
