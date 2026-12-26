#include "ac_shop_design.h"
#include "m_actor_dlftbls.h"
#include "m_object.h"
#include "overlays/gamestates/ovl_play/m_play.h"

#include "m_common_data.h"
#define aSD_ItemName2ReservePointName func_80953E20_jp
#define aSD_MakePlantFg_normal func_809540C8_jp
#define aSD_MakePlantFg_hal func_809541CC_jp
#define mSP_SetGoods2ReservedPoint func_800C2DF0_jp
extern u16 aSD_ItemName2ReservePointName(u16 item);
extern void aSD_MakePlantFg_normal(void);
extern void aSD_MakePlantFg_hal(void);
extern s32 mSP_SetGoods2ReservedPoint(u16 item, u16 reserve);

#define aSD_MakePlantFg func_809542D0_jp
#define aSD_MakeGoodsFg func_80954314_jp
#define aSD_MakeReaGoodsFg func_80954384_jp
#define aSD_MakeLotteryGoodsFg func_809543B4_jp
#define aSD_SetClipProc func_80954400_jp
void Shop_Design_Actor_ct(Actor* thisx, Game_Play* game_play);
void Shop_Design_Actor_dt(Actor* thisx, Game_Play* game_play);
void Shop_Design_Actor_move(Actor* thisx, Game_Play* game_play);
void Shop_Design_Actor_draw(Actor* thisx, Game_Play* game_play);

#if 0
ActorProfile Shop_Design_Profile = {
    /* */ ACTOR_SHOP_DESIGN,
    /* */ ACTOR_PART_7,
    /* */ ACTOR_FLAG_10 | ACTOR_FLAG_20,
    /* */ 0x0000,
    /* */ GAMEPLAY_KEEP,
    /* */ sizeof(Shop_Design),
    /* */ Shop_Design_Actor_ct,
    /* */ Shop_Design_Actor_dt,
    /* */ Shop_Design_Actor_move,
    /* */ Shop_Design_Actor_draw,
    /* */ NULL,
};
#endif

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/actors/ovl_Shop_Design/ac_shop_design/func_80953E20_jp.s")

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/actors/ovl_Shop_Design/ac_shop_design/func_80953FF4_jp.s")

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/actors/ovl_Shop_Design/ac_shop_design/func_809540C8_jp.s")

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/actors/ovl_Shop_Design/ac_shop_design/func_809541CC_jp.s")

void aSD_MakePlantFg(void) {
    if (common_data.shop_status == 2) {
        aSD_MakePlantFg_hal();
    } else {
        aSD_MakePlantFg_normal();
    }
}

void aSD_MakeGoodsFg(u16* goods, s32 count) {
    s32 i;

    for (i = 0; i < count; i++) {
        if (goods[i] != 0) {
            u16 reserve =
                aSD_ItemName2ReservePointName(goods[i]);

            if (reserve != 0) {
                mSP_SetGoods2ReservedPoint(
                    goods[i], reserve);
            }
        }
    }
}

void aSD_MakeReaGoodsFg(u16 item) {
    if (item != 0) {
        mSP_SetGoods2ReservedPoint(item, 0x1F31);
    }
}

void aSD_MakeLotteryGoodsFg(u16* items) {
    mSP_SetGoods2ReservedPoint(items[2], 0x1F2A);
    mSP_SetGoods2ReservedPoint(items[0], 0x1F2A);
    mSP_SetGoods2ReservedPoint(items[1], 0x1F2A);
}

void aSD_SetClipProc(Actor* actor, s32 clear) {
    extern u16 func_809547E4_jp(s32 x, s32 z);
    extern s32 func_80954970_jp(s32 x, s32 z);
    Shop_Design* self = (Shop_Design*)actor;

    if (clear) {
        SHOP_DESIGN_CLIP = NULL;
    } else {
        SHOP_DESIGN_CLIP = &self->clip;
        self->clip.designActor = self;
        self->clip.unitNum2ItemNo = func_809547E4_jp;
        self->clip.reportGoodsSale = func_80954970_jp;
    }
}

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/actors/ovl_Shop_Design/ac_shop_design/func_80954440_jp.s")

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/actors/ovl_Shop_Design/ac_shop_design/func_80954514_jp.s")

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/actors/ovl_Shop_Design/ac_shop_design/Shop_Design_Actor_ct.s")

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/actors/ovl_Shop_Design/ac_shop_design/Shop_Design_Actor_dt.s")

void Shop_Design_Actor_draw(Actor* thisx UNUSED, Game_Play* game_play UNUSED) {
}

void Shop_Design_Actor_move(Actor* thisx UNUSED, Game_Play* game_play UNUSED) {
}

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/actors/ovl_Shop_Design/ac_shop_design/func_809547E4_jp.s")

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/actors/ovl_Shop_Design/ac_shop_design/func_80954970_jp.s")
