#include "ac_npc_depart_master.h"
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

void aNDM_actor_ct(Actor* thisx, Game_Play* game_play);
void aNDM_actor_dt(Actor* thisx, Game_Play* game_play);
void aNDM_actor_init(Actor* thisx, Game_Play* game_play);
void aNDM_actor_save(Actor* thisx, Game_Play* game_play);

#if 0
ActorProfile Npc_Depart_Master_Profile = {
    /* */ ACTOR_NPC_DEPART_MASTER,
    /* */ ACTOR_PART_NPC,
    /* */ 0,
    /* */ 0xD00B,
    /* */ GAMEPLAY_KEEP,
    /* */ sizeof(Npc_Depart_Master),
    /* */ aNDM_actor_ct,
    /* */ aNDM_actor_dt,
    /* */ aNDM_actor_init,
    /* */ (void*)none_proc1,
    /* */ aNDM_actor_save,
};
#endif

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/actors/ovl_Npc_Depart_Master/ac_npc_depart_master/aNDM_actor_ct.s")

void aNDM_actor_save(Actor* thisx, Game_Play* game_play) {
    common_data.clip.unk_040->unk_C8(thisx, game_play);
}

void aNDM_actor_dt(Actor* thisx, Game_Play* game_play) {
    common_data.clip.unk_040->unk_C4(thisx, game_play);
}

void aNDM_actor_init(Actor* thisx, Game_Play* game_play) {
    common_data.clip.unk_040->unk_CC(thisx, game_play);
}

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/actors/ovl_Npc_Depart_Master/ac_npc_depart_master/func_809AA65C_jp.s")

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/actors/ovl_Npc_Depart_Master/ac_npc_depart_master/func_809AA690_jp.s")

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/actors/ovl_Npc_Depart_Master/ac_npc_depart_master/func_809AA734_jp.s")

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/actors/ovl_Npc_Depart_Master/ac_npc_depart_master/func_809AA764_jp.s")

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/actors/ovl_Npc_Depart_Master/ac_npc_depart_master/func_809AA7FC_jp.s")

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/actors/ovl_Npc_Depart_Master/ac_npc_depart_master/func_809AA8C0_jp.s")

void func_809AA928_jp(Npc_Depart_Master* self, s32 action) {
    extern s32 D_809AE0B4_jp[][2];
    s32* entry = D_809AE0B4_jp[action];

    common_data.clip.unk_040->unk_104(&self->actor, entry[0], entry[1], action);
}

void func_809AA96C_jp(Actor* actor) {
    mCoBG_BgCheckControll(NULL, actor, 8.0f, 0.0f, TRUE, FALSE, FALSE);
}

void func_809AA9A8_jp(Npc_Depart_Master* self) {
    s32 count = self->countdown;

    if (count < 0) {
        count = 90;
    } else if (count != 0) {
        count--;
    }
    self->countdown = count;
}

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/actors/ovl_Npc_Depart_Master/ac_npc_depart_master/func_809AA9D4_jp.s")

void func_809AAA58_jp(void) {
    extern void func_8009D1A8_jp(void);

    func_8009D1A8_jp();
    mDemo_Set_ListenAble();
}

void func_809AAA80_jp(Npc_Depart_Master* self, Game_Play* play) {
    extern void func_80061280_jp(Game_Play*, struct Player*, xyz_t*, s32);
    xyz_t position;
    struct Player* player = get_player_actor_withoutCheck(play);

    mFI_UtNum2CenterWpos(&position, self->destinationTileX, self->destinationTileZ);
    position.y = mCoBG_GetBgY_OnlyCenter_FromWpos2(position, -40.0f);
    func_80061280_jp(play, player, &position, 5);
}

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/actors/ovl_Npc_Depart_Master/ac_npc_depart_master/func_809AAB00_jp.s")

void func_809AABA8_jp(Actor* actor) {
    if (mDemo_Check(DEMO_TYPE_SPEAK, actor) == TRUE || mDemo_Check(DEMO_TYPE_TALK, actor) == TRUE) {
        common_data.clip.unk_040->unk_100(actor);
    }
}

void func_809AAC04_jp(Npc_Depart_Master* self) {
    self->actor.speed = 0.0f;
    self->movementTuning.x = 0.0f;
    self->movementTuning.y = 0.0f;
    self->movementTuning.z = 0.0f;
}

void func_809AAC24_jp(Npc_Depart_Master* self) {
    self->movementTuning.x = 1.0f;
    self->movementTuning.y = 0.1f;
    self->movementTuning.z = 0.2f;
}

void func_809AAC50_jp(Npc_Depart_Master* self) {
    self->movementTuning.x = 4.0f;
    self->movementTuning.y = 0.4f;
    self->movementTuning.z = 0.8f;
}

void func_809AAC7C_jp(mHm_hs_c* home) {
    home->renovationYear = common_data.time.rtcTime.year;
    home->renovationMonth = common_data.time.rtcTime.month;
    home->renovationDay = common_data.time.rtcTime.day;
}

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/actors/ovl_Npc_Depart_Master/ac_npc_depart_master/func_809AACA4_jp.s")

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/actors/ovl_Npc_Depart_Master/ac_npc_depart_master/func_809AAD30_jp.s")

void func_809AAD6C_jp(void) {
    char daysText[2];
    lbRTC_day_t days = lbRTC_GetDaysByMonth(common_data.time.rtcTime.year, common_data.time.rtcTime.month);

    mFont_UnintToString(daysText, days, sizeof(daysText), TRUE, FALSE);
    mMsg_Set_free_str(mMsg_Get_base_window_p(), 5, daysText, sizeof(daysText));
}

void func_809AADCC_jp(u32 value, s32 slot) {
    char text[10];

    mFont_UnintToString(text, value, sizeof(text), TRUE, FALSE);
    mMsg_Set_free_str(mMsg_Get_base_window_p(), slot, text, sizeof(text));
}

void func_809AAE20_jp(u16 item, s32 slot) {
    char name[10];

    mIN_copy_name_str(name, item);
    mMsg_Set_item_str(mMsg_Get_base_window_p(), slot, name, sizeof(name));
}

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/actors/ovl_Npc_Depart_Master/ac_npc_depart_master/func_809AAE68_jp.s")

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/actors/ovl_Npc_Depart_Master/ac_npc_depart_master/func_809AAEB8_jp.s")

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/actors/ovl_Npc_Depart_Master/ac_npc_depart_master/func_809AAF8C_jp.s")

void func_809AB0CC_jp(Npc_Depart_Master* self, Actor* player) {
    extern s32 func_809AA690_jp(xyz_t position);
    Actor* actor = &self->actor;

    self->zone = func_809AA690_jp(actor->world.pos);
    if (player != NULL) {
        self->playerZone = func_809AA690_jp(player->world.pos);
    }
}

void func_809AB148_jp(Npc_Depart_Master* self) {
    self->playerAngle = self->actor.yawTowardsPlayer;
}

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/actors/ovl_Npc_Depart_Master/ac_npc_depart_master/func_809AB158_jp.s")

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/actors/ovl_Npc_Depart_Master/ac_npc_depart_master/func_809AB228_jp.s")

void func_809AB320_jp(u32 price) {
    extern u32 func_809AB228_jp(u32 total, u32 price);
    u32 wallet = common_data.privateInfo->inventory.wallet;

    if (wallet < price) {
        wallet = func_809AB228_jp(wallet, price);
    } else {
        wallet -= price;
    }
    common_data.privateInfo->inventory.wallet = wallet;
}

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/actors/ovl_Npc_Depart_Master/ac_npc_depart_master/func_809AB374_jp.s")

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/actors/ovl_Npc_Depart_Master/ac_npc_depart_master/func_809AB41C_jp.s")

s32 func_809AB518_jp(u16 item) {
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

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/actors/ovl_Npc_Depart_Master/ac_npc_depart_master/func_809AB5B4_jp.s")

s32 func_809AB604_jp(u16 item) {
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

s32 func_809AB658_jp(s32 message) {
    if (message < 0) {
        message = 0x82A;
    } else if (message >= 100) {
        message += 0x2BAF;
    } else {
        message += 0x107B;
    }
    return message;
}

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/actors/ovl_Npc_Depart_Master/ac_npc_depart_master/func_809AB688_jp.s")

void func_809AB6B8_jp(MessageWindow* window, Npc_Depart_Master* self, s32 choice) {
    extern s32 func_8009E658_jp(MessageWindow*, s32);

    func_8009E658_jp(window, choice);
    self->choice = choice;
}

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/actors/ovl_Npc_Depart_Master/ac_npc_depart_master/func_809AB6E8_jp.s")

void func_809AB7F8_jp(Npc_Depart_Master* self) {
    extern void func_809AAE68_jp(Npc_Depart_Master* self);
    extern void func_809AB6E8_jp(void);
    extern s32 func_809AB658_jp(s32 message);

    func_809AAE68_jp(self);
    func_809AB6E8_jp();
    mDemo_Set_camera(1);
    mDemo_Set_msg_num(func_809AB658_jp(40));
}

void func_809AB838_jp(Npc_Depart_Master* self) {
    extern void func_809AAE68_jp(Npc_Depart_Master* self);
    extern void func_809AB6E8_jp(void);
    extern s32 func_809AB658_jp(s32 message);

    func_809AAE68_jp(self);
    func_809AB6E8_jp();
    mDemo_Set_camera(12);
    mDemo_Set_msg_num(func_809AB658_jp(18));
}

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/actors/ovl_Npc_Depart_Master/ac_npc_depart_master/func_809AB878_jp.s")

void func_809AB8F0_jp(Npc_Depart_Master* unused) {
    extern s32 func_809AB658_jp(s32 message);

    mDemo_Set_msg_num(func_809AB658_jp(23));
}

void func_809AB91C_jp(Npc_Depart_Master* unused) {
    extern s32 func_809AB658_jp(s32 message);

    mDemo_Set_msg_num(func_809AB658_jp(17));
}

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/actors/ovl_Npc_Depart_Master/ac_npc_depart_master/func_809AB948_jp.s")

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/actors/ovl_Npc_Depart_Master/ac_npc_depart_master/func_809ABC68_jp.s")

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/actors/ovl_Npc_Depart_Master/ac_npc_depart_master/func_809ABEBC_jp.s")

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/actors/ovl_Npc_Depart_Master/ac_npc_depart_master/func_809ABF34_jp.s")

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/actors/ovl_Npc_Depart_Master/ac_npc_depart_master/func_809ABFA0_jp.s")

void func_809AC140_jp(Npc_Depart_Master* self, Game_Play* play) {
    extern void func_809ADE68_jp(Npc_Depart_Master*, Game_Play*, s32);

    if (self->actor.world.pos.z > 500.0f) {
        self->actor.world.pos.z = 500.0f;
        func_809ADE68_jp(self, play, 0x2);
    }
}

void func_809AC180_jp(Npc_Depart_Master* self, Game_Play* play) {
    extern void func_809ADE68_jp(Npc_Depart_Master*, Game_Play*, s32);

    if (!mDemo_Check(8, &self->actor) && !mDemo_Check(7, &self->actor)) {
        self->unk_930 = 0;
        func_809ADE68_jp(self, play, 0x22);
    }
}

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/actors/ovl_Npc_Depart_Master/ac_npc_depart_master/func_809AC1D8_jp.s")

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/actors/ovl_Npc_Depart_Master/ac_npc_depart_master/func_809AC31C_jp.s")

void func_809AC41C_jp(Npc_Depart_Master* self) {
    mDemo_Set_msg_num(func_809AB658_jp(0x17));
    mDemo_Set_talk_turn(0);
}

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/actors/ovl_Npc_Depart_Master/ac_npc_depart_master/func_809AC450_jp.s")

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/actors/ovl_Npc_Depart_Master/ac_npc_depart_master/func_809AC4C8_jp.s")

void func_809AC604_jp(Npc_Depart_Master* self, Game_Play* play) {
    extern void func_809ADE68_jp(Npc_Depart_Master*, Game_Play*, s32);

    if (!mDemo_Check(8, &self->actor) && !mDemo_Check(7, &self->actor)) {
        self->offeredItem = 0;
        func_809ADE68_jp(self, play, 0x22);
    }
}

void func_809AC65C_jp(Npc_Depart_Master* self, Game_Play* play) {
    extern void func_809ADE68_jp(Npc_Depart_Master*, Game_Play*, s32);

    extern s32 func_8009E908_jp(MessageWindow*);

    if (mDemo_Get_OrderValue(4, 9) != 0 && func_8009E908_jp(mMsg_Get_base_window_p())) {
        mDemo_Set_OrderValue(4, 9, 0);
        func_809ADE68_jp(self, play, self->action + 1);
    }
}

void func_809AC6C8_jp(Npc_Depart_Master* self, Game_Play* play) {
    extern void func_809ADE68_jp(Npc_Depart_Master*, Game_Play*, s32);

    extern s32 func_8009D274_jp(MessageWindow*);

    if (func_8009D274_jp(mMsg_Get_base_window_p()) == TRUE) {
        func_809ADE68_jp(self, play, self->action + 1);
    }
}

void func_809AC714_jp(Npc_Depart_Master* self, Game_Play* play) {
    extern void func_809ADE68_jp(Npc_Depart_Master*, Game_Play*, s32);

    if (play->submenu.unk_DC == FALSE) {
        func_809ADE68_jp(self, play, self->action + 1);
    }
}

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/actors/ovl_Npc_Depart_Master/ac_npc_depart_master/func_809AC744_jp.s")

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/actors/ovl_Npc_Depart_Master/ac_npc_depart_master/func_809AC80C_jp.s")

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/actors/ovl_Npc_Depart_Master/ac_npc_depart_master/func_809AC8A8_jp.s")

void func_809ACAD0_jp(Npc_Depart_Master* self, Game_Play* play) {
    extern void func_809ADE68_jp(Npc_Depart_Master*, Game_Play*, s32);

    extern s32 func_8009E908_jp(MessageWindow*);

    s32 order = mDemo_Get_OrderValue(4, 9);
    MessageWindow* window = mMsg_Get_base_window_p();

    if (order != 0 && func_8009E908_jp(window) == TRUE) {
        mDemo_Set_OrderValue(4, 9, 0);
        func_809ADE68_jp(self, play, 0x10);
    }
}

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/actors/ovl_Npc_Depart_Master/ac_npc_depart_master/func_809ACB44_jp.s")

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/actors/ovl_Npc_Depart_Master/ac_npc_depart_master/func_809ACC2C_jp.s")

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/actors/ovl_Npc_Depart_Master/ac_npc_depart_master/func_809ACCC0_jp.s")

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/actors/ovl_Npc_Depart_Master/ac_npc_depart_master/func_809ACD9C_jp.s")

void func_809ACEAC_jp(Npc_Depart_Master* self, Game_Play* play) {
    extern void func_809ADE68_jp(Npc_Depart_Master*, Game_Play*, s32);

    if (mDemo_Get_OrderValue(4, 9) != 0) {
        mDemo_Set_OrderValue(4, 9, 0);
        func_809ADE68_jp(self, play, 0x18);
    }
}

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/actors/ovl_Npc_Depart_Master/ac_npc_depart_master/func_809ACEFC_jp.s")

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/actors/ovl_Npc_Depart_Master/ac_npc_depart_master/func_809ACFC0_jp.s")

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/actors/ovl_Npc_Depart_Master/ac_npc_depart_master/func_809AD170_jp.s")

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/actors/ovl_Npc_Depart_Master/ac_npc_depart_master/func_809AD224_jp.s")

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/actors/ovl_Npc_Depart_Master/ac_npc_depart_master/func_809AD3F4_jp.s")

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/actors/ovl_Npc_Depart_Master/ac_npc_depart_master/func_809AD45C_jp.s")

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/actors/ovl_Npc_Depart_Master/ac_npc_depart_master/func_809AD4B4_jp.s")

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/actors/ovl_Npc_Depart_Master/ac_npc_depart_master/func_809AD520_jp.s")

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/actors/ovl_Npc_Depart_Master/ac_npc_depart_master/func_809AD58C_jp.s")

void func_809AD628_jp(Npc_Depart_Master* self) {
    mDemo_Set_msg_num(func_809AB658_jp(0x23));
    mDemo_Set_camera(0x1);
}

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/actors/ovl_Npc_Depart_Master/ac_npc_depart_master/func_809AD65C_jp.s")

void func_809AD6F4_jp(Npc_Depart_Master* self, Game_Play* play) {
    extern void func_809ADE68_jp(Npc_Depart_Master*, Game_Play*, s32);

    extern s32 func_8009EA18_jp(MessageWindow*);
    extern void func_8009D4F0_jp(MessageWindow*);
    MessageWindow* window = mMsg_Get_base_window_p();

    if (func_8009EA18_jp(window) == TRUE) {
        func_8009D4F0_jp(window);
        func_809ADE68_jp(self, play, 0x2A);
    }
}

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/actors/ovl_Npc_Depart_Master/ac_npc_depart_master/func_809AD74C_jp.s")

void func_809AD7C0_jp(Npc_Depart_Master* self, Game_Play* play) {
    func_809AAC24_jp(self);
}

void func_809AD7E4_jp(Npc_Depart_Master* self, Game_Play* play) {
    self->nextZone = self->zone;
    func_809AAC04_jp(self);
}

void func_809AD80C_jp(Npc_Depart_Master* self, Game_Play* play) {
    mDemo_Set_OrderValue(4, 9, 0);
    func_809AAC24_jp(self);
}

void func_809AD844_jp(Npc_Depart_Master* self, Game_Play* play) {
    mDemo_Set_OrderValue(4, 9, 0);
}

void func_809AD874_jp(Npc_Depart_Master* self, Game_Play* play) {
    mDemo_Set_OrderValue(4, 9, 0);
    func_809AAC04_jp(self);
}

void func_809AD8AC_jp(Npc_Depart_Master* self, Game_Play* play) {
    mDemo_Set_OrderValue(4, 9, 0);
}

void func_809AD8DC_jp(Npc_Depart_Master* self, Game_Play* play) {
    extern void func_8009D4F0_jp(MessageWindow* window);

    func_8009D4F0_jp(mMsg_Get_base_window_p());
}

void func_809AD90C_jp(Npc_Depart_Master* self, Game_Play* play) {
    mSM_open_submenu(&play->submenu, SUBMENU_PROGRAM_1, 5, 0);
    self->nextAction = 0xC;
}

void func_809AD94C_jp(Npc_Depart_Master* self, Game_Play* play) {
    extern void func_8009D620_jp(MessageWindow* window);

    func_8009D620_jp(mMsg_Get_base_window_p());
}

void func_809AD97C_jp(Npc_Depart_Master* self, Game_Play* play) {
    mDemo_Set_OrderValue(4, 9, 0);
}

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/actors/ovl_Npc_Depart_Master/ac_npc_depart_master/func_809AD9AC_jp.s")

void func_809ADA90_jp(Npc_Depart_Master* self, Game_Play* play) {
    mDemo_Set_OrderValue(4, 9, 0);
}

void func_809ADAC0_jp(Npc_Depart_Master* self, Game_Play* play) {
    mSM_open_submenu(&play->submenu, SUBMENU_PROGRAM_CATALOG, 0, 0);
    self->nextAction = 0x15;
}

void func_809ADB00_jp(Npc_Depart_Master* self, Game_Play* play) {
    extern u32 func_800C0194_jp(u16 item);

    func_809AADCC_jp(func_800C0194_jp(self->unk_95E), 3);
}

void func_809ADB38_jp(Npc_Depart_Master* self, Game_Play* play) {
    mDemo_Set_OrderValue(4, 9, 0);
    func_809AAC04_jp(self);
}

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/actors/ovl_Npc_Depart_Master/ac_npc_depart_master/func_809ADB70_jp.s")

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/actors/ovl_Npc_Depart_Master/ac_npc_depart_master/func_809ADC58_jp.s")

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/actors/ovl_Npc_Depart_Master/ac_npc_depart_master/func_809ADC80_jp.s")

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/actors/ovl_Npc_Depart_Master/ac_npc_depart_master/func_809ADCD8_jp.s")

void func_809ADD14_jp(Npc_Depart_Master* self, Game_Play* play) {
    self->offeredItem = 0;
}

void func_809ADD24_jp(Npc_Depart_Master* self, Game_Play* play) {
    func_809AAC04_jp(self);
}

void func_809ADD48_jp(Npc_Depart_Master* self, Game_Play* play) {
    extern void func_8009E9E8_jp(MessageWindow* window);

    func_8009E9E8_jp(mMsg_Get_base_window_p());
}

void func_809ADD78_jp(Npc_Depart_Master* self, Game_Play* play) {
    func_809AAC04_jp(self);
}

void func_809ADD9C_jp(Npc_Depart_Master* self, Game_Play* play) {
    func_809AAC24_jp(self);
}

void func_809ADDC0_jp(Npc_Depart_Master* self, Game_Play* play) {
    func_809AAC50_jp(self);
}

void func_809ADDE4_jp(Npc_Depart_Master* self, Game_Play* play) {
    func_809AAC04_jp(self);
}

void func_809ADE08_jp(Npc_Depart_Master* self, Game_Play* play) {
    extern void func_8009EA04_jp(MessageWindow* window);

    func_8009EA04_jp(mMsg_Get_base_window_p());
}

void func_809ADE38_jp(Npc_Depart_Master* self, Game_Play* play, s32 action) {
    extern Npc_Depart_MasterActionFunc D_809AE6F4_jp[];

    D_809AE6F4_jp[action](self, play);
}

void func_809ADE68_jp(Npc_Depart_Master* self, Game_Play* play, s32 action) {
    extern Npc_Depart_MasterActionFunc D_809AE7A0_jp[];
    extern void func_809AA928_jp(Npc_Depart_Master*, s32);

    self->action = action;
    self->actionFunc = D_809AE7A0_jp[action];
    func_809AA928_jp(self, action);
    func_809ADE38_jp(self, play, action);
}

void func_809ADEBC_jp(Npc_Depart_Master* self, Game_Play* play) {
    extern void func_809AAB00_jp(Npc_Depart_Master*, Game_Play*);
    s32 unusedStack[2]; /* Retain the original IDO stack frame. */
    Actor* player = (Actor*)get_player_actor_withoutCheck(play);

    common_data.clip.unk_040->unk_D4(&self->actor, play);
    func_809AA96C_jp(&self->actor);
    if (self->actor.world.pos.z < 138.0f) {
        self->actor.world.pos.z = 138.0f;
    }
    func_809AB0CC_jp(self, player);
    func_809AB148_jp(self);
    func_809AABA8_jp(&self->actor);
    self->actionFunc(self, play);
    common_data.clip.unk_040->unk_D8(&self->actor, play);
    func_809AAB00_jp(self, play);
}

void func_809ADF90_jp(Actor* actor, Game_Play* play) {
    common_data.clip.unk_040->unk_E4(actor, play);
}
