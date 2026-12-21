#include "ac_npc_shop_master.h"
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

void aNSM_actor_ct(Actor* thisx, Game_Play* game_play);
void aNSM_actor_dt(Actor* thisx, Game_Play* game_play);
void aNSM_actor_init(Actor* thisx, Game_Play* game_play);
void aNSM_actor_save(Actor* thisx, Game_Play* game_play);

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

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/actors/ovl_Npc_Shop_Master/ac_npc_shop_master/aNSM_actor_ct.s")

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/actors/ovl_Npc_Shop_Master/ac_npc_shop_master/aNSM_actor_save.s")

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/actors/ovl_Npc_Shop_Master/ac_npc_shop_master/aNSM_actor_dt.s")

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/actors/ovl_Npc_Shop_Master/ac_npc_shop_master/aNSM_actor_init.s")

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

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/actors/ovl_Npc_Shop_Master/ac_npc_shop_master/func_809CA8EC_jp.s")

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/actors/ovl_Npc_Shop_Master/ac_npc_shop_master/func_809CA918_jp.s")

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/actors/ovl_Npc_Shop_Master/ac_npc_shop_master/func_809CA9B0_jp.s")

s32 func_809CAA74_jp(Npc_Shop_Master* self, Actor* player) {
    s32 result = FALSE;

    if (player->world.pos.z > 280.0f && self->zone == 3) {
        result = TRUE;
    }
    return result;
}

void func_809CAAB4_jp(Npc_Shop_Master* self, s32 action) {
    extern s32 D_809CE1A0_jp[][2];
    s32* entry = D_809CE1A0_jp[action];

    common_data.clip.unk_040->unk_104(&self->actor, entry[0], entry[1], action);
}

void func_809CAAF8_jp(Actor* actor) {
    mCoBG_BgCheckControll(NULL, actor, 8.0f, 0.0f, TRUE, FALSE, FALSE);
}

void func_809CAB34_jp(Npc_Shop_Master* self) {
    s32 count = self->countdown;

    if (count < 0) {
        count = 90;
    } else if (count != 0) {
        count--;
    }
    self->countdown = count;
}

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/actors/ovl_Npc_Shop_Master/ac_npc_shop_master/func_809CAB60_jp.s")

void func_809CABE4_jp(void) {
    extern void func_8009D1A8_jp(void);

    func_8009D1A8_jp();
    mDemo_Set_ListenAble();
}

void func_809CAC0C_jp(Npc_Shop_Master* self, Game_Play* play) {
    extern void func_80061280_jp(Game_Play*, struct Player*, xyz_t*, s32);
    xyz_t position;
    struct Player* player = get_player_actor_withoutCheck(play);

    mFI_UtNum2CenterWpos(&position, self->destinationTileX, self->destinationTileZ);
    position.y = mCoBG_GetBgY_OnlyCenter_FromWpos2(position, -40.0f);
    func_80061280_jp(play, player, &position, 5);
}

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/actors/ovl_Npc_Shop_Master/ac_npc_shop_master/func_809CAC8C_jp.s")

void func_809CAD34_jp(Actor* actor) {
    if (mDemo_Check(DEMO_TYPE_SPEAK, actor) == TRUE || mDemo_Check(DEMO_TYPE_TALK, actor) == TRUE) {
        common_data.clip.unk_040->unk_100(actor);
    }
}

void func_809CAD90_jp(Npc_Shop_Master* self) {
    self->actor.speed = 0.0f;
    self->movementTuning.x = 0.0f;
    self->movementTuning.y = 0.0f;
    self->movementTuning.z = 0.0f;
}

void func_809CADB0_jp(Npc_Shop_Master* self) {
    self->movementTuning.x = 1.0f;
    self->movementTuning.y = 0.1f;
    self->movementTuning.z = 0.2f;
}

void func_809CADDC_jp(Npc_Shop_Master* self) {
    self->movementTuning.x = 4.0f;
    self->movementTuning.y = 0.4f;
    self->movementTuning.z = 0.8f;
}

void func_809CAE08_jp(mHm_hs_c* home) {
    home->renovationYear = common_data.time.rtcTime.year;
    home->renovationMonth = common_data.time.rtcTime.month;
    home->renovationDay = common_data.time.rtcTime.day;
}

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/actors/ovl_Npc_Shop_Master/ac_npc_shop_master/func_809CAE30_jp.s")

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/actors/ovl_Npc_Shop_Master/ac_npc_shop_master/func_809CAEBC_jp.s")

void func_809CAEF8_jp(void) {
    char daysText[2];
    lbRTC_day_t days = lbRTC_GetDaysByMonth(common_data.time.rtcTime.year, common_data.time.rtcTime.month);

    mFont_UnintToString(daysText, days, sizeof(daysText), TRUE, FALSE);
    mMsg_Set_free_str(mMsg_Get_base_window_p(), 5, daysText, sizeof(daysText));
}

void func_809CAF58_jp(u32 value, s32 slot) {
    char text[10];

    mFont_UnintToString(text, value, sizeof(text), TRUE, FALSE);
    mMsg_Set_free_str(mMsg_Get_base_window_p(), slot, text, sizeof(text));
}

void func_809CAFAC_jp(u16 item, s32 slot) {
    char name[10];

    mIN_copy_name_str(name, item);
    mMsg_Set_item_str(mMsg_Get_base_window_p(), slot, name, sizeof(name));
}

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/actors/ovl_Npc_Shop_Master/ac_npc_shop_master/func_809CAFF4_jp.s")

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/actors/ovl_Npc_Shop_Master/ac_npc_shop_master/func_809CB044_jp.s")

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/actors/ovl_Npc_Shop_Master/ac_npc_shop_master/func_809CB118_jp.s")

void func_809CB258_jp(Npc_Shop_Master* self, Actor* player) {
    extern s32 func_809CA864_jp(xyz_t position);
    Actor* actor = &self->actor;

    self->zone = func_809CA864_jp(actor->world.pos);
    if (player != NULL) {
        self->playerZone = func_809CA864_jp(player->world.pos);
    }
}

void func_809CB2D4_jp(Npc_Shop_Master* self) {
    self->playerAngle = self->actor.yawTowardsPlayer;
}

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/actors/ovl_Npc_Shop_Master/ac_npc_shop_master/func_809CB2E4_jp.s")

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/actors/ovl_Npc_Shop_Master/ac_npc_shop_master/func_809CB3B4_jp.s")

void func_809CB4AC_jp(u32 price) {
    extern u32 func_809CB3B4_jp(u32 total, u32 price);
    u32 wallet = common_data.privateInfo->inventory.wallet;

    if (wallet < price) {
        wallet = func_809CB3B4_jp(wallet, price);
    } else {
        wallet -= price;
    }
    common_data.privateInfo->inventory.wallet = wallet;
}

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/actors/ovl_Npc_Shop_Master/ac_npc_shop_master/func_809CB500_jp.s")

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/actors/ovl_Npc_Shop_Master/ac_npc_shop_master/func_809CB5A8_jp.s")

s32 func_809CB6A4_jp(u16 item) {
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

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/actors/ovl_Npc_Shop_Master/ac_npc_shop_master/func_809CB740_jp.s")

s32 func_809CB790_jp(u16 item) {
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

s32 func_809CB7E4_jp(s32 message) {
    if (message < 0) {
        message = 0x82A;
    } else if (message >= 100) {
        message += 0x2BAF;
    } else {
        message += 0x107B;
    }
    return message;
}

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/actors/ovl_Npc_Shop_Master/ac_npc_shop_master/func_809CB814_jp.s")

void func_809CB844_jp(MessageWindow* window, Npc_Shop_Master* self, s32 choice) {
    extern s32 func_8009E658_jp(MessageWindow*, s32);

    func_8009E658_jp(window, choice);
    self->choice = choice;
}

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/actors/ovl_Npc_Shop_Master/ac_npc_shop_master/func_809CB874_jp.s")

void func_809CB984_jp(Npc_Shop_Master* self) {
    extern void func_809CAFF4_jp(Npc_Shop_Master* self);
    extern void func_809CB874_jp(void);
    extern s32 func_809CB7E4_jp(s32 message);

    func_809CAFF4_jp(self);
    func_809CB874_jp();
    mDemo_Set_camera(1);
    mDemo_Set_msg_num(func_809CB7E4_jp(40));
}

void func_809CB9C4_jp(Npc_Shop_Master* self) {
    extern void func_809CAFF4_jp(Npc_Shop_Master* self);
    extern void func_809CB874_jp(void);
    extern s32 func_809CB7E4_jp(s32 message);

    func_809CAFF4_jp(self);
    func_809CB874_jp();
    mDemo_Set_camera(12);
    mDemo_Set_msg_num(func_809CB7E4_jp(18));
}

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/actors/ovl_Npc_Shop_Master/ac_npc_shop_master/func_809CBA04_jp.s")

void func_809CBA7C_jp(Npc_Shop_Master* unused) {
    extern s32 func_809CB7E4_jp(s32 message);

    mDemo_Set_msg_num(func_809CB7E4_jp(23));
}

void func_809CBAA8_jp(Npc_Shop_Master* unused) {
    extern s32 func_809CB7E4_jp(s32 message);

    mDemo_Set_msg_num(func_809CB7E4_jp(17));
}

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/actors/ovl_Npc_Shop_Master/ac_npc_shop_master/func_809CBAD4_jp.s")

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/actors/ovl_Npc_Shop_Master/ac_npc_shop_master/func_809CBDF4_jp.s")

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/actors/ovl_Npc_Shop_Master/ac_npc_shop_master/func_809CC048_jp.s")

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/actors/ovl_Npc_Shop_Master/ac_npc_shop_master/func_809CC0C0_jp.s")

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/actors/ovl_Npc_Shop_Master/ac_npc_shop_master/func_809CC12C_jp.s")

void func_809CC2CC_jp(Npc_Shop_Master* self, Game_Play* play) {
    extern void func_809CDFF4_jp(Npc_Shop_Master*, Game_Play*, s32);

    if (self->actor.world.pos.z > 260.0f) {
        self->actor.world.pos.z = 260.0f;
        func_809CDFF4_jp(self, play, 0x2);
    }
}

void func_809CC30C_jp(Npc_Shop_Master* self, Game_Play* play) {
    extern void func_809CDFF4_jp(Npc_Shop_Master*, Game_Play*, s32);

    if (!mDemo_Check(8, &self->actor) && !mDemo_Check(7, &self->actor)) {
        self->unk_930 = 0;
        func_809CDFF4_jp(self, play, 0x22);
    }
}

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/actors/ovl_Npc_Shop_Master/ac_npc_shop_master/func_809CC364_jp.s")

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/actors/ovl_Npc_Shop_Master/ac_npc_shop_master/func_809CC4A8_jp.s")

void func_809CC5A8_jp(Npc_Shop_Master* self) {
    mDemo_Set_msg_num(func_809CB7E4_jp(0x17));
    mDemo_Set_talk_turn(0);
}

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/actors/ovl_Npc_Shop_Master/ac_npc_shop_master/func_809CC5DC_jp.s")

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/actors/ovl_Npc_Shop_Master/ac_npc_shop_master/func_809CC654_jp.s")

void func_809CC790_jp(Npc_Shop_Master* self, Game_Play* play) {
    extern void func_809CDFF4_jp(Npc_Shop_Master*, Game_Play*, s32);

    if (!mDemo_Check(8, &self->actor) && !mDemo_Check(7, &self->actor)) {
        self->offeredItem = 0;
        func_809CDFF4_jp(self, play, 0x22);
    }
}

void func_809CC7E8_jp(Npc_Shop_Master* self, Game_Play* play) {
    extern void func_809CDFF4_jp(Npc_Shop_Master*, Game_Play*, s32);

    extern s32 func_8009E908_jp(MessageWindow*);

    if (mDemo_Get_OrderValue(4, 9) != 0 && func_8009E908_jp(mMsg_Get_base_window_p())) {
        mDemo_Set_OrderValue(4, 9, 0);
        func_809CDFF4_jp(self, play, self->action + 1);
    }
}

void func_809CC854_jp(Npc_Shop_Master* self, Game_Play* play) {
    extern void func_809CDFF4_jp(Npc_Shop_Master*, Game_Play*, s32);

    extern s32 func_8009D274_jp(MessageWindow*);

    if (func_8009D274_jp(mMsg_Get_base_window_p()) == TRUE) {
        func_809CDFF4_jp(self, play, self->action + 1);
    }
}

void func_809CC8A0_jp(Npc_Shop_Master* self, Game_Play* play) {
    extern void func_809CDFF4_jp(Npc_Shop_Master*, Game_Play*, s32);

    if (play->submenu.unk_DC == FALSE) {
        func_809CDFF4_jp(self, play, self->action + 1);
    }
}

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/actors/ovl_Npc_Shop_Master/ac_npc_shop_master/func_809CC8D0_jp.s")

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/actors/ovl_Npc_Shop_Master/ac_npc_shop_master/func_809CC998_jp.s")

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/actors/ovl_Npc_Shop_Master/ac_npc_shop_master/func_809CCA34_jp.s")

void func_809CCC5C_jp(Npc_Shop_Master* self, Game_Play* play) {
    extern void func_809CDFF4_jp(Npc_Shop_Master*, Game_Play*, s32);

    extern s32 func_8009E908_jp(MessageWindow*);

    s32 order = mDemo_Get_OrderValue(4, 9);
    MessageWindow* window = mMsg_Get_base_window_p();

    if (order != 0 && func_8009E908_jp(window) == TRUE) {
        mDemo_Set_OrderValue(4, 9, 0);
        func_809CDFF4_jp(self, play, 0x10);
    }
}

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/actors/ovl_Npc_Shop_Master/ac_npc_shop_master/func_809CCCD0_jp.s")

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/actors/ovl_Npc_Shop_Master/ac_npc_shop_master/func_809CCDB8_jp.s")

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/actors/ovl_Npc_Shop_Master/ac_npc_shop_master/func_809CCE4C_jp.s")

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/actors/ovl_Npc_Shop_Master/ac_npc_shop_master/func_809CCF28_jp.s")

void func_809CD038_jp(Npc_Shop_Master* self, Game_Play* play) {
    extern void func_809CDFF4_jp(Npc_Shop_Master*, Game_Play*, s32);

    if (mDemo_Get_OrderValue(4, 9) != 0) {
        mDemo_Set_OrderValue(4, 9, 0);
        func_809CDFF4_jp(self, play, 0x18);
    }
}

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/actors/ovl_Npc_Shop_Master/ac_npc_shop_master/func_809CD088_jp.s")

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/actors/ovl_Npc_Shop_Master/ac_npc_shop_master/func_809CD14C_jp.s")

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/actors/ovl_Npc_Shop_Master/ac_npc_shop_master/func_809CD2FC_jp.s")

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/actors/ovl_Npc_Shop_Master/ac_npc_shop_master/func_809CD3B0_jp.s")

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/actors/ovl_Npc_Shop_Master/ac_npc_shop_master/func_809CD580_jp.s")

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/actors/ovl_Npc_Shop_Master/ac_npc_shop_master/func_809CD5E8_jp.s")

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/actors/ovl_Npc_Shop_Master/ac_npc_shop_master/func_809CD640_jp.s")

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/actors/ovl_Npc_Shop_Master/ac_npc_shop_master/func_809CD6AC_jp.s")

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/actors/ovl_Npc_Shop_Master/ac_npc_shop_master/func_809CD718_jp.s")

void func_809CD7B4_jp(Npc_Shop_Master* self) {
    mDemo_Set_msg_num(func_809CB7E4_jp(0x23));
    mDemo_Set_camera(0x1);
}

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/actors/ovl_Npc_Shop_Master/ac_npc_shop_master/func_809CD7E8_jp.s")

void func_809CD880_jp(Npc_Shop_Master* self, Game_Play* play) {
    extern void func_809CDFF4_jp(Npc_Shop_Master*, Game_Play*, s32);

    extern s32 func_8009EA18_jp(MessageWindow*);
    extern void func_8009D4F0_jp(MessageWindow*);
    MessageWindow* window = mMsg_Get_base_window_p();

    if (func_8009EA18_jp(window) == TRUE) {
        func_8009D4F0_jp(window);
        func_809CDFF4_jp(self, play, 0x2A);
    }
}

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/actors/ovl_Npc_Shop_Master/ac_npc_shop_master/func_809CD8D8_jp.s")

void func_809CD94C_jp(Npc_Shop_Master* self, Game_Play* play) {
    func_809CADB0_jp(self);
}

void func_809CD970_jp(Npc_Shop_Master* self, Game_Play* play) {
    self->nextZone = self->zone;
    func_809CAD90_jp(self);
}

void func_809CD998_jp(Npc_Shop_Master* self, Game_Play* play) {
    mDemo_Set_OrderValue(4, 9, 0);
    func_809CADB0_jp(self);
}

void func_809CD9D0_jp(Npc_Shop_Master* self, Game_Play* play) {
    mDemo_Set_OrderValue(4, 9, 0);
}

void func_809CDA00_jp(Npc_Shop_Master* self, Game_Play* play) {
    mDemo_Set_OrderValue(4, 9, 0);
    func_809CAD90_jp(self);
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

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/actors/ovl_Npc_Shop_Master/ac_npc_shop_master/func_809CDB38_jp.s")

void func_809CDC1C_jp(Npc_Shop_Master* self, Game_Play* play) {
    mDemo_Set_OrderValue(4, 9, 0);
}

void func_809CDC4C_jp(Npc_Shop_Master* self, Game_Play* play) {
    mSM_open_submenu(&play->submenu, SUBMENU_PROGRAM_CATALOG, 0, 0);
    self->nextAction = 0x15;
}

void func_809CDC8C_jp(Npc_Shop_Master* self, Game_Play* play) {
    extern u32 func_800C0194_jp(u16 item);

    func_809CAF58_jp(func_800C0194_jp(self->unk_95E), 3);
}

void func_809CDCC4_jp(Npc_Shop_Master* self, Game_Play* play) {
    mDemo_Set_OrderValue(4, 9, 0);
    func_809CAD90_jp(self);
}

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/actors/ovl_Npc_Shop_Master/ac_npc_shop_master/func_809CDCFC_jp.s")

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/actors/ovl_Npc_Shop_Master/ac_npc_shop_master/func_809CDDE4_jp.s")

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/actors/ovl_Npc_Shop_Master/ac_npc_shop_master/func_809CDE0C_jp.s")

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/actors/ovl_Npc_Shop_Master/ac_npc_shop_master/func_809CDE64_jp.s")

void func_809CDEA0_jp(Npc_Shop_Master* self, Game_Play* play) {
    self->offeredItem = 0;
}

void func_809CDEB0_jp(Npc_Shop_Master* self, Game_Play* play) {
    func_809CAD90_jp(self);
}

void func_809CDED4_jp(Npc_Shop_Master* self, Game_Play* play) {
    extern void func_8009E9E8_jp(MessageWindow* window);

    func_8009E9E8_jp(mMsg_Get_base_window_p());
}

void func_809CDF04_jp(Npc_Shop_Master* self, Game_Play* play) {
    func_809CAD90_jp(self);
}

void func_809CDF28_jp(Npc_Shop_Master* self, Game_Play* play) {
    func_809CADB0_jp(self);
}

void func_809CDF4C_jp(Npc_Shop_Master* self, Game_Play* play) {
    func_809CADDC_jp(self);
}

void func_809CDF70_jp(Npc_Shop_Master* self, Game_Play* play) {
    func_809CAD90_jp(self);
}

void func_809CDF94_jp(Npc_Shop_Master* self, Game_Play* play) {
    extern void func_8009EA04_jp(MessageWindow* window);

    func_8009EA04_jp(mMsg_Get_base_window_p());
}

void func_809CDFC4_jp(Npc_Shop_Master* self, Game_Play* play, s32 action) {
    extern Npc_Shop_MasterActionFunc D_809CE7E0_jp[];

    D_809CE7E0_jp[action](self, play);
}

void func_809CDFF4_jp(Npc_Shop_Master* self, Game_Play* play, s32 action) {
    extern Npc_Shop_MasterActionFunc D_809CE88C_jp[];
    extern void func_809CAAB4_jp(Npc_Shop_Master*, s32);

    self->action = action;
    self->actionFunc = D_809CE88C_jp[action];
    func_809CAAB4_jp(self, action);
    func_809CDFC4_jp(self, play, action);
}

void func_809CE048_jp(Npc_Shop_Master* self, Game_Play* play) {
    extern void func_809CAC8C_jp(Npc_Shop_Master*, Game_Play*);
    s32 unusedStack[2]; /* Retain the original IDO stack frame. */
    Actor* player = (Actor*)get_player_actor_withoutCheck(play);

    common_data.clip.unk_040->unk_D4(&self->actor, play);
    func_809CAAF8_jp(&self->actor);
    func_809CB258_jp(self, player);
    func_809CB2D4_jp(self);
    func_809CAD34_jp(&self->actor);
    self->actionFunc(self, play);
    common_data.clip.unk_040->unk_D8(&self->actor, play);
    func_809CAC8C_jp(self, play);
}

void func_809CE0FC_jp(Actor* actor, Game_Play* play) {
    common_data.clip.unk_040->unk_E4(actor, play);
}
