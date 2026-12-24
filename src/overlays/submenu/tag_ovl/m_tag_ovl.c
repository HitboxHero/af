#include "global.h"
#include "m_submenu.h"
#include "m_lib.h"
#include "audio.h"
#include "overlays/submenu/hand_ovl/m_hand_ovl.h"

#include "overlays/submenu/submenu_ovl/m_submenu_ovl.h"
#include "m_tag_ovl.h"

s32 func_80072340_jp(xyz_t);
s32 func_800721E4_jp(xyz_t);
void func_8086F4AC_jp(Submenu*, s32, s32);
void func_808717BC_jp(Submenu*, struct_8085E9B0_unk_10088*, s32, s32, s32);
void func_80871DB4_jp(Submenu*, struct_8085E9B0_unk_10088*, s32, s32);
void func_80871A60_jp(Submenu*, u16);

s32 func_8086FA88_jp(char**, s32);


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
extern s32 func_800BB4B0_jp(u8*, u8*);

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

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/submenu/tag_ovl/m_tag_ovl/func_8086F44C_jp.s")

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/submenu/tag_ovl/m_tag_ovl/func_8086F4AC_jp.s")

/* GameCube mTG_get_item_name_wait_time; native eight or ten updates. */
s16 func_8086F644_jp(TagInfo* tag) {
    tag->scale = 0.0f;
    if (tag->table == 15) {
        return 8;
    }
    return 10;
}

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/submenu/tag_ovl/m_tag_ovl/func_8086F66C_jp.s")

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/submenu/tag_ovl/m_tag_ovl/func_8086F764_jp.s")

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/submenu/tag_ovl/m_tag_ovl/func_8086F910_jp.s")

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/submenu/tag_ovl/m_tag_ovl/func_8086F960_jp.s")

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/submenu/tag_ovl/m_tag_ovl/func_8086F9D8_jp.s")

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/submenu/tag_ovl/m_tag_ovl/func_8086FA30_jp.s")

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/submenu/tag_ovl/m_tag_ovl/func_8086FA88_jp.s")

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

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/submenu/tag_ovl/m_tag_ovl/func_8086FBE4_jp.s")

/* Native tag detail window row selection. */
s32 func_8086FCF4_jp(TagInfo* tag) {
    if ((tag->str2Type == 1 && tag->row == 0) || (tag->str2Type != 1 && tag->row < 3)) {
        return TRUE;
    }
    return FALSE;
}

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/submenu/tag_ovl/m_tag_ovl/func_8086FD3C_jp.s")

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/submenu/tag_ovl/m_tag_ovl/func_80870334_jp.s")

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/submenu/tag_ovl/m_tag_ovl/func_8087047C_jp.s")

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/submenu/tag_ovl/m_tag_ovl/func_8087072C_jp.s")

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/submenu/tag_ovl/m_tag_ovl/func_8087080C_jp.s")

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/submenu/tag_ovl/m_tag_ovl/func_80870974_jp.s")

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

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/submenu/tag_ovl/m_tag_ovl/func_808715C8_jp.s")

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/submenu/tag_ovl/m_tag_ovl/func_80871664_jp.s")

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

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/submenu/tag_ovl/m_tag_ovl/func_80871894_jp.s")

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/submenu/tag_ovl/m_tag_ovl/func_808718E0_jp.s")

/* GameCube mTG_itemNo_to_amount; native item IDs. */
s32 func_808719FC_jp(u16 item) {
    if (item == 0x2100) return 1000;
    else if (item == 0x2101) return 10000;
    else if (item == 0x2102) return 30000;
    else if (item == 0x2103) return 100;
    return 0;
}

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/submenu/tag_ovl/m_tag_ovl/func_80871A60_jp.s")

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/submenu/tag_ovl/m_tag_ovl/func_80871B44_jp.s")

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/submenu/tag_ovl/m_tag_ovl/func_80871C18_jp.s")

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/submenu/tag_ovl/m_tag_ovl/func_80871CF8_jp.s")

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/submenu/tag_ovl/m_tag_ovl/func_80871DB4_jp.s")

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/submenu/tag_ovl/m_tag_ovl/func_80871ECC_jp.s")

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/submenu/tag_ovl/m_tag_ovl/func_80871F74_jp.s")

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/submenu/tag_ovl/m_tag_ovl/func_8087207C_jp.s")

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/submenu/tag_ovl/m_tag_ovl/func_80872118_jp.s")

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/submenu/tag_ovl/m_tag_ovl/func_80872580_jp.s")

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/submenu/tag_ovl/m_tag_ovl/func_808725C8_jp.s")

void func_80872684_jp(Submenu* s, struct_8085E9B0_unk_10088* m) {
    func_808717BC_jp(s, m, -1, 2, -1);
}

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/submenu/tag_ovl/m_tag_ovl/func_808726B0_jp.s")

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/submenu/tag_ovl/m_tag_ovl/func_80872748_jp.s")

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/submenu/tag_ovl/m_tag_ovl/func_808727E0_jp.s")

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/submenu/tag_ovl/m_tag_ovl/func_8087287C_jp.s")

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/submenu/tag_ovl/m_tag_ovl/func_80872A34_jp.s")

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/submenu/tag_ovl/m_tag_ovl/func_80872B54_jp.s")

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/submenu/tag_ovl/m_tag_ovl/func_80872DEC_jp.s")

void func_80872E60_jp(Submenu* s, struct_8085E9B0_unk_10088* m) {
    func_80871DB4_jp(s, m, 0, 0);
}

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/submenu/tag_ovl/m_tag_ovl/func_80872E84_jp.s")

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/submenu/tag_ovl/m_tag_ovl/func_808731EC_jp.s")

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/submenu/tag_ovl/m_tag_ovl/func_80873278_jp.s")

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/submenu/tag_ovl/m_tag_ovl/func_80873348_jp.s")

void func_80873428_jp(Submenu* s, struct_8085E9B0_unk_10088* m) {
    func_80871DB4_jp(s, m, 1, 0);
}

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/submenu/tag_ovl/m_tag_ovl/func_8087344C_jp.s")

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/submenu/tag_ovl/m_tag_ovl/func_80873498_jp.s")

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

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/submenu/tag_ovl/m_tag_ovl/func_80873724_jp.s")

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/submenu/tag_ovl/m_tag_ovl/func_808737F4_jp.s")

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/submenu/tag_ovl/m_tag_ovl/func_808738C8_jp.s")

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/submenu/tag_ovl/m_tag_ovl/func_80873968_jp.s")

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/submenu/tag_ovl/m_tag_ovl/func_808739B0_jp.s")

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/submenu/tag_ovl/m_tag_ovl/func_80873ADC_jp.s")

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/submenu/tag_ovl/m_tag_ovl/func_80873C88_jp.s")

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/submenu/tag_ovl/m_tag_ovl/func_80873F38_jp.s")

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/submenu/tag_ovl/m_tag_ovl/func_80873FB4_jp.s")

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/submenu/tag_ovl/m_tag_ovl/func_80874184_jp.s")

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/submenu/tag_ovl/m_tag_ovl/D_808742A8_jp.s")

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/submenu/tag_ovl/m_tag_ovl/func_80874328_jp.s")

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/submenu/tag_ovl/m_tag_ovl/func_80874394_jp.s")

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/submenu/tag_ovl/m_tag_ovl/func_80874444_jp.s")

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/submenu/tag_ovl/m_tag_ovl/func_80874680_jp.s")

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/submenu/tag_ovl/m_tag_ovl/func_808746A8_jp.s")

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/submenu/tag_ovl/m_tag_ovl/func_808746F8_jp.s")

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/submenu/tag_ovl/m_tag_ovl/func_80874720_jp.s")

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/submenu/tag_ovl/m_tag_ovl/func_80874770_jp.s")

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/submenu/tag_ovl/m_tag_ovl/func_808747D0_jp.s")

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/submenu/tag_ovl/m_tag_ovl/func_808748B0_jp.s")

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/submenu/tag_ovl/m_tag_ovl/func_80874B1C_jp.s")

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/submenu/tag_ovl/m_tag_ovl/func_80874C8C_jp.s")

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/submenu/tag_ovl/m_tag_ovl/func_80874E08_jp.s")

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/submenu/tag_ovl/m_tag_ovl/func_80874EA4_jp.s")

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/submenu/tag_ovl/m_tag_ovl/func_808750DC_jp.s")

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/submenu/tag_ovl/m_tag_ovl/func_80875180_jp.s")

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/submenu/tag_ovl/m_tag_ovl/func_80875214_jp.s")

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/submenu/tag_ovl/m_tag_ovl/func_8087529C_jp.s")

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/submenu/tag_ovl/m_tag_ovl/func_808753A4_jp.s")

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/submenu/tag_ovl/m_tag_ovl/func_80875434_jp.s")

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/submenu/tag_ovl/m_tag_ovl/func_80875610_jp.s")

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/submenu/tag_ovl/m_tag_ovl/func_808757C4_jp.s")

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/submenu/tag_ovl/m_tag_ovl/func_80875888_jp.s")

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/submenu/tag_ovl/m_tag_ovl/func_808759C8_jp.s")

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/submenu/tag_ovl/m_tag_ovl/func_80875A84_jp.s")

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/submenu/tag_ovl/m_tag_ovl/func_80875AB8_jp.s")

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/submenu/tag_ovl/m_tag_ovl/func_80875AD0_jp.s")

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/submenu/tag_ovl/m_tag_ovl/func_80875B60_jp.s")

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/submenu/tag_ovl/m_tag_ovl/func_80875B88_jp.s")

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/submenu/tag_ovl/m_tag_ovl/func_80875BF4_jp.s")

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/submenu/tag_ovl/m_tag_ovl/func_80875C60_jp.s")

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/submenu/tag_ovl/m_tag_ovl/func_80875CF0_jp.s")

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/submenu/tag_ovl/m_tag_ovl/func_80875D38_jp.s")

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/submenu/tag_ovl/m_tag_ovl/func_80875DB0_jp.s")

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/submenu/tag_ovl/m_tag_ovl/func_80875E20_jp.s")

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/submenu/tag_ovl/m_tag_ovl/func_80875EE4_jp.s")

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/submenu/tag_ovl/m_tag_ovl/func_80876004_jp.s")

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/submenu/tag_ovl/m_tag_ovl/func_80876204_jp.s")

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/submenu/tag_ovl/m_tag_ovl/func_808764BC_jp.s")

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/submenu/tag_ovl/m_tag_ovl/func_80876558_jp.s")

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/submenu/tag_ovl/m_tag_ovl/func_80876A94_jp.s")

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/submenu/tag_ovl/m_tag_ovl/func_80876B18_jp.s")

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/submenu/tag_ovl/m_tag_ovl/func_80876C50_jp.s")

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/submenu/tag_ovl/m_tag_ovl/func_80876D90_jp.s")

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/submenu/tag_ovl/m_tag_ovl/func_80877290_jp.s")

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/submenu/tag_ovl/m_tag_ovl/func_808772C8_jp.s")

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/submenu/tag_ovl/m_tag_ovl/func_8087792C_jp.s")

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/submenu/tag_ovl/m_tag_ovl/func_80877B0C_jp.s")

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/submenu/tag_ovl/m_tag_ovl/func_80877EC4_jp.s")

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/submenu/tag_ovl/m_tag_ovl/func_80877FF4_jp.s")

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/submenu/tag_ovl/m_tag_ovl/func_808782A4_jp.s")

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/submenu/tag_ovl/m_tag_ovl/func_808783F0_jp.s")

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/submenu/tag_ovl/m_tag_ovl/func_80878508_jp.s")

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/submenu/tag_ovl/m_tag_ovl/func_80878648_jp.s")

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/submenu/tag_ovl/m_tag_ovl/mTG_tag_ovl_construct.s")

void mTG_tag_ovl_destruct(Submenu* submenu) {
    submenu->unk_2C->tag = NULL;
}
