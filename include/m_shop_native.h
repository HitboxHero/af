#ifndef M_SHOP_NATIVE_H
#define M_SHOP_NATIVE_H

#include "m_common_data.h"

/* Native save fields verified against the original absolute accesses.
 * This partial view avoids asserting unverified surrounding Save layout.
 */
/* PrivateInfo +0xA94: five native catalog order records. */
typedef struct ShopCatalogOrder {
    u16 item;
    u8 shopLevel;
    u8 unk_03;
} ShopCatalogOrder;
typedef char ShopCatalogOrderSizeCheck[(sizeof(ShopCatalogOrder) == 4) ? 1 : -1];

typedef struct ShopPriority {
    u8 a : 2;
    u8 b : 2;
    u8 c : 2;
    u8 unk : 2;
} ShopPriority;

typedef struct ShopInfo {
    u16 level : 2;
    u16 upgradingToday : 1;
    u16 unk : 13;
} ShopInfo;

typedef struct ShopNativeData {
    /* 0x0000 */ u8 unk_0000[0xEC7C];
    /* 0xEC7C */ ShopPriority shopPriority[5];
    /* 0xEC81 */ u8 unk_EC81;
    /* 0xEC82 */ PersonalID_c visitorIds[10];
    /* 0xED22 */ u16 shopItems[31];
    /* 0xED60 */ u16 rareItem;
    /* 0xED62 */ u16 lotteryItems[3];
    /* 0xED68 */ u8 unk_ED68[0xA];
    /* 0xED72 */ ShopInfo shopInfo;
    /* 0xED74 */ u32 shopSales;
    /* 0xED78 */ lbRTC_time_c shopExchangeTime;
    /* 0xED80 */ lbRTC_time_c shopRenewalTime;
    /* 0xED88 */ s32 shopVisitorFlag;
    /* 0xED8C */ u8 unk_ED8C[0x24];
    /* 0xEDB0 */ lbRTC_time_c shopEventStartTime;
    /* 0xEDB8 */ lbRTC_time_c shopEventEndTime;
    /* 0xEDC0 */ u16 shopEventItems[5];
} ShopNativeData;

typedef union ShopCommonView {
    CommonData common;
    ShopNativeData shop;
} ShopCommonView;

#define SHOP_NATIVE (((ShopCommonView*)&common_data)->shop)

#endif
