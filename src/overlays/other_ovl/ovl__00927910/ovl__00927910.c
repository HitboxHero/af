#include "global.h"
#include "ef_effect_overlay.h"
#include "m_lib.h"
#include "sys_math.h"


#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/other_ovl/ovl__00927910/ovl__00927910/func_80A67670_jp.s")

extern void func_80A67670_jp(xyz_t pos, s32 prio, s16 angle, Game_Play* play,
                              u16 item_name, s16 arg0, s16 arg1);

void func_80A67A94_jp(xyz_t pos, s32 prio, s16 angle, Game_Play* play,
                      u16 item_name, s16 arg0, s16 arg1) {
    if (EC != NULL) {
        func_80A67670_jp(pos, prio, angle, play, item_name, arg0, arg1);
    }

    EC->make(0x46, pos, NULL, play, &angle, item_name, prio, arg0, arg1);
}

void func_80A67B88_jp(EffectInstance* e, Game_Play* play, void* ct_arg) {
    s16 i;
    s16 count = 4;
    s16* angle_p = ct_arg;
    s16 angle = *angle_p;

    e->specific[5] = angle;
    switch (e->arg0) {
        case 0:
        case 2:
            e->timer = 8;
            break;
        case 1:
        case 3:
        case 4:
        case 5:
        case 6:
        case 7:
        case 8:
            if (e->arg0 == 4) {
                count = 3;
            } else if (e->arg0 == 7 || e->arg0 == 8) {
                count = 2;
            }

            e->timer = 10;
            for (i = 0; i < count; i++) {
                e->specific[i] = (s16)(fqrand() * 10.0f);
            }
            break;
    }
}

void func_80A67C78_jp(EffectInstance* e, Game_Play* play) {
    s16 i;
    s16 timer = 8 - e->timer;
    s16 count = 4;

    switch (e->arg0) {
        case 0:
        case 2:
            if (e->timer == 1) {
                EC->spawn(0x45, e->position, 1, e->specific[5], &play->state, 0, 2, 0);
            }
            break;
        case 1:
        case 3:
        case 4:
        case 5:
        case 6:
        case 7:
        case 8:
            if (e->arg0 == 4) {
                count = 3;
            } else if (e->arg0 == 7 || e->arg0 == 8) {
                count = 2;
            }

            for (i = 0; i < count; i++) {
                if (e->specific[i] == timer) {
                    EC->spawn(0x49, e->position, 1, 0, &play->state, 0, i, count);
                }
            }
            break;
    }
}

void func_80A67E20_jp(EffectInstance* e, Game_Play* play) {
}
