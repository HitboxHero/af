#include "global.h"
#include "m_common_data.h"
#include "m_house.h"

extern s32 D_80931708_jp[3];
void func_80930D14_jp(s32*, u16**, s32);


#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/other_ovl/ovl__00827DE0/ovl__00827DE0/func_80930960_jp.s")

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/other_ovl/ovl__00827DE0/ovl__00827DE0/func_80930D14_jp.s")

/* Native house room layers and size, see GameCube Feng Shui scoring. */
void func_80930E94_jp(s32 player) {
    u16* layers[2];
    s32 room_type = common_data.save.homes[mHS_get_arrange_idx(player)].unk_022.unk_22_0;
    s32 size;
    s32 unused = 0;

    size = D_80931708_jp[room_type];
    layers[0] = (u16*)common_data.save.homes[mHS_get_arrange_idx(player)].unk_038;
    layers[1] = (u16*)(common_data.save.homes[mHS_get_arrange_idx(player)].unk_038 + 0x200);
    func_80930D14_jp(&unused, layers, size);
}

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/other_ovl/ovl__00827DE0/ovl__00827DE0/RO_80931720_jp.s")

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/other_ovl/ovl__00827DE0/ovl__00827DE0/RO_80931750_jp.s")
