#include "global.h"
#include "ef_effect_overlay.h"
#include "m_lib.h"
#include "sys_matrix.h"
#include "683030.h"

void func_80A51180_jp(xyz_t pos, s32 prio, s16 angle,
                      Game_Play* play, u16 item_name,
                      s16 arg0, s16 arg1) {
    struct {
        s16 magnitude;
        s16 angle;
    } data;

    data.magnitude = arg0 >= 0 ? arg0 : -arg0;
    data.angle = angle;

    EC->make(0x33, pos, NULL, play, &data,
             item_name, prio, arg0, arg1);
}

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/other_ovl/ovl__00918C20/ovl__00918C20/func_80A51238_jp.s")

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/other_ovl/ovl__00918C20/ovl__00918C20/func_80A51534_jp.s")

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/other_ovl/ovl__00918C20/ovl__00918C20/func_80A51638_jp.s")
