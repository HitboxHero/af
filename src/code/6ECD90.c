#include "global.h"

#pragma GLOBAL_ASM("asm/jp/nonmatchings/code/6ECD90/func_800C90F0_jp.s")
#pragma GLOBAL_ASM("asm/jp/nonmatchings/code/6ECD90/func_800C91E0_jp.s")
#pragma GLOBAL_ASM("asm/jp/nonmatchings/code/6ECD90/func_800C92FC_jp.s")
#include "macros.h"
#include "m_field_info.h"
#include "overlays/gamestates/ovl_play/m_play.h"

s32 func_800C9338_jp(Game_Play* play, xyz_t pos) {
    s32 blockX;
    s32 blockZ;

    mFI_Wpos2BlockNum(&blockX, &blockZ, pos);

    if (ABS(blockX - play->unk_00E4) >= 2 ||
        blockZ != play->unk_00E5) {
        return FALSE;
    }

    return TRUE;
}
#include "m_event.h"
#include "m_common_data.h"
s32 func_800C93D0_jp(void) {
    s32 result = FALSE;
    s32 title = mEv_CheckTitleDemo();
    if (title == 0 || title == 1 || title == -9) {
        if (common_data.fieldDrawType != 2 && common_data.fieldDrawType != 3) {
            result = TRUE;
        }
    }
    return result;
}
#pragma GLOBAL_ASM("asm/jp/nonmatchings/code/6ECD90/func_800C942C_jp.s")
#pragma GLOBAL_ASM("asm/jp/nonmatchings/code/6ECD90/func_800C94AC_jp.s")
#include "m_common_data.h"
extern f32 RO_FLT_80117AA4_jp;
void func_800C9508_jp(void) {
    xyz_t pos;
    common_data.train_action = 5;
    common_data.unk_104AF[0] = 1;
    common_data.unk_10A40[2] = 1;
    common_data.unk_10A40[0] = 1;
    common_data.unk_10A40[1] = 1;
    pos.x = RO_FLT_80117AA4_jp;
    pos.z = 740.0f;
    pos.y = 180.0f;
    common_data.train_position = pos;
}
