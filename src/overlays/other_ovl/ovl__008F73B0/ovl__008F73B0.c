#include "global.h"
#include "ef_effect_overlay.h"
#include "m_lib.h"

/* GameCube eTMK_init counterpart; retain the native effect ID and angle thresholds. */
void func_80A2F910_jp(xyz_t pos, s32 prio, s16 angle,
                      Game_Play* play, u16 item_name, s16 arg0, s16 arg1) {
    s16 angle_y = func_80060548_jp(play) + 0x8000;
    s32 angle_diff = (u16)(angle - angle_y);
    xyz_t ofs;

    if (angle_diff < 0x2AAB) {
        ofs.x = 6.0f;
        ofs.z = 14.0f;
        ofs.y = -8.0f;
    } else if (angle_diff < 0x5557) {
        ofs.x = 13.0f;
        ofs.z = 14.0f;
        ofs.y = -8.0f;
    } else if (angle_diff < 0x8001) {
        ofs.x = 13.0f;
        ofs.z = -14.0f;
        ofs.y = -3.0f;
    } else if (angle_diff < 0xAAAB) {
        ofs.x = -13.0f;
        ofs.z = -14.0f;
        ofs.y = -3.0f;
    } else if (angle_diff < 0xD557) {
        ofs.x = -13.0f;
        ofs.z = 14.0f;
        ofs.y = -8.0f;
    } else {
        ofs.x = 7.0f;
        ofs.z = 14.0f;
        ofs.y = -8.0f;
    }

    EC->make(0x11, pos, &ofs, play, NULL, item_name, prio, 0, 0);
}

/* GameCube visual-effect counterpart: ef_takurami_kira.c:constructor. Native values retained. */
void func_80A2FAD8_jp(EffectInstance* e,
                      Game_Play* play, void* ct_arg) {
    e->timer = 15;
    e->scale.x = 0.0f;
    e->scale.y = 0.0f;
    e->scale.z = 0.0f;
}

/* GameCube visual-effect counterpart: ef_takurami_kira.c:move. Native values retained. */
void func_80A2FB00_jp(EffectInstance* e, Game_Play* play) {
    s16 timer = 15 - e->timer;
    f32 scale;

    if (timer < 5) {
        scale = EC->calc_adjust_proc(
            timer, 0, 5, 0.0f, 0.009f);
        e->scale.x = scale;
        e->scale.y = scale;
        e->scale.z = scale;
    } else {
        scale = EC->calc_adjust_proc(
            timer, 6, 14, 0.009f, 0.0f);
        e->scale.x = scale;
        e->scale.y = scale;
        e->scale.z = scale;
    }
}

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/other_ovl/ovl__008F73B0/ovl__008F73B0/func_80A2FBC0_jp.s")
