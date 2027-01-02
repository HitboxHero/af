#define mTG_set_tag_win_scale_p func_8086F764_jp
#define mTG_init_tag_data_select_win_only func_80870334_jp
#define mTG_select_tag_decide_mail func_80875888_jp
#define mTG_set_trade_cond func_80871DB4_jp
#define mTG_priceset_proc func_80873278_jp
#define mTG_catch_item_from_table func_808718E0_jp
#define mTG_move_cursol_between_table_inventory_upper func_80874C8C_jp
#define mTG_move_cursol_between_table_inventory_right func_80874B1C_jp
#include "global.h"
#include "m_submenu.h"
#include "m_lib.h"
#include "audio.h"
#include "overlays/submenu/hand_ovl/m_hand_ovl.h"

#include "overlays/submenu/submenu_ovl/m_submenu_ovl.h"
#include "m_tag_ovl.h"
#include "overlays/actors/ovl_Shop_Goods/ac_shop_goods.h"
#include "overlays/submenu/catalog_ovl/m_catalog_ovl.h"
#include "m_room_type.h"
#include "m_home.h"
#include "m_player_lib.h"
#include "overlays/actors/player_actor/m_player.h"
#include "overlays/submenu/inventory_ovl/m_inventory_ovl.h"

s32 func_80072340_jp(xyz_t);
s32 func_800721E4_jp(xyz_t);
void func_8086F4AC_jp(Submenu*, s32, s32);
void func_808717BC_jp(Submenu*, struct_8085E9B0_unk_10088*, s32, s32, s32);
void mTG_set_trade_cond(Submenu*, struct_8085E9B0_unk_10088*, s32, u16);
s32 func_80871A60_jp(Submenu*, u16);

s32 func_8086FA88_jp(char**, s32);


#define mTG_chg_tag_func func_80870974_jp
#define mTG_common_throw_put_room func_80871664_jp
#define mTG_check_move_proc func_808764BC_jp
#define mTG_field_put_proc func_80872A34_jp
#define mTG_move_cursol_between_table_inventory_left func_808748B0_jp
#define mTG_present_open_proc func_80871ECC_jp
#define mTG_get_unit_front_player func_80871C18_jp
#define mTG_make_money_sack func_80871A60_jp
#define mTG_move_cursol_between_table_catalog func_8087529C_jp
#define mTG_select_tag_decide_item func_808757C4_jp
#define mTG_present_proc func_80873348_jp
#define mTG_return_tag_func func_8086F66C_jp

#define mTG_get_mail_pointer func_8086FBE4_jp

#define mTG_init_tag_data_select_win_after_select func_8087072C_jp

#define mTG_order_proc func_808737F4_jp

#define mTG_select_tag_decide_cpmail_title func_80875C60_jp

#define mTG_select_tag_decide_catalog func_80875DB0_jp

typedef char HaniwaTagTextCheck[(offsetof(NativeHaniwaTagState, messageText) == 0x20) ? 1 : -1];
typedef char HaniwaTagCounterCheck[(offsetof(NativeHaniwaTagState, messageCounter) == 0x14) ? 1 : -1];
typedef char HaniwaTagMessagePriceCheck[(offsetof(NativeHaniwaTagState, messagePrice) == 0x18) ? 1 : -1];
typedef char HaniwaTagSizeCheck[(sizeof(NativeHaniwaTagState) == 0x30) ? 1 : -1];
typedef char HaniwaTagMessageTypeCheck[(offsetof(NativeHaniwaTagState, messageType) == 4) ? 1 : -1];
typedef char HaniwaTagTableCheck[(offsetof(NativeHaniwaTagState, table) == 8) ? 1 : -1];
typedef char HaniwaTagTimerCheck[(offsetof(NativeHaniwaTagState, timer) == 0x10) ? 1 : -1];
typedef char HaniwaTagPriceCheck[(offsetof(NativeHaniwaTagState, price) == 0x1C) ? 1 : -1];
typedef char HaniwaTagCallbackCheck[(offsetof(NativeHaniwaTagState, messageProc) == 0x2C) ? 1 : -1];
#define TAG_HANIWA_OVERLAY(s) ((s)->unk_2C->unk_106F0)
#define TAG_HANIWA_PRICE(s) (TAG_HANIWA_OVERLAY(s)->price)
#define TAG_HANIWA_MESSAGE(s) (TAG_HANIWA_OVERLAY(s)->messageProc)

typedef struct TagTableData {
    s16 colCount;
    s16 rowCount;
    s16* colPos;
    s16* rowPos;
} TagTableData;
typedef struct TagSelectData {
    char** words;
    s32 lines;
} TagSelectData;

extern TagTableData D_80878A00_jp[];
s32 func_808747D0_jp(Submenu*, s32);
typedef struct_8085E9B0_unk_10088 Menu;

void func_800B2170_jp(void);
s32 func_80870C6C_jp(Actor*, xyz_t*, s32);

#include "6B3DC0.h"
#include "color.h"
#include "libc/math.h"
#define mTG_set_select func_80877EC4_jp
#define mTG_set_character_item func_808782A4_jp
#define mTG_set_character_q_item func_808783F0_jp
#define mTG_set_dl func_80878508_jp
extern Color_RGBA8 D_808793EC_jp[];
extern Color_RGBA8 D_808793F8_jp[];
extern Color_RGBA8 D_808794D8_jp;
extern Color_RGBA8 D_808794DC_jp;
extern void func_808772C8_jp(GraphicsContext*, Menu*, TagInfo*, f32, f32, s32, s32);
extern void func_80877B0C_jp(Game_Play*, TagInfo*, f32, f32, f32, f32, f32);
extern void func_80877FF4_jp(Submenu*, Menu*, Game_Play*, GraphicsContext*, TagInfo*, f32, f32);

extern f32 D_FLT_80879250_jp[][2];
s32 func_80875610_jp(Submenu*, u16, s32);
void mTG_catch_item_from_table(Submenu*, Mail_c*, u16*, s32, s32, s32);
void func_80871570_jp(Submenu*, Menu*, s32);


void func_8086FD3C_jp(Submenu*);
s32 func_8086F9D8_jp(TagInfo*, f32*);
void func_8086F764_jp(TagInfo*, s32, s32, s32);
extern s32 func_800BB4B0_jp(u8*, u8*);

typedef char TagListCountCheck[(offsetof(TagListView, count) == 0x163) ? 1 : -1];
typedef char TagListTopCheck[(offsetof(TagListView, top) == 0x165) ? 1 : -1];
typedef char TagCPMailCardCheck[(offsetof(TagCPMailView, cardMail) == 0x52) ? 1 : -1];
typedef char TagCPMailPendingCheck[(offsetof(TagCPMailView, pendingMail) == 0x6700) ? 1 : -1];
typedef char TagCPMailFlagCheck[(offsetof(TagCPMailView, pendingChanged) == 0x6D73) ? 1 : -1];
typedef char TagCPMailSizeCheck[(sizeof(TagCPMailView) == 0x6D74) ? 1 : -1];
typedef char TagCPMailPageCheck[(offsetof(TagCPMailView, page) == 0x6D68) ? 1 : -1];
typedef char TagCPMailPointerCheck[(offsetof(struct_8085E9B0, cpMail) == 0x10714) ? 1 : -1];
typedef char TagListPointerCheck[(offsetof(struct_8085E9B0, tagList) == 0x1071C) ? 1 : -1];
typedef char TagMainOverlaySizeCheck[(sizeof(struct_8085E9B0) == 0x10730) ? 1 : -1];

typedef char TagInfo_size_check[(sizeof(TagInfo) == 0x54) ? 1 : -1];
typedef char TagInfo_str_offset[(offsetof(TagInfo, str0) == 0x44) ? 1 : -1];
typedef char TagInfo_str1_offset[(offsetof(TagInfo, str1) == 0x4E) ? 1 : -1];
typedef char TagOverlay_size_check[(sizeof(TagOverlay) == 0x120) ? 1 : -1];
typedef char TagOverlay_cb_offset[(offsetof(TagOverlay, setHandPos) == 0x104) ? 1 : -1];
typedef char TagOverlay_pointer_offset[(offsetof(struct_8085E9B0, tag) == 0x106D0) ? 1 : -1];

/* GameCube mTG_set_hand_pos_offset; native mail pane displacement. */
f32 func_8086F310_jp(Submenu* submenu, s32 table) {
    if (submenu->unk_2C->inventory != NULL &&
        submenu->unk_2C->unk_10088[SUBMENU_PROGRAM_1].unk_38 == 14 && table == 1) {
        return -155.0f;
    }
    return 0.0f;
}

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/submenu/tag_ovl/m_tag_ovl/func_8086F35C_jp.s")

s32 func_8086F44C_jp(Submenu* submenu, s32 type) {
    TagOverlay* overlay = submenu->unk_2C->tag;
    s32 i = overlay->selectedTag;
    TagInfo* tag = &overlay->tags[i];
    for (; i >= 0; i--, tag--) {
        if (tag->type == type) {
            return i;
        }
    }
    return -1;
}

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/submenu/tag_ovl/m_tag_ovl/func_8086F4AC_jp.s")

/* GameCube mTG_get_item_name_wait_time; native eight or ten updates. */
s16 func_8086F644_jp(TagInfo* tag) {
    tag->scale = 0.0f;
    if (tag->table == 15) {
        return 8;
    }
    return 10;
}

void mTG_return_tag_func(Submenu* submenu,
                      TagOverlay* overlay, TagInfo* tag) {
    s32 count = 0;
    TagInfo* current = tag;
    s32 total = overlay->selectedTag - overlay->returnTag;
    s32 i;

    for (i = total; i != 0; i--) {
        current->scale -= 0.25f;

        if (current->scale <= 0.0f) {
            if (current->type == 0) {
                overlay->itemNameWaitTime =
                    func_8086F644_jp(current);
            }

            current->scale = 0.0f;
            count++;
        }

        current--;
    }

    if (count == total) {
        if (overlay->returnTag == -1) {
            overlay->returnTag = 0;
        }

        overlay->selectedTag = overlay->returnTag;

        if (overlay->selectedTag == 0) {
            func_8086FD3C_jp(submenu);
        }
    }
}

typedef struct TagWindowScale {
    f32 minimumScale[2];
    f32 bodyMargin[2];
    f32 minimumArrowScale;
    s32 minimumWidth;
    s32 widthRange;
    f32 textBase[2];
    f32 textStep[2];
    f32 bodyStep[2];
    f32 bodyBase[2];
    f32 arrowMargin;
} TagWindowScale;
typedef char TagWindowScaleSizeCheck[(sizeof(TagWindowScale) == 0x40) ? 1 : -1];
typedef char TagWindowScaleWidthCheck[(offsetof(TagWindowScale, minimumWidth) == 0x14) ? 1 : -1];
typedef char TagWindowScaleArrowMarginCheck[(offsetof(TagWindowScale, arrowMargin) == 0x3C) ? 1 : -1];
extern TagWindowScale D_8087907C_jp[];
void mTG_set_tag_win_scale_p(TagInfo* tag, s32 winType, s32 width, s32 height) {
    TagWindowScale* data = &D_8087907C_jp[winType];
    s32 i;

    tag->unk_04[0] = (f32)(width - data->minimumWidth) / (f32)data->widthRange;
    if (height != 0) {
        tag->unk_04[1] = (f32)(height - 2) / 3.0f;
    } else {
        tag->unk_04[1] = tag->unk_04[0];
    }
    for (i = 0; i < 2; i++) {
        tag->bodyScale[i] = data->minimumScale[i] + (1.0f - data->minimumScale[i]) * tag->unk_04[i];
        tag->arrowScale[i] = data->minimumArrowScale + tag->unk_04[i] * (1.0f - data->minimumArrowScale);
        tag->textOffset[i] = (data->textBase[i] + data->textStep[i] * tag->unk_04[i]) + data->bodyMargin[i] * tag->bodyScale[i];
        tag->bodyOffset[i] = (data->bodyBase[i] + data->bodyStep[i] * tag->unk_04[i]) - data->bodyMargin[i] * tag->bodyScale[i];
    }
    tag->bodyOffset[1] += tag->arrowScale[1] * 0.5f * data->arrowMargin;
}

s32 func_8086F910_jp(TagInfo* tag) {
    s32 index = D_80878A00_jp[tag->table].colCount * tag->row + tag->col;
    s32 result;
    if (index >= 0) {
        result = index;
    } else {
        result = 0;
    }
    return result;
}

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/submenu/tag_ovl/m_tag_ovl/func_8086F960_jp.s")

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/submenu/tag_ovl/m_tag_ovl/func_8086F9D8_jp.s")

s32 func_8086FA30_jp(TagInfo* tag) {
    f32 edge = (tag->basePos[1] + tag->bodyOffset[1]) - tag->bodyScale[1] * 128.0f * 0.5f;
    if (edge < -108.0f) {
        return FALSE;
    }
    return TRUE;
}

/* Maximum native eight-character option label width. */
s32 func_8086FA88_jp(char** words, s32 lines) {
    s32 max = 0;
    s32 i;
    s32 len;
    if (words != NULL) {
        for (i = 0; i < lines; i++) {
            len = mMl_strlen(words[i], 8, ' ');
            if (max < len) {
                max = len;
            }
        }
    }
    return max;
}

/* Native option-window width and line count. */
void func_8086FB04_jp(TagInfo* tag, TagSelectData* data, s32* width, s32* height) {
    *width = func_8086FA88_jp(data->words, data->lines);
    if (tag->type == 43) {
        *height = data->lines + 2;
        *width = 6;
    } else if (tag->type == 25) {
        *height = data->lines + 1;
    } else {
        *height = data->lines;
    }
}

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/submenu/tag_ovl/m_tag_ovl/func_8086FB9C_jp.s")

Mail_c* mTG_get_mail_pointer(Submenu* submenu,
                         HandOverlay* hand) {
    TagCPMailView* cp = submenu->unk_2C->cpMail;
    s32 table;
    s32 index;
    s32 folder;

    if (hand != NULL) {
        table = hand->holdTable;
        index = hand->holdIndex;
        folder = hand->unk_2EB;
    } else {
        TagInfo* tag = &submenu->unk_2C->tag->tags[0];

        table = tag->table;
        index = func_8086F910_jp(tag);
        folder = cp != NULL ? cp->page : 0;
    }

    if (table == 9) {
        return (Mail_c*)((u8*)cp + 0x52 +
                         folder * 0xCD0 +
                         index * sizeof(Mail_c));
    }

    if (table == 5) {
        return &common_data.nowHome->mailbox[index];
    }

    return &common_data.privateInfo->mail[index];
}

/* Native tag detail window row selection. */
s32 func_8086FCF4_jp(TagInfo* tag) {
    if ((tag->str2Type == 1 && tag->row == 0) || (tag->str2Type != 1 && tag->row < 3)) {
        return TRUE;
    }
    return FALSE;
}

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/submenu/tag_ovl/m_tag_ovl/func_8086FD3C_jp.s")

extern f32 D_FLT_80879180_jp[][2];
extern f32 D_FLT_80879198_jp[][2];
void mTG_init_tag_data_select_win_only(TagInfo* tag, TagSelectData* data) {
    s32 width, height;
    s32 edgeFoot;
    f32* minOffset;
    f32 excess;
    f32* distance;
    s32 edgeRight;
    s32 idx;
    f32 dirX, dirY;

    func_8086FB04_jp(tag, data, &width, &height);
    func_8086F764_jp(tag, 2, width, height);
    edgeFoot = func_8086FA30_jp(tag);
    edgeRight = func_8086F9D8_jp(tag, &excess);
    if (edgeRight) {
        tag->arrowDir = 1;
        dirX = 1.0f;
        if (edgeFoot) {
            return;
        } else {
            idx = 1;
            dirY = 1.0f;
        }
    } else {
        tag->arrowDir = 2;
        dirX = -1.0f;
        if (edgeFoot) {
            idx = 0;
            dirY = -1.0f;
        } else {
            idx = 2;
            dirY = 1.0f;
        }
    }
    minOffset = D_FLT_80879180_jp[idx];
    distance = D_FLT_80879198_jp[idx];
    tag->bodyOffset[0] = minOffset[0] + distance[0] * tag->unk_04[0] + tag->bodyScale[0] * 68.0f * dirX;
    tag->bodyOffset[1] = minOffset[1] + distance[1] * tag->unk_04[1] + (68.0f * tag->bodyScale[1] - tag->arrowScale[1] * 6.0f) * dirY;
}

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/submenu/tag_ovl/m_tag_ovl/func_8087047C_jp.s")

void mTG_init_tag_data_select_win_after_select(TagInfo* tag, TagSelectData* data) {
    s32 width;
    s32 height;
    f32 excess;

    func_8086FB04_jp(tag, data, &width, &height);
    func_8086F764_jp(tag, 2, width, height);

    tag->basePos[1] += 8.0f + 7.0f * tag->unk_04[1];
    tag->arrowDir = 0;

    tag->bodyOffset[0] = tag->bodyScale[0] * 68.0f;
    tag->bodyOffset[1] = tag->bodyScale[1] * -64.0f;

    if (!func_8086F9D8_jp(tag, &excess)) {
        tag->bodyOffset[0] -= excess;
    }

    if (!func_8086FA30_jp(tag)) {
        tag->bodyOffset[1] *= -1.0f;
    }
}

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/submenu/tag_ovl/m_tag_ovl/func_8087080C_jp.s")

extern void func_8087080C_jp(Submenu*, s32, s32, f32, f32, s32, s32);

void mTG_chg_tag_func(Submenu* submenu, s32 table, s32 type,
                     f32 x, f32 y, s32 idx) {
    TagOverlay* overlay = submenu->unk_2C->tag;
    TagTableData* data = &D_80878A00_jp[table];
    s32 col = idx % data->colCount;
    s32 row = idx / data->colCount;

    if (overlay->selectedTag < 2) {
        overlay->selectedTag++;
        overlay->returnTag = overlay->selectedTag;
        func_8087080C_jp(submenu, table, type, x, y, col, row);
    }
}

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/submenu/tag_ovl/m_tag_ovl/func_80870A1C_jp.s")

/* GameCube mTG_check_item_on_mail. */
s32 func_80870AC4_jp(u16 item, s32 cond) {
    if (cond != 0) return FALSE;
    if (((item & 0xF000) >> 12) == 2) {
        s32 category = (item & 0xF00) >> 8;
        if (category == 15 || category == 3 || category == 13) return FALSE;
    }
    return TRUE;
}

/* Native field placement check; coordinates passed by value. */
s32 func_80870B20_jp(xyz_t* pos, s32 plant) {
    if (plant) {
        if (func_80072340_jp(*pos) == -1) return FALSE;
        return TRUE;
    }
    return func_800721E4_jp(*pos);
}

/* GameCube mTG_check_direction_put_pos */
void func_80870BA0_jp(s32* dir) {
    if (*dir < 0) *dir += 8;
    else if (*dir >= 8) *dir -= 8;
}

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/submenu/tag_ovl/m_tag_ovl/func_80870BCC_jp.s")

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/submenu/tag_ovl/m_tag_ovl/func_80870C6C_jp.s")

/* GameCube mTG_open_warning_window */
void func_80871570_jp(Submenu* s, struct_8085E9B0_unk_10088* m, s32 type) {
    mSM_open_submenu(s, 16, type, 0);
    m->procStatus = 2;
    m->nextProc = 2;
    func_8086F4AC_jp(s, 0, 0);
    sAdo_SysTrgStart(0x1003);
}

/* GameCube mTG_common_throw_put_field; native field placement. */
s32 func_808715C8_jp(Game_Play* play, u16 item, xyz_t* pos) {
    s32 ux;
    s32 uz;

    if (!mFI_Wpos2UtNum(&ux, &uz, *pos)) {
        return FALSE;
    }
    if (common_data.clip.unk_074 != NULL && common_data.clip.unk_074->playerDropEntry != NULL) {
        return common_data.clip.unk_074->playerDropEntry(play, item, ux, uz, 0);
    }
    return FALSE;
}

s32 mTG_common_throw_put_room(Game_Play* play, u16 item, xyz_t* pos, s32 layer) {
    s32 ux;
    s32 uz;

    if (!mFI_Wpos2UtNum(&ux, &uz, *pos)) {
        return FALSE;
    }
    if (common_data.clip.shopGoodsClip != NULL &&
        ((ShopGoodsClip*)common_data.clip.shopGoodsClip)->playerDropEntry != NULL) {
        return ((ShopGoodsClip*)common_data.clip.shopGoodsClip)->playerDropEntry(play, item, ux, uz, layer);
    }
    return FALSE;
}

/* Native held-item and held-mail availability. */
s32 func_80871708_jp(Submenu* s) {
    HandOverlay* hand = s->unk_2C->hand;
    s32 result = FALSE;
    if (hand->item == 0 && mMl_check_not_used_mail(&hand->mail) == TRUE) result = TRUE;
    return result;
}

/* GameCube mTG_close_window */
void func_80871760_jp(Submenu* s, struct_mSM_move_chg_base_arg0* m, s32 playSound) {
    s->unk_2C->moveChgBase(m, 0);
    if (playSound) sAdo_SysTrgStart(0x31);
}

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/submenu/tag_ovl/m_tag_ovl/func_808717BC_jp.s")

/* Native tag selection branches retain the original trigger call. */
void func_80871894_jp(Submenu* submenu) {
    if (submenu->unk_2C->tag->selectedTag == 0) {
        sAdo_SysTrgStart(0x33);
    } else {
        sAdo_SysTrgStart(0x33);
    }
}

void func_80871894_jp(Submenu*);

void mTG_catch_item_from_table(Submenu* submenu, Mail_c* mail,
                      u16* item, s32 condition,
                      s32 table, s32 index) {
    HandOverlay* hand = submenu->unk_2C->hand;

    if (table == 3) {
        hand->waitTimer = 8;
        submenu->unk_2C->unk_10000.changePlayerMainAnimeIdx = 1;
    } else {
        hand->nextAction = 2;
        hand->holdTable = table;
        hand->holdIndex = index;

        if (table == 9) {
            hand->unk_2EB = submenu->unk_2C->cpMail->page;
        } else {
            hand->unk_2EB = 0;
        }

        if (mail != NULL) {
            mMl_copy_mail(&hand->mail, mail);
            mMl_clear_mail(mail);
        } else {
            hand->item = *item;
            hand->itemCondition = condition;

            if (table == 0) {
                mPr_SetPossessionItem(
                    common_data.privateInfo, index, 0, 0);
            } else {
                *item = 0;
            }
        }
    }

    func_8086F4AC_jp(submenu, 0, 0);
    func_80871894_jp(submenu);
}

/* GameCube mTG_itemNo_to_amount; native item IDs. */
s32 func_808719FC_jp(u16 item) {
    if (item == 0x2100) return 1000;
    else if (item == 0x2101) return 10000;
    else if (item == 0x2102) return 30000;
    else if (item == 0x2103) return 100;
    return 0;
}

s32 mTG_make_money_sack(Submenu* submenu, u16 item) {
    u32* wallet = &common_data.privateInfo->inventory.wallet;
    s32 amount = func_808719FC_jp(item);
    if ((s32)*wallet >= amount) {
        HandOverlay* hand = submenu->unk_2C->hand;
        *wallet -= amount;
        hand->nextAction = HAND_ACTION_CLOSE;
        hand->item = item;
        hand->itemCondition = 0;
        hand->waitTimer = 21;
        hand->holdTable = 2;
        hand->holdIndex = 0;
        hand->unk_2EB = 0;
        func_8086F4AC_jp(submenu, 0, 0);
        submenu->unk_2C->inventory->displayMoneyChangeStep = -(amount / 21);
        sAdo_SysTrgStart(0x1052);
        return TRUE;
    }
    return FALSE;
}

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/submenu/tag_ovl/m_tag_ovl/func_80871B44_jp.s")

void mTG_get_unit_front_player(xyz_t* dst, const xyz_t* src, s16 angle) {
    s32 dir;
    f32* offset;
    if (angle > 0x7000 || angle <= -0x7000) {
        dir = 4;
    } else if (angle > 0x5000) {
        dir = 3;
    } else if (angle > 0x3000) {
        dir = 2;
    } else if (angle > 0x1000) {
        dir = 1;
    } else if (angle > -0x1000) {
        dir = 0;
    } else if (angle > -0x3000) {
        dir = 7;
    } else if (angle > -0x5000) {
        dir = 6;
    } else {
        dir = 5;
    }
    offset = D_FLT_80879250_jp[dir];
    dst->x = offset[0] + src->x;
    dst->y = src->y;
    dst->z = offset[1] + src->z;
}

/* mTG_check_free_2nd_layer in the GameCube reference. */
s32 func_80871CF8_jp(const xyz_t* pos_p) {
    extern u16* func_8008A3BC_jp(s32 blockX, s32 blockZ);
    extern s32 mFI_Wpos2UtNum_inBlock(s32* utX, s32* utZ, xyz_t wpos);
    s32 bx;
    s32 bz;
    s32 ux;
    s32 uz;
    u16* fg_p;

    if (mFI_Wpos2BlockNum(&bx, &bz, *pos_p) && mFI_Wpos2UtNum_inBlock(&ux, &uz, *pos_p)) {
        fg_p = func_8008A3BC_jp(bx, bz);
        if (fg_p != NULL) {
            s32 unit = ux + (uz << 4);
            if (fg_p[unit] == 0) {
                return TRUE;
            }
        }
    }
    return FALSE;
}

void mTG_set_trade_cond(Submenu* submenu, Menu* menu,
                      s32 condition, u16 extra) {
    TagInfo* tag = &submenu->unk_2C->tag->tags[0];

    common_data.save.homes[menu->unk_3C]
        .haniwa.items[tag->col].exchangeType = condition;
    common_data.save.homes[menu->unk_3C]
        .haniwa.items[tag->col].extraData = extra;

    func_8086F4AC_jp(submenu, 0, 0);
    sAdo_SysTrgStart(0x33);
    TAG_HANIWA_MESSAGE(submenu)(submenu, tag, 3);
}

void mTG_present_open_proc(Submenu* submenu, Menu* menu) {
    TagInfo* tag = &submenu->unk_2C->tag->tags[0];
    s32 index = func_8086F910_jp(tag);
    func_8086F4AC_jp(submenu, 0, 1);
    sAdo_SysTrgStart(0x436);
    mPr_SetItemCollectBit(common_data.privateInfo->inventory.pockets[index]);
    submenu->unk_2C->inventory->itemScaleType[index] = 5;
    submenu->unk_2C->inventory->removeTimer = 24;
}

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/submenu/tag_ovl/m_tag_ovl/func_80871F74_jp.s")

void func_8087207C_jp(Submenu* submenu, struct_8085E9B0_unk_10088* menu) {
    s32 index = func_8086F910_jp(&submenu->unk_2C->tag->tags[0]);
    PrivateInfo* privateInfo = common_data.privateInfo;
    if (mPr_GET_ITEM_COND(privateInfo->inventory.item_conditions, index) == mPr_ITEM_COND_QUEST) {
        func_80871570_jp(submenu, menu, 8);
    } else {
        submenu->unk_E0 = privateInfo->inventory.pockets[index];
        submenu->unk_DF = index;
        func_80871760_jp(submenu, (struct_mSM_move_chg_base_arg0*)menu, TRUE);
    }
}

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/submenu/tag_ovl/m_tag_ovl/func_80872118_jp.s")

void func_80872580_jp(Submenu* submenu, struct_8085E9B0_unk_10088* menu) {
    InventoryOverlay* inv = submenu->unk_2C->inventory;
    inv->removeTimer = 12;
    func_8086F4AC_jp(submenu, 0, 0);
    sAdo_SysTrgStart(0x435);
}

extern void func_800B1FAC_jp(
    u16 item, s32 mode, s32 present, s32 surface);

void func_808725C8_jp(
    Submenu* submenu, struct_8085E9B0_unk_10088* menu) {
    TagInfo* tag = &submenu->unk_2C->tag->tags[0];
    s32 index = func_8086F910_jp(tag);
    Mail_c* mail = &common_data.privateInfo->mail[index];

    mail->content.font = 0;
    mMl_copy_mail(&submenu->mail, mail);
    mMl_clear_mail(mail);

    submenu->unk_DF = index;
    submenu->unk_E0 = 0x2500;
    submenu->unk_DD = 7;

    func_800B1FAC_jp(
        submenu->unk_E0, submenu->unk_DD, 0, 1);

    func_80871760_jp(
        submenu, (struct_mSM_move_chg_base_arg0*)menu, 1);
}

void func_80872684_jp(Submenu* s, struct_8085E9B0_unk_10088* m) {
    func_808717BC_jp(s, m, -1, 2, -1);
}

/* GameCube mTG_cover_proc; native wall exchange. */
void func_808726B0_jp(Submenu* submenu, struct_8085E9B0_unk_10088* menu) {
    s32 index = func_8086F910_jp(&submenu->unk_2C->tag->tags[0]);
    u16* item = &common_data.privateInfo->inventory.pockets[index];
    if (common_data.clip.unk_09C != NULL) {
        *item = common_data.clip.unk_09C->changeWall(*item);
        func_8086F4AC_jp(submenu, 0, 0);
        func_80871760_jp(submenu, (struct_mSM_move_chg_base_arg0*)menu, 0);
    }
}

/* Native floor exchange. */
void func_80872748_jp(Submenu* submenu, struct_8085E9B0_unk_10088* menu) {
    s32 index = func_8086F910_jp(&submenu->unk_2C->tag->tags[0]);
    u16* item = &common_data.privateInfo->inventory.pockets[index];
    if (common_data.clip.unk_09C != NULL) {
        *item = common_data.clip.unk_09C->changeFloor(*item);
        func_8086F4AC_jp(submenu, 0, 0);
        func_80871760_jp(submenu, (struct_mSM_move_chg_base_arg0*)menu, 0);
    }
}

void func_808727E0_jp(Submenu* submenu, struct_8085E9B0_unk_10088* menu) {
    s32 index = func_8086F910_jp(&submenu->unk_2C->tag->tags[0]);
    submenu->unk_E0 = common_data.privateInfo->inventory.pockets[index];
    submenu->unk_DF = index;
    if (menu->unk_38 != 11) {
        mPr_SetPossessionItem(common_data.privateInfo, index, 0, 0);
    }
    func_80871760_jp(submenu, (struct_mSM_move_chg_base_arg0*)menu, TRUE);
}

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/submenu/tag_ovl/m_tag_ovl/func_8087287C_jp.s")

void mTG_field_put_proc(Submenu* submenu, Menu* menu) {
    Game_Play* play = (Game_Play*)gamePT;
    Actor* player = (Actor*)get_player_actor_withoutCheck(play);
    s32 index = func_8086F910_jp(
        &submenu->unk_2C->tag->tags[0]);
    u16 item = common_data.privateInfo->inventory.pockets[index];
    xyz_t pos;

    if (func_80870C6C_jp(player, &pos, 0) &&
        func_808715C8_jp(play, item, &pos)) {
        if (menu->unk_38 == 13) {
            mPr_SetPossessionItem(
                common_data.privateInfo, index,
                (u16)menu->unk_3C, 0);
            func_800B2170_jp();
        } else {
            mPr_SetPossessionItem(
                common_data.privateInfo, index, 0, 0);
        }

        func_8086F4AC_jp(submenu, 0, 0);
        func_80871760_jp(
            submenu, (struct_mSM_move_chg_base_arg0*)menu, 0);
    } else {
        func_80871570_jp(submenu, menu, 11);
    }
}

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/submenu/tag_ovl/m_tag_ovl/func_80872B54_jp.s")

void func_80870A1C_jp(Submenu*, struct_8085E9B0_unk_10088*, TagInfo*, s32);

void func_80872DEC_jp(Submenu* submenu, struct_8085E9B0_unk_10088* menu) {
    TagOverlay* overlay = submenu->unk_2C->tag;
    TagInfo* tag = &overlay->tags[overlay->selectedTag];
    s32 type;
    if (tag->type == 42) {
        type = 43;
    } else {
        type = 25;
    }
    func_80870A1C_jp(submenu, menu, tag, type);
    sAdo_SysTrgStart(0x33);
}

void func_80872E60_jp(Submenu* s, struct_8085E9B0_unk_10088* m) {
    mTG_set_trade_cond(s, m, 0, 0);
}

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/submenu/tag_ovl/m_tag_ovl/func_80872E84_jp.s")

void func_808731EC_jp(Submenu* submenu, struct_8085E9B0_unk_10088* menu) {
    s32 slot;
    s32 index = func_8086F910_jp(&submenu->unk_2C->tag->tags[0]);
    slot = mMl_chk_mail_free_space(common_data.privateInfo->mail, 10);
    if (slot >= 0) {
        func_808717BC_jp(submenu, menu, slot, 0, index);
    } else {
        func_80871570_jp(submenu, menu, 15);
    }
}

void mTG_priceset_proc(Submenu* submenu, Menu* menu) {
    TagOverlay* overlay = submenu->unk_2C->tag;
    TagInfo* tag = &overlay->tags[0];
    TagInfo* selected = &overlay->tags[overlay->selectedTag];

    func_80870A1C_jp(submenu, menu, selected, 0x27);
    TAG_HANIWA_PRICE(submenu) =
        common_data.save.homes[menu->unk_3C]
            .haniwa.items[tag->col].extraData;
    sAdo_SysTrgStart(0x33);
}

void mTG_present_proc(Submenu* submenu, Menu* menu) {
    TagInfo* tag = &submenu->unk_2C->tag->tags[0];
    s32 index = func_8086F910_jp(tag);
    Mail_c* mail = &common_data.privateInfo->mail[index];
    s32 self = mMl_check_set_present_myself(mail);
    if (self == FALSE && mPr_GetPossessionItemIdx(common_data.privateInfo, 0) == -1) {
        func_80871570_jp(submenu, menu, 1);
    } else {
        mTG_catch_item_from_table(submenu, NULL, &mail->present, self ? 0 : 1, 1, index);
    }
}

void func_80873428_jp(Submenu* s, struct_8085E9B0_unk_10088* m) {
    mTG_set_trade_cond(s, m, 1, 0);
}

void func_8087344C_jp(Submenu* submenu, struct_8085E9B0_unk_10088* menu) {
    if (menu->unk_38 == 4) {
        func_80871760_jp(submenu, (struct_mSM_move_chg_base_arg0*)menu, 1);
    } else {
        func_8086F4AC_jp(submenu, 0, 1);
        sAdo_SysTrgStart(0x1003);
    }
}

Mail_c* mTG_get_mail_pointer(Submenu*, HandOverlay*);

void func_80873498_jp(Submenu* submenu, struct_8085E9B0_unk_10088* menu) {
    Mail_c* mail;

    func_808717BC_jp(submenu, menu, -1, 1, -1);
    mail = mTG_get_mail_pointer(submenu, NULL);
    if (mail->content.font == 3) {
        mail->content.font = 4;
    } else if (mail->content.font == 0) {
        mail->content.font = 2;
    }
    mPr_SetItemCollectBit(mail->content.paperType + 0x2000);
}

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/submenu/tag_ovl/m_tag_ovl/func_80873510_jp.s")

/* Native money-sack selection callback. */
void func_80873694_jp(Submenu* s, struct_8085E9B0_unk_10088* m) {
    func_80871A60_jp(s, 0x2103);
}

/* Native money-sack selection callback. */
void func_808736B8_jp(Submenu* s, struct_8085E9B0_unk_10088* m) {
    func_80871A60_jp(s, 0x2100);
}

/* Native money-sack selection callback. */
void func_808736DC_jp(Submenu* s, struct_8085E9B0_unk_10088* m) {
    func_80871A60_jp(s, 0x2101);
}

/* Native money-sack selection callback. */
void func_80873700_jp(Submenu* s, struct_8085E9B0_unk_10088* m) {
    func_80871A60_jp(s, 0x2102);
}

void func_80873724_jp(Submenu* submenu, UNUSED Menu* menu) {
    HandOverlay* hand = submenu->unk_2C->hand;
    s32 index = func_8086F910_jp(&submenu->unk_2C->tag->tags[0]);
    u16 item = common_data.privateInfo->inventory.pockets[index];
    hand->nextAction = HAND_ACTION_CLOSE;
    hand->item = ((item >> 3 & 0xF) << 3) | 0x2C00;
    hand->itemCondition = mPr_GET_ITEM_COND(common_data.privateInfo->inventory.item_conditions, index);
    hand->holdTable = 0;
    hand->holdIndex = index;
    hand->unk_2EB = 0;
    common_data.privateInfo->inventory.pockets[index] = item - 1;
    func_8086F4AC_jp(submenu, 0, 0);
    func_8086FD3C_jp(submenu);
    sAdo_SysTrgStart(0x33);
}

void mTG_order_proc(Submenu* submenu, Menu* menu) {
    CatalogOverlay* catalog = submenu->unk_2C->catalog;
    CatalogPage* page =
        &catalog->pages[catalog->pageOrder[0]];

    submenu->unk_E0 = mRmTp_FtrItemNo2Item1ItemNo(
        page->itemList[page->topIndex + page->selectedRow]);

    if (catalog->itemData[catalog->itemDataIndex].price == 0) {
        submenu->unk_DF = 0;
    } else {
        submenu->unk_DF = 1;
    }

    func_80871760_jp(
        submenu, (struct_mSM_move_chg_base_arg0*)menu, 1);
}

extern void func_800B2008_jp(xyz_t*, u16);

void func_808738C8_jp(Submenu* submenu, Menu* menu) {
    TagInfo* tag = &submenu->unk_2C->tag->tags[0];
    InventoryOverlay* inventory = submenu->unk_2C->inventory;
    s32 index = func_8086F910_jp(tag);
    u16 item = common_data.privateInfo->inventory.pockets[index];
    func_800B2008_jp(&inventory->shovelPos, item);
    mPr_SetPossessionItem(common_data.privateInfo, index, 0, 0);
    func_8086F4AC_jp(submenu, 0, 0);
    func_80871760_jp(submenu, (struct_mSM_move_chg_base_arg0*)menu, TRUE);
}

void func_800B20A8_jp(s32 index);

void func_80873968_jp(u16 item) {
    s32 index;
    if (item >= 0x2D00 && item < 0x2D21) {
        index = item - 0x2D00;
    } else {
        index = 0;
    }
    func_800B20A8_jp(index);
}

/* Native creature release preserves the requested direction and selected item. */
extern void func_800B2060_jp(s16 angle, s16 item);
void func_808739B0_jp(Submenu* submenu, Menu* menu) {
    s32 index = func_8086F910_jp(&submenu->unk_2C->tag->tags[0]);
    u16 item = common_data.privateInfo->inventory.pockets[index];
    Game_Play* play = (Game_Play*)gamePT;
    Player* player = get_player_actor_withoutCheck(play);
    s16 angle;

    submenu->unk_DF = index;
    submenu->unk_E0 = item;
    if (menu->unk_38 == 13) {
        mPr_SetPossessionItem(common_data.privateInfo, index, (u16)menu->unk_3C, 0);
        angle = (s16)menu->unk_44;
    } else {
        mPr_SetPossessionItem(common_data.privateInfo, index, 0, 0);
        angle = player->actor.shape.rot.y;
    }
    func_8086F4AC_jp(submenu, 0, 0);
    func_80871760_jp(submenu, (struct_mSM_move_chg_base_arg0*)menu, TRUE);
    if (((item & 0xF00) >> 8) == 3) {
        func_800B2060_jp(angle, item);
    } else {
        func_80873968_jp(item);
    }
}

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/submenu/tag_ovl/m_tag_ovl/func_80873ADC_jp.s")

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/submenu/tag_ovl/m_tag_ovl/func_80873C88_jp.s")

void func_80873F38_jp(Submenu* submenu, Menu* menu) {
    TagListView* list = submenu->unk_2C->tagList;
    TagInfo* tag = &submenu->unk_2C->tag->tags[0];
    mSM_open_submenu(submenu, SUBMENU_PROGRAM_18, 2, list->entry[tag->row + list->top]);
    func_8086F4AC_jp(submenu, 0, 0);
    menu->procStatus = 2;
    sAdo_SysTrgStart(0x114);
}

extern s32 D_808792B8_jp[];

void func_80873FB4_jp(Submenu* submenu, Menu* menu,
                      TagInfo* tag) {
    u32 trigger = submenu->unk_2C->unk_10670.unk_1C;
    s32 price = TAG_HANIWA_PRICE(submenu);

    if (trigger & 0x5000) {
        TagOverlay* overlay = submenu->unk_2C->tag;
        TagInfo* previous =
            &overlay->tags[overlay->selectedTag - 1];

        func_8086F4AC_jp(submenu, previous->type, 1);
        sAdo_SysTrgStart(0x1003);
    } else if (trigger & 0x8000) {
        if (price == 0) {
            mTG_set_trade_cond(submenu, menu, 0, 0);
        } else {
            mTG_set_trade_cond(submenu, menu, 2, price);
        }
    } else if (trigger & 0xC) {
        if (trigger & 4) {
            price -= D_808792B8_jp[tag->col];

            if (price < 0) {
                price = 0;
            } else {
                sAdo_SysTrgStart(0x426);
            }
        } else {
            price += D_808792B8_jp[tag->col];

            if (price > 50000) {
                price = 50000;
            } else {
                sAdo_SysTrgStart(0x426);
            }
        }

        TAG_HANIWA_PRICE(submenu) = price;
    } else if (trigger & 3) {
        if (trigger & 2) {
            if (tag->col > 0) {
                tag->col--;
                sAdo_SysTrgStart(1);
            }
        } else {
            if (tag->col < 4) {
                tag->col++;
                sAdo_SysTrgStart(1);
            }
        }
    }
}

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/submenu/tag_ovl/m_tag_ovl/func_80874184_jp.s")

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/submenu/tag_ovl/m_tag_ovl/D_808742A8_jp.s")

/* GameCube mTG_check_trans_mail. */

#define MAILBOX_TAG_STATE(submenu) ((submenu)->unk_2C->mailbox)
s32 func_80874184_jp(Submenu*, Menu*, TagInfo*);
s32 func_80874328_jp(Submenu* submenu, Menu* menu, TagInfo* tag) {
    if (mMl_count_use_mail_space(common_data.nowHome->mailbox, HOME_MAILBOX_SIZE)) {
        return func_80874184_jp(submenu, menu, tag);
    }
    MAILBOX_TAG_STATE(submenu)->openFlag = FALSE;
    return FALSE;
}

/* Native scrolling list cursor, including two boundary rows. */
s32 func_80874394_jp(Submenu* submenu, TagInfo* tag, u32 trigger) {
    TagListView* list = submenu->unk_2C->tagList;
    s32 idx = tag->row + list->top;
    if (trigger & 4) {
        if (idx < list->count - 1) {
            if (idx + 2 == list->count || tag->row <= 0) {
                tag->row++;
            } else {
                list->top++;
            }
            return TRUE;
        }
    } else if (trigger & 8) {
        if (idx > 0) {
            if (idx == 1 || tag->row >= 2) {
                tag->row--;
            } else {
                list->top--;
            }
            return TRUE;
        }
    }
    return FALSE;
}

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/submenu/tag_ovl/m_tag_ovl/func_80874444_jp.s")

/* GameCube mTG_move_cursol_base_left. */
s32 func_80874680_jp(TagInfo* tag) {
    s32 result;
    if (tag->col > 0) {
        tag->col--;
        result = TRUE;
    } else {
        result = FALSE;
    }
    return result;
}

/* GameCube mTG_move_cursol_base_right. */
s32 func_808746A8_jp(TagInfo* tag) {
    s32 result;
    if (tag->col < D_80878A00_jp[tag->table].colCount - 1) {
        tag->col++;
        result = TRUE;
    } else {
        result = FALSE;
    }
    return result;
}

/* GameCube mTG_move_cursol_base_upper. */
s32 func_808746F8_jp(TagInfo* tag) {
    s32 result;
    if (tag->row > 0) {
        tag->row--;
        result = TRUE;
    } else {
        result = FALSE;
    }
    return result;
}

/* GameCube mTG_move_cursol_base_lower. */
s32 func_80874720_jp(TagInfo* tag) {
    s32 result;
    if (tag->row < D_80878A00_jp[tag->table].rowCount - 1) {
        tag->row++;
        result = TRUE;
    } else {
        result = FALSE;
    }
    return result;
}

s32 func_80874770_jp(u16 item) {
    s32 type = (item & 0xF000) >> 12;
    if (type == 2) {
        s32 cat = (item & 0xF00) >> 8;
        if (cat == 4 || cat == 8 || cat == 2 || (cat == 15 && item != 0x2F03)) {
            return TRUE;
        }
    }
    return FALSE;
}

s32 func_808747D0_jp(Submenu* submenu, s32 table) {
    HandOverlay* hand = submenu->unk_2C->hand;

    if (hand->item == 0) {
        if (table != 4) {
            return TRUE;
        }
    } else if (hand->itemCondition != 0 ||
               ((hand->item & 0xF000) >> 12) == 1) {
        if (table == 0 || table == 1) {
            return TRUE;
        }
    } else {
        s32 category = (hand->item & 0xF00) >> 8;

        if (table == 2) {
            if (category == 1) {
                return TRUE;
            }
        } else if (table == 4) {
            if (category == 4) {
                return TRUE;
            }
        } else if (table == 3) {
            if (func_80874770_jp(hand->item)) {
                return TRUE;
            }
        } else {
            return TRUE;
        }
    }

    return FALSE;
}

s32 mTG_move_cursol_between_table_inventory_left(Submenu* submenu, TagInfo* tag) {
    if (tag->table == 1) {
        if (mMl_check_not_used_mail(
                &submenu->unk_2C->hand->mail) == TRUE) {
            if (tag->row < 2 &&
                func_808747D0_jp(submenu, 2)) {
                tag->table = 2;
                tag->row = 0;
                return TRUE;
            }

            tag->table = 0;
            tag->col = 4;
            tag->row -= 2;

            if (tag->row < 0) {
                tag->row = 0;
            }

            return TRUE;
        }
    } else if (tag->table == 8) {
        if (submenu->unk_2C->inventory->pageOrder[0] != 1) {
            tag->table = 7;
            tag->col = 7;
            return TRUE;
        }

        tag->table = 1;
        tag->col = 1;

        if (tag->row == 0) {
            tag->row = 0;
        } else if (tag->row == 1) {
            tag->row = 2;
        } else {
            tag->row = 3;
        }

        return TRUE;
    } else if (tag->table == 2) {
        if (func_808747D0_jp(submenu, 3)) {
            tag->table = 3;
            return TRUE;
        }
    } else if (tag->table == 0) {
        if (func_80871708_jp(submenu) == TRUE) {
            tag->table = 8;

            if (tag->row == 0) {
                tag->row = 1;
            } else {
                tag->row = 2;
            }

            submenu->unk_2C->hand->moveFlag = 2;
            return TRUE;
        }
    } else if (tag->table == 3) {
        if (func_80871708_jp(submenu) == TRUE) {
            tag->table = 8;
            submenu->unk_2C->hand->moveFlag = 2;
            return TRUE;
        }
    } else if (tag->table == 7) {
        submenu->unk_2C->hand->moveFlag = 2;
        tag->table = 8;

        if (tag->row >= 3) {
            tag->row = 2;
        }

        tag->col = 0;
        return TRUE;
    }

    return FALSE;
}

s32 mTG_move_cursol_between_table_inventory_right(Submenu* submenu, TagInfo* tag) {
    if (tag->table == 2) {
        tag->table = 1;
        tag->row = 1;
        return TRUE;
    } else if (tag->table == 0) {
        if (func_808747D0_jp(submenu, 1)) {
            tag->table = 1;
            tag->col = 0;
            tag->row += 2;
            return TRUE;
        }
    } else if (tag->table == 1) {
        if (func_80871708_jp(submenu) == TRUE) {
            tag->table = 8;
            tag->col = 0;
            tag->row = (tag->row + 1) >> 1;
            return TRUE;
        }
    } else if (tag->table == 7) {
        tag->table = 8;
        tag->col = 0;
        if (tag->row > 2) {
            tag->row = 2;
        }
        return TRUE;
    } else if (tag->table == 3) {
        if (func_808747D0_jp(submenu, 2)) {
            tag->table = 2;
            return TRUE;
        }
    } else if (tag->table == 8) {
        if (submenu->unk_2C->inventory->pageOrder[0] != 1) {
            tag->table = 7;
        } else if (tag->row == 0) {
            tag->table = 3;
        } else {
            tag->table = 0;
            tag->row--;
        }
        submenu->unk_2C->hand->moveFlag = 3;
        return TRUE;
    }
    return FALSE;
}

s32 mTG_move_cursol_between_table_inventory_upper(Submenu* submenu, TagInfo* tag) {
    if (tag->table == 4) {
        tag->table = 0;
        tag->col = 4;
        tag->row = 2;
        return TRUE;
    } else if (tag->table == 0) {
        HandOverlay* hand = submenu->unk_2C->hand;
        s32 category = (hand->item & 0xF00) >> 8;

        if (((hand->item & 0xF000) >> 12) == 2 &&
            hand->itemCondition == 0) {
            if (category == 1) {
                tag->table = 2;
                tag->col = 0;
                tag->row = 0;
                return TRUE;
            } else if (func_80874770_jp(hand->item)) {
                tag->table = 3;
                tag->col = 0;
                tag->row = 0;
                return TRUE;
            }
        }

        if (tag->col < 2) {
            if (func_808747D0_jp(submenu, 3)) {
                tag->table = 3;
                tag->col = 0;
                tag->row = 0;
                return TRUE;
            }
        } else {
            if (func_808747D0_jp(submenu, 2)) {
                tag->table = 2;
                tag->col = 0;
                tag->row = 0;
                return TRUE;
            }
        }
    } else if (tag->table == 2) {
        if (func_808747D0_jp(submenu, 3)) {
            tag->table = 3;
            return TRUE;
        }
    }

    return FALSE;
}

/* GameCube mTG_move_cursol_between_table_inventory_lower. */
s32 func_80874E08_jp(Submenu* submenu, TagInfo* tag) {
    if (tag->table == 0) {
        if (tag->col == 4 && func_808747D0_jp(submenu, 4)) {
            tag->table = 4;
            tag->col = 0;
            tag->row = 0;
            return TRUE;
        }
    } else if (tag->table == 2) {
        tag->table = 0;
        tag->col = 4;
        return TRUE;
    } else if (tag->table == 3) {
        tag->table = 0;
        return TRUE;
    }
    return FALSE;
}

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/submenu/tag_ovl/m_tag_ovl/func_80874EA4_jp.s")

s32 func_808750DC_jp(Submenu* submenu,
                     TagInfo* tag, u32 trigger) {
    TagListView* list = submenu->unk_2C->tagList;

    if (trigger & 4) {
        if (tag->table == 12) {
            tag->table = 13;
            tag->row = 0;
            return 1;
        }
    } else if ((trigger & 8) && tag->table == 13) {
        s32 count;

        tag->table = 12;
        count = list->count;

        if (count == 0) {
            tag->row = 0;
        } else if (count < 3) {
            tag->row = count - 1;
        } else {
            tag->row = 2;
        }

        return 1;
    }

    return 0;
}

/* GameCube mTG_move_cursol_between_table_haniwa. */
s32 func_80875180_jp(TagInfo* tag, s32 flags) {
    if ((flags & 4) && tag->table == 6) {
        if (tag->col == 3) {
            tag->col = 4;
        } else {
            tag->col += 2;
        }
        tag->table = 0;
        return TRUE;
    }
    if ((flags & 8) && tag->table == 0) {
        tag->table = 6;
        if (tag->col < 2) {
            tag->col = 0;
        } else {
            tag->col -= 2;
        }
        tag->row = 0;
        return TRUE;
    }
    return FALSE;
}

s32 func_80875214_jp(Submenu* submenu, TagInfo* tag, s32 flags) {
    if ((flags & 2) && tag->table == 1) {
        if (func_80871708_jp(submenu)) {
            tag->table = 5;
            tag->col = 1;
            return TRUE;
        }
    } else if ((flags & 1) && tag->table == 5) {
        tag->table = 1;
        tag->col = 0;
        return TRUE;
    }
    return FALSE;
}

s32 mTG_move_cursol_between_table_catalog(Submenu* submenu, TagInfo* tag, u32 trigger) {
    if (trigger & 2) {
        CatalogOverlay* catalog = submenu->unk_2C->catalog;
        CatalogPage* page = &catalog->pages[catalog->pageOrder[0]];
        if (tag->table == 15) {
            if (tag->row >= 4) {
                tag->row--;
            }
            if (page->itemCount == 0) {
                tag->row = 0;
            } else if (tag->row >= page->itemCount) {
                tag->row = page->itemCount - 1;
            } else if (tag->row >= 6) {
                tag->row = 6;
            }
            tag->table = 14;
            catalog->changed = TRUE;
            return TRUE;
        }
    } else if (trigger & 1) {
        if (tag->table == 14) {
            tag->table = 15;
            if (tag->row >= 3) {
                tag->row++;
            }
            return TRUE;
        }
    }
    return FALSE;
}

s32 mTG_move_cursol_between_table_inventory_left(Submenu*, TagInfo*);
s32 func_80874E08_jp(Submenu*, TagInfo*);
s32 mTG_move_cursol_between_table_inventory_upper(Submenu*, TagInfo*);
s32 mTG_move_cursol_between_table_inventory_right(Submenu*, TagInfo*);

s32 func_808753A4_jp(Submenu* submenu, TagInfo* tag, struct_8085E9B0_unk_10088* menu, s32 flags) {
    if (menu->unk_38 == 0 || menu->unk_38 == 13) {
        if (flags & 2) {
            return mTG_move_cursol_between_table_inventory_left(submenu, tag);
        } else if (flags & 4) {
            return func_80874E08_jp(submenu, tag);
        } else if (flags & 8) {
            return mTG_move_cursol_between_table_inventory_upper(submenu, tag);
        } else {
            return mTG_move_cursol_between_table_inventory_right(submenu, tag);
        }
    }
    return FALSE;
}

extern s32 func_80874444_jp(Submenu*, TagInfo*, u32);
extern s32 func_80874EA4_jp(Submenu*, TagInfo*, u32);

/* GameCube mTG_move_cursol_base; native menu families. */
s32 func_80875434_jp(
    Submenu* submenu,
    TagInfo* tag,
    struct_8085E9B0_unk_10088* menu
) {
    u32 trigger = submenu->unk_2C->unk_10670.unk_1C;
    s32 ret = FALSE;

    if (trigger & 0xF) {
        if (tag->table == 12) {
            ret = func_80874394_jp(submenu, tag, trigger);
        } else if (tag->table == 14) {
            ret = func_80874444_jp(submenu, tag, trigger);
        } else if (trigger & 2) {
            ret = func_80874680_jp(tag);
        } else if (trigger & 4) {
            ret = func_80874720_jp(tag);
        } else if (trigger & 8) {
            ret = func_808746F8_jp(tag);
        } else {
            ret = func_808746A8_jp(tag);
        }

        if (ret == FALSE) {
            if (menu->unk_00 == 19) {
                ret = func_808750DC_jp(submenu, tag, trigger);
            } else if (menu->unk_00 == 17) {
                ret = func_80874EA4_jp(submenu, tag, trigger);
            } else if (menu->unk_00 == 14) {
                ret = func_80875180_jp(tag, trigger);
            } else if (menu->unk_00 == 11) {
                ret = func_80875214_jp(submenu, tag, trigger);
            } else if (menu->unk_00 == 20) {
                ret = mTG_move_cursol_between_table_catalog(
                    submenu, tag, trigger);
            } else {
                ret = func_808753A4_jp(
                    submenu, tag, menu, trigger);
            }
        }
    } else {
        ret = FALSE;
    }
    return ret;
}

extern s32* D_8087938C_jp[4];

s32 func_80875610_jp(Submenu* submenu, u16 item, s32 index) {
    InventoryOverlay* inv = submenu->unk_2C->inventory;
    u32 cond = mPr_GET_ITEM_COND(
        common_data.privateInfo->inventory.item_conditions, index);
    s32 type = (item & 0xF000) >> 12;
    s32 category = (item & 0xF00) >> 8;
    s32 result;

    if (cond & mPr_ITEM_COND_PRESENT) {
        result = 11;
    } else if (cond & mPr_ITEM_COND_QUEST) {
        result = 8;
    } else if (1 == ((item & 0xF000) >> 12)) {
        result = D_8087938C_jp[common_data.unk_10001][4];
    } else {
        if (category == 12 && (item & 7) + 1 == 1) {
            category = 5;
        }
        result = D_8087938C_jp[common_data.unk_10001][category];
    }

    if (inv != NULL) {
        if (type == 2 && category == 3 && inv->releaseFlag == TRUE) {
            result = 7;
        } else if (common_data.privateInfo->equipment == 0x2202 &&
                   inv->shovelFlag == TRUE &&
                   !(type == 2 && category == 13)) {
            if (result == 1) {
                result = 2;
            } else if (result == 3) {
                result = 4;
            } else if (result == 5) {
                result = 6;
            } else if (result == 31) {
                result = 32;
            }
        }
    }

    if (mEv_CheckFirstJob()) {
        if (result == 9) {
            result = 10;
        }
    }

    return result;
}

s32 mTG_select_tag_decide_item(Submenu* submenu, Menu* menu, TagInfo* tag) {
    s32 index = func_8086F910_jp(tag);
    u16 item = common_data.privateInfo->inventory.pockets[index];
    if (item != 0) {
        if (menu->unk_00 == 1) {
            switch (menu->unk_38) {
                case 0: return func_80875610_jp(submenu, item, index);
                case 5: return 0x1C;
                case 6: return 0x1D;
                case 8: return 0x1B;
                case 11: return 0x24;
                case 9:
                case 10: return 0x23;
                default: break;
            }
        } else {
            return 8;
        }
    }
    return 0;
}

extern s32 D_8087939C_jp[];
s32 mTG_select_tag_decide_mail(Submenu* submenu, Menu* menu, TagInfo* tag) {
    Mail_c* mail = mTG_get_mail_pointer(submenu, NULL);
    if (mMl_check_not_used_mail(mail) != TRUE) {
        if (menu->unk_00 == 17 || menu->unk_00 == 11) {
            if (mail->content.font == 3 || mail->content.font == 0) {
                return 20;
            } else {
                return 19;
            }
        }
        if (menu->unk_38 == 7) {
            if (mMl_check_send_mail(mail)) {
                return 30;
            }
        } else {
            s32 flags = 0;
            s32 ret;
            if (mail->present != 0) {
                flags |= 1;
            }
            if (!mMl_check_send_mail(mail)) {
                flags |= 2;
            }
            ret = D_8087939C_jp[flags];
            if (common_data.unk_10001 != 0 || mail->content.font == 3 || mail->content.font == 0) {
                if (ret == 22) {
                    ret = 23;
                } else if (ret == 19) {
                    ret = 20;
                }
            }
            return ret;
        }
    }
    return 0;
}

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/submenu/tag_ovl/m_tag_ovl/func_808759C8_jp.s")

/* GameCube mTG_select_tag_decide_player; native equipment action. */
s32 func_80875A84_jp(Submenu* submenu, struct_8085E9B0_unk_10088* menu, TagInfo* tag) {
    u16 item = common_data.privateInfo->equipment;
    if (item != 0) {
        return 8;
    } else {
        return 0;
    }
}

/* GameCube mTG_select_tag_decide_bg. */
s32 func_80875AB8_jp(Submenu* submenu, struct_8085E9B0_unk_10088* menu, TagInfo* tag) {
    return 0;
}

/* GameCube mTG_select_tag_decide_haniwa; native trade codes. */
s32 func_80875AD0_jp(Submenu* submenu, struct_8085E9B0_unk_10088* menu, TagInfo* tag) {
    u16 item = common_data.save.homes[menu->unk_3C].haniwa.items[tag->col].item;
    if (item != 0) {
        if (menu->unk_38 == 0) {
            return 37;
        } else if (common_data.save.homes[menu->unk_3C].haniwa.items[tag->col].exchangeType != 1) {
            return 40;
        }
    }
    return 0;
}

/* GameCube mTG_select_tag_decide_collect. */
s32 func_80875B60_jp(Submenu* submenu, struct_8085E9B0_unk_10088* menu, TagInfo* tag) {
    submenu->unk_2C->tag->itemNameWaitTime = 0;
    return 0;
}

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/submenu/tag_ovl/m_tag_ovl/func_80875B88_jp.s")

/* GameCube mTG_select_tag_decide_cpmail_wchange; native page delay. */
s32 func_80875BF4_jp(Submenu* submenu, Menu* menu, TagInfo* tag) {
    TagCPMailView* overlay = submenu->unk_2C->cpMail;

    if (tag->row != overlay->page) {
        overlay->nextPage = tag->row;
        overlay->pageMoveTimer = 20;
        submenu->unk_2C->hand->nopHand(submenu);
        sAdo_SysTrgStart(0x41C);
    }
    return 0;
}

s32 mTG_select_tag_decide_cpmail_title(Submenu* submenu,
                     Menu* menu, TagInfo* tag) {
    TagCPMailView* cp = submenu->unk_2C->cpMail;

    mSM_open_submenu_new(
        submenu, 10, 4, 10,
        (s32)((u8*)cp + 2 + cp->page * 10));

    menu->procStatus = 2;
    submenu->unk_2C->hand->nopHand(submenu);

    return 0;
}

s32 func_80875CF0_jp(Submenu* submenu,
                     Menu* menu, TagInfo* tag) {
    TagListView* list = submenu->unk_2C->tagList;
    s32 result = 0;

    if (list->entry[tag->row + list->top] != -1) {
        return 42;
    }

    return result;
}

s32 func_80875D38_jp(Submenu* submenu, struct_8085E9B0_unk_10088* menu, TagInfo* tag) {
    submenu->unk_2C->moveChgBase((struct_mSM_move_chg_base_arg0*)menu, 4);
    submenu->unk_2C->hand->nopHand(submenu);
    sAdo_SysTrgStart(0x24);
    return 0;
}

s32 mTG_select_tag_decide_catalog(Submenu* submenu,
                     Menu* menu, TagInfo* tag) {
    CatalogOverlay* catalog = submenu->unk_2C->catalog;
    CatalogPage* page =
        &catalog->pages[catalog->pageOrder[0]];
    s32 index = tag->row + page->topIndex;
    s32 result = 0;

    if (page->itemList[index] != 0) {
        return 41;
    }

    return result;
}

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/submenu/tag_ovl/m_tag_ovl/func_80875E20_jp.s")

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/submenu/tag_ovl/m_tag_ovl/func_80875EE4_jp.s")

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/submenu/tag_ovl/m_tag_ovl/func_80876004_jp.s")

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/submenu/tag_ovl/m_tag_ovl/func_80876204_jp.s")

s32 mTG_check_move_proc(Submenu* submenu, TagInfo* tag) {
    InventoryOverlay* inv = submenu->unk_2C->inventory;
    if (inv == NULL) {
        return TRUE;
    }
    if ((tag->table == 0 &&
         ((1 << (tag->row * 5 + tag->col)) & inv->selectableItemBits) == 0) ||
        (tag->table == 1 &&
         ((1 << (tag->row * 2 + tag->col)) & inv->selectableMailBits) == 0)) {
        return FALSE;
    }
    return TRUE;
}

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/submenu/tag_ovl/m_tag_ovl/func_80876558_jp.s")

/* GameCube mTG_move_base_mailbox (native two-state variant). */
void func_80876558_jp(Submenu*, Menu*, TagInfo*);
void func_80876A94_jp(Submenu* submenu, Menu* menu, TagInfo* tag) {
    NativeMailboxTagState* state = MAILBOX_TAG_STATE(submenu);
    if (state->openFlag == 1 && func_80874328_jp(submenu, menu, tag)) {
        state->displayFlag = TRUE;
    } else {
        func_80876558_jp(submenu, menu, tag);
        state->displayFlag = FALSE;
    }
}

void func_80876B18_jp(Submenu* submenu, TagInfo* tag) {
    InventoryOverlay* inv = submenu->unk_2C->inventory;

    inv->removeTimer--;
    if (inv->removeTimer == 0) {
        s32 index = func_8086F910_jp(tag);

        if (tag->table == 0) {
            u32 cond = mPr_GET_ITEM_COND(
                common_data.privateInfo->inventory.item_conditions,
                index);

            if (cond & mPr_ITEM_COND_PRESENT) {
                common_data.privateInfo->inventory.item_conditions =
                    (common_data.privateInfo->inventory.item_conditions &
                     ~((u32)mPr_ITEM_COND_NUM << ((u32)index << 1))) |
                    ((u32)mPr_ITEM_COND_NORMAL << ((u32)index << 1));

                inv->itemScaleType[index] = 0;
            } else {
                u8* scale = inv->itemScaleType;
                s32 i;

                mPr_SetPossessionItem(common_data.privateInfo,
                                      (u32)index, 0,
                                      mPr_ITEM_COND_NORMAL);

                for (i = 0; i < 15; i++, scale++) {
                    *scale = 0;
                }
            }

            func_8086FD3C_jp(submenu);
        } else {
            mMl_clear_mail(mTG_get_mail_pointer(submenu, NULL));
            func_8086FD3C_jp(submenu);
        }
    }
}

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/submenu/tag_ovl/m_tag_ovl/func_80876C50_jp.s")

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/submenu/tag_ovl/m_tag_ovl/func_80876D90_jp.s")

/* GameCube mTG_get_special_color; native menu selection. */
s32 func_80877290_jp(struct_8085E9B0_unk_10088* menu) {
    if (menu->unk_00 == 19) {
        return 1;
    } else if (menu->unk_00 == 20) {
        return 2;
    }
    return 0;
}

/* 44 contiguous pointer/line-count records; interior linker labels remain for native callers. */
extern TagSelectData D_80878F08_jp[44];
extern Gfx* D_8087944C_jp[3][5];
extern Gfx* D_80879488_jp[5];
extern Color_RGBA8 D_80879404_jp[3][3];
extern Color_RGBA8 D_80879428_jp[3][3];
extern Color_RGBA8 D_8087949C_jp[3];
extern Gfx D_C000200[];
extern Gfx D_C004630[];

/* Native counterpart of GameCube mTG_set_win_field. */
#define mTG_set_win_field func_808772C8_jp
void mTG_set_win_field(GraphicsContext* gfxCtx, Menu* menu,
                      TagInfo* tag, f32 x, f32 y,
                      s32 kind, s32 index) {
    Gfx** lists;
    TagSelectData* data = &D_80878F08_jp[tag->type];
    Color_RGBA8* color;
    s32 colorIndex = func_80877290_jp(menu);
    Color_RGBA8* env;
    f32 cursorX;
    Gfx* gfx;
    f32 cursorY;

    if (kind == 1 && func_8086FCF4_jp(tag)) {
        lists = D_80879488_jp;
    } else {
        lists = D_8087944C_jp[kind];
    }

    Matrix_scale(16.0f, 16.0f, 1.0f, 0);
    Matrix_translate(tag->basePos[0] + x,
                     tag->basePos[1] + y, 140.0f, 1);
    Matrix_scale(tag->scale, tag->scale, 1.0f, 1);

    gfx = gfxCtx->polyOpa.p;

    gSPDisplayList(gfx++, D_C000200);
    gDPSetAlphaCompare(gfx++, G_AC_THRESHOLD);
    gDPSetBlendColor(gfx++, 255, 255, 255, 40);

    Matrix_push();
    Matrix_translate(tag->bodyOffset[0], tag->bodyOffset[1],
                     0.0f, 1);
    Matrix_scale(tag->bodyScale[0], tag->bodyScale[1],
                 1.0f, 1);
    gSPMatrix(gfx++, _Matrix_to_Mtx_new(gfxCtx),
              G_MTX_NOPUSH | G_MTX_LOAD | G_MTX_MODELVIEW);
    gSPDisplayList(gfx++, lists[1]);
    Matrix_pull();

    if (tag->arrowDir != 0) {
        Matrix_push();
        Matrix_scale(tag->arrowScale[0], tag->arrowScale[1],
                     1.0f, 1);
        gSPMatrix(gfx++, _Matrix_to_Mtx_new(gfxCtx),
                  G_MTX_NOPUSH | G_MTX_LOAD | G_MTX_MODELVIEW);

        if (tag->arrowDir == 1) {
            color = &D_80879428_jp[colorIndex][index];
            gDPSetPrimColor(gfx++, 0, 255,
                            color->r, color->g, color->b, 255);
            gSPDisplayList(gfx++, lists[2]);
        } else {
            gSPDisplayList(gfx++, lists[4]);
            color = &D_80879428_jp[colorIndex][index];
            gDPSetPrimColor(gfx++, 0, 255,
                            color->r, color->g, color->b, 255);
            gSPDisplayList(gfx++, lists[3]);
        }

        Matrix_pull();
    }

    env = &D_80879428_jp[colorIndex][index];
    gDPPipeSync(gfx++);
    color = &D_80879404_jp[colorIndex][index];
    gDPSetPrimColor(gfx++, 0, 128,
                    color->r, color->g, color->b, 255);
    gDPSetEnvColor(gfx++, env->r, env->g, env->b, 150);

    Matrix_push();
    Matrix_translate(tag->bodyOffset[0], tag->bodyOffset[1],
                     0.0f, 1);
    Matrix_scale(tag->bodyScale[0], tag->bodyScale[1],
                 1.0f, 1);
    gSPMatrix(gfx++, _Matrix_to_Mtx_new(gfxCtx),
              G_MTX_NOPUSH | G_MTX_LOAD | G_MTX_MODELVIEW);
    gSPDisplayList(gfx++, lists[0]);
    Matrix_pull();

    if (data->words != NULL && tag->type != 0x27) {
        f32 row;

        if (tag->type == 0x2B) {
            row = tag->row + 2;
        } else if (tag->type == 0x19) {
            row = tag->row + 1;
        } else {
            row = tag->row;
        }

        cursorX = (-4.0f + tag->bodyOffset[0]) + tag->textOffset[0];
        cursorY = ((-8.0f + tag->bodyOffset[1]) + tag->textOffset[1]) - row * 16.0f;
        Matrix_translate(cursorX, cursorY, 0.0f, 1);

        gSPMatrix(gfx++, _Matrix_to_Mtx_new(gfxCtx),
                  G_MTX_NOPUSH | G_MTX_LOAD | G_MTX_MODELVIEW);

        color = &D_8087949C_jp[colorIndex];
        gDPSetPrimColor(gfx++, 0, 255,
                        color->r, color->g, color->b, 255);
        gSPDisplayList(gfx++, D_C004630);
    }

    gDPPipeSync(gfx++);
    gDPSetAlphaCompare(gfx++, G_AC_NONE);
    gDPSetBlendColor(gfx++, 255, 255, 255, 8);

    gfxCtx->polyOpa.p = gfx;
}

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/submenu/tag_ovl/m_tag_ovl/func_8087792C_jp.s")

extern u8 D_80878AC0_jp[4];
extern u8 D_80878AC4_jp[8];
extern u8 D_80878ACC_jp[8];
extern u8 D_80878AD4_jp[4];
extern u8 D_80878AD8_jp[4];
extern u8 D_80878ADC_jp[4];
extern u8 D_80878ADE_jp[2]; /* Native alias of the second half of D_80878ADC_jp. */

extern Color_RGBA8 D_808794C0_jp;
extern Color_RGBA8 D_808794C4_jp;
extern Color_RGBA8 D_808794C8_jp;
extern Color_RGBA8 D_808794CC_jp;
extern Color_RGBA8 D_808794D0_jp;
extern Color_RGBA8 D_808794D4_jp;

void func_80877B0C_jp(Game_Play* play, TagInfo* tag,
                     f32 x, f32 y, f32 scale,
                     f32 charWidth, f32 lineHeight) {
    u8* str;
    s32 length;
    Color_RGBA8* color;
    s32 used;

    if (tag->str2Type == 4) {
        str = &D_80878AD8_jp[2];
        length = 2;
        color = &D_808794C8_jp;
    } else {
        str = D_80878AD8_jp;
        length = 4;
        color = &D_808794C0_jp;
    }

    func_80090E98_jp(
        &play->state, tag->str0, 6, x, y,
        color->r, color->g, color->b,
        255, 0, 0, scale, scale, 0);

    used = mMl_strlen((const char*)tag->str0, 6, 0x20);

    func_80090E98_jp(
        &play->state, str, length,
        used * charWidth + x, y,
        90, 60, 50, 255, 0, 0, scale, scale, 0);

    y += lineHeight;

    if (tag->str2Type == 1) {
        str = D_80878ACC_jp;
        length = 6;
    } else if (tag->str2Type == 8) {
        str = D_80878AC0_jp;
        length = 4;
    } else {
        str = D_80878AD4_jp;
        length = 4;
    }

    func_80090E98_jp(
        &play->state, str, length, x, y,
        90, 60, 50, 255, 0, 0, scale, scale, 0);

    y += lineHeight;

    if (tag->str2Type == 9) {
        str = D_80878AC4_jp;
        length = 7;
        color = &D_808794C8_jp;
    } else {
        str = tag->str1;
        length = 6;

        if (tag->str2Type == 3) {
            color = &D_808794C8_jp;
        } else if (tag->str2Type == 8) {
            color = &D_808794D0_jp;
        } else if (tag->str2Type == 6) {
            color = &D_808794D0_jp;
        } else if (tag->str2Type == 5) {
            color = &D_808794CC_jp;
        } else if (tag->str2Type == 7) {
            color = &D_808794D4_jp;
        } else {
            color = &D_808794C4_jp;
        }
    }

    func_80090E98_jp(
        &play->state, str, length, x, y,
        color->r, color->g, color->b,
        255, 0, 0, scale, scale, 0);

    used = mMl_strlen((const char*)tag->str1, 6, 0x20);

    if (tag->str2Type != 8 && tag->str2Type != 9) {
        if (tag->str2Type == 3 || tag->str2Type == 7) {
            str = D_80878ADE_jp;
            length = 2;
        } else {
            str = D_80878ADC_jp;
            length = 4;
        }

        func_80090E98_jp(
            &play->state, str, length,
            used * charWidth + x, y,
            90, 60, 50, 255, 0, 0, scale, scale, 0);
    }
}


void mTG_set_select(Game* game, Menu* menu,
                      TagInfo* tag, char** words,
                      s32 count, f32 x, f32 y,
                      f32 scale, f32 lineHeight) {
    s32 colorIndex = func_80877290_jp(menu);
    s32 i;
    Color_RGBA8* color;

    for (i = 0; i < count; i++, words++) {
        if (i == tag->row) {
            color = &D_808793EC_jp[colorIndex];
        } else {
            color = &D_808793F8_jp[colorIndex];
        }

        func_80090E98_jp(
            game,
            (u8*)*words,
            8,
            x, y,
            color->r, color->g, color->b,
            255,
            0, 0,
            scale, scale,
            0);

        y += lineHeight;
    }
}

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/submenu/tag_ovl/m_tag_ovl/func_80877FF4_jp.s")

void mTG_set_character_item(Submenu* submenu,
                      Game_Play* play,
                      GraphicsContext* gfxCtx,
                      TagInfo* tag,
                      f32 baseX, f32 baseY) {
    f32 scale = tag->scale;
    f32 x;
    f32 y;
    Color_RGBA8* color;

    if (fabsf(scale) < 0.008f) {
        return;
    }

    if (tag->table == 15) {
        color = &D_808794DC_jp;
    } else {
        color = &D_808794D8_jp;
    }

    x = 160.0f + (tag->basePos[0] + baseX + scale * (tag->bodyOffset[0] + tag->textOffset[0]));

    y = 120.0f - (tag->basePos[1] + baseY + scale * (tag->bodyOffset[1] + tag->textOffset[1]));

    submenu->unk_2C->setCharMatrix(gfxCtx);

    func_80090E98_jp(
        &play->state,
        tag->str0, 10,
        x, y,
        color->r, color->g, color->b,
        255, 0, 0,
        scale, scale, 0);
}

void mTG_set_character_q_item(Submenu* submenu,
                      Game_Play* play,
                      GraphicsContext* gfxCtx,
                      TagInfo* tag,
                      f32 baseX, f32 baseY) {
    f32 scale = tag->scale;
    f32 x;
    f32 y;

    if (fabsf(scale) < 0.008f) {
        return;
    }

    x = 160.0f + (tag->basePos[0] + baseX + scale * (tag->bodyOffset[0] + tag->textOffset[0]));

    y = 120.0f - (tag->basePos[1] + baseY + scale * (tag->bodyOffset[1] + tag->textOffset[1]));

    submenu->unk_2C->setCharMatrix(gfxCtx);

    scale *= 0.75f;

    func_80877B0C_jp(
        play,
        tag,
        x, y,
        scale,
        12.0f * scale,
        16.0f * scale);
}

void mTG_set_dl(Submenu* submenu,
                      Menu* menu,
                      GraphicsContext* gfxCtx,
                      Game_Play* play,
                      TagInfo* tag,
                      f32 x, f32 y,
                      s32 index) {
    if (tag->type == 0) {
        if (tag->arrowDir != 0) {
            if (tag->str2Type != 0) {
                func_808772C8_jp(
                    gfxCtx, menu, tag,
                    x, y, 1, 0);

                func_808783F0_jp(
                    submenu, play, gfxCtx,
                    tag, x, y);
            } else {
                func_808772C8_jp(
                    gfxCtx, menu, tag,
                    x, y, 0, 0);

                func_808782A4_jp(
                    submenu, play, gfxCtx,
                    tag, x, y);
            }
        }
    } else {
        func_808772C8_jp(
            gfxCtx, menu, tag,
            x, y, 2, index);

        func_80877FF4_jp(
            submenu, menu, play, gfxCtx,
            tag, x, y);
    }
}

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/submenu/tag_ovl/m_tag_ovl/func_80878648_jp.s")

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/submenu/tag_ovl/m_tag_ovl/mTG_tag_ovl_construct.s")

void mTG_tag_ovl_destruct(Submenu* submenu) {
    submenu->unk_2C->tag = NULL;
}
