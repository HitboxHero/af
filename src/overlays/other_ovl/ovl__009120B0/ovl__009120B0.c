#include "global.h"
#include "ef_effect_overlay.h"
#include "m_field_info.h"
#include "m_lib.h"


/* GameCube eTurn_Hanabira_Make; native grown-flower range. */
void func_80A4A610_jp(EffectInstance* e, Game_Play* play) {
    xyz_t* position = &e->position;
    u16* fg = mFI_GetUnitFG(*position);

    if (fg != NULL && *fg >= 0x845 && *fg < 0x84E) {
        xyz_t pos = *position;
        s32 i;
        u16 item = *fg;
        s16 arg;

        pos.x += 30.0f * sin_s(e->specific[0]);
        pos.z += 30.0f * cos_s(e->specific[0]);
        arg = item - 0x845;

        for (i = 0; i < 3; i++) {
            EC->spawn(0x60, pos, e->prio, 0, &play->state, e->item_name, arg, 4);
        }
    }
}

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/other_ovl/ovl__009120B0/ovl__009120B0/func_80A4A780_jp.s")

void func_80A4AF48_jp(EffectInstance* e, Game_Play* play, void* ct_arg) {
    s16* angle = ct_arg;

    e->specific[0] = *angle;
    func_80A4A610_jp(e, play);
    e->timer = 0;
}

void func_80A4AF74_jp(EffectInstance* e, Game_Play* play) {
}

void func_80A4AF84_jp(EffectInstance* e, Game_Play* play) {
}
