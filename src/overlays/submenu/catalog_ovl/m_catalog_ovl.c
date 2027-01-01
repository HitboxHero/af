#include "m_rcp.h"
#include "overlays/submenu/tag_ovl/m_tag_ovl.h"
#include "overlays/submenu/hand_ovl/m_hand_ovl.h"
#include "global.h"
#include "game.h"
#include "m_submenu.h"
#include "overlays/submenu/submenu_ovl/m_submenu_ovl.h"
#include "overlays/actors/ovl_My_Room/ac_my_room.h"
#include "ovlmgr.h"
#include "zurumode.h"
#include "m_std_dma.h"
#include "PreRender.h"
#include "sys_matrix.h"
#include "sys_math.h"
#include "m_lib.h"

#define mCL_set_dl func_808A917C_jp
#define mCL_catalog_ovl_init func_808A93A8_jp
#define mCL_carpet_init func_808A694C_jp
#define mCL_wall_init func_808A6854_jp
#define mCL_catalog_ovl_move func_808A7118_jp
#define mCL_SetKankyoMapping func_808A75AC_jp
#define mCL_paper_draw func_808A7B68_jp
#define mCL_DrawRegistModel func_808A7710_jp
#define mCL_DrawSkelShape func_808A77B4_jp
#define mCL_DrawUniqueShape func_808A7814_jp
/* Native preview layout, distinct from later GameCube's larger buffers. */
#include "m_catalog_ovl.h"


typedef struct_8085E9B0_unk_10088 Menu;

extern u32 func_800C0194_jp(u16);
extern s32 func_800C0490_jp(u16, s32, s32, Game*);
extern u8 D_182A000[], D_17A1000[];
extern xyz_t D_808AF920_jp, D_808AF92C_jp;
extern void (*D_808AF90C_jp[])(Submenu*, Menu*);

extern Gfx* D_808AE880_jp[];
extern Gfx* D_808AE980_jp[];
extern Gfx D_C0011F8[];

typedef char CatalogPage_size_check[(sizeof(CatalogPage) == 0x3C6) ? 1 : -1];
typedef char CatalogOverlay_render_offset[(offsetof(CatalogOverlay, render) == 0x30C0) ? 1 : -1];
typedef char CatalogOverlay_pages_offset[(offsetof(CatalogOverlay, pages) == 0xEC8) ? 1 : -1];
typedef char CatalogOverlay_counter_offset[(offsetof(CatalogOverlay, counter) == 0x311A) ? 1 : -1];
typedef char CatalogOverlay_size_check[(sizeof(CatalogOverlay) == 0x3120) ? 1 : -1];


typedef struct CatalogProgram {
    RomOffset vromStart;
    RomOffset vromEnd;
    void* vramStart;
    void* vramEnd;
} CatalogProgram;

extern CatalogProgram D_808A9888_jp[947];
extern uintptr_t D_808AD3B8_jp[947];

typedef char CatalogItem_size_check[(sizeof(CatalogItem) == 0x760) ? 1 : -1];
typedef char CatalogItem_profile_offset[(offsetof(CatalogItem, profile) == 0x748) ? 1 : -1];
typedef char CatalogItem_posY_offset[(offsetof(CatalogItem, posY) == 0x75C) ? 1 : -1];
typedef char CatalogOverlay_pointer_offset[(offsetof(struct_8085E9B0, catalog) == 0x10720) ? 1 : -1];

void mCL_catalog_ovl_move(Submenu*);
void func_808A9298_jp(Submenu*, struct Game_Play*);
void mCL_set_dl(Submenu*, struct_8085E9B0_unk_10088*, struct Game_Play*);


/* Resolve native furniture object DMA range. */
void func_808A6100_jp(FurnitureActorProfile* profile, RomOffset* start, s32* size, s32* offset) {
    RomOffset vromStart = profile->objectRomStart;
    RomOffset vromEnd = profile->objectRomEnd;
    if (vromStart != 0 && vromEnd != 0) {
        *start = vromStart;
        *size = (uintptr_t)profile->objectSegmentEnd - (uintptr_t)profile->objectSegmentStart;
        *offset = 0;
    } else {
        *start = 0;
        *size = 0;
        *offset = 0;
    }
}

/* GameCube mCL_dma_furniture_program; native loads a ROM overlay. */
void func_808A6148_jp(CatalogItem* item) {
    CatalogProgram* program = &D_808A9888_jp[item->itemIndex];
    ovlmgr_Load(program->vromStart, program->vromEnd, program->vramStart, program->vramEnd, item->programBank);
    item->profile = (FurnitureActorProfile*)((uintptr_t)item->programBank + D_808AD3B8_jp[item->itemIndex] - (uintptr_t)program->vramStart);
}

/* GameCube mCL_dma_furniture_bank; native supports DMA or an item callback. */
void func_808A61C8_jp(CatalogItem* item, u16 itemNo) {
    FurnitureActorProfile* profile = item->profile;
    RomOffset rom;
    s32 size;
    func_808A6100_jp(profile, &rom, &size, &item->segmentOffset);
    if (rom != 0) {
        DmaMgr_RequestSyncDebug(item->objectBank, rom, size, "../m_catalog_ovl.c", 0x193);
    } else if (profile->furnitureActorFunctions != NULL && profile->furnitureActorFunctions->furnitureDma != NULL) {
        profile->furnitureActorFunctions->furnitureDma(itemNo, item->objectBank);
        if (itemNo >= 0x15B0 && itemNo < 0x17AC) {
            item->segmentOffset = 0;
        }
    }
}

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/submenu/catalog_ovl/m_catalog_ovl/func_808A627C_jp.s")

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/submenu/catalog_ovl/m_catalog_ovl/func_808A6730_jp.s")

/* The native wall and carpet indices narrow before their DMA offset is computed. */
void mCL_wall_init(CatalogItem* item, u16 itemNo) {
    s32 index = (u16)(itemNo - 0x2700);

    item->drawType = 2;
    item->profile = NULL;
    item->itemIndex = index;
    item->posY = -90.0f;
    item->scale = 0.5f;
    item->segmentOffset = index * 0x1020;

    DmaMgr_RequestSyncDebug(
        item->objectBank,
        (uintptr_t)D_182A000 + item->segmentOffset,
        0x1020, "../m_catalog_ovl.c", 0x2B8);

    if (func_800C0490_jp(itemNo, 4, 0, NULL) ||
        func_800C0490_jp(itemNo, 4, 1, NULL) ||
        func_800C0490_jp(itemNo, 4, 2, NULL)) {
        item->price = func_800C0194_jp(itemNo);
    } else {
        item->price = 0;
    }
}

void mCL_carpet_init(CatalogItem* item, u16 itemNo) {
    s32 index = (u16)(itemNo - 0x2600);

    item->drawType = 3;
    item->profile = NULL;
    item->itemIndex = index;
    item->posY = -90.0f;
    item->scale = 0.5f;
    item->segmentOffset = index * 0x2020;

    DmaMgr_RequestSyncDebug(
        item->objectBank,
        (uintptr_t)D_17A1000 + item->segmentOffset,
        0x2020, "../m_catalog_ovl.c", 0x2DF);

    if (func_800C0490_jp(itemNo, 3, 0, NULL) ||
        func_800C0490_jp(itemNo, 3, 1, NULL) ||
        func_800C0490_jp(itemNo, 3, 2, NULL)) {
        item->price = func_800C0194_jp(itemNo);
    } else {
        item->price = 0;
    }
}

/* GameCube mCL_music_init; original N64 timer is 30. */
void func_808A6A44_jp(CatalogItem* item, u16 itemNo) {
    item->profile = NULL;
    item->drawType = 4;
    item->price = 0;
    item->timer = 30;
    item->scale = 0.55f;
    item->posY = -90.0f;
    item->itemIndex = itemNo - 0x2A00;
}

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/submenu/catalog_ovl/m_catalog_ovl/func_808A6A8C_jp.s")

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/submenu/catalog_ovl/m_catalog_ovl/func_808A6C54_jp.s")

/* GameCube mCL_move_Move */
void func_808A6E88_jp(Submenu* submenu, struct_mSM_move_Move_arg1* menuInfo) {
    submenu->unk_2C->moveMove(submenu, menuInfo);
}

void func_808A6A8C_jp(Submenu*, s32);
void func_808A6C54_jp(CatalogOverlay*);

void func_808A6EB8_jp(Submenu* submenu, Menu* menu) {
    CatalogOverlay* catalog = submenu->unk_2C->catalog;
    s32 i;

    if (*(s32*)menu->unk_2C == 0) {
        *(s32*)menu->unk_2C = 1;

        submenu->unk_2C->tag->changeTag(
            submenu, 14, 0, 0.0f, 0.0f, 0);
    } else if (catalog->pageTimer != 0) {
        catalog->pageTimer--;

        menu->unk_1C =
            sinf_table(catalog->pageTimer * 0.1570796371f)
            * 100.0f;

        if (catalog->pageTimer == 10) {
            u8* order = catalog->pageOrder;

            for (i = 0; i < 9; i++, order++) {
                if (catalog->pageNo == *order) {
                    break;
                }
            }

            for (; i > 0; i--) {
                *order = order[-1];
                order--;
            }

            catalog->pageOrder[0] = catalog->pageNo;
        } else if (catalog->pageTimer == 0) {
            menu->unk_1C = 0.0f;
            submenu->unk_2C->hand->setHand(submenu);
        }

        func_808A6C54_jp(catalog);
    } else {
        submenu->unk_2C->unk_10670.tagMove(submenu, menu);

        if (catalog->changed != 0) {
            TagInfo* tag = &submenu->unk_2C->tag->tags[0];

            catalog->pages[catalog->pageOrder[0]].selectedRow =
                tag->row;

            func_808A6A8C_jp(submenu, catalog->pageOrder[0]);
            catalog->changed = 0;
        } else if (catalog->pageTimer == 20) {
            func_808A6A8C_jp(submenu, catalog->pageNo);
        } else {
            func_808A6C54_jp(catalog);
        }
    }
}

/* GameCube mCL_move_End */
void func_808A70E8_jp(Submenu* submenu, struct_mSM_return_func_arg1* menuInfo) {
    submenu->unk_2C->moveEnd(submenu, menuInfo);
}

/* Native selection alpha uses a symmetric 30-tick period. */
void mCL_catalog_ovl_move(Submenu* submenu) {
    Menu* menu = &submenu->unk_2C->unk_10088[20];
    CatalogOverlay* catalog = submenu->unk_2C->catalog;

    menu->unk_0C(submenu);
    D_808AF90C_jp[menu->procStatus](submenu, menu);

    catalog->counter = (catalog->counter + 1) % 30;

    if (catalog->counter < 15) {
        catalog->alpha =
            (s32)(((f32)catalog->counter * 255.0f) / 15.0f);
    } else {
        catalog->alpha =
            (s32)(((f32)(30 - catalog->counter) * 255.0f) / 15.0f);
    }
}

/* GameCube mCL_LoadTexturePal; original N64 behavior. */
void func_808A7250_jp(FurnitureActorProfile* profile, Game_Play* play) {
    OPEN_DISPS(play->state.gfxCtx);

    if (profile->unk10 != NULL ||
        profile->unk14 != NULL ||
        profile->unk28 != NULL) {
        if (profile->unk20 != NULL) {
            gDPLoadTextureBlockS(
                POLY_OPA_DISP++, profile->unk20,
                G_IM_FMT_I, G_IM_SIZ_8b, 64, 64, 0,
                G_TX_MIRROR | G_TX_WRAP,
                G_TX_MIRROR | G_TX_WRAP,
                7, 7, G_TX_NOLOD, G_TX_NOLOD);
        }

        if (profile->unk24 != NULL) {
            gDPLoadTLUT_pal16(POLY_OPA_DISP++, 15, profile->unk24);
        }
    }

    if (profile->unk18 != NULL ||
        profile->unk1C != NULL ||
        profile->unk28 != NULL) {
        if (profile->unk20 != NULL) {
            gDPLoadTextureBlockS(
                POLY_XLU_DISP++, profile->unk20,
                G_IM_FMT_I, G_IM_SIZ_8b, 64, 64, 0,
                G_TX_MIRROR | G_TX_WRAP,
                G_TX_MIRROR | G_TX_WRAP,
                7, 7, G_TX_NOLOD, G_TX_NOLOD);
        }

        if (profile->unk24 != NULL) {
            gDPLoadTLUT_pal16(POLY_XLU_DISP++, 15, profile->unk24);
        }
    }

    CLOSE_DISPS(play->state.gfxCtx);
}

void mCL_SetKankyoMapping(FurnitureActorProfile* profile,
                     Game_Play* play) {
    xyz_t eye;

    eye.x = 0.0f;
    eye.y = sin_s(0x900) * 330.0f + 25.0f;
    eye.z = cos_s(0x900) * 330.0f;

    if ((u8)profile->unk3B == 1) {
        HiliteReflect_init(
            &D_808AF92C_jp, &eye, &D_808AF920_jp,
            play->state.gfxCtx);
    } else if ((u8)profile->unk3B == 2) {
        HiliteReflect_xlu_init(
            &D_808AF92C_jp, &eye, &D_808AF920_jp,
            play->state.gfxCtx);
    }
}

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/submenu/catalog_ovl/m_catalog_ovl/func_808A7670_jp.s")

void mCL_DrawRegistModel(FurnitureActorProfile* profile,
                      Game_Play* play) {
    GraphicsContext* gfx = play->state.gfxCtx;

    if (profile->unk10 != NULL) {
        gSPDisplayList(gfx->polyOpa.p++, profile->unk10);
    }

    if (profile->unk14 != NULL) {
        gSPDisplayList(gfx->polyOpa.p++, profile->unk14);
    }

    if (profile->unk18 != NULL) {
        gSPDisplayList(gfx->polyXlu.p++, profile->unk18);
    }

    if (profile->unk1C != NULL) {
        gSPDisplayList(gfx->polyXlu.p++, profile->unk1C);
    }
}

void mCL_DrawSkelShape(CatalogItem* item,
                      FurnitureActorProfile* profile,
                      Game_Play* play) {
    FurnitureActor* actor = (FurnitureActor*)item;

    if (profile->unk28 != NULL) {
        s32 frame = play->state.frameCounter & 1;
        SkeletonInfoR* keyframe = &actor->skeletonInfo;
        Mtx* matrix = actor->matrix[frame];
        cKF_Si3_draw_R_SV(
            play,
            keyframe,
            matrix,
            NULL, NULL, NULL);
    }
}

void mCL_DrawUniqueShape(CatalogItem* item,
                      FurnitureActorProfile* profile,
                      Game_Play* play) {
    if (profile->furnitureActorFunctions != NULL &&
        profile->furnitureActorFunctions->furnitureDraw != NULL) {
        OPEN_DISPS(play->state.gfxCtx);

        gSPMatrix(
            POLY_OPA_DISP++,
            _Matrix_to_Mtx_new(play->state.gfxCtx),
            G_MTX_NOPUSH | G_MTX_LOAD | G_MTX_MODELVIEW);

        gSPMatrix(
            POLY_XLU_DISP++,
            _Matrix_to_Mtx_new(play->state.gfxCtx),
            G_MTX_NOPUSH | G_MTX_LOAD | G_MTX_MODELVIEW);

        CLOSE_DISPS(play->state.gfxCtx);
        profile->furnitureActorFunctions->furnitureDraw(
            (FurnitureActor*)item, NULL, play,
            item->objectBank);
    }
}

extern Ambient D_808AF938_jp;
extern Light D_808AF940_jp;

void func_808A7670_jp(CatalogItem*, FurnitureActorProfile*,
                      Game_Play*);

void func_808A78E0_jp(CatalogItem* item, Game_Play* play) {
    FurnitureActorProfile* profile = item->profile;
    GraphicsContext* gfx = play->state.gfxCtx;
    Gfx* branch;
    Gfx* xlu;

    OPEN_DISPS(gfx);

    branch = POLY_XLU_DISP++;
    xlu = POLY_XLU_DISP;

    _texture_z_light_fog_prim(play->state.gfxCtx);
    _texture_z_light_fog_prim_xlu(play->state.gfxCtx);

    SegmentBaseAddress[6] =
        (uintptr_t)item->objectBank -
        item->segmentOffset - K0BASE;

    gSPSegment(POLY_OPA_DISP++, 6,
               (uintptr_t)item->objectBank -
                   item->segmentOffset);

    gSPNumLights(POLY_OPA_DISP++, 1);
    gSPLight(POLY_OPA_DISP++, &D_808AF940_jp, 1);
    gSPLight(POLY_OPA_DISP++, &D_808AF938_jp, 2);

    gSPNumLights(POLY_XLU_DISP++, 1);
    gSPLight(POLY_XLU_DISP++, &D_808AF940_jp, 1);
    gSPLight(POLY_XLU_DISP++, &D_808AF938_jp, 2);

    func_808A7250_jp(profile, play);
    mCL_SetKankyoMapping(profile, play);

    Matrix_RotateY(
        (s16)(item->rotationY *
              0.01745329238f * 10430.37793f),
        0);

    Matrix_scale(item->scale, item->scale,
                 item->scale, 1);

    Matrix_translate(item->position.x,
                     item->position.y,
                     item->position.z, 1);

    Matrix_scale(profile->scale, profile->scale,
                 profile->scale, 1);

    gSPMatrix(
        POLY_OPA_DISP++,
        _Matrix_to_Mtx_new(play->state.gfxCtx),
        G_MTX_NOPUSH | G_MTX_LOAD | G_MTX_MODELVIEW);

    func_808A7670_jp(item, profile, play);
    mCL_DrawRegistModel(profile, play);
    mCL_DrawSkelShape(item, profile, play);
    mCL_DrawUniqueShape(item, profile, play);

    gSPEndDisplayList(POLY_XLU_DISP++);
    gSPBranchList(branch, POLY_XLU_DISP);
    gSPDisplayList(POLY_OPA_DISP++, xlu);

    CLOSE_DISPS(play->state.gfxCtx);
}

void mCL_paper_draw(CatalogItem* item, Menu* menu,
                      GraphicsContext* gfx) {
    OPEN_POLY_OPA_DISP(gfx);

    gSPSegment(__polyOpa++, 0xC,
               (uintptr_t)item->objectBank -
                   item->segmentOffset);

    gSPDisplayList(__polyOpa++,
                   D_808AE880_jp[item->itemIndex]);

    if (D_808AE980_jp[item->itemIndex] != NULL) {
        gSPSegment(__polyOpa++, 0xC, menu->resources);
        gSPDisplayList(__polyOpa++, D_C0011F8);

        gSPSegment(__polyOpa++, 0xC,
                   (uintptr_t)item->objectBank -
                       item->segmentOffset);

        gSPDisplayList(__polyOpa++,
                       D_808AE980_jp[item->itemIndex]);
    }

    CLOSE_POLY_OPA_DISP(gfx);
}

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/submenu/catalog_ovl/m_catalog_ovl/func_808A7C4C_jp.s")

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/submenu/catalog_ovl/m_catalog_ovl/func_808A7D58_jp.s")

extern Gfx D_C001260[];

void func_808A7EAC_jp(
    CatalogItem* item, Menu* menu UNUSED, GraphicsContext* gfx) {
    OPEN_POLY_OPA_DISP(gfx);

    Matrix_RotateZ(
        (s16)(cos_s(item->timer * 1092) * 4096.0f),
        1);

    gSPMatrix(
        __polyOpa++,
        _Matrix_to_Mtx_new(gfx),
        G_MTX_NOPUSH | G_MTX_LOAD | G_MTX_MODELVIEW);

    gSPDisplayList(__polyOpa++, D_C001260);

    CLOSE_POLY_OPA_DISP(gfx);
}

/* GameCube mCL_item_draw; original N64 behavior. */
extern Gfx D_C0011C0[];
extern void (*D_808AF950_jp[])(CatalogItem*, Menu*, GraphicsContext*);
void func_808A78E0_jp(CatalogItem*, Game_Play*);

void func_808A7F84_jp(
    Submenu* submenu, Menu* menu, Game_Play* play,
    GraphicsContext* gfx, CatalogItem* item, f32 x, f32 y) {
    CatalogOverlay* catalog = submenu->unk_2C->catalog;

    if (item->drawType == 0) {
        s32 posX;
        s32 posY = item->posY - y;

        Matrix_push();

        OPEN_DISPS(gfx);
        gDPPipeSync(POLY_OPA_DISP++);
        CLOSE_DISPS(gfx);

        posX = (s32)x + 17;
        submenu->unk_2C->cbufCopy(
            gfx, &catalog->render, posX, posY, 0);
        submenu->unk_2C->setDrawMode(
            gfx, &catalog->render, 330.0f, 25.0f, 0x900);

        func_808A78E0_jp(item, play);

        submenu->unk_2C->setupView(submenu, gfx, 0);
        submenu->unk_2C->cbufCopy(
            gfx, &catalog->render, posX, posY, 1);

        Matrix_pull();
    } else if (item->drawType != 5) {
        Matrix_scale(16.0f, 16.0f, 1.0f, 0);
        Matrix_translate(
            x + -140.0f + 58.0f + item->position.x,
            y + 96.0f + item->posY,
            0.0f, 1);
        Matrix_scale(item->scale, item->scale, 1.0f, 1);

        OPEN_POLY_OPA_DISP(gfx);

        gSPSegment(__polyOpa++, 12, menu->resources);
        gSPMatrix(__polyOpa++,
                  _Matrix_to_Mtx_new(play->state.gfxCtx),
                  G_MTX_NOPUSH | G_MTX_LOAD | G_MTX_MODELVIEW);
        gSPDisplayList(__polyOpa++, D_C0011C0);

        CLOSE_POLY_OPA_DISP(gfx);

        D_808AF950_jp[item->drawType](item, menu, gfx);
    }
}

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/submenu/catalog_ovl/m_catalog_ovl/func_808A8218_jp.s")

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/submenu/catalog_ovl/m_catalog_ovl/func_808A835C_jp.s")

typedef struct CatalogWindowData {
    u16* palette;
    u8* texture;
    Gfx* window;
    Gfx* picture;
} CatalogWindowData;

extern CatalogWindowData D_808AF7EC_jp[9];
extern Gfx D_C003EF0[], D_C001AD0[], D_C001B28[], D_C003F20[], D_C000640[];

/* GameCube mCL_set_wchange_dl; native tab bank and 10-tick threshold. */
void func_808A8DFC_jp(Submenu* submenu, Menu* menu, GraphicsContext* gfx) {
    CatalogOverlay* catalog = submenu->unk_2C->catalog;
    CatalogWindowData* win;
    s32 i;

    Matrix_scale(16.0f, 16.0f, 1.0f, MTXMODE_NEW);
    Matrix_translate(menu->unk_18, -menu->unk_1C, 140.0f, MTXMODE_APPLY);
    OPEN_POLY_OPA_DISP(gfx);
    gSPSegment(__polyOpa++, 12, menu->resources);
    gSPMatrix(__polyOpa++, _Matrix_to_Mtx_new(gfx), G_MTX_NOPUSH | G_MTX_LOAD | G_MTX_MODELVIEW);
    gSPDisplayList(__polyOpa++, D_C003EF0);
    gDPSetCycleType(__polyOpa++, G_CYC_1CYCLE);
    gDPSetTextureLUT(__polyOpa++, G_TT_NONE);

    win = D_808AF7EC_jp;
    gSPDisplayList(__polyOpa++, D_C001AD0);
    gDPSetPrimColor(__polyOpa++, 0, 255, 0, 0, 0, 255);
    gDPSetEnvColor(__polyOpa++, 50, 50, 125, 255);
    for (i = 0; i < 9; i++, win++) {
        if (i != catalog->pageNo) {
            gSPDisplayList(__polyOpa++, win->window);
        }
    }

    win = D_808AF7EC_jp;
    gSPDisplayList(__polyOpa++, D_C001B28);
    gDPSetPrimColor(__polyOpa++, 0, 255, 145, 145, 205, 255);
    for (i = 0; i < 9; i++, win++) {
        if (i != catalog->pageNo) {
            gSPDisplayList(__polyOpa++, win->picture);
        }
    }

    Matrix_translate(0.0f, menu->unk_1C * 2.0f, 0.0f, MTXMODE_APPLY);
    gSPMatrix(__polyOpa++, _Matrix_to_Mtx_new(gfx), G_MTX_NOPUSH | G_MTX_LOAD | G_MTX_MODELVIEW);

    win = &D_808AF7EC_jp[catalog->pageNo];
    gSPDisplayList(__polyOpa++, D_C001AD0);
    gDPSetPrimColor(__polyOpa++, 0, 255, 0, 20, 110, 255);
    gDPSetEnvColor(__polyOpa++, 50, 50, 255, 255);
    gSPDisplayList(__polyOpa++, win->window);
    gSPDisplayList(__polyOpa++, D_C001B28);
    gDPSetPrimColor(__polyOpa++, 0, 255, 255, 255, 255, 255);
    gSPDisplayList(__polyOpa++, win->picture);
    if (catalog->pageTimer < 10) {
        gSPDisplayList(__polyOpa++, D_C003F20);
        gSPDisplayList(__polyOpa++, D_C000640);
    }

    CLOSE_POLY_OPA_DISP(gfx);
}

extern void func_808A835C_jp(Submenu*, Menu*, Game_Play*, GraphicsContext*, s32, s32);
extern void func_808A8DFC_jp(Submenu*, Menu*, GraphicsContext*);

// mCL_set_dl
void mCL_set_dl(Submenu* submenu, Menu* menu, Game_Play* play) {
    CatalogOverlay* catalog = submenu->unk_2C->catalog;
    u8* pageOrder = catalog->pageOrder + 8;
    GraphicsContext* gfx = play->state.gfxCtx;
    s32 flag;
    s32 i;
    for (i = 8; i >= 0; i--) {
        if (i == 0 || *pageOrder == catalog->pageNo ||
            (catalog->pageTimer != 0 && i == 1 && pageOrder[-1] == catalog->pageNo)) {
            flag = TRUE;
        } else {
            flag = FALSE;
        }
        func_808A835C_jp(submenu, menu, play, gfx, *pageOrder, flag);
        pageOrder--;
    }
    func_808A8DFC_jp(submenu, menu, gfx);
    submenu->unk_2C->unk_10670.unk_14(submenu, play, SUBMENU_PROGRAM_CATALOG);
}

/* GameCube mCL_catalog_ovl_draw */
void func_808A9298_jp(Submenu* submenu, struct Game_Play* play) {
    struct_8085E9B0_unk_10088* menu = &submenu->unk_2C->unk_10088[SUBMENU_PROGRAM_CATALOG];
    menu->unk_10(submenu, play);
    mCL_set_dl(submenu, menu, play);
}

void mCL_catalog_ovl_set_proc(Submenu* submenu) {
    struct_8085E9B0_unk_10670* control = &submenu->unk_2C->unk_10670;
    control->unk_00 = mCL_catalog_ovl_move;
    control->unk_04 = func_808A9298_jp;
}

/* GameCube mCL_check_item_collect_bit; native also has debug collection shortcut. */
s32 func_808A931C_jp(u32* bits, s32 index) {
    if (zurumode_flag >= 2 && zurumode_flag != 0 && (CONTROLLER2(gamePT)->cur.button & A_BUTTON) == A_BUTTON) {
        bits[index >> 5] |= 1U << (index & 31);
    }
    if (bits[index >> 5] & (1U << (index & 31))) {
        return TRUE;
    }
    return FALSE;
}

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/submenu/catalog_ovl/m_catalog_ovl/func_808A93A8_jp.s")

extern struct_func_8085D43C_jp_arg2 D_808AF990_jp;
extern CatalogOverlay B_808AFA10_jp;
extern void mCL_catalog_ovl_init(Submenu*);
void mCL_catalog_ovl_construct(Submenu* submenu) {
    struct_8085E9B0* overlay = submenu->unk_2C;
    if (overlay->catalog == NULL) {
        u8* object;
        u8* program;
        s32 i;
        submenu->unk_2C->unk_106CC(submenu, &overlay->unk_10088[SUBMENU_PROGRAM_CATALOG].resources, &D_808AF990_jp);
        overlay->catalog = &B_808AFA10_jp;
        PreRender_init(&overlay->catalog->render);
        PreRender_setup_savebuf(&overlay->catalog->render, 128, 128,
            overlay->unk_00000, overlay->unk_00000 + 0x8000, NULL);
        overlay->catalog->itemDataIndex = 0;
        object = overlay->unk_10000.unk_00;
        program = submenu->linkedAllocEnd;
        for (i = 0; i < 2; i++) {
            overlay->catalog->itemData[i].programBank = program;
            program += 0x2000;
            overlay->catalog->itemData[i].objectBank = object;
            object += 0x2400;
        }
        overlay->unk_10000.unk_00 = object;
        submenu->linkedAllocEnd = program;
    }
    mCL_catalog_ovl_init(submenu);
    mCL_catalog_ovl_set_proc(submenu);
}

/* Native catalog state is statically allocated, not freed. */
void mCL_catalog_ovl_destruct(Submenu* submenu) {
    submenu->unk_2C->catalog = NULL;
}
