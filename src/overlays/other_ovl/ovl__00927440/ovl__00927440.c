#include "global.h"
#include "ef_effect_overlay.h"
#include "m_lib.h"
#include "sys_matrix.h"
#include "683030.h"

void func_80A671A0_jp(xyz_t pos, s32 prio, s16 angle,
                      Game_Play* play, u16 item_name,
                      s16 arg0, s16 arg1) {
    EC->make(0x45, pos, NULL, play, &angle,
             item_name, prio, arg0, arg1);
}

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/other_ovl/ovl__00927440/ovl__00927440/func_80A67234_jp.s")

void func_80A673BC_jp(EffectInstance* e, Game_Play* play) {
    add_calc2(&e->scale.x, e->velocity.x,
              e->velocity.z, 0.01f);

    chase_s(&e->specific[0], 0, e->specific[1]);

    e->scale.y = e->scale.x;
    e->scale.z = e->scale.x;

    e->position.x += e->velocity.y * sin_s(e->specific[2]);
    e->position.z += e->velocity.y * cos_s(e->specific[2]);
}

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/other_ovl/ovl__00927440/ovl__00927440/func_80A6744C_jp.s")
