#include "global.h"
#include "gfx.h"
#include "m_rcp.h"
#include "sys_matrix.h"
#include "m_debug.h"
#include "evw_anime.h"
#include "m_event.h"
#include "ef_effect_overlay.h"
#include "m_lib.h"

/* GameCube visual-effect counterpart: ef_anahikari. Native values retained. */
void func_80A50DC0_jp(xyz_t pos, s32 prio, s16 angle,
                      Game_Play* play, u16 item_name,
                      s16 arg0, s16 arg1) {
    pos.z += 4.0f;
    EC->make(0x32, pos, NULL, play, NULL,
             item_name, prio, arg0, arg1);
}

/* GameCube visual-effect counterpart: ef_anahikari. Native values retained. */
void func_80A50E64_jp(EffectInstance* e, Game_Play* play,
                      void* ct_arg) {
    e->timer = 30;

    if (e->arg0 == 0) {
        e->scale.z = 0.03f;
        e->scale.y = 0.03f;
        e->scale.x = 0.03f;
    } else {
        e->scale.z = 0.037f;
        e->scale.y = 0.037f;
        e->scale.x = 0.037f;
    }
}

/* GameCube visual-effect counterpart: ef_anahikari. Native values retained. */
void func_80A50EB0_jp(EffectInstance* e, Game_Play* play) {
    EC->set_continious_env_proc(e, 30, 60);
}

/* GameCube visual-effect counterpart; native timing and graphics retained. */
extern Gfx* D_80A510F0_jp[];
extern EvwAnimeData* D_80A510F8_jp[];

void func_80A50EE8_jp(EffectInstance* e, Game_Play* game) {
    Game_Play* play;
    s32 idx = e->arg0;
    u8 alpha;

    play = game;
    if (mEv_CheckTitleDemo() != -9) {
        if (e->state == 0) {
            alpha = (u8)(s32)EC->calc_adjust_proc(e->timer, 0, 30, 200.0f, 0.0f);
        } else if (e->state == 2) {
            alpha = (u8)(s32)EC->calc_adjust_proc(e->timer, 0, 30, 0.0f, 200.0f);
        } else {
            alpha = 200;
        }
        OPEN_DISPS(game->state.gfxCtx);
        _texture_z_light_fog_prim_xlu(game->state.gfxCtx);
        Matrix_translate(e->position.x, e->position.y, e->position.z, MTXMODE_NEW);
        Matrix_scale((MYKREG(20) * 0.01f + 1.0f) * e->scale.x,
                     (MYKREG(20) * 0.01f + 1.0f) * e->scale.y,
                     (MYKREG(20) * 0.01f + 1.0f) * e->scale.z, MTXMODE_APPLY);
        Evw_Anime_Set(&play->state, Lib_SegmentedToVirtual(D_80A510F8_jp[idx]));
        gDPSetPrimColor(POLY_XLU_DISP++, 0, 255, 255, 255, 255, alpha);
        gSPMatrix(POLY_XLU_DISP++, _Matrix_to_Mtx_new(game->state.gfxCtx), G_MTX_NOPUSH | G_MTX_LOAD | G_MTX_MODELVIEW);
        gSPDisplayList(POLY_XLU_DISP++, D_80A510F0_jp[idx]);
        CLOSE_DISPS(game->state.gfxCtx);
    }
}
