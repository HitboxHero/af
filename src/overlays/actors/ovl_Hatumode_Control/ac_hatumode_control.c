#include "macros.h"
#include "ac_hatumode_control.h"
#include "m_lib.h"
#include "m_actor_dlftbls.h"
#include "m_object.h"
#include "m_common_data.h"
#include "m_demo.h"
#include "m_event.h"
#include "m_npc.h"
#include "m_player_lib.h"
#include "m_msg_main.h"
#include "m_choice_main.h"
#include "overlays/gamestates/ovl_play/m_play.h"

void aHTC_actor_ct(Actor* thisx, Game_Play* game_play);
void aHTC_actor_dt(Actor* thisx, Game_Play* game_play);
void aHTC_actor_move(Actor* thisx, Game_Play* game_play);


extern void func_80A8DDE4_jp(Hatumode_Control*, s16);
extern s32 func_80A8D740_jp(s32);
extern s32 func_80A8D810_jp(s32);
extern void func_80A8D8F8_jp(s32);
extern void func_80A8DA20_jp(Actor*);
extern s32 func_80A8DECC_jp(Hatumode_Npc0*);
extern s32 func_80A8E0FC_jp(Hatumode_Npc0*, s32);
extern void func_80A8E11C_jp(Actor*, s32);
extern s32 func_80A8EA44_jp(Hatumode_Npc0*, Game_Play*);
extern s32 func_80A8E21C_jp(Actor*);
extern s32 func_80A8E348_jp(Game_Play*, s32);
extern s32 func_80A8E3F8_jp(Actor*);
extern s32 func_80A8DE30_jp(Hatumode_Npc0*, u8, u8, u8, u16, s16, s16);
extern void func_80A8E480_jp(Hatumode_Npc0*);
extern void func_80A8E54C_jp(Hatumode_Npc0*, Game_Play*);
extern void func_80A8E730_jp(Hatumode_Npc0*, Game_Play*);
extern void func_800B2A48_jp(Game_Play*, xyz_t*, s16);
extern void func_800B2A04_jp(Game_Play*, xyz_t*, s16);
extern s32 D_80A8EB04_jp[4];
extern u16 D_80A8EB14_jp[4];
extern Hatumode_ControlActionFunc D_80A8EB1C_jp[];
extern Hatumode_Npc0ActionFunc D_80A8EB40_jp[];
extern s16 D_80A8EB58_jp[], D_80A8EB64_jp[], D_80A8EB78_jp[], D_80A8EB8C_jp[];
extern u8 D_80A8EB70_jp[], D_80A8EBA0_jp[];
extern s16 D_80A8EBAC_jp[], D_80A8EBB4_jp[];

extern u8 func_80A8E288_jp(u8, s16*);

#if 0
ActorProfile Hatumode_Control_Profile = {
    /* */ ACTOR_HATUMODE_CONTROL,
    /* */ ACTOR_PART_7,
    /* */ ACTOR_FLAG_10,
    /* */ 0x0000,
    /* */ GAMEPLAY_KEEP,
    /* */ sizeof(Hatumode_Control),
    /* */ aHTC_actor_ct,
    /* */ aHTC_actor_dt,
    /* */ aHTC_actor_move,
    /* */ (void*)none_proc1,
    /* */ NULL,
};
#endif

void aHTC_actor_ct(Actor* thisx, Game_Play* game_play) {
    Hatumode_Control* actor = (Hatumode_Control*)thisx;
    actor->clip.talk_info_proc = func_80A8E11C_jp;
    actor->clip.setup_think_proc = func_80A8EA44_jp;
    actor->clip.set_start_proc = func_80A8E21C_jp;
    actor->clip.player_move_proc = func_80A8E348_jp;
    actor->clip.look_player_proc = func_80A8E3F8_jp;
    common_data.clip.hatumodeClip = &actor->clip;
    func_80A8DDE4_jp(actor, 0);
}

void aHTC_actor_dt(Actor* thisx, Game_Play* game_play) {
    common_data.clip.hatumodeClip = NULL;
    func_800814B8_jp(3, thisx);
}

s32 func_80A8D740_jp(s32 cost) {
    s32 total = common_data.privateInfo->inventory.wallet;
    s32 res = FALSE;
    s32 i;
    if (total < cost) {
        for (i = 0; i < 4; i++) {
            total += mPr_GetPossessionItemSumWithCond(common_data.privateInfo, D_80A8EB14_jp[i], 0) * D_80A8EB04_jp[i];
            if (total >= cost) {
                res = TRUE;
                break;
            }
        }
    } else {
        res = TRUE;
    }
    return res;
}

s32 func_80A8D810_jp(s32 money) {
    s32 i;
    s32 count;
    for (i = 0; i < 4; i++) {
        count = mPr_GetPossessionItemSumWithCond(common_data.privateInfo, D_80A8EB14_jp[i], 0);
        while (count != 0) {
            mPr_SetPossessionItem(common_data.privateInfo, mPr_GetPossessionItemIdxWithCond(common_data.privateInfo, D_80A8EB14_jp[i], 0), 0, 0);
            money += D_80A8EB04_jp[i];
            count--;
            if (money >= 0) {
                return money;
            }
        }
    }
    return 0;
}

void func_80A8D8F8_jp(s32 cost) {
    s32 money = common_data.privateInfo->inventory.wallet;
    money -= cost;
    if (money < 0) {
        money = func_80A8D810_jp(money);
    }
    common_data.privateInfo->inventory.wallet = money;
}

void func_80A8D940_jp(Hatumode_Control* actor, Game_Play* game_play) {
    HatumodeSave* event = (HatumodeSave*)mEv_get_save_area(3, 7);
    if (event != NULL && event->state == 1) {
        actor->actor.world.pos.x = event->yashiro_pos[0] + 20;
        actor->actor.world.pos.z = event->yashiro_pos[1] + 40;
        actor->actor.world.pos.y = event->yashiro_pos[2];
        func_80A8DDE4_jp(actor, 1);
    }
}

void func_80A8D9D8_jp(Hatumode_Control* actor, Game_Play* game_play) {
    HatumodeSave* event = (HatumodeSave*)mEv_get_save_area(3, 7);
    if (event->flags0 & 0x8000) {
        func_80A8DDE4_jp(actor, 2);
    }
}

void func_80A8DA20_jp(Actor* thisx) {
    Color_RGBA8 color;
    mDemo_Set_camera(1);
    mDemo_Set_talk_display_name(FALSE);
    mDemo_Set_ListenAble();
    color.r = 255;
    color.g = 60;
    color.b = 40;
    color.a = 255;
    mDemo_Set_talk_window_color(&color);
}

void func_80A8DA7C_jp(Hatumode_Control* actor, Game_Play* game_play) {
    if (mDemo_Check(8, &actor->actor) == TRUE) {
        if (func_80A8D740_jp(50)) {
            func_80A8DDE4_jp(actor, 3);
            mDemo_Set_msg_num(0x112C);
        } else {
            func_80A8DDE4_jp(actor, 4);
            mDemo_Set_msg_num(0x112E);
        }
    } else if (mDemo_Get_talk_actor() == NULL) {
        mDemo_Request(8, &actor->actor, func_80A8DA20_jp);
    }
}

void func_80A8DB18_jp(Hatumode_Control* actor, Game_Play* game_play) {
    if (func_8009E908_jp(mMsg_Get_base_window_p())) {
        if (mChoice_Get_ChoseNum(mChoice_Get_base_window_p()) == 0) {
            func_80A8DDE4_jp(actor, 7);
            func_8009DBA4_jp(mMsg_Get_base_window_p(), 0x112D);
        } else {
            func_80A8DDE4_jp(actor, 4);
            func_8009DBA4_jp(mMsg_Get_base_window_p(), 0x112E);
        }
    }
}

void func_80A8DBAC_jp(Hatumode_Control* actor, Game_Play* game_play) {
    if (!mDemo_Check(8, &actor->actor)) {
        func_80A8DDE4_jp(actor, 5);
    }
}

void func_80A8DBE8_jp(Hatumode_Control* actor, Game_Play* game_play) {
    xyz_t pos;
    HatumodeSave* event = (HatumodeSave*)mEv_get_save_area(3, 7);
    pos.x = event->yashiro_pos[0] + 20;
    pos.y = event->yashiro_pos[2];
    pos.z = event->yashiro_pos[1] + 85;
    if ((mPlib_get_player_actor_main_index(game_play) == 0x56) == FALSE) {
        func_800B2A48_jp(game_play, &pos, -0x8000);
    } else {
        func_80A8DDE4_jp(actor, 6);
    }
}

void func_80A8DC90_jp(Hatumode_Control* actor, Game_Play* game_play) {
    HatumodeSave* event = (HatumodeSave*)mEv_get_save_area(3, 7);
    if ((mPlib_get_player_actor_main_index(game_play) == 0x49) != FALSE) {
        func_80A8DDE4_jp(actor, 1);
        event->flags0 &= ~0x8000;
    }
}

void func_80A8DCF8_jp(Hatumode_Control* actor, Game_Play* game_play) {
    if (!mDemo_Check(8, &actor->actor)) {
        func_80A8DDE4_jp(actor, 8);
        func_80A8D8F8_jp(50);
    }
}

void func_80A8DD3C_jp(Hatumode_Control* actor, Game_Play* game_play) {
    xyz_t pos;
    HatumodeSave* event = (HatumodeSave*)mEv_get_save_area(3, 7);
    pos.x = event->yashiro_pos[0] + 20;
    pos.y = event->yashiro_pos[2];
    pos.z = event->yashiro_pos[1] + 85;
    if ((mPlib_get_player_actor_main_index(game_play) == 0x55) == FALSE) {
        func_800B2A04_jp(game_play, &pos, -0x8000);
    } else {
        func_80A8DDE4_jp(actor, 6);
    }
}

void func_80A8DDE4_jp(Hatumode_Control* actor, s16 index) {
    actor->move_proc = D_80A8EB1C_jp[index];
}

void aHTC_actor_move(Actor* thisx, Game_Play* game_play) {
    Hatumode_Control* actor = (Hatumode_Control*)thisx;
    actor->move_proc(actor, game_play);
}

s32 func_80A8DE30_jp(Hatumode_Npc0* actor, u8 prio, u8 idx, u8 type, u16 obj, s16 move_x, s16 move_z) {
    s32 res = 0;
    if (prio >= actor->act_priority) {
        u16 args[6];
        bzero(args, sizeof(args));
        args[0] = obj;
        args[2] = move_x;
        args[3] = move_z;
        actor->act_priority = prio;
        actor->act_idx = idx;
        actor->act_type = type;
        mem_copy((u8*)actor->act_args, (u8*)args, sizeof(args));
        res = 1;
    }
    return res;
}

s32 func_80A8DECC_jp(Hatumode_Npc0* actor) {
    HatumodeSave* event = (HatumodeSave*)mEv_get_save_area(3, 7);
    switch ((actor->actor.fgName - event->cur_npc_idx - 0xD054) & 3) {
        case 1:
            return (s32)(fqrand() * 3.0f) + actor->base_msg + 3;
        case 2:
            return (s32)(fqrand() * 3.0f) + actor->base_msg + 6;
        case 3:
            return (s32)(fqrand() * 3.0f) + actor->base_msg + 9;
        default:
            return (s32)(fqrand() * 3.0f) + actor->base_msg + 12;
    }
}

void func_80A8DFF8_jp(Hatumode_Npc0* actor, Game_Play* game_play) {
    if (!mDemo_Check(7, &actor->actor) && !mDemo_Check(8, &actor->actor)) {
        func_80A8E0FC_jp(actor, 0);
    }
}

void func_80A8E044_jp(Hatumode_Npc0* actor, Game_Play* game_play) {
    if (func_8009E908_jp(mMsg_Get_base_window_p())) {
        if (mChoice_Get_ChoseNum(mChoice_Get_base_window_p()) == 0) {
            func_80A8E0FC_jp(actor, 1);
            func_8009DBA4_jp(mMsg_Get_base_window_p(), actor->base_msg + 1);
            actor->next_think_idx = 34;
            actor->player = 0;
            mDemo_Set_talk_return_demo_wait(1);
        } else {
            func_80A8E0FC_jp(actor, 0);
            func_8009DBA4_jp(mMsg_Get_base_window_p(), actor->base_msg + 2);
        }
    }
}

s32 func_80A8E0FC_jp(Hatumode_Npc0* actor, s32 index) {
    actor->talk_proc = D_80A8EB40_jp[index];
    return TRUE;
}

void func_80A8E11C_jp(Actor* thisx, s32 type) {
    typedef struct { u8 msg, proc; } TalkData;
    extern TalkData D_80A8EB4C_jp[], D_80A8EB50_jp[];
    Hatumode_Npc0* actor = (Hatumode_Npc0*)thisx;
    TalkData* data;
    if (type != 0) {
        data = &D_80A8EB50_jp[actor->talk_idx];
    } else {
        data = &D_80A8EB4C_jp[actor->talk_idx];
    }
    switch (data->msg) {
        case 0:
            mDemo_Set_msg_num(actor->base_msg);
            break;
        case 1:
            mDemo_Set_msg_num((s32)(fqrand() * 3.0f) + actor->base_msg + 15);
            break;
        case 2:
            mDemo_Set_msg_num(func_80A8DECC_jp(actor));
            break;
    }
    mDemo_Set_talk_turn(1);
    mDemo_Set_camera(3);
    func_80A8E0FC_jp(actor, data->proc);
}

s32 func_80A8E21C_jp(Actor* thisx) {
    s32 idx = thisx->fgName - 0xD058;
    thisx->world.pos.x += D_80A8EB58_jp[idx];
    thisx->world.pos.z += D_80A8EB64_jp[idx];
    return D_80A8EB70_jp[idx];
}

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/actors/ovl_Hatumode_Control/ac_hatumode_control/func_80A8E288_jp.s")

s32 func_80A8E348_jp(Game_Play* game_play, s32 index) {
    HatumodeSave* event = (HatumodeSave*)mEv_get_save_area(3, 7);
    if ((mPlib_get_player_actor_main_index(game_play) == 0x4A) == FALSE) {
        func_800B2C80_jp(game_play, event->yashiro_pos[0] + D_80A8EBAC_jp[index], event->yashiro_pos[1] + D_80A8EBB4_jp[index], 2.0f, 0);
        return FALSE;
    }
    return TRUE;
}

s32 func_80A8E3F8_jp(Actor* thisx) {
    Hatumode_Npc0* npc = (Hatumode_Npc0*)thisx;

    if (npc->step == 0xFF || npc->action_idx == 0) {
        s16 angle = thisx->yawTowardsPlayer - thisx->shape.rot.y;
        u8 action = 3;

        if (ABS(angle) < 0x3000) {
            action = 0;
        }

        func_80A8DE30_jp(npc, 4, action, 2, 1, 0, 0);
    }

    return FALSE;
}

void func_80A8E480_jp(Hatumode_Npc0* actor) {
    switch (mNpc_GetNpcLooks(&actor->actor)) {
        case 1:
        case 3:
    common_data.clip.unk_040->animation_init_proc(&actor->actor, 0xA, 0);
            break;
        case 0:
        case 2:
    common_data.clip.unk_040->animation_init_proc(&actor->actor, 0xB, 0);
            break;
        case 4:
    common_data.clip.unk_040->animation_init_proc(&actor->actor, 0xC, 0);
            break;
        case 5:
    common_data.clip.unk_040->animation_init_proc(&actor->actor, 0xD, 0);
            break;
    }
}

void func_80A8E54C_jp(Hatumode_Npc0* actor, Game_Play* game_play) {
    func_80A8DE30_jp(actor, 4, 0, 0, 0, 0, 0);
}

void func_80A8E584_jp(Hatumode_Npc0* actor, Game_Play* game_play) {
    func_80A8DE30_jp(actor, 4, 2, 3, 0, actor->pos[0], actor->pos[1]);
    actor->timer = 10;
    actor->actor.colStatus.mass = 254;
}

void func_80A8E5DC_jp(Hatumode_Npc0* actor, Game_Play* game_play) {
    func_80A8DE30_jp(actor, 4, 3, 3, 0, actor->actor.world.pos.x, actor->actor.world.pos.z - 10.0f);
}

void func_80A8E63C_jp(Hatumode_Npc0* actor, Game_Play* game_play) {
    switch (actor->think_idx) {
        case 4:
            common_data.clip.unk_040->animation_init_proc(&actor->actor, 0x46, 0);
            break;
        case 5:
            common_data.clip.unk_040->animation_init_proc(&actor->actor, 0x47, 0);
            if (common_data.clip.shrineClip != NULL) {
                common_data.clip.shrineClip->notify();
            }
            break;
    }
    actor->frame.mode = 0;
}

void func_80A8E6E4_jp(Hatumode_Npc0* actor, Game_Play* game_play) {
    func_80A8E54C_jp(actor, game_play);
    common_data.clip.unk_040->animation_init_proc(&actor->actor, 5, 0);
    actor->timer = 60;
}

void func_80A8E730_jp(Hatumode_Npc0* actor, Game_Play* game_play) {
    func_80A8DE30_jp(actor, 4, 3, 3, 0, actor->pos[0], actor->pos[1]);
}

void func_80A8E770_jp(Hatumode_Npc0* actor, Game_Play* game_play) {
    HatumodeSave* event = (HatumodeSave*)mEv_get_save_area(3, 7);
    func_80A8E54C_jp(actor, game_play);
    actor->root = func_80A8E288_jp(actor->root, actor->pos);
    actor->timer = 0;
    switch (actor->think_idx) {
        case 10:
            event->flags1 |= 0x10 << ((actor->actor.fgName - 0xD058) & 1);
            break;
        case 29:
            event->flags1 |= 4 << ((actor->actor.fgName - 0xD058) & 1);
            break;
        case 24:
            event->flags1 |= 1 << ((actor->actor.fgName - 0xD058) & 1);
            break;
    }
}

void func_80A8E870_jp(Hatumode_Npc0* actor, Game_Play* game_play) {
    func_80A8E54C_jp(actor, game_play);
    common_data.clip.unk_040->animation_init_proc(&actor->actor, 5, 0);
}

void func_80A8E8B4_jp(Hatumode_Npc0* self, Game_Play* game_play) {
    Hatumode_Npc0* actor = self;
    Actor* actorx = &actor->actor;

    HatumodeSave* event = (HatumodeSave*)mEv_get_save_area(3, 7);
    f32 dx;
    if ((actorx->fgName - 0xD058) & 1) {
        dx = 10.0f;
    } else {
        dx = -10.0f;
    }
    func_80A8DE30_jp(actor, 4, 3, 3, 0, actorx->world.pos.x + dx, actorx->world.pos.z);
    event->flags0 |= 0x1000;
}

void func_80A8E968_jp(Hatumode_Npc0* actor, Game_Play* game_play) {
    HatumodeSave* event = (HatumodeSave*)mEv_get_save_area(3, 7);
    func_80A8E480_jp(actor);
    event->flags0 &= ~0x3000;
}

void func_80A8E9AC_jp(Hatumode_Npc0* actor, Game_Play* game_play) {
    HatumodeSave* event = (HatumodeSave*)mEv_get_save_area(3, 7);
    func_80A8E480_jp(actor);
    event->flags0 |= 0x2000;
}

void func_80A8E9F0_jp(Hatumode_Npc0* actor, Game_Play* game_play) {
    HatumodeSave* event = (HatumodeSave*)mEv_get_save_area(3, 7);
    actor->pos[0] = event->yashiro_pos[0] + 20;
    actor->pos[1] = event->yashiro_pos[1] + 115;
    func_80A8E730_jp(actor, game_play);
}

s32 func_80A8EA44_jp(Hatumode_Npc0* actor, Game_Play* game) {
    Game_Play* game_play = game;
    typedef struct { u8 proc, init, request, talk, next; } ThinkData;
    extern ThinkData D_80A8EBBC_jp[];
    extern Hatumode_Npc0ActionFunc D_80A8ECA4_jp[];

    ThinkData* data = &D_80A8EBBC_jp[actor->think_idx];
    actor->think_proc_idx = data->proc;
    actor->talk_idx = data->talk;
    actor->next_think_idx = data->next;
    D_80A8ECA4_jp[data->init](actor, game_play);
    if (data->request == 0) {
        actor->head_lock = 1;
    } else {
        actor->head_lock = 0;
    }
    return data->request;
}
