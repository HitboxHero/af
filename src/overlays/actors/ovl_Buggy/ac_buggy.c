#include "m_police_box.h"

/* Established GameCube role names, original native linker symbols. */
#define aBGY_check_player2 func_80A0024C_jp
#define aBGY_check_player func_80A002A8_jp

/* Established GameCube role names, original native linker symbols. */
#define aBGY_set_bgOffset func_809FFF90_jp
#include "m_name_table.h"
#include "m_snowman.h"
#include "ac_buggy.h"
#include "m_actor_dlftbls.h"
#include "m_object.h"
#include "overlays/gamestates/ovl_play/m_play.h"

#define aBGY_rewrite_out_data func_80A00190_jp

void aBGY_actor_ct(Actor* thisx, Game_Play* game_play);
void aBGY_actor_dt(Actor* thisx, Game_Play* game_play);
void aBGY_actor_init(Actor* thisx, Game_Play* game_play);
void aBGY_actor_draw(Actor* thisx, Game_Play* game_play);

#include "m_common_data.h"
#include "m_demo.h"
#include "m_field_info.h"
#include "m_event.h"
#include "m_bgm.h"
#include "m_player_lib.h"
#include "overlays/actors/player_actor/m_player.h"
#include "code_variables.h"

enum {
    BUGGY_ACTION_WAIT,
    BUGGY_ACTION_OPEN_WAIT,
    BUGGY_ACTION_CLOSE_DOOR,
    BUGGY_ACTION_OPEN_DOOR
};

extern void func_809FFDA8_jp(Actor*, s32);
extern void func_8007D58C_jp(void);
extern s32 func_800B5F18_jp(Game_Play*);
extern DoorData D_80A00C80_jp;
extern ActorFunc D_80A00CF4_jp[];
extern BaseAnimationR* D_80A00D04_jp[];
extern f32 D_FLT_80A00D0C_jp[], D_FLT_80A00D1C_jp[], D_FLT_80A00D2C_jp[];
void aBGY_actor_dt(Actor* thisx, Game_Play* play);
void aBGY_rewrite_out_data(Actor* thisx, Game_Play* play);
s32 aBGY_check_player2(Game_Play* play);
s32 aBGY_check_player(Actor* thisx, Game_Play* play);
s32 func_80A00378_jp(void);
void func_80A003A4_jp(Actor* thisx);
void func_80A00400_jp(Actor* thisx, Game_Play* play);
void func_80A004A4_jp(Actor* thisx, Game_Play* play);
void func_80A005CC_jp(Actor* thisx, Game_Play* play);
void func_80A00600_jp(Actor* thisx, Game_Play* play);
void func_80A00634_jp(Actor* thisx, s32 action);
void func_80A006F0_jp(Actor* thisx, Game_Play* play);
void aBGY_actor_init(Actor* thisx, Game_Play* play);

#include "m_collision_bg.h"
extern mCoBG_unkStruct2* D_80A00CD4_jp[2];
extern f32 D_FLT_80A00CDC_jp[3], D_FLT_80A00CE8_jp[3];

#if 0
ActorProfile Buggy_Profile = {
    /* */ ACTOR_BUGGY,
    /* */ ACTOR_PART_0,
    /* */ 0,
    /* */ 0x5827,
    /* */ GAMEPLAY_KEEP,
    /* */ sizeof(Buggy),
    /* */ aBGY_actor_ct,
    /* */ aBGY_actor_dt,
    /* */ aBGY_actor_init,
    /* */ aBGY_actor_draw,
    /* */ NULL,
};
#endif

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/actors/ovl_Buggy/ac_buggy/aBGY_actor_ct.s")

void aBGY_actor_dt(Actor* thisx, Game_Play* play) {
    common_data.clip.structureClip->removeInstanceProc(common_data.clip.structureClip->objectSegmentTable, 8, 0x18, thisx);
    common_data.clip.structureClip->removeInstanceProc(common_data.clip.structureClip->paletteSegmentTable, 9, 0x41, thisx);
    common_data.clip.structureClip->removeInstanceProc(common_data.clip.structureClip->shadowSegmentTable, 8, 0x18, thisx);
    func_809FFDA8_jp(thisx, FALSE);
    cKF_SkeletonInfo_R_dt(&((Buggy*)thisx)->keyframe);
    func_8007D58C_jp();
}

void func_809FFDA8_jp(Actor* thisx, s32 enable) {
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

void aBGY_set_bgOffset(Actor* thisx, s32 index) {
    s32 i;
    xyz_t pos;
    mCoBG_unkStruct2* offset = D_80A00CD4_jp[index];

    /* The native collision helper converts only X/Z to unit coordinates. */
    for (i = 0; i < 3; i++) {
        pos.z = D_FLT_80A00CE8_jp[i] + thisx->home.pos.z;

        pos.x = D_FLT_80A00CDC_jp[0] + thisx->home.pos.x;
        mCoBG_SetPluss5PointOffset_file(
            pos, *offset, "../ac_buggy_move.c_inc", 188);
        offset++;

        pos.x = D_FLT_80A00CDC_jp[1] + thisx->home.pos.x;
        mCoBG_SetPluss5PointOffset_file(
            pos, *offset, "../ac_buggy_move.c_inc", 192);
        offset++;

        pos.x = D_FLT_80A00CDC_jp[2] + thisx->home.pos.x;
        mCoBG_SetPluss5PointOffset_file(
            pos, *offset, "../ac_buggy_move.c_inc", 196);
        offset++;
    }
}

void aBGY_rewrite_out_data(Actor* thisx, Game_Play* play) {
    DoorData* door = &common_data.structureExitDoorData;
    if (play->unk_1EE3 == 0) {
        xyz_t pos;
        door->nextSceneId = common_data.save.sceneNo;
        door->exitOrientation = 0;
        door->exitType = 0;
        door->params = 3;
        pos.x = thisx->world.pos.x;
        pos.z = thisx->world.pos.z + 100.0f;
        pos.y = thisx->world.pos.y;
        door->exitPos.x = pos.x;
        door->exitPos.y = pos.y;
        door->exitPos.z = pos.z;
        door->fgName = 0x5827;
        door->wipeType = 1;
        mBGMPsComp_make_ps_wipe(0x28A);
    }
}

s32 aBGY_check_player2(Game_Play* play) {
    Actor* player = (Actor*)get_player_actor_withoutCheck(play);
    s32 result = FALSE;

    if ((u16)player->world.rot.y > 0x6000 &&
        (u16)player->world.rot.y < 0xA000 &&
        player->speed > 0.0f) {
        result = TRUE;
    }

    return result;
}

s32 aBGY_check_player(Actor* thisx, Game_Play* play) {
    Actor* player = (Actor*)get_player_actor_withoutCheck(play);
    s32 result = 0;
    f32 dx;
    f32 dz;

    if (player == NULL) {
        return 0;
    }

    dx = player->world.pos.x - thisx->world.pos.x;
    dz = player->world.pos.z - (thisx->world.pos.z + 60.0f);

    if ((u16)player->shape.rot.y > 0x6000 && (u16)player->shape.rot.y < 0xA000 &&
        dx * dx + dz * dz < 480.0f) {
        result = 2;
    } else if (dx * dx + dz * dz < 1200.0f) {
        result = 1;
    }

    return result;
}

// Return the original event-open state for the fortune teller tent.
s32 func_80A00378_jp(void) {
    if (func_8007D318_jp(5)) return 2;
    return 1;
}

// Configure the original closed-tent dialogue.
void func_80A003A4_jp(Actor* thisx) {
    Color_RGBA8 color;
    mDemo_Set_msg_num(0x7D5);
    mDemo_Set_talk_display_name(0);
    mDemo_Set_ListenAble();
    color.r = 145;
    color.g = 60;
    color.b = 40;
    color.a = 255;
    mDemo_Set_talk_window_color(&color);
}

void func_80A00400_jp(Actor* thisx, Game_Play* play) {
    if (mDemo_Check(7, thisx) == TRUE) {
        return;
    }

    if (func_80A00378_jp() == 2) {
        if (aBGY_check_player(thisx, play)) {
            func_80A00634_jp(thisx, 3);
        }
    } else {
        s32 angle = thisx->yawTowardsPlayer;

        if ((angle >= 0 ? angle : -angle) < 0x2000) {
            mDemo_Request(7, thisx, func_80A003A4_jp);
        }
    }
}


#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/actors/ovl_Buggy/ac_buggy/func_80A004A4_jp.s")

// Wait for the closing animation, then return to closed waiting.
void func_80A005CC_jp(Actor* thisx, Game_Play* play) {
    if (((Buggy*)thisx)->keyframe_state == 1) func_80A00634_jp(thisx, BUGGY_ACTION_WAIT);
}

// Wait for the opening animation, then return to open waiting.
void func_80A00600_jp(Actor* thisx, Game_Play* play) {
    if (((Buggy*)thisx)->keyframe_state == 1) func_80A00634_jp(thisx, BUGGY_ACTION_OPEN_WAIT);
}

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/actors/ovl_Buggy/ac_buggy/func_80A00634_jp.s")

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/actors/ovl_Buggy/ac_buggy/func_80A006F0_jp.s")

void aBGY_actor_init(Actor* thisx, Game_Play* play) {
    mFI_SetFG_common(0xF0F1, thisx->home.pos, FALSE);
    func_80A006F0_jp(thisx, play);
    thisx->update = func_80A006F0_jp;
}

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/actors/ovl_Buggy/ac_buggy/func_80A00874_jp.s")

/* GameCube aBGY_actor_draw_after; original N64 behavior. */
#include "gfx.h"
#include "m_rcp.h"
#include "sys_matrix.h"

extern Gfx* D_80A00D3C_jp[];

s32 func_80A00918_jp(
    Game_Play* play, SkeletonInfoR* skeleton, s32 joint,
    Gfx** dlist, u8* displayFlag, void* arg,
    s_xyz* rotation, xyz_t* translation) {
    GraphicsContext* gfx = play->state.gfxCtx;
    s32 time = common_data.time.nowSec;
    s32 winter;

    if (joint == 7) {
        Mtx* matrix = _Matrix_to_Mtx_new(gfx);

        if (matrix != NULL) {
            s32 object =
                common_data.clip.structureClip->getObjectSegment(0x18);
            u16* palette =
                common_data.clip.structureClip->getPalSegment(0x41);
            winter = common_data.time.season == 3;

            _texture_z_light_fog_prim_shadow(gfx);

            OPEN_SHADOW_DISP(gfx);

            gSPSegment(__shadow_gfx++, 8, palette);
            gSPSegment(__shadow_gfx++, 6, object);
            gDPPipeSync(__shadow_gfx++);

            if (time >= 0xFD20 || time < 0x4650) {
                gDPSetPrimColor(
                    __shadow_gfx++, 0, 120, 255, 255, 150, 0);
            } else {
                gDPSetPrimColor(
                    __shadow_gfx++, 0, 0, 0, 0, 0, 0);
            }

            gSPMatrix(__shadow_gfx++, matrix,
                      G_MTX_NOPUSH | G_MTX_LOAD | G_MTX_MODELVIEW);

            gSPDisplayList(__shadow_gfx++, D_80A00D3C_jp[winter]);

            CLOSE_SHADOW_DISP(gfx);
        }
    }

    return 1;
}

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/actors/ovl_Buggy/ac_buggy/aBGY_actor_draw.s")
