#include "global.h"
#include "ef_effect_overlay.h"
#include "m_field_info.h"
#include "m_lib.h"


/* GameCube eTumble_Hanabira_Make; native grown-flower range. */
#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/other_ovl/ovl__00919760/ovl__00919760/func_80A51CC0_jp.s")

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/other_ovl/ovl__00919760/ovl__00919760/func_80A51DD4_jp.s")

extern void func_80A51DD4_jp(xyz_t pos, s32 prio, s16 angle, Game_Play* play,
                              u16 item_name, s16 arg0, s16 arg1);

void func_80A525D0_jp(xyz_t pos, s32 prio, s16 angle, Game_Play* play,
                      u16 item_name, s16 arg0, s16 arg1) {
    if (EC != NULL) {
        func_80A51DD4_jp(pos, prio, angle, play, item_name, arg0, arg1);
    }

    EC->make(0x35, pos, NULL, play, NULL, item_name, prio, arg0, arg1);
}

extern void func_80A51CC0_jp(EffectInstance* e, Game_Play* play);

void func_80A526C0_jp(EffectInstance* e, Game_Play* play, void* ct_arg) {
    func_80A51CC0_jp(e, play);
    e->timer = 0;
}

void func_80A526EC_jp(EffectInstance* e, Game_Play* play) {
}

void func_80A526FC_jp(EffectInstance* e, Game_Play* play) {
}
