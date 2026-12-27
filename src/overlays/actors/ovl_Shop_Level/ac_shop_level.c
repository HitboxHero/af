#include "ac_shop_level.h"
#include "m_actor_dlftbls.h"
#include "m_object.h"
#include "overlays/gamestates/ovl_play/m_play.h"

void Shop_Level_Actor_ct(Actor* thisx, Game_Play* game_play);
void Shop_Level_Actor_dt(Actor* thisx, Game_Play* game_play);
void Shop_Level_Actor_move(Actor* thisx, Game_Play* game_play);
void Shop_Level_Actor_draw(Actor* thisx, Game_Play* game_play);

#include "m_common_data.h"
#include "m_player_lib.h"

extern s32 func_800C2578_jp(void);
extern void func_8007D25C_jp(u32);
extern void func_8007D2B8_jp(u32);
extern void func_80958B38_jp(Actor*, Game_Play*);
extern void func_80958EA4_jp(Actor*, Game_Play*, u8);
void func_80958F70_jp(void);

#if 0
ActorProfile Shop_Level_Profile = {
    /* */ ACTOR_SHOP_LEVEL,
    /* */ ACTOR_PART_7,
    /* */ ACTOR_FLAG_10 | ACTOR_FLAG_20 | ACTOR_FLAG_20000000,
    /* */ 0x0000,
    /* */ GAMEPLAY_KEEP,
    /* */ sizeof(Shop_Level),
    /* */ Shop_Level_Actor_ct,
    /* */ Shop_Level_Actor_dt,
    /* */ Shop_Level_Actor_move,
    /* */ Shop_Level_Actor_draw,
    /* */ NULL,
};
#endif

#include "m_shop_native.h"
#include "m_event.h"
#include "m_field_info.h"
#include "lb_rtc.h"

extern s32 func_800C165C_jp(void);
extern s32 func_800C1674_jp(void);
extern s32 func_800C16F0_jp(void);
extern s32 func_800C0CF0_jp(void);
extern s32 func_800C0D48_jp(void);
extern void func_800C0DA0_jp(void);
extern void func_800C1CB8_jp(void);
extern void func_800C1CE8_jp(void);
extern void func_800C1070_jp(u16*, s32, Game*);
void func_809585F4_jp(void);
void func_809586FC_jp(s16, s16, u16*, s32, s32, s32, s32);

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/actors/ovl_Shop_Level/ac_shop_level/func_809583B0_jp.s")

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/actors/ovl_Shop_Level/ac_shop_level/func_809585F4_jp.s")

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/actors/ovl_Shop_Level/ac_shop_level/func_809586FC_jp.s")

/* GameCube counterpart: aSL_RewriteShopFg */
s32 func_80958824_jp(Actor* thisx, Game_Play* play,
                     s16 level, s16 nextLevel) {
    Shop_Level* shop = (Shop_Level*)thisx;
    s32 i;
    s32 ux;
    s32 uz;
    u16* cursor;
    u16* fg;

    cursor = mFI_BkNumtoUtFGTop(shop->bx, shop->bz);
    fg = cursor;

    if (cursor != NULL) {
        for (i = 0; i < 256; i++) {
            if (*cursor >= 0x5804 && *cursor <= 0x5808) {
                ux = i & 0xF;
                uz = (i >> 4) & 0xF;
                *cursor = 0x5804 + nextLevel;

                func_809586FC_jp(level, nextLevel, fg,
                                 shop->bx, shop->bz, ux, uz);
                return TRUE;
            }

            cursor++;
        }
    }

    return FALSE;
}

/* GameCube counterpart: aSL_RenewShop (native notice order) */
void func_809588D4_jp(Actor* thisx, Game_Play* play) {
    s32 lastScene = common_data.unk_10004;

    if (lastScene == 9 ||
        lastScene == 0x17 ||
        lastScene == 0x18 ||
        lastScene == 0x19 ||
        lastScene == 0x1D) {
        return;
    }

    if ((mFI_GetFieldId() & 0xF000) == 0 &&
        common_data.save.sceneNo == 7 &&
        func_8007D318_jp(0x20000000) == TRUE) {
        lbRTC_time_c renewTime = SHOP_NATIVE.shopRenewalTime;
        lbRTC_time_c nowTime = common_data.time.rtcTime;

        if (lbRTC_IsOverTime(&renewTime, &nowTime) == 1 ||
            lbRTC_IsEqualTime(&nowTime, &renewTime, 0x70)) {
            if (func_80958824_jp(thisx, play,
                                  func_800C165C_jp(),
                                  func_800C16F0_jp())) {
                func_809585F4_jp();

                if (func_800C1674_jp()) {
                    func_8007D2B8_jp(0x20000000);
                    func_800C0DA0_jp();
                    func_800C1CB8_jp();
                }
            }
        }
    }
}

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/actors/ovl_Shop_Level/ac_shop_level/Shop_Level_Actor_ct.s")

void Shop_Level_Actor_dt(Actor* thisx UNUSED, Game_Play* game_play UNUSED) {
}

void Shop_Level_Actor_draw(Actor* thisx UNUSED, Game_Play* game_play UNUSED) {
}

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/actors/ovl_Shop_Level/ac_shop_level/func_80958B38_jp.s")

/* GameCube counterpart: aSL_ExchangeShopGoodsInGame (native four-home dispatch) */
void func_80958EA4_jp(Actor* thisx, Game_Play* play,
                      u8 hour) {
    lbRTC_time_c now = common_data.time.rtcTime;
    lbRTC_hour_t nowHour = now.hour;

    if (func_8007D318_jp(0x20000000) == FALSE &&
        common_data.save.sceneNo == 7 &&
        nowHour >= hour &&
        func_800C0CF0_jp()) {
        if (func_800C0D48_jp()) {
            func_800C1CE8_jp();
        }

        func_800C0DA0_jp();
        func_800C1CB8_jp();
        func_800C1070_jp(SHOP_NATIVE.shopItems, 31, NULL);
    }
}

/* Report the native shop-open state to the event system. */
void func_80958F70_jp(void) {
    if (func_800C2578_jp() == 2) {
        func_8007D25C_jp(0xA0000003);
    } else {
        func_8007D2B8_jp(0xA0000003);
    }
}

void Shop_Level_Actor_move(Actor* thisx, Game_Play* play) {
    Actor* player = (Actor*)get_player_actor_withoutCheck(play);
    xyz_t* pos;
    if (player != NULL) {
        pos = &player->world.pos;
    } else {
        pos = &thisx->world.pos;
    }
    thisx->world.pos = *pos;
    func_80958B38_jp(thisx, play);
    func_80958EA4_jp(thisx, play, 6);
    func_80958F70_jp();
}
