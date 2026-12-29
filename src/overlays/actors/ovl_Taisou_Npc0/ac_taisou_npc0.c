#include "ac_taisou_npc0.h"
#include "m_lib.h"
#include "m_actor_dlftbls.h"
#include "m_object.h"
#include "m_common_data.h"
#include "m_demo.h"
#include "m_npc.h"
#include "m_event.h"
#include "m_msg_main.h"
#include "m_choice_main.h"
#include "m_player_lib.h"
#include "unknown_structs.h"
#include "audio.h"
#include "libc64/qrand.h"
#include "overlays/gamestates/ovl_play/m_play.h"

void aTS0_actor_ct(Actor* thisx, Game_Play* game_play);
void aTS0_actor_dt(Actor* thisx, Game_Play* game_play);
void aTS0_actor_init(Actor* thisx, Game_Play* game_play);
void aTS0_actor_save(Actor* thisx, Game_Play* game_play);

extern struct_809AEFA4 D_809E472C_jp;
extern u16 D_809E4598_jp;
extern s32 D_809E4590_jp;
extern Actor* D_809E4594_jp;
extern s32 D_809E4748_jp[];
extern s32 D_809E4750_jp[];
extern f32* D_809E4640_jp[];
extern f32 D_FLT_809E4668_jp[];
extern f32 D_FLT_809E4690_jp[];
extern f32 D_FLT_809E46B8_jp[][2];
extern f32 D_FLT_809E478C_jp[];
extern s16 D_809E47A8_jp[];
extern s32 D_809E47B4_jp[][6];
extern s32 D_809E47E4_jp[];
void func_809E455C_jp(Actor* thisx, Game_Play* game_play);
void func_809E3750_jp(Taisou_Npc0* actor);
void func_809E37C4_jp(Taisou_Npc0* actor, s32 action);
void func_809E3814_jp(Taisou_Npc0* actor, s32 action);
void func_809E3848_jp(Actor* thisx, Game_Play* game_play);
void func_809E3904_jp(Taisou_Npc0* actor);
void func_809E3924_jp(Taisou_Npc0* actor, Game_Play* game_play);
void func_809E3938_jp(Taisou_Npc0* actor, Game_Play* game_play);
extern ActorFunc D_809E4780_jp[];
void func_809E396C_jp(Actor* thisx, Game_Play* game_play, s32 idx);
extern ActorFunc D_809E47A0_jp[];
void func_809E41D4_jp(Actor* thisx, Game_Play* game_play, s32 idx);
extern ActorFunc D_809E47AC_jp[];
void func_809E4348_jp(Actor* thisx, Game_Play* game_play, s32 idx);
void func_809E399C_jp(Taisou_Npc0* actor);
s32 func_809E3A68_jp(Taisou_Npc0* actor, s32 seq, s32 type);
void func_809E3AF4_jp(Taisou_Npc0* actor);
void func_809E3B30_jp(Taisou_Npc0* actor);
void func_809E3BB8_jp(Taisou_Npc0* actor);
void func_809E3D08_jp(Taisou_Npc0* actor);
void func_809E3D70_jp(Taisou_Npc0* actor);
void func_809E3DD4_jp(Taisou_Npc0* actor);
void func_809E3E04_jp(Taisou_Npc0* actor);
void func_809E3F2C_jp(Taisou_Npc0* actor);
void func_809E4018_jp(Taisou_Npc0* actor, Game_Play* game_play);
void func_809E414C_jp(Taisou_Npc0* actor, Game_Play* game_play);
void func_809E41A4_jp(Taisou_Npc0* actor, Game_Play* game_play);
void func_809E4204_jp(Taisou_Npc0* actor, Game_Play* game_play);
void func_809E42DC_jp(Actor* thisx, Game_Play* game_play);
void func_809E4378_jp(Actor* thisx);
void func_809E44A8_jp(Actor* thisx, Game_Play* game_play);
s32 func_809E44DC_jp(Actor* thisx, Game_Play* game_play);
s32 func_809E451C_jp(Actor* thisx, Game_Play* game_play);


// Established sibling names retain native linker symbols.
#define aTS0_set_talk_info func_809E4378_jp
#define aTS0_actor_move func_809E3848_jp

#if 0
ActorProfile Taisou_Npc0_Profile = {
    /* */ ACTOR_TAISOU_NPC0,
    /* */ ACTOR_PART_NPC,
    /* */ ACTOR_FLAG_10 | ACTOR_FLAG_20,
    /* */ 0x0000,
    /* */ GAMEPLAY_KEEP,
    /* */ sizeof(Taisou_Npc0),
    /* */ aTS0_actor_ct,
    /* */ aTS0_actor_dt,
    /* */ aTS0_actor_init,
    /* */ (void*)none_proc1,
    /* */ aTS0_actor_save,
};
#endif

void aTS0_actor_ct(Actor* thisx, Game_Play* game_play) {
    if (common_data.clip.unk_040->unk_BC(thisx, game_play) == 1) {
        Taisou_Npc0* actor = (Taisou_Npc0*)thisx;
        actor->schedule_proc = func_809E4348_jp;
        common_data.clip.unk_040->unk_C0(thisx, game_play, &D_809E472C_jp);
        if (D_809E4598_jp > thisx->fgName) D_809E4598_jp = thisx->fgName;
    }
}

void aTS0_actor_save(Actor* thisx, Game_Play* game_play) {
    common_data.clip.unk_040->unk_C8(thisx, game_play);
}

void aTS0_actor_dt(Actor* thisx, Game_Play* play) {
    common_data.clip.unk_040->unk_C4(thisx, play);

    if (thisx->fgName == D_809E4598_jp) {
        s32 idx = !mEv_check_status(0x10, 1);

        thisx->world.pos.x -= 20.0f;
        thisx->world.pos.z -= 20.0f;

        func_800814B8_jp(D_809E4748_jp[idx], thisx);

        D_809E4594_jp = NULL;
        D_809E4598_jp = 0xD053;
    }
}

void aTS0_actor_init(Actor* thisx, Game_Play* game_play) {
    common_data.clip.unk_040->unk_CC(thisx, game_play);
}

void func_809E3750_jp(Taisou_Npc0* actor) {
    s8 action = actor->action;
    s32 dir = actor->anime_dir;
    f32 progress = actor->measure_progress - actor->current_ratio;
    f32 start = actor->start_frame;
    f32 end = actor->end_frame;
    f32 frame = ((end - start) * (progress - D_809E4640_jp[action][dir]) /
                           D_FLT_809E46B8_jp[action][dir & 1]) + start;
    actor->current_frame = frame;
}

void func_809E37C4_jp(Taisou_Npc0* actor, s32 action) {
    common_data.clip.unk_040->animation_init_proc(&actor->actor, D_809E4750_jp[action] + (actor->anime_dir & 1), 0);
}

void func_809E3814_jp(Taisou_Npc0* actor, s32 action) {
    actor->anime_dir = 0;
    func_809E37C4_jp(actor, action);
    actor->action = action;
}

void aTS0_actor_move(Actor* thisx, Game_Play* play) {
    if (D_809E4590_jp == TRUE) {
        Actor_delete(thisx);
    } else {
        common_data.clip.unk_040->unk_D0(thisx, play);

        if (thisx->fgName == D_809E4598_jp &&
            ((thisx->flags & 0x40) == 0x40) == FALSE) {

            if (thisx->blockX != play->unk_00E4 ||
                thisx->blockZ != play->unk_00E5) {
                D_809E4590_jp = TRUE;
                Actor_delete(thisx);
            }
        }
    }
}

void func_809E3904_jp(Taisou_Npc0* actor) {
    actor->act_priority = 4;
    actor->act_idx = 18;
    actor->act_type = 2;
}

void func_809E3924_jp(Taisou_Npc0* actor, Game_Play* game_play) {
    actor->act_obj = 1;
}

void func_809E3938_jp(Taisou_Npc0* actor, Game_Play* game_play) {
    func_809E3814_jp(actor, 11);
    actor->gymnastic_state = 1;
    actor->step = 0;
}

void func_809E396C_jp(Actor* thisx, Game_Play* game_play, s32 idx) {
    D_809E4780_jp[idx](thisx, game_play);
}

void func_809E399C_jp(Taisou_Npc0* actor) {
    if (actor->actor.fgName != 0xD04E) {
        actor->delay_cnt = (u32)(fqrand() * 48.0f);
    }
}

s32 func_809E3A68_jp(Taisou_Npc0* actor, s32 seq, s32 type) {
    s32 idx = actor->action;
    f32 ratio = actor->measure_progress;
    s32 ret = 1;
    if (type != 0 && actor->delay_cnt != 0) {
        actor->delay_cnt--;
        actor->current_ratio = ratio * 0.2f;
        ratio *= 0.8f;
    } else {
        ratio -= actor->current_ratio;
    }
    if (ratio <= D_809E4640_jp[idx][seq + 1]) ret = 0;
    return ret;
}

void func_809E3AF4_jp(Taisou_Npc0* actor) {
    actor->anime_dir = 0;
    func_809E37C4_jp(actor, actor->action);
    actor->anim_initialized = 1;
    actor->current_ratio = 0.0f;
}

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/actors/ovl_Taisou_Npc0/ac_taisou_npc0/func_809E3B30_jp.s")

void func_809E3BB8_jp(Taisou_Npc0* actor) {
    s32 type = actor->actor.fgName - 0xD04E;
    if (actor->anim_initialized == 1) {
        actor->anim_initialized = 0;
    } else if (actor->measure_progress >= D_FLT_809E4668_jp[actor->measure]) {
        s8 next = (actor->measure + 1) % 10;
        if (D_809E4594_jp == NULL && next != 0 && next != 9 && fqrand() < D_FLT_809E478C_jp[type]) {
            s8 failed;
            do { failed = 1 + (s32)(fqrand() * 8.0f); } while (failed == next);
            actor->gymnastic_state = 2;
            actor->action = failed;
            func_809E3AF4_jp(actor);
            D_809E4594_jp = &actor->actor;
        } else {
            actor->action = next;
            func_809E3AF4_jp(actor);
            func_809E399C_jp(actor);
        }
    }
}

void func_809E3D08_jp(Taisou_Npc0* actor) {
    s8 next = (actor->measure + 1) % 10;
    if (next != actor->action && actor->measure_progress >= D_FLT_809E4668_jp[actor->measure]) {
        actor->action = next;
        func_809E3AF4_jp(actor);
    }
}

void func_809E3D70_jp(Taisou_Npc0* actor) {
    if (actor->measure_progress >= D_FLT_809E4668_jp[actor->measure]) {
        actor->action = (actor->measure + 1) % 10;
        func_809E3AF4_jp(actor);
        actor->gymnastic_state = 0;
    }
}

void func_809E3DD4_jp(Taisou_Npc0* actor) {
    if (actor->measure_progress < 0.5f) {
        actor->anim_initialized = 0;
        actor->gymnastic_state = 3;
    }
}

void func_809E3E04_jp(Taisou_Npc0* actor) {
    switch (actor->action) {
    case 10:
        if (actor->measure_progress >= D_FLT_809E4668_jp[actor->measure]) {
            actor->action = (actor->measure + 1) % 10;
            func_809E3AF4_jp(actor);
            D_809E4594_jp = NULL;
            actor->gymnastic_state = 0;
        }
        if (actor->animation_state == 1) {
            actor->anime_dir = 1;
            func_809E37C4_jp(actor, actor->action);
        }
        if (actor->animation_id == 0x5E && actor->current_frame > 10.0f) {
            actor->effect_pattern = 40;
            actor->effect_type = 30;
        }
        break;
    default:
        if (actor->measure_progress >= 0.5f) func_809E3814_jp(actor, 10);
        break;
    }
}

void func_809E3F2C_jp(Taisou_Npc0* actor) {
    if (actor->action < 10) {
        f32 morph = 0.0f;
        if (!actor->anim_initialized) {
            if (func_809E3A68_jp(actor, actor->anime_dir, 1) == 1) {
                actor->anime_dir++;
                if (actor->frame_mode == 0) func_809E37C4_jp(actor, actor->action);
            }
            func_809E3750_jp(actor);
        } else {
            s32 idx = actor->measure;
            morph = D_FLT_809E4690_jp[idx] / (actor->measure_progress - D_FLT_809E4668_jp[idx]);
            if (morph < 1.0f) morph = 1.0f;
        }
        actor->morph_counter = morph;
    }
}

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/actors/ovl_Taisou_Npc0/ac_taisou_npc0/func_809E4018_jp.s")

void func_809E414C_jp(Taisou_Npc0* actor, Game_Play* game_play) {
    if (actor->act_index == 18) {
        func_809E4018_jp(actor, game_play);
    } else if (actor->step == 255) {
        actor->demo_flg = 0x137;
        actor->check_kind = 1;
        func_809E3904_jp(actor);
    }
}

void func_809E41A4_jp(Taisou_Npc0* actor, Game_Play* game_play) {
    actor->interrupt_flags = 0;
    actor->act_proc = func_809E396C_jp;
    func_809E3904_jp(actor);
}

void func_809E41D4_jp(Actor* thisx, Game_Play* game_play, s32 idx) {
    D_809E47A0_jp[idx](thisx, game_play);
}

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/actors/ovl_Taisou_Npc0/ac_taisou_npc0/func_809E4204_jp.s")

void func_809E42DC_jp(Actor* thisx, Game_Play* game_play) {
    if (!common_data.clip.unk_040->unk_110(thisx, game_play, -1, 1)) {
        common_data.clip.unk_040->unk_110(thisx, game_play, -1, 2);
    }
}

void func_809E4348_jp(Actor* thisx, Game_Play* game_play, s32 idx) {
    D_809E47AC_jp[idx](thisx, game_play);
}

void aTS0_set_talk_info(Actor* thisx) {
    Taisou_Npc0* actor = (Taisou_Npc0*)thisx;
    s32 looks = mNpc_GetNpcLooks(thisx);
    s32 eventType;
    s32 type;
    s32 msgNo;

    eventType = !mEv_check_status(0x10, 1);

    type = thisx->fgName - 0xD04E;

    if (type == 0) {
        msgNo =
            D_809E47E4_jp[eventType] + (s32)(fqrand() * 3.0f);
    } else if (actor->action == 10) {
        msgNo =
            D_809E47B4_jp[eventType][looks] +
            2 + type * 3;
    } else {
        msgNo =
            D_809E47B4_jp[eventType][looks] + (s32)(fqrand() * 2.0f) +
            type * 3;
    }

    mDemo_Set_msg_num(msgNo);
}

void func_809E44A8_jp(Actor* thisx, Game_Play* game_play) {
    mDemo_Request(7, thisx, func_809E4378_jp);
}

s32 func_809E44DC_jp(Actor* thisx, Game_Play* game_play) {
    if (D_809E4594_jp == thisx) D_809E4594_jp = NULL;
    mDemo_Set_ListenAble();
    return 1;
}

s32 func_809E451C_jp(Actor* thisx, Game_Play* game_play) {
    s32 ret = 0;
    if (!mDemo_Check(7, thisx)) ret = 1;
    return ret;
}

void func_809E455C_jp(Actor* thisx, Game_Play* game_play) {
    common_data.clip.unk_040->unk_E4(thisx, game_play);
}
