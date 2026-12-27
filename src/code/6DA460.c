#include "global.h"
#include "m_common_data.h"
#include "m_house.h"
#include "m_handbill.h"
#include "m_item_name.h"
#include "6B3DC0.h"
#include "6DA460.h"
#include "m_time.h"

#define POST_MAIL_COUNT 5

typedef char PostMailSizeCheck[(sizeof(Mail_c) == 0xA4) ? 1 : -1];
/* Host syntax checker uses different Save alignment. */
#ifndef CC_CHECK
typedef char PostMailOffsetCheck[(offsetof(Save, postOfficeMail) == 0xEF6C) ? 1 : -1];
typedef char PostLeafletOffsetCheck[(offsetof(Save, leaflet) == 0xF2A0) ? 1 : -1];
typedef char PostEventOffsetCheck[(offsetof(Save, eventLeaflet) == 0xF344) ? 1 : -1];
typedef char PostDeliveryTimeOffsetCheck[(offsetof(Save, mailDeliveryTime) == 0xF3EC) ? 1 : -1];
#endif

s32 func_800B67C0_jp(Mail_c*);
s32 func_800B6838_jp(s32);
s32 func_800B690C_jp(Mail_c*);
s32 func_800B6AC8_jp(s32, Mail_c*);
void func_800B6B94_jp(Mail_c*, s32, u16, PersonalID_c*);
void func_800B6DCC_jp(s32, s32);
void func_800B6C88_jp(s32, s32);
s32 func_800B6EBC_jp(s32);
void func_800B6FD4_jp(s32);
void func_800B706C_jp(s16*, Mail_c*, s32);
void func_800B7164_jp(s32);
void func_800B7218_jp(void);
void func_800B72B8_jp(void);
s32 func_800B7350_jp(struct Game_Play*);
void func_800B7468_jp(lbRTC_time_c*);
void func_800B7560_jp(void);
/* Five four-byte entries at PrivateInfo+0xA94. */
typedef struct PostCatalogOrder {
    u16 item;
    u8 shopLevel;
    u8 unk_03;
} PostCatalogOrder;
typedef char PostCatalogStrideCheck[(sizeof(PostCatalogOrder) == 4) ? 1 : -1];
s32 func_800B6C14_jp(s32, PersonalID_c*, PostCatalogOrder*);
void func_800B6D40_jp(s32, u32);
s32 func_800B6D80_jp(s32, PersonalID_c*, u16);
void func_800B74E8_jp(struct Game_Play*);
s32 func_80094C10_jp(s32);
s32 func_8007ECD4_jp(void);


/* GameCube mPO_keep_contents. */
s32 func_800B67C0_jp(Mail_c* mail) {
    s32 freeIndex;
    s32 result = FALSE;
    freeIndex = mMl_chk_mail_free_space(SAVE_GET(postOfficeMail), POST_MAIL_COUNT);
    if (freeIndex >= 0) {
        mMl_copy_mail(&SAVE_GET(postOfficeMail[freeIndex]), mail);
        mMl_clear_mail(mail);
        result = TRUE;
    }
    return result;
}

/* mPO_count_mail */
s32 func_800B6838_jp(s32 houseNo) {
    s32 used = mMl_count_use_mail_space(SAVE_GET(homes[houseNo].mailbox), HOME_MAILBOX_SIZE);
    Mail_c* mail = SAVE_GET(postOfficeMail);
    s32 i;
    for (i = 0; i < POST_MAIL_COUNT; i++, mail++) {
        if (houseNo == mMl_hunt_for_send_address(mail)) {
            used++;
        }
    }
    return used;
}

s32 mPO_get_keep_mail_sum(void) {
    return SAVE_GET(keepMailSumPlayers) + SAVE_GET(keepMailSumNpcs);
}

#pragma GLOBAL_ASM("asm/jp/nonmatchings/code/6DA460/func_800B690C_jp.s")

s32 mPO_receipt_proc(Mail_c* mail, s32 sendType) {
    s32 result = FALSE;
    switch (sendType) {
        case 0:
            result = func_800B690C_jp(mail);
            break;
        case 1:
            mMl_copy_mail(&SAVE_GET(leaflet), mail);
            SAVE_GET(leafletRecipientFlags) = 0;
            result = TRUE;
            break;
        case 2:
            mMl_copy_mail(&SAVE_GET(eventLeaflet), mail);
            SAVE_GET(eventMailFlags) = 0;
            result = TRUE;
            break;
    }
    return result;
}

/* Native delivery into a resident's mailbox free slot. */
s32 func_800B6AC8_jp(s32 houseNo, Mail_c* mail) {
    s32 index;
    s32 result = FALSE;
    index = mMl_chk_mail_free_space(SAVE_GET(homes[houseNo].mailbox), HOME_MAILBOX_SIZE);
    if (index >= 0) {
        mMl_copy_mail(&SAVE_GET(homes[houseNo].mailbox[index]), mail);
        result = TRUE;
    }
    return result;
}

/* mPO_delivery_mail_with_item */
void func_800B6B94_jp(Mail_c* mail, s32 mailNo, u16 present, PersonalID_c* pid) {
    s32 headerBackStart;
    MailContent* content = &mail->content;
    mHandbill_Load_HandbillFromRom(content->header, &headerBackStart, content->footer, content->body, mailNo);
    content->font = 0;
    content->headerBackStart = headerBackStart;
    content->mailType = 7;
    content->paperType = 55;
    mail->present = present;
    mMl_set_to_plname(mail, pid);
}

#pragma GLOBAL_ASM("asm/jp/nonmatchings/code/6DA460/func_800B6C14_jp.s")

/* mPO_delivery_mail_with_order_ftr */
void func_800B6C88_jp(s32 houseNo, s32 playerNo) {
    PrivateInfo* priv = &SAVE_GET(saveFilePrivateInfo[playerNo]);
    if (priv->exists == TRUE) {
        PostCatalogOrder* order = (PostCatalogOrder*)priv->unk_A94;
        s32 i;
        for (i = 0; i < 5; i++, order++) {
            if (order->item != 0) {
                if (func_800B6C14_jp(houseNo, &priv->playerId, order) == FALSE) {
                    return;
                }
                order->item = 0;
            }
        }
    }
}

void func_800B6D40_jp(s32 index, u32 value) {
    char buf[2];
    mFont_UnintToString(buf, value, 2, 1, 0);
    mHandbill_Set_free_str(index, buf, 2);
}

/* mPO_delivery_mail_with_ticket_sub */
s32 func_800B6D80_jp(s32 houseNo, PersonalID_c* pid, u16 present) {
    Mail_c mail;
    mMl_clear_mail(&mail);
    func_800B6B94_jp(&mail, 0x57, present, pid);
    return func_800B6AC8_jp(houseNo, &mail);
}

#pragma GLOBAL_ASM("asm/jp/nonmatchings/code/6DA460/func_800B6DCC_jp.s")

#pragma GLOBAL_ASM("asm/jp/nonmatchings/code/6DA460/func_800B6EBC_jp.s")

/* mPO_delivery_one_address_mail */
void func_800B6FD4_jp(s32 houseNo) {
    if (func_800B6EBC_jp(houseNo) == TRUE) {
        s16 mask = (1 << houseNo) ^ 0xF;
        SAVE_GET(mailRecipientFlags) &= mask;
    }
}

/* mPO_delivery_one_address_special_mail */
void func_800B702C_jp(s32 houseNo) {
    s32 playerNo = func_80094C10_jp(houseNo);
    func_800B6DCC_jp(houseNo, playerNo);
    func_800B6C88_jp(houseNo, playerNo);
}

/* mPO_delivery_one_address_leaflet */
void func_800B706C_jp(s16* flags, Mail_c* leaflet, s32 houseNo) {
    if (((*flags >> houseNo) & 1) == 0) {
        mHm_hs_c* house = &SAVE_GET(homes[houseNo]);
        if (house->ownerID.landId == 0xFFFF) {
            *flags |= 1 << houseNo;
        } else {
            s32 playerNo = func_80094C10_jp(houseNo);
            if (playerNo < PLAYER_NUM && mEv_ArbeitPlayer(playerNo) == FALSE) {
                mMl_set_to_plname(leaflet, &house->ownerID);
                if (func_800B6AC8_jp(houseNo, leaflet) == TRUE) {
                    *flags |= 1 << houseNo;
                }
            }
        }
    }
}

/* mPO_delivery_one_address_event_leaflet */
void func_800B7164_jp(s32 houseNo) {
    s32 event = func_8007ECD4_jp();
    s32 leafletEvent;
    switch (SAVE_GET(eventLeaflet.content.mailType)) {
        case 2: leafletEvent = 0x41; break;
        case 3: leafletEvent = 0x3E; break;
        default: leafletEvent = -1; break;
    }
    if (leafletEvent == event) {
        func_800B706C_jp(&SAVE_GET(eventMailFlags), &SAVE_GET(eventLeaflet), houseNo);
    }
}

/* mPO_delivery_one_address */
void func_800B71D4_jp(s32 houseNo) {
    func_800B6FD4_jp(houseNo);
    func_800B706C_jp(&SAVE_GET(leafletRecipientFlags), &SAVE_GET(leaflet), houseNo);
    func_800B7164_jp(houseNo);
}

#pragma GLOBAL_ASM("asm/jp/nonmatchings/code/6DA460/func_800B7218_jp.s")

/* mPO_delivery_leaflet */
void func_800B72B8_jp(void) {
    s32 houseNo;
    for (houseNo = 0; houseNo < PLAYER_NUM; houseNo++) {
        func_800B706C_jp(&SAVE_GET(leafletRecipientFlags), &SAVE_GET(leaflet), houseNo);
        func_800B7164_jp(houseNo);
    }
}

/* mPO_delivery_all_address_proc */
void func_800B7328_jp(void) {
    func_800B7218_jp();
    func_800B72B8_jp();
}

#pragma GLOBAL_ASM("asm/jp/nonmatchings/code/6DA460/func_800B7350_jp.s")

/* mPO_set_next_delivery_time */
void func_800B7468_jp(lbRTC_time_c* time) {
    if (time->hour < 9) {
        time->hour = 9;
    } else if (time->hour < 17) {
        time->hour = 17;
    } else {
        lbRTC_Add_DD(time, 1);
        time->hour = 9;
    }
    time->min = 0;
    time->sec = 0;
    lbRTC_TimeCopy(&SAVE_GET(mailDeliveryTime), time);
}

void func_800B74E8_jp(struct Game_Play* play) {
    lbRTC_time_c now;
    lbRTC_TimeCopy(&now, &common_data.time.rtcTime);
    if (lbRTC_IsOverTime(&SAVE_GET(mailDeliveryTime), &now) == TRUE || (u8)common_data.unk_10A69[1] == TRUE) {
        if (func_800B7350_jp(play) == TRUE) {
            func_800B7468_jp(&now);
            common_data.unk_10A69[1] = FALSE;
        }
    }
}

#pragma GLOBAL_ASM("asm/jp/nonmatchings/code/6DA460/func_800B7560_jp.s")

#pragma GLOBAL_ASM("asm/jp/nonmatchings/code/6DA460/mPO_business_proc.s")

/* mPO_first_work */
void func_800B7680_jp(struct Game_Play* play) {
    if (mTM_AreTimesEqual(&SAVE_GET(saveTime), &mTM_rtcTime_clear_code) == FALSE &&
        lbRTC_IsOverRTC(&SAVE_GET(saveTime)) == FALSE) {
        common_data.unk_10A69[1] = TRUE;
    }
    func_800B7560_jp();
    SAVE_GET(keepMailSumPlayers) = mMl_count_use_mail_space(SAVE_GET(postOfficeMail), POST_MAIL_COUNT);
    SAVE_GET(keepMailSumNpcs) = 0;
}

/* mPO_post_office_init */
void func_800B7700_jp(void) {
    bzero(&SAVE_GET(keepMailSumPlayers), 0x490);
    mMl_clear_mail_box(SAVE_GET(postOfficeMail), POST_MAIL_COUNT);
    mMl_clear_mail(&SAVE_GET(leaflet));
    mMl_clear_mail(&SAVE_GET(eventLeaflet));
    /* The two adjacent 16-bit recipient masks are initialized with one word store. */
    *(u32*)&SAVE_GET(leafletRecipientFlags) = 0x000F000F;
    lbRTC_TimeCopy(&SAVE_GET(mailDeliveryTime), &common_data.time.rtcTime);
}
