#include "bg_item.h"
#include "m_actor_dlftbls.h"
#include "m_object.h"
#include "m_common_data.h"
#include "m_field_info.h"
#include "m_collision_bg.h"
#include "audio.h"
#include "sys_math3d.h"
#include "m_malloc.h"
#include "libc64/qrand.h"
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

void func_8090DD08_jp(Game_Play* game_play, void* data, BgItemTimedEffect* effect) {
    extern void func_809123AC_jp(Game_Play*, void*, u16, xyz_t*, void*, f32*, s32, s32, s32, s32);
    extern u8 D_8010F4AC_jp[];
    extern f32 D_FLT_80916B14_jp[];
    s32 i;

    for (i = 0; i < 3; i++, effect++) {
        if (effect->active) {
            func_809123AC_jp(game_play, data, effect->item, &effect->position, D_8010F4AC_jp, D_FLT_80916B14_jp, effect->ticks,
                 0, 0, 0);
        }
    }
}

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

s32 func_8090E1B8_jp(xyz_t* position, s16 angle) {
    return func_8090E148_jp(common_data.clip.unk_074->itemData + 0x12914, position, angle);
}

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

void func_8090E8F4_jp(u16 item, xyz_t* out, xyz_t* position) {
    s32 x;
    s32 z;
    f32 xOffset;
    f32 zOffset;
    xyz_t adjusted;
    s32 valid = mFI_Wpos2UtNum(&x, &z, *position);

    xyz_t_move(&adjusted, position);
    if (valid && ((item >= 8 && item < 11) || (item >= 0x2514 && item < 0x251C))) {
        func_8090E8B0_jp(&xOffset, &zOffset, x, z);
        adjusted.x += xOffset;
        adjusted.z += zOffset;
    }
    xyz_t_move(out, &adjusted);
}

s32 func_8090E9C0_jp(xyz_t* out, xyz_t* position) {
    extern u16* func_8008A410_jp(s32, s32);
    extern void func_8090E8F4_jp(u16 item, xyz_t* out, xyz_t* position);
    s32 result = FALSE;
    UNUSED s32 padBefore;
    s32 x;
    s32 z;
    UNUSED s32 padAfter[1];
    u16* item;

    if (mFI_Wpos2UtNum(&x, &z, *position)) {
        item = func_8008A410_jp(x, z);
        if (item != NULL) {
            func_8090E8F4_jp(*item, out, position);
            result = TRUE;
        }
    }
    if (!result) {
        out->x = 0.0f;
        out->y = 0.0f;
        out->z = 0.0f;
    }
    return result;
}

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/actors/ovl_BgItem/bg_item/func_8090EA64_jp.s")

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/actors/ovl_BgItem/bg_item/func_8090EBFC_jp.s")

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/actors/ovl_BgItem/bg_item/func_8090EC54_jp.s")

void func_8090EE0C_jp(BgItemSetEntry* entry) {
    if (entry->active) {
        mFI_SetFG_common(entry->item, entry->position, TRUE);
        entry->active = FALSE;
        entry->unk_04 = 0;
        entry->unk_08 = 0;
    }
}

s32 func_8090EE74_jp(void) {
    s32 result = FALSE;

    if (mPr_GetMoneyPower() >= 100) {
        result = TRUE;
    } else if (fqrand() < 0.5f) {
        result = TRUE;
    }
    return result;
}

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/actors/ovl_BgItem/bg_item/func_8090EED4_jp.s")

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/actors/ovl_BgItem/bg_item/func_8090F098_jp.s")

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/actors/ovl_BgItem/bg_item/func_8090F28C_jp.s")

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/actors/ovl_BgItem/bg_item/func_8090F36C_jp.s")

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/actors/ovl_BgItem/bg_item/func_8090F3F0_jp.s")

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/actors/ovl_BgItem/bg_item/func_8090F630_jp.s")

s32 func_8090FB8C_jp(u16 item, void* data, xyz_t* position, s16 angle) {
    extern s32 func_8090F630_jp(u16, void*, xyz_t*, s16, xyz_t*, s32);
    xyz_t result;

    return func_8090F630_jp(item, data, position, angle, &result, 0);
}

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/actors/ovl_BgItem/bg_item/func_8090FBC8_jp.s")

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/actors/ovl_BgItem/bg_item/func_8090FD84_jp.s")

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/actors/ovl_BgItem/bg_item/func_8090FE70_jp.s")

s32 func_8090FFBC_jp(u16 item, xyz_t* position, u16 flags, u16 mode) {
    extern void func_8008A81C_jp(u16, s32, s32, s32);
    extern void func_8008C610_jp(s32, s32);
    extern s32 func_809100B4_jp(void*, u16, xyz_t*, u16, s32, s32, s32);
    UNUSED s32 pad;
    s32 x;
    s32 z;

    if (mFI_Wpos2UtNum(&x, &z, *position)) {
        func_8008A81C_jp(0xFFFF, x, z, 0);
        func_8008C610_jp(x, z);
    }
    return func_809100B4_jp(common_data.clip.unk_074->effectTable, item, position, flags, mode, 1, 0);
}

s32 func_80910064_jp(u16 item, xyz_t* position, u16 flags) {
    extern s32 func_809100B4_jp(void* table, u16 item, xyz_t* position, u16 flags, s32, s32, s32);

    return func_809100B4_jp(common_data.clip.unk_074->effectTable, item, position, flags, 0, 2, 0);
}

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/actors/ovl_BgItem/bg_item/func_809100B4_jp.s")

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/actors/ovl_BgItem/bg_item/func_80910338_jp.s")

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/actors/ovl_BgItem/bg_item/func_80910454_jp.s")

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/actors/ovl_BgItem/bg_item/func_80910660_jp.s")

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/actors/ovl_BgItem/bg_item/func_80910744_jp.s")

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/actors/ovl_BgItem/bg_item/func_809108F0_jp.s")

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/actors/ovl_BgItem/bg_item/func_80910A24_jp.s")

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/actors/ovl_BgItem/bg_item/func_80910BFC_jp.s")

void func_80910D34_jp(BgItemActionEntry* entry) {
    s32 i;

    for (i = 0; i < 3; i++, entry++) {
        if (entry->startDelay > 0) {
            entry->startDelay--;
            if (entry->startDelay == 0 && (entry->flags & 0x80)) {
                sAdo_OngenTrgStart(0x2A, &entry->position);
            }
        } else if (entry->update != NULL) {
            xyz_t_move(&entry->displacement, &ZeroVec);
            entry->update(entry);
        }
    }
}

void func_80910DF0_jp(BgItemActionEntry* entry) {
    s32 i;

    for (i = 0; i < 3; i++, entry++) {
        if (entry->update && entry->action != NULL) {
            entry->action(entry);
            entry->action = NULL;
        }
    }
}

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/actors/ovl_BgItem/bg_item/func_80910E58_jp.s")

void func_80910FB4_jp(BgItemActionEntry* entry) {
    if (entry->update) {
        entry->update = NULL;
        entry->unk_04 = 0;
        entry->action = NULL;
    }
}

void func_80910FD4_jp(BgItemActionEntry* entry) {
    if (entry->scale.x > 0.0f) {
        entry->scale.x -= 0.2f;
        entry->scale.y = entry->scale.x;
        entry->scale.z = entry->scale.x;
    } else {
        entry->update = NULL;
        entry->unk_04 = 0;
        entry->action = NULL;
    }
}

void func_80911020_jp(BgItemActionEntry* entry) {
    extern s32 func_80910064_jp(u16 item, xyz_t* position, u16 flags);
    extern void func_80910FD4_jp(BgItemActionEntry* entry);

    entry->scale.x = 1.0f;
    entry->scale.y = 1.0f;
    entry->scale.z = 1.0f;
    func_80910064_jp(entry->item, &entry->groundPosition, 0x17);
    entry->position.y = entry->groundPosition.y;
    entry->update = func_80910FD4_jp;
    entry->action = func_80910FB4_jp;
    entry->unk_5C = 0.0f;
    entry->unk_60 = 0.0f;
}

void func_80911094_jp(BgItemActionEntry* entry) {
    extern void func_809110F8_jp(BgItemActionEntry* entry);

    entry->transitionDelay--;
    if (entry->transitionDelay == 0) {
        if (entry->linkedActor != NULL) {
            xyz_t_move(&entry->linkedActor->world.pos, &entry->position);
        }
        entry->fadeDelay = 60;
        entry->update = func_809110F8_jp;
    }
}

void func_809110F8_jp(BgItemActionEntry* entry) {
    if (entry->fadeDelay > 0) {
        entry->fadeDelay--;
        entry->fadeProgress = 0;
        entry->fadeStep = 10;
    } else if (entry->fadeProgress < 256) {
        entry->opacity = 255 - entry->fadeProgress;
        entry->fadeProgress += entry->fadeStep;
    } else {
        entry->opacity = 0;
        entry->update = NULL;
        entry->unk_04 = 0;
        entry->action = NULL;
    }
}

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

s32 func_809141D0_jp(u16 item, s32 x, s32 z, u16 key) {
    extern s32 func_80914068_jp(BgItemGroundEffect*, u16, u16, xyz_t*, u16);
    xyz_t pos;
    u8* data = common_data.clip.unk_074->itemData;

    item -= 0x19;
    mFI_UtNum2CenterWpos(&pos, x, z);
    pos.y = mCoBG_GetBgY_OnlyCenter_FromWpos2(pos, -1.0f);
    mFI_SetFG_common(item, pos, FALSE);
    func_80914068_jp((BgItemGroundEffect*)(data + 0x125C4), 3, 0x11, &pos, key);
    return FALSE;
}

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

s32 func_80914EEC_jp(s32 kind) {
    s32 result = FALSE;

    if ((kind >= 24 && kind < 33) || kind == 5 || kind == 7) {
        result = TRUE;
    }
    return result;
}

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/actors/ovl_BgItem/bg_item/bIT_actor_move.s")

void bIT_actor_draw(Actor* thisx, Game_Play* game_play) {
    extern void func_80914A84_jp(Game_Play* game_play, void* data, void* table);
    extern u8 D_8091684C_jp[];
    BgItem* self = (BgItem*)thisx;

    func_80914A84_jp(game_play, self->unk_00174, D_8091684C_jp);
}
