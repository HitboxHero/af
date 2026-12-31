#include "global.h"
#include "m_common_data.h"

extern f32 RO_FLT_80117AAC_jp;

#pragma GLOBAL_ASM("asm/jp/nonmatchings/code/6ED220/func_800C9580_jp.s")

/* GameCube counterpart: mTRC_call_init. Native position and state retained. */
void func_800C9634_jp(void) {
    xyz_t pos;

    common_data.train_action = 2;
    common_data.unk_104AF[0] = 1;
    common_data.unk_10A40[0] = 1;
    common_data.unk_10A40[1] = 1;
    common_data.train_speed = 0.0f;

    pos.x = RO_FLT_80117AAC_jp;
    pos.z = 740.0f;
    pos.y = 180.0f;

    common_data.train_position = pos;
}

#pragma GLOBAL_ASM("asm/jp/nonmatchings/code/6ED220/func_800C96B0_jp.s")

#pragma GLOBAL_ASM("asm/jp/nonmatchings/code/6ED220/func_800C9728_jp.s")
