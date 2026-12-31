#include "m_common_data.h"
#include "m_rcp.h"
#include "m_lib.h"
#include "global.h"
#include "m_submenu.h"
#include "overlays/submenu/submenu_ovl/m_submenu_ovl.h"
#include "overlays/gamestates/ovl_play/m_play.h"
#include "overlays/submenu/hand_ovl/m_hand_ovl.h"
#include "m_bgm.h"
#include "overlays/submenu/tag_ovl/m_tag_ovl.h"
#include "overlays/submenu/haniwaPortrait_ovl/m_haniwaPortrait_ovl.h"

typedef struct_8085E9B0_unk_10088 MenuInfo;


void func_8089AD40_jp(Submenu* submenu, MenuInfo* menu) {
    submenu->unk_2C->moveMove(submenu, (struct_mSM_move_Move_arg1*)menu);
}

void func_8089AD70_jp(Submenu* submenu, MenuInfo* menu) {
    TagCPMailView* cp = submenu->unk_2C->cpMail;
    s32 i;

    if (*(s32*)menu->unk_2C == 0) {
        submenu->unk_2C->tag->changeTag(
            submenu, 9, 0, 0.0f, 0.0f, 0);

        *(s32*)menu->unk_2C = 1;

        mSM_open_submenu_new(
            submenu, SUBMENU_PROGRAM_18, 0, 0, (s32)cp);

        menu->procStatus = 3;
    } else if (cp->pageMoveTimer != 0) {
        cp->pageMoveTimer--;

        menu->unk_1C =
            sinf_table(cp->pageMoveTimer * 0.1570796371f)
            * 100.0f;

        if (cp->pageMoveTimer == 10) {
            u8* order = (u8*)cp + offsetof(TagCPMailView, page);

            for (i = 0; i < 8; i++, order++) {
                if (cp->nextPage == *order) {
                    break;
                }
            }

            for (; i > 0; i--) {
                *order = order[-1];
                order--;
            }

            cp->page = cp->nextPage;
        } else if (cp->pageMoveTimer == 0) {
            menu->unk_1C = 0.0f;
            submenu->unk_2C->hand->setHand(submenu);
            submenu->unk_2C->tag->initItemWindow(submenu);
        }
    } else {
        submenu->unk_2C->unk_10670.tagMove(submenu, menu);
    }
}

void func_8089AF38_jp(Submenu* submenu, MenuInfo* menu) {
    TagCPMailView* cp = submenu->unk_2C->cpMail;
    MenuInfo* next =
        &submenu->unk_2C->unk_10088[menu->unk_14];

    if (next->procStatus == 0 && next->nextProc == 4) {
        if (next->unk_00 == 15) {
            if (next->unk_3C == 0) {
                mSM_open_submenu_new(
                    submenu, SUBMENU_PROGRAM_18,
                    1, 0, (s32)cp);
            } else if (next->unk_3C == 1) {
                menu->procStatus = 1;
            } else {
                cp->pendingChanged = 1;
                submenu->unk_2C->moveChgBase(
                    (struct_mSM_move_chg_base_arg0*)menu, 0);
            }
        } else if (next->unk_00 == 10) {
            menu->procStatus = 1;
            menu->nextProc = 1;
        } else if (next->unk_00 == 12) {
            menu->procStatus = 0;
            menu->transition = 3;
            menu->nextProc = 1;
        } else if (next->unk_38 == 1) {
            submenu->unk_2C->moveChgBase(
                (struct_mSM_move_chg_base_arg0*)menu, 0);
        } else {
            menu->procStatus = 1;
        }
    }
}

/* GameCube mCM_move_Wait, retaining native return and item-window states. */
void func_8089B088_jp(Submenu* submenu, MenuInfo* menu) {
    TagCPMailView* cp = submenu->unk_2C->cpMail;
    MenuInfo* next = &submenu->unk_2C->unk_10088[SUBMENU_PROGRAM_18];
    if (next->procStatus == 0 && next->nextProc == 4) {
        if (next->unk_38 == 5 || next->unk_38 == 8) {
            submenu->unk_DF = 0;
            cp->pendingChanged = 1;
            submenu->unk_2C->moveChgBase((struct_mSM_move_chg_base_arg0*)menu, 0);
        } else {
            submenu->unk_2C->tag->initItemWindow(submenu);
            menu->procStatus = 1;
        }
    }
}

void func_8089B148_jp(Submenu* submenu, MenuInfo* menu) {
    submenu->unk_2C->moveEnd(submenu, (struct_mSM_return_func_arg1*)menu);
}

extern void (*D_8089C050_jp[])(Submenu*, MenuInfo*);

void func_8089B178_jp(Submenu* submenu) {
    struct_8085E9B0* overlay = submenu->unk_2C;
    MenuInfo* menu = &overlay->unk_10088[SUBMENU_PROGRAM_17];

    menu->unk_0C(submenu);
    D_8089C050_jp[menu->procStatus](submenu, menu);

    if (menu->procStatus == 1) {
        overlay->animationFlag = TRUE;
    } else {
        overlay->animationFlag = FALSE;
    }
}

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/submenu/ovl__0079E430/ovl__0079E430/func_8089B218_jp.s")

f32 func_8089B474_jp(Submenu* submenu, MenuInfo* menu, s32 page) {
    TagCPMailView* cp = submenu->unk_2C->cpMail;
    if (cp->pageMoveTimer == 0 || cp->nextPage == page) {
        return menu->unk_1C;
    }
    return -menu->unk_1C;
}

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/submenu/ovl__0079E430/ovl__0079E430/func_8089B4B4_jp.s")

extern void func_8089B4B4_jp(Submenu*, MenuInfo*, Game_Play*, GraphicsContext*, s32, s32);

void func_8089BB00_jp(Submenu* submenu, MenuInfo* menu,
                      Game_Play* game) {
    GraphicsContext* gfx = game->state.gfxCtx;
    TagCPMailView* cp = submenu->unk_2C->cpMail;
    s32 i;
    s32 flag;
    u8* order = (u8*)cp + offsetof(TagCPMailView, page) + 7;

    for (i = 7; i >= 0; i--, order--) {
        if (i == 0 ||
            *order == cp->nextPage ||
            (i == 1 && order[-1] == cp->nextPage)) {
            flag = TRUE;
        } else {
            flag = FALSE;
        }

        func_8089B4B4_jp(
            submenu, menu, game, gfx, *order, flag);
    }

    if (cp->pageMoveTimer == 0) {
        submenu->unk_2C->unk_10670.unk_14(
            submenu, game, SUBMENU_PROGRAM_17);
    }
}

extern void func_8089BB00_jp(Submenu*, MenuInfo*, Game_Play*);

void func_8089BC0C_jp(Submenu* submenu, Game_Play* game) {
    MenuInfo* menu = &submenu->unk_2C->unk_10088[SUBMENU_PROGRAM_17];
    menu->unk_10(submenu, game);
    func_8089BB00_jp(submenu, menu, game);
}

typedef struct NativeCPResource {
    u32 unk_00;
    void* unk_04;
    void* unk_08;
    void* unk_0C;
    u32 unk_10;
} NativeCPResource;
typedef char NativeCPResourceSizeCheck[(sizeof(NativeCPResource) == 0x14) ? 1 : -1];
extern NativeCPResource D_8089BFB0_jp[8];

void func_8089BC60_jp(MenuInfo* menu) {
    NativeCPResource* res = D_8089BFB0_jp;
    s32 i;
    SegmentBaseAddress[12] = (uintptr_t)menu->resources - K0BASE;
    for (i = 0; i < 8; i++, res++) {
        res->unk_04 = Lib_SegmentedToVirtual(res->unk_04);
        res->unk_08 = Lib_SegmentedToVirtual(res->unk_08);
        res->unk_0C = Lib_SegmentedToVirtual(res->unk_0C);
    }
}

extern void func_8089B178_jp(Submenu*);

void func_8089BCE0_jp(Submenu* submenu) {
    struct_8085E9B0* overlay = submenu->unk_2C;
    struct_8085E9B0_unk_10670* control = &overlay->unk_10670;
    control->unk_00 = func_8089B178_jp;
    control->unk_04 = func_8089BC0C_jp;
    if (overlay->hand != NULL && overlay->unk_10088[SUBMENU_PROGRAM_17].nextProc != 4) {
        submenu->unk_2C->hand->setHand(submenu);
    }
}

/* GameCube mCM_cpmail_ovl_init, native eight folders and twenty letters per folder. */
void func_8089BD4C_jp(Submenu* submenu, MenuInfo* menu) {
    TagCPMailView* cp = submenu->unk_2C->cpMail;
    Mail_c* mail = common_data.privateInfo->mail;
    Mail_c* playerMail = cp->pendingMail;
    u8* pageOrder;
    u8* title;
    s32 i;
    for (i = 0; i < mPr_INVENTORY_MAIL_COUNT; i++, playerMail++, mail++) {
        mMl_copy_mail(playerMail, mail);
    }
    pageOrder = &cp->page;
    for (i = 0; i < 8; i++, pageOrder++) {
        *pageOrder = i;
    }
    playerMail = cp->cardMail;
    for (i = 0; i < 160; i++, playerMail++) {
        mMl_clear_mail(playerMail);
    }
    title = cp->folderNames[0];
    for (i = 0; i < 8; i++, title += 10) {
        mem_clear(title, 10, 0x20);
    }
    cp->pendingChanged = 0;
    submenu->unk_DF = 1;
    submenu->unk_2C->moveChgBase((struct_mSM_move_chg_base_arg0*)menu, 1);
}

extern struct_func_8085D43C_jp_arg2 D_8089C064_jp;
extern TagCPMailView B_8089C080_jp;
extern void func_8089BD4C_jp(Submenu*, MenuInfo*);

void func_8089BE68_jp(Submenu* submenu) {
    struct_8085E9B0* overlay = submenu->unk_2C;
    MenuInfo* menu = &overlay->unk_10088[SUBMENU_PROGRAM_17];
    if (overlay->cpMail == NULL) {
        submenu->unk_2C->unk_106CC(submenu, &menu->resources, &D_8089C064_jp);
        overlay->cpMail = &B_8089C080_jp;
        func_8089BC60_jp(menu);
    }
    func_8089BD4C_jp(submenu, &overlay->unk_10088[SUBMENU_PROGRAM_17]);
    func_8089BCE0_jp(submenu);
}

/* GameCube mCM_cpmail_ovl_destruct: restore edited player mail only when flagged. */
void func_8089BF10_jp(Submenu* submenu) {
    TagCPMailView* cp = submenu->unk_2C->cpMail;
    Mail_c* playerMail;
    Mail_c* mail;
    s32 i;
    if (cp->pendingChanged != 0) {
        playerMail = cp->pendingMail;
        mail = common_data.privateInfo->mail;
        for (i = 0; i < mPr_INVENTORY_MAIL_COUNT; i++, playerMail++, mail++) {
            mMl_copy_mail(mail, playerMail);
        }
    }
    submenu->unk_2C->cpMail = NULL;
}
