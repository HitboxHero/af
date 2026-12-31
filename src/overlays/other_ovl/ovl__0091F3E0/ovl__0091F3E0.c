#include "global.h"
#include "sys_matrix.h"
#include "m_rcp.h"
#include "evw_anime.h"
#include "ef_effect_overlay.h"
#include "m_lib.h"
#include "m_random_field.h"
extern xyz_t D_80A58038_jp;
extern xyz_t D_80A58044_jp;
extern xyz_t D_80A58050_jp;


s32 func_80A57940_jp(xyz_t* center_pos);
xyz_t func_80A57A20_jp(xyz_t center_pos);

/* GameCube equivalent: eNight13Moon_GetPoolBlockCenter. Native data and timing retained. */
s32 func_80A57940_jp(xyz_t* center_pos) {
    xyz_t base = D_80A58038_jp;
    s32 bx = 0;
    s32 bz = 0;

    *center_pos = base;

    if (mFI_BlockKind2BkNum(&bx, &bz, mRF_BLOCKKIND_POOL) &&
        mFI_BkNum2WposXZ(&base.x, &base.z, bx, bz)) {
        center_pos->x = base.x + 320.0f;
        center_pos->z = base.z + 320.0f;
        center_pos->y = func_80089114_jp(bx, bz) + 19.0f;
        return TRUE;
    }

    return FALSE;
}

/* GameCube equivalent: eNight13Moon_GetNowMoonPos. Native data and timing retained. */
xyz_t func_80A57A20_jp(xyz_t center_pos) {
    f32 right_x = center_pos.x + 100.0f;
    lbRTC_time_c rtc_time = common_data.time.rtcTime;
    xyz_t pos = D_80A58044_jp;

    if (rtc_time.hour >= 18 && rtc_time.hour < 21) {
        f32 sec = (rtc_time.min * 60.0f + rtc_time.sec)
                  * (1.0f / 54.0f);

        pos.x = right_x
                - (rtc_time.hour - 18) * 66.666666f;
        pos.x -= sec;
    } else if (rtc_time.hour < 18) {
        pos.x = right_x;
    } else {
        pos.x = center_pos.x - 100.0f;
    }

    pos.z = center_pos.z;
    pos.y = center_pos.y;
    return pos;
}

/* GameCube equivalent: eNight13Moon_init. Native data and timing retained. */
void func_80A57B94_jp(xyz_t pos, s32 prio, s16 angle,
                      Game_Play* play, u16 item_name,
                      s16 arg0, s16 arg1) {
    EC->make(0x41, pos, NULL, play, NULL,
             item_name, prio, 0, 0);
}

/* GameCube equivalent: eNight13Moon_ct. Native data and timing retained. */
void func_80A57C1C_jp(EffectInstance* effect,
                      Game_Play* play, void* ct_arg) {
    xyz_t pos = D_80A58050_jp;

    effect->specific[3] = 0;
    effect->specific[0] = 0;
    effect->specific[1] = 0;
    effect->specific[2] = 0;

    effect->offset.x = 0.0f;
    effect->offset.y = 0.0f;
    effect->offset.z = 0.0f;

    if (func_80A57940_jp(&pos)) {
        effect->timer = 10000;
        effect->specific[3] = 1;
    } else {
        effect->timer = 0;
    }

    effect->acceleration = pos;
    effect->position =
        func_80A57A20_jp(effect->acceleration);
}

/* GameCube equivalent: eNight13Moon_mv. Native data and timing retained. */
void func_80A57CF0_jp(EffectInstance* effect,
                      Game_Play* play) {
    f32 sin = sin_s(effect->specific[2]);

    if (effect->specific[3] == 0 &&
        effect->timer == 0) {
        xyz_t pos;

        if (func_80A57940_jp(&pos)) {
            effect->specific[3] = 1;
            effect->acceleration = pos;
        }
    }

    effect->specific[0] += 300;
    effect->specific[1] -= 200;
    effect->specific[2] += 512;

    EC->set_continious_env_proc(effect, 10000, 10000);

    effect->position =
        func_80A57A20_jp(effect->acceleration);

    effect->offset.x = 1.5f * sin;
    effect->offset.z = -1.5f * sin;
}

extern EvwAnimeData D_600B370;
extern u8 D_600B3B8[];
/* GameCube counterpart: eNight13Moon_dw; original N64 time gate retained. */
void func_80A57E00_jp(EffectInstance* effect, Game* game) {
    Game_Play* play = (Game_Play*)game;
    s32 nowSec = common_data.time.nowSec;

    if ((EC->lookat(effect->position) && nowSec >= 0xFD25 && nowSec < 0x12755) ||
        effect->state == 2) {
        s16 angle0 = effect->specific[0];
        s16 angle1 = effect->specific[1];

        OPEN_DISPS(game->gfxCtx);
        _texture_z_light_fog_prim_xlu(game->gfxCtx);
        Matrix_translate(effect->position.x + effect->offset.x, effect->position.y + effect->offset.y,
            effect->position.z + effect->offset.z, MTXMODE_NEW);
        Matrix_RotateY(-angle0, MTXMODE_APPLY);
        Matrix_scale(1.075f, 1.0f, 1.0f, MTXMODE_APPLY);
        Matrix_RotateY(angle0, MTXMODE_APPLY);
        Matrix_RotateY(-angle1, MTXMODE_APPLY);
        Matrix_scale(1.0f, 1.0f, 1.075f, MTXMODE_APPLY);
        Matrix_RotateY(angle1, MTXMODE_APPLY);
        Matrix_scale(0.049f, 1.0f, 0.049f, MTXMODE_APPLY);
        gSPMatrix(POLY_XLU_DISP++, _Matrix_to_Mtx_new(game->gfxCtx),
            G_MTX_NOPUSH | G_MTX_LOAD | G_MTX_MODELVIEW);
        gDPSetPrimColor(POLY_XLU_DISP++, 0, 40, 255, 255, 100, 170);
        Evw_Anime_Set(&play->state, Lib_SegmentedToVirtual(&D_600B370));
        gSPDisplayList(POLY_XLU_DISP++, D_600B3B8);
        CLOSE_DISPS(game->gfxCtx);
    }
}
