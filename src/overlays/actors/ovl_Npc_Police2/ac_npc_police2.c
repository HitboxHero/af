#include "ac_npc_police2.h"
#include "m_lib.h"
#include "m_actor_dlftbls.h"
#include "m_object.h"
#include "overlays/gamestates/ovl_play/m_play.h"

void aPOL2_actor_ct(Actor* thisx, Game_Play* game_play);
void aPOL2_actor_dt(Actor* thisx, Game_Play* game_play);
void aPOL2_actor_init(Actor* thisx, Game_Play* game_play);
void aPOL2_actor_save(Actor* thisx, Game_Play* game_play);

#include "m_common_data.h"
#include "m_demo.h"
#include "m_event.h"
#include "m_msg_main.h"
#include "m_choice_main.h"
#include "m_player_lib.h"
#include "m_collision_bg.h"
#include "m_land.h"
#include "m_field_info.h"
#include "m_item_name.h"
#include "6B3DC0.h"
#include "m_police_box.h"
#include "unknown_structs.h"
#include "libc64/qrand.h"

extern s32 func_800B6170_jp(void);
extern struct_809AEFA4 D_809C3194_jp;
extern s32 D_809C31B0_jp[];
extern f32 D_FLT_809C31D4_jp[], D_FLT_809C31E4_jp[];
extern void (*D_809C3204_jp[])(Npc_Police2*);
extern Npc_Police2ActionFunc D_809C3228_jp[];
extern s32 func_809C2568_jp(Npc_Police2*, Game_Play*);
extern void func_809C2994_jp(Npc_Police2*, Game_Play*);
void aPOL2_actor_ct(Actor* thisx, Game_Play* game_play);
void aPOL2_actor_dt(Actor* thisx, Game_Play* game_play);
void aPOL2_actor_init(Actor* thisx, Game_Play* game_play);
void aPOL2_actor_save(Actor* thisx, Game_Play* game_play);
void func_809C3144_jp(Actor* thisx, Game_Play* game_play);
void func_809C2080_jp(Actor* thisx);
void func_809C20BC_jp(Npc_Police2* actor, s32 action);
void func_809C20FC_jp(Npc_Police2* actor);
void func_809C211C_jp(Npc_Police2* actor);
void func_809C2148_jp(Npc_Police2* actor);
u8 func_809C2174_jp(xyz_t pos);
u8 func_809C2230_jp(s32 dx, s32 dz, s32 sx, s32 sz);
u8 func_809C22D8_jp(u8 dst, u8 src);
u8 func_809C23E4_jp(u8 dst, u8 src);
u8 func_809C24FC_jp(u8 dst, u8 src);
void func_809C2690_jp(Npc_Police2* actor, Game_Play* game_play);
void func_809C2720_jp(Npc_Police2* actor, Game_Play* game_play);
void func_809C2810_jp(Npc_Police2* actor, Actor* player);
void func_809C288C_jp(Npc_Police2* actor);
void func_809C289C_jp(Actor* thisx);
void func_809C28F8_jp(Actor* thisx);
void func_809C2940_jp(Actor* thisx);
void func_809C2C30_jp(Npc_Police2* actor, Game_Play* game_play);
void func_809C2C94_jp(Npc_Police2* actor, Game_Play* game_play);
void func_809C2CF8_jp(Npc_Police2* actor, Game_Play* game_play);
void func_809C2D5C_jp(Npc_Police2* actor, Game_Play* game_play);
void func_809C2DC0_jp(Npc_Police2* actor, Game_Play* game_play);
void func_809C2FD4_jp(Npc_Police2* actor, Game_Play* game_play);
void func_809C3020_jp(Npc_Police2* actor, s32 action);
void func_809C3050_jp(Npc_Police2* actor, s32 action);
extern void func_809C2A74_jp(Game_Play*, Actor*);
void func_809C3098_jp(Npc_Police2* actor, Game_Play* game_play);

#include "m_bgm.h"
extern void func_8009D1A8_jp(Actor*);
extern void func_800B60E0_jp(u16*);

#if 0
ActorProfile Npc_Police2_Profile = {
    /* */ ACTOR_NPC_POLICE2,
    /* */ ACTOR_PART_NPC,
    /* */ 0,
    /* */ 0xD010,
    /* */ GAMEPLAY_KEEP,
    /* */ sizeof(Npc_Police2),
    /* */ aPOL2_actor_ct,
    /* */ aPOL2_actor_dt,
    /* */ aPOL2_actor_init,
    /* */ (void*)none_proc1,
    /* */ aPOL2_actor_save,
};
#endif

void aPOL2_actor_ct(Actor* thisx, Game_Play* game_play) {
    Npc_Police2* actor = (Npc_Police2*)thisx;
    s32 action;
    common_data.clip.unk_040->unk_C0(thisx, game_play, &D_809C3194_jp);
    actor->hide_flag = 0;
    actor->item_idx = -1;
    thisx->shape.drawShadow = 1;
    thisx->colStatus.mass = 50;
    actor->morph_counter = 0.0f;
    if (common_data.doorData.fgName == 0xFFFF) {
        actor->melody=0;
        action=1;
    } else action=0;
    func_809C3050_jp(actor, action);
}

void aPOL2_actor_save(Actor* thisx, Game_Play* game_play) {
    common_data.clip.unk_040->unk_C8(thisx, game_play);
}

void aPOL2_actor_dt(Actor* thisx, Game_Play* game_play) {
    common_data.clip.unk_040->unk_C4(thisx, game_play);
}

void aPOL2_actor_init(Actor* thisx, Game_Play* game_play) {
    common_data.clip.unk_040->unk_CC(thisx, game_play);
}

void func_809C2080_jp(Actor* thisx) {
    mCoBG_BgCheckControll(NULL, thisx, 8.0f, 0.0f, 1, 0, 0);
}

void func_809C20BC_jp(Npc_Police2* actor, s32 action) {
    ((void (*)(Actor*, s32, s32))common_data.clip.unk_040->unk_104)(&actor->actor, D_809C31B0_jp[action], 0);
}

void func_809C20FC_jp(Npc_Police2* actor) {
    f32 zero = 0.0f;
    actor->actor.speed = zero;
    actor->max_speed = zero;
    actor->accel = zero;
    actor->decel = zero;
}

void func_809C211C_jp(Npc_Police2* actor) {
    actor->max_speed = 1.0f;
    actor->accel = 0.1f;
    actor->decel = 0.2f;
}

void func_809C2148_jp(Npc_Police2* actor) {
    actor->max_speed = 4.0f;
    actor->accel = 0.4f;
    actor->decel = 0.8f;
}

u8 func_809C2174_jp(xyz_t pos) {
    s32 ux,uz,zone;
    mFI_Wpos2UtNum(&ux, &uz, pos);
    if (uz < 2) uz = 2; else if (uz > 6) uz = 6;
    zone = uz * 4 - 8;
    if (ux >= 8) zone += 3; else if (ux >= 5) zone += 2; else if (ux >= 2) zone += 1;
    return zone;
}

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/actors/ovl_Npc_Police2/ac_npc_police2/func_809C2230_jp.s")

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/actors/ovl_Npc_Police2/ac_npc_police2/func_809C22D8_jp.s")

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/actors/ovl_Npc_Police2/ac_npc_police2/func_809C23E4_jp.s")

u8 func_809C24FC_jp(u8 dst, u8 src) {
    u8 ret;
    s32 z = src/4;
    if (z == 1 || z == 3) ret = func_809C22D8_jp(dst, src);
    else ret = func_809C23E4_jp(dst, src);
    return ret;
}

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/actors/ovl_Npc_Police2/ac_npc_police2/func_809C2568_jp.s")


void func_809C2690_jp(Npc_Police2* actor, Game_Play* play) {
    if (get_player_actor_withoutCheck(play) != NULL) {
        s16 angle = (s16)(actor->actor.shape.rot.y - actor->player_angle);
        if ((angle >= 0 ? angle : -angle) > 0x4000) {
            func_809C3050_jp(actor, 6);
        } else {
            chase_angle(&actor->actor.shape.rot.y, actor->player_angle, 0x800);
            actor->actor.world.rot.y = actor->actor.shape.rot.y;
        }
    }
}

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/actors/ovl_Npc_Police2/ac_npc_police2/func_809C2720_jp.s")

void func_809C2810_jp(Npc_Police2* actor, Actor* player) {
    actor->cur_zone = func_809C2174_jp(actor->actor.world.pos);
    if (player != NULL) actor->player_zone = func_809C2174_jp(player->world.pos);
}

void func_809C288C_jp(Npc_Police2* actor) {
    actor->player_angle = actor->actor.yawTowardsPlayer;
}

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/actors/ovl_Npc_Police2/ac_npc_police2/func_809C289C_jp.s")

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/actors/ovl_Npc_Police2/ac_npc_police2/func_809C28F8_jp.s")

void func_809C2940_jp(Actor* thisx) {
    s32 msg;
    if (!func_800B6170_jp()) { if (!((Npc_Police2*)thisx)->greeted) msg=0x786; else msg=0x787; }
    else msg=0x77D;
    mDemo_Set_msg_num(msg);
}

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/actors/ovl_Npc_Police2/ac_npc_police2/func_809C2994_jp.s")

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/actors/ovl_Npc_Police2/ac_npc_police2/func_809C2A74_jp.s")

void func_809C2AD8_jp(Npc_Police2* actor, Game_Play* game_play) {
    func_809C2994_jp(actor, game_play);
    if (mDemo_Check(8, &actor->actor) == 1) {
        if (!mDemo_Check_ListenAble()) {
            if (chase_angle(&actor->actor.shape.rot.y, actor->player_angle, 0x800) == 1) {
                func_8009D1A8_jp(&actor->actor);
                actor->melody = 0;
                mDemo_Set_ListenAble();
                func_809C3050_jp(actor, actor->action == 0 ? 8 : 7);
            }
            actor->actor.world.rot.y = actor->actor.shape.rot.y;
        }
    } else if (mDemo_Check(7, &actor->actor) == 1) {
        if (!mDemo_Check_ListenAble()) {
            if (chase_angle(&actor->actor.shape.rot.y, actor->player_angle, 0x800) == 1) {
                func_8009D1A8_jp(&actor->actor);
                mDemo_Set_ListenAble();
                func_809C3050_jp(actor, 8);
            }
            actor->actor.world.rot.y = actor->actor.shape.rot.y;
        }
    } else if (actor->action != 0) {
        s32 action = func_809C2568_jp(actor, game_play);
        if (action != actor->action) func_809C3050_jp(actor, action);
        else func_809C2690_jp(actor, game_play);
    }
}

void func_809C2C30_jp(Npc_Police2* actor, Game_Play* game_play) {
    s32 action = func_809C2568_jp(actor, game_play);
    func_809C2994_jp(actor, game_play);
    if (action != actor->action) func_809C3050_jp(actor, action);
    else func_809C2690_jp(actor, game_play);
}

void func_809C2C94_jp(Npc_Police2* actor, Game_Play* game_play) {
    s32 action = func_809C2568_jp(actor, game_play);
    func_809C2994_jp(actor, game_play);
    if (action != actor->action) func_809C3050_jp(actor, action);
    else func_809C2720_jp(actor, game_play);
}

void func_809C2CF8_jp(Npc_Police2* actor, Game_Play* game_play) {
    s32 action = func_809C2568_jp(actor, game_play);
    func_809C2994_jp(actor, game_play);
    if (action != actor->action) func_809C3050_jp(actor, action);
    else func_809C2690_jp(actor, game_play);
}

void func_809C2D5C_jp(Npc_Police2* actor, Game_Play* game_play) {
    s32 action = func_809C2568_jp(actor, game_play);
    func_809C2994_jp(actor, game_play);
    if (action != actor->action) func_809C3050_jp(actor, action);
    else func_809C2720_jp(actor, game_play);
}

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/actors/ovl_Npc_Police2/ac_npc_police2/func_809C2DC0_jp.s")

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/actors/ovl_Npc_Police2/ac_npc_police2/func_809C2E54_jp.s")

void func_809C2FD4_jp(Npc_Police2* actor, Game_Play* game_play) {
    if (!mDemo_Check(8,&actor->actor) && !mDemo_Check(7,&actor->actor)) func_809C3050_jp(actor,1);
}

void func_809C3020_jp(Npc_Police2* actor, s32 action) {
    D_809C3204_jp[action](actor);
}

void func_809C3050_jp(Npc_Police2* actor, s32 action) {
    actor->action = action;
    actor->action_proc = D_809C3228_jp[action];
    func_809C3020_jp(actor, action);
    func_809C20BC_jp(actor, action);
}

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/actors/ovl_Npc_Police2/ac_npc_police2/func_809C3098_jp.s")

void func_809C3144_jp(Actor* thisx, Game_Play* game_play) {
    common_data.clip.unk_040->unk_E4(thisx, game_play);
}
