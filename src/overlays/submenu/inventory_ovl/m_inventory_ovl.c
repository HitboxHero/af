#define mIV_set_money func_808802A8_jp
#include "6B3DC0.h"
#include "global.h"
#include "m_inventory_ovl.h"
#include "m_submenu.h"
#include "m_bgm.h"
#include "audio.h"
#include "sys_matrix.h"
#include "overlays/submenu/submenu_ovl/m_submenu_ovl.h"
#include "overlays/submenu/hand_ovl/m_hand_ovl.h"
#include "overlays/submenu/tag_ovl/m_tag_ovl.h"

#include "m_rcp.h"
#include "m_lib.h"
extern s32 D_808811B0_jp[];
extern u8* func_800B22A4_jp(s32);
extern u8* func_800B22D0_jp(s32);
extern u8* func_800B22FC_jp(s32);
extern u8* func_800B2350_jp(s32);
extern u8* func_800B1AE0_jp(Game_Play*);
extern u8* func_800B1BB8_jp(Game_Play*);
extern void func_8087E518_jp(Submenu*, Game_Play*);
extern void func_8087E628_jp(Submenu*, Game_Play*);

#define mIV_pl_check_anm_change func_8087DE34_jp
#define mIV_pl_shadow_draw func_8087EE2C_jp
extern Gfx D_4005540[];


extern u16 tol_hata_e_pal[];
extern Gfx D_6003420[];

typedef char Inventory_item_matrix_offset[(offsetof(InventoryOverlay, itemMtx) == 0x2E8) ? 1 : -1];
typedef char Inventory_render_offset[(offsetof(InventoryOverlay, render) == 0x368) ? 1 : -1];
typedef char Inventory_money_offset[(offsetof(InventoryOverlay, displayMoney) == 0x3BC) ? 1 : -1];
void func_808808A0_jp(Submenu*, struct_8085E9B0_unk_10088*, Game_Play*);
void func_8088068C_jp(Submenu*, struct_8085E9B0_unk_10088*, Game_Play*, s32);
s32 func_80880444_jp(u8*, s32, u8);

typedef char Inventory_size_check[(sizeof(InventoryOverlay) == 0x5E0) ? 1 : -1];
typedef char Inventory_item_keyframe_offset[(offsetof(InventoryOverlay, itemKeyframe) == 0x224) ? 1 : -1];
typedef char Inventory_page_order_offset[(offsetof(InventoryOverlay, pageOrder) == 0x3EE) ? 1 : -1];
typedef char Inventory_effects_offset[(offsetof(InventoryOverlay, effects) == 0x3F8) ? 1 : -1];
typedef char Inventory_callback_offset[(offsetof(InventoryOverlay, setCollectItemNo) == 0x5D8) ? 1 : -1];
typedef char Private_equipment_offset[(offsetof(PrivateInfo, equipment) == 0x3EC) ? 1 : -1];
void func_8087F58C_jp(Submenu* submenu);
void func_80880BB0_jp(Submenu* submenu, struct Game_Play* play);
void func_80880AE4_jp(Submenu* submenu, struct_8085E9B0_unk_10088* menu, struct Game_Play* play);

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/submenu/inventory_ovl/m_inventory_ovl/func_8087D480_jp.s")

/* GameCube mIV_get_player_item_anime_id; original N64 equipment IDs. */
s16 func_8087D51C_jp(void) {
    u16 item = common_data.privateInfo->equipment;
    s16 result;
    if (item == 0x2200) {
        result = 1;
    } else if (item == 0x2201) {
        result = 0;
    } else if (item == 0x2203) {
        result = 3;
    } else if (item >= 0x2204 && item < 0x2224) {
        result = 2;
    } else if (item == 0x2202) {
        result = 4;
    } else {
        result = 5;
    }
    return result;
}

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/submenu/inventory_ovl/m_inventory_ovl/func_8087D5A4_jp.s")

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/submenu/inventory_ovl/m_inventory_ovl/func_8087DAA0_jp.s")

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/submenu/inventory_ovl/m_inventory_ovl/func_8087DC14_jp.s")

extern void func_8087D5A4_jp(Submenu*, ObjectExchangeBank*, f32);

void mIV_pl_check_anm_change(Submenu* submenu) {
    struct_8085E9B0_unk_10000* segment = &submenu->unk_2C->unk_10000;
    f32 morph;
    if (segment->changePlayerMainAnimeIdx != segment->playerMainAnimeIdx) {
        Game_Play* play = (Game_Play*)gamePT;
        if (segment->changePlayerMainAnimeIdx == 3) {
            morph = 6.0f;
        } else if (segment->changePlayerMainAnimeIdx == 2) {
            morph = -5.0f;
        } else if (segment->changePlayerMainAnimeIdx == 1) {
            morph = -7.0f;
        } else if (segment->playerMainAnimeIdx == 2) {
            morph = -5.0f;
        } else if (segment->playerMainAnimeIdx == 3) {
            morph = -5.0f;
        } else {
            segment->playerItemAnimeIdx = func_8087D51C_jp();
            morph = -8.0f;
        }
        segment->playerMainAnimeIdx = segment->changePlayerMainAnimeIdx;
        func_8087D5A4_jp(submenu, &play->objectExchangeBank, morph);
    }
}

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/submenu/inventory_ovl/m_inventory_ovl/func_8087DF20_jp.s")

/* Native item skeleton rendering and graphics arena allocation. */
void func_8087E098_jp(Submenu* submenu, Game_Play* play) {
    SkeletonInfoR* keyframe = &submenu->unk_2C->inventory->itemKeyframe;
    Mtx* mtx = GRAPH_ALLOC_NO_ALIGN(play->state.gfxCtx, keyframe->skeleton->unk01 * sizeof(Mtx));
    if (mtx != NULL) {
        cKF_Si3_draw_R_SV(play, keyframe, mtx, NULL, NULL, NULL);
    }
}

void func_8087E108_jp(Submenu* submenu, Game_Play* play) {
    GraphicsContext* gfxCtx = play->state.gfxCtx;
    gSPDisplayList(gfxCtx->polyOpa.p++, tol_hata_e_pal);
}

/* GameCube mIV_pl_shape_item_draw_umbrella; original N64 behavior. */
typedef struct InventoryUmbrellaModels {
    Gfx* shaft;
    Gfx* canopy;
} InventoryUmbrellaModels;

extern InventoryUmbrellaModels D_8088139C_jp[];

void func_8087E138_jp(Submenu* submenu, Game_Play* play) {
    struct_8085E9B0_unk_10000* bank =
        &submenu->unk_2C->unk_10000;
    GraphicsContext* gfx = play->state.gfxCtx;
    s32 index = ((s16*)&bank->unk_20[0x18])[bank->unk_1C];
    InventoryUmbrellaModels* model;

    _texture_z_light_fog_prim_npc(gfx);

    OPEN_POLY_OPA_DISP(gfx);

    gSPLoadGeometryMode(
        __polyOpa++,
        G_ZBUFFER | G_SHADE | G_FOG |
        G_LIGHTING | G_SHADING_SMOOTH);

    Matrix_RotateY(-0x4000, 1);
    Matrix_translate(800.0f, 0.0f, 0.0f, 1);

    gSPMatrix(__polyOpa++, _Matrix_to_Mtx_new(gfx),
              G_MTX_NOPUSH | G_MTX_LOAD | G_MTX_MODELVIEW);

    model = &D_8088139C_jp[index];
    gSPDisplayList(__polyOpa++, model->shaft);

    Matrix_translate(4000.0f, 0.0f, 0.0f, 1);

    gSPMatrix(__polyOpa++, _Matrix_to_Mtx_new(gfx),
              G_MTX_NOPUSH | G_MTX_LOAD | G_MTX_MODELVIEW);
    gSPDisplayList(__polyOpa++, model->canopy);

    CLOSE_POLY_OPA_DISP(gfx);
}

/* GameCube mIV_pl_shape_item_draw_rod. */
extern Gfx D_C00F9E0[];
void func_8087E2AC_jp(Submenu* submenu, Game_Play* play) {
    SkeletonInfoR* keyframe =
        &submenu->unk_2C->inventory->itemKeyframe;

    Mtx* mtx = GRAPH_ALLOC_NO_ALIGN(
        play->state.gfxCtx,
        keyframe->skeleton->unk01 * sizeof(Mtx));

    if (mtx != NULL) {
        struct_8085E9B0_unk_10088* menu =
            &submenu->unk_2C->unk_10088[SUBMENU_PROGRAM_1];
        xyz_t pos;

        Matrix_Position_VecZ(1500.0f, &pos);

        cKF_Si3_draw_R_SV(
            play, keyframe, mtx, NULL, NULL, NULL);

        Matrix_put(&submenu->unk_2C->inventory->itemMtx);

        Matrix_translate(0.0f, 0.0f, 1500.0f, 1);
        Matrix_RotateZ(0x1139, 1);
        Matrix_RotateX(0x2E93, 1);
        Matrix_RotateY(0x38A1, 1);
        Matrix_translate(0.0f, -500.0f, 0.0f, 1);

        OPEN_DISPS(play->state.gfxCtx);

        SegmentBaseAddress[12] =
            (uintptr_t)menu->resources - K0BASE;

        gSPSegment(POLY_OPA_DISP++, 12, menu->resources);

        gSPMatrix(
            POLY_OPA_DISP++,
            _Matrix_to_Mtx_new(play->state.gfxCtx),
            G_MTX_NOPUSH | G_MTX_LOAD | G_MTX_MODELVIEW);

        gSPDisplayList(POLY_OPA_DISP++, D_C00F9E0);

        CLOSE_DISPS(play->state.gfxCtx);
    }
}

void func_8087E450_jp(Submenu* submenu, Game_Play* play) {
    GraphicsContext* gfxCtx = play->state.gfxCtx;
    gSPDisplayList(gfxCtx->polyOpa.p++, D_6003420);
}

/* GameCube mIV_pl_shape_after_draw; native joint indices. */
s32 func_8087E480_jp(Game_Play* play, SkeletonInfoR* skeleton, s32 joint, Gfx** dlist,
                   u8* bufferFlag, void* arg, s_xyz* rotation, xyz_t* translation) {
    Submenu* submenu = arg;
    if (joint == 20) {
        if (submenu->unk_2C->unk_10000.playerItemAnimeIdx != 5) {
            Matrix_get(&submenu->unk_2C->inventory->itemMtx);
        }
    } else if (joint == 16) {
        if (submenu->unk_2C->unk_10000.playerMainAnimeIdx == 3) {
            Matrix_get(&submenu->unk_2C->inventory->foodMtx);
        }
    }
    return TRUE;
}

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/submenu/inventory_ovl/m_inventory_ovl/func_8087E518_jp.s")

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/submenu/inventory_ovl/m_inventory_ovl/func_8087E628_jp.s")

/* GameCube mIV_pl_shape_draw, native N64 banks and texture segments. */
void func_8087E980_jp(Submenu* submenu, Game_Play* play) {
    struct_8085E9B0_unk_10000* segment = &submenu->unk_2C->unk_10000;
    SkeletonInfoR* kf = &submenu->unk_2C->inventory->playerMainKeyframe;
    GraphicsContext* gfx = play->state.gfxCtx;
    Mtx* mtx = GRAPH_ALLOC_NO_ALIGN(gfx, kf->skeleton->unk01 * sizeof(Mtx));
    u8* eye = NULL;
    u8* mouth = NULL;
    s32 anim = D_808811B0_jp[segment->playerMainAnimeIdx];
    u8* eyeAnim = func_800B22A4_jp(anim);
    u8* mouthAnim = func_800B22D0_jp(anim);

    if (mtx != NULL) {
        OPEN_DISPS(gfx);
        if (eyeAnim != NULL || mouthAnim != NULL) {
            FrameControl* frameCtrl = &kf->frameControl;
            f32 frame = frameCtrl->currentFrame;
            f32 max = frameCtrl->duration;
            if (1.0f <= frame && frame <= max) {
                SegmentBaseAddress[6] = (uintptr_t)*(void**)&segment->unk_20[4] - K0BASE;
                if (eyeAnim != NULL) {
                    eye = func_800B22FC_jp(((u8*)Lib_SegmentedToVirtual(eyeAnim))[(s32)(frame - 1.0f)]);
                }
                if (mouthAnim != NULL) {
                    s32 index = (s32)(frame - 1.0f);
                    mouth = func_800B2350_jp(((u8*)Lib_SegmentedToVirtual(mouthAnim))[index]);
                }
            }
        }
        if (eye == NULL) {
            eye = func_800B22FC_jp(0);
        }
        if (mouth == NULL) {
            mouth = func_800B2350_jp(0);
        }
        SegmentBaseAddress[6] = (uintptr_t)*(void**)&segment->unk_20[0] - K0BASE;
        gSPSegment(POLY_OPA_DISP++, 6, *(void**)&segment->unk_20[0]);
        Matrix_scale(0.01f, 0.01f, 0.01f, 0);
        gDPPipeSync(POLY_OPA_DISP++);
        gSPMatrix(POLY_OPA_DISP++, _Matrix_to_Mtx_new(gfx), G_MTX_NOPUSH | G_MTX_LOAD | G_MTX_MODELVIEW);
        _texture_z_light_fog_prim(gfx);
        gSPSegment(POLY_OPA_DISP++, 8, eye);
        gSPSegment(POLY_OPA_DISP++, 9, mouth);
        gSPSegment(POLY_OPA_DISP++, 10, func_800B1AE0_jp(play));
        gSPSegment(POLY_OPA_DISP++, 12, func_800B1BB8_jp(play));
        CLOSE_DISPS(gfx);
        cKF_Si3_draw_R_SV(play, kf, mtx, NULL, func_8087E480_jp, submenu);
        func_8087E518_jp(submenu, play);
        func_8087E628_jp(submenu, play);
    }
}

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/submenu/inventory_ovl/m_inventory_ovl/func_8087ECB0_jp.s")

void mIV_pl_shadow_draw(Game_Play* play, Actor* actor) {
    if (actor != NULL) {
        GraphicsContext* gfxCtx = play->state.gfxCtx;

        Matrix_scale(actor->shape.shadowSizeX * 0.001f,
                     1.0f,
                     actor->shape.shadowSizeZ * 0.001f,
                     0);

        OPEN_DISPS(gfxCtx);
        gSPSegment(POLY_OPA_DISP++, 4,
                   play->objectExchangeBank.status[0].segment);

        _texture_z_light_fog_prim(gfxCtx);

        gSPMatrix(POLY_OPA_DISP++,
                  _Matrix_to_Mtx_new(gfxCtx),
                  G_MTX_NOPUSH | G_MTX_LOAD |
                  G_MTX_MODELVIEW);

        gDPSetPrimColor(POLY_OPA_DISP++,
                        0, 255, 10, 0, 40, 150);

        gSPDisplayList(POLY_OPA_DISP++, D_4005540);
        CLOSE_DISPS(gfxCtx);
    }
}

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/submenu/inventory_ovl/m_inventory_ovl/func_8087EF28_jp.s")

/* GameCube mIV_move_Move */
void func_8087F08C_jp(Submenu* submenu, struct_mSM_move_Move_arg1* menu) {
    submenu->unk_2C->moveMove(submenu, menu);
}

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/submenu/inventory_ovl/m_inventory_ovl/func_8087F0BC_jp.s")

/* GameCube mIV_move_Wait; N64 has no special pattern editor branch. */
void func_8087F3DC_jp(Submenu* submenu, struct_8085E9B0_unk_10088* menu) {
    struct_8085E9B0_unk_10088* next = &submenu->unk_2C->unk_10088[menu->unk_14];
    if (next->procStatus == 0 && next->nextProc == 4) {
        submenu->unk_2C->moveChgBase((struct_mSM_move_chg_base_arg0*)menu, 3);
        submenu->unk_2C->tag->initItemWindow(submenu);
    }
}

/* GameCube mIV_move_Obey; original inventory/mailing transitions. */
void func_8087F478_jp(Submenu* submenu, struct_8085E9B0_unk_10088* menu) {
    struct_8085E9B0_unk_10088* next = &submenu->unk_2C->unk_10088[menu->unk_14];
    if (next->procStatus == 0) {
        if (next->nextProc == 4) {
            s32 dir;
            if (menu->unk_38 == 14) {
                dir = 2;
                sAdo_SysTrgStart(0x31);
            } else {
                dir = 0;
            }
            submenu->unk_2C->moveChgBase((struct_mSM_move_chg_base_arg0*)menu, dir);
        } else {
            menu->unk_18 = next->unk_18;
            menu->unk_1C = next->unk_1C;
        }
    }
}

/* GameCube mIV_move_End */
void func_8087F544_jp(Submenu* submenu, struct_mSM_return_func_arg1* menu) {
    mBGMPsComp_pause(5);
    submenu->unk_2C->moveEnd(submenu, menu);
}

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/submenu/inventory_ovl/m_inventory_ovl/func_8087F58C_jp.s")

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/submenu/inventory_ovl/m_inventory_ovl/func_8087F728_jp.s")

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/submenu/inventory_ovl/m_inventory_ovl/func_8087FA80_jp.s")

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/submenu/inventory_ovl/m_inventory_ovl/func_8087FD04_jp.s")

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/submenu/inventory_ovl/m_inventory_ovl/func_80880058_jp.s")

void mIV_set_money(Submenu* submenu, Game* game, f32 x, f32 y) {
    u8 digit;
    u32 money = submenu->unk_2C->inventory->displayMoney;
    u32 leading = TRUE;
    u32 divisor = 10000;
    s32 i;
    u32 value;
    x += 122.0f;
    y += 102.0f;
    for (i = 0; i < 5; i++) {
        value = money / divisor;
        if (value == 0 && leading == TRUE && divisor != 1) {
            digit = value + ' ';
        } else {
            digit = value + '0';
            leading = FALSE;
        }
        func_80090E98_jp(game, &digit, 1, x, y, 255, 60, 0, 255, FALSE, FALSE, 0.75f, 0.75f, 0);
        money -= value * divisor;
        divisor /= 10;
        x += 12.0f;
    }
}

/* Native fixed-width label terminator search. */
s32 func_80880444_jp(u8* str, s32 length, u8 end) {
    s32 remaining;
    for (remaining = length; remaining != 0; remaining--, str++) {
        if (*str == end) {
            return length - remaining;
        }
    }
    return length;
}

/* Native fixed-width centered label text drawing. */
void func_80880510_jp(Game_Play* play, u8* str, s32 length, f32 x, f32 y, f32 scaleX, f32 scaleY) {
    s32 len = func_80880444_jp(str, length, 0xCD);
    x += 12.0f * (length - len) * 0.5f * scaleX;
    func_80090E98_jp(&play->state, str, len, x, y, 255, 255, 255, 255, 0, 0, scaleX, scaleY, 0);
}

/* GameCube mIV_get_win_posY */
f32 func_808805DC_jp(Submenu* submenu, struct_8085E9B0_unk_10088* menu, s32 page) {
    InventoryOverlay* inv = submenu->unk_2C->inventory;
    if (page == inv->nextPageId) {
        return menu->unk_1C;
    }
    return -menu->unk_1C;
}

/* GameCube mIV_up_page_draw_check; N64 half-rate transition timer. */
s32 func_80880610_jp(Submenu* submenu, s32 page) {
    InventoryOverlay* inv = submenu->unk_2C->inventory;
    if (inv->pageMoveTimer > 10) {
        if (inv->nextPageId == page || inv->pageOrder[0] == page) {
            return TRUE;
        }
    } else if (inv->pageMoveTimer != 0) {
        if (inv->pageOrder[2] != page) {
            return TRUE;
        }
    } else if (inv->pageOrder[0] == page) {
        return TRUE;
    }
    return FALSE;
}

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/submenu/inventory_ovl/m_inventory_ovl/func_8088068C_jp.s")

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/submenu/inventory_ovl/m_inventory_ovl/func_808808A0_jp.s")

/* GameCube mIV_set_dl */
void func_80880AE4_jp(Submenu* submenu, struct_8085E9B0_unk_10088* menu, Game_Play* play) {
    InventoryOverlay* inv = submenu->unk_2C->inventory;
    u8* page = &inv->pageOrder[2];
    s32 i;
    for (i = 2; i >= 0; i--, page--) {
        if (*page == 1) {
            func_808808A0_jp(submenu, menu, play);
        } else {
            func_8088068C_jp(submenu, menu, play, *page);
        }
    }
    submenu->unk_2C->unk_10670.unk_14(submenu, play, TRUE);
}

/* GameCube mIV_inventory_ovl_draw */
void func_80880BB0_jp(Submenu* submenu, Game_Play* play) {
    struct_8085E9B0_unk_10088* menu = &submenu->unk_2C->unk_10088[SUBMENU_PROGRAM_1];
    menu->unk_10(submenu, play);
    func_80880AE4_jp(submenu, menu, play);
}

void mIV_inventory_ovl_set_proc(Submenu* submenu) {
    struct_8085E9B0* overlay = submenu->unk_2C;

    overlay->unk_10670.unk_00 = func_8087F58C_jp;
    overlay->unk_10670.unk_04 = func_80880BB0_jp;
    if (overlay->hand != NULL && overlay->unk_10088[SUBMENU_PROGRAM_1].nextProc != 4) {
        submenu->unk_2C->hand->setHand(submenu);
    }
}

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/submenu/inventory_ovl/m_inventory_ovl/func_80880C84_jp.s")

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/submenu/inventory_ovl/m_inventory_ovl/mIV_inventory_ovl_construct.s")

void mIV_inventory_ovl_destruct(Submenu* submenu) {
    InventoryOverlay* inv = submenu->unk_2C->inventory;
    cKF_SkeletonInfo_R_dt(&inv->playerMainKeyframe);
    cKF_SkeletonInfo_R_dt(&inv->playerComKeyframe);
    cKF_SkeletonInfo_R_dt(&inv->itemKeyframe);
    submenu->unk_2C->inventory = NULL;
}
