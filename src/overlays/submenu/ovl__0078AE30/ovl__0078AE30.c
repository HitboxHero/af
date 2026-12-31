#include "gfx.h"
#include "6B3DC0.h"
#include "sys_matrix.h"
#include "global.h"
#include "m_submenu.h"
#include "overlays/submenu/submenu_ovl/m_submenu_ovl.h"
#include "overlays/gamestates/ovl_play/m_play.h"
#include "overlays/submenu/hand_ovl/m_hand_ovl.h"
#include "m_bgm.h"
#include "m_common_data.h"
#include "audio.h"
#include "6C97F0.h"
#include "m_cpak.h"
#include "s_cpak.h"
#include "padmgr.h"

typedef struct_8085E9B0_unk_10088 MenuInfo;


void func_808831A0_jp(lbRTC_time_c* time, u16* fields) {
    time->year = fields[0] + 2000;
    time->month = fields[1];
    time->day = fields[2];
    time->hour = fields[3];
    time->min = fields[4];
    time->sec = 0;
}

void func_808831D8_jp(u16* dest, u16* src) {
    s32 i;
    for (i = 0; i < 5; i++, dest++, src++) {
        *dest = *src;
    }
}

typedef struct NativeClockFields {
    u16 year, month, day, hour, minute;
} NativeClockFields;

typedef char NativeClockFieldsSizeCheck[(sizeof(NativeClockFields) == 0xA) ? 1 : -1];
typedef char NativeClockHourOffsetCheck[(offsetof(NativeClockFields, hour) == 6) ? 1 : -1];

s32 func_80883210_jp(Submenu* submenu) {
    NativeClockFields* clock = submenu->unk_2C->unk_106F4;
    s32 hour = clock->hour;
    s32 minutes;
    if (hour >= 12) {
        minutes = hour * 60 + clock->minute - 720;
    } else {
        minutes = hour * 60 + clock->minute;
    }
    return minutes;
}

typedef union NativeClockValues {
    NativeClockFields fields;
    u16 values[5];
} NativeClockValues;

typedef struct NativeClockOverlay {
    NativeClockValues clock;
    u8 unk_0A[2];
    s32 selectedIndex;
    u16 savedMinute;
    u16 inputDisabled;
} NativeClockOverlay;
typedef char NativeClockSavedMinuteCheck[(offsetof(NativeClockOverlay, savedMinute) == 0x10) ? 1 : -1];
typedef char NativeClockInputDisabledCheck[(offsetof(NativeClockOverlay, inputDisabled) == 0x12) ? 1 : -1];

void func_80883268_jp(Submenu* submenu) {
    NativeClockOverlay* clock = submenu->unk_2C->unk_106F4;
    s32 minute = func_80883210_jp(submenu);
    s32 nowMinute;
    s32 oldMinute;

    oldMinute = clock->savedMinute;
    nowMinute = oldMinute + 12;

    if (nowMinute >= 720) {
        nowMinute -= 720;
    }

    if ((oldMinute < minute && minute <= nowMinute) ||
        (oldMinute > nowMinute &&
         (oldMinute < minute || minute <= nowMinute))) {
        nowMinute = minute;
        clock->inputDisabled = FALSE;
        sAdo_SysLevStop(0xA);
        sAdo_SysTrgStart(0x41B);
    }

    clock->savedMinute = nowMinute;
}

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/submenu/ovl__0078AE30/ovl__0078AE30/func_80883308_jp.s")

void func_80883410_jp(Submenu* submenu, MenuInfo* menu) {
    submenu->unk_2C->moveMove(submenu, (struct_mSM_move_Move_arg1*)menu);
}

void func_80883308_jp(Submenu* submenu, MenuInfo* menu);

void func_80883440_jp(Submenu* submenu, MenuInfo* menu) {
    NativeClockOverlay* clock = submenu->unk_2C->unk_106F4;
    u32 trigger = submenu->unk_2C->unk_10670.unk_1C;

    if (clock->inputDisabled == TRUE) {
        func_80883268_jp(submenu);
    } else if (trigger & 0x1000) {
        func_80883308_jp(submenu, menu);
    } else if (trigger & 0x4002) {
        if (clock->selectedIndex > 0) {
            sAdo_SysTrgStart(0x1003);
            clock->selectedIndex--;
        }
    } else if (trigger & 0x8001) {
        if (clock->selectedIndex == 5) {
            if (!(trigger & 1)) {
                func_80883308_jp(submenu, menu);
            }
        } else {
            clock->selectedIndex++;

            if (clock->selectedIndex == 5) {
                u16 minute = func_80883210_jp(submenu);

                if (clock->savedMinute != minute) {
                    clock->inputDisabled = TRUE;
                    sAdo_SysLevStart(0xA);
                }
            }

            sAdo_SysTrgStart(0xD);
        }
    } else if (trigger & 0xC) {
        if (clock->selectedIndex != 5) {
            lbRTC_time_c time;
            u16 values[5];
            s32 index = clock->selectedIndex;

            func_808831D8_jp(values, clock->clock.values);

            if (trigger & 8) {
                values[index]++;

                if (index == 0 && values[0] >= 31) {
                    values[0] = 1;
                }
            } else if (trigger & 4) {
                if (values[index] > 0) {
                    values[index]--;

                    if (index == 0 && values[index] <= 0) {
                        values[0] = 30;
                    }
                } else if (index == 3) {
                    values[3] = 23;
                } else if (index == 4) {
                    values[4] = 59;
                }
            }

            func_808831A0_jp(&time, values);

            if (!lbRTC_IsValidTime(&time)) {
                if (index == 0) {
                    values[2] = 28;
                } else if ((index == 1 && values[1] > 0 &&
                            values[1] < 13) ||
                           ((trigger & 4) && index == 2)) {
                    time.day = 31;

                    while (!lbRTC_IsValidTime(&time)) {
                        time.day--;
                    }

                    values[2] = time.day;
                } else if (trigger & 8) {
                    if (index == 1 || index == 2) {
                        values[index] = 1;
                    } else {
                        values[index] = 0;
                    }
                } else if (index == 1) {
                    values[1] = 12;
                }
            }

            func_808831D8_jp(clock->clock.values, values);
            sAdo_SysTrgStart(1);
        }
    }
}


void func_80883720_jp(Submenu* submenu, MenuInfo* menu) {
    if (menu->unk_38 == 1) {
        mNtc_auto_nwrite_time_ct();
    }
    submenu->unk_2C->moveEnd(submenu, (struct_mSM_return_func_arg1*)menu);
}

extern void (*D_808841C0_jp[])(Submenu*, MenuInfo*);

void func_80883774_jp(Submenu* submenu) {
    MenuInfo* menu = &submenu->unk_2C->unk_10088[SUBMENU_PROGRAM_3];
    menu->unk_0C(submenu);
    D_808841C0_jp[menu->procStatus](submenu, menu);
}

extern Gfx D_C001C70[];
extern Gfx D_C001D08[];

void func_808837D4_jp(
    Submenu* submenu, GraphicsContext* gfx,
    MenuInfo* menu, f32 x, f32 y) {
    s32 s;
    s32 t;

    Matrix_translate(x * 16.0f, y * 16.0f,
                     140.0f, MTXMODE_NEW);
    Matrix_scale(16.0f, 16.0f, 1.0f, MTXMODE_APPLY);

    {
        OPEN_POLY_OPA_DISP(gfx);

        gSPSegment(__polyOpa++, 0xC, menu->resources);
        gSPDisplayList(__polyOpa++, D_C001C70);
        gSPMatrix(__polyOpa++, _Matrix_to_Mtx_new(gfx),
                  G_MTX_NOPUSH | G_MTX_LOAD |
                  G_MTX_MODELVIEW);

        gDPTileSync(__polyOpa++);

        s = (s32)(-submenu->unk_2C->unk_10670.unk_28 * 2.0f) & 0x7F;
        t = (s32)(-submenu->unk_2C->unk_10670.unk_2C * 2.0f) & 0x7F;

        gDPSetTileSize(__polyOpa++, G_TX_RENDERTILE,
                       s, t, s + 124, t + 124);
        gSPDisplayList(__polyOpa++, D_C001D08);

        CLOSE_POLY_OPA_DISP(gfx);
    }
}

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/submenu/ovl__0078AE30/ovl__0078AE30/func_80883960_jp.s")

extern u8 D_808841E0_jp[];
extern u8 D_808841EC_jp[];
extern u8 D_808841FC_jp[];
extern u8 D_80884204_jp[];

extern s32 D_80884208_jp[3];
extern s32 D_80884214_jp[3];
extern f32 D_FLT_80884220_jp[5][2];

void func_80883B40_jp(Submenu* submenu, Game_Play* play,
                      f32 x, f32 y) {
    s32* color;
    u8 str[2];
    NativeClockOverlay* clock = submenu->unk_2C->unk_106F4;
    f32 (*pos)[2] = D_FLT_80884220_jp;
    u16* values;
    int i;
    f32 baseY = -y;

    func_80090E98_jp(
        &play->state, D_808841E0_jp, 9,
        x + 133.0f, baseY + 83.0f,
        255, 255, 255, 255,
        FALSE, FALSE, 0.875f, 0.875f, 0);

    func_80090E98_jp(
        &play->state, D_808841EC_jp, 14,
        x + 83.0f, baseY + 115.0f,
        75, 0, 75, 255,
        FALSE, FALSE, 0.875f, 0.875f, 0);

    func_80090E98_jp(
        &play->state, D_808841FC_jp, 5,
        x + 114.0f, baseY + 137.0f,
        75, 0, 75, 255,
        FALSE, FALSE, 0.875f, 0.875f, 0);

    for (i = 0, values = clock->clock.values; i < 5; i++, values++, pos++) {
        mFont_UnintToString(
            (char*)str, *values, 2,
            FALSE, TRUE);

        if (i == clock->selectedIndex) {
            color = D_80884208_jp;
        } else {
            color = D_80884214_jp;
        }

        func_80090E98_jp(
            &play->state, str, 2,
            (*pos)[0] + x, (*pos)[1] + baseY,
            color[0], color[1], color[2], 255,
            FALSE, FALSE, 0.875f, 0.875f, 0);
    }

    if (clock->selectedIndex == 5) {
        color = D_80884208_jp;
    } else {
        color = D_80884214_jp;
    }

    func_80090E98_jp(
        &play->state, D_80884204_jp, 3,
        180.0f + x,
        120.0f - ((y + 59.0f) - 79.0f),
        color[0], color[1], color[2], 255,
        FALSE, FALSE, 0.875f, 0.875f, 0);
}

extern void func_808837D4_jp(Submenu*, GraphicsContext*, MenuInfo*, f32, f32);
extern void func_80883960_jp(Submenu*, GraphicsContext*, f32, f32);
extern void func_80883B40_jp(Submenu*, Game_Play*, f32, f32);

void func_80883E74_jp(Submenu* submenu, Game_Play* game, MenuInfo* menu) {
    GraphicsContext* gfx = game->state.gfxCtx;
    f32 x = menu->unk_18;
    f32 y = menu->unk_1C;
    func_808837D4_jp(submenu, gfx, menu, x, y);
    func_80883960_jp(submenu, gfx, x, y);
    submenu->unk_2C->setCharMatrix(gfx);
    func_80883B40_jp(submenu, game, x, y);
}

extern void func_80883E74_jp(Submenu*, Game_Play*, MenuInfo*);

void func_80883F08_jp(Submenu* submenu, Game_Play* game) {
    MenuInfo* menu = &submenu->unk_2C->unk_10088[SUBMENU_PROGRAM_3];
    menu->unk_10(submenu, game);
    func_80883E74_jp(submenu, game, menu);
}

void func_80883774_jp(Submenu*);
void func_80883F08_jp(Submenu*, Game_Play*);

void func_80883F5C_jp(Submenu* submenu) {
    struct_8085E9B0_unk_10670* control = &submenu->unk_2C->unk_10670;
    control->unk_00 = func_80883774_jp;
    control->unk_04 = func_80883F08_jp;
}

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/submenu/ovl__0078AE30/ovl__0078AE30/func_80883F8C_jp.s")

extern struct_func_8085D43C_jp_arg2 D_80884248_jp;
extern u8 B_80884250_jp[];
void func_80883F8C_jp(Submenu*);

void func_80884120_jp(Submenu* submenu) {
    struct_8085E9B0* overlay = submenu->unk_2C;
    if (overlay->unk_106F4 == NULL) {
        submenu->unk_2C->unk_106CC(submenu, &overlay->unk_10088[SUBMENU_PROGRAM_3].resources, &D_80884248_jp);
        overlay->unk_106F4 = B_80884250_jp;
    }
    func_80883F8C_jp(submenu);
    func_80883F5C_jp(submenu);
}

void func_808841A8_jp(Submenu* submenu) {
    submenu->unk_2C->unk_106F4 = NULL;
}
