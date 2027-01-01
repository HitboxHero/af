#include "global.h"
#include "m_common_data.h"
#include "overlays/gamestates/ovl_play/m_play.h"

typedef struct BantiTextureSelector {
    u32 unk_00;
    void** textures;
    u8* indices;
} BantiTextureSelector;

typedef struct BantiSegmentDescriptor {
    s8 segment;
    BantiTextureSelector* selector;
} BantiSegmentDescriptor;

void func_8005A154_jp(Game_Play*, Gfx*, s32, BantiTextureSelector*, s32, s32);


#pragma GLOBAL_ASM("asm/jp/nonmatchings/code/67D890/func_80059BF0_jp.s")

#pragma GLOBAL_ASM("asm/jp/nonmatchings/code/67D890/banti_move.s")

#pragma GLOBAL_ASM("asm/jp/nonmatchings/code/67D890/func_80059EC0_jp.s")

/* Native 12-hour clock display texture selector. */
s32 func_8005A070_jp(s32 digit) {
    s32 value;
    switch (digit) {
        case 0:
            if (common_data.time.rtcTime.hour < 12) {
                value = 0;
            } else {
                value = 1;
            }
            break;
        case 1:
            value = common_data.time.rtcTime.hour;
            if (value >= 12) {
                value -= 12;
            }
            value /= 10;
            break;
        case 2:
            value = common_data.time.rtcTime.hour;
            if (value >= 12) {
                value -= 12;
            }
            value %= 10;
            break;
        case 3:
            value = common_data.time.rtcTime.min / 10;
            break;
        case 4:
            value = common_data.time.rtcTime.min % 10;
            break;
        default:
            value = 0;
            break;
    }
    return value;
}

#pragma GLOBAL_ASM("asm/jp/nonmatchings/code/67D890/func_8005A154_jp.s")

/* A negative segment descriptor marks the final displayed digit. */
s32 func_8005A238_jp(Game_Play* play, Gfx* gfx, BantiSegmentDescriptor* descriptor, s32 clock) {
    s32 count = 0;
    s32 segment;
    s32 slot;
    if (descriptor != NULL && descriptor->segment != 0) {
        do {
            segment = descriptor->segment;
            slot = ABS(segment) + 7;
            func_8005A154_jp(play, &gfx[count], slot, Lib_SegmentedToVirtual(descriptor->selector), count, clock);
            descriptor++;
            count++;
        } while (segment >= 0);
    }
    return count;
}

#pragma GLOBAL_ASM("asm/jp/nonmatchings/code/67D890/banti_draw.s")
