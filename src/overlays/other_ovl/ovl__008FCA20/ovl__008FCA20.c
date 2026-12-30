#include "global.h"
#include "m_kankyo.h"
#include "ef_effect_overlay.h"
#include "m_lib.h"
#include "sys_matrix.h"
#include "683030.h"

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/other_ovl/ovl__008FCA20/ovl__008FCA20/func_80A34F80_jp.s")

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/other_ovl/ovl__008FCA20/ovl__008FCA20/func_80A35020_jp.s")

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

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/other_ovl/ovl__008FCA20/ovl__008FCA20/func_80A358FC_jp.s")

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/other_ovl/ovl__008FCA20/ovl__008FCA20/func_80A3590C_jp.s")
