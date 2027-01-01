#include "global.h"
#include "ef_effect_overlay.h"
#include "m_collision_bg.h"
#include "m_kankyo.h"

xyz_t func_80A5A950_jp(xyz_t pos, s16 angle);
typedef void (*WalkWeatherProc)(xyz_t, s32, s16, Game_Play*, u16, s16, s16);
extern WalkWeatherProc D_80A5AEE4_jp[];
extern xyz_t D_80A5AED8_jp;

/* eWalkAsimoto_GetMakeOffset in the GameCube reference. */
xyz_t func_80A5A950_jp(xyz_t pos, s16 angle) {
    xyz_t offset = D_80A5AED8_jp;

    sMath_RotateY(&offset, angle * 9.587380191e-05f);
    pos.x += offset.x;
    pos.y += offset.y;
    pos.z += offset.z;

    return pos;
}

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/other_ovl/ovl__009223F0/ovl__009223F0/func_80A5AA10_jp.s")

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/other_ovl/ovl__009223F0/ovl__009223F0/func_80A5AB38_jp.s")

/* eWalk_Asimoto_init: preserve the native weather table and clip access. */
void func_80A5AD7C_jp(xyz_t pos, s32 prio, s16 angle, Game_Play* play, u16 item, s16 arg0, s16 arg1) {
    if (EC != NULL) {
        s16 weather = mEnv_NowWeather();

        D_80A5AEE4_jp[weather](pos, prio, angle, play, item, arg0, arg1);
    }

    EC->make(0x44, pos, NULL, play, NULL, item, prio, 0, 0);
}

void func_80A5AE84_jp(EffectInstance* e, Game_Play* play, void* arg) {
    e->timer = 0;
}

void func_80A5AE98_jp(EffectInstance* e, Game_Play* play) {
}

void func_80A5AEA8_jp(EffectInstance* e, Game_Play* play) {
}
