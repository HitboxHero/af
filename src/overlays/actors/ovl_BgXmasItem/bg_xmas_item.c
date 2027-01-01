#define bIT_common_bury_after func_80903AC4_jp
#define bIT_common_hole_throw func_80903C88_jp
#define bIT_actor_drop_move_fly_destruct func_80903E7C_jp
#define bIT_actor_drop_entry func_809057EC_jp
#define bIT_actor_drop_entry_main func_80903FE0_jp
#define bIT_actor_shin_effect_entry func_80903654_jp
#define bit_cmn_s_single_draw_loop_type1 func_80906280_jp
#define bit_cmn_single_drawS func_80906F9C_jp
#define bit_cmn_single_drawS_shadow func_80906A7C_jp
#define bIT_actor_pit_exit func_80908E88_jp
#define bIT_actor_pit_fall func_80908CE8_jp
#include "bg_xmas_item.h"
#define bg_item_common_draw_item_shadow func_8090922C_jp
#include "m_actor_dlftbls.h"
#include "m_object.h"
#include "m_common_data.h"
#include "m_field_info.h"
#include "m_name_table.h"
#include "m_player_lib.h"
#include "m_collision_bg.h"
#include "audio.h"
#include "sys_math3d.h"
#include "m_malloc.h"
#include "libc64/qrand.h"
#include "bg_item_common.h"
#include "bg_item_native_clip.h"

#include "6E3240.h"

typedef struct BgItemFruitDrop {
    u16 sourceTree;
    u16 droppedItem;
    u16 replacementTree;
    s16 count;
} BgItemFruitDrop;
typedef char BgItemFruitDropSizeCheck[(sizeof(BgItemFruitDrop) == 8) ? 1 : -1];
extern BgItemFruitDrop D_8090BCBC_jp[13];
extern s32 func_80904220_jp(u16, s32, s32, s16, xyz_t*, Actor*);
#include "m_field_item_table.h"
#include "libc/math.h"
#include "sys_matrix.h"
#include "m_skin_matrix.h"
#include "683030.h"
#include "overlays/gamestates/ovl_play/m_play.h"

#define bIT_actor_drop_move_plant func_80905A48_jp
#define bg_item_common_draw_item func_809093BC_jp
#define bg_item_common_draw func_80909674_jp
/* Shared source names, preserving the original N64 linker identities. */
#define bit_cmn_single_draw_loop_type1 func_80906358_jp
#define bg_item_common_draw_loop_type1 func_80908F20_jp
#define bIT_actor_pit_entry func_80907440_jp
#define bg_item_common_move func_80908B10_jp
#define bg_item_common_draw_check func_80908A2C_jp
#define bg_item_common_palload func_809032A4_jp
#define bIT_common_clear_treeatr func_809070B8_jp
#define bIT_copy_vtx func_80902120_jp
#define bIT_actor_pit_entry_del func_80908C58_jp
#define bIT_actor_ten_coin_move func_80902DF0_jp
#define bg_item_common_renew_draw_and_crs_data_perfect func_80908678_jp
#define bg_item_common_set_draw_tbl func_80907F34_jp
#define bg_item_common_draw_item_body func_80909194_jp
#define bIT_common_info_tbl_copy func_80907070_jp
#define bIT_clip_dt func_809025B4_jp
#define bIT_actor_fade_move func_809028A4_jp
#define bIT_actor_fade_draw func_809028F8_jp
#define bIT_actor_ten_coin_entry func_80902D38_jp
#define bg_item_ten_coin_entry_ex func_80902DA8_jp
#define bIT_actor_ten_coin_draw_af func_80902F28_jp
#define bIT_actor_ten_coin_draw_bf func_80902F70_jp
#define bIT_actor_ten_coin_destruct func_8090321C_jp
#define bIT_actor_rand_pos_get_blk_correct func_809034A0_jp
#define bIT_actor_rand_pos_get_plus func_809034E4_jp
#define bIT_actor_rand_pos_get func_809035B0_jp
#define bIT_actor_drop_move_plant_destruct func_809039FC_jp
#define bIT_common_moneytree_check func_80903A64_jp
#define bIT_actor_dig_hole_effect_entry func_80904BAC_jp
#define bIT_actor_bury_hole_effect_entry func_80904C54_jp
#define bIT_actor_drop_move func_80905924_jp
#define bIT_actor_drop_destruct func_809059E0_jp
#define bIT_actor_drop_move_bury_destruct func_80905BA4_jp
#define bIT_actor_drop_move_bury func_80905BC4_jp
#define bIT_actor_drop_move_bury_change func_80905C10_jp
#define bIT_actor_drop_wait_bee func_80905C84_jp
#define bIT_actor_drop_move_wait func_80905CE8_jp
#define bIT_actor_pit_fall_stop func_80908DC0_jp
#define bg_item_talking_display_limit_check func_80909C48_jp
#define bIT_actor_fade_entry func_80902768_jp
#define bIT_actor_shin_effect_check func_809037EC_jp
#define bIT_actor_hole_effect_destruct func_80904F28_jp
#define bIT_actor_drop_draw func_80906168_jp
#define bIT_actor_drop_draw_nrm func_809061E0_jp
#define bIT_actor_pit_destruct func_809078B4_jp
#define bg_item_common_chg_BGDataR func_80907AFC_jp
#define bg_item_common_outPutData func_80907B8C_jp
#define bg_item_common_destruct func_809086F8_jp
#define bg_item_common_culling_check func_8090876C_jp
#define bg_item_common_culling_check_talk func_809087B8_jp
#define bg_item_common_culling_check_loop func_80908814_jp
#define bg_item_common_culling_check_talk_loop func_809088F4_jp
#define bg_item_common_check_talk_tree func_809089D4_jp
#define bIT_actor_pit_draw_nrm func_8090955C_jp
#define bIT_actor_pit_draw func_809095E8_jp
extern s32 bIT_common_bury_after(u16, u16, xyz_t*, u16*);
extern void func_8008C650_jp(xyz_t);
extern s32 bIT_actor_drop_entry(BgItemActionEntry*, u16, xyz_t*, xyz_t*, u16);
extern u8 D_8010F4AC_jp[];
extern u16* func_8008A410_jp(s32,s32);
extern void func_80903C88_jp(u16,u16,xyz_t*,s32);
extern void bit_cmn_single_drawS(Game_Play*,BgItemCommonInfo*,u16,xyz_t*,void*,f32*,u8,s32,s32,s32);
extern s32 func_80907930_jp(BgItemCommonData*,s32,s32);
s32 bIT_actor_fade_entry(u16 item, xyz_t* pos);
s32 bIT_actor_shin_effect_check(BgItemShineEffect* shine);
void bIT_actor_hole_effect_destruct(BgItemHoleEffect* hole);
void bIT_actor_drop_draw(Game_Play* play, void* info, BgItemActionEntry* entry);
void bIT_actor_drop_draw_nrm(Game_Play* play, void* info, BgItemActionEntry* entry);
void bIT_actor_pit_destruct(BgItemGroundEffect* pit);
void bg_item_common_chg_BGDataR(BgItemCommonData* common);
void bg_item_common_outPutData(Game_Play* play, BgItemDrawPosition* drawPos, s16 next, s32 gfxIndex, const xyz_t* pos);
void bg_item_common_destruct(Game_Play* play, Actor* actor, void* data);
s32 bg_item_common_culling_check(Game_Play* play, Actor* actor, xyz_t* pos);
s32 bg_item_common_culling_check_talk(Game_Play* play, Actor* actor, xyz_t* pos);
void bg_item_common_culling_check_loop(Game_Play* play, Actor* actor, BgItemDrawPosition* drawPos);
void bg_item_common_culling_check_talk_loop(Game_Play* play, Actor* actor, BgItemDrawPosition* drawPos);
s32 bg_item_common_check_talk_tree(BgItemCommonData* common, s32 idx);
s32 func_80908C58_jp(BgItemGroundEffect* pit, u16 mode, u16 holeItem, xyz_t* pos, u16 key);
void bIT_actor_pit_draw_nrm(Game_Play* play, void* info, BgItemGroundEffect* pit, s32 before, s32 after, s32 color);
void bIT_actor_pit_draw(Game_Play* play, void* info, BgItemGroundEffect* pit);

#define bIT_actor_shin_effect_move func_80903844_jp
s32 bIT_actor_shin_effect_move(Game_Play*,BgItemShineEffect*);
void bXI_actor_ct(Actor* thisx, Game_Play* game_play);
void bXI_actor_dt(Actor* thisx, Game_Play* game_play);
void bXI_actor_move(Actor* thisx, Game_Play* game_play);
void bXI_actor_draw(Actor* thisx, Game_Play* game_play);

#include "gfx.h"
#include "m_rcp.h"
#include "gfxalloc.h"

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

void bIT_copy_vtx(Vtx* dst, Vtx* src, u32 count, u8* fixTable, s32 displacement) {
    for (; count != 0; fixTable++, count--, src++, dst++) {
        *dst = *src;
        if (*fixTable == 1) {
            dst->v.ob[0] = src->v.ob[0] + displacement;
        } else {
            dst->v.ob[0] = src->v.ob[0];
        }
    }
}

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/actors/ovl_BgXmasItem/bg_xmas_item/func_8090224C_jp.s")


#define bIT_clip_ct func_80902430_jp
#define season_shadow func_8090224C_jp
#define season_draw func_80906C30_jp
#define season_player_drop func_80905334_jp
#define season_cut_count func_80904974_jp
#define season_dig func_80904BAC_jp
#define season_bury func_80904C54_jp
#define season_fly func_80905614_jp
#define season_drop_v1 func_809054E0_jp
#define season_fruit_drop func_80904A60_jp
#define season_pit_fall func_80908CE8_jp
#define season_pit_stop func_80908DC0_jp
#define season_pit_exit func_80908E88_jp
#define season_rand_pos func_809035B0_jp
#define season_coin func_80902DA8_jp
#define season_fruit_set func_8090477C_jp
#define season_fade func_80902768_jp
#define SEASON_COMMON_OFFSET 0x1384
/* Callback signatures retain the original JP call shapes. */
extern void season_shadow(
    Game_Play*, struct ShadowData*, s32
);

extern void season_draw(
    Game_Play*, u16, xyz_t*, f32, s32, s32, s32
);

extern s32 season_player_drop(
    Game_Play*, u16, s32, s32
);

extern s32 season_cut_count(Game_Play*, s32, s32);

extern s32 season_dig(u16, xyz_t*, u16, u16);
extern s32 season_bury(u16, xyz_t*, u16);
extern void season_fly(u16, xyz_t*, s16);

extern s32 season_drop_v1(u16, xyz_t*, xyz_t*);
extern void season_fruit_drop(u16, s32, s32, xyz_t*);

extern s32 season_pit_fall(u16, s32, s32, u16);
extern s32 season_pit_stop(u16, s32, s32, u16);
extern s32 season_pit_exit(u16, s32, s32, u16);

extern s32 season_rand_pos(xyz_t*, xyz_t*);
extern s32 season_coin(xyz_t*, s16);

extern s32 season_fruit_set(
    u16, s32, s32, s16
);

extern s32 season_fade(u16, xyz_t*);
#define SEASON_CLIP \
    ((NativeSeasonClip*)common_data.clip.unk_074)

#define SEASON_COMMON(actor) \
    ((BgItemCommonData*)((u8*)(actor) + SEASON_COMMON_OFFSET))

void bIT_clip_ct(Actor* actor) {
    if (common_data.clip.unk_074 == NULL) {
        common_data.clip.unk_074 = zelda_malloc(sizeof(NativeSeasonClip));

        SEASON_CLIP->shadow = season_shadow;
        SEASON_CLIP->singleDraw = season_draw;
        SEASON_CLIP->playerDrop = season_player_drop;
        SEASON_CLIP->cutCount = season_cut_count;
        SEASON_CLIP->dig = season_dig;
        SEASON_CLIP->bury = season_bury;
        SEASON_CLIP->fly = season_fly;
        SEASON_CLIP->dropV1 = season_drop_v1;
        SEASON_CLIP->fruitDrop = season_fruit_drop;
        SEASON_CLIP->pitFall = season_pit_fall;
        SEASON_CLIP->pitStop = season_pit_stop;
        SEASON_CLIP->pitExit = season_pit_exit;
        SEASON_CLIP->randPos = season_rand_pos;
        SEASON_CLIP->coin = season_coin;
        SEASON_CLIP->fruitSet = season_fruit_set;
        SEASON_CLIP->fade = season_fade;

        SEASON_CLIP->drop = SEASON_COMMON(actor)->drop;
        SEASON_CLIP->hole = SEASON_COMMON(actor)->hole;
        SEASON_CLIP->common = SEASON_COMMON(actor);
        SEASON_CLIP->actor = actor;
    }
}
#undef SEASON_CLIP
#undef SEASON_COMMON
#undef SEASON_COMMON_OFFSET

void bIT_clip_dt(void) {
    if (common_data.clip.unk_074 != NULL) {
        zelda_free(common_data.clip.unk_074);
    }
}

extern f32 D_8090BB94_jp[18];
extern s32 func_800721E4_jp(xyz_t);

/* The first two native spatial lookups do not consume the Y coordinate. */

#define mFI_search_unit_around_high func_809025E4_jp

s32 mFI_search_unit_around_high(xyz_t* pos, u16 item, xyz_t* curPos) {
    xyz_t checkPos;
    u16* fg;
    f32* offsets = D_8090BB94_jp;
    s32 i = 9;
    s32 result = FALSE;

    while (i != 0) {
        i--;

        checkPos.x = offsets[i * 2] + pos->x;
        checkPos.z = offsets[i * 2 + 1] + pos->z;

        fg = mFI_GetUnitFG(checkPos);
        checkPos.y =
            mCoBG_GetBgY_OnlyCenter_FromWpos2(checkPos, 0.0f);

        if (fg != NULL && *fg == item &&
            checkPos.y <= curPos->y + 40.0f &&
            checkPos.y >= curPos->y - 40.0f &&
            func_800721E4_jp(checkPos)) {
            xyz_t_move(pos, &checkPos);
            result = TRUE;
            break;
        }
    }

    return result;
}

s32 bIT_actor_fade_entry(u16 item, xyz_t* pos) {
    BgItemTimedEffect* fade = ((BgItemCommonData*)common_data.clip.unk_074->itemData)->fade;
    u8 minAlpha = 255;
    BgItemTimedEffect* selected = NULL;
    s32 i;
    for (i = 0; i < 3; i++, fade++) {
        if (fade->active == 0) {
            selected = fade;
            break;
        } else if (fade->active == 1 && fade->ticks < minAlpha) {
            minAlpha = fade->ticks;
            selected = fade;
        }
    }
    if (selected != NULL) {
        selected->active = 1;
        selected->item = item;
        selected->ticks = 255;
        mFI_Wpos2UtCenterWpos(&selected->position, *pos);
        selected->position.y = mCoBG_GetBgY_OnlyCenter_FromWpos2(selected->position, -1.0f);
        selected->frames = 0;
        mFI_SetFG_common(EMPTY_NO, selected->position, TRUE);
        return TRUE;
    }
    return FALSE;
}

void bIT_actor_fade_move(void* unused, BgItemTimedEffect* effect) {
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

void bIT_actor_fade_draw(Game_Play* game_play, void* data, BgItemTimedEffect* effect) {
    extern u8 D_8010F4AC_jp[];
    extern f32 D_FLT_8090BBDC_jp[];
    s32 i;

    for (i = 0; i < 3; i++, effect++) {
        if (effect->active) {
            bit_cmn_single_drawS(game_play, data, effect->item, &effect->position, D_8010F4AC_jp, D_FLT_8090BBDC_jp, effect->ticks,
                 0, 0, 0);
        }
    }
}

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/actors/ovl_BgXmasItem/bg_xmas_item/func_809029AC_jp.s")

s32 bIT_actor_ten_coin_entry(void* table, xyz_t* position, s16 angle) {
    s32 result = FALSE;
    u16* item = mFI_GetUnitFG(*position);

    if (item != NULL) {
        extern s32 func_809029AC_jp(void* table, u16 item, xyz_t* position, s16 angle);

        result = func_809029AC_jp(table, *item, position, angle);
    }
    return result;
}

s32 bg_item_ten_coin_entry_ex(xyz_t* position, s16 angle) {
    return bIT_actor_ten_coin_entry(common_data.clip.unk_074->itemData + 0x12914, position, angle);
}

void bIT_actor_ten_coin_move(Game_Play* play, BgItemRestoreEntry* entry) {
    s32 save;
    s32 cmp0;
    s32 cmp1;
    s32 i;
    for (i = 0; i < 5; i++, entry++) {
        if (entry->active != 0) {
            if (entry->active == 1) {
                entry->swingTimer--;
                if (entry->swingTimer < 0) {
                    entry->swingTimer = 0;
                }
                save = entry->swingAngle;
                entry->swingAngle += entry->swingStep;
                cmp1 = entry->swingAngle >= 0 ? 1 : -1;
                cmp0 = save >= 0 ? 1 : -1;
                if (cmp0 != cmp1) {
                    entry->swingAngle = 0;
                    entry->active = 2;
                }
            }
            if (entry->leftFrames > 0) {
                entry->leftFrames--;
            }
            if (entry->leftFrames <= 0 && entry->active == 2) {
                mFI_SetFG_common(entry->item - 7, entry->position, TRUE);
                entry->active = 0;
            }
        }
    }
}

s32 bIT_actor_ten_coin_draw_af(Gfx** gfx, Color_RGBA8* unused) {
    gDPPipeSync((*gfx)++);
    gDPSetPrimColor((*gfx)++, 0, 128, 255, 255, 255, 255);
    return TRUE;
}

s32 bIT_actor_ten_coin_draw_bf(Gfx** gfx, Color_RGBA8* color) {
    gDPPipeSync((*gfx)++);
    gDPSetPrimColor((*gfx)++, 0, 128, color->r, color->g, color->b, color->a);
    return TRUE;
}

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/actors/ovl_BgXmasItem/bg_xmas_item/func_80902FD8_jp.s")

void bIT_actor_ten_coin_destruct(BgItemRestoreEntry* entry) {
    s32 i;

    for (i = 0; i < 5; i++, entry++) {
        if (entry->active != 0) {
            mFI_SetFG_common(entry->item - 7, entry->position, TRUE);
            entry->active = FALSE;
        }
    }
}

void bg_item_common_palload(Gfx** gfx, u16** palettes) {
    s32 i;
    for (i = 0; i < 7; i++) {
        gDPLoadTLUT_pal16((*gfx)++, i, palettes[i]);
    }
}

void bIT_actor_rand_pos_get_blk_correct(f32* xOffset, f32* zOffset, s32 x, s32 z) {
    extern f32 D_FLT_8090BB14_jp[4][4];
    extern f32 D_FLT_8090BB54_jp[4][4];

    *xOffset = D_FLT_8090BB14_jp[x & 3][z & 3];
    *zOffset = D_FLT_8090BB54_jp[x & 3][z & 3];
}

void bIT_actor_rand_pos_get_plus(u16 item, xyz_t* out, xyz_t* position) {
    s32 x;
    s32 z;
    f32 xOffset;
    f32 zOffset;
    xyz_t adjusted;
    s32 valid = mFI_Wpos2UtNum(&x, &z, *position);

    xyz_t_move(&adjusted, position);
    if (valid && ((item >= 8 && item < 11) || (item >= 0x2514 && item < 0x251C))) {
        bIT_actor_rand_pos_get_blk_correct(&xOffset, &zOffset, x, z);
        adjusted.x += xOffset;
        adjusted.z += zOffset;
    }
    xyz_t_move(out, &adjusted);
}

s32 bIT_actor_rand_pos_get(xyz_t* out, xyz_t* position) {
    extern u16* func_8008A410_jp(s32, s32);
    extern void bIT_actor_rand_pos_get_plus(u16 item, xyz_t* out, xyz_t* position);
    s32 result = FALSE;
    UNUSED s32 padBefore;
    s32 x;
    s32 z;
    UNUSED s32 padAfter[1];
    u16* item;

    if (mFI_Wpos2UtNum(&x, &z, *position)) {
        item = func_8008A410_jp(x, z);
        if (item != NULL) {
            bIT_actor_rand_pos_get_plus(*item, out, position);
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

s32 bIT_actor_shin_effect_entry(BgItemShineEffect* shine, u16 item, xyz_t* pos, u16 mode) {
    s32 result = FALSE;
    s32 i;

    for (i = 0; result == FALSE && i != 1; i++, shine++) {
        switch (shine->mode) {
            case 0:
                shine->item = item;
                shine->mode = mode;
                xyz_t_move(&shine->position, pos);
                result = TRUE;
                break;
            case 5:
                if (pos->x == shine->position.x && pos->z == shine->position.z) {
                    if (mode == 1) {
                        shine->mode = 3;
                        result = TRUE;
                    } else if (mode == 2) {
                        shine->mode = 2;
                        result = TRUE;
                    }
                }
                break;
            case 6:
                if (pos->x == shine->position.x && pos->z == shine->position.z) {
                    if (mode == 1) {
                        shine->mode = 1;
                        result = TRUE;
                    } else if (mode == 2) {
                        shine->mode = 4;
                        result = TRUE;
                    }
                }
                break;
        }
    }
    return result;
}

s32 bIT_actor_shin_effect_check(BgItemShineEffect* shine) {
    s32 i;
    for (i = 0; i < 1; i++, shine++) {
        switch (shine->mode) {
            case 0:
            case 1:
            case 2: break;
            case 3: shine->mode = 5; break;
            case 4: shine->mode = 6; break;
            case 5:
            case 6: break;
        }
    }
    return FALSE;
}

s32 bIT_actor_shin_effect_move(Game_Play* play, BgItemShineEffect* shine) {
    s32 result = FALSE;
    s32 i;
    for (i = 0; result == FALSE && i < 1; i++, shine++) {
        switch (shine->mode) {
            case 1:
                common_data.clip.unk_090->unk_00(0x32, shine->position, 1, 0, (Game*)play, (u16)i, 0, 0);
                shine->mode = 3;
                result = TRUE;
                break;
            case 2:
                common_data.clip.unk_090->unk_00(0x32, shine->position, 1, 0, (Game*)play, (u16)i, 1, 0);
                shine->mode = 4;
                result = TRUE;
                break;
            case 4:
                sAdo_OngenPos((s32)shine, 0x2C, &shine->position);
                break;
            case 5:
                common_data.clip.unk_090->effect_kill_proc(0x32, (u16)i);
                shine->mode = 0;
                break;
            case 6:
                common_data.clip.unk_090->effect_kill_proc(0x32, (u16)i);
                shine->mode = 0;
                break;
        }
    }
    return result;
}

void bIT_actor_drop_move_plant_destruct(BgItemActionEntry* entry) {
    if (entry->update != NULL) {
        mFI_SetFG_common(entry->item, entry->position, TRUE);
        entry->update = NULL;
        entry->draw = NULL;
        entry->action = NULL;
    }
}

s32 bIT_common_moneytree_check(void) {
    s32 result = FALSE;

    if (mPr_GetMoneyPower() >= 100) {
        result = TRUE;
    } else if (fqrand() < 0.5f) {
        result = TRUE;
    }
    return result;
}

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/actors/ovl_BgXmasItem/bg_xmas_item/func_80903AC4_jp.s")

void bIT_common_hole_throw(u16 item, u16 holeItem,
                           xyz_t* pos, s32 mode) {
    u16 buriedItem;
    s32 action;

    action = bIT_common_bury_after(item, holeItem,
                                   pos, &buriedItem);

    switch (mode) {
        case 0:
        default:
            switch (action) {
                case 0:
                default:
                    mFI_SetFG_common(buriedItem, *pos, 1);

                    if (item != 0) {
                        func_8008C650_jp(*pos);
                    }
                    break;

                case 1:
                    if (bIT_actor_drop_entry(
                            ((BgItemClipDropView*)
                                common_data.clip.unk_074)->dropTable,
                            buriedItem, pos, pos, 0x83)) {
                        return;
                    }
                    break;

                case 2:
                    mFI_SetFG_common(buriedItem, *pos, 1);
                    break;
            }
            break;

        case 1:
            switch (action) {
                case 0:
                default:
                    mFI_SetFG_common(item, *pos, 1);

                    if (item != 0) {
                        func_8008C650_jp(*pos);
                    }
                    break;

                case 1:
                case 2:
                    mFI_SetFG_common(buriedItem, *pos, 1);
                    break;
            }
            break;
    }
}

void bIT_actor_drop_move_fly_destruct(BgItemActionEntry* drop) {
    if (drop->update != NULL) {
        if ((drop->flags & 4) == 0) {
            u16* fg = mFI_GetUnitFG(drop->groundPosition);
            if (fg != NULL && ((*fg >= 0x11 && *fg <= 0x29) || *fg == 0x5D)) {
                func_80903C88_jp(drop->item, *fg, &drop->groundPosition, 1);
            } else {
                mFI_SetFG_common(drop->item, drop->groundPosition, 0);
            }
        }
        drop->update = NULL;
        drop->draw = NULL;
    }
}

#define func_calc_spec_drop_time func_80903F5C_jp

void func_calc_spec_drop_time(f32 distance_xz, f32 distance_y, s16 drop_time, f32 acceleration_y,
                              f32* velocity_xz, f32* velocity_y) {
    if (distance_xz != 0.0f) {
        f32 time = (f32)drop_time;
        *velocity_xz = distance_xz / time;
        *velocity_y = (distance_y - (time * acceleration_y + acceleration_y) * (time * 0.5f)) / time;
    } else {
        *velocity_xz = 0.0f;
        *velocity_y = 0.0f;
    }
}

extern void bIT_actor_drop_move_plant(BgItemActionEntry*);
extern void func_80905D4C_jp(BgItemActionEntry*);
extern void func_80903E7C_jp(BgItemActionEntry*);

s32 bIT_actor_drop_entry_main(BgItemActionEntry* drop,
                     BgItemActionEntry* src) {
    u16* fgItem;
    s32 res = 0;
    s32 i;

    for (i = 0; i < 3; i++, drop++) {
        if (drop->update == NULL) {
            bcopy(src, drop, sizeof(BgItemActionEntry));
            drop->displayItem = src->item;
            drop->mode = 0;

            if (src->flags & 1) {
                xyz_t_move(&drop->scale, &ZeroVec);
            } else {
                drop->scale.x = 1.0f;
                drop->scale.y = 1.0f;
                drop->scale.z = 1.0f;
            }

            drop->angle.x = 0;
            drop->angle.y = 0;
            drop->angle.z = 0;
            drop->unk_4A = 1;
            xyz_t_move(&drop->displacement, &ZeroVec);
            drop->targetItem = 0;
            drop->draw = bIT_actor_drop_draw_nrm;

            if (drop->flags & 2) {
                xyz_t_move(&drop->position, &src->groundPosition);
                drop->unk_54 = 0;
                drop->unk_56 = 12000;
                drop->unk_50 = 0.5f;
                drop->opacity = 255;
                drop->update = func_80905A48_jp;
                drop->action = bIT_actor_drop_move_plant_destruct;
                drop->unk_6A = 0;
            } else {
                if (drop->item != 0x62) {
                    fgItem = mFI_GetUnitFG(src->groundPosition);

                    if (fgItem != NULL) {
                        drop->targetItem = *fgItem;

                        if ((drop->flags & 4) == 0) {
                            if ((drop->targetItem >= 0x11 &&
                                 drop->targetItem <= 0x29) ||
                                drop->targetItem == 0x5D) {
                                drop->flags |= 8;

                                if (drop->item >= 0x2901 &&
                                    drop->item <= 0x2909) {
                                    drop->displayItem = 0x68;
                                } else if (drop->item == 0x2900) {
                                    drop->displayItem = 0x800;
                                }
                            }
                        }
                    }
                }

                drop->yaw = search_position_angleY(
                    &drop->position, &drop->groundPosition);
                drop->opacity = 255;
                drop->update = func_80905D4C_jp;
                drop->action = func_80903E7C_jp;
                drop->fadeProgress = 0;
                drop->totalDistanceY = fabsf(
                    drop->groundPosition.y - drop->position.y);
            }

            res = 1;
            break;
        }
    }

    return res;
}

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/actors/ovl_BgXmasItem/bg_xmas_item/func_80904220_jp.s")

s32 func_8090477C_jp(u16 item, s32 utX, s32 utZ, s16 count) {
    extern s32 func_80904220_jp(u16, s32, s32, s16, xyz_t*, Actor*);
    xyz_t result;

    return func_80904220_jp(item, utX, utZ, count, &result, NULL);
}

#define drop_fruit func_809047B8_jp
void drop_fruit(u16 tree, s32 utX, s32 utZ,
                      xyz_t* result, Actor* parent) {
    xyz_t treePos;
    s32 i;
    u16 selected;

    for (i = 0; i < 13; i++) {
        if (tree == D_8090BCBC_jp[i].sourceTree) {
            u16 item = D_8090BCBC_jp[i].droppedItem;

            if (item == 0x1088) {
                s32 list = 8;

                if (common_data.privateInfo->destiny.type == 5) {
                    if (fqrand() >= 0.5f) {
                        list = 3;
                    } else {
                        list = 5;
                    }
                }

                mSP_SelectRandomItem_New(NULL, &selected, 1,
                                        NULL, 0, 0, list);

                func_80904220_jp(selected, utX, utZ, D_8090BCBC_jp[i].count,
                                 result, parent);
            } else {
                u16 dropItem = item;

                if (tree == 0x69 &&
                    common_data.privateInfo->destiny.type == 4) {
                    dropItem = 0x2100;
                }

                func_80904220_jp(dropItem, utX, utZ, D_8090BCBC_jp[i].count,
                                 result, parent);
            }

            mFI_UtNum2CenterWpos(&treePos, utX, utZ);
            treePos.y =
                mCoBG_GetBgY_OnlyCenter_FromWpos2(treePos, -1.0f);

            mFI_SetFG_common(D_8090BCBC_jp[i].replacementTree, treePos, TRUE);
            break;
        }
    }
}


#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/actors/ovl_BgXmasItem/bg_xmas_item/func_80904974_jp.s")

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/actors/ovl_BgXmasItem/bg_xmas_item/func_80904A60_jp.s")

s32 bIT_actor_dig_hole_effect_entry(u16 item, xyz_t* position, u16 flags, u16 mode) {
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

s32 bIT_actor_bury_hole_effect_entry(u16 item, xyz_t* position, u16 flags) {
    extern s32 func_80904CA4_jp(void* table, u16 item, xyz_t* position, u16 flags, s32, s32, s32);

    return func_80904CA4_jp(common_data.clip.unk_074->effectTable, item, position, flags, 0, 2, 0);
}

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/actors/ovl_BgXmasItem/bg_xmas_item/func_80904CA4_jp.s")

void bIT_actor_hole_effect_destruct(BgItemHoleEffect* hole) {
    s32 i;
    for (i = 0; i < 1; i++, hole++) {
        switch (hole->mode) {
            case 1:
                mFI_SetFG_common(hole->holeItem, hole->position, TRUE);
                mFI_Wpos2DepositOFF(hole->position);
                break;
            case 2:
                func_80903C88_jp(hole->item, hole->holeItem, &hole->position, 1);
                if (hole->item == EMPTY_NO && hole->holeItem == 0x5D) {
                    mFI_SetFG_common(0x5C, hole->position, TRUE);
                }
                break;
        }
        hole->mode = 0;
    }
}

#define bIT_actor_hole_effect_move func_80905044_jp
void bIT_actor_hole_effect_move(BgItemHoleEffect* hole) {
    s32 i;
    for (i = 0; i < 1; i++, hole++) {
        if (hole->waitCounter > 0) {
            hole->waitCounter--;
        }
        if (hole->waitCounter == 0) {
            switch (hole->mode) {
                case 1:
                    hole->scale = (f32)hole->counter / (f32)hole->maxCounter;
                    hole->counter++;
                    if (hole->counter > hole->maxCounter) {
                        mFI_SetFG_common(hole->holeItem, hole->position, TRUE);
                        mFI_Wpos2DepositOFF(hole->position);
                        hole->mode = 0;
                    }
                    break;
                case 2:
                    hole->scale = 1.0f - (f32)hole->counter / (f32)hole->maxCounter;
                    hole->counter++;
                    if (hole->counter > hole->maxCounter) {
                        func_80903C88_jp(hole->item, hole->holeItem, &hole->position, 0);
                        if (hole->item == EMPTY_NO && hole->holeItem == 0x5D) {
                            mFI_SetFG_common(EMPTY_NO, hole->position, TRUE);
                        }
                        hole->mode = 0;
                    }
                    break;
            }
        }
    }
}

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/actors/ovl_BgXmasItem/bg_xmas_item/func_80905250_jp.s")

extern s32 bIT_actor_drop_entry(BgItemActionEntry*, u16, xyz_t*, xyz_t*, u16);

#define bIT_actor_player_drop_entry func_80905334_jp

s32 bIT_actor_player_drop_entry(Game_Play* play, u16 item, s32 utX, s32 utZ) {
    Actor* player = (Actor*)get_player_actor_withoutCheck(play);
    s32 result;
    xyz_t targetPos;
    xyz_t pos;
    u16* fg;

    result = 0;
    pos.x = 0.0f;
    pos.y = 0.0f;
    pos.z = 0.0f;
    mFI_UtNum2CenterWpos(&pos, utX, utZ);
    pos.y = mCoBG_GetBgY_OnlyCenter_FromWpos2(pos, -1.0f);
    fg = mFI_GetUnitFG(pos);

    if (fg != NULL && (*fg == 0 || (*fg >= 0x11 && *fg < 0x2A) || *fg == 0x5D)) {
        u16 dropType;
        xyz_t_move(&targetPos, &player->world.pos);
        targetPos.y += 50.0f;
        if (((item & 0xF000) >> 12) == 0 && ((item & 0x800) >> 11) == 1) {
            dropType = 3;
        } else {
            dropType = 1;
        }
        if (bIT_actor_drop_entry(((BgItemClipDropView*)common_data.clip.unk_074)->dropTable, item, &targetPos, &pos, dropType)) {
            if (!((*fg >= 0x11 && *fg < 0x2A) || *fg == 0x5D)) {
                mFI_SetFG_common(0xFFFF, pos, FALSE);
            }
            result = 1;
        }
    } else {
        result = -1;
    }
    return result;
}

extern s32 bIT_actor_drop_entry(BgItemActionEntry*, u16, xyz_t*, xyz_t*, u16);

#define bIT_drop_entry_v1 func_809054E0_jp

s32 bIT_drop_entry_v1(u16 item, xyz_t* pos, xyz_t* targetPos) {
    s32 result = 0;
    u16* fg = mFI_GetUnitFG(*targetPos);

    if (*fg == 0 || (*fg >= 0x11 && *fg < 0x2A) || *fg == 0x5D) {
        u16 dropType;
        if (((item & 0xF000) >> 12) == 0 && ((item & 0x800) >> 11) == 1) {
            dropType = 3;
        } else {
            dropType = 1;
        }

        if (bIT_actor_drop_entry(((BgItemClipDropView*)common_data.clip.unk_074)->dropTable, item, pos, targetPos, dropType)) {
            if (!((*fg >= 0x11 && *fg < 0x2A) || *fg == 0x5D)) {
                mFI_SetFG_common(0xFFFF, *targetPos, FALSE);
            }
            result = 1;
        }
    } else {
        result = -1;
    }
    return result;
}

/* Native fly entry; the existing entry helper initializes the active record. */
void season_fly(u16 item, xyz_t* pos, s16 angleY) {
    f32 distY;
    s32 itemType;
    u16 flags;
    xyz_t target;
    BgItemActionEntry drop;
    f32 distXZ;
    xyz_t adjusted;
    s16 dropTime;

    target.x = 40.0f * sin_s(angleY) + pos->x;
    target.z = 40.0f * cos_s(angleY) + pos->z;
    target.y = pos->y;

    if (item != 0 && item != 0xFFFF) {
        mFI_SetFG_common(0, *pos, TRUE);
    }

    drop.item = item;
    xyz_t_move(&drop.position, pos);
    xyz_t_move(&drop.groundPosition, &target);

    drop.unk_74 = 7;
    drop.unk_78 = 0.25f;
    drop.fadeStep = 35;

    if (angleY > 0) {
        flags = 0x74;
    } else {
        flags = 0x34;
    }

    drop.flags = flags;
    if (flags & 0x200) {
        drop.dropTime = 26;
        drop.accelerationY = 0.15f;
    } else {
        drop.dropTime = 17;
        drop.accelerationY = -1.2f;
    }

    drop.unk_6A = 0;
    drop.linkedActor = NULL;
    drop.startDelay = 0;

    itemType = drop.item;
    if ((itemType >= 8 && itemType <= 10) ||
        (itemType >= 0x2514 && itemType <= 0x251B)) {
        bIT_actor_rand_pos_get_plus(
            drop.item, &adjusted, &drop.groundPosition);
        xyz_t_move(&drop.groundPosition, &adjusted);
    }

    distXZ = search_position_distanceXZ(
        &drop.groundPosition, &drop.position);
    distY = drop.groundPosition.y - drop.position.y;
    dropTime = drop.dropTime;
    func_calc_spec_drop_time(
        distXZ, distY,
        dropTime, drop.accelerationY,
        &drop.unk_5C, &drop.unk_60);

    bIT_actor_drop_entry_main(
        ((NativeSeasonClip*)common_data.clip.unk_074)->drop,
        &drop);
}

extern s32 bIT_actor_drop_entry_main(BgItemActionEntry*, BgItemActionEntry*);

s32 bIT_actor_drop_entry(BgItemActionEntry* table, u16 item,
                     xyz_t* start, xyz_t* target, u16 flags) {
    BgItemActionEntry drop;
    f32 distXZ;
    s32 itemType;

    drop.item = item;
    xyz_t_move(&drop.position, start);
    xyz_t_move(&drop.groundPosition, target);

    drop.flags = flags;
    drop.unk_78 = 0.25f;

    if (flags & 0x80) {
        drop.startDelay = 23;
    } else {
        drop.startDelay = 0;
    }

    if (flags & 0x200) {
        drop.dropTime = 26;
        drop.accelerationY = 0.15f;
        drop.unk_6A = 0;
    } else {
        drop.dropTime = 14;
        drop.accelerationY = -1.2f;
        drop.unk_6A = 0;
    }

    drop.linkedActor = NULL;

    itemType = drop.item;
    if ((itemType >= 8 && itemType <= 10) ||
        (itemType >= 0x2514 && itemType <= 0x251B)) {
        xyz_t tpos;

        bIT_actor_rand_pos_get_plus(drop.item, &tpos,
                                    &drop.groundPosition);
        xyz_t_move(&drop.groundPosition, &tpos);
    }

    distXZ = search_position_distanceXZ(&drop.groundPosition,
                                        &drop.position);
    func_calc_spec_drop_time(distXZ,
                             drop.groundPosition.y - drop.position.y,
                             drop.dropTime, drop.accelerationY,
                             &drop.unk_5C, &drop.unk_60);
    return bIT_actor_drop_entry_main(table, &drop);
}

void bIT_actor_drop_move(BgItemActionEntry* entry) {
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

void bIT_actor_drop_destruct(BgItemActionEntry* entry) {
    s32 i;

    for (i = 0; i < 3; i++, entry++) {
        if (entry->update && entry->action != NULL) {
            entry->action(entry);
            entry->action = NULL;
        }
    }
}

/* Native sapling settling: preserve N64 damping and angular increment. */
void bIT_actor_drop_move_plant(BgItemActionEntry* drop) {
    f32 scale;
    f32 x;
    s16 last;
    s16 now;

    last = drop->unk_54;
    drop->unk_54 += drop->unk_56;
    now = drop->unk_54;

    if (drop->flags & 1) {
        scale = sinf_table(BINANG_TO_RAD(drop->unk_54)) * drop->unk_50;
        x = 1.0f - scale;

        scale += 1.0f;
        drop->scale.x = x;
        drop->scale.y = scale;
        drop->scale.z = 1.0f;
    }

    if ((last < 0 && now >= 0) ||
        ((u16)last < 0x7FFF && (u16)now >= 0x8000)) {
        drop->unk_50 *= 0.4f;
        drop->unk_56 += 3000;
    }

    if ((drop->unk_50 >= 0.0f ? drop->unk_50 : -drop->unk_50) < 0.02f) {
        mFI_SetFG_common(drop->item, drop->position, TRUE);
        drop->update = NULL;
        drop->draw = NULL;
        drop->action = NULL;
    }
}

void bIT_actor_drop_move_bury_destruct(BgItemActionEntry* entry) {
    if (entry->update) {
        entry->update = NULL;
        entry->draw = NULL;
        entry->action = NULL;
    }
}

void bIT_actor_drop_move_bury(BgItemActionEntry* entry) {
    if (entry->scale.x > 0.0f) {
        entry->scale.x -= 0.2f;
        entry->scale.y = entry->scale.x;
        entry->scale.z = entry->scale.x;
    } else {
        entry->update = NULL;
        entry->draw = NULL;
        entry->action = NULL;
    }
}

void bIT_actor_drop_move_bury_change(BgItemActionEntry* entry) {
    extern s32 bIT_actor_bury_hole_effect_entry(u16 item, xyz_t* position, u16 flags);
    extern void bIT_actor_drop_move_bury(BgItemActionEntry* entry);

    entry->scale.x = 1.0f;
    entry->scale.y = 1.0f;
    entry->scale.z = 1.0f;
    bIT_actor_bury_hole_effect_entry(entry->item, &entry->groundPosition, 0x17);
    entry->position.y = entry->groundPosition.y;
    entry->update = bIT_actor_drop_move_bury;
    entry->action = bIT_actor_drop_move_bury_destruct;
    entry->unk_5C = 0.0f;
    entry->unk_60 = 0.0f;
}

void bIT_actor_drop_wait_bee(BgItemActionEntry* entry) {
    extern void bIT_actor_drop_move_wait(BgItemActionEntry* entry);

    entry->transitionDelay--;
    if (entry->transitionDelay == 0) {
        if (entry->linkedActor != NULL) {
            xyz_t_move(&entry->linkedActor->world.pos, &entry->position);
        }
        entry->fadeDelay = 60;
        entry->update = bIT_actor_drop_move_wait;
    }
}

void bIT_actor_drop_move_wait(BgItemActionEntry* entry) {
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
        entry->draw = NULL;
        entry->action = NULL;
    }
}

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/actors/ovl_BgXmasItem/bg_xmas_item/func_80905D4C_jp.s")

void bIT_actor_drop_draw(Game_Play* play, void* info, BgItemActionEntry* entry) {
    s32 i;
    for (i = 0; i < 3; i++, entry++) {
        if (entry->draw != NULL) {
            entry->draw(play, info, entry);
        }
    }
}

void bIT_actor_drop_draw_nrm(Game_Play* play, void* info, BgItemActionEntry* entry) {
    xyz_t pos;
    xyz_t scale;
    scale.x = entry->scale.x * 0.01f;
    scale.y = entry->scale.y * 0.01f;
    scale.z = entry->scale.z * 0.01f;
    xyz_t_add(&entry->position, &entry->displacement, &pos);
    bit_cmn_single_drawS(play, info, entry->displayItem, &pos, &entry->angle, (f32*)&scale, entry->opacity, 0, 0, 0);
}

void bit_cmn_s_single_draw_loop_type1(GraphicsContext* graph, Gfx** gfx, BgItemDrawListView* list,
                                   s32 vertexCount, Vtx* vertices, BgItemSingleDrawView* pos, Gfx** display) {
    s32 matrixIndex = list->matrixIndex;
    Gfx* dl = display[matrixIndex + pos->gfxIndex];

    Matrix_put(&pos->matrix);
    gSPMatrix((*gfx)++, _Matrix_to_Mtx_new(graph), G_MTX_NOPUSH | G_MTX_LOAD | G_MTX_MODELVIEW);
    gSPVertex((*gfx)++, vertices, vertexCount, 0);
    gSPDisplayList((*gfx)++, dl);
}

void bit_cmn_single_draw_loop_type1(GraphicsContext* graph, Gfx** gfx, BgItemSingleDrawView* pos,
                                    BgItemDrawListView* list, Gfx** display) {
    Gfx* dl = display[list->matrixIndex + pos->gfxIndex];
    gSPDisplayList((*gfx)++, display[list->gfxIndex]);
    if (pos->alpha == 255) {
        gDPSetRenderMode((*gfx)++, G_RM_FOG_SHADE_A, G_RM_AA_ZB_TEX_EDGE2);
        gDPSetCombineLERP((*gfx)++, TEXEL0, 0, SHADE, 0, 0, 0, 0, TEXEL0, PRIMITIVE, 0, COMBINED, 0, 0, 0, 0, COMBINED);
    } else {
        gDPSetRenderMode((*gfx)++, G_RM_FOG_SHADE_A, G_RM_AA_ZB_XLU_SURF2);
        gDPSetCombineLERP((*gfx)++, TEXEL0, 0, SHADE, 0, TEXEL0, 0, ENVIRONMENT, 0, PRIMITIVE, 0, COMBINED, 0, 0, 0, 0, COMBINED);
        gDPSetEnvColor((*gfx)++, 255, 255, 255, pos->alpha);
    }
    Matrix_put(&pos->matrix);
    gSPMatrix((*gfx)++, _Matrix_to_Mtx_new(graph), G_MTX_NOPUSH | G_MTX_LOAD | G_MTX_MODELVIEW);
    gSPDisplayList((*gfx)++, dl);
}

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/actors/ovl_BgXmasItem/bg_xmas_item/func_809064E0_jp.s")

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/actors/ovl_BgXmasItem/bg_xmas_item/func_809066D4_jp.s")

void func_809068C8_jp(u16 fg_no, BgItemTypeData* type_data, mCoBG_unkStructUnion* collision,
                          BgItemTypeData** type_data_table);

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/actors/ovl_BgXmasItem/bg_xmas_item/func_809068C8_jp.s")

extern void func_809066D4_jp(Game_Play*, BgItemCommonInfo*, BgItemTypeData*, xyz_t*, void*, f32*, u8, f32, Color_RGBA8*);

void bit_cmn_single_drawS_shadow(Game_Play* play, BgItemCommonInfo* info, u16 fg_no, xyz_t* pos,
                              void* angle, f32* scale, u8 alpha, f32 shadow_pos, Color_RGBA8* shadow_color) {
    s32 fg_type = (fg_no & 0xF000) >> 12;

    if (fg_type < 4) {
        BgItemTypeData type_data;
        s32 ut_x;
        s32 ut_z;
        mCoBG_unkStructUnion* col;

        mFI_Wpos2UtNum(&ut_x, &ut_z, *pos);
        col = mFI_UtNum2UtCol(ut_x, ut_z);
        func_809068C8_jp(fg_no, &type_data, col, info->typeDataTable);
        func_809066D4_jp(play, info, &type_data, pos, angle, scale, alpha, shadow_pos, shadow_color);
    }
}

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/actors/ovl_BgXmasItem/bg_xmas_item/func_80906B48_jp.s")

#define bit_cmn_single_draw func_80906C30_jp

void bit_cmn_single_draw(Game_Play* play, u16 item, xyz_t* pos, f32 scaleValue, s32 before, s32 after, s32 color) {
    void* info;
    xyz_t scale;

    scale.x = scaleValue;
    scale.y = scaleValue;
    scale.z = scaleValue;
    info = &((BgItemCommonData*)common_data.clip.unk_074->itemData)->commonInfo;
    bit_cmn_single_drawS(play, info, item, pos, D_8010F4AC_jp, (f32*)&scale, 255, before, after, color);
}

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/actors/ovl_BgXmasItem/bg_xmas_item/func_80906CB8_jp.s")

extern void func_80906CB8_jp(Game_Play*, BgItemCommonInfo*, BgItemTypeData*, xyz_t*, void*, f32*, u8, s32, s32, s32);

void bit_cmn_single_drawS(Game_Play* play, BgItemCommonInfo* info, u16 fg_no, xyz_t* pos,
                       void* angle, f32* scale, u8 alpha, s32 before, s32 after, s32 color) {
    s32 fg_type = (fg_no & 0xF000) >> 12;

    if (fg_type < 4) {
        BgItemTypeData type_data;
        s32 ut_x;
        s32 ut_z;
        mCoBG_unkStructUnion* col;

        mFI_Wpos2UtNum(&ut_x, &ut_z, *pos);
        col = mFI_UtNum2UtCol(ut_x, ut_z);
        func_809068C8_jp(fg_no, &type_data, col, info->typeDataTable);
        func_80906CB8_jp(play, info, &type_data, pos, angle, scale, alpha, before, after, color);
    }
}

void bIT_common_info_tbl_copy(u8* dst, u8* src) {
    u8* dst_p = dst;
    u8* src_p = src;
    s32 i;
    for (i = 0; i < 256; i++, dst_p++, src_p++) {
        *dst_p = *src_p;
    }
}

void bIT_common_clear_treeatr(s32 bx, s32 bz, u8* tileInfo) {
    extern BgItemTreeCutInfo D_8090BD30_jp[60];
    s32 z;
    s32 x;
    s32 i;
    u16* fg = func_8008A410_jp(bx * 16, bz * 16);
    BgItemTreeCutInfo* table;
    u8* attr = tileInfo;
    for (z = 0; z < 16; z++) {
        for (x = 0; x < 16; x++, fg++, attr++) {
            table = D_8090BD30_jp;
            for (i = 0; i < 60; i++, table++) {
                if (*fg == table->tree) {
                    *attr = table->cutCount;
                    break;
                }
            }
            if (i == 60) {
                *attr = 255;
            }
        }
    }
}

/* Visible field-block coordinates and per-tile tree-cut counters. */
typedef struct {
    s32 bx;
    s32 bz;
} bIT_block_info_c;

typedef struct {
    s32 count;
    bIT_block_info_c info[4];
} bIT_block_c;

typedef struct {
    u8 info[256];
} bg_item_tbl_c;

typedef struct {
    s32 unk_000;
    bg_item_tbl_c info_tbl[4];
} bg_item_block_info_tbl_c;

#define m_GetCItTable_TreeTblChk func_80907164_jp
void m_GetCItTable_TreeTblChk(bg_item_block_info_tbl_c* block_info_table, mFIItemTable* item_table, xyz_t wpos) {
    u8 remove_cut_tree_info_bitfield;
    s32 dst_idx_tbl[4];
    s32 update_flag;
    s32 i;
    bIT_block_c block_info[2];
    mFIBlockTable* block_table;

    block_info[0].count = item_table->count;
    for (i = 0; i < 4; i++) {
        if (i < block_info[0].count) {
            block_info[0].info[i].bx = item_table->blocks[i].blockX;
            block_info[0].info[i].bz = item_table->blocks[i].blockZ;
        } else {
            block_info[0].info[i].bx = -1;
            block_info[0].info[i].bz = -1;
        }
    }

    func_8008B1A0_jp(item_table, wpos, "../bg_item_common.c_inc", 4227);
    remove_cut_tree_info_bitfield = *(u8*)&common_data.unk_107B4;
    block_info[1].count = item_table->count;
    for (i = 0; i < 4; i++) {
        if (i < block_info[1].count) {
            block_info[1].info[i].bx = item_table->blocks[i].blockX;
            block_info[1].info[i].bz = item_table->blocks[i].blockZ;
        } else {
            block_info[1].info[i].bx = -1;
            block_info[1].info[i].bz = -1;
        }
    }

    update_flag = FALSE;
    for (i = 0; i < 4; i++) {
        dst_idx_tbl[i] = i;
    }

    for (i = 0; i < 4; i++) {
        s32 j;
        if (block_info[0].info[i].bx != -1) {
            for (j = 0; j < 4; j++) {
                if (i != j && block_info[1].info[j].bx != -1) {
                    if (block_info[0].info[i].bx == block_info[1].info[j].bx &&
                        block_info[0].info[i].bz == block_info[1].info[j].bz) {
                        dst_idx_tbl[j] = i;
                        update_flag = TRUE;
                        break;
                    }
                }
            }
        }
    }

    if (update_flag) {
        static bg_item_tbl_c tmp_info_tbl[4];
        for (i = 0; i < 4; i++) {
            bIT_common_info_tbl_copy(tmp_info_tbl[i].info, block_info_table->info_tbl[dst_idx_tbl[i]].info);
        }
        for (i = 0; i < 4; i++) {
            bIT_common_info_tbl_copy(block_info_table->info_tbl[i].info, tmp_info_tbl[i].info);
        }
    }

    {
        s32 bx;
        s32 bz;
        bg_item_tbl_c* info_table;
        block_table = item_table->blocks;
        info_table = block_info_table->info_tbl;
        for (i = 0; i < item_table->count; i++) {
            if ((remove_cut_tree_info_bitfield & (1 << i)) != 0) {
                bx = block_table->blockX;
                bz = block_table->blockZ;
                bIT_common_clear_treeatr(bx, bz, info_table->info);
                func_8008CCFC_jp(bx, bz);
                func_8008CD74_jp(bx, bz);
            }
            block_table++;
            info_table++;
        }
    }
}


s32 bIT_actor_pit_entry(BgItemGroundEffect* pit, s16 mode, u16 item, xyz_t* pos, u16 key) {
    s32 result = FALSE;
    s32 i;
    for (i = 0; result == FALSE && i != 13; i++, pit++) {
        if (pit->type == 0) {
            pit->type = mode;
            pit->key = key;
            pit->item = item;
            pit->unk_16 = 0;
            xyz_t_move(&pit->position, pos);
            switch (mode) {
                case 1:
                    pit->scale = 0.0f;
                    pit->phase = 1;
                    result = TRUE;
                    break;
                case 4:
                    /* Original foreground reservation marker. */
                    mFI_SetFG_common(0xFFFF, pit->position, TRUE);
                    pit->scale = 1.0f;
                    pit->phase = 0;
                    result = TRUE;
                    break;
            }
        }
    }
    return result;
}

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/actors/ovl_BgXmasItem/bg_xmas_item/func_80907588_jp.s")

void bIT_actor_pit_destruct(BgItemGroundEffect* pit) {
    s32 i;
    for (i = 0; i < 13; i++, pit++) {
        if (pit->type != 0) {
            mFI_SetFG_common(EMPTY_NO, pit->position, FALSE);
            pit->type = 0;
        }
    }
}

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/actors/ovl_BgXmasItem/bg_xmas_item/func_80907930_jp.s")

void bg_item_common_chg_BGDataR(BgItemCommonData* common) {
    s32 z;
    s32 x;
    s32 maxX = mFI_GetBlockXMax();
    s32 maxZ = mFI_GetBlockZMax();
    for (z = 0; z < maxZ; z++) {
        for (x = 0; x < maxX; x++) {
            func_80907930_jp(common, x, z);
        }
    }
}

void bg_item_common_outPutData(Game_Play* play, BgItemDrawPosition* drawPos, s16 next, s32 gfxIndex, const xyz_t* pos) {
    Matrix_translate(pos->x, pos->y, pos->z, 0);
    Matrix_scale(0.01f, 0.01f, 0.01f, 1);
    Matrix_get(&drawPos->matrix);
    drawPos->nextAddCount = next;
    drawPos->subIndex = gfxIndex;
}

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/actors/ovl_BgXmasItem/bg_xmas_item/func_80907C00_jp.s")

void bg_item_common_set_draw_tbl(Game_Play* play, BgItemDrawTableView* table, void* block, void* typeData, void* drawParts) {
    extern void func_80907C00_jp(Game_Play*, BgItemDrawTableView*, void*, u16*, void*, void*);
    BgItemDrawPosition* drawPos;
    u16 indices[64];
    s32 i;
    u16* index = indices;
    u16* drawIndex;
    for (i = 0; i < 64; i++, index++) {
        *index = 0;
    }
    drawPos = table->position;
    for (i = -1; i < 256; i++, drawPos++) {
        drawPos->nextAddCount = 256;
    }
    func_80907C00_jp(play, table, block, indices, typeData, drawParts);
    index = indices;
    drawIndex = table->startIndex;
    for (i = 0; i < 64; i++, index++, drawIndex++) {
        *drawIndex = *index;
    }
    table->drawFlag = TRUE;
}

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/actors/ovl_BgXmasItem/bg_xmas_item/func_80907FF4_jp.s")

extern s32 func_8008ACBC_jp(s32 index);
extern void func_80907FF4_jp(BgItemCommonData* common, s32 count);
void func_809081E4_jp(Game_Play* play, BgItemCommonData* common, s32 flags) {
    s32 count;
    s32* order;
    s32 changed;
    BgItemTypeData** typeData = common->commonInfo.typeDataTable;
    u8 clear;
    s32 old[4];
    s32 next[4];
    s32 used[4];
    s32 i;
    s32 j;
    s32 rebuildFlags;

    order = common->drawOrder;
    count = common->itemTable.count;
    for (i = 0; i < 4; i++, order++) {
        common->drawTable[*order].drawFlag = FALSE;
    }
    rebuildFlags = flags & 3;
    if (rebuildFlags) {
        bIT_actor_shin_effect_check(common->shine);
    }
    for (i = 0; i < 4; i++) {
        old[i] = -2;
        next[i] = -2;
        used[i] = FALSE;
    }
    if (flags & 2) {
        for (i = 0; i < count; i++) {
            old[i] = func_8008ACBC_jp(i);
            if (old[i] >= 0) {
                next[i] = common->drawOrder[old[i]];
                used[next[i]] = TRUE;
            }
        }
        for (i = 0; i < count; i++) {
            if (old[i] < 0) {
                for (j = 0; j < 4; j++) {
                    if (used[j] == FALSE) {
                        used[j] = TRUE;
                        next[i] = j;
                        common->drawTable[j].blockX = common->itemTable.blocks[i].blockX;
                        common->drawTable[j].blockZ = common->itemTable.blocks[i].blockZ;
                        break;
                    }
                }
            }
        }
        changed = FALSE;
        for (i = 0; i < count; i++) {
            common->drawOrder[i] = next[i];
            if (old[i] < 0) {
                changed = TRUE;
            }
            common->drawTable[common->drawOrder[i]].drawFlag = TRUE;
        }
        clear = (u8)common_data.unk_107B4;
        if (changed || clear != 0) {
            for (i = 0; i < count; i++) {
                if (old[i] < 0 || (clear & (1 << i)) != 0) {
                    bg_item_common_set_draw_tbl(play, &common->drawTable[common->drawOrder[i]],
                        &common->itemTable.blocks[i], typeData, common->commonInfo.drawPartTable);
                }
            }
        }
    }
    if (flags & 1) {
        for (i = 0; i < count; i++) {
            bg_item_common_set_draw_tbl(play, &common->drawTable[common->drawOrder[i]],
                &common->itemTable.blocks[i], typeData, common->commonInfo.drawPartTable);
        }
    }
    if (rebuildFlags) {
        func_80907FF4_jp(common, count);
    }
}

void bg_item_common_renew_draw_and_crs_data_perfect(Game_Play* play, BgItemCommonData* common, s32 flags) {
    extern void func_809081E4_jp(Game_Play*, BgItemCommonData*, s32);
    Actor* player = (Actor*)get_player_actor_withoutCheck(play);
    if (player != NULL) {
        m_GetCItTable_TreeTblChk((bg_item_block_info_tbl_c*)common->blockInfo, &common->itemTable, player->world.pos);
    }
    func_809081E4_jp(play, common, flags);
}

void bg_item_common_destruct(Game_Play* play, Actor* actor, void* data) {
    BgItemCommonData* common = data;
    bIT_actor_drop_destruct(common->drop);
    func_80904F28_jp(common->hole);
    func_809078B4_jp(common->pit);
    bIT_actor_ten_coin_destruct(common->tenCoin);
}

s32 bg_item_common_culling_check(Game_Play* play, Actor* actor, xyz_t* pos) {
    xyz_t cameraPos;
    f32 cameraW;
    Skin_Matrix_PrjMulVector(&play->viewProjectionMtxF, pos, &cameraPos, &cameraW);
    return Actor_draw_actor_no_culling_check2(actor, &cameraPos, cameraW);
}

s32 bg_item_common_culling_check_talk(Game_Play* play, Actor* actor, xyz_t* pos) {
    s32 result = FALSE;
    if (bg_item_common_culling_check(play, actor, pos) == TRUE) {
        if (Camera2_CheckEnterCullingArea(pos->x, pos->z, 65.0f) == TRUE) {
            result = FALSE;
        } else {
            result = TRUE;
        }
    }
    return result;
}

void bg_item_common_culling_check_loop(Game_Play* play, Actor* actor, BgItemDrawPosition* drawPos) {
    xyz_t pos;
    while (drawPos->nextAddCount != 256) {
        Matrix_put(&drawPos->matrix);
        Matrix_Position(&ZeroVec, &pos);
        if (bg_item_common_culling_check(play, actor, &pos) == TRUE) {
            drawPos->cullFlag = FALSE;
        } else {
            drawPos->cullFlag = TRUE;
        }
        drawPos += drawPos->nextAddCount;
    }
}

void bg_item_common_culling_check_talk_loop(Game_Play* play, Actor* actor, BgItemDrawPosition* drawPos) {
    xyz_t pos;
    while (drawPos->nextAddCount != 256) {
        Matrix_put(&drawPos->matrix);
        Matrix_Position(&ZeroVec, &pos);
        if (bg_item_common_culling_check_talk(play, actor, &pos) == TRUE) {
            drawPos->cullFlag = FALSE;
        } else {
            drawPos->cullFlag = TRUE;
        }
        drawPos += drawPos->nextAddCount;
    }
}

s32 bg_item_common_check_talk_tree(BgItemCommonData* common, s32 idx) {
    s32 result = FALSE;
    if ((common->flags & 1) && common->talkDisplayLimitCheck(idx)) {
        result = TRUE;
    }
    return result;
}

void bg_item_common_draw_check(Game_Play* play, BgItemCommonData* common, Actor* actor, BgItemDrawTableView* table) {
    u16* index = table->startIndex;
    s32 count = table->drawTypeCount;
    BgItemDrawPosition* pos;
    s32 i;
    for (i = 0; i < count; i++, index++) {
        if (*index != 0) {
            pos = &table->position[*index];
            if (bg_item_common_check_talk_tree(common, i) == TRUE) {
                bg_item_common_culling_check_talk_loop(play, actor, pos);
            } else {
                bg_item_common_culling_check_loop(play, actor, pos);
            }
        }
    }
}

void bg_item_common_move(Game_Play* play, Actor* actor, BgItemCommonData* common) {
    extern void func_80907588_jp(Game_Play*, BgItemGroundEffect*);
    extern s32 func_8008B300_jp(void);
    extern s32 func_8008B200_jp(void);
    s32 flags;
    s32 i;
    BgItemDrawTableView* table;
    bIT_actor_drop_move(common->drop);
    bIT_actor_hole_effect_move(common->hole);
    bIT_actor_shin_effect_move(play, common->shine);
    func_80907588_jp(play, common->pit);
    bIT_actor_ten_coin_move(play, common->tenCoin);
    bIT_actor_fade_move(play, common->fade);
    flags = 0;
    if (func_8008B300_jp() == TRUE || mFI_CheckPlayerWade(3)) {
        flags |= 2;
    }
    if (func_8008B200_jp() == TRUE) {
        flags |= 1;
    }
    if (flags != 0) {
        bg_item_common_renew_draw_and_crs_data_perfect(play, common, flags);
    }
    table = common->drawTable;
    for (i = 0; i < 4; i++, table++) {
        if (table->drawFlag == TRUE) {
            bg_item_common_draw_check(play, common, actor, table);
        }
    }
}

s32 bIT_actor_pit_entry_del(BgItemGroundEffect* pit, u16 mode, u16 holeItem, xyz_t* pos, u16 key) {
    s32 result = FALSE;
    s32 i = 0;
    do {
        i++;
        if (key == pit->key && pos->x == pit->position.x &&
            pos->y == pit->position.y && pos->z == pit->position.z) {
            pit->type = 0;
            result = TRUE;
            break;
        }
        pit++;
    } while (i != 13);
    return result;
}

s32 bIT_actor_pit_fall(u16 item, s32 x, s32 z, u16 key) {
    u16 pitfall;
    u16 hole;
    xyz_t pos;
    u8* data = common_data.clip.unk_074->itemData;

    mFI_UtNum2CenterWpos(&pos, x, z);
    pos.y = mCoBG_GetBgY_OnlyCenter_FromWpos2(pos, -1.0f);
    pitfall = item - 0x2A;
    mFI_SetFG_common(pitfall + 0x43, pos, FALSE);
    hole = pitfall + 0x11;
    bIT_actor_pit_entry((BgItemGroundEffect*)(data + 0x125C4), 1, hole, &pos, key);
    return FALSE;
}

s32 bIT_actor_pit_fall_stop(u16 item, s32 x, s32 z, u16 key) {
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

s32 bIT_actor_pit_exit(u16 item, s32 x, s32 z, u16 key) {
    u16 relative;
    xyz_t pos;
    u8* data = common_data.clip.unk_074->itemData;

    mFI_UtNum2CenterWpos(&pos, x, z);
    pos.y = mCoBG_GetBgY_OnlyCenter_FromWpos2(pos, -1.0f);
    relative = item - 0x11;
    bIT_actor_pit_entry((BgItemGroundEffect*)(data + 0x125C4), 4, relative + 0x11, &pos, key);
    return FALSE;
}

void bg_item_common_draw_loop_type1(GraphicsContext* graph, Gfx** gfx, BgItemDrawListView* list,
                                    BgItemDrawPosition* pos, Gfx** display) {
    s32 baseIdx = list->matrixIndex;
    gSPDisplayList((*gfx)++, display[list->gfxIndex]);
    while (pos->nextAddCount != 256) {
        if (pos->cullFlag == FALSE) {
            Matrix_put(&pos->matrix);
            gSPMatrix((*gfx)++, _Matrix_to_Mtx_new(graph), G_MTX_NOPUSH | G_MTX_LOAD | G_MTX_MODELVIEW);
            gSPDisplayList((*gfx)++, display[baseIdx + pos->subIndex]);
        }
        pos += pos->nextAddCount;
    }
}

#define bg_item_common_s_draw_loop_type1 func_80909058_jp
void bg_item_common_s_draw_loop_type1(GraphicsContext* graph, Gfx** gfx, BgItemDrawListView* list,
                                     s32 vertexCount, Vtx* vertices, BgItemDrawPosition* pos, Gfx** display) {
    u8 matrixIndex = list->matrixIndex;
    Gfx* base = (display + pos->subIndex)[matrixIndex];
    while (pos->nextAddCount != 256) {
        if (pos->cullFlag == FALSE) {
            Matrix_put(&pos->matrix);
            gSPMatrix((*gfx)++, _Matrix_to_Mtx_new(graph), G_MTX_NOPUSH | G_MTX_LOAD | G_MTX_MODELVIEW);
            gSPVertex((*gfx)++, vertices, vertexCount, 0);
            gSPDisplayList((*gfx)++, base);
        }
        pos += pos->nextAddCount;
    }
}

void bg_item_common_draw_item_body(struct GraphicsContext* graph, Gfx** gfx, BgItemDrawPartView* part, BgItemDrawPosition* pos) {
    BgItemDrawListView** list;
    s32 count;
    s32 i;
    Gfx** displayList;
    count = part->drawListCount;
    list = part->drawListTable;
    displayList = part->displayListTable;
    for (i = 0; i < count; i++, list++) {
        (*list)->draw(graph, gfx, *list, pos, displayList);
    }
}

void bg_item_common_draw_item_shadow(GraphicsContext* graph, Gfx** gfx,
                      BgItemShadowPartNative* part,
                      BgItemDrawPosition* pos, f32 shadowPos,
                      Color_RGBA8* color) {
    BgItemShadowListNative* shadow = part->shadow;

    if (shadow != NULL) {
        Vtx* vertices = GRAPH_ALLOC_NO_ALIGN(graph, part->vertexCount * sizeof(Vtx));

        if (vertices != NULL) {
            Vtx* vertex;
            u32 i;

            bIT_copy_vtx(vertices, Lib_SegmentedToVirtual(part->vertices), part->vertexCount, part->fixTable,
                         (s32)(part->shadowLength * shadowPos));

            for (i = 0, vertex = vertices;
                 i < part->vertexCount; i++, vertex++) {
                vertex->v.ob[1] -= 100;
            }
        } else {
            vertices = Lib_SegmentedToVirtual(part->vertices);
        }

        gSPDisplayList((*gfx)++, part->body.displayListTable[shadow->gfxIndex]);
        gDPSetPrimColor((*gfx)++, 0, color->a,
                        color->r, color->g, color->b, 255);

        shadow->draw(graph, gfx, (BgItemDrawListView*)shadow,
                     part->vertexCount, vertices, pos,
                     part->body.displayListTable);
    }
}

/* Render opaque item bodies, then the matching shadow display list. */
void bg_item_common_draw_item(Game_Play* play,
                              BgItemDrawTableView* table,
                              f32 shadowPos,
                              Color_RGBA8* shadowColor,
                              BgItemDrawPartTable* parts) {
    BgItemDrawPosition* pos;
    BgItemShadowPartNative* drawPart;
    GraphicsContext* graph;
    BgItemDrawPartTable* part;
    u16* startIndex;
    s32 i;
    Gfx* gfx;
    Gfx* startGfx;

    graph = play->state.gfxCtx;
    part = parts;
    startIndex = table->startIndex;

    OPEN_DISPS(graph);
    gfx = POLY_OPA_DISP;

    for (i = 0; i < table->drawTypeCount;
         i++, startIndex++, part++) {
        if (*startIndex != 0) {
            drawPart = part->part;
            pos = &table->position[*startIndex];
            bg_item_common_draw_item_body(
                graph, &gfx, &drawPart->body,
                pos);
        }
    }

    POLY_OPA_DISP = gfx;
    startGfx = POLY_OPA_DISP;
    gfx = gfxopen(startGfx);
    gSPDisplayList(SHADOW_DISP++, gfx);

    startIndex = table->startIndex;
    part = parts;

    for (i = 0; i < table->drawTypeCount;
         i++, startIndex++, part++) {
        if (*startIndex != 0) {
            drawPart = part->part;
            pos = &table->position[*startIndex];
            bg_item_common_draw_item_shadow(
                graph, &gfx, drawPart,
                pos,
                shadowPos, shadowColor);
        }
    }

    gSPEndDisplayList(gfx++);
    gfxclose(startGfx, gfx);
    POLY_OPA_DISP = gfx;
    CLOSE_DISPS(graph);
}

void bIT_actor_pit_draw_nrm(Game_Play* play, void* info, BgItemGroundEffect* pit, s32 before, s32 after, s32 color) {
    xyz_t scale;
    scale.x = pit->scale * 0.01f;
    scale.y = pit->scale * 0.01f;
    scale.z = pit->scale * 0.01f;
    bit_cmn_single_drawS(play, info, pit->item, &pit->position, D_8010F4AC_jp, (f32*)&scale, 255, before, after, color);
}

void bIT_actor_pit_draw(Game_Play* play, void* info, BgItemGroundEffect* pit) {
    s32 i;
    for (i = 0; i < 13; i++, pit++) {
        if (pit->item != 0 && pit->type != 0) {
            bIT_actor_pit_draw_nrm(play, info, pit, 0, 0, 0);
        }
    }
}

extern void func_80905250_jp(Game_Play*, void*, BgItemHoleEffect*);
extern void func_80902FD8_jp(Game_Play*, void*, BgItemRestoreEntry*, f32, Color_RGBA8*);
/* Native foreground-item rendering and effect dispatch. */
void bg_item_common_draw(Game_Play* play, BgItemCommonData* common, BgItemDrawPartTable* parts) {
    Game* game = &play->state;
    Kankyo* kankyo = &play->kankyo;
    f32 shadowPos;
    Color_RGBA8 shadowColor;
    s32 i;
    BgItemDrawTableView* drawTable;
    Gfx* opa;
    Gfx* xlu;

    OPEN_DISPS(game->gfxCtx);
    POLY_OPA_DISP =
        texture_z_light_fog_prim_bb_pal_opa(POLY_OPA_DISP);
    POLY_XLU_DISP =
        texture_z_light_fog_prim_bb_pal_xlu(POLY_XLU_DISP);
    SHADOW_DISP =
        texture_z_fog_lod_alpha_shadow(SHADOW_DISP);
    CLOSE_DISPS(game->gfxCtx);

    shadowPos = kankyo->shadowPos;
    shadowColor.a = kankyo->shadowAlpha;
    shadowColor.r = kankyo->baseLight.shadowColor[0];
    shadowColor.g = kankyo->baseLight.shadowColor[1];
    shadowColor.b = kankyo->baseLight.shadowColor[2];

    OPEN_DISPS(game->gfxCtx);
    {
        opa = POLY_OPA_DISP;
        xlu = POLY_XLU_DISP;

        bg_item_common_palload(&opa, common->commonInfo.palettes);
        bg_item_common_palload(&xlu, common->commonInfo.palettes);

        POLY_OPA_DISP = opa;
        POLY_XLU_DISP = xlu;
    }
    CLOSE_DISPS(game->gfxCtx);

    {
        drawTable = common->drawTable;

        for (i = 0; i < 4; i++, drawTable++) {
            if (drawTable->drawFlag == TRUE) {
                bg_item_common_draw_item(
                    play, drawTable, shadowPos, &shadowColor, parts);
            }
        }
    }

    bIT_actor_drop_draw(play, &common->commonInfo, common->drop);
    func_80905250_jp(
        play, &common->commonInfo, common->hole);
    bIT_actor_pit_draw(play, &common->commonInfo, common->pit);
    func_80902FD8_jp(
        play, &common->commonInfo, common->tenCoin,
        shadowPos, &shadowColor);
    bIT_actor_fade_draw(play, &common->commonInfo, common->fade);
}

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/actors/ovl_BgXmasItem/bg_xmas_item/bXI_actor_ct.s")

void bXI_actor_dt(Actor* thisx, Game_Play* game_play) {
    extern void func_809086F8_jp(Game_Play* game_play, Actor* actor, void* data);
    BgXmasItem* self = (BgXmasItem*)thisx;

    func_809086F8_jp(game_play, thisx, self->itemData);
    bIT_clip_dt();
}

s32 bg_item_talking_display_limit_check(s32 kind) {
    s32 result = FALSE;

    if ((kind >= 23 && kind < 33) || kind == 5 || kind == 6) {
        result = TRUE;
    }
    return result;
}

typedef struct BgItemAnimIndex {
    s16 initial;
    s16 phase;
} BgItemAnimIndex;

typedef struct BgItemAnimBlock {
    u8 unk_00[4];
    BgItemAnimIndex index[256];
    u8 unk_404[0x80];
} BgItemAnimBlock;
typedef char BgItemAnimBlockSizeCheck[(sizeof(BgItemAnimBlock) == 0x484) ? 1 : -1];

extern BgItemTypeData* D_8090BE20_jp[];
extern f32 D_8090A0D4_jp[];

void bXI_actor_move(Actor* thisx, Game_Play* game_play) {
    BgXmasItem* self = (BgXmasItem*)thisx;
    BgItemCommonData* common = (BgItemCommonData*)self->itemData;
    BgItemCommonInfo* info = &common->commonInfo;
    info->typeDataTable = D_8090BE20_jp;
    info->posTable = D_8090A0D4_jp;
    common->flags = 0;
    if (Camera2_CheckCullingMode() != FALSE) {
        common->flags |= 1;
    }
    common->talkDisplayLimitCheck = bg_item_talking_display_limit_check;
    bg_item_common_move(game_play, (Actor*)self, common);
    {
        BgItemAnimBlock* block = (BgItemAnimBlock*)self->unk_00174;
        BgItemAnimIndex* index;
        s32 frame = game_play->unk_1EA0 & ~0xF;
        s32 i, j;
        for (i = 0; i < 4; i++, block++) {
            index = block->index;
            for (j = 0; j < 256; j++, index++) {
                index->phase = (index->initial + frame) % 3;
            }
        }
    }
}

void bXI_actor_draw(Actor* thisx, Game_Play* game_play) {
    extern void bg_item_common_draw(Game_Play*, BgItemCommonData*, BgItemDrawPartTable*);
    extern BgItemDrawPartTable D_8090B914_jp[];
    BgXmasItem* self = (BgXmasItem*)thisx;

    bg_item_common_draw(game_play, (BgItemCommonData*)self->itemData, D_8090B914_jp);
}

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/actors/ovl_BgXmasItem/bg_xmas_item/func_80909E78_jp.s")
