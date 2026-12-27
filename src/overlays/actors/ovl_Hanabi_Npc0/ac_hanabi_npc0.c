#include "ac_hanabi_npc0.h"

/* Established GameCube role names, original native linker symbols. */
#define aHN0_revise_moveRange func_809DCEC0_jp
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

void func_80528514(Actor* thisx, Game_Play* game_play);
void func_805285d0(Actor* thisx, Game_Play* game_play);
void func_80528608(Actor* thisx, Game_Play* game_play);
void func_80528598(Actor* thisx, Game_Play* game_play);

typedef struct HanabiAnimInfo { s32 seq_idx; u8 sub_anim_type; } HanabiAnimInfo;
extern HanabiAnimInfo D_809DD6B0_jp[];
extern struct_809AEFA4 D_809DD694_jp;
void func_80528514(Actor* thisx, Game_Play* game_play);
void func_809DCCE4_jp(Hanabi_Npc0* actor, s32 action);
void func_809DCD34_jp(Actor* thisx, Game_Play* game_play);
void func_809DD63C_jp(Actor* thisx, Game_Play* game_play);
void func_80528598(Actor* thisx, Game_Play* game_play);
void func_805285d0(Actor* thisx, Game_Play* game_play);
void func_80528608(Actor* thisx, Game_Play* game_play);
void func_809DCD60_jp(Hanabi_Npc0* actor);
void func_809DCD80_jp(Actor* thisx, Game_Play* game_play);
void func_809DD0C0_jp(Hanabi_Npc0* actor);
void func_809DD1C8_jp(Hanabi_Npc0* actor, Game_Play* game_play);
void func_809DD200_jp(Hanabi_Npc0* actor, Game_Play* game_play);
extern ActorFunc D_809DD6DC_jp[];
void func_809DD228_jp(Actor* thisx, Game_Play* game_play, s32 type);
extern ActorFunc D_809DD6F0_jp[];
void func_809DD3DC_jp(Actor* thisx, Game_Play* game_play, s32 type);
extern ActorFunc D_809DD6F8_jp[];
void func_809DD514_jp(Actor* thisx, Game_Play* game_play, s32 type);
void func_809DD3A4_jp(Hanabi_Npc0* actor, Game_Play* game_play);
void func_809DD49C_jp(Actor* thisx, Game_Play* game_play);
extern s32 D_809DD700_jp[];
void func_809DD544_jp(Actor* thisx);
void func_809DD59C_jp(Actor* thisx, Game_Play* game_play);
s32 func_809DD5D0_jp(Actor* thisx, Game_Play* game_play);
s32 func_809DD5FC_jp(Actor* thisx, Game_Play* game_play);
s32 func_809DCDE4_jp(Actor* thisx, xyz_t* pos);
s32 func_809DCE34_jp(Actor* thisx, xyz_t* pos, s32* bx, s32* bz);
void func_809DCFFC_jp(Hanabi_Npc0* actor);
extern void aHN0_revise_moveRange(Hanabi_Npc0* actor);
void func_809DD048_jp(Hanabi_Npc0* actor);
void func_809DD0F4_jp(Hanabi_Npc0* actor, s32 action);
extern void (*D_809DD6D0_jp[])(Hanabi_Npc0*);
void func_809DD13C_jp(Hanabi_Npc0* actor, s32 action);
void func_809DD1DC_jp(Hanabi_Npc0* actor, Game_Play* game_play);
void func_809DD40C_jp(Hanabi_Npc0* actor, Game_Play* game_play);

extern f32 D_FLT_809DD6E8_jp[];

extern f32 D_FLT_809DD6C8_jp[2];

#if 0
ActorProfile Hanabi_Npc0_Profile = {
    /* */ ACTOR_HANABI_NPC0,
    /* */ ACTOR_PART_NPC,
    /* */ 0,
    /* */ 0x0000,
    /* */ GAMEPLAY_KEEP,
    /* */ sizeof(Hanabi_Npc0),
    /* */ func_80528514,
    /* */ func_805285d0,
    /* */ func_80528608,
    /* */ (void*)none_proc1,
    /* */ func_80528598,
};
#endif

void func_80528514(Actor* thisx, Game_Play* game_play) {
    if (common_data.clip.unk_040->unk_BC(thisx, game_play) == 1) {
        Hanabi_Npc0* actor = (Hanabi_Npc0*)thisx;
        actor->schedule_proc = func_809DD514_jp;
        common_data.clip.unk_040->unk_C0(thisx, game_play, &D_809DD694_jp);
    }
}

void func_80528598(Actor* thisx, Game_Play* game_play) {
    common_data.clip.unk_040->unk_C8(thisx, game_play);
}

void func_805285d0(Actor* thisx, Game_Play* game_play) {
    common_data.clip.unk_040->unk_C4(thisx, game_play);
}

void func_80528608(Actor* thisx, Game_Play* game_play) {
    common_data.clip.unk_040->unk_CC(thisx, game_play);
}

void func_809DCCE4_jp(Hanabi_Npc0* actor, s32 action) {
    HanabiAnimInfo* info = &D_809DD6B0_jp[action];
    actor->sub_anim_type = info->sub_anim_type;
    common_data.clip.unk_040->animation_init_proc(&actor->actor, info->seq_idx, 0);
}

void func_809DCD34_jp(Actor* thisx, Game_Play* game_play) {
    common_data.clip.unk_040->unk_D0(thisx, game_play);
}

void func_809DCD60_jp(Hanabi_Npc0* actor) {
    actor->act_priority = 4;
    actor->act_idx = 18;
    actor->act_type = 2;
}

void func_809DCD80_jp(Actor* thisx, Game_Play* game_play) {
    Hanabi_Npc0* actor = (Hanabi_Npc0*)thisx;
    if (actor->right_hand == NULL) {
        ToolActor* tool = common_data.clip.toolClip->aTOL_birth_proc(0x21, 3, (ToolActor*)thisx, game_play, -1, NULL);
        if (tool != NULL) {
            actor->right_hand = tool;
        }
    }
}

s32 func_809DCDE4_jp(Actor* thisx, xyz_t* pos) {
    f32 dx = thisx->home.pos.x - pos->x;
    f32 dz = thisx->home.pos.z - pos->z;
    s32 ret = 0;
    if (dx * dx + dz * dz > 10000.0f) ret = 1;
    return ret;
}

s32 func_809DCE34_jp(Actor* thisx, xyz_t* pos, s32* bx, s32* bz) {
    s32 ret = 0;
    mFI_Wpos2BlockNum(bx, bz, *pos);
    if (thisx->blockX != *bx || thisx->blockZ != *bz) ret = 1;
    return ret;
}

void aHN0_revise_moveRange(Hanabi_Npc0* actor) {
    s32 flags = 0;

    if (func_809DCDE4_jp(&actor->actor, &actor->actor.world.pos) == TRUE) {
        s16 angle = search_position_angleY(
            &actor->actor.home.pos, &actor->actor.world.pos);

        actor->actor.world.pos.x =
            sin_s(angle) * 100.0f + actor->actor.home.pos.x;
        actor->actor.world.pos.z =
            cos_s(angle) * 100.0f + actor->actor.home.pos.z;
        flags = 3;
    } else {
        s32 bx;
        s32 bz;

        if (func_809DCE34_jp(&actor->actor, &actor->actor.world.pos,
                             &bx, &bz) == TRUE) {
            f32 x;
            f32 z;

            mFI_BkNum2WposXZ(&x, &z, actor->actor.blockX, actor->actor.blockZ);

            if (bx != actor->actor.blockX) {
                s32 idx = actor->actor.blockX < bx;
                actor->actor.world.pos.x = D_FLT_809DD6C8_jp[idx] + x;
            }

            if (bz != actor->actor.blockZ) {
                s32 idx = actor->actor.blockZ < bz;
                actor->actor.world.pos.z = D_FLT_809DD6C8_jp[idx] + z;
            }

            flags = 3;
        }
    }

    actor->move_flag |= flags;
}

void func_809DCFFC_jp(Hanabi_Npc0* actor) {
    if (chase_angle(&actor->actor.shape.rot.y, actor->move_angle, 0x800) == 1) {
        actor->next_action = 1;
        actor->step = 255;
    }
    actor->actor.world.rot.y = actor->actor.shape.rot.y;
}

void func_809DD048_jp(Hanabi_Npc0* actor) {
    aHN0_revise_moveRange(actor);
    if (actor->move_flag != 0) {
        actor->step = 255;
    } else if (actor->move_timer >= 31) {
        actor->step = 255;
    }
    chase_angle(&actor->actor.shape.rot.y, actor->move_angle, 0x400);
    actor->actor.world.rot.y = actor->actor.shape.rot.y;
}

void func_809DD0C0_jp(Hanabi_Npc0* actor) {
    if (actor->animation_state == 2) {
        if (actor->animation_timer == 0) {
            actor->step = 255;
        } else {
            actor->animation_timer--;
        }
    }
}

void func_809DD0F4_jp(Hanabi_Npc0* actor, s32 action) {
    if (action == 1) {
        actor->accel = 0.1f;
        actor->decel = 0.1f;
        actor->max_speed = 1.0f;
    } else {
        actor->actor.speed = 0.0f;
        actor->max_speed = 0.0f;
        actor->accel = 0.0f;
        actor->decel = 0.0f;
    }
}

/* GameCube aHN0_setupAction; preserve native N64 constants and flow. */
void func_809DD13C_jp(Hanabi_Npc0* actor, s32 action) {
    actor->step = 0;
    actor->action = action;
    actor->action_proc = D_809DD6D0_jp[action];

    func_809DCCE4_jp(actor, action);
    func_809DD0F4_jp(actor, action);

    if (action == 2) {
        actor->move_angle = actor->default_angle;
        actor->turn_step = 0x800;
        actor->demo_flg = 0x103;
    } else {
        actor->demo_flg = 3;
    }
}

void func_809DD1C8_jp(Hanabi_Npc0* actor, Game_Play* game_play) {
    actor->act_obj = 1;
}

void func_809DD1DC_jp(Hanabi_Npc0* actor, Game_Play* game_play) {
    func_809DD13C_jp(actor, 1);
}

void func_809DD200_jp(Hanabi_Npc0* actor, Game_Play* game_play) {
    actor->action_proc(actor);
}

void func_809DD228_jp(Actor* thisx, Game_Play* game_play, s32 type) {
    D_809DD6DC_jp[type](thisx, game_play);
}

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/actors/ovl_Hanabi_Npc0/ac_hanabi_npc0/func_809DD258_jp.s")

void func_809DD3A4_jp(Hanabi_Npc0* actor, Game_Play* game_play) {
    actor->demo_flg = 3;
    actor->interrupt_flags = 0;
    actor->act_proc = func_809DD228_jp;
    func_809DCD60_jp(actor);
}

void func_809DD3DC_jp(Actor* thisx, Game_Play* game_play, s32 type) {
    D_809DD6F0_jp[type](thisx, game_play);
}

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/actors/ovl_Hanabi_Npc0/ac_hanabi_npc0/func_809DD40C_jp.s")

void func_809DD49C_jp(Actor* thisx, Game_Play* game_play) {
    if (!common_data.clip.unk_040->unk_110(thisx, game_play, -1, 1)) {
        common_data.clip.unk_040->unk_110(thisx, game_play, -1, 2);
    }
    func_809DCD80_jp(thisx, game_play);
}

void func_809DD514_jp(Actor* thisx, Game_Play* game_play, s32 type) {
    D_809DD6F8_jp[type](thisx, game_play);
}

void func_809DD544_jp(Actor* thisx) {
    s32 looks = mNpc_GetNpcLooks(thisx);
    mDemo_Set_msg_num(D_809DD700_jp[looks] + (s32)(fqrand() * 3.0f));
}

void func_809DD59C_jp(Actor* thisx, Game_Play* game_play) {
    mDemo_Request(7, thisx, func_809DD544_jp);
}

s32 func_809DD5D0_jp(Actor* thisx, Game_Play* game_play) {
    mDemo_Set_ListenAble();
    return 1;
}

s32 func_809DD5FC_jp(Actor* thisx, Game_Play* game_play) {
    s32 ret = 0;
    if (!mDemo_Check(7, thisx)) {
        ret = 1;
    }
    return ret;
}

void func_809DD63C_jp(Actor* thisx, Game_Play* game_play) {
    common_data.clip.unk_040->unk_E4(thisx, game_play);
}
