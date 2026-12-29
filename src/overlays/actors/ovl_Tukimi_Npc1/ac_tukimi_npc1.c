#include "ac_tukimi_npc1.h"
#include "libc64/qrand.h"
#include "m_npc.h"
#include "m_lib.h"
#include "m_actor_dlftbls.h"
#include "m_object.h"
#include "overlays/gamestates/ovl_play/m_play.h"

#include "m_common_data.h"
#include "m_demo.h"
#include "m_field_info.h"
#include "m_msg_main.h"

void aTM1_actor_ct(Actor* thisx, Game_Play* game_play);
void aTM1_actor_dt(Actor* thisx, Game_Play* game_play);
void aTM1_actor_init(Actor* thisx, Game_Play* game_play);
void aTM1_actor_save(Actor* thisx, Game_Play* game_play);

extern struct struct_809AEFA4 D_809E0984_jp;
extern u32 D_809E09A0_jp[];
extern Tukimi_Npc1ActionFunc D_809E09A8_jp[], D_809E09B4_jp[], D_809E0A04_jp[];
extern s16 D_809E09BC_jp[][7];

void func_809E06D4_jp(Tukimi_Npc1* npc, Game_Play* play, s32 idx);
void func_809E0704_jp(Actor* thisx);
void func_809E0820_jp(Actor* thisx);

#if 0
ActorProfile Tukimi_Npc1_Profile = {
    /* */ ACTOR_TUKIMI_NPC1,
    /* */ ACTOR_PART_NPC,
    /* */ 0,
    /* */ 0x0000,
    /* */ GAMEPLAY_KEEP,
    /* */ sizeof(Tukimi_Npc1),
    /* */ aTM1_actor_ct,
    /* */ aTM1_actor_dt,
    /* */ aTM1_actor_init,
    /* */ (void*)none_proc1,
    /* */ aTM1_actor_save,
};
#endif

void aTM1_actor_ct(Actor* thisx, Game_Play* play) {
    Tukimi_Npc1* npc = (Tukimi_Npc1*)thisx;
    if (common_data.clip.unk_040->unk_BC(thisx, play) == TRUE) {
        npc->schedule_proc = func_809E06D4_jp;
        common_data.clip.unk_040->unk_C0(thisx, play, &D_809E0984_jp);
    }
}

void aTM1_actor_save(Actor* thisx, Game_Play* play) {
    common_data.clip.unk_040->unk_C8(thisx, play);
}

void aTM1_actor_dt(Actor* thisx, Game_Play* play) {
    common_data.clip.unk_040->unk_C4(thisx, play);
}

void aTM1_actor_init(Actor* thisx, Game_Play* play) {
    common_data.clip.unk_040->unk_CC(thisx, play);
}

void func_809E0304_jp(Actor* thisx, s32 idx) {
    common_data.clip.unk_040->animation_init_proc(thisx, D_809E09A0_jp[idx], 0);
}

void func_809E0344_jp(Actor* thisx, Game_Play* play) {
    common_data.clip.unk_040->unk_D0(thisx, play);
}

void func_809E0370_jp(Tukimi_Npc1* npc) {
    npc->request_priority = 4;
    npc->request_idx = 0x12;
    npc->request_type = 2;
}

void func_809E0390_jp(Tukimi_Npc1* npc, Game_Play* play) {
    npc->action_obj = 1;
}

void func_809E03A4_jp(Tukimi_Npc1* npc, Game_Play* play) {
    s32 idx;
    if (npc->event_idx == 4) {
        idx = 1;
    } else {
        idx = 0;
    }
    npc->action_step = 0;
    func_809E0304_jp(&npc->actor, idx);
}

void func_809E03E4_jp(Tukimi_Npc1* npc, Game_Play* play, s32 idx) {
    D_809E09A8_jp[idx](npc, play);
}

void func_809E0414_jp(Tukimi_Npc1* npc, Game_Play* play) {
    if (npc->action_step == 0xFF) {
        if (npc->action_idx == 0x12) {
            s32 idx;
            if (npc->event_idx == 4) {
                idx = 1;
            } else {
                idx = 0;
            }
            npc->action_step = 0;
            func_809E0304_jp(&npc->actor, idx);
        }
        npc->demo_flags = 0x137;
        func_809E0370_jp(npc);
    }
}

void func_809E0488_jp(Tukimi_Npc1* npc, Game_Play* play) {
    npc->interrupt_flags = 0;
    npc->action_proc = func_809E03E4_jp;
    func_809E0370_jp(npc);
}

void func_809E04B8_jp(Tukimi_Npc1* npc, Game_Play* play, s32 idx) {
    D_809E09B4_jp[idx](npc, play);
}

void func_809E04E8_jp(Tukimi_Npc1* npc, Game_Play* play) {
    s32 pule, event;
    s16 angle;
    npc->think_proc = func_809E04B8_jp;
    npc->demo_flags = 0x137;
    npc->collision_kind = 0;
    npc->hide_request = 0;
    npc->pal_actor_ignore_timer = -1;
    if (npc->actor.fgName == 0xD043) {
        npc->talk_turn = 2;
        npc->default_animation = 0x4C;
    } else {
        npc->talk_turn = 1;
        npc->default_animation = 0x4E;
    }
    npc->actor.colStatus.mass = 0xFE;
    pule = mFI_GetPuleIdx();
    event = npc->actor.fgName - 0xD03F;
    angle = D_809E09BC_jp[event][pule];
    npc->event_idx = event;
    npc->actor.shape.rot.y = angle;
    npc->actor.world.rot.y = angle;
    npc->movement_angle = angle;
    common_data.clip.unk_040->unk_110(&npc->actor, play, 8, 0);
}

void func_809E05CC_jp(Tukimi_Npc1* npc, Game_Play* game_play) {
    Actor* thisx = &npc->actor;
    Game_Play* play = game_play;
    xyz_t* head_pos;
    s16 yRot;

    if (!common_data.clip.unk_040->unk_110(thisx, play, -1, 1)) {
        common_data.clip.unk_040->unk_110(thisx, play, -1, 2);
    }
    if (npc->event_idx != 4 && npc->action_idx == 18) {
        yRot = thisx->shape.rot.y;
        head_pos = &npc->head_pos;
        head_pos->x = sin_s(yRot) * 40.0f + thisx->eye.pos.x;
        head_pos->y = thisx->eye.pos.y + 30.0f;
        head_pos->z = cos_s(yRot) * 40.0f + thisx->eye.pos.z;
        npc->head_priority = 3;
        npc->head_type = 2;
    }
}

void func_809E06D4_jp(Tukimi_Npc1* npc, Game_Play* play, s32 idx) {
    D_809E0A04_jp[idx](npc, play);
}

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/actors/ovl_Tukimi_Npc1/ac_tukimi_npc1/func_809E0704_jp.s")

extern s32 D_809E0A24_jp[];
void func_809E0820_jp(Actor* thisx) {
    s32 looks = mNpc_GetNpcLooks(thisx);
    mDemo_Set_msg_num(D_809E0A24_jp[looks] + (s32)(fqrand() * 3.0f));
}

void func_809E0878_jp(Actor* thisx, Game_Play* play) {
    mDemo_Request(7, thisx, thisx->fgName == 0xD043 ? func_809E0820_jp : func_809E0704_jp);
}

s32 func_809E08C4_jp(Actor* thisx, Game_Play* play) {
    mDemo_Set_ListenAble();
    return TRUE;
}

s32 func_809E08F0_jp(Actor* thisx, Game_Play* play) {
    s32 result = FALSE;
    if (!mDemo_Check(7, thisx)) {
        result = TRUE;
    }
    return result;
}

void func_809E0930_jp(Actor* thisx, Game_Play* play) {
    common_data.clip.unk_040->unk_E4(thisx, play);
}
