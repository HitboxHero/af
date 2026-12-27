#include "m_rcp.h"
#include "code_variables.h"
#include "m_common_data.h"
#include "m_lib.h"
#include "unknown_structs.h"
#include "global.h"
#include "m_submenu.h"
#include "overlays/submenu/submenu_ovl/m_submenu_ovl.h"
#include "c_keyframe.h"
#include "PreRender.h"
#include "sys_matrix.h"
#include "gfx.h"
#include "overlays/gamestates/ovl_play/m_play.h"
typedef struct HaniwaPortraitOverlay {
    /* 0x00 */ SkeletonInfoR keyframe;
    /* 0x70 */ s_xyz keyframeWork[8];
    /* 0xA0 */ s_xyz keyframeMorph[8];
    /* 0xD0 */ PreRender render;
    /* 0x120 */ void (*draw)(Submenu*, struct_8085E9B0_unk_10088*, struct GraphicsContext*, struct Game_Play*, f32, f32);
    /* 0x124 */ void (*move)(Submenu*);
    /* 0x128 */ u8 unk_128[8];
} HaniwaPortraitOverlay;

extern HaniwaPortraitOverlay B_8087D2E0_jp;
extern PreRender B_8087D3B0_jp;
extern struct_func_8085D43C_jp_arg2 D_8087D2C0_jp;
void func_8087D03C_jp(Submenu*, struct_8085E9B0_unk_10088*, struct GraphicsContext*, struct Game_Play*, f32, f32);
void func_8087CD10_jp(Submenu*, struct_8085E9B0_unk_10088*, struct Game_Play*);
typedef char HaniwaPortrait_render_offset[(offsetof(HaniwaPortraitOverlay, render) == 0xD0) ? 1 : -1];
typedef char HaniwaPortrait_draw_offset[(offsetof(HaniwaPortraitOverlay, draw) == 0x120) ? 1 : -1];
typedef char HaniwaPortrait_size_check[(sizeof(HaniwaPortraitOverlay) == 0x130) ? 1 : -1];
extern BaseSkeletonR D_60018AC;
extern BaseAnimationR D_60019B8;

typedef char HaniwaPortrait_keyframeWork_offset[(offsetof(HaniwaPortraitOverlay, keyframeWork) == 0x70) ? 1 : -1];
typedef char HaniwaPortrait_keyframeMorph_offset[(offsetof(HaniwaPortraitOverlay, keyframeMorph) == 0xA0) ? 1 : -1];
typedef char HaniwaPortrait_bank_offset[(offsetof(struct_8085E9B0, unk_10000.haniwaPortraitBank) == 0x10060) ? 1 : -1];
typedef char HaniwaPortrait_pointer_offset[(offsetof(struct_8085E9B0, haniwaPortrait) == 0x106D8) ? 1 : -1];


/* GameCube mHP_haniwaPortrait_shape_init; N64 loads its segment and uses 0.6 speed. */
void func_8087CC10_jp(Submenu* submenu) {
    HaniwaPortraitOverlay* hp = submenu->unk_2C->haniwaPortrait;
    SegmentBaseAddress[6] = (uintptr_t)submenu->unk_2C->unk_10000.haniwaPortraitBank - K0BASE;
    cKF_SkeletonInfo_R_ct(&hp->keyframe, &D_60018AC, NULL, hp->keyframeWork, hp->keyframeMorph);
    cKF_SkeletonInfo_R_init(&hp->keyframe, hp->keyframe.skeleton, &D_60019B8, 1.0f, 9.0f, 1.0f, 0.6f, 0.0f, 1, NULL);
}

/* GameCube mHP_haniwaPortrait_shape_move */
void func_8087CCC4_jp(Submenu* submenu) {
    SegmentBaseAddress[6] = (uintptr_t)submenu->unk_2C->unk_10000.haniwaPortraitBank - K0BASE;
    cKF_SkeletonInfo_R_play(&submenu->unk_2C->haniwaPortrait->keyframe);
}


extern u8 D_60019F0[];
extern u16 D_60019D0[];

void func_8087CD10_jp(Submenu* submenu,
                      struct_8085E9B0_unk_10088* menu,
                      Game_Play* play) {
    GraphicsContext* gfx = play->state.gfxCtx;
    Mtx* matrix = GRAPH_ALLOC_NO_ALIGN(
        gfx, sizeof(Mtx) *
        submenu->unk_2C->haniwaPortrait->keyframe.skeleton->unk01);

    if (matrix != NULL) {
        _texture_z_light_fog_prim(play->state.gfxCtx);

        SegmentBaseAddress[6] =
            (uintptr_t)submenu->unk_2C->unk_10000.haniwaPortraitBank -
            K0BASE;

        OPEN_DISPS(gfx);

        gSPSegment(POLY_OPA_DISP++, 6,
                   submenu->unk_2C->unk_10000.haniwaPortraitBank);

        Matrix_scale(0.01f, 0.01f, 0.01f, 0);

        gDPPipeSync(POLY_OPA_DISP++);
        gSPMatrix(POLY_OPA_DISP++, _Matrix_to_Mtx_new(gfx),
                  G_MTX_NOPUSH | G_MTX_LOAD | G_MTX_MODELVIEW);

        gDPLoadTextureBlockS(
            POLY_OPA_DISP++, D_60019F0,
            G_IM_FMT_I, G_IM_SIZ_8b, 64, 64, 0,
            G_TX_MIRROR | G_TX_WRAP,
            G_TX_MIRROR | G_TX_WRAP,
            7, 7, G_TX_NOLOD, G_TX_NOLOD);

        gDPLoadTLUT_pal16(POLY_OPA_DISP++, 15, D_60019D0);
        gDPSetTextureLUT(POLY_OPA_DISP++, G_TT_RGBA16);

        if (menu->unk_38 == 0) {
            gDPSetPrimColor(POLY_OPA_DISP++, 0, 128,
                            255, 255, 255, 255);
        } else {
            gDPSetPrimColor(POLY_OPA_DISP++, 0, 128,
                            255, 255, 255, 255);
        }

        CLOSE_DISPS(gfx);

        cKF_Si3_draw_R_SV(
            play, &submenu->unk_2C->haniwaPortrait->keyframe,
            matrix, NULL, NULL, NULL);
    }
}

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/submenu/haniwaPortrait_ovl/m_haniwaPortrait_ovl/func_8087D03C_jp.s")

void mHP_haniwaPortrait_ovl_construct(Submenu* submenu) {
    struct_8085E9B0* overlay = submenu->unk_2C;
    if (overlay->haniwaPortrait == NULL) {
        submenu->unk_2C->unk_106CC(submenu, &overlay->unk_10000.haniwaPortraitBank, &D_8087D2C0_jp);
        overlay->haniwaPortrait = &B_8087D2E0_jp;
        submenu->unk_2C->haniwaPortrait->draw = func_8087D03C_jp;
        submenu->unk_2C->haniwaPortrait->move = func_8087CCC4_jp;
        PreRender_init(&B_8087D3B0_jp);
        PreRender_setup_savebuf(&B_8087D3B0_jp, 64, 64, overlay, (u8*)overlay + 0x8000, NULL);
        func_8087CC10_jp(submenu);
        func_8087CCC4_jp(submenu);
    }
}

void mHP_haniwaPortrait_ovl_destruct(Submenu* submenu) {
    cKF_SkeletonInfo_R_dt(&submenu->unk_2C->haniwaPortrait->keyframe);
    submenu->unk_2C->haniwaPortrait = NULL;
}
