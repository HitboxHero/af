#define aSM_Naked2Cloth func_8095A158_jp
#define aSM_Change2NakedManekin func_8095A024_jp
#define aSM_SearchManekinPlace func_80959674_jp
#define aSM_ManekinCt func_809597B4_jp
#include "ac_shop_manekin.h"
#include "m_actor_dlftbls.h"
#include "m_object.h"
#include "overlays/gamestates/ovl_play/m_play.h"

void Shop_Manekin_Actor_ct(Actor* thisx, Game_Play* game_play);
void Shop_Manekin_Actor_dt(Actor* thisx, Game_Play* game_play);
void Shop_Manekin_Actor_move(Actor* thisx, Game_Play* game_play);
void Shop_Manekin_Actor_draw(Actor* thisx, Game_Play* game_play);

#include "m_common_data.h"
#include "m_collision_bg.h"
#include "m_field_info.h"
#include "m_malloc.h"
#include "m_std_dma.h"
#include "m_player_lib.h"
#include "m_rcp.h"

extern u8 D_6000000[], D_6000E00[], D_13EB000[];
extern void aSM_ManekinCt(Actor*);
extern void func_80959434_jp(Actor*, Game_Play*);
extern void func_80959A80_jp(Actor*);
extern void func_80959F34_jp(void);

s32 func_809592B0_jp(xyz_t pos);
u8* func_809593D4_jp(s32 size, Game_Play* play);
void func_809599B0_jp(Actor* thisx);
void func_80959A04_jp(Actor* thisx);
void func_80959B64_jp(Actor* thisx, s32 clear);
void Shop_Manekin_Actor_ct(Actor* thisx, Game_Play* play);
void aSM_Change2NakedManekin(s32 ux, s32 uz);
void aSM_Naked2Cloth(s32 ux, s32 uz);

#if 0
ActorProfile Shop_Manekin_Profile = {
    /* */ ACTOR_SHOP_MANEKIN,
    /* */ ACTOR_PART_7,
    /* */ ACTOR_FLAG_10 | ACTOR_FLAG_20,
    /* */ 0x0000,
    /* */ GAMEPLAY_KEEP,
    /* */ sizeof(Shop_Manekin),
    /* */ Shop_Manekin_Actor_ct,
    /* */ Shop_Manekin_Actor_dt,
    /* */ Shop_Manekin_Actor_move,
    /* */ Shop_Manekin_Actor_draw,
    /* */ NULL,
};
#endif

// Count clothing items and bare mannequins in the block.
s32 func_809592B0_jp(xyz_t pos) {
    s32 x = mFI_WposX2UtNumX(pos.x);
    s32 z = mFI_WposX2UtNumX(pos.z);
    u16* fg = mFI_BkNumtoUtFGTop(x / 16, z / 16);
    s32 count = 0, i;
    for (i = 0; i < 256; i++, fg++) {
        if ((*fg >= 0x2400 && *fg < 0x2500) || *fg == 0x1F35) count++;
    }
    return count;
}

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/actors/ovl_Shop_Manekin/ac_shop_manekin/func_809593D4_jp.s")

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/actors/ovl_Shop_Manekin/ac_shop_manekin/func_80959434_jp.s")

// aSM_SearchManekinPlace
void aSM_SearchManekinPlace(s32* ux, s32* uz, u16* item, s32 idx, s32 bx, s32 bz) {
    u16* fg = mFI_BkNumtoUtFGTop(bx, bz);
    s32 count = 0;
    s32 i;
    *ux = 0;
    *uz = 0;
    for (i = 0; i < 256; i++) {
        if ((fg[i] >= 0x2400 && fg[i] < 0x2500) || fg[i] == 0x1F35) {
            if (count == idx) {
                *ux = i % 16;
                *uz = i / 16;
                *item = fg[i];
                return;
            }
            count++;
        }
    }
}

void aSM_ManekinCt(Actor* thisx) {
    Shop_Manekin* shop = (Shop_Manekin*)thisx;
    s32 bx = shop->blockX;
    s32 bz = shop->blockZ;
    extern s16 D_8095A2C4_jp;
    extern f32 D_8095A2B4_jp[4];
    extern void aSM_SearchManekinPlace(s32*, s32*, u16*, s32, s32, s32);
    if (shop->entries != NULL) {
        ManekinEntry* entry = shop->entries;
        s32 count = shop->count;
        s32 i;
        for (i = 0; i < count; i++) {
            s32* ux = &entry->unitX;
            s32* uz = &entry->unitZ;
            entry->naked = FALSE;
            entry->tex = NULL;
            entry->pal = NULL;
            aSM_SearchManekinPlace(ux, uz, &entry->item, i, bx, bz);
            if (entry->item == 0x1F35) {
                entry->item = 0x2400;
                entry->naked = TRUE;
            }
            entry->pos.x = bx * 640.0f + *ux * 40.0f + 20.0f;
            entry->pos.y = 0.0f;
            entry->pos.z = bz * 640.0f + *uz * 40.0f + 20.0f;
            entry->pos.y = mCoBG_GetBgY_OnlyCenter_FromWpos2(entry->pos, 0.0f);
            entry->moveBg = mCoBG_RegistMoveBg((s8*)entry->collision, &entry->pos, NULL, &D_8095A2C4_jp, 40.0f, D_8095A2B4_jp, 0, 0, 0, 6, 7, 40.0f);
            entry++;
        }
    }
}

// Allocate aligned per-mannequin entries and initialize them.
void func_809599B0_jp(Actor* thisx) {
    Shop_Manekin* shop = (Shop_Manekin*)thisx;
    s32 count = shop->count;
    shop->entries = NULL;
    shop->entries = zelda_malloc(count * ((sizeof(ManekinEntry) + 7) & ~7));
    if (shop->entries != NULL) func_809597B4_jp(thisx);
}

// Derive current block coordinates; stock code uses the X converter for both axes.
void func_80959A04_jp(Actor* thisx) {
    Shop_Manekin* shop = (Shop_Manekin*)thisx;
    xyz_t pos = thisx->world.pos;
    s32 x = mFI_WposX2UtNumX(pos.x);
    s32 z = mFI_WposX2UtNumX(pos.z);
    shop->blockX = x / 16;
    shop->blockZ = z / 16;
}

void func_80959A80_jp(Actor* thisx) {
    Shop_Manekin* shop = (Shop_Manekin*)thisx;
    ManekinEntry* entries = shop->entries;
    void* bank = shop->bank;
    s32 count = shop->count;
    s32 i;

    if (bank != NULL) {
        DmaMgr_RequestSyncDebug(
            bank,
            (RomOffset)D_13EB000,
            (RomOffset)D_6000E00 - (RomOffset)D_6000000,
            "../ac_shop_manekin.c",
            0x18B
        );
    }

    if (entries != NULL) {
        for (i = 0; i < count; i++) {
            u16 item = entries[i].item;

            mPlib_Load_PlayerTexAndPallet(
                entries[i].tex,
                entries[i].pal,
                item - 0x2400
            );
        }
    }

    mPlib_Load_PlayerTexAndPallet(
        shop->nakedTex, shop->nakedPal, 0xFF
    );
}

// Register or release the mannequin display and clothing callbacks.
void func_80959B64_jp(Actor* thisx, s32 clear) {
    if (clear) common_data.clip.unk_060 = NULL;
    else {
        Shop_Manekin* shop = (Shop_Manekin*)thisx;
        Clip_unk_060* clip = &shop->clip;
        common_data.clip.unk_060 = clip;
        clip->actor = thisx;
        clip->unk_4 = func_80959F34_jp;
        clip->changeToNaked = aSM_Change2NakedManekin;
        clip->changeToCloth = aSM_Naked2Cloth;
    }
}

void Shop_Manekin_Actor_ct(Actor* thisx, Game_Play* play) {
    Shop_Manekin* shop = (Shop_Manekin*)thisx;
    shop->nakedTex = NULL;
    shop->nakedPal = NULL;
    func_80959A04_jp(thisx);
    shop->count = func_809592B0_jp(thisx->world.pos);
    func_809599B0_jp(thisx);
    func_80959434_jp(thisx, play);
    func_80959A80_jp(thisx);
    func_80959B64_jp(thisx, FALSE);
}

void Shop_Manekin_Actor_dt(Actor* thisx, Game_Play* play) {
    Shop_Manekin* shop = (Shop_Manekin*)thisx;
    s32 count = shop->count;
    ManekinEntry* entries = shop->entries;
    s32 i;

    for (i = 0; i < count; i++) {
        mCoBG_CrossOffMoveBg(entries[i].moveBg);
    }

    if (shop->entries != NULL) {
        zelda_free(shop->entries);
    }

    func_80959B64_jp(thisx, TRUE);
}

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/actors/ovl_Shop_Manekin/ac_shop_manekin/Shop_Manekin_Actor_draw.s")

void Shop_Manekin_Actor_move(Actor* thisx UNUSED, Game_Play* game_play UNUSED) {
}

void func_80959F34_jp(void) {
    Clip_unk_060* clip = common_data.clip.unk_060;

    if (clip != NULL) {
        Shop_Manekin* shop = (Shop_Manekin*)clip->actor;

        if (shop != NULL) {
            s32 count = shop->count;
            ManekinEntry* entries = shop->entries;
            void* bank = shop->bank;
            s32 i;

            if (bank != NULL) {
                DmaMgr_RequestSyncDebug(
                    bank,
                    (RomOffset)D_13EB000,
                    (RomOffset)D_6000E00 -
                        (RomOffset)D_6000000,
                    "../ac_shop_manekin.c",
                    0x295
                );
            }

            for (i = 0; i < count; i++) {
                u16 item = entries[i].item;

                mPlib_Load_PlayerTexAndPallet(
                    entries[i].tex,
                    entries[i].pal,
                    item - 0x2400
                );
            }

            mPlib_Load_PlayerTexAndPallet(
                shop->nakedTex, shop->nakedPal, 0xFF
            );
        }
    }
}

// aSM_Change2NakedManekin
void aSM_Change2NakedManekin(s32 ux, s32 uz) {
    Clip_unk_060* clip = common_data.clip.unk_060;
    ux %= 16;
    uz %= 16;
    if (clip != NULL) {
        Actor* actor = clip->actor;
        if (actor != NULL) {
            Shop_Manekin* shop = (Shop_Manekin*)actor;
            ManekinEntry* entry = shop->entries;
            s32 count = shop->count;
            s32 i;
            for (i = 0; i < count; i++) {
                if (ux == entry->unitX && uz == entry->unitZ) {
                    entry->naked = TRUE;
                    return;
                }
                entry++;
            }
        }
    }
}

// aSM_Naked2Cloth
void aSM_Naked2Cloth(s32 ux, s32 uz) {
    Clip_unk_060* clip = common_data.clip.unk_060;
    ux %= 16;
    uz %= 16;
    if (clip != NULL) {
        Actor* actor = clip->actor;
        if (actor != NULL) {
            Shop_Manekin* shop = (Shop_Manekin*)actor;
            ManekinEntry* entry = shop->entries;
            s32 count = shop->count;
            s32 i;
            for (i = 0; i < count; i++) {
                if (ux == entry->unitX && uz == entry->unitZ) {
                    entry->naked = FALSE;
                    return;
                }
                entry++;
            }
        }
    }
}
