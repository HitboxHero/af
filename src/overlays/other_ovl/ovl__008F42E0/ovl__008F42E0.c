#include "global.h"
#include "ef_effect_overlay.h"
#include "sys_matrix.h"
#include "m_lib.h"
#include "m_kankyo.h"

extern xyz_t D_80A2CA08_jp;

void func_80A2C840_jp(xyz_t pos, s32 prio, s16 angle,
                      Game_Play* play, u16 item_name,
                      s16 arg0, s16 arg1) {
    EC->make(0x6B, pos, NULL, play, &angle,
             item_name, prio, arg0, arg1);
}

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/other_ovl/ovl__008F42E0/ovl__008F42E0/func_80A2C8D4_jp.s")

void func_80A2C93C_jp(EffectInstance* effect,
                      Game_Play* play) {
    if (EC != NULL) {
        if (mEnv_NowWeather() == 1) {
            EC->spawn(0x6C, effect->position, effect->prio,
                      effect->specific[0], &play->state,
                      effect->item_name, 0, 0);
        }
    }
}

void func_80A2C9DC_jp(EffectInstance* effect, Game_Play* play) {
}
