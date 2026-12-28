#include "global.h"
#include "ef_effect_overlay.h"

void func_80A3AD70_jp(xyz_t* pos, Game_Play* play) {
    s32 bx, bz;
    xyz_t a = ZeroVec;

    *pos = ZeroVec;
    if (mFI_BlockKind2BkNum(&bx, &bz, 0x8000) &&
        mFI_BkNum2WposXZ(&a.x, &a.z, bx, bz)) {
        a.x += 320.0f;
        a.y = 0.0f;
        a.z += 320.0f;
        pos->x = a.x;
        pos->y = func_80089114_jp(bx, bz) + 20.0f;
        pos->z = a.z;
    }
}
void func_80A3AE58_jp(xyz_t pos, s32 prio, s16 angle,
                      Game_Play* play, u16 item_name,
                      s16 arg0, s16 arg1) {
    EC->make(0x2B, pos, NULL, play, NULL, item_name,
             prio, 0, 0);
}
void func_80A3AEE0_jp(EffectInstance* effect, Game_Play* play,
                      void* ct_arg) {
    effect->timer = 150;
    func_80A3AD70_jp(&effect->position, play);
    effect->offset = effect->position;
}
#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/other_ovl/ovl__00902810/ovl__00902810/func_80A3AF38_jp.s")
void func_80A3B134_jp(EffectInstance* effect, Game_Play* play) {
}
