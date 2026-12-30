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
#include "m_field_info.h"
#include "m_name_table.h"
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

#define EfbgBgitemTreeCheck func_80A1CDE4_jp
s32 EfbgBgitemTreeCheck(xyz_t pos) {
    u16* fg = mFI_GetUnitFG(pos);
    u16 item;

    if (fg != NULL) {
        item = *fg;
    } else {
        return FALSE;
    }

    /* Original tree classifier repeats the three money-tree stages, as in GameCube. */
    if (((item == TREE_S0 ||
        item == TREE_APPLE_S0 ||
        item == TREE_ORANGE_S0 ||
        item == TREE_PEACH_S0 ||
        item == TREE_PEAR_S0 ||
        item == TREE_CHERRY_S0 ||
        item == TREE_1000BELLS_S0 ||
        item == TREE_10000BELLS_S0 ||
        item == TREE_30000BELLS_S0 ||
        item == TREE_1000BELLS_S0 ||
        item == TREE_10000BELLS_S0 ||
        item == TREE_30000BELLS_S0 ||
        item == TREE_100BELLS_S0 ||
        item == TREE_S1 ||
        item == TREE_APPLE_S1 ||
        item == TREE_ORANGE_S1 ||
        item == TREE_PEACH_S1 ||
        item == TREE_PEAR_S1 ||
        item == TREE_CHERRY_S1 ||
        item == TREE_1000BELLS_S1 ||
        item == TREE_10000BELLS_S1 ||
        item == TREE_30000BELLS_S1 ||
        item == TREE_1000BELLS_S1 ||
        item == TREE_10000BELLS_S1 ||
        item == TREE_30000BELLS_S1 ||
        item == TREE_100BELLS_S1 ||
        item == TREE_S2 ||
        item == TREE_APPLE_S2 ||
        item == TREE_ORANGE_S2 ||
        item == TREE_PEACH_S2 ||
        item == TREE_PEAR_S2 ||
        item == TREE_CHERRY_S2 ||
        item == TREE_1000BELLS_S2 ||
        item == TREE_10000BELLS_S2 ||
        item == TREE_30000BELLS_S2 ||
        item == TREE_1000BELLS_S2 ||
        item == TREE_10000BELLS_S2 ||
        item == TREE_30000BELLS_S2 ||
        item == TREE_100BELLS_S2 ||
        item == TREE ||
        item == TREE_APPLE_FRUIT ||
        item == TREE_ORANGE_FRUIT ||
        item == TREE_PEACH_FRUIT ||
        item == TREE_PEAR_FRUIT ||
        item == TREE_CHERRY_FRUIT ||
        item == TREE_1000BELLS ||
        item == TREE_10000BELLS ||
        item == TREE_30000BELLS ||
        item == TREE_100BELLS ||
        item == TREE_APPLE_NOFRUIT_0 ||
        item == TREE_ORANGE_NOFRUIT_0 ||
        item == TREE_PEACH_NOFRUIT_0 ||
        item == TREE_PEAR_NOFRUIT_0 ||
        item == TREE_CHERRY_NOFRUIT_0 ||
        item == TREE_APPLE_NOFRUIT_1 ||
        item == TREE_ORANGE_NOFRUIT_1 ||
        item == TREE_PEACH_NOFRUIT_1 ||
        item == TREE_PEAR_NOFRUIT_1 ||
        item == TREE_CHERRY_NOFRUIT_1 ||
        item == TREE_APPLE_NOFRUIT_2 ||
        item == TREE_ORANGE_NOFRUIT_2 ||
        item == TREE_PEACH_NOFRUIT_2 ||
        item == TREE_PEAR_NOFRUIT_2 ||
        item == TREE_CHERRY_NOFRUIT_2 ||
        item == 0x5E ||
        item == 0x5F ||
        item == 0x60 ||
        item == 0x61 ||
        item == 0x69) | (item > 0 && item < 5))) {
        return TRUE;
    }
    return FALSE;
}

#define EffectBG_Make_Leafs func_80A1D1A0_jp
void EffectBG_Make_Leafs(Game_Play* play, xyz_t pos, s16 count, s16 type) {
    xyz_t effectPos;
    u32 season = common_data.time.season;
    s16 leafType;
    s16 snowType;

    if (type == 0 || type == 3 || type == 4) {
        snowType = 1;
        if (common_data.time.termIdx == 4) {
            leafType = 6;
        } else {
            leafType = 4;
        }
    } else if (type == 2) {
        snowType = 0;
        if (common_data.time.termIdx == 4) {
            leafType = 6;
        } else {
            leafType = 4;
        }
    } else {
        if (common_data.time.termIdx == 4) {
            leafType = 7;
        } else {
            leafType = 5;
        }
        snowType = 0;
    }
    while (count--) {
        effectPos = pos;
        if (type != 2) {
            effectPos.x += fqrand2() * 40.0f;
            effectPos.y += fqrand2() * 40.0f;
            effectPos.z += fqrand2() * 40.0f;
        } else {
            effectPos.y += 60.0f;
        }

        if (type != 3) {
            common_data.clip.unk_090->unk_00(0x33, effectPos, 2, 0, &play->state, 0xFFFF, 0, leafType);
        }
        if (season == 3) {
            effectPos = pos;
            effectPos.x += fqrand2() * 40.0f;
            effectPos.y += fqrand2() * 40.0f;
            effectPos.z += fqrand2() * 40.0f;
            common_data.clip.unk_090->unk_00(0x34, effectPos, 2, 0, &play->state, 0xFFFF, 0, snowType);
        }
    }
}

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
