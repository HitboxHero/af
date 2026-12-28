#include "gfx.h"
#include "m_rcp.h"
#include "sys_matrix.h"
#include "code_variables.h"
#include "m_lib.h"
#include "unknown_structs.h"
#include "ac_kamakura.h"
#include "m_actor_dlftbls.h"
#include "m_object.h"
#include "overlays/gamestates/ovl_play/m_play.h"
#include "m_common_data.h"
#include "m_field_info.h"
#include "m_player_lib.h"
#include "m_snowman.h"
#include "m_name_table.h"
#include "m_police_box.h"
#include "m_demo.h"
#include "m_collision_bg.h"
#include "macros.h"
#include "overlays/actors/ovl_Structure/ac_structure.h"
#include "overlays/actors/player_actor/m_player.h"
#define aKKR_check_player func_80A055EC_jp

void aKKR_actor_ct(Actor* thisx, Game_Play* game_play);
void aKKR_actor_dt(Actor* thisx, Game_Play* game_play);
void aKKR_actor_init(Actor* thisx, Game_Play* game_play);
void aKKR_actor_draw(Actor* thisx, Game_Play* game_play);


extern mCoBG_unkStruct2* D_80A05C10_jp[2];
extern f32 D_FLT_80A05C18_jp[3];
extern f32 D_FLT_80A05C24_jp[3];

extern void func_80A0510C_jp(Actor*, s32), func_80A052F4_jp(Actor*, s32);
extern ActorFunc D_80A05C30_jp[];
extern DoorData D_80A05BBC_jp;
void func_80A05760_jp(StructureActor* st, s32 action);
void func_80A054F4_jp(Actor* thisx, Game_Play* play);
s32 aKKR_check_player(Actor* thisx, Game_Play* play);
void func_80A05690_jp(Actor* thisx, Game_Play* play);
void func_80A05780_jp(Actor* thisx, Game_Play* play);

#if 0
ActorProfile Kamakura_Profile = {
    /* */ ACTOR_KAMAKURA,
    /* */ ACTOR_PART_0,
    /* */ 0,
    /* */ 0x5829,
    /* */ GAMEPLAY_KEEP,
    /* */ sizeof(Kamakura),
    /* */ aKKR_actor_ct,
    /* */ aKKR_actor_dt,
    /* */ aKKR_actor_init,
    /* */ aKKR_actor_draw,
    /* */ NULL,
};
#endif

void aKKR_actor_ct(Actor* thisx, Game_Play* play) {
    func_80A0510C_jp(thisx, 1);
    func_80A05760_jp((StructureActor*)thisx, 0);
    func_80A052F4_jp(thisx, 1);
}

void aKKR_actor_dt(Actor* thisx, Game_Play* play) {
    common_data.clip.structureClip->removeInstanceProc(common_data.clip.structureClip->objectSegmentTable, 8, 0x1A, thisx);
    common_data.clip.structureClip->removeInstanceProc(common_data.clip.structureClip->paletteSegmentTable, 9, 0x43, thisx);
    common_data.clip.structureClip->removeInstanceProc(common_data.clip.structureClip->shadowSegmentTable, 8, 0x1A, thisx);
    func_80A0510C_jp(thisx, 0);
}

void func_80A0510C_jp(Actor* thisx, s32 enable) {
    u16* item;
    s32 isBuriedItem;
    xyz_t pos;

    xyz_t_move(&pos, &thisx->world.pos);
    pos.z += 80.0f;
    if (enable == 0) {
        mFI_SetFG_common(0, pos, 1);
        return;
    }
    item = mFI_GetUnitFG(pos);
    if (item != NULL) {
        if (mSN_ClearSnowman(item) == 0) {
            isBuriedItem = *item >= 0x2A;
            if (!isBuriedItem || !(isBuriedItem = *item < 0x43)) {
                isBuriedItem = *item == 0x5C;
            }
            if (isBuriedItem == 1) {
                mPB_keep_item(bg_item_fg_sub_dig2take_conv(*item));
                mFI_SetFG_common(0xFFFF, pos, 1);
                mFI_Wpos2DepositOFF(pos);
                return;
            }
            mFI_Wpos2DepositOFF(pos);
            mPB_keep_item(*item);
            mFI_SetFG_common(0xFFFF, pos, 1);
            return;
        }
        mFI_SetFG_common(0xFFFF, pos, 1);
    }
}

/* GameCube aKKR_set_bgOffset: native height-table layout and original debug lines. */
void func_80A052F4_jp(Actor* thisx, s32 heightTableIndex) {
    s32 i;
    xyz_t pos;
    mCoBG_unkStruct2* offsetTable = D_80A05C10_jp[heightTableIndex];

    for (i = 0; i < ARRAY_COUNT(D_FLT_80A05C24_jp); i++) {
        pos.z = D_FLT_80A05C24_jp[i] + thisx->home.pos.z;
        pos.x = D_FLT_80A05C18_jp[0] + thisx->home.pos.x;
        mCoBG_SetPluss5PointOffset_file(pos, *offsetTable, "../ac_kamakura_move.c_inc", 178);
        offsetTable++;
        pos.x = D_FLT_80A05C18_jp[1] + thisx->home.pos.x;
        mCoBG_SetPluss5PointOffset_file(pos, *offsetTable, "../ac_kamakura_move.c_inc", 182);
        offsetTable++;
        pos.x = D_FLT_80A05C18_jp[2] + thisx->home.pos.x;
        mCoBG_SetPluss5PointOffset_file(pos, *offsetTable, "../ac_kamakura_move.c_inc", 186);
        offsetTable++;
    }
}

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/actors/ovl_Kamakura/ac_kamakura/func_80A054F4_jp.s")


s32 aKKR_check_player(Actor* thisx, Game_Play* play) {
    Actor* player = (Actor*)get_player_actor_withoutCheck(play);
    s32 result = FALSE;
    f32 dx, dz;
    if (player == NULL) {
        return FALSE;
    }
    dx = player->world.pos.x - thisx->world.pos.x;
    dz = player->world.pos.z - (thisx->world.pos.z + 40.0f);
    if ((u16)player->shape.rot.y > 0x6000 && (u16)player->shape.rot.y < 0xA000 && dx * dx + dz * dz < 1600.0f) {
        result = TRUE;
    }
    return result;
}

void func_80A05690_jp(Actor* thisx, Game_Play* play) {
    xyz_t pos;
    if (get_player_actor_withoutCheck((Game_Play*)gamePT)->unk_122C((Game_Play*)gamePT) == thisx) {
        func_80A054F4_jp(thisx, play);
        goto_other_scene(play, &D_80A05BBC_jp, 1);
    } else if (aKKR_check_player(thisx, play)) {
        pos.x = thisx->world.pos.x;
        pos.y = get_player_actor_withoutCheck(play)->actor.world.pos.y;
        pos.z = thisx->world.pos.z + 68.0f;
        mPlib_request_main_door_type1(play, &pos, -0x8000, 1, thisx);
    }
}

void func_80A05760_jp(StructureActor* st, s32 action) {
    st->process = D_80A05C30_jp[action];
    st->unk_2B4 = action;
}

#include "m_demo.h"
#include "m_player_lib.h"

void func_80A05780_jp(Actor* thisx, Game_Play* game) {
    Game_Play* play = game;
    StructureActor* structure = (StructureActor*)thisx;
    Actor* player = (Actor*)get_player_actor_withoutCheck(play);
    s32 bx, bz;
    s32 playerBx, playerBz;

    mFI_Wpos2BlockNum(&bx, &bz, thisx->world.pos);
    mFI_Wpos2BlockNum(&playerBx, &playerBz, player->world.pos);

    if (!mDemo_Check(1, player) && !mDemo_Check(5, player) &&
        (bx != playerBx || bz != playerBz)) {
        Actor_delete(thisx);
    } else {
        ((ActorFunc)structure->process)(thisx, play);
    }
}

void aKKR_actor_init(Actor* thisx, Game_Play* play) {
    mFI_SetFG_common(0xF0F3, thisx->home.pos, 0);
    func_80A05780_jp(thisx, play);
    thisx->update = func_80A05780_jp;
}

extern Gfx kamakura_DL_model[];
extern Gfx obj_w_kamakura_window_model[];
extern ShadowData D_80A05BA8_jp;

void aKKR_actor_draw(Actor* thisx, Game_Play* play) {
    GraphicsContext* gfx = play->state.gfxCtx;
    s32 time = common_data.time.nowSec;
    s32 object = common_data.clip.structureClip->getObjectSegment(0x1A);
    u16* palette = common_data.clip.structureClip->getPalSegment(0x43);
    Mtx* matrix = _Matrix_to_Mtx_new(gfx);

    if (matrix != NULL) {
        _texture_z_light_fog_prim_npc(gfx);

        OPEN_POLY_OPA_DISP(gfx);

        gSPMatrix(__polyOpa++, matrix,
                  G_MTX_NOPUSH | G_MTX_LOAD | G_MTX_MODELVIEW);
        gSPSegment(__polyOpa++, 8, palette);
        SegmentBaseAddress[6] = (uintptr_t)object - K0BASE;
        gSPSegment(__polyOpa++, 6, object);
        gDPPipeSync(__polyOpa++);

        if (time >= 0x5460 && time < 0xFD20) {
            gDPSetEnvColor(__polyOpa++, 0, 0, 0, 0);
        } else {
            gDPSetEnvColor(__polyOpa++, 255, 255, 150, 120);
        }

        gSPDisplayList(__polyOpa++, kamakura_DL_model);

        CLOSE_POLY_OPA_DISP(gfx);

        _texture_z_light_fog_prim_shadow(gfx);

        OPEN_SHADOW_DISP(gfx);

        gSPMatrix(__shadow_gfx++, matrix,
                  G_MTX_NOPUSH | G_MTX_LOAD | G_MTX_MODELVIEW);
        gSPSegment(__shadow_gfx++, 8, palette);
        SegmentBaseAddress[6] = (uintptr_t)object - K0BASE;
        gSPSegment(__shadow_gfx++, 6, object);
        gDPPipeSync(__shadow_gfx++);

        if (time >= 0x5460 && time < 0xFD20) {
            gDPSetPrimColor(__shadow_gfx++, 0, 0, 0, 0, 0, 0);
        } else {
            gDPSetPrimColor(__shadow_gfx++, 0, 120, 255, 255, 150, 0);
        }

        gSPDisplayList(__shadow_gfx++, obj_w_kamakura_window_model);

        CLOSE_SHADOW_DISP(gfx);

        common_data.clip.unk_074->unk_04(play, &D_80A05BA8_jp, 0x1A);
    }
}
