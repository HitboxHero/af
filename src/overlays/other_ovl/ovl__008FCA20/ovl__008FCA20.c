#include "global.h"
#include "gfx.h"
#include "m_field_info.h"
#include "sys_math3d.h"
#include "m_kankyo.h"
#include "ef_effect_overlay.h"
#include "m_lib.h"
#include "sys_matrix.h"
#include "683030.h"

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/other_ovl/ovl__008FCA20/ovl__008FCA20/func_80A34F80_jp.s")

void func_80A35020_jp(EffectInstance* e,
                      Game_Play* play) {
    xyz_t* position = &e->position;
    u16* item = mFI_GetUnitFG(*position);

    if (item != NULL && *item >= 0x0845 &&
        *item < 0x084E) {
        s32 i;

        for (i = 0; i < 2; i++) {
            EC->spawn(0x60, *position, e->prio, 0,
                      &play->state, e->item_name,
                      *item - 0x0845, 0);
        }
    }
}

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/other_ovl/ovl__008FCA20/ovl__008FCA20/func_80A3512C_jp.s")

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/other_ovl/ovl__008FCA20/ovl__008FCA20/func_80A35318_jp.s")

void func_80A357F8_jp(xyz_t pos, s32 prio, s16 angle,
                      Game_Play* play, u16 item_name,
                      s16 arg0, s16 arg1) {
    EC->make(0x1F, pos, NULL, play, &angle,
             item_name, prio, arg0, arg1);
}

extern void func_80A35020_jp(EffectInstance*, Game_Play*);
extern void (*D_80A35944_jp[])(EffectInstance*, Game_Play*);

void func_80A3588C_jp(EffectInstance* e, Game_Play* play, void* ct_arg) {
    s16 weather = mEnv_NowWeather();
    e->timer = 0;
    func_80A35020_jp(e, play);
    e->specific[0] = *(s16*)ct_arg;
    D_80A35944_jp[weather](e, play);
}

/* Original effect callback is intentionally empty. */
void func_80A358FC_jp(EffectInstance* e, Game_Play* play) {
}

/* Original effect callback is intentionally empty. */
void func_80A3590C_jp(EffectInstance* e, Game_Play* play) {
}
