#include "ac_station.h"
#include "code_variables.h"
#include "overlays/actors/ovl_Structure/ac_structure.h"
#include "gfx.h"
#include "m_rcp.h"
#include "libc/stddef.h"

/* GameCube role names, original native linker symbols. */
#define aSTM_chk_train_local func_80A0F20C_jp
#include "m_actor_dlftbls.h"
#include "m_object.h"
#include "overlays/gamestates/ovl_play/m_play.h"

void aSTA_actor_ct(Actor* thisx, Game_Play* game_play);
void aSTA_actor_dt(Actor* thisx, Game_Play* game_play);
void aSTA_actor_init(Actor* thisx, Game_Play* game_play);
void aSTA_actor_draw(Actor* thisx, Game_Play* game_play);

#include "m_common_data.h"
#include "m_demo.h"
#include "m_field_info.h"
#include "m_bgm.h"
#include "m_msg_main.h"
#include "m_choice_main.h"
#include "m_cpak.h"
#include "s_cpak.h"
#include "padmgr.h"
#include "sys_matrix.h"
#include "../ovl_Npc_Station_Master/ac_npc_station_master.h"

typedef struct StationClip {
    s32 (*changeTalkProc)(Npc_Station_Master*, s32);
} StationClip;

extern StationClip B_80A10050_jp;
extern void func_80A0F108_jp(void), func_80A0F12C_jp(void);
extern BaseAnimationR* D_80A0FF98_jp[][2];
extern ActorFunc D_80A0FFB0_jp[];
extern u8 D_80A0FFD0_jp[], D_80A0FFD4_jp[];
extern Npc_Station_MasterActionFunc D_80A0FFE4_jp[];
extern void func_80A0F294_jp(Npc_Station_Master*, Game_Play*);
extern s32 func_8009E990_jp(MessageWindow*), func_8009D274_jp(MessageWindow*);
extern s32 func_8009D4F0_jp(MessageWindow*), func_8009D620_jp(MessageWindow*);
extern void func_8009E9C0_jp(MessageWindow*);
void func_80A0EE1C_jp(Actor* thisx, Game_Play* play);
void func_80A0EE2C_jp(Station* station, s32 action);
void func_80A0EECC_jp(Actor* thisx, Game_Play* play);
void aSTA_actor_init(Actor* thisx, Game_Play* play);
s32 func_80A0EF58_jp(Game_Play* play, SkeletonInfoR* keyframe, s32 joint, Gfx** shape, u8* flags, void* arg, s_xyz* rot, xyz_t* pos);
s32 func_80A0F13C_jp(void);
void func_80A0F184_jp(Npc_Station_Master* master, u8 sound);
s32 aSTM_chk_train_local(Npc_Station_Master* master, Game_Play* play);
void func_80A0F484_jp(Npc_Station_Master* master, Game_Play* play);
void func_80A0F504_jp(Npc_Station_Master* master, Game_Play* play);
void func_80A0F548_jp(Npc_Station_Master* master, Game_Play* play);
void func_80A0F5B8_jp(Npc_Station_Master* master, Game_Play* play);
void func_80A0F634_jp(Npc_Station_Master* master, Game_Play* play);
void func_80A0F90C_jp(Npc_Station_Master* master, Game_Play* play);
void func_80A0F98C_jp(Npc_Station_Master* master, Game_Play* play);
void func_80A0FAF0_jp(Npc_Station_Master* master, Game_Play* play);
void func_80A0FB3C_jp(Npc_Station_Master* master, Game_Play* play);
void func_80A0FBDC_jp(Npc_Station_Master* master, Game_Play* play);
void func_80A0FC84_jp(Npc_Station_Master* master, Game_Play* play);
void func_80A0FD98_jp(Npc_Station_Master* master, Game_Play* play);
void func_80A0FE04_jp(Npc_Station_Master* master, Game_Play* play);
s32 func_80A0FE60_jp(Npc_Station_Master* master, s32 action);

#include "../ovl_Train1/ac_train1.h"

#if 0
ActorProfile Station_Profile = {
    /* */ ACTOR_STATION,
    /* */ ACTOR_PART_0,
    /* */ 0,
    /* */ 0x5809,
    /* */ GAMEPLAY_KEEP,
    /* */ sizeof(Station),
    /* */ aSTA_actor_ct,
    /* */ aSTA_actor_dt,
    /* */ aSTA_actor_init,
    /* */ aSTA_actor_draw,
    /* */ NULL,
};
#endif

/* The original table starts at D_80A0FF80; shadow entries follow the skeleton, animation and wait pointer ranges. */
typedef struct StationNativeTables {
    BaseSkeletonR* skeletons[3][2];
    BaseAnimationR* animations[3][2];
    ActorFunc waitProc;
    ShadowData* shadows[3];
} StationNativeTables;
extern StationNativeTables D_80A0FF80_jp;
typedef char StationNativeShadowsOffsetCheck[(offsetof(StationNativeTables, shadows) == 0x34) ? 1 : -1];
void aSTA_actor_ct(Actor* thisx, Game_Play* play UNUSED) {
    Station* station = (Station*)thisx;
    s32 winter = common_data.time.season == 3;
    s32 color = common_data.save.stationType;
    SkeletonInfoR* skeleton = &station->keyframe;
    station->station_type = color / 5;
    station->structure_type = station->station_type + 0xD;
    station->structure_pal = color + 0x2A;
    SegmentBaseAddress[6] = (uintptr_t)common_data.clip.structureClip->getObjectSegment((s16)station->structure_type) - K0BASE;
    cKF_SkeletonInfo_R_ct(skeleton, D_80A0FF80_jp.skeletons[station->station_type][winter], NULL, station->work, station->morph);
    func_80A0EE2C_jp(station, 0);
    thisx->world.pos.x += -20.0f;
    thisx->world.pos.z = thisx->world.pos.z;
    thisx->uncullZoneScale = 520.0f;
    station->keyframe_state = cKF_SkeletonInfo_R_play(skeleton);
    func_80A0F108_jp();
}

void aSTA_actor_dt(Actor* thisx, Game_Play* play) {
    Station* station = (Station*)thisx;
    common_data.clip.structureClip->removeInstanceProc(common_data.clip.structureClip->objectSegmentTable, 8, (s16)station->structure_type, thisx);
    common_data.clip.structureClip->removeInstanceProc(common_data.clip.structureClip->paletteSegmentTable, 9, (s16)station->structure_pal, thisx);
    common_data.clip.structureClip->removeInstanceProc(common_data.clip.structureClip->shadowSegmentTable, 8, (s16)station->structure_type, thisx);
    cKF_SkeletonInfo_R_dt(&station->keyframe);
    thisx->world.pos.x -= -20.0f;
    thisx->world.pos.z -= 0.0f;
    func_80A0F12C_jp();
}

void func_80A0EE1C_jp(Actor* thisx, Game_Play* play) {
    // No action while waiting.
}

void func_80A0EE2C_jp(Station* station, s32 action) {
    s32 winter = common_data.time.season == 3;
    cKF_SkeletonInfo_R_init(&station->keyframe, station->keyframe.skeleton,
                           D_80A0FF98_jp[station->station_type][winter], 0.0f, 1.0f, 0.0f, 0.0f, 0.0f, ANIMATION_STOP, NULL);
    station->action_proc = D_80A0FFB0_jp[action];
    station->action = action;
}

void func_80A0EECC_jp(Actor* thisx, Game_Play* play) {
    ((Station*)thisx)->action_proc(thisx, play);
}

void aSTA_actor_init(Actor* thisx, Game_Play* play) {
    mFI_SetFG_common(0xF0EC, thisx->home.pos, FALSE);
    func_80A0EECC_jp(thisx, play);
    thisx->update = func_80A0EECC_jp;
}

s32 func_80A0EF58_jp(Game_Play* play, SkeletonInfoR* keyframe, s32 joint, Gfx** shape, u8* flags, void* arg, s_xyz* rot, xyz_t* pos) {
    switch (joint) {
        case 4:
            Matrix_RotateZ(-common_data.time.radHour, 1);
            break;
        case 2:
            Matrix_RotateZ(-common_data.time.radMin, 1);
            break;
    }
    return TRUE;
}

void aSTA_actor_draw(Actor* thisx, Game_Play* play) {
    GraphicsContext* gfx = play->state.gfxCtx;
    Station* station = (Station*)thisx;
    SkeletonInfoR* skeleton = &station->keyframe;
    Mtx* matrix = GRAPH_ALLOC_NO_ALIGN(gfx, sizeof(Mtx) * skeleton->skeleton->unk01);
    if (matrix != NULL) {
        s32 object = common_data.clip.structureClip->getObjectSegment((s16)station->structure_type);
        u16* palette = common_data.clip.structureClip->getPalSegment((s16)station->structure_pal);
        _texture_z_light_fog_prim_npc(gfx);
        OPEN_POLY_OPA_DISP(gfx);
        gSPSegment(__polyOpa++, 8, palette);
        SegmentBaseAddress[6] = (uintptr_t)object - K0BASE;
        gSPSegment(__polyOpa++, 6, object);
        CLOSE_POLY_OPA_DISP(gfx);
        cKF_Si3_draw_R_SV(play, skeleton, matrix, func_80A0EF58_jp, NULL, thisx);
        common_data.clip.unk_074->unk_04(play, D_80A0FF80_jp.shadows[station->structure_type - 0xD], station->structure_type);
    }
}

void func_80A0F108_jp(void) {
    B_80A10050_jp.changeTalkProc = func_80A0FE60_jp;
    common_data.clip.stationClip = &B_80A10050_jp;
}

void func_80A0F12C_jp(void) {
    common_data.clip.stationClip = NULL;
}

s32 func_80A0F13C_jp(void) {
    PakInfo* pak = mCPk_get_pkinfo();
    OSMesgQueue* queue = padmgr_LockSerialMesgQ();
    s32 result = sCPk_RepairID(&pak->pfsInfo);
    padmgr_UnlockSerialMesgQ(queue);
    return result;
}

void func_80A0F184_jp(Npc_Station_Master* master, u8 sound) {
    if (master->sound != sound) {
        switch (master->sound) {
            case 0x3F:
            case 0x47:
                mBGMPsComp_delete_ps_demo(master->sound, 0x168);
                break;
        }
        mBGMPsComp_make_ps_demo(sound, 0x168);
        if (master->sound == 1) {
            mBGMPsComp_delete_ps_quiet();
        }
        master->sound = sound;
    }
}

s32 aSTM_chk_train_local(Npc_Station_Master* master,
                     Game_Play* play) {
    Actor* train;
    s32 result;

    train = Actor_info_fgName_search(&play->actorInfo,
                                     0x580B, ACTOR_PART_0);

    if (train == NULL || ((Train1*)train)->action >= 6) {
        master->train = NULL;
        result = 0;
        common_data.train_coming_flag = 4;
    } else {
        master->train = train;
        result = 1;
        common_data.train_coming_flag = 2;
        func_80A0F184_jp(master, 0x47);
    }

    return result;
}

/* Corresponding GameCube source name, original N64 linker symbol retained. */
#define aSTM_cardproc func_80A0F294_jp
extern u8 D_80A0FFC0_jp[8];
extern u8 D_80A0FFC8_jp[8];

extern void func_8009D820_jp(
    MessageWindow*, s32, char*, s32, s32);

void aSTM_cardproc(Npc_Station_Master* master,
                      Game_Play* play) {
    s32 openResult;
    MessageWindow* window = mMsg_Get_base_window_p();
    PakInfo* pak = mCPk_get_pkinfo();
    s32 idx;
    s32 status;

    openResult = mCPk_PakOpen(mCPk_get_pkinfo(), 0);
    if (openResult != 1) {
        if (pak->pfsInfo.err == 10) {
            idx = 7;
        } else {
            idx = 3;
        }
    } else if (common_data.playerNumber < 4) {
        func_8007A008_jp();

        status = func_80079AAC_jp();
        switch (status) {
            case 3:
                idx = aSTM_chk_train_local(master, play);
                break;

            case 4: {
                MessageWindow* msg;

                idx = 4;
                msg = mMsg_Get_base_window_p();

                func_8009D820_jp(
                    msg, 1, func_80079838_jp(), 6, 4);
                break;
            }

            case 2:
                idx = 5;
                break;

            case 6:
                idx = 6;
                break;

            case 0:
            case 1:
            case 5:
                idx = 3;
                break;

            default:
                idx = 3;
                break;
        }
    } else {
        if (func_80079F44_jp() == 1 &&
            func_80079AAC_jp() == 4) {
            idx = aSTM_chk_train_local(master, play);
        } else {
            idx = 2;
        }
    }

    func_8009DBA4_jp(window, 0x943 + D_80A0FFC8_jp[idx]);
    func_80A0FE60_jp(master, D_80A0FFC0_jp[idx]);
}

/* Native departure eligibility, including the two Controller Pak states. */
s32 func_80A0F424_jp(void) {
    if (common_data.playerNumber >= 4 && func_80079AAC_jp() != 3 && func_80079AAC_jp() != 4) {
        return FALSE;
    }
    return TRUE;
}

void func_80A0F484_jp(Npc_Station_Master* master, Game_Play* play) {
    if (func_8009E908_jp(mMsg_Get_base_window_p()) == TRUE) {
        switch (mChoice_Get_ChoseNum(mChoice_Get_base_window_p())) {
            case 0:
                func_80A0FE60_jp(master, 1);
                break;
            case 1:
                func_80A0FE60_jp(master, 0x10);
                break;
        }
    }
}

void func_80A0F504_jp(Npc_Station_Master* master, Game_Play* play) {
    if (func_8009E908_jp(mMsg_Get_base_window_p()) == TRUE) {
        func_80A0F294_jp(master, play);
    }
}

void func_80A0F548_jp(Npc_Station_Master* master, Game_Play* play) {
    s32 order = mDemo_Get_OrderValue(4, 9);
    MessageWindow* window = mMsg_Get_base_window_p();
    if (order != 0 && func_8009E908_jp(window) == TRUE) {
        mDemo_Set_OrderValue(4, 9, 0);
        func_80A0F294_jp(master, play);
    }
}

void func_80A0F5B8_jp(Npc_Station_Master* master, Game_Play* play) {
    MessageWindow* window = mMsg_Get_base_window_p();
    if (func_8009E908_jp(window) == TRUE) {
        s32 idx = aSTM_chk_train_local(master, play);
        func_8009DBA4_jp(window, 0x943 + D_80A0FFD4_jp[idx]);
        func_80A0FE60_jp(master, D_80A0FFD0_jp[idx]);
    }
}

void func_80A0F634_jp(Npc_Station_Master* master, Game_Play* play) {
    MessageWindow* window = mMsg_Get_base_window_p();
    if (func_8009E908_jp(window) == TRUE) {
        func_8009DBA4_jp(window, 0x94F);
        func_80A0FE60_jp(master, 8);
        func_80A0F184_jp(master, 0x47);
    }
}

/* GameCube aSTM_before_save_talk; original N64 travel eligibility branch. */
void func_80A0F694_jp(Npc_Station_Master* master, Game_Play* play) {
    extern s32 func_80A0F424_jp(void);
    extern void func_8009E9E8_jp(MessageWindow*);
    s32 order = mDemo_Get_OrderValue(4, 9);
    MessageWindow* window = mMsg_Get_base_window_p();
    if (order) {
        mDemo_Set_OrderValue(4, 9, 0);
        if (func_80A0F424_jp()) {
            func_80A0FE60_jp(master, 9);
            func_8009E9E8_jp(window);
            Actor_info_save_actor(play);
        } else {
            if ((master->train != NULL) == FALSE) {
                common_data.train_coming_flag = 0;
            }
            func_8009DBA4_jp(window, 0x963);
            master->nextThink = 9;
            func_80A0FE60_jp(master, 0xC);
            mBGMPsComp_make_ps_quiet(0x168);
            mBGMPsComp_delete_ps_demo(master->sound, 0x168);
            master->sound = 0;
        }
    }
}

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/actors/ovl_Station/ac_station/func_80A0F76C_jp.s")

void func_80A0F90C_jp(Npc_Station_Master* master, Game_Play* play) {
    if (!mDemo_Check(8, (Actor*)master) && !mDemo_Check(7, (Actor*)master)) {
        switch (master->happeningSound) {
            case 0x2F:
                mBGMPsComp_delete_ps_happening(0x2F, 0x168);
                mBGMPsComp_make_ps_happening(0x48, 0x168);
                master->happeningSound = 0x48;
                break;
        }
        mBGMPsComp_delete_ps_quiet();
    }
}

void func_80A0F98C_jp(Npc_Station_Master* master, Game_Play* play) {
    if (func_8009E908_jp(mMsg_Get_base_window_p()) == TRUE) {
        switch (mChoice_Get_ChoseNum(mChoice_Get_base_window_p())) {
            case 0:
                master->nextThink = 8;
                func_80A0FE60_jp(master, 0x10);
                break;
            case 1:
                func_80A0FE60_jp(master, 6);
                func_80A0F184_jp(master, 0x47);
                break;
        }
    }
}

void func_80A0FA20_jp(Npc_Station_Master* master, Game_Play* play) {
    extern s32 mPlib_get_player_actor_main_index(Game_Play*);
    extern s32 func_800B2C3C_jp(Game_Play*, s32, void*);
    if (master->sound != 1 && master->nextThink == 10 &&
        func_8009E990_jp(mMsg_Get_base_window_p())) {
        if (master->sound != 0) {
            mBGMPsComp_delete_ps_demo(master->sound, 0x168);
        }
        mBGMPsComp_make_ps_quiet(0x21C);
        master->sound = 1;
    }
    if (!mDemo_Check(7, &master->actor)) {
        if ((mPlib_get_player_actor_main_index(play) == 73) == FALSE) {
            func_800B2C3C_jp(play, 0, NULL);
        } else {
            func_80A0FE60_jp(master, 16);
        }
    }
}

void func_80A0FAF0_jp(Npc_Station_Master* master, Game_Play* play) {
    if (func_8009E990_jp(mMsg_Get_base_window_p())) {
        mBGMPsComp_scene_mode(7);
        func_80A0F184_jp(master, 0x40);
    }
}

void func_80A0FB3C_jp(Npc_Station_Master* master, Game_Play* play) {
    MessageWindow* window = mMsg_Get_base_window_p();
    if (func_8009E908_jp(window) == TRUE) {
        switch (mChoice_Get_ChoseNum(mChoice_Get_base_window_p())) {
            case 0:
                func_80A0FE60_jp(master, 4);
                func_8009D4F0_jp(mMsg_Get_base_window_p());
                break;
            case 1:
                func_80A0FE60_jp(master, 0x10);
                func_8009DBA4_jp(window, 0x94C);
                break;
        }
    }
}

void func_80A0FBDC_jp(Npc_Station_Master* master, Game_Play* play) {
    s32 order = mDemo_Get_OrderValue(4, 9);
    MessageWindow* window = mMsg_Get_base_window_p();
    if (order != 0 && func_8009E908_jp(window) == TRUE) {
        mDemo_Set_OrderValue(4, 9, 0);
        switch (mChoice_Get_ChoseNum(mChoice_Get_base_window_p())) {
            case 0:
                func_80A0FE60_jp(master, 0xE);
                break;
            case 1:
                func_80A0FE60_jp(master, 0x10);
                break;
        }
    }
}

void func_80A0FC84_jp(Npc_Station_Master* master, Game_Play* play) {
    s32 order = mDemo_Get_OrderValue(4, 9);
    MessageWindow* window = mMsg_Get_base_window_p();
    PakInfo* pak = mCPk_get_pkinfo();
    if (order != 0 && func_8009E908_jp(window) == TRUE) {
        mDemo_Set_OrderValue(4, 9, 0);
        if (func_80A0F13C_jp()) {
            func_8009DBA4_jp(window, 0x955);
            func_80A0FE60_jp(master, 0xF);
        } else if (pak->pfsInfo.err == 10 ||
                   (mCPk_PakOpen(mCPk_get_pkinfo(), 0) != 1 && pak->pfsInfo.err == 10)) {
            func_8009DBA4_jp(window, 0x956);
            func_80A0FE60_jp(master, 0xD);
        } else {
            func_8009DBA4_jp(window, 0x957);
            func_80A0FE60_jp(master, 0x10);
        }
    }
}

void func_80A0FD98_jp(Npc_Station_Master* master, Game_Play* play) {
    if (func_8009D274_jp(mMsg_Get_base_window_p()) == TRUE) {
        func_80A0FE60_jp(master, 5);
        mSM_open_submenu(&play->submenu, 0x13, 1, 0);
        func_8009D620_jp(mMsg_Get_base_window_p());
    }
}

void func_80A0FE04_jp(Npc_Station_Master* master, Game_Play* play) {
    if (play->submenu.unk_DC == 0 && mMsg_Check_not_series_main_wait(mMsg_Get_base_window_p()) == TRUE) {
        func_80A0FE60_jp(master, 1);
        func_8009E9C0_jp(mMsg_Get_base_window_p());
    }
}

s32 func_80A0FE60_jp(Npc_Station_Master* master, s32 action) {
    master->talkProc = D_80A0FFE4_jp[action];
    return TRUE;
}
