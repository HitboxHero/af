#include "ac_npc_mamedanuki.h"
#include "m_lib.h"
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

void aNMD_actor_ct(Actor* thisx, Game_Play* game_play);
void aNMD_actor_dt(Actor* thisx, Game_Play* game_play);
void aNMD_actor_init(Actor* thisx, Game_Play* game_play);
void aNMD_actor_save(Actor* thisx, Game_Play* game_play);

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

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/actors/ovl_Npc_Mamedanuki/ac_npc_mamedanuki/func_809B6B58_jp.s")

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/actors/ovl_Npc_Mamedanuki/ac_npc_mamedanuki/func_809B6C34_jp.s")

void func_809B6C80_jp(Npc_Mamedanuki* self, Game_Play* play) {
    extern void func_809B9FD0_jp(Npc_Mamedanuki*, Game_Play*, s32);

    if (get_player_actor_withoutCheck(play) != NULL) {
        s16 delta = self->actor.shape.rot.y - self->playerAngle;

        if ((delta >= 0 ? delta : -delta) > 0x4000) {
            func_809B9FD0_jp(self, play, 0x27);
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

void func_809B6E58_jp(Actor* actor, s32 action) {
    extern s32 D_809BCB80_jp[][2];
    s32* entry = D_809BCB80_jp[action];

    common_data.clip.unk_040->unk_104(actor, entry[0], entry[1], action);
}

void func_809B6E9C_jp(Actor* actor) {
    mCoBG_BgCheckControll(NULL, actor, 8.0f, 0.0f, TRUE, FALSE, FALSE);
}

void func_809B6ED8_jp(Npc_Mamedanuki* self) {
    s32 count = self->countdown;

    if (count < 0) {
        count = 90;
    } else if (count != 0) {
        count--;
    }
    self->countdown = count;
}

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/actors/ovl_Npc_Mamedanuki/ac_npc_mamedanuki/func_809B6F04_jp.s")

void func_809B6F88_jp(void) {
    extern void func_8009D1A8_jp(void);

    func_8009D1A8_jp();
    mDemo_Set_ListenAble();
}

void func_809B6FB0_jp(Npc_Mamedanuki* self, Game_Play* play) {
    extern void func_80061280_jp(Game_Play*, Actor*, xyz_t*, s32);
    xyz_t tile;
    Actor* player = (Actor*)get_player_actor_withoutCheck(play);

    mFI_UtNum2CenterWpos(&tile, self->offerTileX, self->offerTileZ);
    tile.y = mCoBG_GetBgY_OnlyCenter_FromWpos2(tile, -40.0f);
    func_80061280_jp(play, player, &tile, 5);
}

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/actors/ovl_Npc_Mamedanuki/ac_npc_mamedanuki/func_809B7030_jp.s")

void func_809B70D8_jp(Actor* actor) {
    if (mDemo_Check(8, actor) == TRUE || mDemo_Check(7, actor) == TRUE) {
        common_data.clip.unk_040->unk_100(actor);
    }
}

void func_809B7134_jp(Npc_Mamedanuki* self) {
    self->actor.speed = 0.0f;
    self->movementTarget.x = 0.0f;
    self->movementTarget.y = 0.0f;
    self->movementTarget.z = 0.0f;
}

void func_809B7154_jp(Npc_Mamedanuki* self) {
    self->movementTarget.x = 1.0f;
    self->movementTarget.y = 0.1f;
    self->movementTarget.z = 0.2f;
}

void func_809B7180_jp(Npc_Mamedanuki* self) {
    self->movementTarget.x = 4.0f;
    self->movementTarget.y = 0.4f;
    self->movementTarget.z = 0.8f;
}

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/actors/ovl_Npc_Mamedanuki/ac_npc_mamedanuki/func_809B71AC_jp.s")

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/actors/ovl_Npc_Mamedanuki/ac_npc_mamedanuki/func_809B7238_jp.s")

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/actors/ovl_Npc_Mamedanuki/ac_npc_mamedanuki/func_809B7274_jp.s")

void func_809B72D4_jp(u32 value, s32 slot) {
    char text[10];

    mFont_UnintToString(text, value, sizeof(text), TRUE, FALSE);
    mMsg_Set_free_str(mMsg_Get_base_window_p(), slot, text, sizeof(text));
}

void func_809B7328_jp(u16 item, s32 slot) {
    char name[10];

    mIN_copy_name_str(name, item);
    mMsg_Set_item_str(mMsg_Get_base_window_p(), slot, name, sizeof(name));
}

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/actors/ovl_Npc_Mamedanuki/ac_npc_mamedanuki/func_809B7370_jp.s")

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/actors/ovl_Npc_Mamedanuki/ac_npc_mamedanuki/func_809B73C0_jp.s")

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/actors/ovl_Npc_Mamedanuki/ac_npc_mamedanuki/func_809B7494_jp.s")

void func_809B765C_jp(Npc_Mamedanuki* self, Actor* player) {
    extern u8 func_809B6B58_jp(Npc_Mamedanuki*, xyz_t);

    self->currentZone = func_809B6B58_jp(self, self->actor.world.pos);
    if (player != NULL) {
        self->playerZone = func_809B6B58_jp(self, player->world.pos);
    }
}

void func_809B76D8_jp(Npc_Mamedanuki* self) {
    self->playerAngle = self->actor.yawTowardsPlayer;
}

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/actors/ovl_Npc_Mamedanuki/ac_npc_mamedanuki/func_809B76E8_jp.s")

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/actors/ovl_Npc_Mamedanuki/ac_npc_mamedanuki/func_809B77B8_jp.s")

void func_809B78B0_jp(u32 price) {
    extern u32 func_809B77B8_jp(u32, u32);
    u32 wallet = common_data.privateInfo->inventory.wallet;

    if (wallet < price) {
        wallet = func_809B77B8_jp(wallet, price);
    } else {
        wallet -= price;
    }
    common_data.privateInfo->inventory.wallet = wallet;
}

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/actors/ovl_Npc_Mamedanuki/ac_npc_mamedanuki/func_809B7904_jp.s")

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/actors/ovl_Npc_Mamedanuki/ac_npc_mamedanuki/func_809B79AC_jp.s")

s32 func_809B7AA8_jp(u16 item) {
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

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/actors/ovl_Npc_Mamedanuki/ac_npc_mamedanuki/func_809B7B44_jp.s")

s32 func_809B7B94_jp(u16 item) {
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

s32 func_809B7BE8_jp(s32 index) {
    if (index < 0) {
        index = 0x82A;
    } else {
        index += 0x16FD;
    }
    return index;
}

void func_809B7C08_jp(MessageWindow* window, Npc_Mamedanuki* self, s32 message) {
    func_8009DBA4_jp(window, message);
    self->choice = message;
}

void func_809B7C38_jp(MessageWindow* window, Npc_Mamedanuki* self, s32 choice) {
    extern s32 func_8009E658_jp(MessageWindow*, s32);

    func_8009E658_jp(window, choice);
    self->choice = choice;
}

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/actors/ovl_Npc_Mamedanuki/ac_npc_mamedanuki/func_809B7C68_jp.s")

void func_809B7D78_jp(Npc_Mamedanuki* self) {
    extern void func_809B7370_jp(Npc_Mamedanuki*);
    extern void func_809B7C68_jp(void);

    func_809B7370_jp(self);
    func_809B7C68_jp();
    mDemo_Set_camera(1);
    mDemo_Set_msg_num(func_809B7BE8_jp(40));
}

void func_809B7DB8_jp(Npc_Mamedanuki* self) {
    extern void func_809B7370_jp(Npc_Mamedanuki*);
    extern void func_809B7C68_jp(void);

    func_809B7370_jp(self);
    func_809B7C68_jp();
    mDemo_Set_camera(12);
    mDemo_Set_msg_num(func_809B7BE8_jp(61));
}

void func_809B7DF8_jp(Npc_Mamedanuki* self) {
    extern void func_809B7370_jp(Npc_Mamedanuki*);
    extern void func_809B7C68_jp(void);
    UNUSED u32 pad;
    u16 item = self->offeredItem;
    u8 camera;

    func_809B7370_jp(self);
    func_809B7C68_jp();
    if (((item & 0xF000) >> 12) == 1 || (item >= 0x2204 && item < 0x2224)) {
        camera = 12;
    } else {
        camera = 1;
    }
    mDemo_Set_camera(camera);
    mDemo_Set_msg_num(func_809B7BE8_jp(0x1E));
}

void func_809B7E70_jp(Npc_Mamedanuki* self) {
    mDemo_Set_msg_num(func_809B7BE8_jp(0x17));
}

void func_809B7E9C_jp(Npc_Mamedanuki* self) {
    mDemo_Set_camera(1);
    mDemo_Set_msg_num(0x10E2);
}

void func_809B7EC8_jp(Npc_Mamedanuki* self, Game_Play* play) {
    extern void func_809B9FD0_jp(Npc_Mamedanuki*, Game_Play*, s32);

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
        func_809B9FD0_jp(self, play, action);
    }
}

void func_809B7F2C_jp(Npc_Mamedanuki* self, Game_Play* play) {
    extern void func_809B9FD0_jp(Npc_Mamedanuki*, Game_Play*, s32);

    func_809B9FD0_jp(self, play, 2);
}

void func_809B7F4C_jp(Npc_Mamedanuki* self, Game_Play* play) {
    extern void func_809B9FD0_jp(Npc_Mamedanuki*, Game_Play*, s32);

    func_809B9FD0_jp(self, play, 7);
}

void func_809B7F6C_jp(Npc_Mamedanuki* self, Game_Play* play) {
    extern void func_809B9FD0_jp(Npc_Mamedanuki*, Game_Play*, s32);

    func_809B9FD0_jp(self, play, 2);
}

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/actors/ovl_Npc_Mamedanuki/ac_npc_mamedanuki/func_809B7F8C_jp.s")

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/actors/ovl_Npc_Mamedanuki/ac_npc_mamedanuki/func_809B80C4_jp.s")

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/actors/ovl_Npc_Mamedanuki/ac_npc_mamedanuki/func_809B8168_jp.s")

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/actors/ovl_Npc_Mamedanuki/ac_npc_mamedanuki/func_809B837C_jp.s")

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/actors/ovl_Npc_Mamedanuki/ac_npc_mamedanuki/func_809B844C_jp.s")

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/actors/ovl_Npc_Mamedanuki/ac_npc_mamedanuki/func_809B84A8_jp.s")

void func_809B8520_jp(Npc_Mamedanuki* self, Game_Play* play) {
    extern void func_809B9FD0_jp(Npc_Mamedanuki*, Game_Play*, s32);

    if (self->actor.world.pos.z < 160.0f) {
        self->actor.world.pos.z = 160.0f;
        func_809B9FD0_jp(self, play, self->action + 1);
    }
}

void func_809B8564_jp(Npc_Mamedanuki* self, Game_Play* play) {
    extern void func_809B9FD0_jp(Npc_Mamedanuki*, Game_Play*, s32);

    if (!mDemo_Check(8, &self->actor) && !mDemo_Check(7, &self->actor)) {
        self->unk_930 = 0;
        func_809B9FD0_jp(self, play, 0x22);
    }
}

void func_809B85BC_jp(Npc_Mamedanuki* self) {
    mDemo_Set_msg_num(func_809B7BE8_jp(0x17));
    mDemo_Set_talk_turn(FALSE);
}

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/actors/ovl_Npc_Mamedanuki/ac_npc_mamedanuki/func_809B85F0_jp.s")

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/actors/ovl_Npc_Mamedanuki/ac_npc_mamedanuki/func_809B8668_jp.s")

void func_809B87A4_jp(Npc_Mamedanuki* self, Game_Play* play) {
    extern void func_809B9FD0_jp(Npc_Mamedanuki*, Game_Play*, s32);

    if (!mDemo_Check(8, &self->actor) && !mDemo_Check(7, &self->actor)) {
        self->offeredItem = 0;
        func_809B9FD0_jp(self, play, 0x22);
    }
}

void func_809B87FC_jp(Npc_Mamedanuki* self, Game_Play* play) {
    extern void func_809B9FD0_jp(Npc_Mamedanuki*, Game_Play*, s32);

    if (mDemo_Get_OrderValue(4, 9) != 0 && func_8009E908_jp(mMsg_Get_base_window_p())) {
        mDemo_Set_OrderValue(4, 9, 0);
        func_809B9FD0_jp(self, play, self->action + 1);
    }
}

void func_809B8868_jp(Npc_Mamedanuki* self, Game_Play* play) {
    extern void func_809B9FD0_jp(Npc_Mamedanuki*, Game_Play*, s32);

    extern s32 func_8009D274_jp(MessageWindow*);

    if (func_8009D274_jp(mMsg_Get_base_window_p()) == TRUE) {
        func_809B9FD0_jp(self, play, self->action + 1);
    }
}

void func_809B88B4_jp(Npc_Mamedanuki* self, Game_Play* play) {
    extern void func_809B9FD0_jp(Npc_Mamedanuki*, Game_Play*, s32);

    if (play->submenu.unk_DC == FALSE) {
        func_809B9FD0_jp(self, play, self->action + 1);
    }
}

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/actors/ovl_Npc_Mamedanuki/ac_npc_mamedanuki/func_809B88E4_jp.s")

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/actors/ovl_Npc_Mamedanuki/ac_npc_mamedanuki/func_809B89AC_jp.s")

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/actors/ovl_Npc_Mamedanuki/ac_npc_mamedanuki/func_809B8A48_jp.s")

void func_809B8C70_jp(Npc_Mamedanuki* self, Game_Play* play) {
    extern void func_809B9FD0_jp(Npc_Mamedanuki*, Game_Play*, s32);

    s32 order = mDemo_Get_OrderValue(4, 9);
    MessageWindow* window = mMsg_Get_base_window_p();

    if (order != 0 && func_8009E908_jp(window) == TRUE) {
        mDemo_Set_OrderValue(4, 9, 0);
        func_809B9FD0_jp(self, play, 0x10);
    }
}

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/actors/ovl_Npc_Mamedanuki/ac_npc_mamedanuki/func_809B8CE4_jp.s")

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/actors/ovl_Npc_Mamedanuki/ac_npc_mamedanuki/func_809B8DCC_jp.s")

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/actors/ovl_Npc_Mamedanuki/ac_npc_mamedanuki/func_809B8E60_jp.s")

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/actors/ovl_Npc_Mamedanuki/ac_npc_mamedanuki/func_809B8F3C_jp.s")

void func_809B904C_jp(Npc_Mamedanuki* self, Game_Play* play) {
    extern void func_809B9FD0_jp(Npc_Mamedanuki*, Game_Play*, s32);

    if (mDemo_Get_OrderValue(4, 9) != 0) {
        mDemo_Set_OrderValue(4, 9, 0);
        func_809B9FD0_jp(self, play, 0x18);
    }
}

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/actors/ovl_Npc_Mamedanuki/ac_npc_mamedanuki/func_809B909C_jp.s")

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/actors/ovl_Npc_Mamedanuki/ac_npc_mamedanuki/func_809B9160_jp.s")

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/actors/ovl_Npc_Mamedanuki/ac_npc_mamedanuki/func_809B9310_jp.s")

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/actors/ovl_Npc_Mamedanuki/ac_npc_mamedanuki/func_809B93C4_jp.s")

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/actors/ovl_Npc_Mamedanuki/ac_npc_mamedanuki/func_809B9594_jp.s")

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/actors/ovl_Npc_Mamedanuki/ac_npc_mamedanuki/func_809B95FC_jp.s")

void func_809B9654_jp(Npc_Mamedanuki* self, Game_Play* play) {
    extern void func_809B9FD0_jp(Npc_Mamedanuki*, Game_Play*, s32);

    extern s32 func_809B837C_jp(Npc_Mamedanuki*, Game_Play*);
    extern s32 func_809B7494_jp(Npc_Mamedanuki*, Game_Play*);
    extern void func_809B6C80_jp(Npc_Mamedanuki*, Game_Play*);

    if (func_809B837C_jp(self, play) != TRUE) {
        s32 action = func_809B7494_jp(self, play);

        if (action != self->action) {
            func_809B9FD0_jp(self, play, action);
        } else {
            func_809B6C80_jp(self, play);
        }
    }
}

void func_809B96C0_jp(Npc_Mamedanuki* self, Game_Play* play) {
    extern void func_809B9FD0_jp(Npc_Mamedanuki*, Game_Play*, s32);

    extern s32 func_809B837C_jp(Npc_Mamedanuki*, Game_Play*);
    extern s32 func_809B7494_jp(Npc_Mamedanuki*, Game_Play*);
    extern void func_809B6D18_jp(Npc_Mamedanuki*, Game_Play*);

    if (func_809B837C_jp(self, play) != TRUE) {
        s32 action = func_809B7494_jp(self, play);

        if (action != self->action) {
            func_809B9FD0_jp(self, play, action);
        } else {
            func_809B6D18_jp(self, play);
        }
    }
}

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/actors/ovl_Npc_Mamedanuki/ac_npc_mamedanuki/func_809B972C_jp.s")

void func_809B97C8_jp(Npc_Mamedanuki* self) {
    mDemo_Set_msg_num(func_809B7BE8_jp(0x23));
    mDemo_Set_camera(1);
}

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/actors/ovl_Npc_Mamedanuki/ac_npc_mamedanuki/func_809B97FC_jp.s")

void func_809B989C_jp(Npc_Mamedanuki* self, Game_Play* play) {
    chase_angle(&self->actor.shape.rot.y, self->playerAngle, 0x800);
}

void func_809B98CC_jp(Npc_Mamedanuki* self, Game_Play* play) {
    extern void func_809B9FD0_jp(Npc_Mamedanuki*, Game_Play*, s32);

    extern s32 func_8009EA18_jp(MessageWindow*);
    extern void func_8009D4F0_jp(MessageWindow*);
    MessageWindow* window = mMsg_Get_base_window_p();

    if (func_8009EA18_jp(window) == TRUE) {
        func_8009D4F0_jp(window);
        func_809B9FD0_jp(self, play, 0x2B);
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
    func_809B7154_jp(self);
}

void func_809B99B4_jp(Npc_Mamedanuki* self, Game_Play* play) {
    self->nextZone = self->currentZone;
    func_809B7134_jp(self);
}

void func_809B99DC_jp(Npc_Mamedanuki* self, Game_Play* play) {
    mDemo_Set_OrderValue(4, 9, 0);
    func_809B7134_jp(self);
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

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/actors/ovl_Npc_Mamedanuki/ac_npc_mamedanuki/func_809B9B14_jp.s")

void func_809B9BF8_jp(Npc_Mamedanuki* self, Game_Play* play) {
    mDemo_Set_OrderValue(4, 9, 0);
}

void func_809B9C28_jp(Npc_Mamedanuki* self, Game_Play* play) {
    mSM_open_submenu(&play->submenu, 20, 0, 0);
    self->nextAction = 21;
}

void func_809B9C68_jp(Npc_Mamedanuki* self, Game_Play* play) {
    extern s32 func_800C0194_jp(u16);

    func_809B72D4_jp(func_800C0194_jp(self->tradeItem), 3);
}

void func_809B9CA0_jp(Npc_Mamedanuki* self, Game_Play* play) {
    mDemo_Set_OrderValue(4, 9, 0);
    func_809B7134_jp(self);
}

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/actors/ovl_Npc_Mamedanuki/ac_npc_mamedanuki/func_809B9CD8_jp.s")

void func_809B9DC0_jp(Npc_Mamedanuki* self, Game_Play* play) {
    extern void func_809B9CD8_jp(Npc_Mamedanuki*, Game_Play*);

    func_809B9CD8_jp(self, play);
    self->offeredItem = 0;
}

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/actors/ovl_Npc_Mamedanuki/ac_npc_mamedanuki/func_809B9DE8_jp.s")

void func_809B9E40_jp(Npc_Mamedanuki* self, Game_Play* play) {
    extern void func_809B9DE8_jp(Npc_Mamedanuki*, Game_Play*);

    mDemo_Set_OrderValue(4, 9, 0);
    func_809B9DE8_jp(self, play);
}

void func_809B9E7C_jp(Npc_Mamedanuki* self, Game_Play* play) {
    self->offeredItem = 0;
}

void func_809B9E8C_jp(Npc_Mamedanuki* self, Game_Play* play) {
    func_809B7134_jp(self);
}

void func_809B9EB0_jp(Npc_Mamedanuki* self, Game_Play* play) {
    extern void func_8009E9E8_jp(MessageWindow*);

    func_8009E9E8_jp(mMsg_Get_base_window_p());
}

void func_809B9EE0_jp(Npc_Mamedanuki* self, Game_Play* play) {
    func_809B7134_jp(self);
}

void func_809B9F04_jp(Npc_Mamedanuki* self, Game_Play* play) {
    func_809B7154_jp(self);
}

void func_809B9F28_jp(Npc_Mamedanuki* self, Game_Play* play) {
    func_809B7180_jp(self);
}

void func_809B9F4C_jp(Npc_Mamedanuki* self, Game_Play* play) {
    func_809B7134_jp(self);
}

void func_809B9F70_jp(Npc_Mamedanuki* self, Game_Play* play) {
    extern void func_8009EA04_jp(MessageWindow*);

    func_8009EA04_jp(mMsg_Get_base_window_p());
}

void func_809B9FA0_jp(Npc_Mamedanuki* self, Game_Play* play, s32 action) {
    extern Npc_MamedanukiActionFunc D_809BD1DC_jp[];

    D_809BD1DC_jp[action](self, play);
}

void func_809B9FD0_jp(Npc_Mamedanuki* self, Game_Play* play, s32 action) {
    extern Npc_MamedanukiActionFunc D_809BD28C_jp[];

    self->action = action;
    self->process = D_809BD28C_jp[action];
    func_809B6E58_jp(&self->actor, action);
    func_809B9FA0_jp(self, play, action);
}

void func_809BA024_jp(Actor* actor, Game_Play* play) {
    extern void func_809B7030_jp(Npc_Mamedanuki*, Game_Play*);
    Npc_Mamedanuki* self = (Npc_Mamedanuki*)actor;
    UNUSED u32 pad;
    Actor* player = (Actor*)get_player_actor_withoutCheck(play);

    common_data.clip.unk_040->unk_D4(actor, play);
    func_809B6E9C_jp(actor);
    if (actor->world.pos.z < 138.0f) {
        actor->world.pos.z = 138.0f;
    }
    func_809B765C_jp(self, player);
    func_809B76D8_jp(self);
    func_809B70D8_jp(actor);
    self->process(self, play);
    common_data.clip.unk_040->unk_D8(actor, play);
    func_809B6E08_jp(actor);
    func_809B7030_jp(self, play);
}

void func_809BA100_jp(Actor* actor, Game_Play* play) {
    common_data.clip.unk_040->unk_E4(actor, play);
}
