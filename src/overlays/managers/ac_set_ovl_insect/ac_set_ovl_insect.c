/* Established GameCube role names; retain original native linker symbols. */
#define aSOI_ins_field_attr_check_get func_8092A328_jp
#define aSOI_ins_make_sub func_8092AE10_jp

#include "global.h"
#include "m_common_data.h"

#include "overlays/managers/spawn_manager.h"

#include "m_collision_bg.h"
#include "m_field_info.h"
#include "overlays/actors/ovl_Bee/ac_bee.h"
#include "overlays/gamestates/ovl_play/m_play.h"

extern s32 func_8007620C_jp(u32);

extern void mFI_BkandUtNum2Wpos(
    xyz_t*, s32, s32, s32, s32);

s32 aSOI_ins_field_attr_check_get(mCoBG_unkStructUnion* collision,
                     s32 area, s32 width, s32 height);

s32 aSOI_ins_make_sub(SpawnData* data, s32* block,
                     Game_Play* play);

extern SpawnList D_8092BBE8_jp[][24];
void func_8092A030_jp(SpawnData* data);
void func_8092A054_jp(SpawnTime* time, lbRTC_time_c* rtc);
void func_8092A1B0_jp(SpawnInfo* dst, SpawnInfo* src, s32 count);
void func_8092A20C_jp(SpawnInfo* dst, s32 count);
void func_8092A0A0_jp(SpawnInfo* dst, u8* count, s32 month, s32 hour);
void func_8092A230_jp(SpawnInfo* dst, u8* count, s32 month, s32 hour);
s32 func_8092A258_jp(u16 min, u16 max, u16* items, s32 width, s32 height);
void func_8092A4A8_jp(SpawnInfo* info, s32 count, u8 newArea, u8 targetArea);

void func_8092A030_jp(SpawnData* data) {
    data->type = 0;
    data->unitX = 0xFF;
    data->unitZ = 0xFF;
    data->shouldSpawn = FALSE;
    data->extraData = -1;
}

void func_8092A054_jp(SpawnTime* time, lbRTC_time_c* rtc) {
    time->month = rtc->month;
    time->hour = rtc->hour;
}

s32 func_8092A06C_jp(u8* previous, lbRTC_time_c* now) {
    s32 result = 0;

    if (now->month != previous[0] ||
        now->hour != previous[1]) {
        result = 1;
    }

    return result;
}

void func_8092A0A0_jp(SpawnInfo* dst, u8* count, s32 monthIndex, s32 hour) {
    SpawnList* list = &D_8092BBE8_jp[monthIndex][hour];
    s32 j, n;
    *count = n = list->count;
    for (j = 0; j < n; j++) dst[j] = list->info[j];
}

void func_8092A1B0_jp(SpawnInfo* dst, SpawnInfo* src, s32 count) {
    while (count != 0) {
        bcopy(src, dst, sizeof(SpawnInfo));
        count--;
        dst++;
        src++;
    }
}

void func_8092A20C_jp(SpawnInfo* dst, s32 count) {
    bzero(dst, count * sizeof(SpawnInfo));
}

void func_8092A230_jp(SpawnInfo* dst, u8* count, s32 month, s32 hour) {
    func_8092A0A0_jp(dst, count, month - 1, hour);
}

s32 func_8092A258_jp(u16 min, u16 max, u16* items, s32 width, s32 height) {
    s32 z, x;
    s32 result = FALSE;
    /* The outer two rows and columns are excluded from the spawn area. */
    if (items != NULL) {
        for (z = 0; z < height; z++) {
            for (x = 0; x < width; x++, items++) {
                if (z != 0 && z != 1 && z != height - 1 && z != height - 2 &&
                    x != 0 && x != 1 && x != width - 1 && x != width - 2 &&
                    *items >= min && *items <= max) {
                    result = TRUE;
                    break;
                }
            }
            if (result == TRUE) break;
        }
    }
    return result;
}

s32 aSOI_ins_field_attr_check_get(mCoBG_unkStructUnion* collision,
                     s32 area, s32 width, s32 height) {
    s32 result = FALSE;
    s32 z;
    s32 x;

    area -= 2;

    if (collision != NULL) {
        for (z = 0; z < height; z++) {
            for (x = 0; x < width; x++, collision++) {
                if (z != 0 && z != 1 && z != height - 1 && z != height - 2 &&
                    x != 0 && x != 1 && x != width - 1 && x != width - 2) {
                    u32 attribute = collision->data.unitAttribute;

                    if (area == 0) {
                        if (attribute == 4 || attribute == 5 ||
                            attribute == 0 || attribute == 1 ||
                            attribute == 2 || attribute == 3 ||
                            attribute == 9) {
                            result = TRUE;
                            break;
                        }
                    } else if (area == 1) {
                        if (attribute == 9) {
                            result = TRUE;
                            break;
                        }
                    } else if (area == 2) {
                        if (func_8007620C_jp(attribute) == TRUE) {
                            result = TRUE;
                            break;
                        }
                    }
                }
            }

            if (result == TRUE) {
                break;
            }
        }
    }

    return result;
}

void func_8092A4A8_jp(SpawnInfo* info, s32 count, u8 newArea, u8 targetArea) {
    s32 j;
    for (j = 0; j < count; j++) {
        if (info[j].area == targetArea) info[j].area = newArea;
    }
}

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/managers/ac_set_ovl_insect/ac_set_ovl_insect/func_8092A56C_jp.s")

extern u8 B_8092C5C0_jp[];

s32 func_8092A690_jp(SpawnInfo* info, s32 count, Game_Play* play) {
    s32 i;
    u8 weight;
    u8 selected;
    s32 index = 0;
    s32 result = -1;

    mem_clear(B_8092C5C0_jp, 100, 0xFF);

    for (i = 0; i < count; i++, info++) {
        weight = info->weight;

        while (weight != 0) {
            if (index == 100) {
                break;
            }

            B_8092C5C0_jp[index++] = i;
            weight--;
        }
    }

    if (index > 0) {
        selected = play->unk_1EA0 % 100;
        result = B_8092C5C0_jp[selected];

        if (result == 0xFF) {
            result = -1;
        }
    }

    return result;
}

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/managers/ac_set_ovl_insect/ac_set_ovl_insect/func_8092A76C_jp.s")

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/managers/ac_set_ovl_insect/ac_set_ovl_insect/func_8092AB8C_jp.s")

s32 aSOI_ins_make_sub(SpawnData* data, s32* block,
                     Game_Play* play) {
    s32 result = FALSE;
    Clip_unk_07C_unk_0_arg0 init;
    xyz_t pos;

    if (data->shouldSpawn == TRUE &&
        common_data.clip.unk_07C->unk_0 != NULL) {
        mFI_BkandUtNum2Wpos(&pos, block[0], block[1],
                            data->unitX, data->unitZ);

        init.unk_00 = data->type;

        pos.x += 20.0f;
        pos.z += 20.0f;

        init.unk_04 = pos;
        init.unk_10 = data->extraData;
        init.unk_14 = play;

        if (common_data.clip.unk_07C->unk_0(&init, FALSE)) {
            result = TRUE;
        }

        data->shouldSpawn = FALSE;
    }

    return result;
}

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/managers/ac_set_ovl_insect/ac_set_ovl_insect/func_8092AF0C_jp.s")
