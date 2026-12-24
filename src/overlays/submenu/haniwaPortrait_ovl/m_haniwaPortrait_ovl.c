#include "global.h"
#include "m_submenu.h"
#include "overlays/submenu/submenu_ovl/m_submenu_ovl.h"
#include "c_keyframe.h"
#include "PreRender.h"
#include "sys_matrix.h"
#include "gfx.h"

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

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/submenu/haniwaPortrait_ovl/m_haniwaPortrait_ovl/func_8087CD10_jp.s")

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
