#include "global.h"
#include "ef_effect_overlay.h"
#include "m_field_make.h"
#include "m_debug.h"
#include "sys_matrix.h"
#include "m_rcp.h"
#include "gfx.h"

void func_80A3B1A0_jp(xyz_t pos, s32 prio, s16 angle,
                      Game_Play* play, u16 item_name,
                      s16 arg0, s16 arg1) {
    EC->make(0x60, pos, NULL, play, NULL,
             item_name, prio, arg0, arg1);
}

void func_80A3B230_jp(EffectInstance* e, Game_Play* play,
                      void* ct_arg) {
    f32 speed;

    e->specific[0] = e->arg0 / 3;
    e->specific[1] = e->arg0 % 3;
    e->timer = 30;

    speed = fqrand() + 6.0f;

    if (e->arg1 == 2 || e->arg1 == 3 || e->arg1 == 1) {
        speed *= 1.5f;
    }

    EC->random_first_speed_proc(&e->velocity,
                                speed, 32.0f, 32.0f);

    e->acceleration.x = 0.0f;
    e->acceleration.y = -e->velocity.y * 0.1f;
    e->acceleration.z = 0.0f;

    e->offset = ZeroVec;

    e->specific[4] = qrand();
    e->specific[2] = qrand();
    e->specific[3] = qrand();
    e->specific[5] = 0;

    e->scale.x = e->scale.y = e->scale.z = 0.009f;
}

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/other_ovl/ovl__00902C40/ovl__00902C40/func_80A3B388_jp.s")

extern FieldMakeInfo* g_fdinfo;
extern Gfx* D_80A3B6C0_jp[];

/* GameCube eHanabira_dw; native palette and visual-scale register. */
void func_80A3B474_jp(EffectInstance* e, Game_Play* play) {
    Mtx* mtx = GRAPH_ALLOC(play->state.gfxCtx, sizeof(Mtx));
    u8 alpha = (u8)(s32)EC->calc_adjust_proc(e->timer, 0, 10, 0.0f, 255.0f);

    OPEN_DISPS(play->state.gfxCtx);
    _texture_z_light_fog_prim_xlu(play->state.gfxCtx);
    suMtxMakeSRT_ZXY(mtx,
                     (MYKREG(20) * 0.01f + 1.0f) * e->scale.x,
                     (MYKREG(20) * 0.01f + 1.0f) * e->scale.y,
                     (MYKREG(20) * 0.01f + 1.0f) * e->scale.z,
                     e->specific[2], 0, e->specific[3],
                     e->position.x + e->offset.x,
                     e->position.y + e->offset.y,
                     e->position.z + e->offset.z);

    switch (e->specific[1]) {
        case 0:
            gSPSegment(POLY_XLU_DISP++, 8, &g_fdinfo->unk_048[0x60]);
            break;
        case 1:
            gSPSegment(POLY_XLU_DISP++, 8, &g_fdinfo->unk_048[0x80]);
            break;
        default:
            gSPSegment(POLY_XLU_DISP++, 8, &g_fdinfo->unk_048[0xA0]);
            break;
    }
    gSPMatrix(POLY_XLU_DISP++, mtx, G_MTX_NOPUSH | G_MTX_LOAD | G_MTX_MODELVIEW);
    gDPSetPrimColor(POLY_XLU_DISP++, 0, 255, 255, 255, 255, alpha);
    gSPDisplayList(POLY_XLU_DISP++, D_80A3B6C0_jp[e->specific[0]]);
    CLOSE_DISPS(play->state.gfxCtx);
}
