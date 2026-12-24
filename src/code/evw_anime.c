#include "evw_anime.h"
#include "m_lib.h"
#include "macros.h"
#include "gfx.h"
#include "m_rcp.h"
#include "overlays/gamestates/ovl_play/m_play.h"

#define EVW_COLOR_BUF_MAX 50

// GameCube names verified against matching N64 implementations.
#define evw_tex_scroll_set func_800549C0_jp
#define evw_anime_scroll1 func_80054A28_jp
#define evw_two_tex_scroll_set func_80054A94_jp
#define evw_anime_scroll2 func_80054B44_jp
#define evw_color_set func_80054BB0_jp
#define evw_anime_colreg_manual func_80054C88_jp
#define evw_anime_colreg_linear func_80054D3C_jp
#define RagrangeInt func_80054F10_jp
#define RagrangeInt_Color func_80055214_jp
#define evw_anime_colreg_nonlinear func_80055248_jp
#define evw_anime_texanime func_800554D8_jp


typedef struct EvwAnimeColReg_F {
    /* 0x000 */ f32 keyframe_stack[EVW_COLOR_BUF_MAX];

    /* 0x0C8 */ f32 prim_r_stack[EVW_COLOR_BUF_MAX];
    /* 0x190 */ f32 prim_g_stack[EVW_COLOR_BUF_MAX];
    /* 0x258 */ f32 prim_b_stack[EVW_COLOR_BUF_MAX];
    /* 0x320 */ f32 prim_a_stack[EVW_COLOR_BUF_MAX];
    /* 0x3E8 */ f32 prim_l_stack[EVW_COLOR_BUF_MAX];

    /* 0x4B0 */ f32 env_r_stack[EVW_COLOR_BUF_MAX];
    /* 0x578 */ f32 env_g_stack[EVW_COLOR_BUF_MAX];
    /* 0x640 */ f32 env_b_stack[EVW_COLOR_BUF_MAX];
    /* 0x708 */ f32 env_a_stack[EVW_COLOR_BUF_MAX];
} EvwAnimeColReg_F; // size = 0x7D0
typedef void (*EvwAnimeProc)(Game_Play*, s32, void*);

Gfx* evw_tex_scroll_set(Game_Play* play, EvwAnimeScroll* scroll);
void evw_anime_scroll1(Game_Play* play, s32 arg1, void* scroll);
Gfx* evw_two_tex_scroll_set(Game_Play* play, EvwAnimeScroll* scrolls);
void evw_anime_scroll2(Game_Play* play, s32 arg1, void* scrolls);
void evw_color_set(Game_Play* play, s32 arg1, EvwAnimeColPrim* prim, EvwAnimeColEnv* env);
void evw_anime_colreg_manual(Game_Play* play, s32 arg1, void* evw_data);
s32 morf_calc(s32 arg0, s32 arg1, f32 arg2);
void evw_anime_colreg_linear(Game_Play* play, s32 arg1, void* evw_data);
f32 RagrangeInt(s32 num_keyframes, f32* keyframes, f32* values, f32 now_frame);
u8 RagrangeInt_Color(s32 num_keyframes, f32* keyframes, f32* values, f32 now_frame);
void evw_anime_colreg_nonlinear(Game_Play* play, s32 arg1, void* evw_data);
void evw_anime_texanime(Game_Play* play, s32 arg1, void* evw_data);
void Evw_Anime_Set(Game* game, EvwAnimeData* evw_anime_data);

Gfx* evw_tex_scroll_set(Game_Play* play, EvwAnimeScroll* scroll) {
    return tex_scroll2(play->state.gfxCtx, scroll->x * play->unk_1EA0, -(scroll->y * play->unk_1EA0), scroll->width, scroll->height);
}

void evw_anime_scroll1(Game_Play* play, s32 arg1, void* scroll) {
    Gfx* temp_v0 = evw_tex_scroll_set(play, (EvwAnimeScroll*)scroll);

    OPEN_DISPS(play->state.gfxCtx);

    gSPSegment(POLY_OPA_DISP++, arg1, temp_v0);
    gSPSegment(POLY_XLU_DISP++, arg1, temp_v0);

    CLOSE_DISPS(play->state.gfxCtx);
}

Gfx* evw_two_tex_scroll_set(Game_Play* play, EvwAnimeScroll* scrolls) {
    return two_tex_scroll(play->state.gfxCtx, 0,
                      scrolls[0].x * play->unk_1EA0, -(scrolls[0].y * play->unk_1EA0),
                      scrolls[0].width, scrolls[0].height, 1,
                      scrolls[1].x * play->unk_1EA0, -(scrolls[1].y * play->unk_1EA0),
                      scrolls[1].width, scrolls[1].height);
}

void evw_anime_scroll2(Game_Play* play, s32 arg1, void* scrolls) {
    Gfx* temp_v0 = evw_two_tex_scroll_set(play, (EvwAnimeScroll*)scrolls);

    OPEN_DISPS(play->state.gfxCtx);

    gSPSegment(POLY_OPA_DISP++, arg1, temp_v0);
    gSPSegment(POLY_XLU_DISP++, arg1, temp_v0);

    CLOSE_DISPS(play->state.gfxCtx);
}

void evw_color_set(Game_Play* play, s32 arg1, EvwAnimeColPrim* prim, EvwAnimeColEnv* env) {
    Gfx* alloc = (Gfx*)GRAPH_ALLOC_NO_ALIGN(play->state.gfxCtx, sizeof(Gfx) * 3);

    gDPSetPrimColor(&alloc[0], 0, prim->l, prim->r, prim->g, prim->b, prim->a);
    gDPSetEnvColor(&alloc[1], env->r, env->g, env->b, env->a);
    gSPEndDisplayList(&alloc[2]);

    OPEN_DISPS(play->state.gfxCtx);

    gSPSegment(POLY_OPA_DISP++, arg1, alloc);
    gSPSegment(POLY_XLU_DISP++, arg1, alloc);

    CLOSE_DISPS(play->state.gfxCtx);
}

void evw_anime_colreg_manual(Game_Play* play, s32 arg1, void* evw_data) {
    EvwAnimeColReg* color_reg = (EvwAnimeColReg*)evw_data;
    EvwAnimeColPrim* sp18 = (EvwAnimeColPrim*)Lib_SegmentedToVirtual(color_reg->prim);
    EvwAnimeColEnv* sp1C = (EvwAnimeColEnv*)Lib_SegmentedToVirtual(color_reg->env);
    s32 temp_hi = play->unk_1EA0 % color_reg->frameCount;

    sp18 += temp_hi;
    sp1C += temp_hi;

    evw_color_set(play, arg1, sp18, sp1C);
}

s32 morf_calc(s32 arg0, s32 arg1, f32 arg2) {
    return arg0 + (s32)((arg1 - arg0) * arg2);
}

void evw_anime_colreg_linear(Game_Play* play, s32 arg1, void* evw_data) {
    EvwAnimeColReg* color_reg = (EvwAnimeColReg*)evw_data;
    EvwAnimeColPrim* last_prim;
    EvwAnimeColEnv* last_env;
    s32 i;
    EvwAnimeColPrim* temp_s1 = Lib_SegmentedToVirtual(color_reg->prim);
    EvwAnimeColEnv* temp_s2 = Lib_SegmentedToVirtual(color_reg->env);
    u16* var_v1 = (u16*)Lib_SegmentedToVirtual(color_reg->keyframes) + 1;
    s32 temp_hi = play->unk_1EA0 % color_reg->frameCount;
    UNUSED s32 pad[3]; // Removal changes native IDO frame; pending semantic recovery.
    EvwAnimeColPrim sp44;
    EvwAnimeColEnv sp40;
    f32 temp_fs0;
    s32 a;

    for (i = 1; i < color_reg->keyframeCount; i++) {
        if (temp_hi < *var_v1) {
            break;
        }
        var_v1++;
    }

    temp_s1 += i;
    temp_s2 += i;

    a = var_v1[0] - var_v1[-1];

    last_prim = temp_s1 - 1;
    last_env = temp_s2 - 1;

    temp_fs0 = (f32)(temp_hi - var_v1[-1]) / a;

    sp44.r = morf_calc(last_prim->r, temp_s1[0].r, temp_fs0);
    sp44.g = morf_calc(last_prim->g, temp_s1[0].g, temp_fs0);
    sp44.b = morf_calc(last_prim->b, temp_s1[0].b, temp_fs0);
    sp44.a = morf_calc(last_prim->a, temp_s1[0].a, temp_fs0);
    sp44.l = morf_calc(last_prim->l, temp_s1[0].l, temp_fs0);

    sp40.r = morf_calc(last_env->r, temp_s2[0].r, temp_fs0);
    sp40.g = morf_calc(last_env->g, temp_s2[0].g, temp_fs0);
    sp40.b = morf_calc(last_env->b, temp_s2[0].b, temp_fs0);
    sp40.a = morf_calc(last_env->a, temp_s2[0].a, temp_fs0);

    evw_color_set(play, arg1, &sp44, &sp40);
}

f32 RagrangeInt(s32 num_keyframes, f32* keyframes, f32* values, f32 now_frame) {
    f32 stack[EVW_COLOR_BUF_MAX];
    f32 res;
    f32 n;
    f32 m;
    s32 i;
    s32 j;

    /* BUG: fixed stack buffer size but no input length validation. */
    for (i = 0; i < num_keyframes; i++) {
        n = keyframes[i];
        m = 1.0f;

        /* Adjust keyframe by difference between all previous keyframes and the current keyframe */
        for (j = 0; j < i; j++) {
            m *= n - keyframes[j];
        }

        j++;
        for (; j < num_keyframes; j++) {
            m *= n - keyframes[j];
        }

        stack[i] = values[i] / m;
    }

    res = 0.0f;
    for (i = 0; i < num_keyframes; i++) {
        m = 1.0f;

        for (j = 0; j < i; j++) {
            m *= now_frame - keyframes[j];
        }

        j++;
        for (; j < num_keyframes; j++) {
            m *= now_frame - keyframes[j];
        }

        res += stack[i] * m;
    }

    return res;
}

u8 RagrangeInt_Color(s32 num_keyframes, f32* keyframes, f32* values, f32 now_frame) {
    return (s32)RagrangeInt(num_keyframes, keyframes, values, now_frame);
}

void evw_anime_colreg_nonlinear(Game_Play* play, s32 arg1, void* evw_data) {
    EvwAnimeColReg* color_reg = (EvwAnimeColReg*)evw_data;
    EvwAnimeColPrim* prim_src = Lib_SegmentedToVirtual(color_reg->prim);
    EvwAnimeColEnv* env_src = Lib_SegmentedToVirtual(color_reg->env);
    u16* keyframes = Lib_SegmentedToVirtual(color_reg->keyframes);
    f32 now_frame = play->unk_1EA0 % color_reg->frameCount;
    EvwAnimeColPrim nonlinear_prim;
    EvwAnimeColEnv nonlinear_env;
    EvwAnimeColReg_F sp40;
    s32 i;

    for (i = 0; i < color_reg->keyframeCount; i++) {
        sp40.keyframe_stack[i] = (s32)keyframes[i];

        sp40.prim_r_stack[i] = (s32)prim_src[i].r;
        sp40.prim_g_stack[i] = (s32)prim_src[i].g;
        sp40.prim_b_stack[i] = (s32)prim_src[i].b;
        sp40.prim_a_stack[i] = (s32)prim_src[i].a;
        sp40.prim_l_stack[i] = (s32)prim_src[i].l;

        sp40.env_r_stack[i] = (s32)env_src[i].r;
        sp40.env_g_stack[i] = (s32)env_src[i].g;
        sp40.env_b_stack[i] = (s32)env_src[i].b;
        sp40.env_a_stack[i] = (s32)env_src[i].a;
    }

    nonlinear_prim.r = RagrangeInt_Color(color_reg->keyframeCount, sp40.keyframe_stack, sp40.prim_r_stack, now_frame);
    nonlinear_prim.g = RagrangeInt_Color(color_reg->keyframeCount, sp40.keyframe_stack, sp40.prim_g_stack, now_frame);
    nonlinear_prim.b = RagrangeInt_Color(color_reg->keyframeCount, sp40.keyframe_stack, sp40.prim_b_stack, now_frame);
    nonlinear_prim.a = RagrangeInt_Color(color_reg->keyframeCount, sp40.keyframe_stack, sp40.prim_a_stack, now_frame);
    nonlinear_prim.l = RagrangeInt_Color(color_reg->keyframeCount, sp40.keyframe_stack, sp40.prim_l_stack, now_frame);

    nonlinear_env.r = RagrangeInt_Color(color_reg->keyframeCount, sp40.keyframe_stack, sp40.env_r_stack, now_frame);
    nonlinear_env.g = RagrangeInt_Color(color_reg->keyframeCount, sp40.keyframe_stack, sp40.env_g_stack, now_frame);
    nonlinear_env.b = RagrangeInt_Color(color_reg->keyframeCount, sp40.keyframe_stack, sp40.env_b_stack, now_frame);
    nonlinear_env.a = RagrangeInt_Color(color_reg->keyframeCount, sp40.keyframe_stack, sp40.env_a_stack, now_frame);

    evw_color_set(play, arg1, &nonlinear_prim, &nonlinear_env);
}

void evw_anime_texanime(Game_Play* play, s32 arg1, void* evw_data) {
    EvwAnimeTexAnime* tex_anime = (EvwAnimeTexAnime*)evw_data;
    void** sp18 = Lib_SegmentedToVirtual(tex_anime->textureTable);
    u8* anim_pattern = Lib_SegmentedToVirtual(tex_anime->animationPattern);
    s32 frame = play->unk_1EA0 % tex_anime->frameCount;
    void* tex_p = Lib_SegmentedToVirtual(sp18[anim_pattern[frame]]);

    OPEN_DISPS(play->state.gfxCtx);

    gSPSegment(POLY_OPA_DISP++, arg1, tex_p);
    gSPSegment(POLY_XLU_DISP++, arg1, tex_p);

    CLOSE_DISPS(play->state.gfxCtx);
}

void Evw_Anime_Set(Game* game, EvwAnimeData* evw_anime_data) {
    Game_Play* play = (Game_Play*)game;
    extern EvwAnimeProc D_80100C30_jp[];

    if (evw_anime_data != NULL) {
        s32 segment = evw_anime_data->segment;
        s32 index;

        if (evw_anime_data->segment != 0) {
            do {
                segment = evw_anime_data->segment;
                index = ABS(segment) + 7;

                D_80100C30_jp[evw_anime_data->type](play, index, Lib_SegmentedToVirtual(evw_anime_data->dataPtr));

                evw_anime_data++;
            } while (segment >= 0);
        }

    }
}
