#define aShopUmbrella_UmbrellaCt func_80A79824_jp
#define aShopUmbrella_UmbrellaDmaAgain func_80A7A068_jp
#define aShopUmbrella_DeleteUmbrella func_80A7A148_jp
#include "ac_shop_umbrella.h"
#include "m_actor_dlftbls.h"
#include "m_object.h"
#include "overlays/gamestates/ovl_play/m_play.h"

void Shop_Umbrella_Actor_ct(Actor* thisx, Game_Play* game_play);
void Shop_Umbrella_Actor_dt(Actor* thisx, Game_Play* game_play);
void Shop_Umbrella_Actor_move(Actor* thisx, Game_Play* game_play);
void Shop_Umbrella_Actor_draw(Actor* thisx, Game_Play* game_play);

#include "m_common_data.h"
#include "m_collision_bg.h"
#include "m_field_info.h"
#include "m_malloc.h"
#include "m_std_dma.h"
#include "m_player_lib.h"
#include "m_rcp.h"

typedef struct UmbrellaAsset { RomOffset start, end; } UmbrellaAsset;
extern UmbrellaAsset D_80A7A2A0_jp[];
extern u8 D_13F3000[];
extern void aShopUmbrella_UmbrellaCt(Actor*);
extern void func_80A79450_jp(Actor*, Game_Play*);
extern void (*D_80A7A4D8_jp[])(UmbrellaEntry*);
extern char RO_STR_80A7A4F0_jp[], RO_STR_80A7A508_jp[];

s32 func_80A79350_jp(xyz_t pos);
RomOffset func_80A79780_jp(s32 idx);
RomOffset func_80A797BC_jp(s32 idx);
s32 func_80A797E8_jp(s32 idx);
void func_80A79A34_jp(Actor* thisx);
void func_80A79A88_jp(Actor* thisx);
void func_80A79B04_jp(Actor* thisx);
void func_80A79BD0_jp(Actor* thisx, s32 set);
void Shop_Umbrella_Actor_ct(Actor* thisx, Game_Play* play);
void func_80A79F5C_jp(UmbrellaEntry* entry);
void func_80A79FC8_jp(UmbrellaEntry* entry);
void Shop_Umbrella_Actor_move(Actor* thisx, Game_Play* play);
void aShopUmbrella_UmbrellaDmaAgain(void);
void aShopUmbrella_DeleteUmbrella(s32 ux, s32 uz);

#if 0
ActorProfile Shop_Umbrella_Profile = {
    /* */ ACTOR_SHOP_UMBRELLA,
    /* */ ACTOR_PART_4,
    /* */ ACTOR_FLAG_10 | ACTOR_FLAG_20,
    /* */ 0x0000,
    /* */ GAMEPLAY_KEEP,
    /* */ sizeof(Shop_Umbrella),
    /* */ Shop_Umbrella_Actor_ct,
    /* */ Shop_Umbrella_Actor_dt,
    /* */ Shop_Umbrella_Actor_move,
    /* */ Shop_Umbrella_Actor_draw,
    /* */ NULL,
};
#endif

// Count umbrellas in the current 16-by-16 field block.
s32 func_80A79350_jp(xyz_t pos) {
    s32 x = mFI_WposX2UtNumX(pos.x);
    s32 z = mFI_WposZ2UtNumZ(pos.z);
    u16* fg = mFI_BkNumtoUtFGTop(x / 16, z / 16);
    s32 count = 0, i;
    for (i = 0; i < 256; i++, fg++) {
        if (*fg >= 0x2204 && *fg < 0x2224) count++;
    }
    return count;
}

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/actors/ovl_Shop_Umbrella/ac_shop_umbrella/func_80A79450_jp.s")

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/actors/ovl_Shop_Umbrella/ac_shop_umbrella/func_80A79594_jp.s")

RomOffset func_80A79780_jp(s32 idx) {
    extern u8 D_6000000[];

    if (idx >= 0 && idx < 32) {
        RomOffset offset =
            D_80A7A2A0_jp[idx].start - (RomOffset)D_6000000;

        return offset + 8;
    }

    return 0;
}

// Convert the umbrella resource offset into its original ROM address.
RomOffset func_80A797BC_jp(s32 idx) {
    return func_80A79780_jp(idx) + (RomOffset)D_13F3000;
}

s32 func_80A797E8_jp(s32 idx) {
    s32 size;
    if (idx >= 0 && idx < 32) {
        size = D_80A7A2A0_jp[idx].end - D_80A7A2A0_jp[idx].start;
        return size - 8;
    }
    return 0;
}

void aShopUmbrella_UmbrellaCt(Actor* thisx) {
    Shop_Umbrella* shop = (Shop_Umbrella*)thisx;
    s32 bx = shop->blockX;
    s32 bz = shop->blockZ;
    extern s16 D_80A7A4D4_jp;
    extern f32 D_80A7A4C4_jp[4];
    extern void func_80A79594_jp(s32*, s32*, u16*, s32, s32, s32);
    if (shop->entries != NULL) {
        UmbrellaEntry* entry = shop->entries;
        s32 count = shop->count;
        s32 i;
        for (i = 0; i < count; i++) {
            s32* ux = &entry->unitX;
            s32* uz = &entry->unitZ;
            entry->state = 0;
            entry->scale = 0.01f;
            entry->data = NULL;
            func_80A79594_jp(ux, uz, &entry->item, i, bx, bz);
            entry->umbrellaIdx = (entry->item >= 0x2204 && entry->item < 0x2224) ? entry->item - 0x2204 : 0;
            entry->pos.x = bx * 640.0f + *ux * 40.0f + 20.0f;
            entry->pos.y = 0.0f;
            entry->pos.z = bz * 640.0f + *uz * 40.0f + 20.0f;
            entry->pos.y = mCoBG_GetBgY_OnlyCenter_FromWpos2(entry->pos, 0.0f);
            entry->moveBg = mCoBG_RegistMoveBg((s8*)entry->collision, &entry->pos, NULL, &D_80A7A4D4_jp, 40.0f, D_80A7A4C4_jp, 0, 0, 0, 6, 7, 40.0f);
            entry++;
        }
    }
}

// Allocate the per-umbrella entries and initialize them.
void func_80A79A34_jp(Actor* thisx) {
    Shop_Umbrella* shop = (Shop_Umbrella*)thisx;
    s32 count = shop->count;
    shop->entries = NULL;
    shop->entries = zelda_malloc(count * sizeof(UmbrellaEntry));
    if (shop->entries != NULL) func_80A79824_jp(thisx);
}

// Derive current block coordinates; stock code uses the X converter for both axes.
void func_80A79A88_jp(Actor* thisx) {
    Shop_Umbrella* shop = (Shop_Umbrella*)thisx;
    xyz_t pos = thisx->world.pos;
    s32 x = mFI_WposX2UtNumX(pos.x);
    s32 z = mFI_WposX2UtNumX(pos.z);
    shop->blockX = x / 16;
    shop->blockZ = z / 16;
}

void func_80A79B04_jp(Actor* thisx) {
    Shop_Umbrella* shop = (Shop_Umbrella*)thisx;
    UmbrellaEntry* entries = shop->entries;
    s32 count = shop->count;
    s32 i;
    if (entries != NULL) {
        for (i = 0; i < count; i++) {
            void* dest = entries[i].data;
            RomOffset rom = func_80A797BC_jp(entries->umbrellaIdx);
            s32 size = func_80A797E8_jp(entries->umbrellaIdx);
            DmaMgr_RequestSyncDebug(dest, rom, size, "../ac_shop_umbrella.c", 487);
        }
    }
}

// Register or release the umbrella display clip.
void func_80A79BD0_jp(Actor* thisx, s32 set) {
    if (!set) common_data.clip.unk_0B4 = NULL;
    else {
        Shop_Umbrella* shop = (Shop_Umbrella*)thisx;
        Clip_unk_0B4* clip = &shop->clip;
        common_data.clip.unk_0B4 = clip;
        clip->actor = thisx;
        clip->unk_4 = func_80A7A068_jp;
        clip->deleteUmbrella = func_80A7A148_jp;
    }
}

void Shop_Umbrella_Actor_ct(Actor* thisx, Game_Play* play) {
    Shop_Umbrella* shop = (Shop_Umbrella*)thisx;
    func_80A79A88_jp(thisx);
    shop->count = func_80A79350_jp(thisx->world.pos);
    func_80A79A34_jp(thisx);
    func_80A79450_jp(thisx, play);
    func_80A79B04_jp(thisx);
    func_80A79BD0_jp(thisx, TRUE);
}

void Shop_Umbrella_Actor_dt(Actor* thisx, Game_Play* play) {
    Shop_Umbrella* shop = (Shop_Umbrella*)thisx;
    s32 count = shop->count;
    UmbrellaEntry* entries = shop->entries;
    s32 i;

    for (i = 0; i < count; i++) {
        mCoBG_CrossOffMoveBg(entries[i].moveBg);
    }

    if (shop->entries != NULL) {
        zelda_free(shop->entries);
    }

    func_80A79BD0_jp(thisx, FALSE);
}

#include "code_variables.h"
#include "gfx.h"
#include "sys_matrix.h"
#include "m_lights.h"

extern Gfx* D_80A7A3A0_jp[];
extern Gfx* D_80A7A420_jp[];

void Shop_Umbrella_Actor_draw(Actor* thisx, Game_Play* play) {
    Game_Play* game = play;
    Shop_Umbrella* self = (Shop_Umbrella*)thisx;
    s32 count = self->count;
    UmbrellaEntry* entries = self->entries;
    s32 i;

    if (entries != NULL) {
        for (i = 0; i < count; i++) {
            xyz_t pos = entries[i].pos;
            s32 index = entries[i].umbrellaIdx;
            RomOffset offset = func_80A79780_jp(index);
            uintptr_t segment = (uintptr_t)entries[i].data - offset;
            f32 scale = entries->scale;
            LightsN* lights;

            _texture_z_light_fog_prim(game->state.gfxCtx);
            _texture_z_light_fog_prim_xlu(game->state.gfxCtx);

            OPEN_DISPS(game->state.gfxCtx);

            gSPSegment(POLY_OPA_DISP++, 6, segment);
            gSPSegment(POLY_XLU_DISP++, 6, segment);
            SegmentBaseAddress[6] = segment - K0BASE;

            lights = Global_light_read(&game->glight,
                                       game->state.gfxCtx);
            LightsN_list_check(lights, game->glight.list, &pos);
            LightsN_disp(lights, game->state.gfxCtx);

            Matrix_translate(pos.x, pos.y, pos.z, 0);
            Matrix_scale(scale, scale, scale, 1);

            gSPMatrix(POLY_OPA_DISP++,
                      _Matrix_to_Mtx_new(game->state.gfxCtx),
                      G_MTX_MODELVIEW | G_MTX_LOAD | G_MTX_NOPUSH);
            gSPMatrix(POLY_XLU_DISP++,
                      _Matrix_to_Mtx_new(game->state.gfxCtx),
                      G_MTX_MODELVIEW | G_MTX_LOAD | G_MTX_NOPUSH);

            gSPDisplayList(POLY_OPA_DISP++,
                           D_80A7A3A0_jp[index]);
            gSPDisplayList(POLY_XLU_DISP++,
                           D_80A7A420_jp[index]);

            CLOSE_DISPS(game->state.gfxCtx);
        }
    }
}

// Waiting display state: restore the original scale.
void func_80A79F5C_jp(UmbrellaEntry* entry) {
    entry->scale = 0.01f;
}

/* GameCube aShopUmbrella_ProcDelete */
void func_80A79F70_jp(UmbrellaEntry* entry) {
    entry->scale -= 0.001f;

    if (entry->scale <= 0.0f) {
        entry->state = 2;
        mCoBG_CrossOffMoveBg(entry->moveBg);
    }
}

// Removed display state: hide the umbrella.
void func_80A79FC8_jp(UmbrellaEntry* entry) {
    entry->scale = 0.0f;
}

void Shop_Umbrella_Actor_move(Actor* thisx, Game_Play* play) {
    Shop_Umbrella* shop = (Shop_Umbrella*)thisx;
    UmbrellaEntry* entry = shop->entries;
    s32 count = shop->count;
    s32 i;
    if (entry != NULL) {
        for (i = 0; i < count; i++, entry++) {
            if (entry->state >= 0 && entry->state < 3) D_80A7A4D8_jp[entry->state](entry);
        }
    }
}

void aShopUmbrella_UmbrellaDmaAgain(void) {
    if (common_data.clip.unk_0B4 != NULL) {
        Shop_Umbrella* shop = (Shop_Umbrella*)common_data.clip.unk_0B4->actor;
        if (shop != NULL) {
            s32 count = shop->count;
            UmbrellaEntry* entries = shop->entries;
            s32 i;
            for (i = 0; i < count; i++) {
                void* dest = entries[i].data;
                RomOffset rom = func_80A797BC_jp(entries->umbrellaIdx);
                s32 size = func_80A797E8_jp(entries->umbrellaIdx);
                DmaMgr_RequestSyncDebug(dest, rom, size, "../ac_shop_umbrella.c", 778);
            }
        }
    }
}

void aShopUmbrella_DeleteUmbrella(s32 ux, s32 uz) {
    s32 x = ux & 0xF;
    s32 z = uz & 0xF;
    if (common_data.clip.unk_0B4 != NULL) {
        Actor* actor = common_data.clip.unk_0B4->actor;
        if (actor != NULL) {
            Shop_Umbrella* shop = (Shop_Umbrella*)actor;
            s32 count = shop->count;
            UmbrellaEntry* entry = shop->entries;
            s32 i;
            for (i = 0; i < count; i++) {
                if (x == entry[i].unitX && z == entry[i].unitZ) {
                    entry[i].state = 1;
                }
            }
        }
    }
}
