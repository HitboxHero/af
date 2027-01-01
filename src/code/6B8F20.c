#include "global.h"
#include "m_common_data.h"
#include "m_private.h"
#include "m_cpak.h"
#include "m_flashrom.h"
#include "m_nmi_buf.h"
#include "m_lib.h"
#include "game.h"
#include "m_start_data_init.h"
#include "m_cockroach.h"
#include "6FD410.h"
#include "6B8F20.h"
#include "m_npc.h"
#include "m_land.h"

#define TRAVEL_SAVE_PAYLOAD_SIZE 0xF980

/* Equivalent GameCube source names, preserving N64 linker symbols. */
#define mCD_ClearResetCode func_800952A4_jp
#define mCD_SetResetCode func_800952D0_jp
#define mCD_CheckResetCode func_80095390_jp
#define mCD_SetResetInfo func_800953B0_jp
#define mCD_CopyKeep func_80095C98_jp
#define mCD_ClearPrivateItem func_80095E08_jp
#define mCD_ReplaceKeep func_80095F30_jp

extern s32 D_80107630_jp;
extern s32 D_80107634_jp;
extern s32 D_8010763C_jp;
extern s32 D_80107640_jp;
extern char D_80107644_jp[PLAYER_NAME_LEN];

typedef char TravelResetCodeOffsetCheck[(offsetof(PrivateInfo, resetCode) == 0xAE0) ? 1 : -1];
typedef char TravelPrivateSizeCheck[(sizeof(PrivateInfo) == 0xBD0) ? 1 : -1];

s32 func_8008F23C_jp(void);
s32 func_8008F8A0_jp(Save*, s32);
s32 func_8008EEE8_jp(Save*);
s32 mCD_CheckResetCode(PrivateInfo*);
void func_8009542C_jp(Save**);
void func_800BA8A0_jp(mQst_delivery_c*, mQst_delivery_c*);
void func_800BA8F4_jp(QuestErrand*, QuestErrand*);

typedef struct TravelCatalogOrder {
    u16 item;
    u8 shopLevel;
    u8 unk_03;
} TravelCatalogOrder;

typedef struct TravelInventoryBackup {
    u16 pockets[mPr_POCKETS_SLOT_COUNT];
    u8 lottoMonth;
    u8 lottoCount;
    u32 itemConditions;
    u32 wallet;
    mQst_delivery_c deliveries[mPr_DELIVERY_QUEST_NUM];
    QuestErrand errands[mPr_ERRAND_QUEST_NUM];
    Mail_c mail[mPr_INVENTORY_MAIL_COUNT];
    TravelCatalogOrder catalogOrders[5];
} TravelInventoryBackup;

typedef char TravelBackupSizeCheck[(sizeof(TravelInventoryBackup) == 0xA50) ? 1 : -1];
typedef char TravelBackupDeliveryCheck[(offsetof(TravelInventoryBackup, deliveries) == 0x28) ? 1 : -1];
typedef char TravelBackupErrandCheck[(offsetof(TravelInventoryBackup, errands) == 0x244) ? 1 : -1];
typedef char TravelBackupMailCheck[(offsetof(TravelInventoryBackup, mail) == 0x3D4) ? 1 : -1];
typedef char TravelBackupCatalogCheck[(offsetof(TravelInventoryBackup, catalogOrders) == 0xA3C) ? 1 : -1];

void mCD_CopyKeep(u16*, u8*, u8*, u32*, u32*, mQst_delivery_c*, QuestErrand*, Mail_c*, TravelCatalogOrder*, u16*, u8, u8, u32, u32, mQst_delivery_c*, QuestErrand*, Mail_c*, TravelCatalogOrder*);
void mCD_ReplaceKeep(PrivateInfo*, TravelInventoryBackup*);
void mCD_ClearPrivateItem(PrivateInfo*, TravelInventoryBackup*);
typedef s32 (*TravelArrivalProc)(s32, s32, s32, Save**, s32*);
extern TravelArrivalProc D_8010764C_jp[10];
extern Save* D_80107674_jp;
extern s32 D_80107678_jp;


void func_80095280_jp(char* dest) {
    mPr_CopyPlayerName(dest, D_80107644_jp);
}

void mCD_ClearResetCode(void) {
    PrivateInfo* priv = common_data.privateInfo;
    bzero(&priv->resetCode, sizeof(u32));
}

/* Original random nonzero reset code. */
void mCD_SetResetCode(PrivateInfo* priv) {
    priv->resetCode = (u32)(fqrand() * 65535.0f) + 1;
}

s32 mCD_CheckResetCode(PrivateInfo* priv) {
    s32 result = TRUE;
    if (priv->resetCode != 0) {
        result = FALSE;
    }
    return result;
}

void mCD_SetResetInfo(PrivateInfo* priv) {
    if (mCD_CheckResetCode(priv) == FALSE && func_8008F23C_jp() == FALSE) {
        if (APPNMI_RESETEXEMPT_GET() == 0) {
            common_data.unk_10A68 = TRUE;
            priv->resetCount++;
        }
    }
}

void func_80095414_jp(void) {
    D_80107630_jp = 0;
    D_80107640_jp = 0;
}

void func_8009542C_jp(Save** save) {
    func_8008F210_jp();
    func_80095414_jp();
    if (*save != NULL) {
        func_800D986C_jp(*save);
    }
}

extern s32 D_80107638_jp;

/* Native travel startup: allocate the exact save payload before initializing game data. */
s32 func_80095470_jp(s32 mode, s32 travel_arg, s32 player, Save** save, s32* flag UNUSED) {
    Game* game = gamePT;
    Save* allocated;
    s32 result;
    s32 forced;
    s32 init_mode = 0;

    *save = NULL;
    if (D_80107640_jp < 150) {
        result = 0;
        forced = FALSE;
        allocated = func_800D97A0_jp(TRAVEL_SAVE_PAYLOAD_SIZE);
        *save = allocated;
        if (allocated != NULL) {
            switch (mode) {
                case 0:
                    D_80107630_jp = 10;
                    forced = TRUE;
                    break;
                case 1:
                    if (mPr_NullCheckPersonalID(&common_data.save.saveFilePrivateInfo[player].playerId) == TRUE) {
                        forced = TRUE;
                        init_mode = 1;
                        D_80107630_jp = 10;
                    } else {
                        init_mode = 2;
                    }
                    break;
                case 2:
                    D_80107630_jp = 10;
                    forced = TRUE;
                    break;
                case 3:
                    init_mode = 3;
                    break;
            }
            result = mSDI_StartDataInit(game, player, init_mode);
            if (!forced && result == TRUE) {
                result = FALSE;
            }
            D_80107640_jp = 0;
            D_80107630_jp = 1;
        } else {
            D_80107640_jp++;
        }
    } else {
        result = TRUE;
        D_80107640_jp = 0;
    }
    D_80107638_jp = travel_arg;
    D_8010763C_jp = mode;
    return result;
}

#pragma GLOBAL_ASM("asm/jp/nonmatchings/code/6B8F20/func_80095628_jp.s")

/* Copy to the pending flash payload before the next native transfer state. */
s32 func_800957E4_jp(s32 arg0, s32 arg1, s32 arg2, Save** save) {
    func_8008F210_jp();
    if (*save != NULL) {
        bcopy(&common_data.save, *save, TRAVEL_SAVE_PAYLOAD_SIZE);
    }
    D_80107630_jp = 3;
    return 0;
}

#pragma GLOBAL_ASM("asm/jp/nonmatchings/code/6B8F20/func_80095844_jp.s")

#pragma GLOBAL_ASM("asm/jp/nonmatchings/code/6B8F20/func_800958BC_jp.s")

s32 func_8009593C_jp(s32 arg0, s32 arg1, s32 arg2, Save** ptr, s32* flag) {
    s32 result = 1;
    if (*flag == 0) {
        result = func_80079EDC_jp();
    }
    if (result != 1) {
        D_80107630_jp = 7;
    } else {
        D_80107630_jp = 6;
    }
    return 0;
}

#pragma GLOBAL_ASM("asm/jp/nonmatchings/code/6B8F20/func_800959AC_jp.s")

s32 func_80095A2C_jp(s32 arg0, s32 arg1, s32 arg2, Save** ptr) {
    s32 result = 0;
    if (func_8008F8A0_jp(*ptr, 0x200) == 1) {
        if (func_8008EE7C_jp(*ptr, TRAVEL_SAVE_PAYLOAD_SIZE) == 0) {
            if (func_8008EEE8_jp(*ptr) == 1) {
                func_8008F210_jp();
                D_80107630_jp = 8;
            } else {
                result = 1;
            }
        } else {
            result = 1;
        }
    } else {
        result = 1;
    }
    return result;
}

#pragma GLOBAL_ASM("asm/jp/nonmatchings/code/6B8F20/func_80095AD4_jp.s")

s32 func_80095B50_jp(s32 arg0, s32 arg1, s32 arg2, Save** ptr) {
    PrivateInfo* priv = common_data.privateInfo;
    if (common_data.playerDecoyFlag == 1 && priv != NULL && !mPr_NullCheckPersonalID(&priv->playerId)) {
        priv->exists = TRUE;
        priv->equipment = 0;
    }
    D_80107630_jp = 0;
    return 1;
}

s32 func_80095BC4_jp(s32 mode, s32 unused, s32 arg2, s32 arg3) {
    s32 result;
    if (D_80107630_jp < 0 || D_80107630_jp >= 10) {
        return 1;
    }
    result = D_8010764C_jp[D_80107630_jp](mode, arg2, arg3, &D_80107674_jp, &D_80107678_jp);
    if (D_80107630_jp >= 10) {
        D_80107630_jp = 0;
        result = 1;
    }
    if (result != 0) {
        func_8009542C_jp(&D_80107674_jp);
        D_80107674_jp = NULL;
        D_80107678_jp = 1;
    }
    return result;
}

void func_80095C88_jp(void) {
    D_80107634_jp = 0;
}

/* Copy the inventory and quest subset transferred by the native travel state. */
void mCD_CopyKeep(u16* pockets, u8* month, u8* count, u32* conditions, u32* wallet,
                     mQst_delivery_c* deliveries, QuestErrand* errands, Mail_c* mail, TravelCatalogOrder* orders,
                     u16* srcPockets, u8 srcMonth, u8 srcCount, u32 srcConditions, u32 srcWallet,
                     mQst_delivery_c* srcDeliveries, QuestErrand* srcErrand, Mail_c* srcMail, TravelCatalogOrder* srcOrders) {
    s32 i;
    bcopy(srcPockets, pockets, sizeof(u16) * mPr_POCKETS_SLOT_COUNT);
    *conditions = srcConditions;
    *month = srcMonth;
    *count = srcCount;
    *wallet = srcWallet;
    for (i = 0; i < mPr_DELIVERY_QUEST_NUM; i++, deliveries++, srcDeliveries++) {
        func_800BA8A0_jp(deliveries, srcDeliveries);
    }
    for (i = 0; i < mPr_ERRAND_QUEST_NUM; i++, errands++, srcErrand++) {
        func_800BA8F4_jp(errands, srcErrand);
    }
    for (i = 0; i < mPr_INVENTORY_MAIL_COUNT; i++, mail++, srcMail++) {
        mMl_copy_mail(mail, srcMail);
    }
    for (i = 0; i < 5; i++, orders++, srcOrders++) {
        orders->item = srcOrders->item;
        orders->shopLevel = srcOrders->shopLevel;
    }
}

void mCD_ClearPrivateItem(PrivateInfo* priv, TravelInventoryBackup* backup) {
    if (backup != NULL) {
        bzero(backup, sizeof(TravelInventoryBackup));
        mCD_CopyKeep(backup->pockets, &backup->lottoMonth, &backup->lottoCount,
            &backup->itemConditions, &backup->wallet, backup->deliveries, backup->errands, backup->mail, backup->catalogOrders,
            priv->inventory.pockets, priv->inventory.lotto_ticket_expiry_month, priv->inventory.lotto_ticket_mail_storage,
            priv->inventory.item_conditions, priv->inventory.wallet, priv->deliveries, priv->errands, priv->mail,
            (TravelCatalogOrder*)priv->unk_A94);
    }
    bzero(priv->inventory.pockets, sizeof(priv->inventory.pockets));
    priv->inventory.item_conditions = 0;
    priv->inventory.lotto_ticket_expiry_month = 0;
    priv->inventory.lotto_ticket_mail_storage = 0;
    priv->inventory.wallet = 0;
    mQst_ClearDelivery(priv->deliveries, mPr_DELIVERY_QUEST_NUM);
    mQst_ClearErrand(priv->errands, mPr_ERRAND_QUEST_NUM);
    mMl_clear_mail_box(priv->mail, mPr_INVENTORY_MAIL_COUNT);
    bzero(priv->unk_A94, sizeof(TravelCatalogOrder) * 5);
}

void mCD_ReplaceKeep(PrivateInfo* priv, TravelInventoryBackup* backup) {
    if (backup != NULL) {
        mCD_CopyKeep(priv->inventory.pockets, &priv->inventory.lotto_ticket_expiry_month,
            &priv->inventory.lotto_ticket_mail_storage, &priv->inventory.item_conditions, &priv->inventory.wallet,
            priv->deliveries, priv->errands, priv->mail, (TravelCatalogOrder*)priv->unk_A94,
            backup->pockets, backup->lottoMonth, backup->lottoCount, backup->itemConditions, backup->wallet,
            backup->deliveries, backup->errands, backup->mail, backup->catalogOrders);
    }
}

#pragma GLOBAL_ASM("asm/jp/nonmatchings/code/6B8F20/func_80095FE0_jp.s")

s32 func_800961B8_jp(s32 arg0, s32 arg1, PrivateInfo* arg2, void* arg3, s32* arg4, Save** ptr) {
    s32 result = 0;
    func_8008F210_jp();
    if (*ptr != NULL) {
        bcopy(&common_data.save, *ptr, TRAVEL_SAVE_PAYLOAD_SIZE);
    } else {
        result = 1;
    }
    D_80107634_jp = 2;
    return result;
}

#pragma GLOBAL_ASM("asm/jp/nonmatchings/code/6B8F20/func_80096228_jp.s")

#pragma GLOBAL_ASM("asm/jp/nonmatchings/code/6B8F20/func_800962A8_jp.s")

#pragma GLOBAL_ASM("asm/jp/nonmatchings/code/6B8F20/func_80096330_jp.s")

#pragma GLOBAL_ASM("asm/jp/nonmatchings/code/6B8F20/func_800963B8_jp.s")

s32 func_80096440_jp(s32 arg0, s32 arg1, PrivateInfo* arg2,
                     TravelInventoryBackup* backup,
                     s32* flag, Save** ptr) {
    PrivateInfo* priv;
    s32 result = 0;

    if (func_8008F8A0_jp(*ptr, 0x200) == 1) {
        if (func_8008EE7C_jp(*ptr, TRAVEL_SAVE_PAYLOAD_SIZE) == 0) {
            if (func_8008EEE8_jp(*ptr) == 1) {
                func_8008F210_jp();
                D_80107634_jp = 7;
            } else {
                result = 1;
            }
        } else {
            result = 1;
        }
    } else {
        result = 1;
    }

    priv = common_data.privateInfo;
    if (priv != NULL && !mLd_PlayerManKindCheckNo(common_data.playerNumber)) {
        priv->exists = 1;
        mCD_ReplaceKeep(priv, backup);
    }
    return result;
}

#pragma GLOBAL_ASM("asm/jp/nonmatchings/code/6B8F20/func_80096524_jp.s")

s32 func_800965A8_jp(s32 arg0, s32 mode, PrivateInfo* arg2, void* arg3) {
    PrivateInfo* priv = common_data.privateInfo;
    if (mode == 1) {
        if (common_data.playerDecoyFlag == 1 && priv != NULL) {
            priv->exists = TRUE;
        }
    } else {
        common_data.playerDecoyFlag = 0;
    }
    return 1;
}

#pragma GLOBAL_ASM("asm/jp/nonmatchings/code/6B8F20/func_800965F4_jp.s")

/* Original no-op hook. */
void func_800966D8_jp(void) {
}

s32 func_800966E0_jp(void) {
    s32 result = FALSE;
    if (D_8010763C_jp == 3) {
        result = TRUE;
    }
    return result;
}
