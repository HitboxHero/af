#include "ac_npc_super_master.h"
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

void aNSPM_actor_ct(Actor* thisx, Game_Play* game_play);
void aNSPM_actor_dt(Actor* thisx, Game_Play* game_play);
void aNSPM_actor_init(Actor* thisx, Game_Play* game_play);
void aNSPM_actor_save(Actor* thisx, Game_Play* game_play);

#if 0
ActorProfile Npc_Super_Master_Profile = {
    /* */ ACTOR_NPC_SUPER_MASTER,
    /* */ ACTOR_PART_NPC,
    /* */ 0,
    /* */ 0xD00A,
    /* */ GAMEPLAY_KEEP,
    /* */ sizeof(Npc_Super_Master),
    /* */ aNSPM_actor_ct,
    /* */ aNSPM_actor_dt,
    /* */ aNSPM_actor_init,
    /* */ (void*)none_proc1,
    /* */ aNSPM_actor_save,
};
#endif

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/actors/ovl_Npc_Super_Master/ac_npc_super_master/aNSPM_actor_ct.s")

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/actors/ovl_Npc_Super_Master/ac_npc_super_master/aNSPM_actor_save.s")

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/actors/ovl_Npc_Super_Master/ac_npc_super_master/aNSPM_actor_dt.s")

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/actors/ovl_Npc_Super_Master/ac_npc_super_master/aNSPM_actor_init.s")

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/actors/ovl_Npc_Super_Master/ac_npc_super_master/func_809CF604_jp.s")

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/actors/ovl_Npc_Super_Master/ac_npc_super_master/func_809CF638_jp.s")

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/actors/ovl_Npc_Super_Master/ac_npc_super_master/func_809CF808_jp.s")

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/actors/ovl_Npc_Super_Master/ac_npc_super_master/func_809CF840_jp.s")

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/actors/ovl_Npc_Super_Master/ac_npc_super_master/func_809CF8D8_jp.s")

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/actors/ovl_Npc_Super_Master/ac_npc_super_master/func_809CF99C_jp.s")

void func_809CF9E4_jp(Npc_Super_Master* self, s32 action) {
    extern s32 D_809D3474_jp[][2];
    s32* entry = D_809D3474_jp[action];

    common_data.clip.unk_040->unk_104(&self->actor, entry[0], entry[1], action);
}

void func_809CFA28_jp(Actor* actor) {
    mCoBG_BgCheckControll(NULL, actor, 8.0f, 0.0f, TRUE, FALSE, FALSE);
}

void func_809CFA64_jp(Npc_Super_Master* self) {
    s32 count = self->countdown;

    if (count < 0) {
        count = 90;
    } else if (count != 0) {
        count--;
    }
    self->countdown = count;
}

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/actors/ovl_Npc_Super_Master/ac_npc_super_master/func_809CFA90_jp.s")

void func_809CFB14_jp(void) {
    extern void func_8009D1A8_jp(void);

    func_8009D1A8_jp();
    mDemo_Set_ListenAble();
}

void func_809CFB3C_jp(Npc_Super_Master* self, Game_Play* play) {
    extern void func_80061280_jp(Game_Play*, struct Player*, xyz_t*, s32);
    xyz_t position;
    struct Player* player = get_player_actor_withoutCheck(play);

    mFI_UtNum2CenterWpos(&position, self->destinationTileX, self->destinationTileZ);
    position.y = mCoBG_GetBgY_OnlyCenter_FromWpos2(position, -40.0f);
    func_80061280_jp(play, player, &position, 5);
}

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/actors/ovl_Npc_Super_Master/ac_npc_super_master/func_809CFBBC_jp.s")

void func_809CFC64_jp(Actor* actor) {
    if (mDemo_Check(DEMO_TYPE_SPEAK, actor) == TRUE || mDemo_Check(DEMO_TYPE_TALK, actor) == TRUE) {
        common_data.clip.unk_040->unk_100(actor);
    }
}

void func_809CFCC0_jp(Npc_Super_Master* self) {
    self->actor.speed = 0.0f;
    self->movementTuning.x = 0.0f;
    self->movementTuning.y = 0.0f;
    self->movementTuning.z = 0.0f;
}

void func_809CFCE0_jp(Npc_Super_Master* self) {
    self->movementTuning.x = 1.0f;
    self->movementTuning.y = 0.1f;
    self->movementTuning.z = 0.2f;
}

void func_809CFD0C_jp(Npc_Super_Master* self) {
    self->movementTuning.x = 4.0f;
    self->movementTuning.y = 0.4f;
    self->movementTuning.z = 0.8f;
}

void func_809CFD38_jp(mHm_hs_c* home) {
    home->renovationYear = common_data.time.rtcTime.year;
    home->renovationMonth = common_data.time.rtcTime.month;
    home->renovationDay = common_data.time.rtcTime.day;
}

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/actors/ovl_Npc_Super_Master/ac_npc_super_master/func_809CFD60_jp.s")

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/actors/ovl_Npc_Super_Master/ac_npc_super_master/func_809CFDEC_jp.s")

void func_809CFE28_jp(void) {
    char daysText[2];
    lbRTC_day_t days = lbRTC_GetDaysByMonth(common_data.time.rtcTime.year, common_data.time.rtcTime.month);

    mFont_UnintToString(daysText, days, sizeof(daysText), TRUE, FALSE);
    mMsg_Set_free_str(mMsg_Get_base_window_p(), 5, daysText, sizeof(daysText));
}

void func_809CFE88_jp(u32 value, s32 slot) {
    char text[10];

    mFont_UnintToString(text, value, sizeof(text), TRUE, FALSE);
    mMsg_Set_free_str(mMsg_Get_base_window_p(), slot, text, sizeof(text));
}

void func_809CFEDC_jp(u16 item, s32 slot) {
    char name[10];

    mIN_copy_name_str(name, item);
    mMsg_Set_item_str(mMsg_Get_base_window_p(), slot, name, sizeof(name));
}

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/actors/ovl_Npc_Super_Master/ac_npc_super_master/func_809CFF24_jp.s")

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/actors/ovl_Npc_Super_Master/ac_npc_super_master/func_809CFF74_jp.s")

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/actors/ovl_Npc_Super_Master/ac_npc_super_master/func_809D0048_jp.s")

void func_809D0188_jp(Npc_Super_Master* self, Actor* player) {
    extern s32 func_809CF638_jp(xyz_t position);
    Actor* actor = &self->actor;

    self->zone = func_809CF638_jp(actor->world.pos);
    if (player != NULL) {
        self->playerZone = func_809CF638_jp(player->world.pos);
    }
}

void func_809D0204_jp(Npc_Super_Master* self) {
    self->playerAngle = self->actor.yawTowardsPlayer;
}

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/actors/ovl_Npc_Super_Master/ac_npc_super_master/func_809D0214_jp.s")

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/actors/ovl_Npc_Super_Master/ac_npc_super_master/func_809D02E4_jp.s")

void func_809D03DC_jp(u32 price) {
    extern u32 func_809D02E4_jp(u32 total, u32 price);
    u32 wallet = common_data.privateInfo->inventory.wallet;

    if (wallet < price) {
        wallet = func_809D02E4_jp(wallet, price);
    } else {
        wallet -= price;
    }
    common_data.privateInfo->inventory.wallet = wallet;
}

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/actors/ovl_Npc_Super_Master/ac_npc_super_master/func_809D0430_jp.s")

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/actors/ovl_Npc_Super_Master/ac_npc_super_master/func_809D04D8_jp.s")

s32 func_809D05D4_jp(u16 item) {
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

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/actors/ovl_Npc_Super_Master/ac_npc_super_master/func_809D0670_jp.s")

s32 func_809D06C0_jp(u16 item) {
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

s32 func_809D0714_jp(s32 message) {
    if (message < 0) {
        message = 0x82A;
    } else if (message >= 100) {
        message += 0x2BAF;
    } else {
        message += 0x107B;
    }
    return message;
}

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/actors/ovl_Npc_Super_Master/ac_npc_super_master/func_809D0744_jp.s")

void func_809D0774_jp(MessageWindow* window, Npc_Super_Master* self, s32 choice) {
    extern s32 func_8009E658_jp(MessageWindow*, s32);

    func_8009E658_jp(window, choice);
    self->choice = choice;
}

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/actors/ovl_Npc_Super_Master/ac_npc_super_master/func_809D07A4_jp.s")

void func_809D08B4_jp(Npc_Super_Master* self) {
    extern void func_809CFF24_jp(Npc_Super_Master* self);
    extern void func_809D07A4_jp(void);
    extern s32 func_809D0714_jp(s32 message);

    func_809CFF24_jp(self);
    func_809D07A4_jp();
    mDemo_Set_camera(1);
    mDemo_Set_msg_num(func_809D0714_jp(40));
}

void func_809D08F4_jp(Npc_Super_Master* self) {
    extern void func_809CFF24_jp(Npc_Super_Master* self);
    extern void func_809D07A4_jp(void);
    extern s32 func_809D0714_jp(s32 message);

    func_809CFF24_jp(self);
    func_809D07A4_jp();
    mDemo_Set_camera(12);
    mDemo_Set_msg_num(func_809D0714_jp(18));
}

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/actors/ovl_Npc_Super_Master/ac_npc_super_master/func_809D0934_jp.s")

void func_809D09AC_jp(Npc_Super_Master* unused) {
    extern s32 func_809D0714_jp(s32 message);

    mDemo_Set_msg_num(func_809D0714_jp(23));
}

void func_809D09D8_jp(Npc_Super_Master* unused) {
    extern s32 func_809D0714_jp(s32 message);

    mDemo_Set_msg_num(func_809D0714_jp(17));
}

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/actors/ovl_Npc_Super_Master/ac_npc_super_master/func_809D0A04_jp.s")

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/actors/ovl_Npc_Super_Master/ac_npc_super_master/func_809D0D24_jp.s")

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/actors/ovl_Npc_Super_Master/ac_npc_super_master/func_809D0F78_jp.s")

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/actors/ovl_Npc_Super_Master/ac_npc_super_master/func_809D0FF0_jp.s")

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/actors/ovl_Npc_Super_Master/ac_npc_super_master/func_809D105C_jp.s")

void func_809D11FC_jp(Npc_Super_Master* self, Game_Play* play) {
    extern void func_809D2F24_jp(Npc_Super_Master*, Game_Play*, s32);

    if (self->actor.world.pos.z > 420.0f) {
        self->actor.world.pos.z = 420.0f;
        func_809D2F24_jp(self, play, 0x2);
    }
}

void func_809D123C_jp(Npc_Super_Master* self, Game_Play* play) {
    extern void func_809D2F24_jp(Npc_Super_Master*, Game_Play*, s32);

    if (!mDemo_Check(8, &self->actor) && !mDemo_Check(7, &self->actor)) {
        self->unk_930 = 0;
        func_809D2F24_jp(self, play, 0x22);
    }
}

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/actors/ovl_Npc_Super_Master/ac_npc_super_master/func_809D1294_jp.s")

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/actors/ovl_Npc_Super_Master/ac_npc_super_master/func_809D13D8_jp.s")

void func_809D14D8_jp(Npc_Super_Master* self) {
    mDemo_Set_msg_num(func_809D0714_jp(0x17));
    mDemo_Set_talk_turn(0);
}

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/actors/ovl_Npc_Super_Master/ac_npc_super_master/func_809D150C_jp.s")

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/actors/ovl_Npc_Super_Master/ac_npc_super_master/func_809D1584_jp.s")

void func_809D16C0_jp(Npc_Super_Master* self, Game_Play* play) {
    extern void func_809D2F24_jp(Npc_Super_Master*, Game_Play*, s32);

    if (!mDemo_Check(8, &self->actor) && !mDemo_Check(7, &self->actor)) {
        self->offeredItem = 0;
        func_809D2F24_jp(self, play, 0x22);
    }
}

void func_809D1718_jp(Npc_Super_Master* self, Game_Play* play) {
    extern void func_809D2F24_jp(Npc_Super_Master*, Game_Play*, s32);

    extern s32 func_8009E908_jp(MessageWindow*);

    if (mDemo_Get_OrderValue(4, 9) != 0 && func_8009E908_jp(mMsg_Get_base_window_p())) {
        mDemo_Set_OrderValue(4, 9, 0);
        func_809D2F24_jp(self, play, self->action + 1);
    }
}

void func_809D1784_jp(Npc_Super_Master* self, Game_Play* play) {
    extern void func_809D2F24_jp(Npc_Super_Master*, Game_Play*, s32);

    extern s32 func_8009D274_jp(MessageWindow*);

    if (func_8009D274_jp(mMsg_Get_base_window_p()) == TRUE) {
        func_809D2F24_jp(self, play, self->action + 1);
    }
}

void func_809D17D0_jp(Npc_Super_Master* self, Game_Play* play) {
    extern void func_809D2F24_jp(Npc_Super_Master*, Game_Play*, s32);

    if (play->submenu.unk_DC == FALSE) {
        func_809D2F24_jp(self, play, self->action + 1);
    }
}

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/actors/ovl_Npc_Super_Master/ac_npc_super_master/func_809D1800_jp.s")

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/actors/ovl_Npc_Super_Master/ac_npc_super_master/func_809D18C8_jp.s")

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/actors/ovl_Npc_Super_Master/ac_npc_super_master/func_809D1964_jp.s")

void func_809D1B8C_jp(Npc_Super_Master* self, Game_Play* play) {
    extern void func_809D2F24_jp(Npc_Super_Master*, Game_Play*, s32);

    extern s32 func_8009E908_jp(MessageWindow*);

    s32 order = mDemo_Get_OrderValue(4, 9);
    MessageWindow* window = mMsg_Get_base_window_p();

    if (order != 0 && func_8009E908_jp(window) == TRUE) {
        mDemo_Set_OrderValue(4, 9, 0);
        func_809D2F24_jp(self, play, 0x10);
    }
}

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/actors/ovl_Npc_Super_Master/ac_npc_super_master/func_809D1C00_jp.s")

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/actors/ovl_Npc_Super_Master/ac_npc_super_master/func_809D1CE8_jp.s")

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/actors/ovl_Npc_Super_Master/ac_npc_super_master/func_809D1D7C_jp.s")

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/actors/ovl_Npc_Super_Master/ac_npc_super_master/func_809D1E58_jp.s")

void func_809D1F68_jp(Npc_Super_Master* self, Game_Play* play) {
    extern void func_809D2F24_jp(Npc_Super_Master*, Game_Play*, s32);

    if (mDemo_Get_OrderValue(4, 9) != 0) {
        mDemo_Set_OrderValue(4, 9, 0);
        func_809D2F24_jp(self, play, 0x18);
    }
}

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/actors/ovl_Npc_Super_Master/ac_npc_super_master/func_809D1FB8_jp.s")

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/actors/ovl_Npc_Super_Master/ac_npc_super_master/func_809D207C_jp.s")

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/actors/ovl_Npc_Super_Master/ac_npc_super_master/func_809D222C_jp.s")

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/actors/ovl_Npc_Super_Master/ac_npc_super_master/func_809D22E0_jp.s")

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/actors/ovl_Npc_Super_Master/ac_npc_super_master/func_809D24B0_jp.s")

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/actors/ovl_Npc_Super_Master/ac_npc_super_master/func_809D2518_jp.s")

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/actors/ovl_Npc_Super_Master/ac_npc_super_master/func_809D2570_jp.s")

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/actors/ovl_Npc_Super_Master/ac_npc_super_master/func_809D25DC_jp.s")

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/actors/ovl_Npc_Super_Master/ac_npc_super_master/func_809D2648_jp.s")

void func_809D26E4_jp(Npc_Super_Master* self) {
    mDemo_Set_msg_num(func_809D0714_jp(0x23));
    mDemo_Set_camera(0x1);
}

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/actors/ovl_Npc_Super_Master/ac_npc_super_master/func_809D2718_jp.s")

void func_809D27B0_jp(Npc_Super_Master* self, Game_Play* play) {
    extern void func_809D2F24_jp(Npc_Super_Master*, Game_Play*, s32);

    extern s32 func_8009EA18_jp(MessageWindow*);
    extern void func_8009D4F0_jp(MessageWindow*);
    MessageWindow* window = mMsg_Get_base_window_p();

    if (func_8009EA18_jp(window) == TRUE) {
        func_8009D4F0_jp(window);
        func_809D2F24_jp(self, play, 0x2A);
    }
}

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/actors/ovl_Npc_Super_Master/ac_npc_super_master/func_809D2808_jp.s")

void func_809D287C_jp(Npc_Super_Master* self, Game_Play* play) {
    func_809CFCE0_jp(self);
}

void func_809D28A0_jp(Npc_Super_Master* self, Game_Play* play) {
    self->nextZone = self->zone;
    func_809CFCC0_jp(self);
}

void func_809D28C8_jp(Npc_Super_Master* self, Game_Play* play) {
    mDemo_Set_OrderValue(4, 9, 0);
    func_809CFCE0_jp(self);
}

void func_809D2900_jp(Npc_Super_Master* self, Game_Play* play) {
    mDemo_Set_OrderValue(4, 9, 0);
}

void func_809D2930_jp(Npc_Super_Master* self, Game_Play* play) {
    mDemo_Set_OrderValue(4, 9, 0);
    func_809CFCC0_jp(self);
}

void func_809D2968_jp(Npc_Super_Master* self, Game_Play* play) {
    mDemo_Set_OrderValue(4, 9, 0);
}

void func_809D2998_jp(Npc_Super_Master* self, Game_Play* play) {
    extern void func_8009D4F0_jp(MessageWindow* window);

    func_8009D4F0_jp(mMsg_Get_base_window_p());
}

void func_809D29C8_jp(Npc_Super_Master* self, Game_Play* play) {
    mSM_open_submenu(&play->submenu, SUBMENU_PROGRAM_1, 5, 0);
    self->nextAction = 0xC;
}

void func_809D2A08_jp(Npc_Super_Master* self, Game_Play* play) {
    extern void func_8009D620_jp(MessageWindow* window);

    func_8009D620_jp(mMsg_Get_base_window_p());
}

void func_809D2A38_jp(Npc_Super_Master* self, Game_Play* play) {
    mDemo_Set_OrderValue(4, 9, 0);
}

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/actors/ovl_Npc_Super_Master/ac_npc_super_master/func_809D2A68_jp.s")

void func_809D2B4C_jp(Npc_Super_Master* self, Game_Play* play) {
    mDemo_Set_OrderValue(4, 9, 0);
}

void func_809D2B7C_jp(Npc_Super_Master* self, Game_Play* play) {
    mSM_open_submenu(&play->submenu, SUBMENU_PROGRAM_CATALOG, 0, 0);
    self->nextAction = 0x15;
}

void func_809D2BBC_jp(Npc_Super_Master* self, Game_Play* play) {
    extern u32 func_800C0194_jp(u16 item);

    func_809CFE88_jp(func_800C0194_jp(self->unk_95E), 3);
}

void func_809D2BF4_jp(Npc_Super_Master* self, Game_Play* play) {
    mDemo_Set_OrderValue(4, 9, 0);
    func_809CFCC0_jp(self);
}

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/actors/ovl_Npc_Super_Master/ac_npc_super_master/func_809D2C2C_jp.s")

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/actors/ovl_Npc_Super_Master/ac_npc_super_master/func_809D2D14_jp.s")

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/actors/ovl_Npc_Super_Master/ac_npc_super_master/func_809D2D3C_jp.s")

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/actors/ovl_Npc_Super_Master/ac_npc_super_master/func_809D2D94_jp.s")

void func_809D2DD0_jp(Npc_Super_Master* self, Game_Play* play) {
    self->offeredItem = 0;
}

void func_809D2DE0_jp(Npc_Super_Master* self, Game_Play* play) {
    func_809CFCC0_jp(self);
}

void func_809D2E04_jp(Npc_Super_Master* self, Game_Play* play) {
    extern void func_8009E9E8_jp(MessageWindow* window);

    func_8009E9E8_jp(mMsg_Get_base_window_p());
}

void func_809D2E34_jp(Npc_Super_Master* self, Game_Play* play) {
    func_809CFCC0_jp(self);
}

void func_809D2E58_jp(Npc_Super_Master* self, Game_Play* play) {
    func_809CFCE0_jp(self);
}

void func_809D2E7C_jp(Npc_Super_Master* self, Game_Play* play) {
    func_809CFD0C_jp(self);
}

void func_809D2EA0_jp(Npc_Super_Master* self, Game_Play* play) {
    func_809CFCC0_jp(self);
}

void func_809D2EC4_jp(Npc_Super_Master* self, Game_Play* play) {
    extern void func_8009EA04_jp(MessageWindow* window);

    func_8009EA04_jp(mMsg_Get_base_window_p());
}

void func_809D2EF4_jp(Npc_Super_Master* self, Game_Play* play, s32 action) {
    extern Npc_Super_MasterActionFunc D_809D3AB4_jp[];

    D_809D3AB4_jp[action](self, play);
}

void func_809D2F24_jp(Npc_Super_Master* self, Game_Play* play, s32 action) {
    extern Npc_Super_MasterActionFunc D_809D3B60_jp[];
    extern void func_809CF9E4_jp(Npc_Super_Master*, s32);

    self->action = action;
    self->actionFunc = D_809D3B60_jp[action];
    func_809CF9E4_jp(self, action);
    func_809D2EF4_jp(self, play, action);
}

void func_809D2F78_jp(Npc_Super_Master* self, Game_Play* play) {
    extern void func_809CFBBC_jp(Npc_Super_Master*, Game_Play*);
    s32 unusedStack[2]; /* Retain the original IDO stack frame. */
    Actor* player = (Actor*)get_player_actor_withoutCheck(play);

    common_data.clip.unk_040->unk_D4(&self->actor, play);
    func_809CFA28_jp(&self->actor);
    func_809D0188_jp(self, player);
    func_809D0204_jp(self);
    func_809CFC64_jp(&self->actor);
    self->actionFunc(self, play);
    common_data.clip.unk_040->unk_D8(&self->actor, play);
    func_809CFBBC_jp(self, play);
}

void func_809D302C_jp(Actor* actor, Game_Play* play) {
    common_data.clip.unk_040->unk_E4(actor, play);
}
