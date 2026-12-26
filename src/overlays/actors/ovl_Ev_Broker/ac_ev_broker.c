#include "ac_ev_broker.h"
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

void func_809D7C30_jp(Ev_Broker* guest, s32 action);

void aEBRK_actor_ct(Actor* thisx, Game_Play* game_play);
void aEBRK_actor_dt(Actor* thisx, Game_Play* game_play);
void aEBRK_actor_init(Actor* thisx, Game_Play* game_play);
void aEBRK_actor_save(Actor* thisx, Game_Play* game_play);

#define BROKER_HIDE (*(s32*)&common_data.unk10584[0x10])
extern struct_809AEFA4 D_809D8124_jp;
extern s32 D_809D8140_jp[];
extern s32 D_809D8150_jp[];
extern void (*D_809D8158_jp[])(Ev_Broker*);
extern void func_800B2244_jp(Actor*);
extern void func_800B2284_jp(void);
extern s32 func_800B2C3C_jp(Game_Play*, s32, void*);
void func_809D77FC_jp(Ev_Broker* broker, s32 action);
void func_809D785C_jp(Ev_Broker* broker, u8 flag);
s32 func_809D78C0_jp(Actor* check, Actor* thisx, f32 x, f32 z);
s32 func_809D7934_jp(Actor* thisx, Game_Play* game_play);
void func_809D79DC_jp(Ev_Broker* broker, Game_Play* game_play);
s32 func_809D7A58_jp(void);
void func_809D7B20_jp(Ev_Broker* broker);
void func_809D7B94_jp(Ev_Broker* broker);
void func_809D7BB4_jp(Ev_Broker* broker);
void func_809D7BE8_jp(Ev_Broker* broker, s32 action);
void func_809D7C7C_jp(Ev_Broker* broker, Game_Play* game_play);
void func_809D7CB8_jp(Ev_Broker* broker, Game_Play* game_play);
extern ActorFunc D_809D8168_jp[];
void func_809D7CE0_jp(Actor* thisx, Game_Play* game_play, s32 idx);
extern ActorFunc D_809D8174_jp[];
void func_809D7E30_jp(Actor* thisx, Game_Play* game_play, s32 idx);
extern ActorFunc D_809D817C_jp[];
void func_809D7F0C_jp(Actor* thisx, Game_Play* game_play, s32 idx);
void func_809D7D10_jp(Ev_Broker* broker, Game_Play* game_play);
void func_809D7E00_jp(Ev_Broker* broker, Game_Play* game_play);
void func_809D7E60_jp(Ev_Broker* broker, Game_Play* game_play);
void func_809D7EA0_jp(Actor* thisx, Game_Play* game_play);
s32 func_809D7A94_jp(PersonalID_c*, s32);
void func_809D783C_jp(Ev_Broker*);
void func_809D7F3C_jp(Actor* thisx);
void func_809D7FE8_jp(Actor* thisx, Game_Play* game_play);
s32 func_809D801C_jp(Ev_Broker* broker, Game_Play* game_play);
s32 func_809D804C_jp(Actor* thisx, Game_Play* game_play);
void func_809D808C_jp(Actor* thisx, Game_Play* game_play);
void func_809D80D4_jp(Actor* thisx, Game_Play* game_play);

#if 0
ActorProfile Ev_Broker_Profile = {
    /* */ ACTOR_EV_BROKER,
    /* */ ACTOR_PART_NPC,
    /* */ ACTOR_FLAG_10 | ACTOR_FLAG_20,
    /* */ 0xD001,
    /* */ GAMEPLAY_KEEP,
    /* */ sizeof(Ev_Broker),
    /* */ aEBRK_actor_ct,
    /* */ aEBRK_actor_dt,
    /* */ aEBRK_actor_init,
    /* */ (void*)none_proc1,
    /* */ aEBRK_actor_save,
};
#endif

void aEBRK_actor_ct(Actor* thisx, Game_Play* game_play) {
    Ev_Broker* broker = (Ev_Broker*)thisx;
    if (common_data.clip.unk_040->unk_BC(thisx, game_play) == 1) {
        broker->schedule_proc = func_809D7F0C_jp;
        common_data.clip.unk_040->unk_C0(thisx, game_play, &D_809D8124_jp);
        thisx->colStatus.mass = 254;
        if (!func_809D7A58_jp() || !func_809D7934_jp(thisx, game_play)) {
            broker->talk_request = (ActorFunc)none_proc1;
            broker->next_action = 3;
        } else {
            s32 hide = BROKER_HIDE;
            broker->hide_request = hide;
            if (hide == 1) {
                broker->talk_request = (ActorFunc)none_proc1;
                broker->next_action = 3;
            } else broker->next_action = 0;
        }
    }
}

void aEBRK_actor_save(Actor* thisx, Game_Play* game_play) {
    common_data.clip.unk_040->unk_C8(thisx, game_play);
}

void aEBRK_actor_dt(Actor* thisx, Game_Play* game_play) {
    common_data.clip.unk_040->unk_C4(thisx, game_play);
    func_8007D42C_jp();
    BROKER_HIDE = 0;
    func_800814B8_jp(0x3E, thisx);
}

void aEBRK_actor_init(Actor* thisx, Game_Play* game_play) {
    common_data.clip.unk_040->unk_CC(thisx, game_play);
}

void func_809D77FC_jp(Ev_Broker* broker, s32 action) {
    common_data.clip.unk_040->animation_init_proc(&broker->actor, D_809D8140_jp[action], 0);
}

void func_809D783C_jp(Ev_Broker* guest) {
    guest->act_priority = 4;
    guest->act_idx = 0x12;
    guest->act_type = 2;
}

void func_809D785C_jp(Ev_Broker* broker, u8 flag) {
    if (broker->talk_lock != flag) {
        if (flag == 1) func_800B2244_jp(&broker->actor);
        else func_800B2284_jp();
        broker->talk_lock = flag;
    }
}

s32 func_809D78C0_jp(Actor* check, Actor* thisx, f32 x, f32 z) {
    s32 res = 1;
    while (check != NULL) {
        if (check != thisx) {
            f32 dx = check->world.pos.x - x;
            f32 dz = check->world.pos.z - z;
            if (dx*dx + dz*dz < 1600.0f) { res = 0; break; }
        }
        check = check->next;
    }
    return res;
}

s32 func_809D7934_jp(Actor* thisx, Game_Play* game_play) {
    f32 x = thisx->world.pos.x;
    f32 z = thisx->world.pos.z;
    s32 i;
    s32 res = 1;
    for (i = 0; i < 2; i++) {
        if (!func_809D78C0_jp(game_play->actorInfo.actorLists[D_809D8150_jp[i]].head, thisx, x, z)) { res = 0; break; }
    }
    return res;
}

void func_809D79DC_jp(Ev_Broker* broker, Game_Play* game_play) {
    Actor* tent = broker->tent_actor;
    if (tent == NULL) {
        broker->tent_actor = Actor_info_name_search(&game_play->actorInfo, 0x36, 0);
    } else if (tent->name != 0x36 || (tent->update == NULL && tent->draw == NULL)) {
        Actor_delete(&broker->actor);
    }
}

s32 func_809D7A58_jp(void) {
    s32 count = 0;
    u16* item = common_data.save.eventSaveInfo.brokerItems;
    s32 i;

    for (i = 0; i < 3; i++, item++) {
        if (*item != 0) {
            count++;
        }
    }

    return count;
}

s32 func_809D7A94_jp(PersonalID_c* id, s32 count) {
    s32 result = -1;
    s32 i;
    for (i = 0; i < count; i++, id++) {
        if (mPr_CheckCmpPersonalID(id, &common_data.privateInfo->playerId) == TRUE) {
            result = i;
        }
    }
    return result;
}

void func_809D7B20_jp(Ev_Broker* broker) {
    s32 anim = 5;
    if (!chase_angle(&broker->actor.shape.rot.y, 0, 0x400)) anim = 1;
    broker->actor.world.rot.y = broker->actor.shape.rot.y;
    if (anim != broker->animation_id) common_data.clip.unk_040->animation_init_proc(&broker->actor, anim, 0);
}

void func_809D7B94_jp(Ev_Broker* broker) {
    if (broker->actor.shape.rot.y == broker->move_angle) {
        broker->action_step = 255;
    }
}

void func_809D7BB4_jp(Ev_Broker* broker) {
    f32 dist = broker->actor.home.pos.z - broker->actor.world.pos.z;
    if (dist > 60.0f) broker->action_step = 255;
}

void func_809D7BE8_jp(Ev_Broker* broker, s32 action) {
    if (action == 2) {
        broker->decel = broker->accel = 0.1f;
        broker->max_speed = 1.0f;
    } else {
        broker->actor.speed = 0.0f; broker->max_speed = 0.0f; broker->accel = 0.0f; broker->decel = 0.0f;
    }
}

void func_809D7C30_jp(Ev_Broker* broker, s32 action) {
    broker->action_step = 0;
    broker->action = action;
    broker->action_proc = D_809D8158_jp[action];
    func_809D77FC_jp(broker, action);
    func_809D7BE8_jp(broker, action);
}

void func_809D7C7C_jp(Ev_Broker* broker, Game_Play* game_play) {
    broker->act_obj = 1;
}

void func_809D7C90_jp(Ev_Broker* guest, Game_Play* play) {
    guest->step = 0;
    func_809D7C30_jp(guest, guest->next_action);
}

void func_809D7CB8_jp(Ev_Broker* broker, Game_Play* game_play) {
    broker->action_proc(broker);
}

void func_809D7CE0_jp(Actor* thisx, Game_Play* game_play, s32 idx) {
    D_809D8168_jp[idx](thisx, game_play);
}

void func_809D7D10_jp(Ev_Broker* broker, Game_Play* game_play) {
    if (broker->step == 255) {
        func_809D783C_jp(broker);
        if (broker->act_index == 6) {
            broker->move_angle = -0x8000;
            broker->turn_step = 0x800;
            broker->next_action = 1;
            func_800B2C3C_jp(game_play, 0, NULL);
        }
    } else if (broker->action_step == 255) {
        switch (broker->action) {
        case 1: broker->demo_flg = 0x3FF; func_809D7C30_jp(broker, 2); break;
        case 2: broker->hide_request = 1; mPlib_request_main_wait_type3(game_play); func_809D785C_jp(broker, 0); func_809D7C30_jp(broker, 3); break;
        }
    }
}

void func_809D7E00_jp(Ev_Broker* broker, Game_Play* game_play) {
    broker->interrupt_flags = 0;
    broker->act_proc = func_809D7CE0_jp;
    func_809D783C_jp(broker);
}

void func_809D7E30_jp(Actor* thisx, Game_Play* game_play, s32 idx) {
    D_809D8174_jp[idx](thisx, game_play);
}

void func_809D7E60_jp(Ev_Broker* broker, Game_Play* game_play) {
    broker->think_proc = func_809D7E30_jp;
    common_data.clip.unk_040->unk_110(&broker->actor, game_play, 8, 0);
}

void func_809D7EA0_jp(Actor* thisx, Game_Play* game_play) {
    if (!common_data.clip.unk_040->unk_110(thisx, game_play, -1, 1)) {
        common_data.clip.unk_040->unk_110(thisx, game_play, -1, 2);
    }
}

void func_809D7F0C_jp(Actor* thisx, Game_Play* game_play, s32 idx) {
    D_809D817C_jp[idx](thisx, game_play);
}

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/actors/ovl_Ev_Broker/ac_ev_broker/func_809D7F3C_jp.s")

void func_809D7FE8_jp(Actor* thisx, Game_Play* game_play) {
    mDemo_Request(7, thisx, func_809D7F3C_jp);
}

s32 func_809D801C_jp(Ev_Broker* broker, Game_Play* game_play) {
    broker->talk_request = (ActorFunc)none_proc1;
    mDemo_Set_ListenAble();
    return 1;
}

s32 func_809D804C_jp(Actor* thisx, Game_Play* game_play) {
    s32 ret = 0;
    if (!mDemo_Check(7, thisx)) ret = 1;
    return ret;
}

void func_809D808C_jp(Actor* thisx, Game_Play* game_play) {
    common_data.clip.unk_040->unk_D0(thisx, game_play);
    func_809D79DC_jp((Ev_Broker*)thisx, game_play);
}

void func_809D80D4_jp(Actor* thisx, Game_Play* game_play) {
    common_data.clip.unk_040->unk_E4(thisx, game_play);
}
