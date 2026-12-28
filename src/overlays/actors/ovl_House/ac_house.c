#include "gfx.h"
#include "m_lib.h"
#include "m_npc_schedule.h"
#include "6A5B00.h"

extern s32 func_8007D650_jp(void);
#include "unknown_structs.h"
#include "m_police_box.h"

/* Established GameCube role names, original native linker symbols. */
#define aHUS_set_bgOffset func_80A042A4_jp

/* GameCube role names, original native linker symbols. */
#define aHUS_ctrl_light func_80A044A4_jp
#define aHUS_check_open func_80A041D8_jp
#define aHUS_wait func_80A04590_jp
#define aHUS_open_door func_80A046C8_jp
#define aHUS_actor_draw_before func_80A04880_jp
#define aHUS_actor_draw_after func_80A04908_jp
#include "m_name_table.h"
#include "m_snowman.h"
#include "ac_house.h"
#include "m_actor_dlftbls.h"
#include "m_object.h"
#include "overlays/gamestates/ovl_play/m_play.h"

void aHUS_actor_ct(Actor* thisx, Game_Play* game_play);
void aHUS_actor_dt(Actor* thisx, Game_Play* game_play);
void aHUS_actor_init(Actor* thisx, Game_Play* game_play);
void aHUS_actor_draw(Actor* thisx, Game_Play* game_play);

#include "m_common_data.h"
#include "m_demo.h"
#include "m_field_info.h"
#include "audio.h"
#include "m_player_lib.h"
#include "m_bgm.h"
#include "overlays/actors/player_actor/m_player.h"
#include "code_variables.h"
extern s32 D_80A04D14_jp[], D_80A04D24_jp[];
extern u16 D_80A04D34_jp[];
extern ActorFunc D_80A04E20_jp[];
extern void func_80A03E08_jp(Actor*, f32);
void aHUS_actor_dt(Actor* thisx, Game_Play* play);
void func_80A039C0_jp(Actor* thisx, u16 se);
void func_80A039F0_jp(Actor* thisx, s32 keep);
void func_80A03BD8_jp(Actor* thisx);
s32 func_80A03C64_jp(Actor* thisx, Game_Play* play);
void func_80A0401C_jp(Actor* thisx);
s32 func_80A040B4_jp(Actor* thisx, Game_Play* play);
void func_80A041A4_jp(Actor* thisx);
s32 aHUS_check_open(Actor* thisx, Game_Play* play);
void aHUS_ctrl_light(Actor* thisx);
void aHUS_wait(Actor* thisx, Game_Play* play);
void func_80A04654_jp(Actor* thisx, Game_Play* play);
void aHUS_open_door(Actor* thisx, Game_Play* play);
void func_80A0477C_jp(Actor* thisx, s32 action);
void func_80A04798_jp(Actor* thisx, Game_Play* play);
void aHUS_actor_init(Actor* thisx, Game_Play* play);

#include "m_time.h"
#include "m_rcp.h"
#include "sys_matrix.h"
#include "overlays/actors/ovl_Structure/ac_structure.h"

extern ActorProfile House_Profile;
extern DoorData D_80A04D3C_jp;
extern Gfx* D_80A04E30_jp[5][2];

extern s32 func_800B3534_jp(Game_Play*);
void func_80A03EE4_jp(Actor*, Game_Play*);
#include "m_collision_bg.h"
extern mCoBG_unkStruct2* D_80A04E00_jp[2];
extern f32 D_FLT_80A04E08_jp[3], D_FLT_80A04E14_jp[3];

#if 0
ActorProfile House_Profile = {
    /* */ ACTOR_HOUSE,
    /* */ ACTOR_PART_0,
    /* */ 0,
    /* */ 0x5000,
    /* */ GAMEPLAY_KEEP,
    /* */ sizeof(House),
    /* */ aHUS_actor_ct,
    /* */ aHUS_actor_dt,
    /* */ aHUS_actor_init,
    /* */ aHUS_actor_draw,
    /* */ NULL,
};
#endif

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/actors/ovl_House/ac_house/aHUS_actor_ct.s")

void aHUS_actor_dt(Actor* thisx, Game_Play* play) {
    House* house = (House*)thisx;
    common_data.clip.structureClip->removeInstanceProc(common_data.clip.structureClip->objectSegmentTable, 8, (s16)house->structure_type, thisx);
    common_data.clip.structureClip->removeInstanceProc(common_data.clip.structureClip->paletteSegmentTable, 9, (s16)house->structure_pal, thisx);
    common_data.clip.structureClip->removeInstanceProc(common_data.clip.structureClip->shadowSegmentTable, 8, (s16)house->structure_type, thisx);
    func_80A039F0_jp(thisx, FALSE);
    cKF_SkeletonInfo_R_dt(&house->keyframe);
}

void func_80A039C0_jp(Actor* thisx, u16 se) {
    sAdo_OngenTrgStart(se, &thisx->world.pos);
}

void func_80A039F0_jp(Actor* thisx, s32 enable) {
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

void func_80A03BD8_jp(Actor* thisx) {
    House* house = (House*)thisx;
    s32 frame = (s32)house->keyframe.frameControl.currentFrame;
    s32 i;
    s32* frames;
    switch (house->request_type) {
        case 1:
        case 3: frames = D_80A04D14_jp; break;
        default: frames = D_80A04D24_jp; break;
    }
    for (i = 0; i < 4; i++, frames++) {
        if (frame == *frames) {
            func_80A039C0_jp(thisx, D_80A04D34_jp[i]);
            break;
        }
    }
}

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/actors/ovl_House/ac_house/func_80A03C64_jp.s")

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/actors/ovl_House/ac_house/func_80A03E08_jp.s")

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/actors/ovl_House/ac_house/func_80A03EE4_jp.s")

void func_80A0401C_jp(Actor* thisx) {
    House* house = (House*)thisx;
    Color_RGBA8 color;
    s32 msg;
    if (house->absent_reason == 2.0f) msg = 0x1363 + house->looks;
    else msg = 0x2AFE;
    mDemo_Set_msg_num(msg);
    mDemo_Set_talk_display_name(FALSE);
    mDemo_Set_camera(TRUE);
    mPlib_Set_able_hand_all_item_in_demo(TRUE);
    mDemo_Set_ListenAble();
    color.r = 145;
    color.g = 60;
    color.b = 40;
    color.a = 255;
    mDemo_Set_talk_window_color(&color);
}

/* Corresponding GameCube source name, original N64 linker symbol retained. */
#define aHUS_check_player func_80A040B4_jp
s32 aHUS_check_player(Actor* thisx, Game_Play* play) {
    s32 ret = 0;
    House* house = (House*)thisx;
    Player* player = get_player_actor_withoutCheck(play);
    NpsSchedule* schedule;
    Animal_c* animal;
    u16 name;

    if (player == NULL) {
        return 0;
    }

    name = thisx->fgName;
    name = name + 0xA005;

    if (player->itemInFront == name && chkTrigger(0x8000)) {
        if ((mEv_CheckFirstJob() == TRUE ||
             mEv_check_status(13, 1)) == TRUE) {
            house->schedule = 0;
        } else {
            animal = house->animal;
            schedule = mNPS_get_schedule_area(&animal->id);
            house->schedule = schedule->currentType;
        }

        if (func_80A03C64_jp(thisx, play)) {
            mDemo_Request(8, thisx, func_80A0401C_jp);
        } else {
            ret = 2;
        }
    }

    return ret;
}

void func_80A041A4_jp(Actor* thisx) {
    mDemo_Set_house_info(40.0f, 4);
    mDemo_Set_camera(7);
}

s32 aHUS_check_open(Actor* thisx, Game_Play* play) {
    s32 result = 0;
    House* house = (House*)thisx;
    s32 request;

    if (mDemo_Check(3, thisx)) {
        return 2;
    } else {
        request = house->request_type;

        if (request == 0) {
            if (func_80A040B4_jp(thisx, play) == 2) {
                mDemo_Request(3, thisx, func_80A041A4_jp);
            }

            result = 0;
        } else if (request == 1 || request == 2) {
            result = 1;
        } else if (request == 3) {
            result = 2;
        } else if (request == 4) {
            result = 3;
        }
    }

    return result;
}

void aHUS_set_bgOffset(Actor* thisx, s32 index) {
    s32 i;
    xyz_t pos;
    mCoBG_unkStruct2* offset = D_80A04E00_jp[index];

    /* The native collision helper converts only X/Z to unit coordinates. */
    for (i = 0; i < 3; i++) {
        pos.z = D_FLT_80A04E14_jp[i] + thisx->home.pos.z;

        pos.x = D_FLT_80A04E08_jp[0] + thisx->home.pos.x;
        mCoBG_SetPluss5PointOffset_file(
            pos, *offset, "../ac_house_move.c_inc", 582);
        offset++;

        pos.x = D_FLT_80A04E08_jp[1] + thisx->home.pos.x;
        mCoBG_SetPluss5PointOffset_file(
            pos, *offset, "../ac_house_move.c_inc", 586);
        offset++;

        pos.x = D_FLT_80A04E08_jp[2] + thisx->home.pos.x;
        mCoBG_SetPluss5PointOffset_file(
            pos, *offset, "../ac_house_move.c_inc", 590);
        offset++;
    }
}

/* Native N64 writes an integer light flag; later GC returns a float. */
void aHUS_ctrl_light(Actor* thisx) {
    Animal_c* animal = ((House*)thisx)->animal;
    NpsSchedule* schedule = mNPS_get_schedule_area(&animal->id);
    s32 time = common_data.time.nowSec;

    if (schedule == NULL) {
        ((House*)thisx)->light = 0;
    } else if (mEvNM_CheckJointEvent(
                   common_data.npclist[((House*)thisx)->animal_idx].name) &&
               !func_8007D650_jp()) {
        ((House*)thisx)->light = 0;
    } else if (schedule->currentType == 1 &&
               animal->isHome == 1 &&
               (time >= 64800 || time <= 18000)) {
        if (((House*)thisx)->request_type == 2) {
            ((House*)thisx)->light = 0;
        } else {
            ((House*)thisx)->light = 1;
        }
    } else {
        ((House*)thisx)->light = 0;
    }
}

void aHUS_wait(Actor* thisx, Game_Play* play) {
    s32 nextAction = -1;
    House* house = (House*)thisx;

    switch (aHUS_check_open(thisx, play)) {
        case 1:
            nextAction = 2;
            break;

        case 3:
            if (func_800B3534_jp(play)) {
                nextAction = 2;
            }
            break;

        case 2:
            nextAction = 1;
            break;
    }

    if (nextAction != -1) {
        func_80A0477C_jp(thisx, nextAction);

        switch (house->request_type) {
            case 1:
            case 2:
            case 4:
                func_80A03E08_jp(thisx, 1.0f);
                break;

        }
    }
}

void func_80A04654_jp(Actor* thisx, Game_Play* play) {
    House* house = (House*)thisx;
    if (thisx == ((Player*)get_player_actor_withoutCheck((Game_Play*)gamePT))->unk_122C((Game_Play*)gamePT)) {
        mBGMPsComp_make_ps_wipe(0x28A);
        house->request_type = 3;
        func_80A03E08_jp(thisx, 1.0f);
        func_80A0477C_jp(thisx, 2);
    }
}

void aHUS_open_door(Actor* thisx, Game_Play* play) {
    s32 nextAction;
    House* house = (House*)thisx;

    if (cKF_SkeletonInfo_R_play(&house->keyframe) == 1) {
        switch (house->request_type) {
            case 3:
                func_80A03EE4_jp(thisx, play);
                goto_other_scene(play, &D_80A04D3C_jp, 0);
                nextAction = 3;
                mDemo_End(thisx);
                break;

            case 1:
            case 2:
                thisx->flags = House_Profile.flags;
                nextAction = 0;
                break;

            default:
                nextAction = 0;
                break;
        }

        house->request_type = 0;
        func_80A0477C_jp(thisx, nextAction);
    }
}

void func_80A0477C_jp(Actor* thisx, s32 action) {
    House* house = (House*)thisx;
    house->action_proc = D_80A04E20_jp[action];
}

void func_80A04798_jp(Actor* thisx, Game_Play* play) {
    House* house = (House*)thisx;
    SegmentBaseAddress[6] = (u32)common_data.clip.structureClip->getObjectSegment((s16)house->structure_type) + 0x80000000U;
    func_80A03BD8_jp(thisx);
    house->action_proc(thisx, play);
    aHUS_ctrl_light(thisx);
}

void aHUS_actor_init(Actor* thisx, Game_Play* play) {
    mFI_SetFG_common((u16)(thisx->fgName + 0xA005), thisx->home.pos, FALSE);
    func_80A04798_jp(thisx, play);
    thisx->update = func_80A04798_jp;
}

s32 aHUS_actor_draw_before(Game_Play* play,
                     SkeletonInfoR* skeleton,
                     s32 jointIndex, Gfx** dlist,
                     u8* displayFlag, void* thisx,
                     s_xyz* rotation, xyz_t* translation) {
    House* self = (House*)thisx;
    GraphicsContext* gfxCtx = play->state.gfxCtx;

    if (jointIndex == 1) {
        OPEN_POLY_OPA_DISP(gfxCtx);
        gDPPipeSync(__polyOpa++);

        if (self->light != 0) {
            gDPSetPrimColor(__polyOpa++, 0, 0x78,
                            0xFF, 0xFF, 0x96, 0);
        } else {
            gDPSetPrimColor(__polyOpa++, 0, 0, 0, 0, 0, 0);
        }

        CLOSE_POLY_OPA_DISP(gfxCtx);
    }

    if (jointIndex == 7) {
        *dlist = NULL;
    }

    return 1;
}

s32 aHUS_actor_draw_after(Game_Play* play,
                     SkeletonInfoR* skeleton,
                     s32 jointIndex, Gfx** dlist,
                     u8* displayFlag, void* thisx,
                     s_xyz* rotation, xyz_t* translation) {
    GraphicsContext* gfxCtx;
    House* self = (House*)thisx;
    s32 object;
    u16* palette;
    s32 winter;
    s32 type;
    Mtx* mtx;

    gfxCtx = play->state.gfxCtx;

    if (jointIndex == 7) {
        mtx = _Matrix_to_Mtx_new(gfxCtx);

        if (mtx != NULL) {
            object = common_data.clip.structureClip
                         ->getObjectSegment((s16)self->structure_type);
            palette = common_data.clip.structureClip
                          ->getPalSegment((s16)self->structure_pal);
            type = self->structure_type;
            winter = common_data.time.season == mTM_SEASON_WINTER;

            _texture_z_light_fog_prim_shadow(gfxCtx);

            OPEN_SHADOW_DISP(gfxCtx);
            gSPSegment(__shadow_gfx++, G_MWO_SEGMENT_8, palette);
            gSPSegment(__shadow_gfx++, G_MWO_SEGMENT_6, object);
            gDPPipeSync(__shadow_gfx++);

            if (self->light != 0) {
                gDPSetPrimColor(__shadow_gfx++, 0, 0x78,
                                0xFF, 0xFF, 0x96, 0);
            } else {
                gDPSetPrimColor(__shadow_gfx++, 0, 0, 0, 0, 0, 0);
            }

            gSPMatrix(__shadow_gfx++, mtx,
                      G_MTX_NOPUSH | G_MTX_LOAD | G_MTX_MODELVIEW);
            gSPDisplayList(__shadow_gfx++,
                           D_80A04E30_jp[type][winter]);
            CLOSE_SHADOW_DISP(gfxCtx);
        }
    }

    return 1;
}

/* GC villager house renderer; original N64 behavior. */
extern ShadowData* D_80A04D00_jp[];

void aHUS_actor_draw(Actor* thisx, Game_Play* play) {
    GraphicsContext* gfx = play->state.gfxCtx;
    StructureActor* house = (StructureActor*)thisx;
    SkeletonInfoR* skeleton = &house->skeletonInfo;
    Mtx* matrix;
    s32 object;
    u16* palette;
    u8 count = skeleton->skeleton->unk01;

    matrix = GRAPH_ALLOC_NO_ALIGN(gfx, count * sizeof(Mtx));

    if (matrix != NULL) {
        object = common_data.clip.structureClip->getObjectSegment(
            (s16)house->structureType);

        palette = common_data.clip.structureClip->getPalSegment(
            (s16)house->structurePalette);

        _texture_z_light_fog_prim_npc(gfx);

        OPEN_POLY_OPA_DISP(gfx);

        gSPSegment(__polyOpa++, 8, palette);
        SegmentBaseAddress[6] = (uintptr_t)object - K0BASE;
        gSPSegment(__polyOpa++, 6, object);

        CLOSE_POLY_OPA_DISP(gfx);

        cKF_Si3_draw_R_SV(play, skeleton, matrix,
                          aHUS_actor_draw_before,
                          aHUS_actor_draw_after, thisx);

        Matrix_translate(0.0f, 60.0f, 0.0f, 1);

        common_data.clip.unk_074->unk_04(
            play, D_80A04D00_jp[house->structureType],
            house->structureType);
    }
}
