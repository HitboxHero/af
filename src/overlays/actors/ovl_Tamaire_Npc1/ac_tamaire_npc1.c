#include "unknown_structs.h"
#include "m_collision_bg.h"
#include "ac_tamaire_npc1.h"
#include "overlays/actors/ovl_T_Tama/ac_t_tam.h"
#include "overlays/actors/ovl_Tools/ac_tools.h"
#include "m_lib.h"
#include "m_actor_dlftbls.h"
#include "m_object.h"
#include "m_common_data.h"
#include "m_demo.h"
#include "m_npc.h"
#include "m_field_info.h"
#include "sys_math_atan.h"
#include "overlays/gamestates/ovl_play/m_play.h"

void aTMN1_actor_ct(Actor* thisx, Game_Play* game_play);
void aTMN1_actor_dt(Actor* thisx, Game_Play* game_play);
void aTMN1_actor_init(Actor* thisx, Game_Play* game_play);
void aTMN1_actor_save(Actor* thisx, Game_Play* game_play);

// The original NPC animation initializer at clip +0x104 accepts three arguments.
extern void func_80A88284_jp(Tamaire_Npc1*, Game_Play*, u8);
extern void func_80A88420_jp(Actor*, Game_Play*, s32);
extern u8 D_80A884F8_jp[2];
extern u8 D_80A884FA_jp[2];
extern void func_80A874A8_jp(Actor*, Game_Play*);
extern void func_80A8789C_jp(Tamaire_Npc1*);
extern u16 B_80A885C0_jp;
extern u8 D_80A88510_jp[];

extern void func_80A8832C_jp(Actor*, Game_Play*, s32);
extern s32 func_80A8740C_jp(Tamaire_Npc1*, u8, u8, u8, u16, s16, s16);
extern s16 func_80A87858_jp(Tamaire_Npc1*);
extern s32 func_80A87784_jp(Tamaire_Npc1*);
extern void func_80A877C0_jp(Tamaire_Npc1*);
extern void func_80A8780C_jp(Tamaire_Npc1*);
extern void func_80A87F4C_jp(Tamaire_Npc1*, Game_Play*);
extern void func_80A87F10_jp(Actor*, Game_Play*);
extern void func_80A87E68_jp(Actor*, Game_Play*);
extern void func_80A88374_jp(Actor*, Game_Play*);
extern void func_80A883B4_jp(Actor*, Game_Play*);
extern void func_80A875E0_jp(Actor*);

#if 0
ActorProfile Tamaire_Npc1_Profile = {
    /* */ ACTOR_TAMAIRE_NPC1,
    /* */ ACTOR_PART_NPC,
    /* */ 0,
    /* */ 0xD054,
    /* */ GAMEPLAY_KEEP,
    /* */ sizeof(Tamaire_Npc1),
    /* */ aTMN1_actor_ct,
    /* */ aTMN1_actor_dt,
    /* */ aTMN1_actor_init,
    /* */ (void*)none_proc1,
    /* */ aTMN1_actor_save,
};
#endif

extern struct_809AEFA4 D_80A884C4_jp;
extern s32 D_80A884E0_jp[];

void aTMN1_actor_ct(Actor* thisx, Game_Play* game_play) {
    Tamaire_Npc1* actor = (Tamaire_Npc1*)thisx;

    if (common_data.clip.unk_040->unk_BC(thisx, game_play) == TRUE) {
        actor->schedule_proc = func_80A88420_jp;
        common_data.clip.unk_040->unk_C0(
            thisx, game_play, &D_80A884C4_jp);

        actor->palActorIgnoreTimer = -1;
        actor->change_flag = FALSE;
        actor->left = actor->right = 0;
        {
            s32 looks = mNpc_GetNpcLooks(thisx);
            actor->base_msg = D_80A884E0_jp[looks];
        }
        actor->check_kind = 0;

        thisx->world.pos.y =
            mCoBG_GetBgY_OnlyCenter_FromWpos2(thisx->world.pos, 0.0f);
        thisx->velocity.y = 0.0f;
        thisx->gravity = 0.0f;
        thisx->terminalVelocity = 0.0f;

        B_80A885C0_jp = 0;
        actor->collider_radius = 35;
        thisx->unk_144 = 73.0f;
    }
}

void aTMN1_actor_save(Actor* thisx, Game_Play* game_play UNUSED) {
    mNpc_RenewalSetNpc(thisx);
}

void aTMN1_actor_dt(Actor* thisx, Game_Play* game_play) {
    Tamaire_Npc1* actor = (Tamaire_Npc1*)thisx;
    if (actor->left_tool != NULL) {
        Actor_delete(actor->left_tool);
    }
    common_data.clip.unk_040->unk_C4(thisx, game_play);
}

void aTMN1_actor_init(Actor* thisx, Game_Play* game_play) {
    common_data.clip.unk_040->unk_CC(thisx, game_play);
}

s32 func_80A8740C_jp(Tamaire_Npc1* actor, u8 prio, u8 idx, u8 type, u16 obj, s16 move_x, s16 move_z) {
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

/* GameCube aTMN1_tama_process; native tool state offset. */
#define aTMN1_tama_process func_80A874A8_jp
void aTMN1_tama_process(Actor* thisx, Game_Play* game_play) {
    Tamaire_Npc1* actor = (Tamaire_Npc1*)thisx;

    if (actor->right_tool == NULL) {
        actor->right_tool =
            (Actor*)common_data.clip.toolClip->aTOL_birth_proc(
                D_80A884F8_jp[
                    ((thisx->fgName - 0xD054) & 2) == 0],
                0, (ToolActor*)thisx, game_play, -1, NULL);
    } else {
        T_Tama* tama = (T_Tama*)actor->right_tool;

        tama->work2 = actor->right;
    }

    if (actor->left_tool == NULL) {
        actor->left_tool =
            (Actor*)common_data.clip.toolClip->aTOL_birth_proc(
                D_80A884FA_jp[
                    ((thisx->fgName - 0xD054) & 2) == 0],
                0, (ToolActor*)thisx, game_play, -1, NULL);
    } else {
        T_Tama* tama = (T_Tama*)actor->left_tool;

        tama->work2 = actor->left;
    }
}

void func_80A87598_jp(Actor* thisx, Game_Play* game_play) {
    func_80A874A8_jp(thisx, game_play);
    common_data.clip.unk_040->unk_D0(thisx, game_play);
}

void func_80A875E0_jp(Actor* thisx) {
    typedef struct { u8 msg, turn, camera; } TalkData;
    extern TalkData D_80A884FC_jp[];
    Tamaire_Npc1* actor = (Tamaire_Npc1*)thisx;
    TalkData* data = &D_80A884FC_jp[actor->talk_idx];
    mDemo_Set_msg_num((s32)(fqrand() * 3.0f) + actor->base_msg + data->msg);
    mDemo_Set_talk_turn(data->turn);
    mDemo_Set_camera(data->camera);
    actor->talk_proc = (Tamaire_Npc1ActionFunc)none_proc1;
}

void func_80A8767C_jp(Actor* thisx, Game_Play* game_play) {
    Tamaire_Npc1* actor = (Tamaire_Npc1*)thisx;
    if (!actor->change_flag) {
        mDemo_Request(7, thisx, func_80A875E0_jp);
    } else {
        actor->change_flag = 0;
    }
}

s32 func_80A876C8_jp(Actor* thisx, Game_Play* game_play) {
    Tamaire_Npc1* actor = (Tamaire_Npc1*)thisx;
    actor->talk_request_proc = (ActorFunc)none_proc1;
    mDemo_Set_ListenAble();
    mDemo_Start(thisx);
    return 1;
}

s32 func_80A87708_jp(Actor* thisx, Game_Play* game_play) {
    Tamaire_Npc1* actor = (Tamaire_Npc1*)thisx;
    Game_Play* play = game_play;
    s32 ret = 0;
    actor->talk_proc(actor, play);
    if (!mDemo_Check(8, thisx) && !mDemo_Check(7, thisx)) {
        func_80A88284_jp(actor, play, actor->next_think_idx);
        ret = 1;
    }
    return ret;
}

s32 func_80A87784_jp(Tamaire_Npc1* actor) {
    if (((actor->actor.fgName - 0xD054) & 2) == 0) {
        return B_80A885C0_jp & 1;
    } else {
        return B_80A885C0_jp & 2;
    }
}

void func_80A877C0_jp(Tamaire_Npc1* actor) {
    if (((actor->actor.fgName - 0xD054) & 2) == 0) {
        B_80A885C0_jp |= 1;
    } else {
        B_80A885C0_jp |= 2;
    }
}

void func_80A8780C_jp(Tamaire_Npc1* actor) {
    if (((actor->actor.fgName - 0xD054) & 2) == 0) {
        B_80A885C0_jp &= ~ 1;
    } else {
        B_80A885C0_jp &= ~ 2;
    }
}

s16 func_80A87858_jp(Tamaire_Npc1* actor) {
    f32 dx = actor->yasiro_pos[0] - actor->actor.world.pos.x;
    f32 dz = actor->yasiro_pos[1] - actor->actor.world.pos.z;
    return atans_table(dz, dx);
}

void func_80A8789C_jp(Tamaire_Npc1* actor) {
    s16 angle;
    f32 r = fqrand() * 1500.0f + 2000.0f;
    if (fqrand() < 0.5f) {
        r = -r;
    }
    angle = r - func_80A87858_jp(actor);
    r = fqrand() * 20.0f + 70.0f;
    actor->move_pos[0] = actor->yasiro_pos[0] + sin_s(angle) * r;
    actor->move_pos[1] = actor->yasiro_pos[1] + cos_s(angle) * r;
}

void func_80A879A8_jp(Tamaire_Npc1* actor, Game_Play* game_play) {
    if (actor->timer > 0) {
        actor->timer--;
    } else {
        func_80A88284_jp(actor, game_play, ++actor->think_idx);
    }
}

void func_80A879E8_jp(Tamaire_Npc1* actor, Game_Play* game_play) {
    s16 yasiro_pos[3];
    if (func_8008E8E0_jp(yasiro_pos)) {
        actor->yasiro_pos[0] = yasiro_pos[0];
        actor->yasiro_pos[1] = yasiro_pos[1] + 40;
        if ((((actor->actor.fgName - 0xD054) & 2) == 0) == FALSE) {
            actor->yasiro_pos[0] += 200;
        } else {
            actor->yasiro_pos[0] -= 160;
        }
        func_80A88284_jp(actor, game_play, 2);
    }
}

void func_80A87A78_jp(Tamaire_Npc1* actor, Game_Play* game_play) {
    if ((actor->action_idx == 2 && actor->step == 255) || (s16)actor->dst_pos_x != actor->move_pos[0] || (s16)actor->dst_pos_z != actor->move_pos[1]) {
        func_80A88284_jp(actor, game_play, 5);
    } else if (actor->collision_flag) {
        if (actor->timer > 0) {
            actor->timer--;
        } else {
            func_80A88284_jp(actor, game_play, 5);
        }
    } else {
        actor->timer = 10;
    }
}

void func_80A87B40_jp(Tamaire_Npc1* actor, Game_Play* game_play) {
    if (actor->action_idx == 3) {
        func_80A88284_jp(actor, game_play, ++actor->think_idx);
    }
}

void func_80A87B7C_jp(Tamaire_Npc1* actor, Game_Play* game_play) {
    if (cKF_FrameControl_passCheck_now(&actor->frame, D_80A88510_jp[actor->left])) {
        if (++actor->left == 3) {
            func_80A88284_jp(actor, game_play, 8);
        }
    }
}

void func_80A87C08_jp(Tamaire_Npc1* actor, Game_Play* game_play) {
    if (actor->action_idx == 3) {
        func_80A88284_jp(actor, game_play, 9);
    }
}

void func_80A87C38_jp(Tamaire_Npc1* actor, Game_Play* game_play) {
    if (cKF_FrameControl_stop_proc(&actor->frame) == 1) {
        func_80A88284_jp(actor, game_play, ++actor->think_idx);
    }
}

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/actors/ovl_Tamaire_Npc1/ac_tamaire_npc1/func_80A87C8C_jp.s")

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/actors/ovl_Tamaire_Npc1/ac_tamaire_npc1/func_80A87DCC_jp.s")

void func_80A87E68_jp(Actor* thisx, Game_Play* game_play) {
    Tamaire_Npc1* actor = (Tamaire_Npc1*)thisx;
    if (mDemo_Check(7, thisx) == 1) {
        return;
    }
    if (actor->step == 255) {
        actor->demo_flg = 0x17;
    }
    if (actor->think_idx == 4) {
        actor->think_proc(actor, game_play);
    } else if (actor->step == 255 || actor->action_idx == 0) {
        actor->think_proc(actor, game_play);
    }
}

void func_80A87F10_jp(Actor* thisx, Game_Play* game_play) {
    Tamaire_Npc1* actor = (Tamaire_Npc1*)thisx;
    thisx->colStatus.mass = 254;
    actor->hide_request = 0;
    func_80A88284_jp(actor, game_play, 0);
    actor->interrupt_flags = 0;
    actor->demo_flg = 0x17;
}

void func_80A87F4C_jp(Tamaire_Npc1* actor, Game_Play* game_play) {
    func_80A8740C_jp(actor, 4, 0, 0, 0, 0, 0);
}

void func_80A87F84_jp(Tamaire_Npc1* actor, Game_Play* game_play) {
    if (!func_80A87784_jp(actor) && fqrand() < 0.8f) {
        func_80A87F4C_jp(actor, game_play);
        actor->timer = 5;
        func_80A877C0_jp(actor);
    } else {
        func_80A88284_jp(actor, game_play, 1);
    }
}

void func_80A88010_jp(Tamaire_Npc1* actor, Game_Play* game_play) {
    func_80A8740C_jp(actor, 4, 2, 3, 0, actor->move_pos[0], actor->move_pos[1]);
    actor->head_lock = 0;
}

void func_80A88058_jp(Tamaire_Npc1* actor, Game_Play* game_play) {
    func_80A87F4C_jp(actor, game_play);
    actor->timer = 5;
}

void func_80A88084_jp(Tamaire_Npc1* actor, Game_Play* game_play) {
    common_data.clip.unk_040->animation_init_proc(&actor->actor, 0x32, 0);
    actor->frame.mode = ANIMATION_REPEAT;
    actor->timer = 62;
}

void func_80A880D4_jp(Tamaire_Npc1* actor, Game_Play* game_play) {
    func_80A8789C_jp(actor);
    func_80A8740C_jp(actor, 4, 3, 3, 0, actor->move_pos[0], actor->move_pos[1]);
    actor->timer = 10;
}

void func_80A88128_jp(Tamaire_Npc1* actor, Game_Play* game_play) {
    common_data.clip.unk_040->animation_init_proc(&actor->actor, 0x71, 0);
}

void func_80A88160_jp(Tamaire_Npc1* actor, Game_Play* game_play) {
    if (actor->left == 0) {
        func_80A88284_jp(actor, game_play, 6);
    } else {
        func_80A8740C_jp(actor, 4, 3, 3, 0, actor->yasiro_pos[0], actor->yasiro_pos[1]);
    }
}

void func_80A881B8_jp(Tamaire_Npc1* actor, Game_Play* game_play) {
    actor->move_angle = func_80A87858_jp(actor);
    actor->turn_step = 0x1000;
}

void func_80A881E8_jp(Tamaire_Npc1* actor, Game_Play* game_play) {
    common_data.clip.unk_040->animation_init_proc(&actor->actor, 0x72, 0);
    actor->left--;
    actor->right = 1;
}

void func_80A88238_jp(Tamaire_Npc1* actor, Game_Play* game_play) {
    common_data.clip.unk_040->animation_init_proc(&actor->actor, 5, 0);
    actor->timer = 60;
    func_80A8780C_jp(actor);
}

void func_80A88284_jp(Tamaire_Npc1* actor, Game_Play* game_play, u8 think_idx) {
    typedef struct { u8 proc, init, request, talk, next; } ThinkData;
    extern ThinkData D_80A88514_jp[];
    extern Tamaire_Npc1ActionFunc D_80A8854C_jp[], D_80A88574_jp[];
    extern ActorFunc D_80A885A4_jp[];
    ThinkData* dt = &D_80A88514_jp[think_idx];
    actor->think_idx = think_idx;
    actor->think_proc = D_80A8854C_jp[dt->proc];
    actor->talk_request_proc = D_80A885A4_jp[dt->request];
    actor->talk_idx = dt->talk;
    actor->next_think_idx = dt->next;
    actor->head_lock = 1;
    D_80A88574_jp[dt->init](actor, game_play);
    actor->change_flag = 1;
}

void func_80A8832C_jp(Actor* thisx, Game_Play* game_play, s32 type) {
    switch (type) {
        case 0:
            func_80A87F10_jp(thisx, game_play);
            break;
        case 1:
            func_80A87E68_jp(thisx, game_play);
            break;
    }
}

void func_80A88374_jp(Actor* thisx, Game_Play* game_play) {
    Tamaire_Npc1* actor = (Tamaire_Npc1*)thisx;
    actor->npc_think_proc = func_80A8832C_jp;
    common_data.clip.unk_040->unk_110(thisx, game_play, 8, 0);
}

void func_80A883B4_jp(Actor* thisx, Game_Play* game_play) {
    if (!common_data.clip.unk_040->unk_110(thisx, game_play, -1, 1)) {
        common_data.clip.unk_040->unk_110(thisx, game_play, -1, 2);
    }
}

void func_80A88420_jp(Actor* thisx, Game_Play* game_play, s32 type) {
    switch (type) {
        case 0:
            func_80A88374_jp(thisx, game_play);
            break;
        case 1:
            func_80A883B4_jp(thisx, game_play);
            break;
    }
}

void func_80A88468_jp(Actor* thisx, Game_Play* game_play) {
    common_data.clip.unk_040->unk_E4(thisx, game_play);
}
