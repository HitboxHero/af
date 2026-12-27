#include "gfx.h"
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

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/actors/ovl_Effectbg/ac_effectbg/Effectbg_actor_ct.s")

void Effectbg_actor_dt(Actor* thisx, Game_Play* play) {
    zelda_free(((Effectbg*)thisx)->segment);
}

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/actors/ovl_Effectbg/ac_effectbg/func_80A1CDE4_jp.s")

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/actors/ovl_Effectbg/ac_effectbg/func_80A1D1A0_jp.s")

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/actors/ovl_Effectbg/ac_effectbg/func_80A1D47C_jp.s")

void func_80A1D760_jp(EffectbgEntry* entry, Game_Play* play) {
    entry->flags = 0;
}

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/actors/ovl_Effectbg/ac_effectbg/func_80A1D770_jp.s")

extern EffectbgEntry* B_80A1EB70_jp;
extern u8* B_80A1EB74_jp;
extern void func_80A1D770_jp(EffectbgEntry*, Game_Play*);
void Effectbg_actor_move(Actor* thisx, Game_Play* play) {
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

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/actors/ovl_Effectbg/ac_effectbg/func_80A1E2A4_jp.s")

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
