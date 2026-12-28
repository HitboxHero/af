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

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/submenu/ovl__0078AE30/ovl__0078AE30/func_80883268_jp.s")

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/submenu/ovl__0078AE30/ovl__0078AE30/func_80883308_jp.s")

void func_80883410_jp(Submenu* submenu, MenuInfo* menu) {
    submenu->unk_2C->moveMove(submenu, (struct_mSM_move_Move_arg1*)menu);
}

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/submenu/ovl__0078AE30/ovl__0078AE30/func_80883440_jp.s")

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

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/submenu/ovl__0078AE30/ovl__0078AE30/func_808837D4_jp.s")

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/submenu/ovl__0078AE30/ovl__0078AE30/func_80883960_jp.s")

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/submenu/ovl__0078AE30/ovl__0078AE30/func_80883B40_jp.s")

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
