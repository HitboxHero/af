#include "m_ledit_ovl.h"
#include "../submenu_ovl/m_submenu_ovl.h"
#include "../ovl__0078CB80/ovl__0078CB80.h"
#include "m_lib.h"
#include "m_common_data.h"
#include "m_std_dma.h"

typedef struct LeditWindow {
    s32 maxLength;
    u8 unk_04[0x24];
} LeditWindow;

extern LeditWindow D_80884D70_jp[];
extern u8 D_6000000[];
extern u8 D_6001628[];
extern u8 D_10F4000[];

extern u8 B_80884E60_jp[];
extern u8 B_80885088_jp[];
extern void (*D_80884E20_jp[])(Submenu*, struct_8085E9B0_unk_10088*);
extern struct_func_8085D43C_jp_arg2 D_80884E38_jp;

void func_80884514_jp(Submenu* submenu, struct Game_Play* play, struct_8085E9B0_unk_10088* menuInfo);
void func_80884B30_jp(Submenu* submenu);

void func_80884340_jp(Submenu* submenu, struct_mSM_move_Move_arg1* menuInfo) {
    submenu->unk_2C->moveMove(submenu, menuInfo);
}

void func_80884370_jp(Submenu* submenu, struct_8085E9B0_unk_10088* menuInfo) {
    struct_8085E9B0_unk_10088* editorMenu = &submenu->unk_2C->unk_10088[SUBMENU_PROGRAM_10];
    s32 end = MSM_MOVE_PROC_END;

    if (editorMenu->nextProc == end) {
        submenu->unk_2C->moveChgBase((struct_mSM_move_chg_base_arg0*)menuInfo, end);
        if (menuInfo->unk_38 == 4) {
            Editor* editor = submenu->unk_2C->editor;
            u8* name = B_80884E60_jp;
            s32 i;

            if (editor != NULL) {
                for (i = 0; i < 55; i++) {
                    if (mem_cmp(name, editor->inputStr, 10)) {
                        submenu->unk_E0 = 0x2A00 + i;
                        break;
                    }
                    name += 10;
                }
                if (i == 55) {
                    submenu->unk_E0 = 0x2A37;
                }
            } else {
                submenu->unk_E0 = 0x2A37;
            }
        } else if (menuInfo->unk_38 == 2) {
            mem_copy((u8*)menuInfo->unk_40, B_80885088_jp, 4);
        }
    }
}

void func_80884484_jp(Submenu* submenu, struct_mSM_return_func_arg1* menuInfo) {
    submenu->unk_2C->moveEnd(submenu, menuInfo);
}

void func_808844B4_jp(Submenu* submenu) {
    struct_8085E9B0_unk_10088* menuInfo = &submenu->unk_2C->unk_10088[SUBMENU_PROGRAM_LEDIT];

    menuInfo->unk_0C(submenu);
    D_80884E20_jp[menuInfo->procStatus](submenu, menuInfo);
}

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/submenu/ledit_ovl/m_ledit_ovl/func_80884514_jp.s")

void func_80884AAC_jp(Submenu* submenu, struct Game_Play* play) {
    struct_8085E9B0_unk_10088* menuInfo = &submenu->unk_2C->unk_10088[SUBMENU_PROGRAM_LEDIT];

    menuInfo->unk_10(submenu, play);
    func_80884514_jp(submenu, play, menuInfo);
}

void mLE_ledit_ovl_set_proc(Submenu* submenu) {
    struct_8085E9B0_unk_10670* control = &submenu->unk_2C->unk_10670;

    control->unk_00 = func_808844B4_jp;
    control->unk_04 = func_80884AAC_jp;
}

void func_80884B30_jp(Submenu* submenu) {
    struct_8085E9B0* overlay = submenu->unk_2C;
    struct_8085E9B0_unk_10088* menuInfo = &overlay->unk_10088[SUBMENU_PROGRAM_LEDIT];
    s32 maxLength;
    u8* str;

    overlay->animationFlag = 0;
    if (menuInfo->unk_38 == 0) {
        str = (u8*)common_data.privateInfo->playerId.playerName;
    } else if (menuInfo->unk_38 == 1) {
        str = (u8*)common_data.save.landInfo.name;
    } else if (menuInfo->unk_38 == 2) {
        str = B_80885088_jp;
    } else {
        str = (u8*)menuInfo->unk_40;
        if (menuInfo->unk_38 == 4) {
            DmaMgr_RequestSyncDebug(B_80884E60_jp, (u32)D_6001628 - (u32)D_6000000 + (u32)D_10F4000, 55 * 10,
                                    "../m_ledit_ovl.c", 525);
        }
    }
    maxLength = D_80884D70_jp[menuInfo->unk_38].maxLength;
    mem_clear(str, maxLength, ' ');
    menuInfo->procStatus = 0;
    menuInfo->nextProc = 2;
    menuInfo->transition = 5;
    mSM_open_submenu_new(submenu, SUBMENU_PROGRAM_10, 3, maxLength, (s32)str);
}

void mLE_ledit_ovl_construct(Submenu* submenu) {
    struct_8085E9B0* overlay = submenu->unk_2C;

    if (!overlay->leditExists) {
        overlay->leditExists = 1;
        submenu->unk_2C->unk_106CC(submenu, &overlay->unk_10088[SUBMENU_PROGRAM_LEDIT].resources, &D_80884E38_jp);
    }
    func_80884B30_jp(submenu);
    mLE_ledit_ovl_set_proc(submenu);
}

void mLE_ledit_ovl_destruct(Submenu* submenu) {
    submenu->unk_2C->leditExists = 0;
}
