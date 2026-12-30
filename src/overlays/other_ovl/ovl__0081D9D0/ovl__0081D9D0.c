#include "global.h"
#include "m_room_type.h"

typedef struct {
    u8 type;
    u8 num_ftr;
    u8 wall_floor_idx;
} RoomSeriesInfo;

typedef struct {
    u32 series : 6;
    u32 group_idx : 10;
    u32 has_face : 1;
    u32 is_lucky : 1;
    u32 birth_type : 5;
    u32 surface_type : 2;
} RoomFtrInfo;

extern RoomSeriesInfo D_809283B0_jp[];
extern u8 D_80928458_jp[][10];
extern RoomFtrInfo D_809286CC_jp[];
extern u64 D_80929628_jp;
extern void (*D_80929730_jp[])(s32);
extern u32 B_80929750_jp[];
extern u16 B_80929830_jp[];
#define ROOM_IS_FTR(item) ((item) >= 0x1000 && (item) < 0x1ECD)
#define ROOM_FTR_IDX(item) (((item) - 0x1000) >> 2)

s32 func_8092651C_jp(s32 x,s32 z,s32 direction,s32 size);
void func_809277F8_jp(void);
void func_80927EEC_jp(void);
void func_80927F6C_jp(u16** layers, s32 ut_max);

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/other_ovl/ovl__0081D9D0/ovl__0081D9D0/func_809259E0_jp.s")

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/other_ovl/ovl__0081D9D0/ovl__0081D9D0/func_80925A5C_jp.s")

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/other_ovl/ovl__0081D9D0/ovl__0081D9D0/func_80925BB8_jp.s")

u16 func_80925D1C_jp(u16 base_item, u16 theme_item) {
    if (base_item != 0) {
        return base_item;
    }

    if (theme_item != 0) {
        return theme_item;
    }

    return 0;
}

s32 func_80925D54_jp(u8* str, s32 len, s32 reverse) {
    if (!reverse) {
        s32 i;
        for (i = 0; i < len; i++, str++) {
            if (*str == 0x20) {
                return i + 1;
            }
        }
    } else {
        s32 i;
        for (i = len - 1; i >= 0; i--) {
            if (str[i] != 0x20) {
                return i + 1;
            }
        }
    }
    return len;
}

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/other_ovl/ovl__0081D9D0/ovl__0081D9D0/func_80925E48_jp.s")

void func_809260A4_jp(s32* points) {
    if (*points < 0) {
        *points = 0;
    }
}

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/other_ovl/ovl__0081D9D0/ovl__0081D9D0/func_809260BC_jp.s")

void func_809262C8_jp(s32* points, u16** layers, s32 ut_max,
                      s32 theme_completed, s32 theme_idx) {
    s32 obstacles = 0;

    if (theme_completed == 1 && theme_idx != -1) {
        s32 layer;

        for (layer = 0; layer < 2; layer++) {
            u16* ut = layers[layer];

            if (ut != NULL) {
                s32 x;
                s32 z;

                for (z = 1; z < ut_max; z++) {
                    for (x = 1; x < ut_max; x++) {
                        u16 item = ut[z * 16 + x];

                        if (ROOM_IS_FTR(item)) {
                            s32 idx = ROOM_FTR_IDX(item);
                            s32 series = D_809286CC_jp[idx].series;

                            if (series != theme_idx) {
                                obstacles++;
                            }
                        }
                    }
                }
            }
        }
    }

    if (obstacles != 0 && theme_completed != 0) {
        s32 penalty = obstacles * 4000;
        *points -= penalty;
        D_80929628_jp |= 0x80ULL;
    }
}

s32 func_8092651C_jp(s32 x, s32 z, s32 direction, s32 size) {
    switch (direction) {
        case 0:
            if (size == 0) {
                if (z == 4) return 1;
            } else if (size == 1) {
                if (z == 6) return 1;
            } else if (size == 2) {
                if (z == 8) return 1;
            }
            return 0;

        case 1:
            if (size == 0) {
                if (x == 4) return 1;
            } else if (size == 1) {
                if (x == 6) return 1;
            } else if (size == 2) {
                if (x == 8) return 1;
            }
            return 0;

        case 2:
            if (z == 1) { return 1; }
            return 0;

        case 3:
            if (x == 1) { return 1; }
            return 0;
    }

    return 0;
}

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/other_ovl/ovl__0081D9D0/ovl__0081D9D0/func_80926628_jp.s")

void func_8092680C_jp(s32* points, u16** layers, s32 ut_max) {
    s32 layer;
    s32 lucky = 0;
    s32 x;
    s32 z;
    u16* ut;

    for (layer = 0; layer < 2; layer++) {
        ut = layers[layer];

        if (ut != NULL) {
            u16 item;

            for (z = 1; z < ut_max; z++) {
                for (x = 1; x < ut_max; x++) {
                    item = ut[z * 16 + x];

                    if (ROOM_IS_FTR(item) &&
                        D_809286CC_jp[ROOM_FTR_IDX(item)].is_lucky) {
                        lucky++;
                    }
                }
            }
        }
    }

    *points += lucky * 777;
}

/* GameCube equivalent: mMkRm_EvaluateSetSeriesComplete. Native score and series limits retained. */
s32 func_80926A08_jp(s32* points) {
    s32 i;
    s32 set_series_complete = FALSE;
    for (i = 0; i < 55; i++) {
        if (D_809283B0_jp[i].type == 3) {
            s32 ftr_in_set = D_809283B0_jp[i].num_ftr;
            if (ftr_in_set != 0) {
                u32 perfect_bit = 0;
                s32 j;
                u32 complete_bit = B_80929750_jp[i];
                s32 bits;
                for (j = 0; j < ftr_in_set; j++) {
                    perfect_bit |= 1 << j;
                }
                bits = complete_bit & perfect_bit;
                if (perfect_bit == bits) {
                    points[0] += ftr_in_set * 3000;
                    D_80929628_jp |= 0x100000000ULL;
                    set_series_complete = TRUE;
                }
            }
        }
    }
    return set_series_complete;
}

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/other_ovl/ovl__0081D9D0/ovl__0081D9D0/func_80926B34_jp.s")

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/other_ovl/ovl__0081D9D0/ovl__0081D9D0/func_80926FA0_jp.s")

/* GameCube equivalent: mMkRm_EvaluateNessBounos. Native score and series limits retained. */
void func_8092726C_jp(s32* points) {
    const s32 perfect_bit = 0x1F;
    u32 total_necessities = 0;
    s32 series;

    for (series = 0; series < 55; series++) {
        if (D_809283B0_jp[series].type == 1) {
            u32 series_ftr = B_80929750_jp[series];

            total_necessities |= series_ftr;

            if ((series_ftr & perfect_bit) == perfect_bit) {
                points[0] += 16000;
                D_80929628_jp |= 0x2ULL;
                return;
            }
        }
    }

    if ((total_necessities & perfect_bit) == perfect_bit) {
        points[0] += 4400;
        D_80929628_jp |= 0x1ULL;
    }
}

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/other_ovl/ovl__0081D9D0/ovl__0081D9D0/func_809274F8_jp.s")

/* GameCube equivalent: mMkRm_InitSearchTable. Native score and series limits retained. */
void func_809277F8_jp(void) {
    u32* search_table_p = B_80929750_jp;
    s32 series;
    series = 55;
    while (series--) {
        *search_table_p++ = 0;
    }
}

void func_80927820_jp(s32 series) {
    s32 i;
    s32 group_idx = 5;
    s32 num_ftr = 0;

    for (i = 0; i < 947; i++) {
        if (series == D_809286CC_jp[i].series) {
            if (D_809286CC_jp[i].group_idx >= 5) {
                D_809286CC_jp[i].group_idx = group_idx;
                group_idx++;
            }

            num_ftr++;
        }
    }

    D_809283B0_jp[series].num_ftr = num_ftr;
}

void func_80927A18_jp(s32 series) {
    s32 i;
    s32 group_idx = 0;
    s32 num_ftr = 0;

    for (i = 0; i < 947; i++) {
        if (series == D_809286CC_jp[i].series) {
            D_809286CC_jp[i].group_idx = group_idx;
            group_idx++;
            num_ftr++;
        }
    }

    D_809283B0_jp[series].num_ftr = num_ftr;
}

void func_80927BB4_jp(s32 series) {
    s32 i;
    s32 group_idx = 0;
    s32 num_ftr = 0;

    for (i = 0; i < 947; i++) {
        if (series == D_809286CC_jp[i].series) {
            D_809286CC_jp[i].group_idx = group_idx;
            group_idx++;
            num_ftr++;
        }
    }

    D_809283B0_jp[series].num_ftr = num_ftr;
}

void func_80927D50_jp(s32 series) {
    s32 i;
    s32 group_idx = 0;
    s32 num_ftr = 0;

    for (i = 0; i < 947; i++) {
        if (series == D_809286CC_jp[i].series) {
            D_809286CC_jp[i].group_idx = group_idx;
            group_idx++;
            num_ftr++;
        }
    }

    D_809283B0_jp[series].num_ftr = num_ftr;
}

void func_80927EEC_jp(void) {
    s32 series;

    for (series = 0; series < 55; series++) {
        s32 type = D_809283B0_jp[series].type;

        if (type >= 0 && type < 4) {
            D_80929730_jp[type](series);
        }
    }
}

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/other_ovl/ovl__0081D9D0/ovl__0081D9D0/func_80927F6C_jp.s")

void func_8092817C_jp(u16** layers, s32 ut_max) {
    func_809277F8_jp();
    func_80927EEC_jp();
    func_80927F6C_jp(layers, ut_max);
}

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/other_ovl/ovl__0081D9D0/ovl__0081D9D0/func_809281B8_jp.s")
