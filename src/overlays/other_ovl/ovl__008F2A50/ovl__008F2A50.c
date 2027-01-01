#include "global.h"
#include "ef_effect_overlay.h"
#include "m_lib.h"
#include "sys_matrix.h"
#include "683030.h"
#include "m_debug.h"
#include "m_rcp.h"
#include "gfx.h"

void func_80A2AFB0_jp(xyz_t pos, s32 prio, s16 angle,
                      Game_Play* play, u16 item_name,
                      s16 arg0, s16 arg1) {
    pos.y -= 3.0f;
    pos.z += 5.0f;

    EC->make(0x05, pos, NULL, play, NULL,
             item_name, prio, arg0, arg1);
}

void func_80A2B068_jp(EffectInstance* e, Game_Play* play,
                      void* ct_arg) {
    if (e->arg1 == 0) {
        e->scale.x = 0.011f;
        e->scale.y = 0.011f;
        e->scale.z = 0.011f;
    } else {
        e->scale.x = 0.011f;
        e->scale.y = 0.011f;
        e->scale.z = 0.011f;
    }

    e->timer = 6;
    e->specific[0] = 6;
}

/* GameCube eSibuki_mv: this effect has no per-frame movement. */
void func_80A2B0BC_jp(EffectInstance* e, Game_Play* play) {
}

/* GameCube eSibuki_dw. */
void func_80A2B0CC_jp(EffectInstance* e, Game_Play* play) {
    extern u8* D_80A2B328_jp[];
    extern Gfx D_600FF98[];
    s16 idx = 6 - e->timer;
    xyz_t pos = e->position;
    xyz_t scale = e->scale;

    if (D_80A2B328_jp[idx] != NULL) {
        Mtx* mtx = (Mtx*)GRAPH_ALLOC(play->state.gfxCtx, sizeof(Mtx));

        {
            GraphicsContext* gfx = play->state.gfxCtx;
            f32 scaleMult;
            _texture_z_light_fog_prim_xlu(play->state.gfxCtx);
            scaleMult = MYKREG(20) * 0.01f + 1.0f;
            suMtxMakeSRT(mtx, scaleMult * scale.x, scaleMult * scale.y, scaleMult * scale.z,
                         -0x1555, 0, 0, pos.x, pos.y, pos.z);
            gSPMatrix(gfx->polyXlu.p++, mtx, G_MTX_NOPUSH | G_MTX_LOAD | G_MTX_MODELVIEW);
            if (e->arg0 == 0) {
                gDPSetPrimColor(gfx->polyXlu.p++, 0, 255, 200, 255, 255, 155);
                gDPSetEnvColor(gfx->polyXlu.p++, 0, 0, 0, 255);
            } else {
                gDPSetPrimColor(gfx->polyXlu.p++, 0, 255, 200, 255, 255, 235);
                gDPSetEnvColor(gfx->polyXlu.p++, 0, 0, 0, 255);
            }
            gSPSegment(gfx->polyXlu.p++, 8, Lib_SegmentedToVirtual(D_80A2B328_jp[idx]));
            gSPDisplayList(gfx->polyXlu.p++, D_600FF98);
        }
    }
}
