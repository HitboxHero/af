#include "ac_hatumode_npc0.h"
#include "m_lib.h"
#include "m_actor_dlftbls.h"
#include "m_object.h"
#include "m_common_data.h"
#include "m_demo.h"
#include "m_npc.h"
#include "m_field_info.h"
#include "m_event.h"
#include "m_player_lib.h"
#include "overlays/gamestates/ovl_play/m_play.h"

void func_8052ab54(Actor* thisx, Game_Play* game_play);
void func_8052ac90(Actor* thisx, Game_Play* game_play);
void func_8052ad14(Actor* thisx, Game_Play* game_play);
void func_8052ac70(Actor* thisx, Game_Play* game_play);

typedef struct HatumodeSave {
    u16 state;
    u16 flags0;
    u16 flags1;
    s16 yashiro_pos[3];
    u8 cur_npc_idx;
} HatumodeSave;

typedef struct HatumodeClip {
    void (*talk_info_proc)(Actor*, s32);
    s32 (*setup_think_proc)(Hatumode_Npc0*, Game_Play*, u8);
    s32 (*set_start_proc)(Actor*);
    s32 (*player_move_proc)(Game_Play*, u8);
    void (*look_player_proc)(Actor*);
} HatumodeClip;

extern u8 D_80A897B8_jp[], D_80A897BC_jp[];
extern Hatumode_Npc0ActionFunc D_80A897C0_jp[];
extern ActorFunc D_80A89804_jp[];
extern void func_80A8954C_jp(Hatumode_Npc0*, Game_Play*, u8);
extern void func_80A896EC_jp(Actor*, Game_Play*, s32);
extern void func_80A88A10_jp(void);
extern s32 func_80A88A5C_jp(Hatumode_Npc0*);
extern s32 func_80A88C84_jp(Hatumode_Npc0*);
extern void func_80A88D7C_jp(Hatumode_Npc0*, Game_Play*);
extern void func_80A895C4_jp(Actor*, Game_Play*, s32);
extern void func_80A89510_jp(Actor*, Game_Play*);
extern void func_80A89480_jp(Actor*, Game_Play*);
extern void func_80A8960C_jp(Actor*, Game_Play*);
extern void func_80A8964C_jp(Actor*, Game_Play*);
extern s32 func_800B5678_jp(void);
extern void func_800B2C3C_jp(Game_Play*, s32, s32);

#if 0
ActorProfile Hatumode_Npc0_Profile = {
    /* */ ACTOR_HATUMODE_NPC0,
    /* */ ACTOR_PART_NPC,
    /* */ 0,
    /* */ 0xD058,
    /* */ GAMEPLAY_KEEP,
    /* */ sizeof(Hatumode_Npc0),
    /* */ func_8052ab54,
    /* */ func_8052ac90,
    /* */ func_8052ad14,
    /* */ (void*)none_proc1,
    /* */ func_8052ac70,
};
#endif

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/actors/ovl_Hatumode_Npc0/ac_hatumode_npc0/func_8052ab54.s")

void func_8052ac70(Actor* thisx, Game_Play* game_play) {
    mNpc_RenewalSetNpc(thisx);
}

void func_8052ac90(Actor* thisx, Game_Play* game_play) {
    HatumodeSave* event = (HatumodeSave*)mEv_get_save_area(3, 7);
    common_data.clip.unk_040->unk_C4(thisx, game_play);
    if (thisx->fgName == 0xD058) {
        event->flags0 = 1;
        event->state = 2;
    }
}

void func_8052ad14(Actor* thisx, Game_Play* game_play) {
    common_data.clip.unk_040->unk_CC(thisx, game_play);
}

void func_80A88970_jp(Actor* thisx, Game_Play* game_play) {
    HatumodeSave* event = (HatumodeSave*)mEv_get_save_area(3, 7);
    common_data.clip.unk_040->unk_D0(thisx, game_play);
    if (event != NULL && thisx->fgName != 0xD058 && event->state == 2 &&
        !(event->flags0 & (1 << (thisx->fgName - 0xD058)))) {
        event->flags0 |= 1 << (thisx->fgName - 0xD058);
        Actor_delete(thisx);
    }
}

void func_80A88A10_jp(void) {
    HatumodeSave* event = (HatumodeSave*)mEv_get_save_area(3, 7);
    if (event == NULL) {
        event = (HatumodeSave*)func_80080080_jp(3, 7);
        event->state = 0;
    } else {
        event->state = 1;
    }
    event->flags0 = 0;
    event->flags1 = 0;
}

s32 func_80A88A5C_jp(Hatumode_Npc0* actor) {
    if (common_data.clip.hatumodeClip == NULL) {
        return FALSE;
    }
    actor->root = common_data.clip.hatumodeClip->set_start_proc(&actor->actor);
    actor->actor.shape.rot.y = -0x8000;
    actor->actor.world.rot.y = actor->actor.shape.rot.y;
    actor->move_angle = actor->actor.world.rot.y;
    return TRUE;
}

void func_80A88AC0_jp(Actor* thisx) {
    if (common_data.clip.hatumodeClip != NULL) {
        common_data.clip.hatumodeClip->talk_info_proc(thisx, 0);
    }
}

void func_80A88AF8_jp(Actor* thisx, Game_Play* game_play) {
    Hatumode_Npc0* actor = (Hatumode_Npc0*)thisx;
    if (!actor->think_change_flag) {
        mDemo_Request(8, thisx, func_80A88AC0_jp);
    } else {
        actor->think_change_flag = 0;
    }
}

void func_80A88B44_jp(Actor* thisx) {
    if (common_data.clip.hatumodeClip != NULL) {
        common_data.clip.hatumodeClip->talk_info_proc(thisx, 1);
    }
}

void func_80A88B7C_jp(Actor* thisx, Game_Play* game_play) {
    Hatumode_Npc0* actor = (Hatumode_Npc0*)thisx;
    if (!actor->think_change_flag) {
        mDemo_Request(7, thisx, func_80A88B44_jp);
    } else {
        actor->think_change_flag = 0;
    }
}

s32 func_80A88BC8_jp(Actor* thisx, Game_Play* game_play) {
    Hatumode_Npc0* actor = (Hatumode_Npc0*)thisx;
    actor->talk_request_proc = (ActorFunc)none_proc1;
    mDemo_Set_ListenAble();
    mDemo_Start(thisx);
    return TRUE;
}

s32 func_80A88C08_jp(Actor* thisx, Game_Play* game_play) {
    Hatumode_Npc0* actor = (Hatumode_Npc0*)thisx;
    Game_Play* play = game_play;
    s32 ret = FALSE;
    actor->talk_proc(actor, play);
    if (!mDemo_Check(8, thisx) && !mDemo_Check(7, thisx)) {
        func_80A8954C_jp(actor, play, actor->next_think_idx);
        ret = TRUE;
    }
    return ret;
}

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/actors/ovl_Hatumode_Npc0/ac_hatumode_npc0/func_80A88C84_jp.s")

void func_80A88D7C_jp(Hatumode_Npc0* actor, Game_Play* game_play) {
    if (common_data.clip.hatumodeClip != NULL) {
        func_80A88A5C_jp(actor);
        if (actor->actor.fgName == 0xD058) {
            func_80A8954C_jp(actor, game_play, 0);
        } else {
            func_80A8954C_jp(actor, game_play, 1);
        }
    } else {
        actor->think_proc_idx = 1;
    }
}

void func_80A88DF0_jp(Hatumode_Npc0* actor, Game_Play* game_play) {
    HatumodeSave* event = (HatumodeSave*)mEv_get_save_area(3, 7);
    if (event->state == 1 || func_8008E8E0_jp(event->yashiro_pos)) {
        event->state = 1;
        event->cur_npc_idx = 0;
        actor->root = 5;
        func_80A8954C_jp(actor, game_play, 4);
    }
}

void func_80A88E64_jp(Hatumode_Npc0* actor, Game_Play* game_play) {
    HatumodeSave* event = (HatumodeSave*)mEv_get_save_area(3, 7);
    s32 idx = actor->actor.fgName - 0xD058;
    if (event != NULL && event->state == 1) {
        actor->actor.flags |= 0x10;
        actor->root = D_80A897B8_jp[idx];
        func_80A8954C_jp(actor, game_play, D_80A897BC_jp[idx]);
    }
}

void func_80A88EF0_jp(Hatumode_Npc0* actor, Game_Play* game_play) {
    if (actor->action_idx == 3) {
        func_80A8954C_jp(actor, game_play, ++actor->think_idx);
    }
}

void func_80A88F2C_jp(Hatumode_Npc0* actor, Game_Play* game_play) {
    HatumodeSave* event = (HatumodeSave*)mEv_get_save_area(3, 7);
    if (func_80A88C84_jp(actor)) {
        if (actor->think_idx == 28 && (event->flags0 & 0x4000)) {
            event->flags0 &= ~0x4000;
            func_80A8954C_jp(actor, game_play, 43);
        } else {
            func_80A8954C_jp(actor, game_play, ++actor->think_idx);
        }
    }
}

void func_80A88FC4_jp(Hatumode_Npc0* actor, Game_Play* game_play) {
    if (cKF_FrameControl_stop_proc(&actor->frame) == 1) {
        func_80A8954C_jp(actor, game_play, ++actor->think_idx);
    }
}

void func_80A89018_jp(Hatumode_Npc0* actor, Game_Play* game_play) {
    if (actor->timer > 0) {
        actor->timer--;
    } else {
        func_80A8954C_jp(actor, game_play, ++actor->think_idx);
    }
}

void func_80A89058_jp(Hatumode_Npc0* actor, Game_Play* game_play) {
    if (!actor->turn_flag) {
        func_80A8954C_jp(actor, game_play, actor->move_think_idx);
    }
    common_data.clip.unk_040->unk_10C(&actor->actor, actor->pos[0], actor->pos[1]);
}

void func_80A890C0_jp(Hatumode_Npc0* actor, Game_Play* game_play) {
    if (actor->action_idx == 2) {
        func_80A8954C_jp(actor, game_play, ++actor->think_idx);
        actor->actor.colStatus.mass = 255;
    } else if ((s16)actor->dst_pos_x != actor->pos[0] || (s16)actor->dst_pos_z != actor->pos[1]) {
        actor->move_think_idx = actor->think_idx - 1;
        func_80A8954C_jp(actor, game_play, 33);
    }
}

void func_80A8916C_jp(Hatumode_Npc0* actor, Game_Play* game_play) {
    HatumodeSave* event = (HatumodeSave*)mEv_get_save_area(3, 7);
    if (event->flags0 & 0x2000) {
        func_80A8954C_jp(actor, game_play, ++actor->think_idx);
    }
}

void func_80A891CC_jp(Hatumode_Npc0* actor, Game_Play* game_play) {
    HatumodeSave* event = (HatumodeSave*)mEv_get_save_area(3, 7);
    if (event->flags0 & 0x1000) {
        func_80A8954C_jp(actor, game_play, ++actor->think_idx);
    }
}

void func_80A8922C_jp(Hatumode_Npc0* actor, Game_Play* game_play) {
    HatumodeSave* event = (HatumodeSave*)mEv_get_save_area(3, 7);
    event->cur_npc_idx = actor->actor.fgName - 0xD058;
    func_80A8954C_jp(actor, game_play, 2);
}

void func_80A8927C_jp(Hatumode_Npc0* actor, Game_Play* game_play) {
    if (common_data.clip.hatumodeClip->player_move_proc(game_play, actor->player)) {
        func_80A8954C_jp(actor, game_play, ++actor->think_idx);
        actor->player++;
    }
}

void func_80A892F4_jp(Hatumode_Npc0* actor, Game_Play* game_play) {
    common_data.clip.hatumodeClip->look_player_proc(&actor->actor);
    if ((mPlib_get_player_actor_main_index(game_play) == 0x4A) == FALSE) {
        func_80A8954C_jp(actor, game_play, ++actor->think_idx);
    }
}

void func_80A89364_jp(Hatumode_Npc0* actor, Game_Play* game_play) {
    HatumodeSave* event = (HatumodeSave*)mEv_get_save_area(3, 7);
    if ((mPlib_get_player_actor_main_index(game_play) == 0x49) != FALSE) {
        if (func_800B5678_jp()) {
            func_800B2C3C_jp(game_play, 1, 0);
        } else {
            func_80A8954C_jp(actor, game_play, ++actor->think_idx);
            event->flags0 |= 0x8000;
        }
    }
}

void func_80A893FC_jp(Hatumode_Npc0* actor, Game_Play* game_play) {
    HatumodeSave* event = (HatumodeSave*)mEv_get_save_area(3, 7);
    if (!(event->flags0 & 0x8000)) {
        event->flags0 |= 0x4000;
        event->flags1 &= ~(1 << ((actor->actor.fgName - 0xD058) & 1));
        func_80A8954C_jp(actor, game_play, 10);
    }
}

void func_80A89480_jp(Actor* thisx, Game_Play* game_play) {
    Hatumode_Npc0* actor = (Hatumode_Npc0*)thisx;
    if (mDemo_Check(7, thisx) != TRUE) {
        if (actor->step == 255) {
            actor->demo_flg = 0x17;
        }
        if (actor->step == 255 || actor->action_idx == 0) {
            D_80A897C0_jp[actor->think_proc_idx](actor, game_play);
        }
    }
}

void func_80A89510_jp(Actor* thisx, Game_Play* game_play) {
    Hatumode_Npc0* actor = (Hatumode_Npc0*)thisx;
    func_80A88D7C_jp(actor, game_play);
    thisx->colStatus.mass = 255;
    actor->hide_request = 0;
    actor->interrupt_flags = 0;
    actor->demo_flg = 0x17;
}

void func_80A8954C_jp(Hatumode_Npc0* actor, Game_Play* game_play, u8 think_idx) {
    actor->think_idx = think_idx;
    if (common_data.clip.hatumodeClip != NULL) {
        actor->talk_request_proc = D_80A89804_jp[common_data.clip.hatumodeClip->setup_think_proc(actor, game_play, think_idx)];
    } else {
        actor->talk_request_proc = (ActorFunc)none_proc1;
        actor->think_proc_idx = 1;
    }
    actor->think_change_flag = 1;
}

void func_80A895C4_jp(Actor* thisx, Game_Play* game_play, s32 type) {
    switch (type) {
        case 0:
            func_80A89510_jp(thisx, game_play);
            break;
        case 1:
            func_80A89480_jp(thisx, game_play);
            break;
    }
}

void func_80A8960C_jp(Actor* thisx, Game_Play* game_play) {
    Hatumode_Npc0* actor = (Hatumode_Npc0*)thisx;
    actor->npc_think_proc = func_80A895C4_jp;
    common_data.clip.unk_040->unk_110(thisx, game_play, 8, 0);
}

void func_80A8964C_jp(Actor* thisx, Game_Play* game_play) {
    Hatumode_Npc0* actor = (Hatumode_Npc0*)thisx;
    if (!common_data.clip.unk_040->unk_110(thisx, game_play, -1, 1)) {
        common_data.clip.unk_040->unk_110(thisx, game_play, -1, 2);
    } else if (actor->turn_flag == 1 && actor->think_proc_idx == 8) {
        actor->move_think_idx = actor->think_idx - 1;
        func_80A8954C_jp(actor, game_play, 33);
    }
}

void func_80A896EC_jp(Actor* thisx, Game_Play* game_play, s32 type) {
    switch (type) {
        case 0:
            func_80A8960C_jp(thisx, game_play);
            break;
        case 1:
            func_80A8964C_jp(thisx, game_play);
            break;
    }
}

void func_80A89734_jp(Actor* thisx, Game_Play* game_play) {
    common_data.clip.unk_040->unk_E4(thisx, game_play);
}
