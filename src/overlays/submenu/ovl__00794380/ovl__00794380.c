#include "gfx.h"
#include "sys_matrix.h"
#include "m_lib.h"
#include "m_common_data.h"
#include "6B3DC0.h"
#include "global.h"
#include "m_submenu.h"
#include "overlays/submenu/submenu_ovl/m_submenu_ovl.h"
#include "overlays/gamestates/ovl_play/m_play.h"
#include "overlays/submenu/hand_ovl/m_hand_ovl.h"
#include "m_bgm.h"
#include "overlays/submenu/tag_ovl/m_tag_ovl.h"
#include "overlays/submenu/haniwaPortrait_ovl/m_haniwaPortrait_ovl.h"

typedef struct_8085E9B0_unk_10088 MenuInfo;


void func_8088CBD0_jp(Submenu* submenu, TagInfo* tag, s32 type) {
    NativeHaniwaTagState* state = submenu->unk_2C->unk_106F0;
    state->messageType = type;
    state->table = tag->table;
    state->col = tag->col;
    state->timer = 120;
}

/* GameCube mHW_set_price, N64 five-byte price format. */
void func_8088CC04_jp(Submenu* submenu, u8** str) {
    TagInfo* tag = &submenu->unk_2C->tag->tags[0];
    MenuInfo* menu = &submenu->unk_2C->unk_10088[SUBMENU_PROGRAM_14];
    char priceStr[5];
    u32 price = common_data.save.homes[menu->unk_3C].haniwa.items[tag->col].extraData;
    s32 len;
    s32 found;
    submenu->unk_2C->unk_106F0->messagePrice = price;
    mFont_UnintToString(priceStr, price, sizeof(priceStr), TRUE, FALSE);
    len = mMl_strlen2(&found, priceStr, sizeof(priceStr), 0x20);
    if (found == TRUE) {
        len--;
    }
    mem_copy(*str, (u8*)priceStr, len);
    *str += len;
}

/* GameCube mHW_make_cond_message. The native text templates and lengths stay unchanged. */
typedef struct NativeHaniwaMessage {
    u8* text;
    s32 length;
} NativeHaniwaMessage;

extern u8 D_8088D9F0_jp[3];
extern NativeHaniwaMessage D_8088DA64_jp[];

void func_8088CCF4_jp(Submenu* submenu, s32 msg) {
    NativeHaniwaMessage* msgInfo = &D_8088DA64_jp[msg];
    u8* str = submenu->unk_2C->unk_106F0->messageText;
    mem_clear(str, 12, 0x20);
    if (msg >= 8) {
        mem_copy(str, D_8088D9F0_jp, 3);
        str += 3;
        if (msg == 11) {
            func_8088CC04_jp(submenu, &str);
        }
    }
    mem_copy(str, msgInfo->text, msgInfo->length);
}

/* GameCube mHW_make_message_interrupt, original N64 tag cancellation. */
s32 func_8088CDA4_jp(Submenu* submenu) {
    TagOverlay* overlay = submenu->unk_2C->tag;
    TagInfo* tag = &overlay->tags[overlay->selectedTag];
    NativeHaniwaTagState* state = submenu->unk_2C->unk_106F0;
    s32 timer = state->timer;
    s32 msg = state->messageType;
    if (--timer < 0) {
        state->messageType = -1;
    }
    state->timer = timer;
    if (overlay->selectedTag == 0) {
        if (tag->table != state->table || tag->col != state->col) {
            state->messageType = -1;
        }
    } else if (overlay->returnTag == overlay->selectedTag) {
        state->messageType = -1;
    }
    return msg;
}

/* GameCube mHW_make_message_normal, N64 message indices and trade logic. */
s32 func_8088CE48_jp(Submenu* submenu, MenuInfo* menu) {
    TagOverlay* overlay = submenu->unk_2C->tag;
    TagInfo* tag = &overlay->tags[overlay->selectedTag];
    s32 msg = submenu->unk_2C->unk_106F0->currentMessage;
    switch (tag->type) {
        case 0:
        case 0x26:
            if (tag->table == 6) {
                Haniwa_Item_c* item = &common_data.save.homes[menu->unk_3C].haniwa.items[overlay->tags[0].col];
                if (item->item != 0) {
                    switch (item->exchangeType) {
                        case 0:
                            if (menu->unk_38 == 0) {
                                msg = 8;
                            } else {
                                msg = 9;
                            }
                            break;
                        case 1:
                            msg = 10;
                            break;
                        case 2:
                            msg = 11;
                            break;
                        default:
                            msg = 10;
                            break;
                    }
                } else {
                    if (menu->unk_38 == 0) {
                        msg = 0;
                    } else {
                        msg = 4;
                    }
                }
            } else {
                msg = 0;
            }
            break;
        case 8:
        case 0x25:
            msg = 1;
            break;
        case 0x27:
            msg = 2;
            break;
    }
    return msg;
}

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/submenu/ovl__00794380/ovl__00794380/func_8088CFB0_jp.s")

void func_8088D0DC_jp(Submenu* submenu, MenuInfo* menu) {
    submenu->unk_2C->moveMove(submenu, (struct_mSM_move_Move_arg1*)menu);
}

/* GameCube mHW_move_Play. */
void func_8088D10C_jp(Submenu* submenu, MenuInfo* menu) {
    if (*(s32*)menu->unk_2C == 0) {
        submenu->unk_2C->tag->changeTag(submenu, 6, 0, 0.0f, 0.0f, 0);
        *(s32*)menu->unk_2C = TRUE;
    }
    submenu->unk_2C->unk_10670.tagMove(submenu, menu);
}

void func_8088D19C_jp(Submenu* submenu, MenuInfo* menu) {
    submenu->unk_2C->moveEnd(submenu, (struct_mSM_return_func_arg1*)menu);
}

extern void (*D_8088DAC4_jp[])(Submenu*, MenuInfo*);
extern void func_8088CFB0_jp(Submenu*, MenuInfo*);

void func_8088D1CC_jp(Submenu* submenu) {
    MenuInfo* menu = &submenu->unk_2C->unk_10088[SUBMENU_PROGRAM_14];
    menu->unk_0C(submenu);
    D_8088DAC4_jp[menu->procStatus](submenu, menu);
    func_8088CFB0_jp(submenu, menu);
    switch (menu->procStatus) {
        case 1:
            submenu->unk_2C->haniwaPortrait->move(submenu);
            submenu->unk_2C->animationFlag = TRUE;
            break;
        case 0:
            submenu->unk_2C->animationFlag = FALSE;
            break;
    }
}

extern Gfx D_C0012C8[];
extern Gfx D_C001360[];

void func_8088D2A0_jp(
    Submenu* submenu, GraphicsContext* gfx,
    MenuInfo* menu, f32 x, f32 y) {
    s32 s;
    s32 t;

    Matrix_scale(16.0f, 16.0f, 1.0f, MTXMODE_NEW);
    Matrix_translate(x, y, 140.0f, MTXMODE_APPLY);

    {
        OPEN_POLY_OPA_DISP(gfx);

        gSPSegment(__polyOpa++, 0xC, menu->resources);
        gSPDisplayList(__polyOpa++, D_C0012C8);
        gSPMatrix(__polyOpa++, _Matrix_to_Mtx_new(gfx),
                  G_MTX_NOPUSH | G_MTX_LOAD |
                  G_MTX_MODELVIEW);

        gDPTileSync(__polyOpa++);

        s = (s32)(-submenu->unk_2C->unk_10670.unk_28 * 2.0f) & 0x7F;
        t = (s32)(-submenu->unk_2C->unk_10670.unk_2C * 2.0f) & 0x7F;

        gDPSetTileSize(__polyOpa++, G_TX_RENDERTILE,
                       s, t, s + 124, t + 124);
        gSPDisplayList(__polyOpa++, D_C001360);

        CLOSE_POLY_OPA_DISP(gfx);
    }
}

extern Gfx D_C012300[];

void func_8088D418_jp(Submenu* submenu, GraphicsContext* gfx,
                      MenuInfo* menu, f32 x, f32 y) {
    Haniwa_Item_c* item =
        common_data.save.homes[menu->unk_3C].haniwa.items;
    f32 pos[2];
    s32 i;

    SegmentBaseAddress[12] =
        (uintptr_t)submenu->unk_2C->unk_10000.unk_08 - K0BASE;

    {
        OPEN_POLY_OPA_DISP(gfx);
        gSPSegment(__polyOpa++, 12,
                   submenu->unk_2C->unk_10000.unk_08);
        gSPDisplayList(__polyOpa++, D_C012300);
        CLOSE_POLY_OPA_DISP(gfx);
    }

    for (i = 0; i < 4; i++, item++) {
        if (item->item != 0) {
            submenu->unk_2C->tag->setHandPos(
                submenu, pos, 6, i);

            submenu->unk_2C->drawItem(
                gfx, pos[0] + x, pos[1] + y,
                1.0f, item->item, 0, TRUE, FALSE, FALSE);
        }
    }
}

/* GameCube mHW_set_message, native geometry and text scale. */
void func_8088D5D0_jp(Submenu* submenu, Game_Play* play, MenuInfo* menu) {
    GraphicsContext* graph = play->state.gfxCtx;
    NativeHaniwaTagState* state = submenu->unk_2C->unk_106F0;
    submenu->unk_2C->setCharMatrix(graph);
    func_80090E98_jp(&play->state, state->messageText, state->messageCounter,
                     ((menu->unk_18 - 89.0f) + 25.25f) + 160.0f,
                     120.0f - ((menu->unk_1C + 97.0f) - 10.0f),
                     45, 50, 0, 255, FALSE, FALSE, 0.875f, 0.875f, 0);
}

extern void func_8088D2A0_jp(Submenu*, GraphicsContext*, MenuInfo*, f32, f32);
extern void func_8088D418_jp(Submenu*, GraphicsContext*, MenuInfo*, f32, f32);
extern void func_8088D5D0_jp(Submenu*, Game_Play*, MenuInfo*);

void func_8088D6C4_jp(MenuInfo* menu, Submenu* submenu, Game_Play* game) {
    GraphicsContext* gfx = game->state.gfxCtx;
    f32 x = menu->unk_18;
    f32 y = menu->unk_1C;
    func_8088D2A0_jp(submenu, gfx, menu, x, y);
    func_8088D418_jp(submenu, gfx, menu, x, y);
    submenu->unk_2C->haniwaPortrait->draw(submenu, menu, gfx, game, x + 39.0f, 19.0f - y);
    func_8088D5D0_jp(submenu, game, menu);
    submenu->unk_2C->unk_10670.unk_14(submenu, game, SUBMENU_PROGRAM_14);
}

extern void func_8088D6C4_jp(MenuInfo*, Submenu*, Game_Play*);

void func_8088D7C8_jp(Submenu* submenu, Game_Play* game) {
    MenuInfo* menu = &submenu->unk_2C->unk_10088[SUBMENU_PROGRAM_14];
    menu->unk_10(submenu, game);
    func_8088D6C4_jp(menu, submenu, game);
}

void func_8088D1CC_jp(Submenu*);
void func_8088D7C8_jp(Submenu*, Game_Play*);

void func_8088D81C_jp(Submenu* submenu) {
    struct_8085E9B0_unk_10670* control = &submenu->unk_2C->unk_10670;
    control->unk_00 = func_8088D1CC_jp;
    control->unk_04 = func_8088D7C8_jp;
    if (submenu->unk_2C->hand != NULL) {
        submenu->unk_2C->hand->setHand(submenu);
    }
}

/* GameCube mHW_haniwa_ovl_init. */
void func_8088D880_jp(Submenu* submenu) {
    MenuInfo* menu = &submenu->unk_2C->unk_10088[SUBMENU_PROGRAM_14];
    NativeHaniwaTagState* state = submenu->unk_2C->unk_106F0;
    submenu->unk_2C->animationFlag = FALSE;
    switch (menu->unk_38) {
        case 0:
            state->messageType = -1;
            state->timer = 0;
            break;
        case 1:
            state->messageType = 4;
            state->timer = 120;
            break;
    }
    mem_clear(state->messageText, sizeof(state->messageText), ' ');
    menu->procStatus = 0;
    menu->transition = 3;
    menu->nextProc = 1;
}

extern struct_func_8085D43C_jp_arg2 D_8088DAD8_jp;
extern NativeHaniwaTagState B_8088DAE0_jp;
extern void func_8088D880_jp(Submenu*);

void func_8088D924_jp(Submenu* submenu) {
    struct_8085E9B0* overlay = submenu->unk_2C;
    if (overlay->unk_106F0 == NULL) {
        submenu->unk_2C->unk_106CC(submenu, &overlay->unk_10088[SUBMENU_PROGRAM_14].resources, &D_8088DAD8_jp);
        overlay->unk_106F0 = &B_8088DAE0_jp;
        submenu->unk_2C->unk_106F0->messageProc = func_8088CBD0_jp;
        B_8088DAE0_jp.currentMessage = -1;
        B_8088DAE0_jp.table = 0;
        B_8088DAE0_jp.col = 0;
    }
    func_8088D880_jp(submenu);
    func_8088D81C_jp(submenu);
}

void func_8088D9D4_jp(Submenu* submenu) {
    submenu->unk_2C->unk_106F0 = NULL;
}
