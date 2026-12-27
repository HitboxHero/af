#include "ac_hanabi_npc1.h"
#include "m_lib.h"
#include "m_actor_dlftbls.h"
#include "m_object.h"
#include "m_common_data.h"
#include "m_demo.h"
#include "m_npc.h"
#include "m_field_info.h"
#include "unknown_structs.h"
#include "libc64/qrand.h"
#include "audio.h"
#include "overlays/actors/ovl_Tools/ac_tools.h"
#include "overlays/gamestates/ovl_play/m_play.h"

void aHN1_actor_ct(Actor* thisx, Game_Play* game_play);
void aHN1_actor_dt(Actor* thisx, Game_Play* game_play);
void aHN1_actor_init(Actor* thisx, Game_Play* game_play);
void aHN1_actor_save(Actor* thisx, Game_Play* game_play);

typedef struct HanabiAnimInfo { s32 seq_idx; u8 sub_anim_type; } HanabiAnimInfo;
extern HanabiAnimInfo D_809DE160_jp[];
extern struct_809AEFA4 D_809DE144_jp;
void aHN1_actor_ct(Actor* thisx, Game_Play* game_play);
void func_809DD954_jp(Hanabi_Npc1* actor, s32 action);
void func_809DD9A4_jp(Actor* thisx, Game_Play* game_play);
void func_809DE0F0_jp(Actor* thisx, Game_Play* game_play);
void func_809DD9D0_jp(Hanabi_Npc1* actor);
void func_809DD9F0_jp(Actor* thisx, Game_Play* game_play);
void func_809DDA74_jp(Hanabi_Npc1* actor);
void func_809DDC20_jp(Hanabi_Npc1* actor, Game_Play* game_play);
void func_809DDC9C_jp(Hanabi_Npc1* actor, Game_Play* game_play);
extern ActorFunc D_809DE1B4_jp[];
void func_809DDCC4_jp(Actor* thisx, Game_Play* game_play, s32 type);
extern ActorFunc D_809DE1CC_jp[];
void func_809DDDBC_jp(Actor* thisx, Game_Play* game_play, s32 type);
extern ActorFunc D_809DE20C_jp[];
void func_809DDFAC_jp(Actor* thisx, Game_Play* game_play, s32 type);
void func_809DDD8C_jp(Hanabi_Npc1* actor, Game_Play* game_play);
void func_809DDF34_jp(Actor* thisx, Game_Play* game_play);
extern s32 D_809DE214_jp[];
void func_809DDFDC_jp(Actor* thisx);
void func_809DE050_jp(Actor* thisx, Game_Play* game_play);
s32 func_809DE084_jp(Actor* thisx, Game_Play* game_play);
s32 func_809DE0B0_jp(Actor* thisx, Game_Play* game_play);
extern void func_809DDB30_jp(Hanabi_Npc1* actor, s32 action);
void func_809DDA54_jp(Hanabi_Npc1* actor);
void func_809DDAA8_jp(Hanabi_Npc1* actor);
void func_809DDB00_jp(Hanabi_Npc1* actor);
void func_809DDC34_jp(Hanabi_Npc1* actor, Game_Play* game_play);
extern s32 D_809DE1C0_jp[];
void func_809DDCF4_jp(Hanabi_Npc1* actor, Game_Play* game_play);

extern void (*D_809DE180_jp[])(Hanabi_Npc1*);
extern s32 D_809DE190_jp[];
extern f32 D_FLT_809DE1A0_jp[];
extern u8 D_809DE1B0_jp[];
extern s16 D_809DE1D4_jp[][7];

#if 0
ActorProfile Hanabi_Npc1_Profile = {
    /* */ ACTOR_HANABI_NPC1,
    /* */ ACTOR_PART_NPC,
    /* */ 0,
    /* */ 0x0000,
    /* */ GAMEPLAY_KEEP,
    /* */ sizeof(Hanabi_Npc1),
    /* */ aHN1_actor_ct,
    /* */ aHN1_actor_dt,
    /* */ aHN1_actor_init,
    /* */ (void*)none_proc1,
    /* */ aHN1_actor_save,
};
#endif

void aHN1_actor_ct(Actor* thisx, Game_Play* game_play) {
    if (common_data.clip.unk_040->unk_BC(thisx, game_play) == 1) {
        Hanabi_Npc1* actor = (Hanabi_Npc1*)thisx;
        actor->schedule_proc = func_809DDFAC_jp;
        common_data.clip.unk_040->unk_C0(thisx, game_play, &D_809DE144_jp);
        actor->palActorIgnoreTimer = -1;
    }
}

void aHN1_actor_save(Actor* thisx, Game_Play* game_play) {
    common_data.clip.unk_040->unk_C8(thisx, game_play);
}

void aHN1_actor_dt(Actor* thisx, Game_Play* game_play) {
    common_data.clip.unk_040->unk_C4(thisx, game_play);
}

void aHN1_actor_init(Actor* thisx, Game_Play* game_play) {
    common_data.clip.unk_040->unk_CC(thisx, game_play);
}

void func_809DD954_jp(Hanabi_Npc1* actor, s32 action) {
    HanabiAnimInfo* info = &D_809DE160_jp[action];
    actor->sub_anim_type = info->sub_anim_type;
    common_data.clip.unk_040->animation_init_proc(&actor->actor, info->seq_idx, 0);
}

void func_809DD9A4_jp(Actor* thisx, Game_Play* game_play) {
    common_data.clip.unk_040->unk_D0(thisx, game_play);
}

void func_809DD9D0_jp(Hanabi_Npc1* actor) {
    actor->act_priority = 4;
    actor->act_idx = 18;
    actor->act_type = 2;
}

void func_809DD9F0_jp(Actor* thisx, Game_Play* game_play) {
    Hanabi_Npc1* actor = (Hanabi_Npc1*)thisx;
    if (actor->right_hand == NULL) {
        ToolActor* tool = common_data.clip.toolClip->aTOL_birth_proc(0x21, 3, (ToolActor*)thisx, game_play, -1, NULL);
        if (tool != NULL) {
            actor->right_hand = tool;
        }
    }
}

void func_809DDA54_jp(Hanabi_Npc1* actor) {
    if (actor->actor.shape.rot.y == actor->move_angle) {
        actor->step = 255;
    }
}

void func_809DDA74_jp(Hanabi_Npc1* actor) {
    if (actor->animation_state == 2) {
        if (actor->animation_timer == 0) {
            actor->step = 255;
        } else {
            actor->animation_timer--;
        }
    }
}

void func_809DDAA8_jp(Hanabi_Npc1* actor) {
    NpcAttention* attention = &common_data.clip.unk_040->attention;
    if (attention->type == 0) {
        actor->step = 255;
    } else if (actor->animation_state == 2) {
        if (actor->animation_timer == 0) {
            actor->step = 255;
        } else {
            actor->animation_timer--;
        }
    }
}

void func_809DDB00_jp(Hanabi_Npc1* actor) {
    func_809DDAA8_jp(actor);
    sAdo_OngenPos((s32)actor, actor->clap_sound, &actor->actor.world.pos);
}

extern void (*D_809DE180_jp[])(Hanabi_Npc1*);
extern s32 D_809DE190_jp[];
extern f32 D_FLT_809DE1A0_jp[];
extern u8 D_809DE1B0_jp[];

void func_809DD954_jp(Hanabi_Npc1* actor, s32 action);

void func_809DDB30_jp(Hanabi_Npc1* actor, s32 action) {
    actor->step = 0;
    actor->action = action;
    actor->action_proc = D_809DE180_jp[action];

    actor->animation_timer =
        D_809DE190_jp[action] +
        (s32)(fqrand() * D_FLT_809DE1A0_jp[action]);

    func_809DD954_jp(actor, action);

    switch (action) {
        case 3:
            actor->demo_flg = 0x137;
            break;

        case 2:
            actor->clap_sound =
                D_809DE1B0_jp[(s32)(fqrand() * 4.0f)];
            actor->demo_flg = 0x37;
            break;

        default:
            actor->demo_flg = 0x37;
            break;
    }
}

void func_809DDC20_jp(Hanabi_Npc1* actor, Game_Play* game_play) {
    actor->act_obj = 1;
}

void func_809DDC34_jp(Hanabi_Npc1* actor, Game_Play* game_play) {
    common_data.clip.unk_040->unk_10C(&actor->actor, actor->dst_x, actor->dst_z);
    actor->turn_step = 0x800;
    func_809DDB30_jp(actor, 0);
}

void func_809DDC9C_jp(Hanabi_Npc1* actor, Game_Play* game_play) {
    actor->action_proc(actor);
}

void func_809DDCC4_jp(Actor* thisx, Game_Play* game_play, s32 type) {
    D_809DE1B4_jp[type](thisx, game_play);
}

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/actors/ovl_Hanabi_Npc1/ac_hanabi_npc1/func_809DDCF4_jp.s")

void func_809DDD8C_jp(Hanabi_Npc1* actor, Game_Play* game_play) {
    actor->interrupt_flags = 0;
    actor->act_proc = func_809DDCC4_jp;
    func_809DD9D0_jp(actor);
}

void func_809DDDBC_jp(Actor* thisx, Game_Play* game_play, s32 type) {
    D_809DE1CC_jp[type](thisx, game_play);
}

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/actors/ovl_Hanabi_Npc1/ac_hanabi_npc1/func_809DDDEC_jp.s")

void func_809DDF34_jp(Actor* thisx, Game_Play* game_play) {
    if (!common_data.clip.unk_040->unk_110(thisx, game_play, -1, 1)) {
        common_data.clip.unk_040->unk_110(thisx, game_play, -1, 2);
    }
    func_809DD9F0_jp(thisx, game_play);
}

void func_809DDFAC_jp(Actor* thisx, Game_Play* game_play, s32 type) {
    D_809DE20C_jp[type](thisx, game_play);
}

void func_809DDFDC_jp(Actor* thisx) {
    Hanabi_Npc1* actor = (Hanabi_Npc1*)thisx;
    s32 looks = mNpc_GetNpcLooks(thisx);
    mDemo_Set_msg_num(D_809DE214_jp[looks] + (s32)(fqrand() * 3.0f) + actor->npc_idx * 3);
}

void func_809DE050_jp(Actor* thisx, Game_Play* game_play) {
    mDemo_Request(7, thisx, func_809DDFDC_jp);
}

s32 func_809DE084_jp(Actor* thisx, Game_Play* game_play) {
    mDemo_Set_ListenAble();
    return 1;
}

s32 func_809DE0B0_jp(Actor* thisx, Game_Play* game_play) {
    s32 ret = 0;
    if (!mDemo_Check(7, thisx)) {
        ret = 1;
    }
    return ret;
}

void func_809DE0F0_jp(Actor* thisx, Game_Play* game_play) {
    common_data.clip.unk_040->unk_E4(thisx, game_play);
}
