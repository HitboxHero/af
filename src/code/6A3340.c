#include "m_field_info.h"
#include "global.h"
#include "m_demo.h"
#include "m_event.h"
#include "m_common_data.h"
#include "game.h"
#include "libu64/gfxprint.h"

extern s32 D_80104F9C_jp;
extern s32 D_80104FB4_jp;
extern s32 D_8010500C_jp;
extern s32 B_80139F70_jp[10];

#define status_edge D_80104F9C_jp
#define n_rumor D_8010500C_jp
#define rumor_table B_80139F70_jp
#define event_keep_flags ((u32*)common_data.unk_107B8) /* native event bitset begins at 0x107B8 */


void func_8007F6A0_jp(s32* blockX, s32* blockZ) {
    s32 scene = common_data.doorData.nextSceneId;

    if (scene == 0) {
        *blockX = 3;
        *blockZ = 2;

        if (common_data.clip.demo_clip != NULL &&
            common_data.clip.demo_clip->type == 2) {
            *blockZ = 1;
        }
    } else if (scene == 8) {
        *blockX = common_data.doorData.exitPos.x / 640;
        *blockZ = common_data.doorData.exitPos.z / 640;
    }
}
extern s32 D_80104FB0_jp;
extern void func_8007F6A0_jp(s32*, s32*);
extern void func_8007E60C_jp(void);
extern void func_8007D9C8_jp(void);
extern void func_8007DBB0_jp(void);
extern s32 func_8007E780_jp(s32);
extern void func_8007ED70_jp(void);
extern void func_8007F358_jp(Event*);
extern void func_8007EF18_jp(Event*);
extern void func_800806A0_jp(void);

#define init_event func_8007F764_jp

void init_event(Event* event, s32 mode) {
    event->month = 99;
    event->day = 99;
    event->hour = 99;
    event->unk_03 = 0;
    event->unk_02 = 0;
    event->changed_num = 0;
    event->block_z = 0;
    event->block_x = 0;
    func_8007F6A0_jp(&event->block_x, &event->block_z);
    D_80104FB0_jp = 0;
    D_80104FB4_jp = 0;
    func_8007E60C_jp();
    if (mode != 0) {
        func_8007D9C8_jp();
        func_8007DBB0_jp();
        if (func_8007E780_jp(0)) {
            common_data.save.unk_0EE40[1] = 1;
        }
        func_8007ED70_jp();
        if (mEv_LivePlayer(common_data.playerNumber)) {
            func_8007F358_jp(event);
            event->month = common_data.time.rtcTime.month;
            event->day = common_data.time.rtcTime.day;
            event->hour = common_data.time.rtcTime.hour;
            func_8007EF18_jp(event);
            func_800806A0_jp();
        }
    }
}
extern s32 func_8007F318_jp(void);
void mEv_init(Event* event) {
    s32 mode = 0;
    if (!mEv_CheckTitleDemo()) {
        if (func_8007F318_jp()) {
            mode = 1;
        }
    }
    init_event(event, mode);
}
void mEv_init_force(void* event) {
    s32 mode = 0;
    if (!mEv_CheckTitleDemo()) {
        mode = 2;
    }
    init_event(event, mode);
}
#pragma GLOBAL_ASM("asm/jp/nonmatchings/code/6A3340/mEv_2nd_init.s")
#pragma GLOBAL_ASM("asm/jp/nonmatchings/code/6A3340/func_8007F950_jp.s")
/* Native runtime; GameCube mEv_run. */
extern s32 func_8007F950_jp(void);
extern void func_8007E690_jp(void);
void mEv_run(Event* event) {
    status_edge = 0;

    if (mEv_CheckTitleDemo() == 0) {
        if (common_data.save.sceneNo == 0x0F ||
            common_data.save.sceneNo == 0x10 ||
            common_data.save.sceneNo == 0x13 ||
            common_data.save.sceneNo == 0x1B ||
            common_data.save.sceneNo == 0x1C ||
            common_data.save.sceneNo == 0x22) {
            return;
        }

        if (mFI_CheckPlayerWade(1) == TRUE) {
            mFI_GetNextBlockNum(
                &event->block_x, &event->block_z);
        }

        if (mDemo_CheckDemo() == FALSE &&
            func_8007F950_jp() &&
            mEv_LivePlayer(common_data.playerNumber)) {
            u8 day;
            u8 hour;
            hour = common_data.time.rtcTime.hour;
            day = common_data.time.rtcTime.day;

            if (event->day != day) {
                func_8007D9C8_jp();

                event->unk_03 = 2;

                func_8007E690_jp();
                func_8007ED70_jp();
                func_8007F358_jp(event);

                event->month =
                    common_data.time.rtcTime.month;
                event->day = day;
                event->hour = hour;

                func_8007EF18_jp(event);
                mEv_2nd_init(event);
            } else if (event->hour != hour) {
                event->hour = hour;
                event->unk_03 = 1;

                func_8007EF18_jp(event);
            } else if (mFI_CheckPlayerWade(3) == TRUE) {
                func_8007EF18_jp(event);
            }

            if (D_80104FB0_jp != 0) {
                D_80104FB0_jp = 0;
                func_800806A0_jp();
            }
        }

        if (D_80104FB4_jp != 0) {
            D_80104FB4_jp--;

            if (D_80104FB4_jp < 0 ||
                D_80104FB4_jp > 4) {
                D_80104FB4_jp = 0;
            }
        }
    }
}
#pragma GLOBAL_ASM("asm/jp/nonmatchings/code/6A3340/mEv_finish.s")
#pragma GLOBAL_ASM("asm/jp/nonmatchings/code/6A3340/mEv_check_schedule.s")
#pragma GLOBAL_ASM("asm/jp/nonmatchings/code/6A3340/func_8007FD40_jp.s")
#pragma GLOBAL_ASM("asm/jp/nonmatchings/code/6A3340/mEv_set_status.s")
#pragma GLOBAL_ASM("asm/jp/nonmatchings/code/6A3340/func_8007FE0C_jp.s")
#pragma GLOBAL_ASM("asm/jp/nonmatchings/code/6A3340/mEv_clear_status.s")
#pragma GLOBAL_ASM("asm/jp/nonmatchings/code/6A3340/func_8007FEBC_jp.s")
#pragma GLOBAL_ASM("asm/jp/nonmatchings/code/6A3340/mEv_check_status.s")
s32 mEv_check_status_edge(s16 status) {
    /* The original uses OR, not AND. Preserve its behavior here. */
    return (status_edge | status) ? TRUE : FALSE;
}
void mEv_set_keep(s32 event) {
    u32 flags = event_keep_flags[event >> 5];
    flags |= 1U << (event & 31);
    event_keep_flags[event >> 5] = flags;
}
void mEv_clear_keep(s32 event) {
    u32 flags = event_keep_flags[event >> 5];
    flags &= ~(1U << (event & 31));
    event_keep_flags[event >> 5] = flags;
}
#pragma GLOBAL_ASM("asm/jp/nonmatchings/code/6A3340/func_80080040_jp.s")
#pragma GLOBAL_ASM("asm/jp/nonmatchings/code/6A3340/func_80080080_jp.s")
#pragma GLOBAL_ASM("asm/jp/nonmatchings/code/6A3340/func_80080200_jp.s")
#pragma GLOBAL_ASM("asm/jp/nonmatchings/code/6A3340/mEv_get_save_area.s")
#pragma GLOBAL_ASM("asm/jp/nonmatchings/code/6A3340/func_800804AC_jp.s")
#pragma GLOBAL_ASM("asm/jp/nonmatchings/code/6A3340/func_800806A0_jp.s")
#pragma GLOBAL_ASM("asm/jp/nonmatchings/code/6A3340/func_800807E0_jp.s")
#pragma GLOBAL_ASM("asm/jp/nonmatchings/code/6A3340/func_800808E0_jp.s")
#pragma GLOBAL_ASM("asm/jp/nonmatchings/code/6A3340/func_80080A50_jp.s")
#pragma GLOBAL_ASM("asm/jp/nonmatchings/code/6A3340/func_80080C68_jp.s")
#pragma GLOBAL_ASM("asm/jp/nonmatchings/code/6A3340/func_80080D68_jp.s")
#pragma GLOBAL_ASM("asm/jp/nonmatchings/code/6A3340/func_80080F0C_jp.s")
#pragma GLOBAL_ASM("asm/jp/nonmatchings/code/6A3340/func_8008114C_jp.s")
#pragma GLOBAL_ASM("asm/jp/nonmatchings/code/6A3340/func_80081360_jp.s")
void mEv_clear_rumor(void) {
    n_rumor = 0;
}
s32 mEv_spread_rumor(s32 type) {
    rumor_table[n_rumor++] = type;
    return n_rumor;
}
s32 func_80081460_jp(void) {
    u32 count = n_rumor;
    u32 index;
    if (count == 0) {
        return 0;
    }
    index = (u32)gamePT->frameCounter % count;
    return rumor_table[index] | 0x60000000;
}
#pragma GLOBAL_ASM("asm/jp/nonmatchings/code/6A3340/func_800814B8_jp.s")
s32 mEv_LivePlayer(u32 player) {
    if (mEv_CheckTitleDemo()) {
        return FALSE;
    }
    if (common_data.unk_10A68 != 0) {
        return FALSE;
    }
    if (player < 4) {
        if (func_8007D318_jp(0x20000016 + player) == TRUE || func_8007D318_jp(0x20000006 + player) == TRUE) {
            return FALSE;
        }
    } else if (player < 5) {
        if (func_8007D318_jp(0x20000016 + player) == TRUE) {
            return FALSE;
        }
    } else {
        return FALSE;
    }
    return TRUE;
}
s32 mEv_ArbeitPlayer(u32 player) {
    if (player < 4 && (func_8007D318_jp(0x20000002 + player) == TRUE || func_8007D318_jp(0x2000000A + player) == TRUE)) {
        return TRUE;
    }
    return FALSE;
}
#pragma GLOBAL_ASM("asm/jp/nonmatchings/code/6A3340/func_8008172C_jp.s")
s32 mEv_GetMonth(Event* event) {
    return event->month;
}
s32 mEv_GetDay(Event* event) {
    return event->day;
}
s32 mEv_GetHour(Event* event) {
    return event->hour;
}
typedef struct EventToday {
    s32 type;
    u32 active_hours;
    u16 begin_date;
    u16 end_date;
    s16 status;
    u16 unk_0E;
} EventToday;

extern EventToday B_80139F98_jp[16];
extern const char RO_STR_80116AAC_jp[];
extern const char RO_STR_80116AB0_jp[];

void mEv_debug_print4f(gfxprint* print) {
    s32 i;
    s32 event_idx = 0;
    for (i = 0; i < 16; i++) {
        EventToday* ev = &B_80139F98_jp[i];
        if (ev->type != -1 && mEv_check_status(ev->type, 1)) {
            gfxprint_color(print, 245, 200, 170, 255);
            gfxprint_locate8x8(print, 3 + event_idx * 3, 5);
            gfxprint_printf(print, RO_STR_80116AAC_jp, ev->type);
            event_idx++;
            if (event_idx >= 9) {
                if (mEv_check_status(ev->type, 0x20) == FALSE) {
                    gfxprint_color(print, 245, 150, 120, 255);
                } else if (mEv_check_status(ev->type, 0x10)) {
                    gfxprint_color(print, 180, 150, 160, 255);
                } else {
                    gfxprint_color(print, 140, 120, 120, 255);
                }
                gfxprint_locate8x8(print, 9 + event_idx * 3, 5);
                gfxprint_printf(print, RO_STR_80116AB0_jp);
                break;
            }
        }
    }
}
#pragma GLOBAL_ASM("asm/jp/nonmatchings/code/6A3340/mEv_sp_debug_print4f.s")
s32 func_80081B98_jp(Event* event) {
    return event->changed_num;
}
#pragma GLOBAL_ASM("asm/jp/nonmatchings/code/6A3340/func_80081BA4_jp.s")
#pragma GLOBAL_ASM("asm/jp/nonmatchings/code/6A3340/func_80081D24_jp.s")
s32 mEv_someone_died(void) {
    return D_80104FB4_jp;
}
void func_80081E48_jp(s32 type) {
    *(s32*)(common_data.save.unk_0EE40 + 0x10C) = type;
}
