#include "ac_npc_conv_master.h"
#include "m_lib.h"
#include "m_actor_dlftbls.h"
#include "m_object.h"
#include "m_field_info.h"
#include "m_player_lib.h"
#include "m_common_data.h"
#include "m_collision_bg.h"
#include "m_demo.h"
#include "m_msg_main.h"
#include "m_item_name.h"
#include "6B3DC0.h"
#include "overlays/gamestates/ovl_play/m_play.h"

void aNCM_actor_ct(Actor* thisx, Game_Play* game_play);
void aNCM_actor_dt(Actor* thisx, Game_Play* game_play);
void aNCM_actor_init(Actor* thisx, Game_Play* game_play);
void aNCM_actor_save(Actor* thisx, Game_Play* game_play);

#if 0
ActorProfile Npc_Conv_Master_Profile = {
    /* */ ACTOR_NPC_CONV_MASTER,
    /* */ ACTOR_PART_NPC,
    /* */ 0,
    /* */ 0xD009,
    /* */ GAMEPLAY_KEEP,
    /* */ sizeof(Npc_Conv_Master),
    /* */ aNCM_actor_ct,
    /* */ aNCM_actor_dt,
    /* */ aNCM_actor_init,
    /* */ (void*)none_proc1,
    /* */ aNCM_actor_save,
};
#endif

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/actors/ovl_Npc_Conv_Master/ac_npc_conv_master/aNCM_actor_ct.s")

void aNCM_actor_save(Actor* thisx, Game_Play* game_play) {
    common_data.clip.unk_040->unk_C8(thisx, game_play);
}

void aNCM_actor_dt(Actor* thisx, Game_Play* game_play) {
    common_data.clip.unk_040->unk_C4(thisx, game_play);
}

void aNCM_actor_init(Actor* thisx, Game_Play* game_play) {
    common_data.clip.unk_040->unk_CC(thisx, game_play);
}

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/actors/ovl_Npc_Conv_Master/ac_npc_conv_master/func_809A5D44_jp.s")

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/actors/ovl_Npc_Conv_Master/ac_npc_conv_master/func_809A5D98_jp.s")

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/actors/ovl_Npc_Conv_Master/ac_npc_conv_master/func_809A5E38_jp.s")

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/actors/ovl_Npc_Conv_Master/ac_npc_conv_master/func_809A5E6C_jp.s")

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/actors/ovl_Npc_Conv_Master/ac_npc_conv_master/func_809A5F04_jp.s")

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/actors/ovl_Npc_Conv_Master/ac_npc_conv_master/func_809A5FC8_jp.s")

void func_809A6008_jp(Npc_Conv_Master* self, s32 action) {
    extern s32 D_809A97C0_jp[][2];
    s32* entry = D_809A97C0_jp[action];

    common_data.clip.unk_040->unk_104(&self->actor, entry[0], entry[1], action);
}

void func_809A604C_jp(Actor* actor) {
    mCoBG_BgCheckControll(NULL, actor, 8.0f, 0.0f, TRUE, FALSE, FALSE);
}

void func_809A6088_jp(Npc_Conv_Master* self) {
    s32 count = self->countdown;

    if (count < 0) {
        count = 90;
    } else if (count != 0) {
        count--;
    }
    self->countdown = count;
}

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/actors/ovl_Npc_Conv_Master/ac_npc_conv_master/func_809A60B4_jp.s")

void func_809A6138_jp(void) {
    extern void func_8009D1A8_jp(void);

    func_8009D1A8_jp();
    mDemo_Set_ListenAble();
}

void func_809A6160_jp(Npc_Conv_Master* self, Game_Play* play) {
    extern void func_80061280_jp(Game_Play*, struct Player*, xyz_t*, s32);
    xyz_t position;
    struct Player* player = get_player_actor_withoutCheck(play);

    mFI_UtNum2CenterWpos(&position, self->destinationTileX, self->destinationTileZ);
    position.y = mCoBG_GetBgY_OnlyCenter_FromWpos2(position, -40.0f);
    func_80061280_jp(play, player, &position, 5);
}

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/actors/ovl_Npc_Conv_Master/ac_npc_conv_master/func_809A61E0_jp.s")

void func_809A6288_jp(Actor* actor) {
    if (mDemo_Check(DEMO_TYPE_SPEAK, actor) == TRUE || mDemo_Check(DEMO_TYPE_TALK, actor) == TRUE) {
        common_data.clip.unk_040->unk_100(actor);
    }
}

void func_809A62E4_jp(Npc_Conv_Master* self) {
    self->actor.speed = 0.0f;
    self->movementTuning.x = 0.0f;
    self->movementTuning.y = 0.0f;
    self->movementTuning.z = 0.0f;
}

void func_809A6304_jp(Npc_Conv_Master* self) {
    self->movementTuning.x = 1.0f;
    self->movementTuning.y = 0.1f;
    self->movementTuning.z = 0.2f;
}

void func_809A6330_jp(Npc_Conv_Master* self) {
    self->movementTuning.x = 4.0f;
    self->movementTuning.y = 0.4f;
    self->movementTuning.z = 0.8f;
}

void func_809A635C_jp(mHm_hs_c* home) {
    home->renovationYear = common_data.time.rtcTime.year;
    home->renovationMonth = common_data.time.rtcTime.month;
    home->renovationDay = common_data.time.rtcTime.day;
}

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/actors/ovl_Npc_Conv_Master/ac_npc_conv_master/func_809A6384_jp.s")

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/actors/ovl_Npc_Conv_Master/ac_npc_conv_master/func_809A6410_jp.s")

void func_809A644C_jp(void) {
    char daysText[2];
    lbRTC_day_t days = lbRTC_GetDaysByMonth(common_data.time.rtcTime.year, common_data.time.rtcTime.month);

    mFont_UnintToString(daysText, days, sizeof(daysText), TRUE, FALSE);
    mMsg_Set_free_str(mMsg_Get_base_window_p(), 5, daysText, sizeof(daysText));
}

void func_809A64AC_jp(u32 value, s32 slot) {
    char text[10];

    mFont_UnintToString(text, value, sizeof(text), TRUE, FALSE);
    mMsg_Set_free_str(mMsg_Get_base_window_p(), slot, text, sizeof(text));
}

void func_809A6500_jp(u16 item, s32 slot) {
    char name[10];

    mIN_copy_name_str(name, item);
    mMsg_Set_item_str(mMsg_Get_base_window_p(), slot, name, sizeof(name));
}

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/actors/ovl_Npc_Conv_Master/ac_npc_conv_master/func_809A6548_jp.s")

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/actors/ovl_Npc_Conv_Master/ac_npc_conv_master/func_809A6598_jp.s")

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/actors/ovl_Npc_Conv_Master/ac_npc_conv_master/func_809A666C_jp.s")

void func_809A67AC_jp(Npc_Conv_Master* self, Actor* player) {
    extern s32 func_809A5D98_jp(xyz_t position);
    Actor* actor = &self->actor;

    self->zone = func_809A5D98_jp(actor->world.pos);
    if (player != NULL) {
        self->playerZone = func_809A5D98_jp(player->world.pos);
    }
}

void func_809A6828_jp(Npc_Conv_Master* self) {
    self->playerAngle = self->actor.yawTowardsPlayer;
}

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/actors/ovl_Npc_Conv_Master/ac_npc_conv_master/func_809A6838_jp.s")

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/actors/ovl_Npc_Conv_Master/ac_npc_conv_master/func_809A6908_jp.s")

void func_809A6A00_jp(u32 price) {
    extern u32 func_809A6908_jp(u32 total, u32 price);
    u32 wallet = common_data.privateInfo->inventory.wallet;

    if (wallet < price) {
        wallet = func_809A6908_jp(wallet, price);
    } else {
        wallet -= price;
    }
    common_data.privateInfo->inventory.wallet = wallet;
}

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/actors/ovl_Npc_Conv_Master/ac_npc_conv_master/func_809A6A54_jp.s")

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/actors/ovl_Npc_Conv_Master/ac_npc_conv_master/func_809A6AFC_jp.s")

s32 func_809A6BF8_jp(u16 item) {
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

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/actors/ovl_Npc_Conv_Master/ac_npc_conv_master/func_809A6C94_jp.s")

s32 func_809A6CE4_jp(u16 item) {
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

s32 func_809A6D38_jp(s32 message) {
    if (message < 0) {
        message = 0x82A;
    } else if (message >= 100) {
        message += 0x2BAF;
    } else {
        message += 0x107B;
    }
    return message;
}

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/actors/ovl_Npc_Conv_Master/ac_npc_conv_master/func_809A6D68_jp.s")

void func_809A6D98_jp(MessageWindow* window, Npc_Conv_Master* self, s32 choice) {
    extern s32 func_8009E658_jp(MessageWindow*, s32);

    func_8009E658_jp(window, choice);
    self->choice = choice;
}

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/actors/ovl_Npc_Conv_Master/ac_npc_conv_master/func_809A6DC8_jp.s")

void func_809A6ED8_jp(Npc_Conv_Master* self) {
    extern void func_809A6548_jp(Npc_Conv_Master* self);
    extern void func_809A6DC8_jp(void);
    extern s32 func_809A6D38_jp(s32 message);

    func_809A6548_jp(self);
    func_809A6DC8_jp();
    mDemo_Set_camera(1);
    mDemo_Set_msg_num(func_809A6D38_jp(40));
}

void func_809A6F18_jp(Npc_Conv_Master* self) {
    extern void func_809A6548_jp(Npc_Conv_Master* self);
    extern void func_809A6DC8_jp(void);
    extern s32 func_809A6D38_jp(s32 message);

    func_809A6548_jp(self);
    func_809A6DC8_jp();
    mDemo_Set_camera(12);
    mDemo_Set_msg_num(func_809A6D38_jp(18));
}

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/actors/ovl_Npc_Conv_Master/ac_npc_conv_master/func_809A6F58_jp.s")

void func_809A6FD0_jp(Npc_Conv_Master* unused) {
    extern s32 func_809A6D38_jp(s32 message);

    mDemo_Set_msg_num(func_809A6D38_jp(23));
}

void func_809A6FFC_jp(Npc_Conv_Master* unused) {
    extern s32 func_809A6D38_jp(s32 message);

    mDemo_Set_msg_num(func_809A6D38_jp(17));
}

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/actors/ovl_Npc_Conv_Master/ac_npc_conv_master/func_809A7028_jp.s")

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/actors/ovl_Npc_Conv_Master/ac_npc_conv_master/func_809A7348_jp.s")

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/actors/ovl_Npc_Conv_Master/ac_npc_conv_master/func_809A759C_jp.s")

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/actors/ovl_Npc_Conv_Master/ac_npc_conv_master/func_809A7614_jp.s")

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/actors/ovl_Npc_Conv_Master/ac_npc_conv_master/func_809A7680_jp.s")

void func_809A7820_jp(Npc_Conv_Master* self, Game_Play* play) {
    extern void func_809A9548_jp(Npc_Conv_Master*, Game_Play*, s32);

    if (self->actor.world.pos.z > 260.0f) {
        self->actor.world.pos.z = 260.0f;
        func_809A9548_jp(self, play, 0x2);
    }
}

void func_809A7860_jp(Npc_Conv_Master* self, Game_Play* play) {
    extern void func_809A9548_jp(Npc_Conv_Master*, Game_Play*, s32);

    if (!mDemo_Check(8, &self->actor) && !mDemo_Check(7, &self->actor)) {
        self->unk_930 = 0;
        func_809A9548_jp(self, play, 0x22);
    }
}

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/actors/ovl_Npc_Conv_Master/ac_npc_conv_master/func_809A78B8_jp.s")

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/actors/ovl_Npc_Conv_Master/ac_npc_conv_master/func_809A79FC_jp.s")

void func_809A7AFC_jp(Npc_Conv_Master* self) {
    mDemo_Set_msg_num(func_809A6D38_jp(0x17));
    mDemo_Set_talk_turn(0);
}

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/actors/ovl_Npc_Conv_Master/ac_npc_conv_master/func_809A7B30_jp.s")

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/actors/ovl_Npc_Conv_Master/ac_npc_conv_master/func_809A7BA8_jp.s")

void func_809A7CE4_jp(Npc_Conv_Master* self, Game_Play* play) {
    extern void func_809A9548_jp(Npc_Conv_Master*, Game_Play*, s32);

    if (!mDemo_Check(8, &self->actor) && !mDemo_Check(7, &self->actor)) {
        self->offeredItem = 0;
        func_809A9548_jp(self, play, 0x22);
    }
}

void func_809A7D3C_jp(Npc_Conv_Master* self, Game_Play* play) {
    extern void func_809A9548_jp(Npc_Conv_Master*, Game_Play*, s32);

    extern s32 func_8009E908_jp(MessageWindow*);

    if (mDemo_Get_OrderValue(4, 9) != 0 && func_8009E908_jp(mMsg_Get_base_window_p())) {
        mDemo_Set_OrderValue(4, 9, 0);
        func_809A9548_jp(self, play, self->action + 1);
    }
}

void func_809A7DA8_jp(Npc_Conv_Master* self, Game_Play* play) {
    extern void func_809A9548_jp(Npc_Conv_Master*, Game_Play*, s32);

    extern s32 func_8009D274_jp(MessageWindow*);

    if (func_8009D274_jp(mMsg_Get_base_window_p()) == TRUE) {
        func_809A9548_jp(self, play, self->action + 1);
    }
}

void func_809A7DF4_jp(Npc_Conv_Master* self, Game_Play* play) {
    extern void func_809A9548_jp(Npc_Conv_Master*, Game_Play*, s32);

    if (play->submenu.unk_DC == FALSE) {
        func_809A9548_jp(self, play, self->action + 1);
    }
}

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/actors/ovl_Npc_Conv_Master/ac_npc_conv_master/func_809A7E24_jp.s")

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/actors/ovl_Npc_Conv_Master/ac_npc_conv_master/func_809A7EEC_jp.s")

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/actors/ovl_Npc_Conv_Master/ac_npc_conv_master/func_809A7F88_jp.s")

void func_809A81B0_jp(Npc_Conv_Master* self, Game_Play* play) {
    extern void func_809A9548_jp(Npc_Conv_Master*, Game_Play*, s32);

    extern s32 func_8009E908_jp(MessageWindow*);

    s32 order = mDemo_Get_OrderValue(4, 9);
    MessageWindow* window = mMsg_Get_base_window_p();

    if (order != 0 && func_8009E908_jp(window) == TRUE) {
        mDemo_Set_OrderValue(4, 9, 0);
        func_809A9548_jp(self, play, 0x10);
    }
}

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/actors/ovl_Npc_Conv_Master/ac_npc_conv_master/func_809A8224_jp.s")

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/actors/ovl_Npc_Conv_Master/ac_npc_conv_master/func_809A830C_jp.s")

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/actors/ovl_Npc_Conv_Master/ac_npc_conv_master/func_809A83A0_jp.s")

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/actors/ovl_Npc_Conv_Master/ac_npc_conv_master/func_809A847C_jp.s")

void func_809A858C_jp(Npc_Conv_Master* self, Game_Play* play) {
    extern void func_809A9548_jp(Npc_Conv_Master*, Game_Play*, s32);

    if (mDemo_Get_OrderValue(4, 9) != 0) {
        mDemo_Set_OrderValue(4, 9, 0);
        func_809A9548_jp(self, play, 0x18);
    }
}

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/actors/ovl_Npc_Conv_Master/ac_npc_conv_master/func_809A85DC_jp.s")

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/actors/ovl_Npc_Conv_Master/ac_npc_conv_master/func_809A86A0_jp.s")

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/actors/ovl_Npc_Conv_Master/ac_npc_conv_master/func_809A8850_jp.s")

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/actors/ovl_Npc_Conv_Master/ac_npc_conv_master/func_809A8904_jp.s")

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/actors/ovl_Npc_Conv_Master/ac_npc_conv_master/func_809A8AD4_jp.s")

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/actors/ovl_Npc_Conv_Master/ac_npc_conv_master/func_809A8B3C_jp.s")

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/actors/ovl_Npc_Conv_Master/ac_npc_conv_master/func_809A8B94_jp.s")

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/actors/ovl_Npc_Conv_Master/ac_npc_conv_master/func_809A8C00_jp.s")

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/actors/ovl_Npc_Conv_Master/ac_npc_conv_master/func_809A8C6C_jp.s")

void func_809A8D08_jp(Npc_Conv_Master* self) {
    mDemo_Set_msg_num(func_809A6D38_jp(0x23));
    mDemo_Set_camera(0x1);
}

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/actors/ovl_Npc_Conv_Master/ac_npc_conv_master/func_809A8D3C_jp.s")

void func_809A8DD4_jp(Npc_Conv_Master* self, Game_Play* play) {
    extern void func_809A9548_jp(Npc_Conv_Master*, Game_Play*, s32);

    extern s32 func_8009EA18_jp(MessageWindow*);
    extern void func_8009D4F0_jp(MessageWindow*);
    MessageWindow* window = mMsg_Get_base_window_p();

    if (func_8009EA18_jp(window) == TRUE) {
        func_8009D4F0_jp(window);
        func_809A9548_jp(self, play, 0x2A);
    }
}

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/actors/ovl_Npc_Conv_Master/ac_npc_conv_master/func_809A8E2C_jp.s")

void func_809A8EA0_jp(Npc_Conv_Master* self, Game_Play* play) {
    func_809A6304_jp(self);
}

void func_809A8EC4_jp(Npc_Conv_Master* self, Game_Play* play) {
    self->nextZone = self->zone;
    func_809A62E4_jp(self);
}

void func_809A8EEC_jp(Npc_Conv_Master* self, Game_Play* play) {
    mDemo_Set_OrderValue(4, 9, 0);
    func_809A6304_jp(self);
}

void func_809A8F24_jp(Npc_Conv_Master* self, Game_Play* play) {
    mDemo_Set_OrderValue(4, 9, 0);
}

void func_809A8F54_jp(Npc_Conv_Master* self, Game_Play* play) {
    mDemo_Set_OrderValue(4, 9, 0);
    func_809A62E4_jp(self);
}

void func_809A8F8C_jp(Npc_Conv_Master* self, Game_Play* play) {
    mDemo_Set_OrderValue(4, 9, 0);
}

void func_809A8FBC_jp(Npc_Conv_Master* self, Game_Play* play) {
    extern void func_8009D4F0_jp(MessageWindow* window);

    func_8009D4F0_jp(mMsg_Get_base_window_p());
}

void func_809A8FEC_jp(Npc_Conv_Master* self, Game_Play* play) {
    mSM_open_submenu(&play->submenu, SUBMENU_PROGRAM_1, 5, 0);
    self->nextAction = 0xC;
}

void func_809A902C_jp(Npc_Conv_Master* self, Game_Play* play) {
    extern void func_8009D620_jp(MessageWindow* window);

    func_8009D620_jp(mMsg_Get_base_window_p());
}

void func_809A905C_jp(Npc_Conv_Master* self, Game_Play* play) {
    mDemo_Set_OrderValue(4, 9, 0);
}

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/actors/ovl_Npc_Conv_Master/ac_npc_conv_master/func_809A908C_jp.s")

void func_809A9170_jp(Npc_Conv_Master* self, Game_Play* play) {
    mDemo_Set_OrderValue(4, 9, 0);
}

void func_809A91A0_jp(Npc_Conv_Master* self, Game_Play* play) {
    mSM_open_submenu(&play->submenu, SUBMENU_PROGRAM_CATALOG, 0, 0);
    self->nextAction = 0x15;
}

void func_809A91E0_jp(Npc_Conv_Master* self, Game_Play* play) {
    extern u32 func_800C0194_jp(u16 item);

    func_809A64AC_jp(func_800C0194_jp(self->unk_95E), 3);
}

void func_809A9218_jp(Npc_Conv_Master* self, Game_Play* play) {
    mDemo_Set_OrderValue(4, 9, 0);
    func_809A62E4_jp(self);
}

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/actors/ovl_Npc_Conv_Master/ac_npc_conv_master/func_809A9250_jp.s")

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/actors/ovl_Npc_Conv_Master/ac_npc_conv_master/func_809A9338_jp.s")

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/actors/ovl_Npc_Conv_Master/ac_npc_conv_master/func_809A9360_jp.s")

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/actors/ovl_Npc_Conv_Master/ac_npc_conv_master/func_809A93B8_jp.s")

void func_809A93F4_jp(Npc_Conv_Master* self, Game_Play* play) {
    self->offeredItem = 0;
}

void func_809A9404_jp(Npc_Conv_Master* self, Game_Play* play) {
    func_809A62E4_jp(self);
}

void func_809A9428_jp(Npc_Conv_Master* self, Game_Play* play) {
    extern void func_8009E9E8_jp(MessageWindow* window);

    func_8009E9E8_jp(mMsg_Get_base_window_p());
}

void func_809A9458_jp(Npc_Conv_Master* self, Game_Play* play) {
    func_809A62E4_jp(self);
}

void func_809A947C_jp(Npc_Conv_Master* self, Game_Play* play) {
    func_809A6304_jp(self);
}

void func_809A94A0_jp(Npc_Conv_Master* self, Game_Play* play) {
    func_809A6330_jp(self);
}

void func_809A94C4_jp(Npc_Conv_Master* self, Game_Play* play) {
    func_809A62E4_jp(self);
}

void func_809A94E8_jp(Npc_Conv_Master* self, Game_Play* play) {
    extern void func_8009EA04_jp(MessageWindow* window);

    func_8009EA04_jp(mMsg_Get_base_window_p());
}

void func_809A9518_jp(Npc_Conv_Master* self, Game_Play* play, s32 action) {
    extern Npc_Conv_MasterActionFunc D_809A9E00_jp[];

    D_809A9E00_jp[action](self, play);
}

void func_809A9548_jp(Npc_Conv_Master* self, Game_Play* play, s32 action) {
    extern Npc_Conv_MasterActionFunc D_809A9EAC_jp[];
    extern void func_809A6008_jp(Npc_Conv_Master*, s32);

    self->action = action;
    self->actionFunc = D_809A9EAC_jp[action];
    func_809A6008_jp(self, action);
    func_809A9518_jp(self, play, action);
}

void func_809A959C_jp(Npc_Conv_Master* self, Game_Play* play) {
    extern void func_809A61E0_jp(Npc_Conv_Master*, Game_Play*);
    s32 unusedStack[2]; /* Retain the original IDO stack frame. */
    Actor* player = (Actor*)get_player_actor_withoutCheck(play);

    common_data.clip.unk_040->unk_D4(&self->actor, play);
    func_809A604C_jp(&self->actor);
    func_809A67AC_jp(self, player);
    func_809A6828_jp(self);
    func_809A6288_jp(&self->actor);
    self->actionFunc(self, play);
    common_data.clip.unk_040->unk_D8(&self->actor, play);
    func_809A61E0_jp(self, play);
}

void func_809A9650_jp(Actor* actor, Game_Play* play) {
    common_data.clip.unk_040->unk_E4(actor, play);
}
