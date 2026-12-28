#include "gfx.h"
#include "sys_matrix.h"
#include "6B3DC0.h"
#include "m_private.h"
#include "m_common_data.h"
#include "global.h"
#include "m_submenu.h"
#include "overlays/submenu/submenu_ovl/m_submenu_ovl.h"
#include "overlays/gamestates/ovl_play/m_play.h"
#include "overlays/submenu/hand_ovl/m_hand_ovl.h"
#include "m_bgm.h"

typedef struct_8085E9B0_unk_10088 MenuInfo;


/* GameCube mRP_money_repay, native denomination table and limits. */
typedef struct NativeRepayOverlay {
    u32 money;
    u32 loan;
    u32 repayAmount;
    u32 maxMoney;
    u32 maxRepay;
    s32 digits[6];
    s32 cursorIndex;
} NativeRepayOverlay;

extern u16 D_80898730_jp[4];
extern u32 D_80898738_jp[4];

u32 func_808979C0_jp(NativeRepayOverlay* repay) {
    u16* item;
    u16* moneyName = D_80898730_jp;
    u32* moneyAmount = D_80898738_jp;
    u32 totalMoney = common_data.privateInfo->inventory.wallet;
    s32 j;
    s32 i;
    if (totalMoney >= repay->repayAmount) {
        return totalMoney - repay->repayAmount;
    } else {
        for (i = 0; i < 4; i++) {
            item = common_data.privateInfo->inventory.pockets;
            for (j = 0; j < mPr_POCKETS_SLOT_COUNT; j++) {
                if (mPr_GET_ITEM_COND(common_data.privateInfo->inventory.item_conditions, j) == mPr_ITEM_COND_NORMAL &&
                    *item == *moneyName) {
                    totalMoney += *moneyAmount;
                    mPr_SetPossessionItem(common_data.privateInfo, j, 0, mPr_ITEM_COND_NORMAL);
                    if (totalMoney >= repay->repayAmount) {
                        return totalMoney - repay->repayAmount;
                    }
                }
                item++;
            }
            moneyName++;
            moneyAmount++;
        }
    }
    return 0;
}

void func_80897AE8_jp(Submenu* submenu, MenuInfo* menu) {
    submenu->unk_2C->moveMove(submenu, (struct_mSM_move_Move_arg1*)menu);
}

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/submenu/ovl__0079B120/ovl__0079B120/func_80897B18_jp.s")

void func_80897E98_jp(Submenu* submenu, MenuInfo* menu) {
    submenu->unk_2C->moveEnd(submenu, (struct_mSM_return_func_arg1*)menu);
}

extern void (*D_80898760_jp[])(Submenu*, MenuInfo*);

void func_80897EC8_jp(Submenu* submenu) {
    MenuInfo* menu = &submenu->unk_2C->unk_10088[SUBMENU_PROGRAM_7];
    menu->unk_0C(submenu);
    D_80898760_jp[menu->procStatus](submenu, menu);
}

extern Gfx D_C001138[];
extern Gfx D_C0011D0[];

void func_80897F28_jp(
    Submenu* submenu, GraphicsContext* gfx,
    MenuInfo* menu, f32 x, f32 y) {
    s32 s;
    s32 t;

    Matrix_scale(16.0f, 16.0f, 1.0f, MTXMODE_NEW);
    Matrix_translate(x, y, 140.0f, MTXMODE_APPLY);

    {
        OPEN_POLY_OPA_DISP(gfx);

        gSPSegment(__polyOpa++, 0xC, menu->resources);
        gSPDisplayList(__polyOpa++, D_C001138);
        gSPMatrix(__polyOpa++, _Matrix_to_Mtx_new(gfx),
                  G_MTX_NOPUSH | G_MTX_LOAD |
                  G_MTX_MODELVIEW);

        s = (s32)(-submenu->unk_2C->unk_10670.unk_28 * 2.0f) & 0x7F;
        t = (s32)(-submenu->unk_2C->unk_10670.unk_2C * 2.0f) & 0x7F;

        gDPSetTileSize(__polyOpa++, G_TX_RENDERTILE,
                       s, t, s + 124, t + 124);
        gSPDisplayList(__polyOpa++, D_C0011D0);

        CLOSE_POLY_OPA_DISP(gfx);
    }
}

void func_8089808C_jp(Game* game, f32 x, f32 y,
                      u32 number, f32 scale,
                      u8* color, s32 format) {
    u8 str[6];

    mFont_UnintToString((char*)str, number, 6, FALSE, format);

    func_80090E98_jp(
        game, str, 6, x, y,
        color[0], color[1], color[2], 255,
        FALSE, FALSE, scale, scale, 0);
}

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/submenu/ovl__0079B120/ovl__0079B120/func_80898128_jp.s")

extern void func_80897F28_jp(Submenu*, GraphicsContext*, MenuInfo*, f32, f32);
extern void func_80898128_jp(Submenu*, Game_Play*, f32, f32);

void func_8089844C_jp(Submenu* submenu, Game_Play* game, MenuInfo* menu) {
    GraphicsContext* gfx = game->state.gfxCtx;
    f32 x = menu->unk_18;
    f32 y = menu->unk_1C;
    func_80897F28_jp(submenu, gfx, menu, x, y);
    submenu->unk_2C->setCharMatrix(gfx);
    func_80898128_jp(submenu, game, x, y);
}

extern void func_8089844C_jp(Submenu*, Game_Play*, MenuInfo*);

void func_808984CC_jp(Submenu* submenu, Game_Play* game) {
    MenuInfo* menu = &submenu->unk_2C->unk_10088[SUBMENU_PROGRAM_7];
    menu->unk_10(submenu, game);
    func_8089844C_jp(submenu, game, menu);
}

void func_80897EC8_jp(Submenu*);
void func_808984CC_jp(Submenu*, Game_Play*);

void func_80898520_jp(Submenu* submenu) {
    struct_8085E9B0_unk_10670* control = &submenu->unk_2C->unk_10670;
    control->unk_00 = func_80897EC8_jp;
    control->unk_04 = func_808984CC_jp;
}

/* GameCube mRP_repay_ovl_init, native stored digits. */
void func_80898550_jp(Submenu* submenu) {
    MenuInfo* menu = &submenu->unk_2C->unk_10088[SUBMENU_PROGRAM_7];
    NativeRepayOverlay* repay = submenu->unk_2C->unk_10700;
    u16* item = common_data.privateInfo->inventory.pockets;
    s32 i;
    submenu->unk_2C->animationFlag = FALSE;
    menu->procStatus = 0;
    menu->nextProc = 1;
    menu->transition = 5;
    repay->money = common_data.privateInfo->inventory.wallet;
    for (i = 0; i < mPr_POCKETS_SLOT_COUNT; i++, item++) {
        if (mPr_GET_ITEM_COND(common_data.privateInfo->inventory.item_conditions, i) == mPr_ITEM_COND_NORMAL) {
            s32 j;
            for (j = 0; j < 4; j++) {
                if (*item == D_80898730_jp[j]) {
                    repay->money += D_80898738_jp[j];
                    break;
                }
            }
        }
    }
    repay->maxMoney = repay->money;
    repay->loan = common_data.privateInfo->inventory.loan;
    repay->repayAmount = 0;
    if (repay->maxMoney > common_data.privateInfo->inventory.loan) {
        repay->maxRepay = common_data.privateInfo->inventory.loan;
    } else {
        repay->maxRepay = repay->maxMoney;
    }
    repay->cursorIndex = 0;
    for (i = 0; i < 6; i++) {
        repay->digits[i] = 0;
    }
}

extern struct_func_8085D43C_jp_arg2 D_80898798_jp;
extern u8 B_808987B0_jp[];
void func_80898550_jp(Submenu*);

void func_80898688_jp(Submenu* submenu) {
    struct_8085E9B0* overlay = submenu->unk_2C;
    if (overlay->unk_10700 == NULL) {
        submenu->unk_2C->unk_106CC(submenu, &overlay->unk_10088[SUBMENU_PROGRAM_7].resources, &D_80898798_jp);
        overlay->unk_10700 = B_808987B0_jp;
    }
    func_80898550_jp(submenu);
    func_80898520_jp(submenu);
}

void func_80898710_jp(Submenu* submenu) {
    submenu->unk_2C->unk_10700 = NULL;
}
