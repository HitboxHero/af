#include "ac_shop_goods.h"
#include "audio.h"
#include "libc/stddef.h"
#include "m_actor_dlftbls.h"
#include "m_object.h"
#include "overlays/gamestates/ovl_play/m_play.h"

void Shop_Goods_Actor_ct(Actor* thisx, Game_Play* game_play);
void Shop_Goods_Actor_dt(Actor* thisx, Game_Play* game_play);
void Shop_Goods_Actor_move(Actor* thisx, Game_Play* game_play);
void Shop_Goods_Actor_draw(Actor* thisx, Game_Play* game_play);

#include "m_common_data.h"
#include "m_field_info.h"
#include "m_malloc.h"
#include "m_std_dma.h"
#include "m_player_lib.h"
#include "m_rcp.h"

/* Confirmed GameCube roles, retaining native linker symbols. */
#define Shop_Goods_Actor_player_drop_entry func_80962A20_jp
#define Shop_Goods_Actor_drop_entry func_80962C10_jp
#define Shop_Goods_Actor_drop_move func_80962E08_jp
#define aSG_DrawGoodsPicture func_80963760_jp

typedef struct ShopGoodsPicture {
    u16 start, end;
    Gfx* gfx0[2];
    Gfx* gfx1[2];
} ShopGoodsPicture;
#ifndef CC_CHECK
typedef char ShopGoodsPictureSize[(sizeof(ShopGoodsPicture) == 0x14) ? 1 : -1];
typedef char ShopGoodsDropSize[(sizeof(ShopGoodsDrop) == 0x3C) ? 1 : -1];
typedef char ShopGoodsDropSpeedOffset[(offsetof(ShopGoodsDrop, speedXZ) == 0x28) ? 1 : -1];
typedef char ShopGoodsDropBounceOffset[(offsetof(ShopGoodsDrop, bounceCount) == 0x38) ? 1 : -1];
#endif
extern ShopGoodsPicture D_809639D0_jp[];
extern void func_8008AA98_jp(u16, xyz_t);
extern void func_809630C8_jp(Game_Play*, u16, xyz_t*, xyz_t*);
extern void func_80962E08_jp(Actor*);
extern void func_80963760_jp(Actor*, Game_Play*);

void func_80962D58_jp(Actor* thisx);
void func_80963320_jp(Game_Play* play, u16 item, xyz_t* pos, f32 scale);
void func_80963358_jp(Actor* thisx, Game_Play* play);
s32 func_809633E4_jp(void);
void Shop_Goods_Actor_dt(Actor* thisx, Game_Play* play);
void Shop_Goods_Actor_move(Actor* thisx, Game_Play* play);
void Shop_Goods_Actor_draw(Actor* thisx, Game_Play* play);

#if 0
ActorProfile Shop_Goods_Profile = {
    /* */ ACTOR_SHOP_GOODS,
    /* */ ACTOR_PART_7,
    /* */ ACTOR_FLAG_10 | ACTOR_FLAG_20,
    /* */ 0x0000,
    /* */ OBJECT_30,
    /* */ sizeof(Shop_Goods),
    /* */ Shop_Goods_Actor_ct,
    /* */ Shop_Goods_Actor_dt,
    /* */ Shop_Goods_Actor_move,
    /* */ Shop_Goods_Actor_draw,
    /* */ NULL,
};
#endif

extern Shop_Goods* B_80963CC8_jp;
extern u16* func_8008A608_jp(xyz_t);
extern s32 func_80962C10_jp(Shop_Goods*, u16, xyz_t*, xyz_t*, s16, u16);

/* GameCube Shop_Goods_Actor_player_drop_entry; native five-argument callback. */
s32 Shop_Goods_Actor_player_drop_entry(Game_Play* play, u16 item, s32 ux, s32 uz, s32 layer) {
    Actor* player = (Actor*)get_player_actor_withoutCheck(play);
    s32 result = 0;
    xyz_t nowPos;
    xyz_t targetPos;
    u16* fg;

    targetPos.x = 0.0f;
    targetPos.y = 0.0f;
    targetPos.z = 0.0f;
    mFI_UtNum2CenterWpos(&targetPos, ux, uz);
    if (layer == 0) {
        targetPos.y = mCoBG_GetBgY_OnlyCenter_FromWpos2(targetPos, -1.0f);
    } else {
        targetPos.y = mCoBG_GetBgY_AngleS_FromWpos(NULL, targetPos, -1.0f);
    }
    if (layer == 0) {
        fg = mFI_GetUnitFG(targetPos);
    } else {
        fg = func_8008A608_jp(targetPos);
    }
    if (*fg == 0) {
        xyz_t_move(&nowPos, &player->world.pos);
        nowPos.y += 50.0f;
        if (Shop_Goods_Actor_drop_entry(B_80963CC8_jp, item, &nowPos, &targetPos, layer, 1)) {
            if (layer == 0) {
                mFI_SetFG_common(0xFFFF, targetPos, FALSE);
            } else {
                func_8008AA98_jp(0xFFFF, targetPos);
            }
            result = 1;
        }
    } else {
        result = -1;
    }
    return result;
}

s32 Shop_Goods_Actor_drop_entry(Shop_Goods* shop, u16 item, xyz_t* nowPos, xyz_t* targetPos, s16 layer, u16 flags) {
    s32 result = FALSE;
    ShopGoodsDrop* drop = shop->drops;
    s32 i;
    f32 distXZ;
    f32 distY;
    f32 frames = 14.0f;

    for (i = 0; i < 3; i++, drop++) {
        if (drop->counter == 0) {
            xyz_t_move(&drop->currentPos, nowPos);
            xyz_t_move(&drop->targetPos, targetPos);
            drop->item = item;
            drop->layer = layer;
            drop->angleY = search_position_angleY(&drop->currentPos, &drop->targetPos);
            drop->flags = flags;
            drop->accelerationY = -1.2f;
            drop->counter = 1;
            drop->bounceCount = 0;
            if (flags & 1) {
                drop->scale = 0.0f;
            } else {
                drop->scale = 1.0f;
            }
            distXZ = search_position_distanceXZ(&drop->targetPos, &drop->currentPos);
            distY = drop->targetPos.y - drop->currentPos.y;
            if (distXZ != 0.0f) {
                drop->speedXZ = distXZ / frames;
                drop->velocityY = (distY - (drop->accelerationY * frames + drop->accelerationY) * (frames * 0.5f)) / frames;
            } else {
                drop->velocityY = 0.0f;
            }
            result = TRUE;
            break;
        }
    }
    return result;
}

// Restore pending dropped items to the original foreground layer on teardown.
void func_80962D58_jp(Actor* thisx) {
    Shop_Goods* shop = (Shop_Goods*)thisx;
    ShopGoodsDrop* drop = shop->drops;
    s32 i;
    for (i = 0; i < 3; i++, drop++) {
        if (drop->counter != 0) {
            if (drop->layer == 0) mFI_SetFG_common(drop->item, drop->targetPos, FALSE);
            else func_8008AA98_jp(drop->item, drop->targetPos);
        }
    }
}

/* GameCube Shop_Goods_Actor_drop_move; original N64 full-rate ballistic update. */
void Shop_Goods_Actor_drop_move(Actor* actor) {
    Shop_Goods* shop = (Shop_Goods*)actor;
    ShopGoodsDrop* drop = shop->drops;
    s32 i;
    f32 maxScale = 1.0f;
    f32 minScale = 0.1f;
    f32 maxBounce = 3.0f;

    for (i = 0; i < 3; i++, drop++) {
        if (drop->counter != 0) {
            f32 speedX = sin_s(drop->angleY) * drop->speedXZ;
            f32 speedZ = cos_s(drop->angleY) * drop->speedXZ;
            drop->velocityY += drop->accelerationY;
            drop->currentPos.x += speedX;
            drop->currentPos.y += drop->velocityY;
            drop->currentPos.z += speedZ;
            if (drop->flags & 1) {
                f32 fraction = (f32)(u32)drop->counter / 14.0f;
                drop->scale = (maxScale - SQ(maxScale - fraction)) * (maxScale - minScale) + minScale;
            }

            if (drop->counter == 13) {
                if (drop->item == 0x2800 || drop->item == 0x2801 || drop->item == 0x2802 ||
                    drop->item == 0x2803 || drop->item == 0x2804) {
                    sAdo_OngenTrgStart(0x127, &drop->currentPos);
                } else if (drop->item == 0x2100 || drop->item == 0x2101 || drop->item == 0x2102 ||
                           drop->item == 0x2103) {
                    sAdo_OngenTrgStart(0x444, &drop->currentPos);
                } else {
                    sAdo_OngenTrgStart(0x128, &drop->currentPos);
                }
            }

            if (drop->currentPos.y <= drop->targetPos.y) {
                if (drop->bounceCount == 0) {
                    drop->scale = maxScale;
                    drop->flags &= ~1;
                    xyz_t_move(&drop->currentPos, &drop->targetPos);
                    drop->bounceCount++;
                    drop->speedXZ = 0.0f;
                    drop->velocityY = -drop->velocityY * 0.25f;
                    if (drop->velocityY > maxBounce) {
                        drop->velocityY = maxBounce;
                    }
                } else {
                    if (drop->layer == 0) {
                        mFI_SetFG_common(drop->item, drop->targetPos, FALSE);
                    } else {
                        func_8008AA98_jp(drop->item, drop->targetPos);
                    }
                    drop->counter = 0;
                }
            } else {
                drop->counter++;
            }
        }
    }
}

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/actors/ovl_Shop_Goods/ac_shop_goods/func_809630C8_jp.s")

// Expand a uniform display scale into three axes.
void func_80963320_jp(Game_Play* play, u16 item, xyz_t* pos, f32 scale) {
    xyz_t xyzScale;
    xyzScale.x = scale;
    xyzScale.y = scale;
    xyzScale.z = scale;
    func_809630C8_jp(play, item, pos, &xyzScale);
}

// Draw all active dropped shop goods.
void func_80963358_jp(Actor* thisx, Game_Play* play) {
    Shop_Goods* shop = (Shop_Goods*)thisx;
    ShopGoodsDrop* drop = shop->drops;
    s32 i;
    for (i = 0; i < 3; i++, drop++) {
        if (drop->counter != 0) func_80963320_jp(play, drop->item, &drop->currentPos, drop->scale * 0.01f);
    }
}

// Count picture table records until the zero range terminator.
s32 func_809633E4_jp(void) {
    ShopGoodsPicture* pic;
    s32 count = 0;
    for (pic = D_809639D0_jp; pic->start != 0 || pic->end != 0; pic++) count++;
    return count;
}

extern s32 B_80963CC0_jp;
extern s16 B_80963CC4_jp;
extern Shop_Goods* B_80963CC8_jp;
extern s32 func_80962A20_jp(Game_Play*, u16, s32, s32, s32);

void Shop_Goods_Actor_ct(Actor* thisx, Game_Play* play UNUSED) {
    Shop_Goods* shop = (Shop_Goods*)thisx;
    s32 i;

    shop->pictureCount = func_809633E4_jp();
    B_80963CC0_jp = shop->pictureCount;
    mFI_Wpos2BlockNum(&shop->bx, &shop->bz, thisx->world.pos);
    shop->blockX = (f32)shop->bx * 640.0f;
    shop->blockZ = (f32)shop->bz * 640.0f;
    shop->mode = thisx->params;
    B_80963CC4_jp = shop->mode;
    for (i = 0; i < 3; i++) {
        shop->drops[i].counter = 0;
    }
    B_80963CC8_jp = shop;
    if (common_data.clip.shopGoodsClip == NULL) {
        common_data.clip.shopGoodsClip = zelda_malloc(sizeof(ShopGoodsClip));
        ((ShopGoodsClip*)common_data.clip.shopGoodsClip)->draw = func_80963320_jp;
        ((ShopGoodsClip*)common_data.clip.shopGoodsClip)->playerDropEntry = func_80962A20_jp;
    }
}

void Shop_Goods_Actor_dt(Actor* thisx, Game_Play* play UNUSED) {
    func_80962D58_jp(thisx);
    if (common_data.clip.shopGoodsClip != NULL) zelda_free(common_data.clip.shopGoodsClip);
}

void Shop_Goods_Actor_move(Actor* thisx, Game_Play* play UNUSED) {
    func_80962E08_jp(thisx);
}

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/actors/ovl_Shop_Goods/ac_shop_goods/func_809635A8_jp.s")

extern u16* func_8008A3BC_jp(s32, s32);
extern void func_809635A8_jp(GraphicsContext*, Global_light*, Shop_Goods*, s32, s32, s32, s32, ShopGoodsPicture*, s32);

/* GameCube aSG_DrawGoodsPicture, using the original two N64 foreground layers. */
void aSG_DrawGoodsPicture(Actor* actor, Game_Play* play) {
    Global_light* light = &play->glight;
    Shop_Goods* shop = (Shop_Goods*)actor;
    ShopGoodsPicture* data = D_809639D0_jp;
    s32 pictureCount = shop->pictureCount;
    s32 bx = shop->bx;
    s32 bz = shop->bz;
    u16* fg = mFI_BkNumtoUtFGTop(bx, bz);
    u16* fg2 = func_8008A3BC_jp(bx, bz);
    s16 mode = shop->mode;
    s32 ux, uz, i;

    if (fg != NULL) {
        for (uz = 0; uz < UT_Z_NUM; uz++) {
            for (ux = 0; ux < UT_X_NUM; ux++) {
                if (*fg != 0xFFFF) {
                    for (i = 0; i < pictureCount; i++) {
                        if (*fg >= data[i].start && *fg <= data[i].end) {
                            func_809635A8_jp(play->state.gfxCtx, light, shop, bx, bz, ux, uz, &data[i], 0);
                            break;
                        }
                    }
                }
                fg++;
            }
        }
    }
    if (mode == 1 && fg2 != NULL) {
        for (uz = 0; uz < UT_Z_NUM; uz++) {
            for (ux = 0; ux < UT_X_NUM; ux++) {
                if (*fg2 != 0xFFFF) {
                    for (i = 0; i < pictureCount; i++) {
                        if (*fg2 >= data[i].start && *fg2 <= data[i].end) {
                            func_809635A8_jp(play->state.gfxCtx, light, shop, bx, bz, ux, uz, &data[i], 1);
                            break;
                        }
                    }
                }
                fg2++;
            }
        }
    }
}

void Shop_Goods_Actor_draw(Actor* thisx, Game_Play* play) {
    _texture_z_light_fog_prim(play->state.gfxCtx);
    func_80963760_jp(thisx, play);
    func_80963358_jp(thisx, play);
}
