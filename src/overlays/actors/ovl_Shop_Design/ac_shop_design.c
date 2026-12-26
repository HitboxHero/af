#include "ac_shop_design.h"
#include "m_actor_dlftbls.h"
#include "m_object.h"
#include "overlays/gamestates/ovl_play/m_play.h"

#include "m_common_data.h"
#include "m_field_info.h"
#include "m_event.h"

/* Narrow views of native shop stock fields, pending shared Save reconstruction. */
#define ASD_GOODS ((u16*)((u8*)&common_data.save + 0xED22))
#define ASD_RARE_ITEM (*(u16*)((u8*)&common_data.save + 0xED60))
#define ASD_EVENT_GOODS ((u16*)((u8*)&common_data.save + 0xEDC0))
#define ASD_STOCK(i) ((s8)common_data.save.unk_0ED68[(i)])
extern s32 func_800C088C_jp(void);
extern s32 func_800C1610_jp(void);
extern u16 D_80954CA4_jp[4];
extern xyz_t D_80954CAC_jp[5];
#define aSD_SetReservedPointFill000 func_80954514_jp
#define aSD_UnitNum2ItemNo func_809547E4_jp
extern void aSD_SetReservedPointFill000(void);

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
#define aSD_MakeHukubukuroFg func_80953FF4_jp
#define aSD_GetGoodsInfo func_80954440_jp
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

u16 aSD_ItemName2ReservePointName(u16 item) {
    s32 status = common_data.shop_status;

    if (status == 1) {
        return 0x1F2F;
    }

    if (item >= 0x1000 && item <= 0x1ECC) {
        return 0x1F2A;
    }
    if (item == 0x1F36) {
        return 0x1F2A;
    }

    if (item >= 0x2000 && item <= 0x2040) {
        return 0x1F28;
    }
    if (item == 0x1F34) {
        return 0x1F28;
    }

    if (item >= 0x2600 && item <= 0x2640) {
        return 0x1F2B;
    }
    if (item == 0x1F37) {
        return 0x1F2B;
    }

    if (item >= 0x2700 && item <= 0x2740) {
        return 0x1F2C;
    }
    if (item == 0x1F38) {
        return 0x1F2C;
    }

    if (item >= 0x2400 && item <= 0x24FF) {
        return 0x1F29;
    }
    if (item == 0x1F35) {
        return 0x1F29;
    }

    if (item >= 0x2200 && item <= 0x2224) {
        if (item >= 0x2204 && item <= 0x2223) {
            return 0x1F32;
        }
        return 0x1F2E;
    }

    if (item == 0x1F3A) {
        return 0x1F2E;
    }
    if (item == 0x1F3C) {
        return 0x1F32;
    }

    if ((item >= 0x2900 && item <= 0x2900) ||
        (item >= 0x2901 && item <= 0x2909 &&
         status == 2)) {
        return 0x1F2D;
    }

    if ((item >= 0x2901 && item <= 0x2909) ||
        item == 0x2806) {
        return 0x1F30;
    }

    return 0;
}

void aSD_MakeHukubukuroFg(void) {
    s32 n = ASD_STOCK(0);
    s32 i;

    for (i = 0; i < 4; i++) {
        while (n > 0 &&
               mSP_SetGoods2ReservedPoint(
                   0x2E00, D_80954CA4_jp[i])) {
            n--;
        }
    }

    for (i = 0; i < 4; i++) {
        while (mSP_SetGoods2ReservedPoint(
                   0x1F39, D_80954CA4_jp[i])) {
        }
    }
}

void aSD_MakePlantFg_normal(void) {
    s32 i;
    s32 j;

    for (i = 0; i < 1; i++) {
        s32 n = ASD_STOCK(i);
        u16 item = 0x2900 + i;

        for (j = 0; j < n; j++) {
            mSP_SetGoods2ReservedPoint(item, 0x1F2D);
        }
    }

    while (mSP_SetGoods2ReservedPoint(
               0x1F39, 0x1F2D)) {
    }

    for (i = 1; i < 10; i++) {
        s32 n = ASD_STOCK(i);
        u16 item = 0x2900 + i;

        if (n > 0 || n == -1) {
            mSP_SetGoods2ReservedPoint(item, 0x1F30);
        } else if (n == -100) {
            mSP_SetGoods2ReservedPoint(0x1F39, 0x1F30);
        }
    }
}

void aSD_MakePlantFg_hal(void) {
    s32 i;
    s32 j;

    for (i = 0; i < 1; i++) {
        s32 n = ASD_STOCK(i);

        for (j = 0; j < n; j++) {
            mSP_SetGoods2ReservedPoint(0x2806, 0x1F30);
        }
    }

    while (mSP_SetGoods2ReservedPoint(
               0x1F39, 0x1F30)) {
    }

    for (i = 1; i < 10; i++) {
        s32 n = ASD_STOCK(i);
        u16 item = 0x2900 + i;

        if (n > 0 || n == -1) {
            mSP_SetGoods2ReservedPoint(item, 0x1F2D);
        } else if (n == -100) {
            mSP_SetGoods2ReservedPoint(0x1F39, 0x1F2D);
        }
    }
}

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

void aSD_GetGoodsInfo(Shop_Design* self) {
    if (common_data.shop_status == 1) {
        s32 count = 0;
        s32 i;

        self->goods_list = ASD_EVENT_GOODS;
        self->goods_list_max = 5;

        for (i = 0; i < 5; i++) {
            if (self->goods_list[i] != 0) {
                count++;
            }
        }

        self->goods_list_count = count;
    } else {
        self->goods_list = ASD_GOODS;
        self->goods_list_count = func_800C088C_jp();
        self->goods_list_max = 31;
    }

    func_800C1610_jp();
}

void aSD_SetReservedPointFill000(void) {
    u16* fg = mFI_BkNumtoUtFGTop(0, 0);
    s32 i;

    for (i = 0; i < 256; i++) {
        if (fg[i] >= 0x1F28 && fg[i] <= 0x1F32) {
            fg[i] = 0xFFFF;
        }
    }
}

void Shop_Design_Actor_ct(Actor* thisx, Game_Play* play) {
    Shop_Design* self = (Shop_Design*)thisx;
    Game_Play* game_play = play;
    s32 scene = common_data.save.sceneNo;

    thisx->params = -1;

    if (scene == 9) {
        thisx->params = 0;
    } else if (scene == 0x17) {
        thisx->params = 1;
    } else if (scene == 0x18) {
        thisx->params = 2;
    } else if (scene == 0x19) {
        thisx->params = 3;
    }

    if (common_data.shop_status == 3 &&
        thisx->params != -1) {
        Actor_info_make_actor(
            &game_play->actorInfo, play, ACTOR_GARAGARA,
            D_80954CAC_jp[thisx->params].x,
            D_80954CAC_jp[thisx->params].y,
            D_80954CAC_jp[thisx->params].z,
            0, 0, 0,
            -1, -1, -1,
            0, 0, -1, -1);
    }

    if (scene == 9 || scene == 0x17 ||
        scene == 0x18 || scene == 0x19 ||
        scene == 0x1D) {
        aSD_GetGoodsInfo(self);

        if (common_data.shop_status == 3) {
            aSD_MakeLotteryGoodsFg(
                common_data.save.lotteryItems);
        } else {
            aSD_MakeGoodsFg(self->goods_list,
                            self->goods_list_count);

            if (common_data.shop_status != 1) {
                aSD_MakeReaGoodsFg(ASD_RARE_ITEM);

                if (common_data.shop_status == 4) {
                    aSD_MakeHukubukuroFg();
                } else {
                    aSD_MakePlantFg();
                }
            }
        }

        aSD_SetReservedPointFill000();
        aSD_SetClipProc(thisx, FALSE);
    }
}

void Shop_Design_Actor_dt(Actor* thisx, Game_Play* play) {
    aSD_SetClipProc(thisx, TRUE);
}

void Shop_Design_Actor_draw(Actor* thisx UNUSED, Game_Play* game_play UNUSED) {
}

void Shop_Design_Actor_move(Actor* thisx UNUSED, Game_Play* game_play UNUSED) {
}

u16 aSD_UnitNum2ItemNo(s32 ux, s32 uz) {
    s32 bx = ux / 16;
    s32 bz = uz / 16;
    u16* fg = mFI_BkNumtoUtFGTop(bx, bz);
    s32 local_x = ux - bx * 16;
    s32 local_z = uz - bz * 16;
    u16 item = fg[local_x + local_z * 16];

    if (item >= 0x1F33 && item <= 0x1F3C) {
        return 0xFFFF;
    }

    if ((item >= 0x1000 && item <= 0x1ECC) ||
        (item >= 0x2000 && item <= 0x2040) ||
        (item >= 0x2600 && item <= 0x2640) ||
        (item >= 0x2700 && item <= 0x2740) ||
        (item >= 0x2400 && item <= 0x24FF) ||
        (item >= 0x2200 && item <= 0x2224) ||
        (item >= 0x2900 && item <= 0x2900) ||
        (item >= 0x2901 && item <= 0x2909) ||
        item == 0x2806 ||
        item == 0x1F27 ||
        item == 0x2E00) {

        if (item == 0x1F27) {
            if (common_data.clip.myRoomClip != NULL) {
                u16 furniture;

                common_data.clip.myRoomClip->getFurniture(
                    &furniture, NULL, ux, uz, 0);

                return furniture;
            } else {
                return 0xFFFF;
            }
        } else {
            return item;
        }
    } else {
        return 0xFFFF;
    }
}

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/actors/ovl_Shop_Design/ac_shop_design/func_80954970_jp.s")
