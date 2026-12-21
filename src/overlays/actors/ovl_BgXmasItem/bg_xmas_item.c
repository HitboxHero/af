#include "bg_xmas_item.h"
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

void bXI_actor_ct(Actor* thisx, Game_Play* game_play);
void bXI_actor_dt(Actor* thisx, Game_Play* game_play);
void bXI_actor_move(Actor* thisx, Game_Play* game_play);
void bXI_actor_draw(Actor* thisx, Game_Play* game_play);

#if 0
ActorProfile BgXmasItem_Profile = {
    /* */ ACTOR_BG_XMAS_ITEM,
    /* */ ACTOR_PART_0,
    /* */ ACTOR_FLAG_10 | ACTOR_FLAG_20,
    /* */ 0x0000,
    /* */ OBJECT_38,
    /* */ sizeof(BgXmasItem),
    /* */ bXI_actor_ct,
    /* */ bXI_actor_dt,
    /* */ bXI_actor_move,
    /* */ bXI_actor_draw,
    /* */ NULL,
};
#endif

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/actors/ovl_BgXmasItem/bg_xmas_item/func_80902120_jp.s")

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/actors/ovl_BgXmasItem/bg_xmas_item/func_8090224C_jp.s")

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/actors/ovl_BgXmasItem/bg_xmas_item/func_80902430_jp.s")

void func_809025B4_jp(void) {
    if (common_data.clip.unk_074 != NULL) {
        zelda_free(common_data.clip.unk_074);
    }
}

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/actors/ovl_BgXmasItem/bg_xmas_item/func_809025E4_jp.s")

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/actors/ovl_BgXmasItem/bg_xmas_item/func_80902768_jp.s")

void func_809028A4_jp(void* unused, BgItemTimedEffect* effect) {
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

void func_809028F8_jp(Game_Play* game_play, void* data, BgItemTimedEffect* effect) {
    extern void func_80906F9C_jp(Game_Play*, void*, u16, xyz_t*, void*, f32*, s32, s32, s32, s32);
    extern u8 D_8010F4AC_jp[];
    extern f32 D_FLT_8090BBDC_jp[];
    s32 i;

    for (i = 0; i < 3; i++, effect++) {
        if (effect->active) {
            func_80906F9C_jp(game_play, data, effect->item, &effect->position, D_8010F4AC_jp, D_FLT_8090BBDC_jp, effect->ticks,
                 0, 0, 0);
        }
    }
}

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/actors/ovl_BgXmasItem/bg_xmas_item/func_809029AC_jp.s")

s32 func_80902D38_jp(void* table, xyz_t* position, s16 angle) {
    s32 result = FALSE;
    u16* item = mFI_GetUnitFG(*position);

    if (item != NULL) {
        extern s32 func_809029AC_jp(void* table, u16 item, xyz_t* position, s16 angle);

        result = func_809029AC_jp(table, *item, position, angle);
    }
    return result;
}

s32 func_80902DA8_jp(xyz_t* position, s16 angle) {
    return func_80902D38_jp(common_data.clip.unk_074->itemData + 0x12914, position, angle);
}

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/actors/ovl_BgXmasItem/bg_xmas_item/func_80902DF0_jp.s")

s32 func_80902F28_jp(Gfx** gfx, Color_RGBA8* unused) {
    gDPPipeSync((*gfx)++);
    gDPSetPrimColor((*gfx)++, 0, 128, 255, 255, 255, 255);
    return TRUE;
}

s32 func_80902F70_jp(Gfx** gfx, Color_RGBA8* color) {
    gDPPipeSync((*gfx)++);
    gDPSetPrimColor((*gfx)++, 0, 128, color->r, color->g, color->b, color->a);
    return TRUE;
}

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/actors/ovl_BgXmasItem/bg_xmas_item/func_80902FD8_jp.s")

void func_8090321C_jp(BgItemRestoreEntry* entry) {
    s32 i;

    for (i = 0; i < 5; i++, entry++) {
        if (entry->active != 0) {
            mFI_SetFG_common(entry->item - 7, entry->position, TRUE);
            entry->active = FALSE;
        }
    }
}

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/actors/ovl_BgXmasItem/bg_xmas_item/func_809032A4_jp.s")

void func_809034A0_jp(f32* xOffset, f32* zOffset, s32 x, s32 z) {
    extern f32 D_FLT_8090BB14_jp[4][4];
    extern f32 D_FLT_8090BB54_jp[4][4];

    *xOffset = D_FLT_8090BB14_jp[x & 3][z & 3];
    *zOffset = D_FLT_8090BB54_jp[x & 3][z & 3];
}

void func_809034E4_jp(u16 item, xyz_t* out, xyz_t* position) {
    s32 x;
    s32 z;
    f32 xOffset;
    f32 zOffset;
    xyz_t adjusted;
    s32 valid = mFI_Wpos2UtNum(&x, &z, *position);

    xyz_t_move(&adjusted, position);
    if (valid && ((item >= 8 && item < 11) || (item >= 0x2514 && item < 0x251C))) {
        func_809034A0_jp(&xOffset, &zOffset, x, z);
        adjusted.x += xOffset;
        adjusted.z += zOffset;
    }
    xyz_t_move(out, &adjusted);
}

s32 func_809035B0_jp(xyz_t* out, xyz_t* position) {
    extern u16* func_8008A410_jp(s32, s32);
    extern void func_809034E4_jp(u16 item, xyz_t* out, xyz_t* position);
    s32 result = FALSE;
    UNUSED s32 padBefore;
    s32 x;
    s32 z;
    UNUSED s32 padAfter[1];
    u16* item;

    if (mFI_Wpos2UtNum(&x, &z, *position)) {
        item = func_8008A410_jp(x, z);
        if (item != NULL) {
            func_809034E4_jp(*item, out, position);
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

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/actors/ovl_BgXmasItem/bg_xmas_item/func_80903654_jp.s")

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/actors/ovl_BgXmasItem/bg_xmas_item/func_809037EC_jp.s")

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/actors/ovl_BgXmasItem/bg_xmas_item/func_80903844_jp.s")

void func_809039FC_jp(BgItemSetEntry* entry) {
    if (entry->active) {
        mFI_SetFG_common(entry->item, entry->position, TRUE);
        entry->active = FALSE;
        entry->unk_04 = 0;
        entry->unk_08 = 0;
    }
}

s32 func_80903A64_jp(void) {
    s32 result = FALSE;

    if (mPr_GetMoneyPower() >= 100) {
        result = TRUE;
    } else if (fqrand() < 0.5f) {
        result = TRUE;
    }
    return result;
}

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/actors/ovl_BgXmasItem/bg_xmas_item/func_80903AC4_jp.s")

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/actors/ovl_BgXmasItem/bg_xmas_item/func_80903C88_jp.s")

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/actors/ovl_BgXmasItem/bg_xmas_item/func_80903E7C_jp.s")

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/actors/ovl_BgXmasItem/bg_xmas_item/func_80903F5C_jp.s")

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/actors/ovl_BgXmasItem/bg_xmas_item/func_80903FE0_jp.s")

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/actors/ovl_BgXmasItem/bg_xmas_item/func_80904220_jp.s")

s32 func_8090477C_jp(u16 item, void* data, xyz_t* position, s16 angle) {
    extern s32 func_80904220_jp(u16, void*, xyz_t*, s16, xyz_t*, s32);
    xyz_t result;

    return func_80904220_jp(item, data, position, angle, &result, 0);
}

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/actors/ovl_BgXmasItem/bg_xmas_item/func_809047B8_jp.s")

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/actors/ovl_BgXmasItem/bg_xmas_item/func_80904974_jp.s")

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/actors/ovl_BgXmasItem/bg_xmas_item/func_80904A60_jp.s")

s32 func_80904BAC_jp(u16 item, xyz_t* position, u16 flags, u16 mode) {
    extern void func_8008A81C_jp(u16, s32, s32, s32);
    extern void func_8008C610_jp(s32, s32);
    extern s32 func_80904CA4_jp(void*, u16, xyz_t*, u16, s32, s32, s32);
    UNUSED s32 pad;
    s32 x;
    s32 z;

    if (mFI_Wpos2UtNum(&x, &z, *position)) {
        func_8008A81C_jp(0xFFFF, x, z, 0);
        func_8008C610_jp(x, z);
    }
    return func_80904CA4_jp(common_data.clip.unk_074->effectTable, item, position, flags, mode, 1, 0);
}

s32 func_80904C54_jp(u16 item, xyz_t* position, u16 flags) {
    extern s32 func_80904CA4_jp(void* table, u16 item, xyz_t* position, u16 flags, s32, s32, s32);

    return func_80904CA4_jp(common_data.clip.unk_074->effectTable, item, position, flags, 0, 2, 0);
}

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/actors/ovl_BgXmasItem/bg_xmas_item/func_80904CA4_jp.s")

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/actors/ovl_BgXmasItem/bg_xmas_item/func_80904F28_jp.s")

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/actors/ovl_BgXmasItem/bg_xmas_item/func_80905044_jp.s")

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/actors/ovl_BgXmasItem/bg_xmas_item/func_80905250_jp.s")

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/actors/ovl_BgXmasItem/bg_xmas_item/func_80905334_jp.s")

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/actors/ovl_BgXmasItem/bg_xmas_item/func_809054E0_jp.s")

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/actors/ovl_BgXmasItem/bg_xmas_item/func_80905614_jp.s")

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/actors/ovl_BgXmasItem/bg_xmas_item/func_809057EC_jp.s")

void func_80905924_jp(BgItemActionEntry* entry) {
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

void func_809059E0_jp(BgItemActionEntry* entry) {
    s32 i;

    for (i = 0; i < 3; i++, entry++) {
        if (entry->update && entry->action != NULL) {
            entry->action(entry);
            entry->action = NULL;
        }
    }
}

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/actors/ovl_BgXmasItem/bg_xmas_item/func_80905A48_jp.s")

void func_80905BA4_jp(BgItemActionEntry* entry) {
    if (entry->update) {
        entry->update = NULL;
        entry->unk_04 = 0;
        entry->action = NULL;
    }
}

void func_80905BC4_jp(BgItemActionEntry* entry) {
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

void func_80905C10_jp(BgItemActionEntry* entry) {
    extern s32 func_80904C54_jp(u16 item, xyz_t* position, u16 flags);
    extern void func_80905BC4_jp(BgItemActionEntry* entry);

    entry->scale.x = 1.0f;
    entry->scale.y = 1.0f;
    entry->scale.z = 1.0f;
    func_80904C54_jp(entry->item, &entry->groundPosition, 0x17);
    entry->position.y = entry->groundPosition.y;
    entry->update = func_80905BC4_jp;
    entry->action = func_80905BA4_jp;
    entry->unk_5C = 0.0f;
    entry->unk_60 = 0.0f;
}

void func_80905C84_jp(BgItemActionEntry* entry) {
    extern void func_80905CE8_jp(BgItemActionEntry* entry);

    entry->transitionDelay--;
    if (entry->transitionDelay == 0) {
        if (entry->linkedActor != NULL) {
            xyz_t_move(&entry->linkedActor->world.pos, &entry->position);
        }
        entry->fadeDelay = 60;
        entry->update = func_80905CE8_jp;
    }
}

void func_80905CE8_jp(BgItemActionEntry* entry) {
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

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/actors/ovl_BgXmasItem/bg_xmas_item/func_80905D4C_jp.s")

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/actors/ovl_BgXmasItem/bg_xmas_item/func_80906168_jp.s")

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/actors/ovl_BgXmasItem/bg_xmas_item/func_809061E0_jp.s")

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/actors/ovl_BgXmasItem/bg_xmas_item/func_80906280_jp.s")

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/actors/ovl_BgXmasItem/bg_xmas_item/func_80906358_jp.s")

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/actors/ovl_BgXmasItem/bg_xmas_item/func_809064E0_jp.s")

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/actors/ovl_BgXmasItem/bg_xmas_item/func_809066D4_jp.s")

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/actors/ovl_BgXmasItem/bg_xmas_item/func_809068C8_jp.s")

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/actors/ovl_BgXmasItem/bg_xmas_item/func_80906A7C_jp.s")

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/actors/ovl_BgXmasItem/bg_xmas_item/func_80906B48_jp.s")

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/actors/ovl_BgXmasItem/bg_xmas_item/func_80906C30_jp.s")

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/actors/ovl_BgXmasItem/bg_xmas_item/func_80906CB8_jp.s")

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/actors/ovl_BgXmasItem/bg_xmas_item/func_80906F9C_jp.s")

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/actors/ovl_BgXmasItem/bg_xmas_item/func_80907070_jp.s")

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/actors/ovl_BgXmasItem/bg_xmas_item/func_809070B8_jp.s")

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/actors/ovl_BgXmasItem/bg_xmas_item/func_80907164_jp.s")

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/actors/ovl_BgXmasItem/bg_xmas_item/func_80907440_jp.s")

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/actors/ovl_BgXmasItem/bg_xmas_item/func_80907588_jp.s")

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/actors/ovl_BgXmasItem/bg_xmas_item/func_809078B4_jp.s")

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/actors/ovl_BgXmasItem/bg_xmas_item/func_80907930_jp.s")

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/actors/ovl_BgXmasItem/bg_xmas_item/func_80907AFC_jp.s")

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/actors/ovl_BgXmasItem/bg_xmas_item/func_80907B8C_jp.s")

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/actors/ovl_BgXmasItem/bg_xmas_item/func_80907C00_jp.s")

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/actors/ovl_BgXmasItem/bg_xmas_item/func_80907F34_jp.s")

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/actors/ovl_BgXmasItem/bg_xmas_item/func_80907FF4_jp.s")

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/actors/ovl_BgXmasItem/bg_xmas_item/func_809081E4_jp.s")

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/actors/ovl_BgXmasItem/bg_xmas_item/func_80908678_jp.s")

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/actors/ovl_BgXmasItem/bg_xmas_item/func_809086F8_jp.s")

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/actors/ovl_BgXmasItem/bg_xmas_item/func_8090876C_jp.s")

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/actors/ovl_BgXmasItem/bg_xmas_item/func_809087B8_jp.s")

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/actors/ovl_BgXmasItem/bg_xmas_item/func_80908814_jp.s")

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/actors/ovl_BgXmasItem/bg_xmas_item/func_809088F4_jp.s")

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/actors/ovl_BgXmasItem/bg_xmas_item/func_809089D4_jp.s")

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/actors/ovl_BgXmasItem/bg_xmas_item/func_80908A2C_jp.s")

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/actors/ovl_BgXmasItem/bg_xmas_item/func_80908B10_jp.s")

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/actors/ovl_BgXmasItem/bg_xmas_item/func_80908C58_jp.s")

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/actors/ovl_BgXmasItem/bg_xmas_item/func_80908CE8_jp.s")

s32 func_80908DC0_jp(u16 item, s32 x, s32 z, u16 key) {
    extern s32 func_80908C58_jp(BgItemGroundEffect*, u16, u16, xyz_t*, u16);
    xyz_t pos;
    u8* data = common_data.clip.unk_074->itemData;

    item -= 0x19;
    mFI_UtNum2CenterWpos(&pos, x, z);
    pos.y = mCoBG_GetBgY_OnlyCenter_FromWpos2(pos, -1.0f);
    mFI_SetFG_common(item, pos, FALSE);
    func_80908C58_jp((BgItemGroundEffect*)(data + 0x125C4), 3, 0x11, &pos, key);
    return FALSE;
}

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/actors/ovl_BgXmasItem/bg_xmas_item/func_80908E88_jp.s")

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/actors/ovl_BgXmasItem/bg_xmas_item/func_80908F20_jp.s")

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/actors/ovl_BgXmasItem/bg_xmas_item/func_80909058_jp.s")

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/actors/ovl_BgXmasItem/bg_xmas_item/func_80909194_jp.s")

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/actors/ovl_BgXmasItem/bg_xmas_item/func_8090922C_jp.s")

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/actors/ovl_BgXmasItem/bg_xmas_item/func_809093BC_jp.s")

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/actors/ovl_BgXmasItem/bg_xmas_item/func_8090955C_jp.s")

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/actors/ovl_BgXmasItem/bg_xmas_item/func_809095E8_jp.s")

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/actors/ovl_BgXmasItem/bg_xmas_item/func_80909674_jp.s")

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/actors/ovl_BgXmasItem/bg_xmas_item/bXI_actor_ct.s")

void bXI_actor_dt(Actor* thisx, Game_Play* game_play) {
    extern void func_809086F8_jp(Game_Play* game_play, Actor* actor, void* data);
    BgXmasItem* self = (BgXmasItem*)thisx;

    func_809086F8_jp(game_play, thisx, self->itemData);
    func_809025B4_jp();
}

s32 func_80909C48_jp(s32 kind) {
    s32 result = FALSE;

    if ((kind >= 23 && kind < 33) || kind == 5 || kind == 6) {
        result = TRUE;
    }
    return result;
}

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/actors/ovl_BgXmasItem/bg_xmas_item/bXI_actor_move.s")

void bXI_actor_draw(Actor* thisx, Game_Play* game_play) {
    extern void func_80909674_jp(Game_Play* game_play, void* data, void* table);
    extern u8 D_8090B914_jp[];
    BgXmasItem* self = (BgXmasItem*)thisx;

    func_80909674_jp(game_play, self->itemData, D_8090B914_jp);
}

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/actors/ovl_BgXmasItem/bg_xmas_item/func_80909E78_jp.s")
