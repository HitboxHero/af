#include "ac_gyoei.h"
#include "m_actor_dlftbls.h"
#include "m_object.h"
#include "overlays/gamestates/ovl_play/m_play.h"

void aGYO_actor_ct(Actor* thisx, Game_Play* game_play);
void aGYO_actor_dt(Actor* thisx, Game_Play* game_play);
void aGYO_actor_move(Actor* thisx, Game_Play* game_play);
void aGYO_actor_draw(Actor* thisx, Game_Play* game_play);

#include "m_common_data.h"
#include "m_malloc.h"
#include "m_lib.h"
#include "m_collision_bg.h"
extern Gyoei* D_80A5C540_jp;
extern u8 B_80A5CAF0_jp[], D_80A642F0_jp[];
extern u8 D_60061B0[];
extern void func_80A5B4B4_jp(void*,s32);
extern void func_80A5B3A8_jp(ObjectExchangeBank*),func_80A5BBAC_jp(GyoeiCtrl*,Game_Play*);
void aGYO_actor_dt(Actor* thisx,Game_Play* play);
u8* func_80A5B15C_jp(u8* dst);
s32 func_80A5B364_jp(void);
void func_80A5B440_jp(GyoeiCtrl* ctrl,Game_Play* play);
s32 func_80A5B474_jp(void);
s32 func_80A5B7C8_jp(void* init);
f32 func_80A5B808_jp(f32 radius,s16 type);
void func_80A5B844_jp(xyz_t* pos,f32 radius,s16 type);
void func_80A5B920_jp(xyz_t* pos,s16 type);
void func_80A5BADC_jp(void);
void func_80A5BB08_jp(GyoeiCtrl* ctrl);
void func_80A5BB70_jp(GyoeiCtrl* ctrl);
s32 func_80A5BC80_jp(void);
void aGYO_actor_move(Actor* thisx,Game_Play* play);

#if 0
ActorProfile Gyoei_Profile = {
    /* */ ACTOR_GYOEI,
    /* */ ACTOR_PART_7,
    /* */ ACTOR_FLAG_10 | ACTOR_FLAG_20,
    /* */ 0x0000,
    /* */ GAMEPLAY_KEEP,
    /* */ sizeof(Gyoei),
    /* */ aGYO_actor_ct,
    /* */ aGYO_actor_dt,
    /* */ aGYO_actor_move,
    /* */ aGYO_actor_draw,
    /* */ NULL,
};
#endif

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/actors/ovl_Gyoei/ac_gyoei/aGYO_actor_ct.s")

void aGYO_actor_dt(Actor* thisx,Game_Play* play) {
    GyoeiCtrl* ctrl = ((Gyoei*)thisx)->ctrl;
    s32 i;
    for (i = 0; i < 2; i++, ctrl++) {
        if (ctrl->overlay != NULL) {
            ctrl->overlay = NULL;
        }
    }
    func_80A5BADC_jp();
}

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/actors/ovl_Gyoei/ac_gyoei/func_80A5B04C_jp.s")

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/actors/ovl_Gyoei/ac_gyoei/func_80A5B0DC_jp.s")

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/actors/ovl_Gyoei/ac_gyoei/func_80A5B15C_jp.s")

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/actors/ovl_Gyoei/ac_gyoei/func_80A5B180_jp.s")

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/actors/ovl_Gyoei/ac_gyoei/func_80A5B238_jp.s")

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/actors/ovl_Gyoei/ac_gyoei/func_80A5B364_jp.s")

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/actors/ovl_Gyoei/ac_gyoei/func_80A5B3A8_jp.s")

void func_80A5B440_jp(GyoeiCtrl* ctrl,Game_Play* play) {
    ctrl->exist = 0;
    ctrl->fish_flags = 0;
    ClObjPipe_dt(play, &ctrl->collider);
}

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/actors/ovl_Gyoei/ac_gyoei/func_80A5B474_jp.s")

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/actors/ovl_Gyoei/ac_gyoei/func_80A5B4B4_jp.s")

s32 func_80A5B7C8_jp(void* init) {
    s32 idx = func_80A5B474_jp();
    if (idx >= 0) {
        func_80A5B4B4_jp(init, idx);
        return 1;
    }
    return 0;
}

f32 func_80A5B808_jp(f32 radius,s16 type) {
    f32 distance;
    if (type == 0) {
        distance = 150.0f;
    } else {
        distance = 30.0f;
    }
    return distance;
}

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/actors/ovl_Gyoei/ac_gyoei/func_80A5B844_jp.s")

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/actors/ovl_Gyoei/ac_gyoei/func_80A5B920_jp.s")

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/actors/ovl_Gyoei/ac_gyoei/func_80A5BA40_jp.s")

void func_80A5BADC_jp(void) {
    zelda_free(common_data.clip.unk_0A8);
    common_data.clip.unk_0A8=NULL;
}

void func_80A5BB08_jp(GyoeiCtrl* ctrl) {
    xyz_t_move(&ctrl->actor.prevPos,&ctrl->actor.world.pos);
    if (ctrl->timer <= 0) {
        ctrl->timer = 19;
    } else {
        ctrl->timer--;
    }
    chase_f(&ctrl->actor.speed,ctrl->target_speed,ctrl->acceleration);
    Actor_position_moveF(&ctrl->actor);
}

void func_80A5BB70_jp(GyoeiCtrl* ctrl) {
    mCoBG_BgCheckControll(NULL,&ctrl->actor,ctrl->radius,0.0f,0,0,1);
}

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/actors/ovl_Gyoei/ac_gyoei/func_80A5BBAC_jp.s")

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/actors/ovl_Gyoei/ac_gyoei/func_80A5BC80_jp.s")

void aGYO_actor_move(Actor* thisx,Game_Play* play) {
    GyoeiCtrl* ctrl = ((Gyoei*)thisx)->ctrl;
    s32 i;
    for (i = 0; i < 2; i++, ctrl++){
        if(ctrl->exist==1){
            ctrl->actor.flags &= ~0x1000000;
            if(ctrl->actor.flags&0x50){
                func_80A5BB08_jp(ctrl);
                func_80A5BB70_jp(ctrl);
                if(func_80A5BC80_jp())ctrl->fish_flags|=1;
                else ctrl->fish_flags&=~1;
                if (ctrl->fish_flags & 8) {
                    ctrl->fish_flags &= ~8;
                    ctrl->fish_flags |= 4;
                    func_80A5B3A8_jp(&play->objectExchangeBank);
                }
                ctrl->actor.update(&ctrl->actor,play);
            }
            func_80A5BBAC_jp(ctrl,play);
            if (ctrl->fish_flags & 0x20) {
                ctrl->fish_flags &= ~0x20;
                func_80A5B440_jp(ctrl, play);
            }
        }
    }
}

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/actors/ovl_Gyoei/ac_gyoei/func_80A5BE14_jp.s")

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/actors/ovl_Gyoei/ac_gyoei/func_80A5BED4_jp.s")

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/actors/ovl_Gyoei/ac_gyoei/func_80A5C234_jp.s")

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/actors/ovl_Gyoei/ac_gyoei/aGYO_actor_draw.s")
