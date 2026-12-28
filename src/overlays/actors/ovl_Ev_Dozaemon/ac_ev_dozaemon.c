#include "ac_ev_dozaemon.h"
#include "m_lib.h"
#include "m_actor_dlftbls.h"
#include "m_object.h"
#include "overlays/gamestates/ovl_play/m_play.h"

void aEDZ_actor_ct(Actor* thisx, Game_Play* game_play);
void aEDZ_actor_dt(Actor* thisx, Game_Play* game_play);
void aEDZ_actor_init(Actor* thisx, Game_Play* game_play);
void aEDZ_actor_save(Actor* thisx, Game_Play* game_play);

#include "m_demo.h"
#include "m_event.h"
#include "m_msg_main.h"
#include "m_player_lib.h"
#include "6E3240.h"
#include "libc64/qrand.h"

extern void func_800814B8_jp(s32, Actor*);
extern s32 func_800B2C3C_jp(Game_Play*, s32, void*);
extern Ev_DozaemonActionFunc D_80A98DC0_jp[], D_80A98DEC_jp[], D_80A98DF4_jp[];
extern ActorFunc D_80A98E08_jp[];
extern u8 D_80A98DD0_jp[][5];
extern void func_80A98274_jp(Ev_Dozaemon*);
extern void func_80A986D8_jp(Actor*);
void aEDZ_actor_dt(Actor* thisx, Game_Play* game_play);
s32 func_80A981AC_jp(Ev_Dozaemon* actor, u8 prio, u8 idx, u8 type, u16 obj, s16 move_x, s16 move_z);
void func_80A98248_jp(Actor* thisx, Game_Play* game_play);
void func_80A98320_jp(Ev_Dozaemon* actor);
void func_80A983B4_jp(void);
void func_80A98444_jp(Ev_Dozaemon* actor, Game_Play* game_play);
void func_80A984C0_jp(Ev_Dozaemon* actor, Game_Play* game_play);
s32 func_80A985D4_jp(Ev_Dozaemon* actor, s32 action);
void func_80A985F4_jp(Actor* thisx);
void func_80A9868C_jp(Actor* thisx, Game_Play* game_play);
void func_80A98794_jp(Actor* thisx, Game_Play* game_play);
void func_80A987E0_jp(Actor* thisx);
void func_80A98878_jp(Actor* thisx, Game_Play* game_play);
s32 func_80A988AC_jp(Ev_Dozaemon* actor, Game_Play* game_play);
s32 func_80A988EC_jp(Ev_Dozaemon* actor, Game_Play* game_play);
void func_80A9897C_jp(Ev_Dozaemon* actor, Game_Play* game_play);
void func_80A989D0_jp(Ev_Dozaemon* actor, Game_Play* game_play);
void func_80A98A20_jp(Ev_Dozaemon* actor, Game_Play* game_play);
void func_80A98A58_jp(Ev_Dozaemon* actor, Game_Play* game_play);
void func_80A98B2C_jp(Ev_Dozaemon* actor, Game_Play* game_play);
void func_80A98B74_jp(Ev_Dozaemon* actor, Game_Play* game_play, u8 idx);
void func_80A989F4_jp(Ev_Dozaemon*, Game_Play*);
void func_80A98C14_jp(Actor* thisx, Game_Play* game_play, s32 idx);
void func_80A98D08_jp(Actor* thisx, Game_Play* game_play, s32 idx);
void func_80A98C5C_jp(Ev_Dozaemon* actor, Game_Play* game_play);
void func_80A98C9C_jp(Ev_Dozaemon* actor, Game_Play* game_play);
void func_80A98D50_jp(Actor* thisx, Game_Play* game_play);

extern struct_809AEFA4 D_80A98DA4_jp;
extern u32 func_800725C4_jp(xyz_t);
extern void func_800B2244_jp(Actor*);

#if 0
ActorProfile Ev_Dozaemon_Profile = {
    /* */ ACTOR_EV_DOZAEMON,
    /* */ ACTOR_PART_NPC,
    /* */ 0,
    /* */ 0xD064,
    /* */ GAMEPLAY_KEEP,
    /* */ sizeof(Ev_Dozaemon),
    /* */ aEDZ_actor_ct,
    /* */ aEDZ_actor_dt,
    /* */ aEDZ_actor_init,
    /* */ (void*)none_proc1,
    /* */ aEDZ_actor_save,
};
#endif

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/actors/ovl_Ev_Dozaemon/ac_ev_dozaemon/aEDZ_actor_ct.s")

void aEDZ_actor_save(Actor* thisx, Game_Play* game_play UNUSED) {
    mNpc_RenewalSetNpc(thisx);
}

void aEDZ_actor_dt(Actor* thisx, Game_Play* game_play) {
    if (mEv_check_status(0x1E, 4)) func_800814B8_jp(0x1E, thisx);
    common_data.clip.unk_040->unk_C4(thisx, game_play);
}

void aEDZ_actor_init(Actor* thisx, Game_Play* game_play) {
    common_data.clip.unk_040->unk_CC(thisx, game_play);
}

s32 func_80A981AC_jp(Ev_Dozaemon* actor, u8 prio, u8 idx, u8 type, u16 obj, s16 move_x, s16 move_z) {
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

void func_80A98248_jp(Actor* thisx, Game_Play* game_play) {
    common_data.clip.unk_040->unk_D0(thisx, game_play);
}

void func_80A98274_jp(Ev_Dozaemon* actor) {
    u16* flags = (u16*)mEv_get_save_area(0x1E, 13);
    if (!mPr_GetPossessionItemSumWithCond(common_data.privateInfo, 0, 0)) {
        func_8009DBA4_jp(mMsg_Get_base_window_p(), 0x2408);
        func_80A985D4_jp(actor, 0);
    } else {
        func_8009DBA4_jp(mMsg_Get_base_window_p(), 0x2404);
        func_80A985D4_jp(actor, 3);
        actor->give_item = 1;
        *flags |= 4;
    }
}

void func_80A98320_jp(Ev_Dozaemon* actor) {
    u16* flags = (u16*)mEv_get_save_area(0x1E, 13);
    if (!mPr_GetPossessionItemSumWithCond(common_data.privateInfo, 0, 0)) {
        mDemo_Set_msg_num(0x2409);
        func_80A985D4_jp(actor, 0);
    } else {
        mDemo_Set_msg_num(0x2405);
        func_80A985D4_jp(actor, 3);
        actor->give_item = 1;
        *flags &= ~4;
    }
}

void func_80A983B4_jp(void) {
    u16 item;
    mSP_SelectRandomItem_New(NULL, &item, 1, NULL, 0, 0, 2);
    mDemo_Set_OrderValue(4, 1, 2);
    mDemo_Set_OrderValue(5, 0, item);
    mDemo_Set_OrderValue(5, 1, 7);
    mDemo_Set_OrderValue(5, 2, 0);
    mPr_SetFreePossessionItem(common_data.privateInfo, item, 0);
}

void func_80A98444_jp(Ev_Dozaemon* actor, Game_Play* play) {
    if (!mDemo_Check(7, &actor->actor) && !mDemo_Check(8, &actor->actor)) {
        s32 waiting = mPlib_get_player_actor_main_index(play) == 0x49;
        if (waiting == FALSE) {
            func_800B2C3C_jp(play, FALSE, NULL);
        } else {
            func_80A985D4_jp(actor, 0);
        }
    }
}

void func_80A984C0_jp(Ev_Dozaemon* actor, Game_Play* game_play) {
    if (func_8009E908_jp(mMsg_Get_base_window_p())) func_80A98274_jp(actor);
}

void func_80A98500_jp(Ev_Dozaemon* actor, Game_Play* game_play) {
    u16* flags = (u16*)mEv_get_save_area(0x1E, 13);
    if (actor->give_item) {
        if (!func_8009E908_jp(mMsg_Get_base_window_p())) actor->give_item = 0;
    } else if (func_8009E908_jp(mMsg_Get_base_window_p())) {
        func_80A983B4_jp();
        *flags |= 2;
        if (*flags & 4) func_8009DBA4_jp(mMsg_Get_base_window_p(), 0x2406);
        else func_8009DBA4_jp(mMsg_Get_base_window_p(), 0x2407);
        func_80A985D4_jp(actor, 0);
    }
}

s32 func_80A985D4_jp(Ev_Dozaemon* actor, s32 action) {
    actor->talk_proc = D_80A98DC0_jp[action];
    return 1;
}

void func_80A985F4_jp(Actor* thisx) {
    Ev_Dozaemon* actor = (Ev_Dozaemon*)thisx;
    u16* flags = (u16*)mEv_get_save_area(0x1E, 13);
    mDemo_Set_msg_num(0x23FE + (s32)(fqrand() * 6.0f));
    mDemo_Set_talk_turn(1);
    mDemo_Set_camera(3);
    actor->talk_proc = func_80A984C0_jp;
    *flags |= 1;
    if (actor->melody != 0) actor->melody_backup = actor->melody;
    actor->melody = 0;
}

void func_80A9868C_jp(Actor* thisx, Game_Play* game_play) {
    if (((Ev_Dozaemon*)thisx)->change_think == 0) mDemo_Request(8, thisx, func_80A985F4_jp);
    else ((Ev_Dozaemon*)thisx)->change_think = 0;
}

void func_80A986D8_jp(Actor* thisx) {
    Ev_Dozaemon* actor = (Ev_Dozaemon*)thisx;
    mDemo_Set_talk_turn(1);
    mDemo_Set_camera(3);
    if (fqrand() < 0.35f) {
        mDemo_Set_msg_num(0x23F8);
        actor->talk_proc = func_80A98444_jp;
        actor->next_think = 2;
        mDemo_Set_talk_return_demo_wait(1);
        func_800B2244_jp(thisx);
    } else {
        mDemo_Set_msg_num(0x23F9 + (s32)(fqrand() * 5.0f));
        actor->talk_proc = (Ev_DozaemonActionFunc)none_proc1;
    }
}

void func_80A98794_jp(Actor* thisx, Game_Play* game_play) {
    if (((Ev_Dozaemon*)thisx)->change_think == 0) mDemo_Request(7, thisx, func_80A986D8_jp);
    else ((Ev_Dozaemon*)thisx)->change_think = 0;
}

void func_80A987E0_jp(Actor* thisx) {
    Ev_Dozaemon* actor = (Ev_Dozaemon*)thisx;
    u16* flags = (u16*)mEv_get_save_area(0x1E, 13);

    mDemo_Set_camera(3);
    mDemo_Set_talk_turn(TRUE);

    if ((*flags & 2) == 0) {
        func_80A98320_jp(actor);
    } else {
        mDemo_Set_msg_num(0x240A + (s32)(fqrand() * 6.0f));
        actor->talk_proc = (Ev_DozaemonActionFunc)none_proc1;
    }
}


void func_80A98878_jp(Actor* thisx, Game_Play* game_play) {
    mDemo_Request(7, thisx, func_80A987E0_jp);
}

s32 func_80A988AC_jp(Ev_Dozaemon* actor, Game_Play* game_play) {
    actor->talk_request = (ActorFunc)none_proc1;
    mDemo_Set_ListenAble();
    mDemo_Start(&actor->actor);
    return 1;
}

/* GameCube aEDZ_talk_end_chk. */
s32 func_80A988EC_jp(Ev_Dozaemon* actor, Game_Play* game_play) {
    Actor* thisx = &actor->actor;
    Game_Play* play = game_play;
    s32 ret = FALSE;

    actor->talk_proc(actor, play);
    if (!mDemo_Check(8, thisx) && !mDemo_Check(7, thisx)) {
        func_80A98B74_jp(actor, play, actor->next_think);
        if (actor->melody_backup != 0) {
            actor->melody = actor->melody_backup;
            actor->melody_backup = 0;
        }
        ret = TRUE;
    }
    return ret;
}



void func_80A9897C_jp(Ev_Dozaemon* actor, Game_Play* play) {
    if (cKF_FrameControl_stop_proc(&actor->frame) == 1) {
        func_80A98B74_jp(actor, play, ++actor->think_idx);
    }
}

void func_80A989D0_jp(Ev_Dozaemon* actor, Game_Play* game_play) {
    actor->action_proc(actor, game_play);
}

void func_80A989F4_jp(Ev_Dozaemon* actor, Game_Play* play) {
    actor->actor.colStatus.mass = 0xFF;
    actor->hide_request = FALSE;
    func_80A98B74_jp(actor, play, 1);
}

void func_80A98A20_jp(Ev_Dozaemon* actor, Game_Play* game_play) {
    func_80A981AC_jp(actor, 4, 0, 0, 0, 0, 0);
}

void func_80A98A58_jp(Ev_Dozaemon* actor, Game_Play* game_play) {
    actor->act_index = 0;
    common_data.clip.unk_040->animation_init_proc(&actor->actor, 0x74, 0);
    func_80A98A20_jp(actor, game_play);
    actor->head_lock = 1;
    actor->request_type = 2;
    actor->animation_request = 0x75;
}

void func_80A98AC0_jp(Ev_Dozaemon* actor, Game_Play* play) {
    actor->act_index = 0;
    common_data.clip.unk_040->animation_init_proc(&actor->actor, 0x73, 0);
    actor->frame.mode = 0;
    func_80A98A20_jp(actor, play);
    actor->head_lock = 0;
    actor->request_type = 0;
    actor->animation_request = 0x15;
    actor->actor.colStatus.mass = 0x32;
}

void func_80A98B2C_jp(Ev_Dozaemon* actor, Game_Play* play) {
    ((void (*)(Actor*, Game_Play*, s32))(*(void**)&common_data.clip.unk_040->unk_108))(&actor->actor, play, 4);
    actor->talk_request = func_80A98878_jp;
}

void func_80A98B74_jp(Ev_Dozaemon* actor, Game_Play* game_play, u8 idx) {
    u8* info = D_80A98DD0_jp[idx];
    actor->think_idx = idx;
    actor->action_proc = D_80A98DEC_jp[info[0]];
    actor->talk_request = D_80A98E08_jp[info[2]];
    actor->think_flag = info[3];
    actor->next_think = info[4];
    D_80A98DF4_jp[info[1]](actor, game_play);
    actor->change_think = 1;
}

void func_80A98C14_jp(Actor* thisx, Game_Play* game_play, s32 idx) {
    switch (idx) {
    case 0: func_80A989F4_jp((Ev_Dozaemon*)thisx, game_play); break;
    case 1: func_80A989D0_jp((Ev_Dozaemon*)thisx, game_play); break;
    }
}

void func_80A98C5C_jp(Ev_Dozaemon* actor, Game_Play* game_play) {
    actor->think_proc = func_80A98C14_jp;
    common_data.clip.unk_040->unk_110(&actor->actor, game_play, 8, 0);
}

void func_80A98C9C_jp(Ev_Dozaemon* actor, Game_Play* game_play) {
    if (!common_data.clip.unk_040->unk_110(&actor->actor, game_play, -1, 1)) common_data.clip.unk_040->unk_110(&actor->actor, game_play, -1, 2);
}

void func_80A98D08_jp(Actor* thisx, Game_Play* game_play, s32 idx) {
    switch (idx) {
    case 0: func_80A98C5C_jp((Ev_Dozaemon*)thisx, game_play); break;
    case 1: func_80A98C9C_jp((Ev_Dozaemon*)thisx, game_play); break;
    }
}

void func_80A98D50_jp(Actor* thisx, Game_Play* game_play) {
    common_data.clip.unk_040->unk_E4(thisx, game_play);
}
