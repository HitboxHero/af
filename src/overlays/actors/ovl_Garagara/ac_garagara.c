#include "ac_garagara.h"
#include "m_actor_dlftbls.h"
#include "m_object.h"
#include "overlays/gamestates/ovl_play/m_play.h"

void Garagara_Actor_ct(Actor* thisx, Game_Play* game_play);
void Garagara_Actor_dt(Actor* thisx, Game_Play* game_play);
void Garagara_Actor_move_dummy(Actor* thisx, Game_Play* game_play);
void Garagara_Actor_draw_dummy(Actor* thisx, Game_Play* game_play);

#include "m_common_data.h"
#include "m_lib.h"
#include "m_malloc.h"
#include "audio.h"
#include "code_variables.h"

typedef void (*GaragaraBallMove)(GaragaraBall*, Game_Play*);
extern GaragaraBallMove D_80A864E4_jp[];
extern ActorFunc D_80A86504_jp[], D_80A864D4_jp[], D_80A864DC_jp[];
extern BaseSkeletonR D_6001244;
extern BaseAnimationR D_6000ED4;

void func_80A859B4_jp(GaragaraBall* ball);
void func_80A85AD0_jp(GaragaraBall* ball);
void func_80A85B68_jp(GaragaraBall* ball, Game_Play* play);
void func_80A85B78_jp(GaragaraBall* ball, Game_Play* play);
void func_80A85C60_jp(GaragaraBall* ball, Game_Play* play);
void func_80A85C70_jp(GaragaraBall* ball, Game_Play* play);
void func_80A85E00_jp(BaseSkeletonR* skel, BaseAnimationR* anim, SkeletonInfoR* kf, s_xyz* work, s_xyz* morph, f32 speed);
s32 func_80A85E80_jp(Actor* thisx, s16 status);
s32 func_80A85EBC_jp(s32 type);
s32 func_80A85F1C_jp(void);
void func_80A85F48_jp(Actor* thisx);
void func_80A85F74_jp(Actor* thisx, Game_Play* play);
void func_80A86074_jp(Actor* thisx, Game_Play* play);
void func_80A8624C_jp(Actor* thisx, Game_Play* play);
void func_80A8629C_jp(Actor* thisx, Game_Play* play);
void func_80A86300_jp(Actor* thisx, Game_Play* play);

#if 0
ActorProfile Garagara_Profile = {
    /* */ ACTOR_GARAGARA,
    /* */ ACTOR_PART_5,
    /* */ ACTOR_FLAG_10 | ACTOR_FLAG_20,
    /* */ 0x0000,
    /* */ GAMEPLAY_KEEP,
    /* */ sizeof(Garagara),
    /* */ Garagara_Actor_ct,
    /* */ Garagara_Actor_dt,
    /* */ Garagara_Actor_move_dummy,
    /* */ Garagara_Actor_draw_dummy,
    /* */ NULL,
};
#endif

/* GameCube aGRBL_make; native velocity constants and signed angle conversion. */
void func_80A85880_jp(
    const xyz_t* srcPos, GaragaraBall* ball,
    const xyz_t* pos, s32 type) {
    bzero(ball, sizeof(GaragaraBall));

    ball->pos = *pos;
    ball->old_pos = *pos;
    ball->type = type;
    ball->status = 1;
    ball->src_pos = *srcPos;

    ball->old_on_ground = FALSE;
    ball->on_ground = FALSE;
    ball->hit_wall = FALSE;
    ball->hit_wall_angle = 0;

    ball->vel_y = -0.3f - fqrand() * 0.2f;
    ball->acc_y = -0.3f;
    ball->max_vel_y = -2.0f;
    ball->vel_xz = fqrand() * 0.2f + 0.45f;
    ball->angle = 0x4000;
    ball->angle += (s16)(fqrand() * 4096.0f - 2048.0f);
}

/* GameCube aGRBL_bgCheck; native bounds and bounce angles. */
void func_80A859B4_jp(GaragaraBall* ball) {
    f32 groundY = ball->src_pos.y;
    f32 xMax = ball->src_pos.x + 20.0f;
    f32 xMin = ball->src_pos.x - 20.0f;
    f32 zMin = ball->src_pos.z - 7.0f;
    f32 zMax = ball->src_pos.z + 7.0f;

    ball->old_on_ground = ball->on_ground;
    ball->on_ground = FALSE;
    if (ball->pos.y - 2.0f < groundY) {
        ball->pos.y = groundY + 2.0f;
        ball->on_ground = TRUE;
    }

    ball->hit_wall = FALSE;
    if (xMax < ball->pos.x) {
        ball->pos.x = xMax;
        ball->hit_wall = TRUE;
        ball->hit_wall_angle = -0x4000;
    }
    if (ball->pos.x < xMin) {
        ball->pos.x = xMin;
        ball->hit_wall = TRUE;
        ball->hit_wall_angle = 0x4000;
    }
    if (zMax < ball->pos.z) {
        ball->pos.z = zMax;
        ball->hit_wall = TRUE;
        ball->hit_wall_angle = -0x8000;
    }
    if (ball->pos.z < zMin) {
        ball->pos.z = zMin;
        ball->hit_wall = TRUE;
        ball->hit_wall_angle = 0;
    }
}

void func_80A85AD0_jp(GaragaraBall* ball) {
    ball->vel_y += ball->acc_y;
    if (ball->vel_y < ball->max_vel_y) {
        ball->vel_y = ball->max_vel_y;
    }
    ball->pos.y += ball->vel_y;
    ball->pos.x += sin_s(ball->angle) * ball->vel_xz;
    ball->pos.z += cos_s(ball->angle) * ball->vel_xz;
}

void func_80A85B68_jp(GaragaraBall* ball, Game_Play* play) {

}

void func_80A85B78_jp(GaragaraBall* ball, Game_Play* play) {
    ball->status = 2;
    func_80A85AD0_jp(ball);
    func_80A859B4_jp(ball);
}

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/actors/ovl_Garagara/ac_garagara/func_80A85BAC_jp.s")

void func_80A85C60_jp(GaragaraBall* ball, Game_Play* play) {

}

void func_80A85C70_jp(GaragaraBall* ball, Game_Play* play) {
    D_80A864E4_jp[ball->status](ball, play);
    ball->old_pos = ball->pos;
}

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/actors/ovl_Garagara/ac_garagara/func_80A85CC0_jp.s")

/* GameCube aGRGR_AnimeCt; native segmented resource pointers. */
void func_80A85E00_jp(
    BaseSkeletonR* skel, BaseAnimationR* anim,
    SkeletonInfoR* kf, s_xyz* work,
    s_xyz* morph, f32 speed) {
    cKF_SkeletonInfo_R_ct(
        kf,
        Lib_SegmentedToVirtual(skel),
        Lib_SegmentedToVirtual(anim),
        work, morph);

    cKF_SkeletonInfo_R_init_standard_stop(
        kf, Lib_SegmentedToVirtual(anim), NULL);

    kf->frameControl.speed = speed;
    cKF_SkeletonInfo_R_play(kf);
}

s32 func_80A85E80_jp(Actor* thisx, s16 status) {
    Garagara* g = (Garagara*)thisx;
    if (status >= 0 && status < 2) {
        g->request_flag = TRUE;
        g->request_status = status;
        return TRUE;
    }
    g->status = 0;
    return FALSE;
}

s32 func_80A85EBC_jp(s32 type) {
    if (common_data.clip.garagaraClip != NULL) {
        Actor* actor = common_data.clip.garagaraClip->actor;
        if (actor != NULL) {
            func_80A85E80_jp(actor, 1);
            ((Garagara*)actor)->ball_type = type & 3;
            return TRUE;
        }
    }
    return FALSE;
}

s32 func_80A85F1C_jp(void) {
    if (common_data.clip.garagaraClip != NULL) {
        Garagara* g = (Garagara*)common_data.clip.garagaraClip->actor;
        g->ball.status = 0;
        return TRUE;
    }
    return FALSE;
}

void func_80A85F48_jp(Actor* thisx) {
    Garagara* g = (Garagara*)thisx;
    if (common_data.shop_status == 3) {
        g->mode = 1;
    } else {
        g->mode = 0;
    }
}

void func_80A85F74_jp(Actor* thisx, Game_Play* play) {
    Garagara* g = (Garagara*)thisx;
    g->clip.start = func_80A85EBC_jp;
    g->clip.delete_ball = func_80A85F1C_jp;
    g->clip.actor = thisx;
    common_data.clip.garagaraClip = &g->clip;
}

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/actors/ovl_Garagara/ac_garagara/func_80A85FA8_jp.s")

void func_80A86074_jp(Actor* thisx, Game_Play* play) {

}

void Garagara_Actor_ct(Actor* thisx, Game_Play* play) {
    Garagara* g = (Garagara*)thisx;
    func_80A85F48_jp(thisx);
    func_80A85F74_jp(thisx, play);
    D_80A86504_jp[g->mode & 1](thisx, play);
}

void Garagara_Actor_dt(Actor* thisx, Game_Play* play) {
    Garagara* g = (Garagara*)thisx;
    if (g->bank != NULL) {
        zelda_free(g->bank);
    }
    common_data.clip.garagaraClip = NULL;
}

void Garagara_Actor_draw_dummy(Actor* thisx UNUSED, Game_Play* game_play UNUSED) {
}

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/actors/ovl_Garagara/ac_garagara/func_80A8612C_jp.s")

void func_80A8624C_jp(Actor* thisx, Game_Play* play) {
    Garagara* g = (Garagara*)thisx;
    func_80A85E00_jp(&D_6001244, &D_6000ED4, &g->keyframe, g->work, g->morph, 0.0f);
}

void func_80A8629C_jp(Actor* thisx, Game_Play* play) {
    Garagara* g = (Garagara*)thisx;
    func_80A85E00_jp(&D_6001244, &D_6000ED4, &g->keyframe, g->work, g->morph, 1.0f);
    sAdo_OngenTrgStart(0x1051, &thisx->world.pos);
}

void func_80A86300_jp(Actor* thisx, Game_Play* play) {
    Garagara* g = (Garagara*)thisx;
    cKF_SkeletonInfo_R_play(&g->keyframe);
}

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/actors/ovl_Garagara/ac_garagara/func_80A8632C_jp.s")

void Garagara_Actor_move_dummy(Actor* thisx UNUSED, Game_Play* game_play UNUSED) {
}

void func_80A863CC_jp(Actor* thisx, Game_Play* play) {
    Garagara* g = (Garagara*)thisx;
    SegmentBaseAddress[6] = (uintptr_t)g->bank + 0x80000000U;
    if (g->bank != NULL) {
        func_80A85C70_jp(&g->ball, play);
        if (g->request_flag != 0) {
            D_80A864D4_jp[g->request_status](thisx, play);
            g->request_flag = 0;
            g->anime_frame = 0;
            g->status = g->request_status;
        }
        if (g->status >= 0 && g->status < 2) {
            D_80A864DC_jp[g->status](thisx, play);
            g->anime_frame++;
        } else {
            g->status = 0;
        }
    }
}
