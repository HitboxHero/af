#include "bg_item.h"
#include "m_actor_dlftbls.h"
#include "m_object.h"
#include "m_common_data.h"
#include "m_field_info.h"
#include "m_malloc.h"
#include "bg_item_common.h"
#include "overlays/gamestates/ovl_play/m_play.h"

void bIT_actor_ct(Actor* thisx, Game_Play* game_play);
void bIT_actor_dt(Actor* thisx, Game_Play* game_play);
void bIT_actor_move(Actor* thisx, Game_Play* game_play);
void bIT_actor_draw(Actor* thisx, Game_Play* game_play);

#if 0
ActorProfile BgItem_Profile = {
    /* */ ACTOR_BG_ITEM,
    /* */ ACTOR_PART_0,
    /* */ ACTOR_FLAG_10 | ACTOR_FLAG_20,
    /* */ 0x0000,
    /* */ OBJECT_4,
    /* */ sizeof(BgItem),
    /* */ bIT_actor_ct,
    /* */ bIT_actor_dt,
    /* */ bIT_actor_move,
    /* */ bIT_actor_draw,
    /* */ NULL,
};
#endif

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/actors/ovl_BgItem/bg_item/func_8090D530_jp.s")

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/actors/ovl_BgItem/bg_item/func_8090D65C_jp.s")

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/actors/ovl_BgItem/bg_item/func_8090D840_jp.s")

void func_8090D9C4_jp(void) {
    if (common_data.clip.unk_074 != NULL) {
        zelda_free(common_data.clip.unk_074);
    }
}

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/actors/ovl_BgItem/bg_item/func_8090D9F4_jp.s")

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/actors/ovl_BgItem/bg_item/func_8090DB78_jp.s")

void func_8090DCB4_jp(void* unused, BgItemTimedEffect* effect) {
    s32 i;

    for (i = 0; i < 3; i++, effect++) {
        if (effect->active != 0) {
            effect->frames++;
            if (effect->ticks < 20) {
                effect->active = FALSE;
            } else {
                effect->ticks -= 20;
            }
        }
    }
}

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/actors/ovl_BgItem/bg_item/func_8090DD08_jp.s")

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/actors/ovl_BgItem/bg_item/func_8090DDBC_jp.s")

s32 func_8090E148_jp(void* table, xyz_t* position, s16 angle) {
    s32 result = FALSE;
    u16* item = mFI_GetUnitFG(*position);

    if (item != NULL) {
        extern s32 func_8090DDBC_jp(void* table, u16 item, xyz_t* position, s16 angle);

        result = func_8090DDBC_jp(table, *item, position, angle);
    }
    return result;
}

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/actors/ovl_BgItem/bg_item/func_8090E1B8_jp.s")

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/actors/ovl_BgItem/bg_item/func_8090E200_jp.s")

s32 func_8090E338_jp(Gfx** gfx, Color_RGBA8* unused) {
    gDPPipeSync((*gfx)++);
    gDPSetPrimColor((*gfx)++, 0, 128, 255, 255, 255, 255);
    return TRUE;
}

s32 func_8090E380_jp(Gfx** gfx, Color_RGBA8* color) {
    gDPPipeSync((*gfx)++);
    gDPSetPrimColor((*gfx)++, 0, 128, color->r, color->g, color->b, color->a);
    return TRUE;
}

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/actors/ovl_BgItem/bg_item/func_8090E3E8_jp.s")

void func_8090E62C_jp(BgItemRestoreEntry* entry) {
    s32 i;

    for (i = 0; i < 5; i++, entry++) {
        if (entry->active != 0) {
            mFI_SetFG_common(entry->item - 7, entry->position, TRUE);
            entry->active = FALSE;
        }
    }
}

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/actors/ovl_BgItem/bg_item/func_8090E6B4_jp.s")

void func_8090E8B0_jp(f32* xOffset, f32* zOffset, s32 x, s32 z) {
    extern f32 D_FLT_80916A4C_jp[4][4];
    extern f32 D_FLT_80916A8C_jp[4][4];

    *xOffset = D_FLT_80916A4C_jp[x & 3][z & 3];
    *zOffset = D_FLT_80916A8C_jp[x & 3][z & 3];
}

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/actors/ovl_BgItem/bg_item/func_8090E8F4_jp.s")

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/actors/ovl_BgItem/bg_item/func_8090E9C0_jp.s")

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/actors/ovl_BgItem/bg_item/func_8090EA64_jp.s")

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/actors/ovl_BgItem/bg_item/func_8090EBFC_jp.s")

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/actors/ovl_BgItem/bg_item/func_8090EC54_jp.s")

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/actors/ovl_BgItem/bg_item/func_8090EE0C_jp.s")

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/actors/ovl_BgItem/bg_item/func_8090EE74_jp.s")

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/actors/ovl_BgItem/bg_item/func_8090EED4_jp.s")

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/actors/ovl_BgItem/bg_item/func_8090F098_jp.s")

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/actors/ovl_BgItem/bg_item/func_8090F28C_jp.s")

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/actors/ovl_BgItem/bg_item/func_8090F36C_jp.s")

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/actors/ovl_BgItem/bg_item/func_8090F3F0_jp.s")

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/actors/ovl_BgItem/bg_item/func_8090F630_jp.s")

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/actors/ovl_BgItem/bg_item/func_8090FB8C_jp.s")

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/actors/ovl_BgItem/bg_item/func_8090FBC8_jp.s")

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/actors/ovl_BgItem/bg_item/func_8090FD84_jp.s")

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/actors/ovl_BgItem/bg_item/func_8090FE70_jp.s")

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/actors/ovl_BgItem/bg_item/func_8090FFBC_jp.s")

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/actors/ovl_BgItem/bg_item/func_80910064_jp.s")

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/actors/ovl_BgItem/bg_item/func_809100B4_jp.s")

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/actors/ovl_BgItem/bg_item/func_80910338_jp.s")

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/actors/ovl_BgItem/bg_item/func_80910454_jp.s")

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/actors/ovl_BgItem/bg_item/func_80910660_jp.s")

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/actors/ovl_BgItem/bg_item/func_80910744_jp.s")

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/actors/ovl_BgItem/bg_item/func_809108F0_jp.s")

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/actors/ovl_BgItem/bg_item/func_80910A24_jp.s")

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/actors/ovl_BgItem/bg_item/func_80910BFC_jp.s")

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/actors/ovl_BgItem/bg_item/func_80910D34_jp.s")

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/actors/ovl_BgItem/bg_item/func_80910DF0_jp.s")

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/actors/ovl_BgItem/bg_item/func_80910E58_jp.s")

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/actors/ovl_BgItem/bg_item/func_80910FB4_jp.s")

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/actors/ovl_BgItem/bg_item/func_80910FD4_jp.s")

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/actors/ovl_BgItem/bg_item/func_80911020_jp.s")

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/actors/ovl_BgItem/bg_item/func_80911094_jp.s")

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/actors/ovl_BgItem/bg_item/func_809110F8_jp.s")

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/actors/ovl_BgItem/bg_item/func_8091115C_jp.s")

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/actors/ovl_BgItem/bg_item/func_80911578_jp.s")

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/actors/ovl_BgItem/bg_item/func_809115F0_jp.s")

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/actors/ovl_BgItem/bg_item/func_80911690_jp.s")

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/actors/ovl_BgItem/bg_item/func_80911768_jp.s")

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/actors/ovl_BgItem/bg_item/func_809118F0_jp.s")

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/actors/ovl_BgItem/bg_item/func_80911AE4_jp.s")

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/actors/ovl_BgItem/bg_item/func_80911CD8_jp.s")

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/actors/ovl_BgItem/bg_item/func_80911E8C_jp.s")

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/actors/ovl_BgItem/bg_item/func_80911F58_jp.s")

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/actors/ovl_BgItem/bg_item/func_80912040_jp.s")

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/actors/ovl_BgItem/bg_item/func_809120C8_jp.s")

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/actors/ovl_BgItem/bg_item/func_809123AC_jp.s")

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/actors/ovl_BgItem/bg_item/func_80912480_jp.s")

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/actors/ovl_BgItem/bg_item/func_809124C8_jp.s")

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/actors/ovl_BgItem/bg_item/func_80912574_jp.s")

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/actors/ovl_BgItem/bg_item/func_80912850_jp.s")

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/actors/ovl_BgItem/bg_item/func_80912998_jp.s")

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/actors/ovl_BgItem/bg_item/func_80912CC4_jp.s")

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/actors/ovl_BgItem/bg_item/func_80912D40_jp.s")

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/actors/ovl_BgItem/bg_item/func_80912F0C_jp.s")

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/actors/ovl_BgItem/bg_item/func_80912F9C_jp.s")

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/actors/ovl_BgItem/bg_item/func_80913010_jp.s")

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/actors/ovl_BgItem/bg_item/func_80913344_jp.s")

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/actors/ovl_BgItem/bg_item/func_80913404_jp.s")

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/actors/ovl_BgItem/bg_item/func_809135F4_jp.s")

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/actors/ovl_BgItem/bg_item/func_80913A88_jp.s")

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/actors/ovl_BgItem/bg_item/func_80913B08_jp.s")

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/actors/ovl_BgItem/bg_item/func_80913B7C_jp.s")

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/actors/ovl_BgItem/bg_item/func_80913BC8_jp.s")

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/actors/ovl_BgItem/bg_item/func_80913C24_jp.s")

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/actors/ovl_BgItem/bg_item/func_80913D04_jp.s")

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/actors/ovl_BgItem/bg_item/func_80913DE4_jp.s")

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/actors/ovl_BgItem/bg_item/func_80913E3C_jp.s")

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/actors/ovl_BgItem/bg_item/func_80913F20_jp.s")

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/actors/ovl_BgItem/bg_item/func_80914068_jp.s")

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/actors/ovl_BgItem/bg_item/func_809140F8_jp.s")

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/actors/ovl_BgItem/bg_item/func_809141D0_jp.s")

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/actors/ovl_BgItem/bg_item/func_80914298_jp.s")

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/actors/ovl_BgItem/bg_item/func_80914330_jp.s")

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/actors/ovl_BgItem/bg_item/func_80914468_jp.s")

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/actors/ovl_BgItem/bg_item/func_809145A4_jp.s")

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/actors/ovl_BgItem/bg_item/func_8091463C_jp.s")

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/actors/ovl_BgItem/bg_item/func_809147CC_jp.s")

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/actors/ovl_BgItem/bg_item/func_8091496C_jp.s")

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/actors/ovl_BgItem/bg_item/func_809149F8_jp.s")

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/actors/ovl_BgItem/bg_item/func_80914A84_jp.s")

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/actors/ovl_BgItem/bg_item/bIT_actor_ct.s")

void bIT_actor_dt(Actor* thisx, Game_Play* game_play) {
    extern void func_80913B08_jp(Game_Play* game_play, Actor* actor, void* data);
    BgItem* self = (BgItem*)thisx;

    func_80913B08_jp(game_play, thisx, self->unk_00174);
    func_8090D9C4_jp();
}

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/actors/ovl_BgItem/bg_item/func_80914EEC_jp.s")

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/actors/ovl_BgItem/bg_item/bIT_actor_move.s")

void bIT_actor_draw(Actor* thisx, Game_Play* game_play) {
    extern void func_80914A84_jp(Game_Play* game_play, void* data, void* table);
    extern u8 D_8091684C_jp[];
    BgItem* self = (BgItem*)thisx;

    func_80914A84_jp(game_play, self->unk_00174, D_8091684C_jp);
}
