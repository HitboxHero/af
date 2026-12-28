#include "ac_countdown_npc0.h"
#include "m_lib.h"
#include "m_actor_dlftbls.h"
#include "m_object.h"
#include "m_common_data.h"
#include "m_demo.h"
#include "m_npc.h"
#include "m_event.h"
#include "m_field_info.h"
#include "m_msg_main.h"
#include "6B3DC0.h"
#include "unknown_structs.h"
#include "libc64/qrand.h"
#include "overlays/gamestates/ovl_play/m_play.h"

void aCD0_actor_ct(Actor* thisx, Game_Play* game_play);
void aCD0_actor_dt(Actor* thisx, Game_Play* game_play);
void aCD0_actor_init(Actor* thisx, Game_Play* game_play);
void aCD0_actor_save(Actor* thisx, Game_Play* game_play);

extern s32 func_800B2C3C_jp(Game_Play*, s32, void*);
extern s32 D_809E15E0_jp[];
extern struct_809AEFA4 D_809E15C4_jp;
void func_809E0C04_jp(Countdown_Npc0* actor, s32 action);
void func_809E0C44_jp(Actor* thisx, Game_Play* game_play);
void func_809E1570_jp(Actor* thisx, Game_Play* game_play);
void func_809E0C70_jp(Countdown_Npc0* actor);
void func_809E0D28_jp(Countdown_Npc0* actor, Game_Play* game_play);
void func_809E0D98_jp(Countdown_Npc0* actor, Game_Play* game_play);
extern ActorFunc D_809E1604_jp[];
void func_809E0DC0_jp(Actor* thisx, Game_Play* game_play, s32 type);
extern ActorFunc D_809E1610_jp[];
void func_809E107C_jp(Actor* thisx, Game_Play* game_play, s32 type);
extern ActorFunc D_809E1618_jp[];
void func_809E122C_jp(Actor* thisx, Game_Play* game_play, s32 type);
void func_809E125C_jp(s32 index, u32 value, s32 len);
extern void func_809E13C0_jp(Actor*);
void func_809E1450_jp(Actor* thisx, Game_Play* game_play);
extern s32 D_809E15F8_jp[], D_809E1620_jp[], D_809E1638_jp[];
extern void (*D_809E15EC_jp[])(Countdown_Npc0*);
void func_809E0C8C_jp(Countdown_Npc0* actor);
void func_809E0CBC_jp(Countdown_Npc0* actor);
void func_809E0CF0_jp(Countdown_Npc0* actor, s32 action);
void func_809E0D3C_jp(Countdown_Npc0* actor, Game_Play* game_play);
s32 func_809E0DF0_jp(void);
extern void func_809E0EA4_jp(Countdown_Npc0* actor, Game_Play* game_play);
void func_809E100C_jp(Countdown_Npc0* actor, Game_Play* game_play);
void func_809E104C_jp(Countdown_Npc0* actor, Game_Play* game_play);
void func_809E11C0_jp(Actor* thisx, Game_Play* game_play);
void func_809E12AC_jp(void);
void func_809E1310_jp(Actor* thisx);
void func_809E138C_jp(Actor* thisx, Game_Play* game_play);
s32 func_809E1484_jp(Countdown_Npc0* actor, Game_Play* game_play);
s32 func_809E14F4_jp(Actor* thisx, Game_Play* game_play);

#if 0
ActorProfile Countdown_Npc0_Profile = {
    /* */ ACTOR_COUNTDOWN_NPC0,
    /* */ ACTOR_PART_NPC,
    /* */ 0,
    /* */ 0x0000,
    /* */ GAMEPLAY_KEEP,
    /* */ sizeof(Countdown_Npc0),
    /* */ aCD0_actor_ct,
    /* */ aCD0_actor_dt,
    /* */ aCD0_actor_init,
    /* */ (void*)none_proc1,
    /* */ aCD0_actor_save,
};
#endif

void aCD0_actor_ct(Actor* thisx, Game_Play* game_play) {
    if (common_data.clip.unk_040->unk_BC(thisx, game_play) == 1) {
        Countdown_Npc0* actor = (Countdown_Npc0*)thisx;
        actor->schedule_proc = func_809E122C_jp;
        common_data.clip.unk_040->unk_C0(thisx, game_play, &D_809E15C4_jp);
    }
}

void aCD0_actor_save(Actor* thisx, Game_Play* game_play) {
    common_data.clip.unk_040->unk_C8(thisx, game_play);
}

void aCD0_actor_dt(Actor* thisx, Game_Play* game_play) {
    common_data.clip.unk_040->unk_C4(thisx, game_play);
}

void aCD0_actor_init(Actor* thisx, Game_Play* game_play) {
    common_data.clip.unk_040->unk_CC(thisx, game_play);
}

void func_809E0C04_jp(Countdown_Npc0* actor, s32 action) {
    common_data.clip.unk_040->animation_init_proc(&actor->actor, D_809E15E0_jp[action], 0);
}

void func_809E0C44_jp(Actor* thisx, Game_Play* game_play) {
    common_data.clip.unk_040->unk_D0(thisx, game_play);
}

void func_809E0C70_jp(Countdown_Npc0* actor) {
    actor->act_priority = 4;
    actor->act_idx = 18;
    actor->act_type = 0;
}

void func_809E0C8C_jp(Countdown_Npc0* actor) {
    if (actor->term == 5) {
        func_809E0CF0_jp(actor, 1);
    }
}

void func_809E0CBC_jp(Countdown_Npc0* actor) {
    if (actor->term == 6) {
        actor->default_animation = 6;
        func_809E0CF0_jp(actor, 2);
    }
}

void func_809E0CF0_jp(Countdown_Npc0* actor, s32 action) {
    actor->step = 0;
    actor->action = action;
    actor->action_proc = D_809E15EC_jp[action];
    func_809E0C04_jp(actor, action);
}

void func_809E0D28_jp(Countdown_Npc0* actor, Game_Play* game_play) {
    actor->act_obj = 1;
}

void func_809E0D3C_jp(Countdown_Npc0* actor, Game_Play* game_play) {
    s32 next;
    switch (actor->term) {
        case 5: next = 1; break;
        case 6: next = 2; break;
        default: next = 0; break;
    }
    actor->demo_flg = D_809E15F8_jp[next];
    func_809E0CF0_jp(actor, next);
}

void func_809E0D98_jp(Countdown_Npc0* actor, Game_Play* game_play) {
    actor->action_proc(actor);
}

void func_809E0DC0_jp(Actor* thisx, Game_Play* game_play, s32 type) {
    D_809E1604_jp[type](thisx, game_play);
}

s32 func_809E0DF0_jp(void) {
    s32 sec = common_data.time.nowSec;
    s32 term;
    if (sec > 86340) term = 4;
    else if (sec > 86100) term = 3;
    else if (sec > 85800) term = 2;
    else if (sec > 84600) term = 1;
    else if (sec > 82800) term = 0;
    else if (sec < 10) term = 5;
    else term = 6;
    return term;
}

void func_809E0EA4_jp(Countdown_Npc0* actor, Game_Play* game_play) {
    s32 term = func_809E0DF0_jp();

    if (term != actor->term) {
        /* The stock generic no-op returns zero; the actor callback ignores it. */
        ActorFunc talk_request_proc = (ActorFunc)none_proc1;
        s32 in_block = TRUE;
        s32 bx;
        s32 bz;

        mFI_BlockKind2BkNum(&bx, &bz, 0x8000);

        if (bx != game_play->unk_00E4 ||
            bz != game_play->unk_00E5) {
            in_block = FALSE;
        }

        if (term == 5) {
            common_data.clip.unk_090->unk_00(
                0x2B, actor->actor.world.pos, 3, 0,
                (Game*)game_play, 0xFFFF, 0, 0);

            if (in_block == TRUE) {
                func_800B2C3C_jp(game_play, 0, NULL);
            }
        } else if (mDemo_Get_talk_actor() == NULL) {
            if (in_block == TRUE) {
                talk_request_proc = func_809E138C_jp;
            }
        } else if (term == 4) {
            mEv_set_status(6, 8);
        }

        actor->talk_request_proc = talk_request_proc;
        actor->term = term;
    }
}

void func_809E100C_jp(Countdown_Npc0* actor, Game_Play* game_play) {
    if (actor->step == 255) {
        func_809E0C70_jp(actor);
    } else {
        func_809E0EA4_jp(actor, game_play);
    }
}

void func_809E104C_jp(Countdown_Npc0* actor, Game_Play* game_play) {
    actor->interrupt_flags = 0;
    actor->act_proc = func_809E0DC0_jp;
    func_809E0C70_jp(actor);
}

void func_809E107C_jp(Actor* thisx, Game_Play* game_play, s32 type) {
    D_809E1610_jp[type](thisx, game_play);
}

#define aCD0_schedule_init_proc func_809E10AC_jp
void aCD0_schedule_init_proc(Actor* thisx, Game_Play* play) {
    Countdown_Npc0* actor = (Countdown_Npc0*)thisx;

    actor->think_proc = func_809E107C_jp;
    actor->hide_request = FALSE;
    actor->palActorIgnoreTimer = -1;
    actor->term = func_809E0DF0_jp();

    actor->default_animation = 5;
    actor->check_kind = 1;
    thisx->colStatus.mass = 0xFE;

    thisx->shape.rot.y = 0;
    thisx->world.rot.y = 0;
    actor->move_angle = 0;

    switch (actor->term) {
        case 5:
            common_data.clip.unk_090->unk_00(
                0x2B,
                thisx->world.pos,
                3, 0,
                (Game*)play,
                0xFFFF,
                0, 0
            );
            break;

        case 4:
            mEv_set_status(6, 8);
            actor->talk_request_proc = (ActorFunc)none_proc1;
            break;
    }

    common_data.clip.unk_040->unk_110(
        thisx, play, 8, 0
    );
}

void func_809E11C0_jp(Actor* thisx, Game_Play* game_play) {
    if (!common_data.clip.unk_040->unk_110(thisx, game_play, -1, 1)) {
        common_data.clip.unk_040->unk_110(thisx, game_play, -1, 2);
    }
}

void func_809E122C_jp(Actor* thisx, Game_Play* game_play, s32 type) {
    D_809E1618_jp[type](thisx, game_play);
}

void func_809E125C_jp(s32 index, u32 value, s32 len) {
    char text[4];
    mFont_UnintToString(text, value, len, 1, 0);
    mMsg_Set_free_str(mMsg_Get_base_window_p(), index, text, len);
}

void func_809E12AC_jp(void) {
    func_809E125C_jp(1, common_data.time.rtcTime.year + 1, 4);
    func_809E125C_jp(2, (common_data.time.nowSec % 3600 - 59) / 60, 2);
}

void func_809E1310_jp(Actor* thisx) {
    Countdown_Npc0* actor = (Countdown_Npc0*)thisx;
    s32 looks = mNpc_GetNpcLooks(thisx);
    s32 msg = D_809E1620_jp[looks];
    switch (actor->term) {
        case 5: case 6: msg += 13; break;
        default: msg += (actor->term - 1) * 4; break;
    }
    mDemo_Set_msg_num(msg);
    mDemo_Set_camera(0);
    func_809E12AC_jp();
}

void func_809E138C_jp(Actor* thisx, Game_Play* game_play) {
    mDemo_Request(8, thisx, func_809E1310_jp);
}

void func_809E13C0_jp(Actor* thisx) {
    Countdown_Npc0* actor = (Countdown_Npc0*)thisx;
    s32 looks = mNpc_GetNpcLooks(thisx);
    s32 msg = (s32)(fqrand() * 3.0f);
    msg += D_809E1638_jp[looks];

    switch (actor->term) {
        case 5:
        case 6:
            msg += 17;
            break;

        default:
            msg += actor->term * 4;
            break;
    }

    mDemo_Set_msg_num(msg);
    func_809E12AC_jp();
}


void func_809E1450_jp(Actor* thisx, Game_Play* game_play) {
    mDemo_Request(7, thisx, func_809E13C0_jp);
}

s32 func_809E1484_jp(Countdown_Npc0* actor, Game_Play* game_play) {
    if (actor->term == 4) {
        if (actor->talk_request_proc == func_809E138C_jp) {
            actor->talk_request_proc = (ActorFunc)none_proc1;
        } else {
            actor->talk_request_proc = func_809E1450_jp;
        }
    } else {
        actor->talk_request_proc = func_809E1450_jp;
    }
    mDemo_Set_ListenAble();
    return 1;
}

s32 func_809E14F4_jp(Actor* thisx, Game_Play* game_play) {
    s32 ret = 0;
    if (!mDemo_Check(8, thisx) && !mDemo_Check(7, thisx)) {
        if (mDemo_Get_OrderValue(4, 7) != 0) {
            mEv_set_status(6, 8);
            mDemo_Set_OrderValue(4, 7, 0);
        }
        ret = 1;
    }
    return ret;
}

void func_809E1570_jp(Actor* thisx, Game_Play* game_play) {
    common_data.clip.unk_040->unk_E4(thisx, game_play);
}
