#include "m_std_dma.h"
#include "ac_shop_indoor.h"
#include "m_actor_dlftbls.h"
#include "m_object.h"
#include "overlays/gamestates/ovl_play/m_play.h"

void Shop_Indoor_Actor_ct(Actor* thisx, Game_Play* game_play);
void Shop_Indoor_Actor_dt(Actor* thisx, Game_Play* game_play);
void Shop_Indoor_Actor_move(Actor* thisx, Game_Play* game_play);
void Shop_Indoor_Actor_draw(Actor* thisx, Game_Play* game_play);

#include "m_common_data.h"
#include "audio.h"

#define aSI_Change2Default func_8095B444_jp
typedef struct ShopIndoorRomData {
    u8 unk_00[8];
    RomOffset normalStart, normalEnd;
    u8 unk_10[8];
    RomOffset raffleStart, raffleEnd;
} ShopIndoorRomData;
extern ShopIndoorRomData D_8095B510_jp[];
extern s32 D_8095B664_jp[5];
extern void func_8095A3F8_jp(Actor*, Game_Play*);
extern u8 D_17A1000[], D_182A000[];
extern s16 D_8095B628_jp[], D_8095B634_jp[];
extern void func_8095AD48_jp(Actor*, Game_Play*);
extern void func_8095AF7C_jp(Actor*, Game_Play*);
extern void func_8095A9D0_jp(Actor*, Game_Play*);
s32 func_8095A3B0_jp(s32 shop_idx, s32 raffle);
void func_8095A514_jp(Actor* thisx, s16 idx, s16 bank);
void func_8095A62C_jp(Actor* thisx, s16 idx, s16 bank);
void func_8095A744_jp(Actor* thisx);
void func_8095A808_jp(Actor* thisx, Game_Play* play);
void func_8095A86C_jp(Actor* thisx, s32 clear);
void Shop_Indoor_Actor_ct(Actor* thisx, Game_Play* play);
void Shop_Indoor_Actor_dt(Actor* thisx, Game_Play* play);
void func_8095B2B0_jp(Actor* thisx, Game_Play* play);
void Shop_Indoor_Actor_draw(Actor* thisx, Game_Play* play);
s32 func_8095B33C_jp(u16 item);
s32 func_8095B3C0_jp(u16 item);
void aSI_Change2Default(void);
void func_8095B4B0_jp(void);

#if 0
ActorProfile Shop_Indoor_Profile = {
    /* */ ACTOR_SHOP_INDOOR,
    /* */ ACTOR_PART_5,
    /* */ ACTOR_FLAG_10 | ACTOR_FLAG_20,
    /* */ 0x0000,
    /* */ GAMEPLAY_KEEP,
    /* */ sizeof(Shop_Indoor),
    /* */ Shop_Indoor_Actor_ct,
    /* */ Shop_Indoor_Actor_dt,
    /* */ Shop_Indoor_Actor_move,
    /* */ Shop_Indoor_Actor_draw,
    /* */ NULL,
};
#endif

s32 func_8095A3B0_jp(s32 shop_idx, s32 raffle) {
    if (raffle == 0) return D_8095B510_jp[shop_idx].normalEnd - D_8095B510_jp[shop_idx].normalStart;
    return D_8095B510_jp[shop_idx].raffleEnd - D_8095B510_jp[shop_idx].raffleStart;
}

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/actors/ovl_Shop_Indoor/ac_shop_indoor/func_8095A3F8_jp.s")

void func_8095A514_jp(Actor* thisx, s16 textureIdx, s16 bank) {
    s32 i;
    void** vramPtr = ((Shop_Indoor*)thisx)->floor_data;

    if (bank == 2) {
        for (i = 0; i < 2; i++) {
            if (vramPtr[i] != NULL) {
                DmaMgr_RequestSyncDebug(vramPtr[i], (RomOffset)D_17A1000 + (textureIdx * ((size_t)0x2020)), ((size_t)0x2020), "../ac_shop_indoor.c", 355);
            }
        }
    } else if (vramPtr[bank] != NULL) {
        DmaMgr_RequestSyncDebug(vramPtr[bank], (RomOffset)D_17A1000 + (textureIdx * ((size_t)0x2020)), ((size_t)0x2020), "../ac_shop_indoor.c", 363);
    }
}

void func_8095A62C_jp(Actor* thisx, s16 textureIdx, s16 bank) {
    s32 i;
    void** vramPtr = ((Shop_Indoor*)thisx)->wall_data;

    if (bank == 2) {
        for (i = 0; i < 2; i++) {
            if (vramPtr[i] != NULL) {
                DmaMgr_RequestSyncDebug(vramPtr[i], (RomOffset)D_182A000 + (textureIdx * ((size_t)0x1020)), ((size_t)0x1020), "../ac_shop_indoor.c", 391);
            }
        }
    } else if (vramPtr[bank] != NULL) {
        DmaMgr_RequestSyncDebug(vramPtr[bank], (RomOffset)D_182A000 + (textureIdx * ((size_t)0x1020)), ((size_t)0x1020), "../ac_shop_indoor.c", 399);
    }
}

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/actors/ovl_Shop_Indoor/ac_shop_indoor/func_8095A744_jp.s")

void func_8095A808_jp(Actor* thisx, Game_Play* play) {
    Shop_Indoor* shop = (Shop_Indoor*)thisx;
    func_8095A744_jp(thisx);
    func_8095A62C_jp(thisx, D_8095B628_jp[shop->shop_idx], 2);
    func_8095A514_jp(thisx, D_8095B634_jp[shop->shop_idx], 2);
}

void func_8095A86C_jp(Actor* thisx, s32 clear) {
    Shop_Indoor* shop = (Shop_Indoor*)thisx;
    if (clear == TRUE) {
        common_data.clip.unk_070 = NULL;
    } else {
        Clip_unk_070* clip = &shop->clip;
        common_data.clip.unk_070 = clip;
        clip->actor = thisx;
        clip->changeWall = func_8095B3C0_jp;
        clip->changeCarpet = func_8095B33C_jp;
        clip->unk_C = func_8095B4B0_jp;
        clip->restoreDefaults = func_8095B444_jp;
    }
}

void Shop_Indoor_Actor_ct(Actor* thisx, Game_Play* play) {
    Shop_Indoor* shop = (Shop_Indoor*)thisx;
    s32 i;
    s32 scene = common_data.save.sceneNo;
    for (i = 0; i < 5; i++) {
        if (scene == D_8095B664_jp[i]) {
            thisx->params = i;
            shop->shop_idx = i;
        }
    }
    if (common_data.shop_status == 3 && thisx->params != 4) {
        shop->fukubiki_active = 1;
    }
    shop->floor_idx = D_8095B634_jp[shop->shop_idx];
    shop->wall_idx = D_8095B628_jp[shop->shop_idx];
    shop->floor_data_idx = 0;
    shop->indoor_data = NULL;
    shop->floor_data[0] = NULL;
    shop->floor_data[1] = NULL;
    shop->wall_data[0] = NULL;
    shop->wall_data[1] = NULL;
    func_8095A3F8_jp(thisx, play);
    func_8095A808_jp(thisx, play);
    func_8095A86C_jp(thisx, FALSE);
}

void Shop_Indoor_Actor_dt(Actor* thisx, Game_Play* play) {
    func_8095A86C_jp(thisx, TRUE);
}

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/actors/ovl_Shop_Indoor/ac_shop_indoor/func_8095A9D0_jp.s")

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/actors/ovl_Shop_Indoor/ac_shop_indoor/func_8095AD48_jp.s")

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/actors/ovl_Shop_Indoor/ac_shop_indoor/func_8095AF7C_jp.s")

void func_8095B2B0_jp(Actor* thisx, Game_Play* play) {
    Shop_Indoor* shop = (Shop_Indoor*)thisx;
    if (shop->indoor_data != NULL) {
        if (shop->fukubiki_active == TRUE) func_8095AD48_jp(thisx, play);
        else {
            func_8095AF7C_jp(thisx, play);
            func_8095A9D0_jp(thisx, play);
        }
    }
}

void Shop_Indoor_Actor_draw(Actor* thisx, Game_Play* play) {
    func_8095B2B0_jp(thisx, play);
}

void Shop_Indoor_Actor_move(Actor* thisx UNUSED, Game_Play* game_play UNUSED) {
}

s32 func_8095B33C_jp(u16 item) {
    if (common_data.clip.unk_070 != NULL) {
        Actor* actor = common_data.clip.unk_070->actor;
        if (actor != NULL && item >= 9728 && item < 9796) {
            Shop_Indoor* shop = (Shop_Indoor*)actor;
            s32 bank = shop->floor_data_idx;
            shop->floor_idx = item - 9728;
            shop->floor_data_idx = (bank ^ 1) & 1;
            func_8095A514_jp(actor, shop->floor_idx, shop->floor_data_idx);
            sAdo_SysTrgStart(0x11B);
            return TRUE;
        }
    }
    return FALSE;
}

s32 func_8095B3C0_jp(u16 item) {
    if (common_data.clip.unk_070 != NULL) {
        Actor* actor = common_data.clip.unk_070->actor;
        if (actor != NULL && item >= 9984 && item < 10052) {
            Shop_Indoor* shop = (Shop_Indoor*)actor;
            s32 bank = shop->wall_data_idx;
            shop->wall_idx = item - 9984;
            shop->wall_data_idx = (bank ^ 1) & 1;
            func_8095A62C_jp(actor, shop->wall_idx, shop->wall_data_idx);
            sAdo_SysTrgStart(0x11B);
            return TRUE;
        }
    }
    return FALSE;
}

void aSI_Change2Default(void) {
    Actor* actor = common_data.clip.unk_070->actor;
    if (actor != NULL) {
        Shop_Indoor* shop = (Shop_Indoor*)actor;
        s32 idx = shop->shop_idx;
        func_8095B3C0_jp(0x2700 + (u16)D_8095B628_jp[idx]);
        func_8095B33C_jp(0x2600 + (u16)D_8095B634_jp[idx]);
    }
}

void func_8095B4B0_jp(void) {
    if (common_data.clip.unk_070 != NULL) {
        Actor* actor = common_data.clip.unk_070->actor;
        if (actor != NULL) {
            Shop_Indoor* shop = (Shop_Indoor*)actor;
            func_8095A744_jp(actor);
            func_8095A62C_jp(actor, shop->wall_idx, 2);
            func_8095A514_jp(actor, shop->floor_idx, 2);
        }
    }
}
