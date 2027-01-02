#include "global.h"
#include "ef_effect_overlay.h"


/* GameCube eSwing_Net_Hanabira_Make: native flower range. */
void func_80A53C60_jp(EffectInstance* e, Game_Play* play) {
    u16* fg = mFI_GetUnitFG(e->position);
    if (fg != NULL && *fg >= 0x845 && *fg < 0x84E) {
        s32 i;
        u16 item = *fg;
        s16 arg = item - 0x845;
        for (i = 0; i < 2; i++) {
            EC->spawn(0x60, e->position, e->prio, 0, &play->state, e->item_name, arg, 2);
        }
    }
}

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/other_ovl/ovl__0091B700/ovl__0091B700/func_80A53D70_jp.s")

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/other_ovl/ovl__0091B700/ovl__0091B700/func_80A53F2C_jp.s")

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/other_ovl/ovl__0091B700/ovl__0091B700/func_80A54094_jp.s")

/* GameCube eSwing_Net_ct: petal emission and original angle. */
void func_80A543C8_jp(EffectInstance* e, Game_Play* play, void* ct_arg) {
    e->timer = 0;
    func_80A53C60_jp(e, play);
    e->specific[0] = *(s16*)ct_arg;
}

void func_80A543FC_jp(EffectInstance* e, Game_Play* play) {
}

void func_80A5440C_jp(EffectInstance* e, Game_Play* play) {
}
