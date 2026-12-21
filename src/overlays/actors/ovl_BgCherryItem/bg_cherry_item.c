#include "bg_cherry_item.h"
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

void bCI_actor_ct(Actor* thisx, Game_Play* game_play);
void bCI_actor_dt(Actor* thisx, Game_Play* game_play);
void bCI_actor_move(Actor* thisx, Game_Play* game_play);
void bCI_actor_draw(Actor* thisx, Game_Play* game_play);

#if 0
ActorProfile BgCherryItem_Profile = {
    /* */ ACTOR_BG_CHERRY_ITEM,
    /* */ ACTOR_PART_0,
    /* */ ACTOR_FLAG_10 | ACTOR_FLAG_20,
    /* */ 0x0000,
    /* */ OBJECT_36,
    /* */ sizeof(BgCherryItem),
    /* */ bCI_actor_ct,
    /* */ bCI_actor_dt,
    /* */ bCI_actor_move,
    /* */ bCI_actor_draw,
    /* */ NULL,
};
#endif

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/actors/ovl_BgCherryItem/bg_cherry_item/func_808EC1D0_jp.s")

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/actors/ovl_BgCherryItem/bg_cherry_item/func_808EC2FC_jp.s")

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/actors/ovl_BgCherryItem/bg_cherry_item/func_808EC4E0_jp.s")

void func_808EC664_jp(void) {
    if (common_data.clip.unk_074 != NULL) {
        zelda_free(common_data.clip.unk_074);
    }
}

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/actors/ovl_BgCherryItem/bg_cherry_item/func_808EC694_jp.s")

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/actors/ovl_BgCherryItem/bg_cherry_item/func_808EC818_jp.s")

void func_808EC954_jp(void* unused, BgItemTimedEffect* effect) {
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

void func_808EC9A8_jp(Game_Play* game_play, void* data, BgItemTimedEffect* effect) {
    extern void func_808F104C_jp(Game_Play*, void*, u16, xyz_t*, void*, f32*, s32, s32, s32, s32);
    extern u8 D_8010F4AC_jp[];
    extern f32 D_FLT_808F57EC_jp[];
    s32 i;

    for (i = 0; i < 3; i++, effect++) {
        if (effect->active) {
            func_808F104C_jp(game_play, data, effect->item, &effect->position, D_8010F4AC_jp, D_FLT_808F57EC_jp, effect->ticks,
                 0, 0, 0);
        }
    }
}

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/actors/ovl_BgCherryItem/bg_cherry_item/func_808ECA5C_jp.s")

s32 func_808ECDE8_jp(void* table, xyz_t* position, s16 angle) {
    s32 result = FALSE;
    u16* item = mFI_GetUnitFG(*position);

    if (item != NULL) {
        extern s32 func_808ECA5C_jp(void* table, u16 item, xyz_t* position, s16 angle);

        result = func_808ECA5C_jp(table, *item, position, angle);
    }
    return result;
}

s32 func_808ECE58_jp(xyz_t* position, s16 angle) {
    return func_808ECDE8_jp(common_data.clip.unk_074->itemData + 0x12914, position, angle);
}

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/actors/ovl_BgCherryItem/bg_cherry_item/func_808ECEA0_jp.s")

s32 func_808ECFD8_jp(Gfx** gfx, Color_RGBA8* unused) {
    gDPPipeSync((*gfx)++);
    gDPSetPrimColor((*gfx)++, 0, 128, 255, 255, 255, 255);
    return TRUE;
}

s32 func_808ED020_jp(Gfx** gfx, Color_RGBA8* color) {
    gDPPipeSync((*gfx)++);
    gDPSetPrimColor((*gfx)++, 0, 128, color->r, color->g, color->b, color->a);
    return TRUE;
}

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/actors/ovl_BgCherryItem/bg_cherry_item/func_808ED088_jp.s")

void func_808ED2CC_jp(BgItemRestoreEntry* entry) {
    s32 i;

    for (i = 0; i < 5; i++, entry++) {
        if (entry->active != 0) {
            mFI_SetFG_common(entry->item - 7, entry->position, TRUE);
            entry->active = FALSE;
        }
    }
}

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/actors/ovl_BgCherryItem/bg_cherry_item/func_808ED354_jp.s")

void func_808ED550_jp(f32* xOffset, f32* zOffset, s32 x, s32 z) {
    extern f32 D_FLT_808F5724_jp[4][4];
    extern f32 D_FLT_808F5764_jp[4][4];

    *xOffset = D_FLT_808F5724_jp[x & 3][z & 3];
    *zOffset = D_FLT_808F5764_jp[x & 3][z & 3];
}

void func_808ED594_jp(u16 item, xyz_t* out, xyz_t* position) {
    s32 x;
    s32 z;
    f32 xOffset;
    f32 zOffset;
    xyz_t adjusted;
    s32 valid = mFI_Wpos2UtNum(&x, &z, *position);

    xyz_t_move(&adjusted, position);
    if (valid && ((item >= 8 && item < 11) || (item >= 0x2514 && item < 0x251C))) {
        func_808ED550_jp(&xOffset, &zOffset, x, z);
        adjusted.x += xOffset;
        adjusted.z += zOffset;
    }
    xyz_t_move(out, &adjusted);
}

s32 func_808ED660_jp(xyz_t* out, xyz_t* position) {
    extern u16* func_8008A410_jp(s32, s32);
    extern void func_808ED594_jp(u16 item, xyz_t* out, xyz_t* position);
    s32 result = FALSE;
    UNUSED s32 padBefore;
    s32 x;
    s32 z;
    UNUSED s32 padAfter[1];
    u16* item;

    if (mFI_Wpos2UtNum(&x, &z, *position)) {
        item = func_8008A410_jp(x, z);
        if (item != NULL) {
            func_808ED594_jp(*item, out, position);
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

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/actors/ovl_BgCherryItem/bg_cherry_item/func_808ED704_jp.s")

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/actors/ovl_BgCherryItem/bg_cherry_item/func_808ED89C_jp.s")

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/actors/ovl_BgCherryItem/bg_cherry_item/func_808ED8F4_jp.s")

void func_808EDAAC_jp(BgItemSetEntry* entry) {
    if (entry->active) {
        mFI_SetFG_common(entry->item, entry->position, TRUE);
        entry->active = FALSE;
        entry->unk_04 = 0;
        entry->unk_08 = 0;
    }
}

s32 func_808EDB14_jp(void) {
    s32 result = FALSE;

    if (mPr_GetMoneyPower() >= 100) {
        result = TRUE;
    } else if (fqrand() < 0.5f) {
        result = TRUE;
    }
    return result;
}

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/actors/ovl_BgCherryItem/bg_cherry_item/func_808EDB74_jp.s")

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/actors/ovl_BgCherryItem/bg_cherry_item/func_808EDD38_jp.s")

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/actors/ovl_BgCherryItem/bg_cherry_item/func_808EDF2C_jp.s")

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/actors/ovl_BgCherryItem/bg_cherry_item/func_808EE00C_jp.s")

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/actors/ovl_BgCherryItem/bg_cherry_item/func_808EE090_jp.s")

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/actors/ovl_BgCherryItem/bg_cherry_item/func_808EE2D0_jp.s")

s32 func_808EE82C_jp(u16 item, void* data, xyz_t* position, s16 angle) {
    extern s32 func_808EE2D0_jp(u16, void*, xyz_t*, s16, xyz_t*, s32);
    xyz_t result;

    return func_808EE2D0_jp(item, data, position, angle, &result, 0);
}

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/actors/ovl_BgCherryItem/bg_cherry_item/func_808EE868_jp.s")

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/actors/ovl_BgCherryItem/bg_cherry_item/func_808EEA24_jp.s")

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/actors/ovl_BgCherryItem/bg_cherry_item/func_808EEB10_jp.s")

s32 func_808EEC5C_jp(u16 item, xyz_t* position, u16 flags, u16 mode) {
    extern void func_8008A81C_jp(u16, s32, s32, s32);
    extern void func_8008C610_jp(s32, s32);
    extern s32 func_808EED54_jp(void*, u16, xyz_t*, u16, s32, s32, s32);
    UNUSED s32 pad;
    s32 x;
    s32 z;

    if (mFI_Wpos2UtNum(&x, &z, *position)) {
        func_8008A81C_jp(0xFFFF, x, z, 0);
        func_8008C610_jp(x, z);
    }
    return func_808EED54_jp(common_data.clip.unk_074->effectTable, item, position, flags, mode, 1, 0);
}

s32 func_808EED04_jp(u16 item, xyz_t* position, u16 flags) {
    extern s32 func_808EED54_jp(void* table, u16 item, xyz_t* position, u16 flags, s32, s32, s32);

    return func_808EED54_jp(common_data.clip.unk_074->effectTable, item, position, flags, 0, 2, 0);
}

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/actors/ovl_BgCherryItem/bg_cherry_item/func_808EED54_jp.s")

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/actors/ovl_BgCherryItem/bg_cherry_item/func_808EEFD8_jp.s")

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/actors/ovl_BgCherryItem/bg_cherry_item/func_808EF0F4_jp.s")

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/actors/ovl_BgCherryItem/bg_cherry_item/func_808EF300_jp.s")

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/actors/ovl_BgCherryItem/bg_cherry_item/func_808EF3E4_jp.s")

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/actors/ovl_BgCherryItem/bg_cherry_item/func_808EF590_jp.s")

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/actors/ovl_BgCherryItem/bg_cherry_item/func_808EF6C4_jp.s")

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/actors/ovl_BgCherryItem/bg_cherry_item/func_808EF89C_jp.s")

void func_808EF9D4_jp(BgItemActionEntry* entry) {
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

void func_808EFA90_jp(BgItemActionEntry* entry) {
    s32 i;

    for (i = 0; i < 3; i++, entry++) {
        if (entry->update && entry->action != NULL) {
            entry->action(entry);
            entry->action = NULL;
        }
    }
}

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/actors/ovl_BgCherryItem/bg_cherry_item/func_808EFAF8_jp.s")

void func_808EFC54_jp(BgItemActionEntry* entry) {
    if (entry->update) {
        entry->update = NULL;
        entry->unk_04 = 0;
        entry->action = NULL;
    }
}

void func_808EFC74_jp(BgItemActionEntry* entry) {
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

void func_808EFCC0_jp(BgItemActionEntry* entry) {
    extern s32 func_808EED04_jp(u16 item, xyz_t* position, u16 flags);
    extern void func_808EFC74_jp(BgItemActionEntry* entry);

    entry->scale.x = 1.0f;
    entry->scale.y = 1.0f;
    entry->scale.z = 1.0f;
    func_808EED04_jp(entry->item, &entry->groundPosition, 0x17);
    entry->position.y = entry->groundPosition.y;
    entry->update = func_808EFC74_jp;
    entry->action = func_808EFC54_jp;
    entry->unk_5C = 0.0f;
    entry->unk_60 = 0.0f;
}

void func_808EFD34_jp(BgItemActionEntry* entry) {
    extern void func_808EFD98_jp(BgItemActionEntry* entry);

    entry->transitionDelay--;
    if (entry->transitionDelay == 0) {
        if (entry->linkedActor != NULL) {
            xyz_t_move(&entry->linkedActor->world.pos, &entry->position);
        }
        entry->fadeDelay = 60;
        entry->update = func_808EFD98_jp;
    }
}

void func_808EFD98_jp(BgItemActionEntry* entry) {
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

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/actors/ovl_BgCherryItem/bg_cherry_item/func_808EFDFC_jp.s")

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/actors/ovl_BgCherryItem/bg_cherry_item/func_808F0218_jp.s")

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/actors/ovl_BgCherryItem/bg_cherry_item/func_808F0290_jp.s")

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/actors/ovl_BgCherryItem/bg_cherry_item/func_808F0330_jp.s")

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/actors/ovl_BgCherryItem/bg_cherry_item/func_808F0408_jp.s")

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/actors/ovl_BgCherryItem/bg_cherry_item/func_808F0590_jp.s")

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/actors/ovl_BgCherryItem/bg_cherry_item/func_808F0784_jp.s")

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/actors/ovl_BgCherryItem/bg_cherry_item/func_808F0978_jp.s")

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/actors/ovl_BgCherryItem/bg_cherry_item/func_808F0B2C_jp.s")

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/actors/ovl_BgCherryItem/bg_cherry_item/func_808F0BF8_jp.s")

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/actors/ovl_BgCherryItem/bg_cherry_item/func_808F0CE0_jp.s")

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/actors/ovl_BgCherryItem/bg_cherry_item/func_808F0D68_jp.s")

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/actors/ovl_BgCherryItem/bg_cherry_item/func_808F104C_jp.s")

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/actors/ovl_BgCherryItem/bg_cherry_item/func_808F1120_jp.s")

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/actors/ovl_BgCherryItem/bg_cherry_item/func_808F1168_jp.s")

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/actors/ovl_BgCherryItem/bg_cherry_item/func_808F1214_jp.s")

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/actors/ovl_BgCherryItem/bg_cherry_item/func_808F14F0_jp.s")

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/actors/ovl_BgCherryItem/bg_cherry_item/func_808F1638_jp.s")

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/actors/ovl_BgCherryItem/bg_cherry_item/func_808F1964_jp.s")

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/actors/ovl_BgCherryItem/bg_cherry_item/func_808F19E0_jp.s")

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/actors/ovl_BgCherryItem/bg_cherry_item/func_808F1BAC_jp.s")

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/actors/ovl_BgCherryItem/bg_cherry_item/func_808F1C3C_jp.s")

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/actors/ovl_BgCherryItem/bg_cherry_item/func_808F1CB0_jp.s")

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/actors/ovl_BgCherryItem/bg_cherry_item/func_808F1FE4_jp.s")

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/actors/ovl_BgCherryItem/bg_cherry_item/func_808F20A4_jp.s")

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/actors/ovl_BgCherryItem/bg_cherry_item/func_808F2294_jp.s")

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/actors/ovl_BgCherryItem/bg_cherry_item/func_808F2728_jp.s")

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/actors/ovl_BgCherryItem/bg_cherry_item/func_808F27A8_jp.s")

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/actors/ovl_BgCherryItem/bg_cherry_item/func_808F281C_jp.s")

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/actors/ovl_BgCherryItem/bg_cherry_item/func_808F2868_jp.s")

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/actors/ovl_BgCherryItem/bg_cherry_item/func_808F28C4_jp.s")

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/actors/ovl_BgCherryItem/bg_cherry_item/func_808F29A4_jp.s")

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/actors/ovl_BgCherryItem/bg_cherry_item/func_808F2A84_jp.s")

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/actors/ovl_BgCherryItem/bg_cherry_item/func_808F2ADC_jp.s")

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/actors/ovl_BgCherryItem/bg_cherry_item/func_808F2BC0_jp.s")

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/actors/ovl_BgCherryItem/bg_cherry_item/func_808F2D08_jp.s")

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/actors/ovl_BgCherryItem/bg_cherry_item/func_808F2D98_jp.s")

s32 func_808F2E70_jp(u16 item, s32 x, s32 z, u16 key) {
    extern s32 func_808F2D08_jp(BgItemGroundEffect*, u16, u16, xyz_t*, u16);
    xyz_t pos;
    u8* data = common_data.clip.unk_074->itemData;

    item -= 0x19;
    mFI_UtNum2CenterWpos(&pos, x, z);
    pos.y = mCoBG_GetBgY_OnlyCenter_FromWpos2(pos, -1.0f);
    mFI_SetFG_common(item, pos, FALSE);
    func_808F2D08_jp((BgItemGroundEffect*)(data + 0x125C4), 3, 0x11, &pos, key);
    return FALSE;
}

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/actors/ovl_BgCherryItem/bg_cherry_item/func_808F2F38_jp.s")

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/actors/ovl_BgCherryItem/bg_cherry_item/func_808F2FD0_jp.s")

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/actors/ovl_BgCherryItem/bg_cherry_item/func_808F3108_jp.s")

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/actors/ovl_BgCherryItem/bg_cherry_item/func_808F3244_jp.s")

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/actors/ovl_BgCherryItem/bg_cherry_item/func_808F32DC_jp.s")

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/actors/ovl_BgCherryItem/bg_cherry_item/func_808F346C_jp.s")

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/actors/ovl_BgCherryItem/bg_cherry_item/func_808F360C_jp.s")

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/actors/ovl_BgCherryItem/bg_cherry_item/func_808F3698_jp.s")

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/actors/ovl_BgCherryItem/bg_cherry_item/func_808F3724_jp.s")

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/actors/ovl_BgCherryItem/bg_cherry_item/bCI_actor_ct.s")

void bCI_actor_dt(Actor* thisx, Game_Play* game_play) {
    extern void func_808F27A8_jp(Game_Play* game_play, Actor* actor, void* data);
    BgCherryItem* self = (BgCherryItem*)thisx;

    func_808F27A8_jp(game_play, thisx, self->unk_00174);
    func_808EC664_jp();
}

s32 func_808F3BB0_jp(s32 kind) {
    s32 result = FALSE;

    if ((kind >= 24 && kind < 33) || kind == 5 || kind == 7) {
        result = TRUE;
    }
    return result;
}

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/actors/ovl_BgCherryItem/bg_cherry_item/bCI_actor_move.s")

void bCI_actor_draw(Actor* thisx, Game_Play* game_play) {
    extern void func_808F3724_jp(Game_Play* game_play, void* data, void* table);
    extern u8 D_808F5524_jp[];
    BgCherryItem* self = (BgCherryItem*)thisx;

    func_808F3724_jp(game_play, self->unk_00174, D_808F5524_jp);
}
