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


void func_8089A350_jp(Submenu* submenu, MenuInfo* menu, u16* date) {
    submenu->unk_2C->moveChgBase((struct_mSM_move_chg_base_arg0*)menu, 4);
    common_data.privateInfo->birthday.month = date[0];
    common_data.privateInfo->birthday.day = date[1];
    sAdo_SysTrgStart(2);
}

void func_8089A3C4_jp(Submenu* submenu, MenuInfo* menu) {
    submenu->unk_2C->moveMove(submenu, (struct_mSM_move_Move_arg1*)menu);
}

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/submenu/ovl__0079DA50/ovl__0079DA50/func_8089A3F4_jp.s")

void func_8089A5F4_jp(Submenu* submenu, MenuInfo* menu) {
    submenu->unk_2C->moveEnd(submenu, (struct_mSM_return_func_arg1*)menu);
}

extern void (*D_8089AC38_jp[])(Submenu*, MenuInfo*);

void func_8089A624_jp(Submenu* submenu) {
    MenuInfo* menu = &submenu->unk_2C->unk_10088[SUBMENU_PROGRAM_9];
    menu->unk_0C(submenu);
    D_8089AC38_jp[menu->procStatus](submenu, menu);
}

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/submenu/ovl__0079DA50/ovl__0079DA50/func_8089A684_jp.s")

extern void func_8089A684_jp(Submenu*, MenuInfo*, Game_Play*);

void func_8089AA90_jp(Submenu* submenu, Game_Play* game) {
    MenuInfo* menu = &submenu->unk_2C->unk_10088[SUBMENU_PROGRAM_9];
    menu->unk_10(submenu, game);
    func_8089A684_jp(submenu, menu, game);
}

void func_8089A624_jp(Submenu*);
void func_8089AA90_jp(Submenu*, Game_Play*);

void func_8089AAE4_jp(Submenu* submenu) {
    struct_8085E9B0_unk_10670* control = &submenu->unk_2C->unk_10670;
    control->unk_00 = func_8089A624_jp;
    control->unk_04 = func_8089AA90_jp;
}

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/submenu/ovl__0079DA50/ovl__0079DA50/func_8089AB14_jp.s")

extern struct_func_8085D43C_jp_arg2 D_8089AC64_jp;
extern u8 B_8089AC70_jp[];
void func_8089AB14_jp(Submenu*);

void func_8089AB8C_jp(Submenu* submenu) {
    struct_8085E9B0* overlay = submenu->unk_2C;
    if (overlay->unk_10710 == NULL) {
        submenu->unk_2C->unk_106CC(submenu, &overlay->unk_10088[SUBMENU_PROGRAM_9].resources, &D_8089AC64_jp);
        overlay->unk_10710 = B_8089AC70_jp;
    }
    func_8089AB14_jp(submenu);
    func_8089AAE4_jp(submenu);
}

void func_8089AC14_jp(Submenu* submenu) {
    submenu->unk_2C->unk_10710 = NULL;
}
