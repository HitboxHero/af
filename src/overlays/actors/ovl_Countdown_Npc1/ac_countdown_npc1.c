#include "ac_countdown_npc1.h"

#include "m_field_info.h"
#include "m_lib.h"
#include "m_actor_dlftbls.h"
#include "m_object.h"
#include "m_common_data.h"
#include "m_demo.h"
#include "m_npc.h"
#include "m_event.h"
#include "m_msg_main.h"
#include "6B3DC0.h"
#include "unknown_structs.h"
#include "libc64/qrand.h"
#include "overlays/gamestates/ovl_play/m_play.h"
#include "overlays/actors/ovl_Npc/ac_npc.h"
#include "overlays/actors/ovl_Tools/ac_tools.h"

/* Established GameCube role names, original native linker symbols. */
#define aCD1_check_moveRange func_809E1960_jp
#define aCD1_revise_moveRange func_809E1A3C_jp

void aCD1_actor_ct(Actor* thisx, Game_Play* game_play);
void aCD1_actor_dt(Actor* thisx, Game_Play* game_play);
void aCD1_actor_init(Actor* thisx, Game_Play* game_play);
void aCD1_actor_save(Actor* thisx, Game_Play* game_play);

extern s32 D_809E2950_jp[];
extern struct_809AEFA4 D_809E2934_jp;
void func_809E1874_jp(Countdown_Npc1* actor, s32 action);
void func_809E18B4_jp(Actor* thisx, Game_Play* game_play);
void func_809E28D8_jp(Actor* thisx, Game_Play* game_play);
void func_809E18E0_jp(Countdown_Npc1* actor);
void func_809E1F5C_jp(Countdown_Npc1* actor, Game_Play* game_play);
void func_809E1F70_jp(Countdown_Npc1* actor, Game_Play* game_play);
extern ActorFunc D_809E29B4_jp[];
void func_809E1F98_jp(Actor* thisx, Game_Play* game_play, s32 type);
extern ActorFunc D_809E29C0_jp[];
void func_809E2504_jp(Actor* thisx, Game_Play* game_play, s32 type);
extern ActorFunc D_809E29E4_jp[];
void func_809E26BC_jp(Actor* thisx, Game_Play* game_play, s32 type);
void func_809E26EC_jp(s32 index, u32 value, s32 len);
extern void func_809E279C_jp(Actor*);
void func_809E2824_jp(Actor* thisx, Game_Play* game_play);
extern void (*D_809E2988_jp[])(Countdown_Npc1*);
extern void func_809E1E9C_jp(Countdown_Npc1* actor, s32 action);
void func_809E1B78_jp(Countdown_Npc1* actor);
void func_809E1D30_jp(Countdown_Npc1* actor);
void func_809E1F10_jp(Countdown_Npc1* actor, s32 action);
void func_809E24C4_jp(Countdown_Npc1* actor, Game_Play* game_play);
s32 func_809E2858_jp(Countdown_Npc1* actor, Game_Play* game_play);
s32 func_809E2898_jp(Actor* thisx, Game_Play* game_play);

extern s32 D_809E29EC_jp[];
extern s32 func_809E1FC8_jp(void);
extern void func_809E273C_jp(void);
extern void func_809E18FC_jp(Actor*, Game_Play*);

extern f32 D_FLT_809E297C_jp[2];

extern s16 D_809E29C8_jp[2][7];
/* Established GameCube roles; original native linker symbols. */
#define aCD1_schedule_init_proc func_809E2534_jp

#if 0
ActorProfile Countdown_Npc1_Profile = {
    /* */ ACTOR_COUNTDOWN_NPC1,
    /* */ ACTOR_PART_NPC,
    /* */ 0,
    /* */ 0x0000,
    /* */ GAMEPLAY_KEEP,
    /* */ sizeof(Countdown_Npc1),
    /* */ aCD1_actor_ct,
    /* */ aCD1_actor_dt,
    /* */ aCD1_actor_init,
    /* */ (void*)none_proc1,
    /* */ aCD1_actor_save,
};
#endif

void aCD1_actor_ct(Actor* thisx, Game_Play* game_play) {
    if (common_data.clip.unk_040->unk_BC(thisx, game_play) == 1) {
        Countdown_Npc1* actor = (Countdown_Npc1*)thisx;
        actor->schedule_proc = func_809E26BC_jp;
        common_data.clip.unk_040->unk_C0(thisx, game_play, &D_809E2934_jp);
    }
}

void aCD1_actor_save(Actor* thisx, Game_Play* game_play) {
    common_data.clip.unk_040->unk_C8(thisx, game_play);
}

void aCD1_actor_dt(Actor* thisx, Game_Play* game_play) {
    common_data.clip.unk_040->unk_C4(thisx, game_play);
}

void aCD1_actor_init(Actor* thisx, Game_Play* game_play) {
    common_data.clip.unk_040->unk_CC(thisx, game_play);
}

void func_809E1874_jp(Countdown_Npc1* actor, s32 action) {
    common_data.clip.unk_040->animation_init_proc(&actor->actor, D_809E2950_jp[action], 0);
}

void func_809E18B4_jp(Actor* thisx, Game_Play* game_play) {
    common_data.clip.unk_040->unk_D0(thisx, game_play);
}

void func_809E18E0_jp(Countdown_Npc1* actor) {
    actor->act_priority = 4;
    actor->act_idx = 18;
    actor->act_type = 0;
}

void func_809E18FC_jp(Actor* thisx, Game_Play* game_play) {
    Npc* actor = (Npc*)thisx;

    if (actor->rightHandActor == NULL) {
        ToolActor* tool = common_data.clip.toolClip->aTOL_birth_proc(
            TOOL_CRACKER, 3, (ToolActor*)thisx, game_play, -1, NULL);

        if (tool != NULL) {
            actor->rightHandActor = &tool->actor;
        }
    }
}


s32 aCD1_check_moveRange(Actor* thisx, xyz_t* pos) {
    f32 dx = thisx->home.pos.x - pos->x;
    f32 dz = thisx->home.pos.z - pos->z;
    s32 ret = 0;

    if (dx * dx + dz * dz > 3600.0f) {
        ret = 1;
    }

    return ret;
}

s32 func_809E19B0_jp(Actor* thisx, xyz_t* pos, s32* bx, s32* bz) {
    s32 ret = 0;
    mFI_Wpos2BlockNum(bx, bz, *pos);
    if (thisx->blockX != *bx || thisx->blockZ != *bz) {
        ret = 1;
    }
    return ret;
}

void aCD1_revise_moveRange(Countdown_Npc1* actor) {
    s32 flags = 0;

    if (aCD1_check_moveRange(&actor->actor, &actor->actor.world.pos) == TRUE) {
        s16 angle = search_position_angleY(
            &actor->actor.home.pos, &actor->actor.world.pos);

        actor->actor.world.pos.x =
            sin_s(angle) * 60.0f + actor->actor.home.pos.x;
        actor->actor.world.pos.z =
            cos_s(angle) * 60.0f + actor->actor.home.pos.z;
        flags = 3;
    } else {
        s32 bx;
        s32 bz;

        if (func_809E19B0_jp(&actor->actor, &actor->actor.world.pos,
                             &bx, &bz) == TRUE) {
            f32 x;
            f32 z;

            mFI_BkNum2WposXZ(&x, &z, actor->actor.blockX, actor->actor.blockZ);

            if (bx != actor->actor.blockX) {
                s32 idx = actor->actor.blockX < bx;
                actor->actor.world.pos.x = D_FLT_809E297C_jp[idx] + x;
            }

            if (bz != actor->actor.blockZ) {
                s32 idx = actor->actor.blockZ < bz;
                actor->actor.world.pos.z = D_FLT_809E297C_jp[idx] + z;
            }

            flags = 3;
        }
    }

    actor->move_flag |= flags;
}

void func_809E1B78_jp(Countdown_Npc1* actor) {
    if (actor->animation_state == 2) {
        if (actor->animation_timer == 0) {
            actor->step = 255;
        } else {
            actor->animation_timer--;
        }
    }
}

extern void aCD1_revise_moveRange(Countdown_Npc1*);
void func_809E1BAC_jp(Countdown_Npc1* actor) {
    aCD1_revise_moveRange(actor);
    if (actor->move_flag != 0) {
        actor->step = 255;
    } else if (actor->move_timer >= 31) {
        actor->step = 255;
    }
    chase_angle(&actor->actor.shape.rot.y, actor->move_angle, 0x400);
    actor->actor.world.rot.y = actor->actor.shape.rot.y;
}

void func_809E1C24_jp(Countdown_Npc1* actor) {
    if (chase_angle(&actor->actor.shape.rot.y, actor->move_angle, 0x800) == 1) {
        actor->next_action = actor->action - 1;
        actor->step = 255;
    }
    actor->actor.world.rot.y = actor->actor.shape.rot.y;
}

void func_809E1C78_jp(Countdown_Npc1* actor) {
    if (chase_angle(&actor->actor.shape.rot.y, actor->move_angle, 0x800) == 1) {
        func_809E1F10_jp(actor, 4);
    }
    actor->actor.world.rot.y = actor->actor.shape.rot.y;
}

void func_809E1CCC_jp(Countdown_Npc1* actor) {
    if (common_data.time.nowSec > 86390) {
        actor->animation_timer = 2;
        actor->timer = (s32)(fqrand() * 10.0f);
        func_809E1F10_jp(actor, 5);
    }
}

void func_809E1D30_jp(Countdown_Npc1* actor) {
    if (actor->term == 5) {
        if (actor->timer <= 0) {
            actor->next_action = 6;
            actor->step = 255;
        } else {
            actor->timer--;
        }
    }
}

#define aCD1_fire func_809E1D6C_jp
#include "c_keyframe.h"
#include "game.h"
#include "libc/stddef.h"

typedef struct NativeCountdownDrawView {
    u8 unk_000[0x198];
    FrameControl frameControl;
} NativeCountdownDrawView;

typedef struct NativeCountdownHandView {
    u8 unk_000[0x864];
    xyz_t handPosition;
} NativeCountdownHandView;

typedef char CountdownFrameOffsetCheck[(offsetof(NativeCountdownDrawView, frameControl) == 0x198) ? 1 : -1];
typedef char CountdownHandOffsetCheck[(offsetof(NativeCountdownHandView, handPosition) == 0x864) ? 1 : -1];
void aCD1_fire(Countdown_Npc1* actor) {
    if (cKF_FrameControl_passCheck_now(
            &((NativeCountdownDrawView*)actor)->frameControl,
            3.0f
        ) == TRUE &&
        actor->actor.isDrawn) {
        common_data.clip.unk_090->unk_00(
            0x59,
            ((NativeCountdownHandView*)actor)->handPosition,
            1, 0,
            gamePT,
            actor->actor.fgName,
            0, 0
        );
    }

    if (actor->animation_state == 2) {
        if (actor->animation_timer == 0) {
            actor->next_action = 7;
            actor->animation_timer = 43;
            actor->step = 0xFF;
        } else {
            actor->animation_timer--;
        }
    }
}

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/actors/ovl_Countdown_Npc1/ac_countdown_npc1/func_809E1E4C_jp.s")

/* GameCube aCD1_set_spd_info. */
void func_809E1E9C_jp(Countdown_Npc1* actor, s32 action) {
    Npc* npc = (Npc*)actor;

    switch (action) {
        case 1:
            npc->maxSpeed = 3.0f;
            npc->acceleration = 0.3f;
            npc->deceleration = 0.3f;
            break;

        case 9:
            npc->maxSpeed = 1.0f;
            npc->acceleration = 0.1f;
            npc->deceleration = 0.1f;
            break;

        default:
            npc->actor.speed = 0.0f;
            npc->maxSpeed = 0.0f;
            npc->acceleration = 0.0f;
            npc->deceleration = 0.0f;
            break;
    }
}


void func_809E1F10_jp(Countdown_Npc1* actor, s32 action) {
    actor->step = 0;
    actor->action = action;
    actor->action_proc = D_809E2988_jp[action];
    func_809E1874_jp(actor, action);
    func_809E1E9C_jp(actor, action);
}

void func_809E1F5C_jp(Countdown_Npc1* actor, Game_Play* game_play) {
    actor->act_obj = 1;
}

void func_809E1F70_jp(Countdown_Npc1* actor, Game_Play* game_play) {
    actor->action_proc(actor);
}

void func_809E1F98_jp(Actor* thisx, Game_Play* game_play, s32 type) {
    D_809E29B4_jp[type](thisx, game_play);
}

s32 func_809E1FC8_jp(void) {
    s32 sec = common_data.time.nowSec;
    s32 term;
    if (sec > 86340) term = 4;
    else if (sec > 86100) term = 3;
    else if (sec > 85800) term = 2;
    else if (sec > 84600) term = 1;
    else if (sec > 82800) term = 0;
    else term = 5;
    return term;
}

s32 func_809E2068_jp(Countdown_Npc1* actor) {
    s32 next = 0;

    if ((actor->event_idx & 1) == 1) {
        actor->move_angle = actor->base_angle;
        actor->animation_timer = (u8)(fqrand() * 2.0f + 2.0f);
    } else if (fqrand() < 0.5f) {
        actor->animation_timer = (u8)(fqrand() * 2.0f + 2.0f);
    } else {
        s16 diff = (actor->move_angle = (s16)((fqrand() - 0.5f) * 65536.0f)) - actor->actor.shape.rot.y;

        if ((diff >= 0 ? diff : -diff) > 0x6000) {
            next = 2;
        } else if ((actor->move_flag & 3) == 0) {
            next = 1;
        } else {
            next = 2;
        }
    }

    return next;
}


void func_809E22A4_jp(Countdown_Npc1* actor) {
    s32 term = func_809E1FC8_jp();
    if (term != actor->term) {
        if (term == 4) {
            actor->demo_flg = 0x137;
            actor->talk_request_proc = (ActorFunc)none_proc1;
        } else {
            if ((actor->event_idx & 1) == 1) {
                actor->demo_flg = 0x37;
            } else {
                actor->demo_flg = 3;
            }
            actor->talk_request_proc = func_809E2824_jp;
        }
        actor->term = term;
    }
}

extern s32 func_809E2068_jp(Countdown_Npc1*);
void func_809E2328_jp(Countdown_Npc1* actor, Game_Play* play) {
    s32 next;
    (void)play;
    if (actor->actionIndex == 0x12) {
        if (actor->term == 4) {
            if (actor->action != 3 && actor->action != 4 && actor->action != 5) {
                func_809E1F10_jp(actor, 3);
            } else {
                func_809E1F10_jp(actor, actor->action);
            }
            actor->move_angle = 0;
        } else if (actor->step == 0xFF) {
            if (actor->next_action != -1) {
                next = actor->next_action;
            } else {
                next = func_809E2068_jp(actor);
                if (actor->term == 5) {
                    next += 8;
                }
            }
            actor->move_timer = 0;
            func_809E1F10_jp(actor, next);
        }
        actor->next_action = -1;
        func_809E18E0_jp(actor);
        func_809E22A4_jp(actor);
    } else if (actor->step == 0xFF) {
        if (actor->term == 4) {
            if (actor->action != 3 && actor->action != 4 && actor->action != 5) {
                func_809E1F10_jp(actor, 3);
            } else {
                func_809E1F10_jp(actor, actor->action);
            }
            actor->move_angle = 0;
        } else {
            next = func_809E2068_jp(actor);
            if (actor->term == 5) {
                next += 8;
            }
            actor->move_timer = 0;
            func_809E1F10_jp(actor, next);
        }
        actor->next_action = -1;
        func_809E18E0_jp(actor);
        func_809E22A4_jp(actor);
    }
}

void func_809E24C4_jp(Countdown_Npc1* actor, Game_Play* game_play) {
    actor->interrupt_flags = 0;
    actor->act_proc = func_809E1F98_jp;
    func_809E18E0_jp(actor);
    func_809E1F10_jp(actor, 0);
}

void func_809E2504_jp(Actor* thisx, Game_Play* game_play, s32 type) {
    D_809E29C0_jp[type](thisx, game_play);
}

void aCD1_schedule_init_proc(Actor* thisx, Game_Play* game_play) {
    Countdown_Npc1* actor = (Countdown_Npc1*)thisx;
    Actor* actorx = thisx;
    s32 event_idx;

    actor->think_proc = func_809E2504_jp;
    actor->hide_request = FALSE;
    actor->palActorIgnoreTimer = -1;
    actorx->colStatus.mass = 0xFE;

    event_idx = actorx->fgName - 0xD045;
    actor->event_idx = event_idx;
    actor->term = -1;

    func_809E22A4_jp(actor);

    {
        s16 angle;

        if ((event_idx & 1) == 0) {
            angle = (s16)(s32)(fqrand() * 65536.0f);
        } else {
            s32 pool_idx = mFI_GetPuleIdx();

            angle = D_809E29C8_jp[(event_idx & 2) >> 1][pool_idx];
        }

        actorx->shape.rot.y = angle;
        actorx->world.rot.y = angle;
        actor->move_angle = angle;
        actor->base_angle = angle;
    }

    common_data.clip.unk_040->unk_110(thisx, game_play, 8, 0);
}

void func_809E2644_jp(Actor* thisx, Game_Play* game_play) {
    if (!common_data.clip.unk_040->unk_110(thisx, game_play, -1, 1)) {
        common_data.clip.unk_040->unk_110(thisx, game_play, -1, 2);
    }
    func_809E18FC_jp(thisx, game_play);
}

void func_809E26BC_jp(Actor* thisx, Game_Play* game_play, s32 type) {
    D_809E29E4_jp[type](thisx, game_play);
}

void func_809E26EC_jp(s32 index, u32 value, s32 len) {
    char text[4];
    mFont_UnintToString(text, value, len, 1, 0);
    mMsg_Set_free_str(mMsg_Get_base_window_p(), index, text, len);
}

void func_809E273C_jp(void) {
    func_809E26EC_jp(1, common_data.time.rtcTime.year + 1, 4);
    func_809E26EC_jp(2, (86400 - common_data.time.nowSec) / 60 + 1, 2);
}

void func_809E279C_jp(Actor* thisx) {
    Countdown_Npc1* actor = (Countdown_Npc1*)thisx;
    s32 looks = mNpc_GetNpcLooks(thisx);
    s32 msg = D_809E29EC_jp[looks] + (s32)(fqrand() * 3.0f);
    if (actor->term == 5) {
        msg += 17;
    } else {
        msg += actor->term * 4;
    }
    mDemo_Set_msg_num(msg);
    func_809E273C_jp();
}

void func_809E2824_jp(Actor* thisx, Game_Play* game_play) {
    mDemo_Request(7, thisx, func_809E279C_jp);
}

s32 func_809E2858_jp(Countdown_Npc1* actor, Game_Play* game_play) {
    if (actor->term == 4) {
        actor->talk_request_proc = (ActorFunc)none_proc1;
    }
    mDemo_Set_ListenAble();
    return 1;
}

s32 func_809E2898_jp(Actor* thisx, Game_Play* game_play) {
    s32 ret = 0;
    if (!mDemo_Check(7, thisx)) {
        ret = 1;
    }
    return ret;
}

void func_809E28D8_jp(Actor* thisx, Game_Play* game_play) {
    common_data.clip.unk_040->unk_E4(thisx, game_play);
}
