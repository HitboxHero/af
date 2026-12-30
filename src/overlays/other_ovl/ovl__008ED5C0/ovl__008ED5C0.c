#include "global.h"
#include "ef_effect_overlay.h"

void func_80A25B20_jp(xyz_t pos, s32 prio, s16 angle,
                      Game_Play* play, u16 item_name,
                      s16 arg0, s16 arg1) {
    EC->make(0x5B, pos, NULL, play, NULL,
             item_name, prio, arg0, arg1);
}

/* Native visual-effect constructor. */
void func_80A25BB0_jp(EffectInstance* ef, Game_Play* play, void* data) {
    ef->timer = 21;
    ef->scale.x = 0.01f;
    ef->scale.y = 0.01f;
    ef->scale.z = 0.01f;
    ef->specific[0] = 0;
}

s32 func_80A25BE0_jp(EffectInstance* e) {
    s32 index = (s32)(fqrand() * 16.0f);
    s32 bits = e->specific[0];
    s32 occupied = bits & 0xFF;
    s32 mask;
    if (!occupied) {
        do {
            mask = bits;
            mask &= 1 << index;
            if (mask != 0) {
                if (index >= 16) {
                    index = 0;
                } else {
                    index++;
                }
            } else {
                e->specific[0] = mask;
                return index;
            }
        } while (occupied == 0);
    }
    return 0;
}

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/other_ovl/ovl__008ED5C0/ovl__008ED5C0/func_80A25C6C_jp.s")

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/other_ovl/ovl__008ED5C0/ovl__008ED5C0/func_80A25D78_jp.s")
