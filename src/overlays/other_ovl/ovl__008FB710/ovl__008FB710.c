#include "global.h"
#include "m_rcp.h"
#include "m_debug.h"
#include "sys_matrix.h"
#include "683030.h"
#include "ef_effect_overlay.h"
#include "m_lib.h"

typedef struct TearEffectData {
    s16 angle;
    s16 side;
} TearEffectData;

extern Gfx D_600AFC8[];



/* GameCube eNamida_init, retaining native offset debug registers. */
void func_80A33C70_jp(xyz_t pos, s32 prio, s16 angle, Game_Play* play,
                      u16 item_name, s16 arg0, s16 arg1) {
    TearEffectData data;
    xyz_t ofs;

    data.angle = angle;
    data.side = arg0;
    ofs.x = MYKREG(29);
    ofs.y = MYKREG(30);
    ofs.z = MYKREG(31) + 10.0f;

    EC->make(0x1A, pos, &ofs, play, &data, item_name, prio, 0, 0);
}

/* GameCube eNamida_ct, with the original N64 particle lifetime and motion. */
void func_80A33D58_jp(EffectInstance* e, Game_Play* play, void* ct_arg) {
    TearEffectData* data = (TearEffectData*)ct_arg;

    e->timer = 15;
    e->specific[0] = data->angle;
    e->specific[1] = data->side;

    EC->random_first_speed_proc(&e->velocity, 3.7f, 40.0f, 40.0f);
    if (e->specific[1] == 0) {
        sMath_RotateZ(&e->velocity, 0.9599310756f);
    } else if (e->specific[1] == 1) {
        sMath_RotateZ(&e->velocity, -0.9599310756f);
    }

    e->acceleration.x = 0.0f;
    e->acceleration.y = -0.27f;
    e->acceleration.z = 0.0f;
    e->scale.x = 0.0f;
    e->scale.y = 0.0f;
    e->scale.z = 0.0f;
}

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/other_ovl/ovl__008FB710/ovl__008FB710/func_80A33E2C_jp.s")

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/other_ovl/ovl__008FB710/ovl__008FB710/func_80A33F00_jp.s")
