#include "gfx.h"
#include "m_rcp.h"
#include "sys_matrix.h"
#include "m_lib.h"
#include "unknown_structs.h"
#include "overlays/actors/ovl_Structure/ac_structure.h"
#include "ac_my_house.h"

/* GameCube role names, original native linker symbols. */
#define aMHS_goto_next_pl_scene func_80A0612C_jp
#define aMHS_set_demo_info func_80A0664C_jp
#include "m_actor_dlftbls.h"
#include "m_object.h"
#include "overlays/gamestates/ovl_play/m_play.h"
#include "m_collision_bg.h"

void func_80A05D50_jp(Actor* thisx, Game_Play* game_play);
void func_80A05F88_jp(Actor* thisx, Game_Play* game_play);
void func_80A06DF0_jp(Actor* thisx, Game_Play* game_play);
void func_80A071A0_jp(Actor* thisx, Game_Play* game_play);

#include "m_common_data.h"
#include "m_demo.h"
#include "m_field_info.h"
#include "audio.h"
#include "m_player_lib.h"
#include "m_bgm.h"
#include "overlays/actors/player_actor/m_player.h"
#include "code_variables.h"
extern f32 D_FLT_80A0744C_jp[];
extern u8 D_80A07470_jp[], D_80A07474_jp[];
extern u16 D_80A07478_jp[];
extern ActorFunc D_80A075E0_jp[];
extern s32 func_800B3534_jp(Game_Play*);
extern void func_80A061BC_jp(Actor*, f32);
extern s32 func_80A066B4_jp(Actor*, Game_Play*);
void func_80A05F88_jp(Actor* thisx, Game_Play* play);
void func_80A06068_jp(Actor* thisx, u16 se);
void func_80A06098_jp(Actor* thisx);
void aMHS_goto_next_pl_scene(Game_Play* play, Actor* thisx);
void aMHS_set_demo_info(Actor* thisx);
void func_80A0668C_jp(Actor* thisx);
void func_80A06AF4_jp(Actor* thisx, Game_Play* play);
void func_80A06B74_jp(Actor* thisx, Game_Play* play);
void func_80A06CD4_jp(Actor* thisx, s32 action);
void func_80A06CF0_jp(Actor* thisx, Game_Play* play);
void func_80A06DF0_jp(Actor* thisx, Game_Play* play);

#include "m_time.h"
#include "m_private.h"

extern s32 D_80A07480_jp[3];
extern s16 D_80A0748C_jp[];
extern s16 D_80A07494_jp[];
extern s32 D_80A07508_jp[2];
#if 0
ActorProfile MyHouse_Profile = {
    /* */ ACTOR_MY_HOUSE,
    /* */ ACTOR_PART_0,
    /* */ 0,
    /* */ 0x5800,
    /* */ GAMEPLAY_KEEP,
    /* */ sizeof(MyHouse),
    /* */ func_80A05D50_jp,
    /* */ func_80A05F88_jp,
    /* */ func_80A06DF0_jp,
    /* */ func_80A071A0_jp,
    /* */ NULL,
};
#endif

#include "m_controller.h"

extern f32 D_FLT_80A074F8_jp[2];
extern u16 D_80A07500_jp[2];
extern u16 D_80A07504_jp[2];

s32 func_80A063B4_jp(MyHouse*, Game_Play*);
s32 func_80A064E0_jp(MyHouse*, Game_Play*);

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/actors/ovl_MyHouse/ac_my_house/func_80A05D50_jp.s")

void func_80A05F88_jp(Actor* thisx, Game_Play* play) {
    MyHouse* house = (MyHouse*)thisx;
    s32 idx = thisx->fgName - 0x5800;
    s16 type = (s16)house->structure_type;
    common_data.clip.structureClip->removeInstanceProc(common_data.clip.structureClip->objectSegmentTable, 8, type, thisx);
    common_data.clip.structureClip->removeInstanceProc(common_data.clip.structureClip->paletteSegmentTable, 9, (s16)house->structure_pal, thisx);
    common_data.clip.structureClip->removeInstanceProc(common_data.clip.structureClip->shadowSegmentTable, 8, type, thisx);
    cKF_SkeletonInfo_R_dt(&house->keyframe);
    thisx->world.pos.x -= D_FLT_80A0744C_jp[idx & 1];
    thisx->world.pos.z -= 20.0f;
}

void func_80A06068_jp(Actor* thisx, u16 se) {
    sAdo_OngenTrgStart(se, &thisx->world.pos);
}

void func_80A06098_jp(Actor* thisx) {
    MyHouse* house = (MyHouse*)thisx;
    s32 frame = (s32)house->keyframe.frameControl.currentFrame;
    s32 direction = (s32)house->door_direction;
    s32 i;
    u8* frames;
    switch (direction) {
        case 0:
        case 3: frames = D_80A07470_jp; break;
        default: frames = D_80A07474_jp; break;
    }
    for (i = 0; i < 4; i++, frames++) {
        if (frame == *frames) {
            func_80A06068_jp(thisx, D_80A07478_jp[i]);
            break;
        }
    }
}

void aMHS_goto_next_pl_scene(Game_Play* play, Actor* thisx) {
    DoorData door;
    MyHouse* house = (MyHouse*)thisx;

    door.nextSceneId = D_80A07480_jp[house->house_type];
    door.exitOrientation = 4;
    door.exitType = 0;
    door.params = 0;
    door.exitPos.x = D_80A0748C_jp[house->house_type];
    door.exitPos.y = 0;
    door.exitPos.z = D_80A07494_jp[house->house_type];
    door.fgName = 0;
    door.wipeType = 1;

    goto_other_scene(play, &door, 0);
}

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/actors/ovl_MyHouse/ac_my_house/func_80A061BC_jp.s")

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/actors/ovl_MyHouse/ac_my_house/func_80A06284_jp.s")

/* GameCube counterpart: aMHS_check_player_sub */
s32 func_80A063B4_jp(MyHouse* house, Game_Play* play) {
    Player* player = get_player_actor_withoutCheck(play);
    s32 direct = house->player_idx & 1;
    s32 result = FALSE;
    f32 dx;
    f32 dz;

    if (player == NULL) {
        return FALSE;
    }

    dx = player->actor.world.pos.x - house->doorX;
    dz = player->actor.world.pos.z - house->doorZ;

    if (dx * dx + dz * dz < 1600.0f &&
        D_FLT_80A074F8_jp[direct] * dx + dz < 40.0f) {
        u16 angle = player->actor.shape.rot.y;

        if (angle > D_80A07500_jp[direct] &&
            angle < D_80A07504_jp[direct]) {
            if (chkTrigger(0x8000) == FALSE) {
                return FALSE;
            }

            if (common_data.unk_10A68) {
                common_data.unk_10A69[0] = 1;
            } else {
                result = TRUE;
            }
        }
    }

    return result;
}

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/actors/ovl_MyHouse/ac_my_house/func_80A064E0_jp.s")

void aMHS_set_demo_info(Actor* thisx) {
    MyHouse* house = (MyHouse*)thisx;
    s32 index = house->player_idx & 1;

    mDemo_Set_house_info(0.0f, D_80A07508_jp[index]);
    mDemo_Set_camera(7);
}

void func_80A0668C_jp(Actor* thisx) {
    aMHS_set_demo_info(thisx);
    mBGMPsComp_make_ps_wipe(0x28A);
}

/* GameCube counterpart: aMHS_check_player */
s32 func_80A066B4_jp(Actor* thisx, Game_Play* play) {
    MyHouse* house = (MyHouse*)thisx;
    s32 introState;

    if (house->door_direction != 0.0f) {
        if (house->door_direction == 3.0f) {
            if (mDemo_Check(6, thisx)) {
                return 1;
            }

            mDemo_Request(6, thisx, func_80A0668C_jp);
            return 0;
        } else {
            return 4;
        }
    }

    introState = func_80A064E0_jp(house, play);
    if (introState != 2) {
        if (introState == 1) {
            if (mDemo_Check(6, thisx)) {
                return 1;
            } else {
                mDemo_Request(6, thisx, func_80A0664C_jp);
                return 0;
            }
        } else {
            if (mDemo_Check(3, thisx)) {
                return 1;
            } else if (func_80A063B4_jp(house, play)) {
                mDemo_Request(3, thisx, func_80A0664C_jp);
            }
        }
    }

    return 0;
}

extern s8 D_80A07510_jp[];

void aMHS_make_bgOffset(mCoBG_unkStruct2* arg0, s8 arg1, s32 arg2) {
    s32 var_v0 = (arg2 == 0) ? 0 : 0x60;
    s32 i;

    for (i = 0; i != 16; i++, arg0++) {
        arg0->unk0 = 0x64;
        arg0->unk1 = (D_80A07510_jp[var_v0 + i * 6 + 0] != 0xB) ? D_80A07510_jp[var_v0 + i * 6 + 0] : arg1;
        arg0->unk2 = (D_80A07510_jp[var_v0 + i * 6 + 1] != 0xB) ? D_80A07510_jp[var_v0 + i * 6 + 1] : arg1;
        arg0->unk3 = (D_80A07510_jp[var_v0 + i * 6 + 2] != 0xB) ? D_80A07510_jp[var_v0 + i * 6 + 2] : arg1;
        arg0->unk4 = (D_80A07510_jp[var_v0 + i * 6 + 3] != 0xB) ? D_80A07510_jp[var_v0 + i * 6 + 3] : arg1;
        arg0->unk5 = (D_80A07510_jp[var_v0 + i * 6 + 4] != 0xB) ? D_80A07510_jp[var_v0 + i * 6 + 4] : arg1;
        arg0->unk6 = D_80A07510_jp[var_v0 + i * 6 + 5];
    }
}

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/actors/ovl_MyHouse/ac_my_house/func_80A068AC_jp.s")

s32 func_80A06A58_jp(Actor* thisx) {
    s32 time = common_data.time.nowSec;
    MyHouse* house = (MyHouse*)thisx;

    if (house->light_override == 0 &&
        mPr_NullCheckPersonalID(
            &common_data.save.homes[house->player_idx].ownerID)) {
        return 0;
    }

    if (time >= 64800 || time < 18000) {
        return 1;
    }

    return 0;
}

void func_80A06AF4_jp(Actor* thisx, Game_Play* play) {
    switch (func_80A066B4_jp(thisx, play)) {
        case 1: func_80A06CD4_jp(thisx, 1); break;
        case 4:
            if (func_800B3534_jp(play)) {
                func_80A061BC_jp(thisx, 1.0f);
                func_80A06CD4_jp(thisx, 2);
            }
            break;
    }
}

void func_80A06B74_jp(Actor* thisx, Game_Play* play) {
    if (thisx == ((Player*)get_player_actor_withoutCheck((Game_Play*)gamePT))->unk_122C((Game_Play*)gamePT)) {
        mBGMPsComp_make_ps_wipe(0x28A);
        func_80A061BC_jp(thisx, 1.0f);
        func_80A06CD4_jp(thisx, 2);
    }
}

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/actors/ovl_MyHouse/ac_my_house/func_80A06BE0_jp.s")

void func_80A06CD4_jp(Actor* thisx, s32 action) {
    MyHouse* house = (MyHouse*)thisx;
    house->action_proc = D_80A075E0_jp[action];
}

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/actors/ovl_MyHouse/ac_my_house/func_80A06CF0_jp.s")

void func_80A06DF0_jp(Actor* thisx, Game_Play* play) {
    MyHouse* house = (MyHouse*)thisx;
    mFI_SetFG_common((u16)(house->player_idx + 0xF0DF), thisx->home.pos, FALSE);
    func_80A06CF0_jp(thisx, play);
    thisx->update = func_80A06CF0_jp;
}

// aMHS_actor_draw_before
#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/actors/ovl_MyHouse/ac_my_house/func_80A06E64_jp.s")

// aMHS_actor_draw_after
#include "m_kankyo.h"
#include "sys_matrix.h"
#include "m_rcp.h"

extern s16 D_80A0760C_jp[];
extern Gfx* D_80A07610_jp[][2];

s32 func_80A06A58_jp(Actor* thisx);

s32 func_80A07008_jp(Game_Play* play, SkeletonInfoR* skeleton,
                     s32 joint, Gfx** shape, u8* flags,
                     void* arg, s_xyz* rotation,
                     xyz_t* translation) {
    GraphicsContext* graph = play->state.gfxCtx;
    StructureActor* house = (StructureActor*)arg;

    if (joint == 11) {
        s32 winter;
        Mtx* matrix = _Matrix_to_Mtx_new(graph);

        if (matrix != NULL) {
            winter = common_data.time.season == 3;

            _texture_z_light_fog_prim_shadow(graph);

            OPEN_SHADOW_DISP(graph);

            gSPSegment(
                __shadow_gfx++, 8,
                common_data.clip.structureClip->getPalSegment(
                    (s16)house->unk_2BC));

            gSPSegment(
                __shadow_gfx++, 6,
                common_data.clip.structureClip->getObjectSegment(
                    (s16)house->unk_2C0));

            if (func_80A06A58_jp((Actor*)arg)) {
                gDPSetPrimColor(__shadow_gfx++, 0, 120,
                                255, 255, 150, 0);
            } else {
                gDPSetPrimColor(__shadow_gfx++, 0, 0,
                                0, 0, 0, 0);
            }

            gSPMatrix(__shadow_gfx++, matrix,
                      G_MTX_NOPUSH | G_MTX_LOAD |
                      G_MTX_MODELVIEW);

            gSPDisplayList(
                __shadow_gfx++,
                D_80A07610_jp[house->unk_2B8][winter]);

            CLOSE_SHADOW_DISP(graph);
        }
    }

    return TRUE;
}


// aMHS_actor_draw
/* Native player house renderer; original N64 behavior. */
extern ShadowData** D_80A07628_jp[];

s32 func_80A06E64_jp(Game_Play*, SkeletonInfoR*, s32, Gfx**,
                     u8*, void*, s_xyz*, xyz_t*);
s32 func_80A07008_jp(Game_Play*, SkeletonInfoR*, s32, Gfx**,
                     u8*, void*, s_xyz*, xyz_t*);

void func_80A071A0_jp(Actor* thisx, Game_Play* play) {
    GraphicsContext* gfx = play->state.gfxCtx;
    StructureActor* house = (StructureActor*)thisx;
    SkeletonInfoR* skeleton = &house->skeletonInfo;
    ShadowData** shadows;
    Mtx* matrix;

    matrix = GRAPH_ALLOC_NO_ALIGN(
        gfx, sizeof(Mtx) * skeleton->skeleton->unk01);

    if (matrix != NULL) {
        _texture_z_light_fog_prim(gfx);

        OPEN_POLY_OPA_DISP(gfx);

        gSPSegment(
            __polyOpa++, 8,
            common_data.clip.structureClip->getPalSegment(
                (s16)house->unk_2BC));

        SegmentBaseAddress[6] =
            (uintptr_t)common_data.clip.structureClip->getObjectSegment(
                (s16)house->unk_2C0) - K0BASE;

        gSPSegment(
            __polyOpa++, 6,
            common_data.clip.structureClip->getObjectSegment(
                (s16)house->unk_2C0));

        CLOSE_POLY_OPA_DISP(gfx);

        cKF_Si3_draw_R_SV(play, skeleton, matrix,
                          func_80A06E64_jp, func_80A07008_jp,
                          thisx);

        shadows = D_80A07628_jp[house->unk_2B8];

        Matrix_translate(thisx->world.pos.x,
                         thisx->world.pos.y,
                         thisx->world.pos.z, 0);

        Matrix_scale(0.01f, 0.01f, 0.01f, 1);

        common_data.clip.unk_074->unk_04(
            play, shadows[house->unk_2B4 & 1],
            house->unk_2C0);
    }
}
