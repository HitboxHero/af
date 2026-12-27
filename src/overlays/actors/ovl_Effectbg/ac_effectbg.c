#include "gfx.h"
#include "c_keyframe.h"
#include "m_rcp.h"
#include "sys_matrix.h"
#include "code_variables.h"
#include "m_common_data.h"
#include "m_lib.h"
#include "unknown_structs.h"
#include "ac_effectbg.h"
#include "m_actor_dlftbls.h"
#include "m_object.h"
#include "overlays/gamestates/ovl_play/m_play.h"
#include "m_malloc.h"
void Effectbg_actor_ct(Actor* thisx, Game_Play* game_play);
void Effectbg_actor_dt(Actor* thisx, Game_Play* game_play);
void Effectbg_actor_move(Actor* thisx, Game_Play* game_play);
void Effectbg_actor_draw(Actor* thisx, Game_Play* game_play);


void func_80A1D760_jp(EffectbgEntry* entry, Game_Play* play);

#if 0
ActorProfile Effectbg_Profile = {
    /* */ ACTOR_EFFECTBG,
    /* */ ACTOR_PART_6,
    /* */ ACTOR_FLAG_10 | ACTOR_FLAG_20,
    /* */ 0x0000,
    /* */ GAMEPLAY_KEEP,
    /* */ sizeof(Effectbg),
    /* */ Effectbg_actor_ct,
    /* */ Effectbg_actor_dt,
    /* */ Effectbg_actor_move,
    /* */ Effectbg_actor_draw,
    /* */ NULL,
};
#endif

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/actors/ovl_Effectbg/ac_effectbg/func_80A1CBD0_jp.s")

extern void* func_80088CD0_jp(void);
extern void func_80A1CBD0_jp(Actor*, Game_Play*);
extern EffectbgEntry* B_80A1EB70_jp;
extern u8* B_80A1EB74_jp;
extern void func_80A1E71C_jp(Game_Play*, s16, s16, xyz_t*);

void Effectbg_actor_ct(Actor* thisx, Game_Play* play) {
    Effectbg* effect = (Effectbg*)thisx;
    u8* fieldPal = func_80088CD0_jp();
    EffectbgEntry* entry;
    s32 i;

    if (fieldPal != NULL) {
        effect->palette = fieldPal + 0xE0;
    }
    func_80A1CBD0_jp(thisx, play);
    B_80A1EB70_jp = effect->entries;
    B_80A1EB74_jp = effect->segment;
    entry = B_80A1EB70_jp;
    for (i = 0; i < 3; i++, entry++) {
        func_80A1D760_jp(entry, play);
    }
    common_data.clip.make_effect_bg_proc = func_80A1E71C_jp;
}

void Effectbg_actor_dt(Actor* thisx, Game_Play* play UNUSED) {
    zelda_free(((Effectbg*)thisx)->segment);
}

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/actors/ovl_Effectbg/ac_effectbg/func_80A1CDE4_jp.s")

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/actors/ovl_Effectbg/ac_effectbg/func_80A1D1A0_jp.s")

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/actors/ovl_Effectbg/ac_effectbg/func_80A1D47C_jp.s")

void func_80A1D760_jp(EffectbgEntry* entry, Game_Play* play UNUSED) {
    entry->flags = 0;
}

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/actors/ovl_Effectbg/ac_effectbg/func_80A1D770_jp.s")

extern EffectbgEntry* B_80A1EB70_jp;
extern u8* B_80A1EB74_jp;
extern void func_80A1D770_jp(EffectbgEntry*, Game_Play*);
void Effectbg_actor_move(Actor* thisx UNUSED, Game_Play* play) {
    u8* segment = B_80A1EB74_jp;
    EffectbgEntry* entry;
    s32 i;
    SegmentBaseAddress[6] = (uintptr_t)segment - K0BASE;
    entry = B_80A1EB70_jp;
    for (i = 0; i < 3; i++, entry++) {
        if (entry->flags & 1) {
            func_80A1D770_jp(entry, play);
        }
    }
}

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/actors/ovl_Effectbg/ac_effectbg/func_80A1DC64_jp.s")

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/actors/ovl_Effectbg/ac_effectbg/func_80A1DE88_jp.s")

#define EffectBG_object_after_display func_80A1E2A4_jp

s32 EffectBG_object_after_display(Game_Play* play UNUSED, SkeletonInfoR* skeleton UNUSED,
                     s32 joint, Gfx** dlist UNUSED, u8* displayFlag UNUSED,
                     void* arg, s_xyz* rotation UNUSED, xyz_t* translation UNUSED) {
    EffectbgEntry* entry = (EffectbgEntry*)arg;
    if ((joint == 3 && entry->type != 0 && entry->type != 3 && entry->type != 4) ||
        (joint == 0 && (entry->type == 0 || entry->type == 3 || entry->type == 4))) {
        Matrix_Position_VecX(2000.0f, &entry->position);
    }
    return 0;
}

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/actors/ovl_Effectbg/ac_effectbg/func_80A1E324_jp.s")

extern EffectbgEntry* B_80A1EB70_jp;
extern u8* B_80A1EB74_jp;
extern void func_80A1E324_jp(EffectbgEntry*, Game_Play*);

void Effectbg_actor_draw(Actor* thisx, Game_Play* play) {
    Effectbg* effect = (Effectbg*)thisx;
    u8* segment = B_80A1EB74_jp;
    EffectbgEntry* entry;
    s32 i;

    SegmentBaseAddress[6] = (uintptr_t)segment - K0BASE;

    OPEN_DISPS(play->state.gfxCtx);

    gSPSegment(POLY_OPA_DISP++, 8,
               Lib_SegmentedToVirtual(effect->palette));
    gSPSegment(POLY_XLU_DISP++, 8,
               Lib_SegmentedToVirtual(effect->palette));
    gSPSegment(POLY_OPA_DISP++, 6, segment);
    gSPSegment(POLY_XLU_DISP++, 6, segment);

    CLOSE_DISPS(play->state.gfxCtx);

    entry = B_80A1EB70_jp;

    for (i = 0; i < 3; i++, entry++) {
        if (entry->flags & 1) {
            func_80A1E324_jp(entry, play);
        }
    }
}

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/actors/ovl_Effectbg/ac_effectbg/func_80A1E71C_jp.s")
