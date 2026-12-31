#include "ac_haniwa.h"
#include "m_player_lib.h"
#include "overlays/actors/player_actor/m_player.h"
#include "overlays/actors/ovl_MyHouse/ac_my_house.h"
#include "m_lib.h"
#include "m_actor_dlftbls.h"
#include "m_object.h"
#include "m_common_data.h"
#include "m_msg_main.h"
#include "m_demo.h"
#include "m_field_info.h"
#include "6B3DC0.h"
#include "overlays/gamestates/ovl_play/m_play.h"

// N64 equivalents retain original linker symbols.
#define aHNW_actor_move func_8096C174_jp
#define aHNW_common_process func_8096C01C_jp
#define aHNW_search_player func_8096AD94_jp
#define aHNW_search_front func_8096ADC0_jp
#define aHNW_setupAction func_8096BE18_jp
#define aHNW_actor_draw func_8096C29C_jp

void aHNW_actor_ct(Actor* thisx, Game_Play* game_play);
void aHNW_actor_dt(Actor* thisx, Game_Play* game_play);
void aHNW_actor_init(Actor* thisx, Game_Play* game_play);

#include "m_bgm.h"
#include "m_choice_main.h"
#include "m_private.h"

extern HaniwaActionFunc D_8096C510_jp[];
extern s32 func_8096ACB8_jp(void);
extern s32 func_8009D274_jp(MessageWindow*),func_8009E990_jp(MessageWindow*),func_8009E658_jp(MessageWindow*,s32);
extern void func_8009D4F0_jp(MessageWindow*),func_8009D620_jp(MessageWindow*),func_8009E9C0_jp(MessageWindow*);
void aHNW_actor_dt(Actor* thisx, Game_Play* play);
void func_8096B754_jp(Haniwa* haniwa, Game_Play* play);
void func_8096B900_jp(Haniwa* haniwa, Game_Play* play);
void func_8096B88C_jp(Haniwa* haniwa, Game_Play* play);
void func_8096B958_jp(Haniwa* haniwa, Game_Play* play);
void func_8096BD00_jp(Haniwa* haniwa, Game_Play* play);
void func_8096BD30_jp(Haniwa* haniwa, Game_Play* play);
void func_8096BD60_jp(Haniwa* haniwa, Game_Play* play);
void func_8096BDD0_jp(Haniwa* haniwa, Game_Play* play);
void func_8096BDE8_jp(Haniwa* haniwa, Game_Play* play, s32 idx);
void func_8096B6A4_jp(Haniwa* haniwa, Game_Play* play);
void func_8096B7AC_jp(Haniwa* haniwa, Game_Play* play);

struct HaniwaAngles { s16 angle[4]; };
extern struct HaniwaAngles D_8096C450_jp;
extern s32 D_8096C458_jp[];
extern s32 func_8096B1A4_jp(Haniwa*);
extern void func_8096B0DC_jp(Haniwa*, Game_Play*);
extern void aHNW_common_process(Haniwa*, Game_Play*);
extern void aHNW_actor_move(Actor*, Game_Play*);
extern void aHNW_actor_draw(Actor*, Game_Play*);

// Established GameCube names retain native linker symbols.
#define aHNW_menu_open_wait func_8096B6A4_jp
#define aHNW_talk_with_guest func_8096B7AC_jp

typedef struct HaniwaAnimationStorage {
    u8* segment;
    s_xyz work[8];
    s_xyz morph[8];
} HaniwaAnimationStorage;

extern BaseSkeletonR D_60018AC;
extern BaseAnimationR D_60019B8;

#if 0
ActorProfile Haniwa_Profile = {
    /* */ ACTOR_HANIWA,
    /* */ ACTOR_PART_4,
    /* */ 0,
    /* */ 0xA004,
    /* */ OBJECT_12,
    /* */ sizeof(Haniwa),
    /* */ aHNW_actor_ct,
    /* */ aHNW_actor_dt,
    /* */ aHNW_actor_init,
    /* */ (void*)none_proc1,
    /* */ NULL,
};
#endif

void aHNW_setupAction(Haniwa* haniwa, Game_Play* play, s32 action);

extern ClObjPipe_Init AcHaniwaCoInfoData;
extern CollisionCheck_Status_Init AcHaniwaStatusData;

#if 0
ClObjPipe_Init AcHaniwaCoInfoData = { { OC1_1 | OC1_TYPE_8 | OC1_TYPE_10 | OC1_TYPE_20, OC2_TYPE_20, COLSHAPE_PIPE }, { ELEM_FLAG_1 }, { { 0x14, 0x1E, 0, { 0, 0, 0 } } }, };
CollisionCheck_Status_Init AcHaniwaStatusData = { 0, 0x14, 0x1E, 0, MASS_HEAVY, };
#endif

void aHNW_actor_ct(Actor* thisx, Game_Play* play) {
    Haniwa* haniwa = (Haniwa*)thisx;
    ClObjPipe* pipe;

    cKF_SkeletonInfo_R_ct(&haniwa->keyframe, &D_60018AC, NULL,
                          ((HaniwaAnimationStorage*)haniwa->unk_210)->work,
                          ((HaniwaAnimationStorage*)haniwa->unk_210)->morph);
    pipe = &haniwa->collider;
    ClObjPipe_ct(play, pipe);
    ClObjPipe_set5(play, pipe, thisx, &AcHaniwaCoInfoData);
    CollisionCheck_Status_set3(&thisx->colStatus, &AcHaniwaStatusData);
    ((HaniwaAnimationStorage*)haniwa->unk_210)->segment =
        play->objectExchangeBank.status[thisx->unk_026].segment;
    haniwa->anime_no = 2;
    haniwa->house_idx = thisx->fgName - 0xA004;
    thisx->unk_144 = 43.0f; /* Talk distance. */
}

void aHNW_actor_dt(Actor* thisx, Game_Play* play) {
    Haniwa* haniwa = (Haniwa*)thisx;
    if (haniwa->playing_save_bgm) {
        mBGMPsComp_delete_ps_demo(0x41, 0x168);
    }
    cKF_SkeletonInfo_R_dt(&haniwa->keyframe);
    ClObjPipe_dt(play, &haniwa->collider);
}

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/actors/ovl_Haniwa/ac_haniwa/func_8096ACB8_jp.s")

void aHNW_search_player(Haniwa* haniwa) {
    chase_angle(&haniwa->actor.shape.rot.y, haniwa->actor.yawTowardsPlayer, 0x600);
}

void aHNW_search_front(Haniwa* haniwa, s32 idx) {
    struct HaniwaAngles angles = D_8096C450_jp;
    chase_angle(&haniwa->actor.shape.rot.y, angles.angle[idx], 0x600);
}

s32 func_8096AE18_jp(Haniwa* haniwa) {
    Haniwa_Item_c* item = common_data.save.homes[((u8*)haniwa)[0x283]].haniwa.items;
    s32 result = FALSE;
    s32 i;

    for (i = 0; i != HANIWA_ITEM_HOLD_NUM; i++, item++) {
        if (item->item != 0) {
            result = TRUE;
            break;
        }
    }
    return result;
}

void func_8096AE88_jp(Haniwa_c* haniwa) {
    char str[6];

    mFont_UnintToString(str, haniwa->bells, sizeof(str), TRUE, FALSE);
    mMsg_Set_free_str(mMsg_Get_base_window_p(), 0, str, sizeof(str));
}

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/actors/ovl_Haniwa/ac_haniwa/func_8096AEDC_jp.s")

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/actors/ovl_Haniwa/ac_haniwa/func_8096AFE8_jp.s")

/* Refresh cached skeleton and animation when the N64 object bank relocates. */
void func_8096B0DC_jp(Haniwa* haniwa, Game_Play* play) {
    HaniwaAnimationStorage* storage =
        (HaniwaAnimationStorage*)haniwa->unk_210;

    u8* segment =
        play->objectExchangeBank
            .status[haniwa->actor.unk_026].segment;

    if (segment != storage->segment) {
        SkeletonInfoR* kf = &haniwa->keyframe;

        kf->skeleton =
            Lib_SegmentedToVirtual(&D_60018AC);

        kf->animation =
            Lib_SegmentedToVirtual(&D_60019B8);

        storage->segment = segment;
    }
}

void func_8096B168_jp(Haniwa* haniwa, Game_Play* play) {
    if (haniwa->actor.xzDistToPlayer < 80.0f) {
        aHNW_setupAction(haniwa, play, 1);
    }
}

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/actors/ovl_Haniwa/ac_haniwa/func_8096B1A4_jp.s")

void func_8096B2D8_jp(Actor* thisx) {
    Haniwa* haniwa = (Haniwa*)thisx;
    Haniwa_c* house = &common_data.save.homes[haniwa->house_idx].haniwa;
    s32 msg = func_8096B1A4_jp(haniwa);
    switch (msg) {
        case 1: func_8096AE88_jp(house); break;
        case 3: mMsg_Set_mail_str(mMsg_Get_base_window_p(), 0, (char*)house->message, 0x40); break;
    }
    mDemo_Set_msg_num(D_8096C458_jp[msg]);
}

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/actors/ovl_Haniwa/ac_haniwa/func_8096B398_jp.s")

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/actors/ovl_Haniwa/ac_haniwa/func_8096B474_jp.s")

/* Native Gyroid master menu selection. */
void func_8096B558_jp(Haniwa* haniwa, Game_Play* play) {
    extern void func_800B2244_jp(Actor*);
    MessageWindow* window = mMsg_Get_base_window_p();
    if (mDemo_Get_OrderValue(4, 9) && func_8009E908_jp(window) == TRUE) {
        s32 action = -1;
        switch (mChoice_Get_ChoseNum(mChoice_Get_base_window_p())) {
            case 0:
                action = 5;
                haniwa->submenu_type = 2;
                break;
            case 1:
                action = 5;
                haniwa->submenu_type = 1;
                break;
            case 2:
                action = 10;
                mBGMPsComp_scene_mode(13);
                mDemo_Set_talk_return_demo_wait(TRUE);
                func_800B2244_jp(&haniwa->actor);
                break;
            case 3:
                action = 4;
                break;
        }
        if (action != -1) {
            mDemo_Set_OrderValue(4, 9, 0);
            aHNW_setupAction(haniwa, play, action);
        }
    }
}

void func_8096B664_jp(Haniwa* haniwa, Game_Play* play) {
    if (!mDemo_Check(7, &haniwa->actor)) {
        aHNW_setupAction(haniwa, play, 1);
    }
}

void aHNW_menu_open_wait(Haniwa* haniwa, Game_Play* play) {
    MessageWindow* window = mMsg_Get_base_window_p();

    if (func_8009D274_jp(window) == TRUE) {
        s32 type = haniwa->submenu_type;
        Submenu* submenu = &play->submenu;
        s32 houseIdx = haniwa->house_idx;

        switch (type) {
            case 2:
                mSM_open_submenu(submenu, SUBMENU_PROGRAM_2,
                                 0, houseIdx);
                break;

            case 1:
                mSM_open_submenu(submenu, SUBMENU_PROGRAM_1,
                                 2, houseIdx);
                break;
        }

        haniwa->submenu_type = 0;
        func_8009E658_jp(window, 0x927);
        func_8009E9C0_jp(window);
        aHNW_setupAction(haniwa, play, 6);
    }
}

void func_8096B754_jp(Haniwa* haniwa, Game_Play* play) {
    if (play->submenu.unk_DC == 0 && mMsg_Check_not_series_main_wait(mMsg_Get_base_window_p()) == 1) {
        aHNW_setupAction(haniwa, play, 3);
    }
}

void aHNW_talk_with_guest(Haniwa* haniwa, Game_Play* play) {
    if (mDemo_Get_OrderValue(4, 0)) {
        s32 choice;
        MessageWindow* window = mMsg_Get_base_window_p();

        if (func_8009E908_jp(window) == TRUE) {
            s32 action = -1;

            choice = mChoice_Get_ChoseNum(mChoice_Get_base_window_p());
            switch (choice) {
                case 0:
                    if (func_8096AE18_jp(haniwa) == FALSE) {
                        func_8009DBA4_jp(window, 0x92C);
                        action = 4;
                    } else {
                        action = 8;
                    }
                    break;

                case 1:
                    func_8009DBA4_jp(window, 0x92A);
                    action = 4;
                    break;
            }

            if (action != -1) {
                mDemo_Set_OrderValue(4, 0, 0);
                aHNW_setupAction(haniwa, play, action);
            }
        }
    }
}

void func_8096B88C_jp(Haniwa* haniwa, Game_Play* play) {
    MessageWindow* msg = mMsg_Get_base_window_p();
    if (func_8009D274_jp(msg) == 1) {
        mSM_open_submenu(&play->submenu, SUBMENU_PROGRAM_1, 3, haniwa->house_idx);
        func_8009E658_jp(msg, 0x92B);
        aHNW_setupAction(haniwa, play, 9);
    }
}

void func_8096B900_jp(Haniwa* haniwa, Game_Play* play) {
    if (play->submenu.unk_DC == 0 && mMsg_Check_not_series_main_wait(mMsg_Get_base_window_p()) == 1) {
        aHNW_setupAction(haniwa, play, 4);
    }
}

void func_8096B958_jp(Haniwa* haniwa, Game_Play* play) {
    if (!haniwa->playing_save_bgm && func_8009E990_jp(mMsg_Get_base_window_p())) {
        haniwa->playing_save_bgm = 1;
        mBGMPsComp_make_ps_demo(0x41, 0x168);
    }
    if (!mDemo_Check(7, &haniwa->actor)) {
        aHNW_setupAction(haniwa, play, 11);
        func_8096ACB8_jp();
    }
}

/* GameCube aHNW_pl_approach_door; original N64 80-frame timeout. */
void func_8096B9DC_jp(Haniwa* haniwa, Game_Play* play) {
    extern f32 D_FLT_8096C490_jp[], D_FLT_8096C4A0_jp[];
    extern xyz_t D_8096C4B0_jp[][2];
    Actor* player = (Actor*)get_player_actor_withoutCheck(play);

    haniwa->timer++;
    if (player != NULL) {
        s32 houseIndex = haniwa->house_idx;
        s32 stage = ((D_FLT_8096C490_jp[houseIndex] - player->world.pos.x) *
                     D_FLT_8096C4A0_jp[houseIndex]) <= 0.0f;
        xyz_t* goal = &D_8096C4B0_jp[houseIndex][stage];
        f32 speed = 3.0f;

        if (haniwa->action_state != stage &&
            func_800B2C80_jp(play, goal->x, goal->z, speed, FALSE)) {
            haniwa->action_state = stage;
        }

        func_800B35E4_jp(goal->x, goal->z, speed);
        if (haniwa->timer > 80) {
            u16 houseItem = 0x5800 + haniwa->house_idx;
            Actor* house = Actor_info_fgName_search(&play->actorInfo, houseItem, ACTOR_PART_0);
            if (house != NULL) {
                house->world.rot.z = 1;
                aHNW_setupAction(haniwa, play, 0);
            }
        } else if (stage == 1 && search_position_distanceXZ(goal, &player->world.pos) < 3.0f) {
            aHNW_setupAction(haniwa, play, 12);
        }
    }
}

#define aHNW_door_open_wait func_8096BB98_jp
void aHNW_door_open_wait(Haniwa* haniwa, Game_Play* play) {
    u16 houseItem = 0x5800 + haniwa->house_idx;
    MyHouse* house = (MyHouse*)Actor_info_fgName_search(
        &play->actorInfo, houseItem, ACTOR_PART_0);

    if (house != NULL) {
        house->request_type = 6;

        if (house != get_player_actor_withoutCheck(
                (Game_Play*)gamePT)->unk_122C((Game_Play*)gamePT)) {
            aHNW_setupAction(haniwa, play, 13);
            haniwa->timer = 0;
        } else {
            aHNW_setupAction(haniwa, play, 0);
        }
    }
}

#define aHNW_door_open_timer func_8096BC3C_jp
void aHNW_door_open_timer(Haniwa* haniwa, Game_Play* play) {
    u16 houseItem = 0x5800 + haniwa->house_idx;
    MyHouse* house = (MyHouse*)Actor_info_fgName_search(
        &play->actorInfo, houseItem, ACTOR_PART_0);

    if (house != NULL) {
        if (house == get_player_actor_withoutCheck(
                (Game_Play*)gamePT)->unk_122C((Game_Play*)gamePT)) {
            aHNW_setupAction(haniwa, play, 0);
        } else {
            haniwa->timer++;

            if (haniwa->timer > 40) {
                house->actor.world.rot.z = 1;
                aHNW_setupAction(haniwa, play, 0);
            }
        }
    }
}

void func_8096BD00_jp(Haniwa* haniwa, Game_Play* play) {
    func_8009D4F0_jp(mMsg_Get_base_window_p());
}

void func_8096BD30_jp(Haniwa* haniwa, Game_Play* play) {
    func_8009D620_jp(mMsg_Get_base_window_p());
}

void func_8096BD60_jp(Haniwa* haniwa, Game_Play* play) {
    PersonalID_c* pid = &common_data.save.homes[haniwa->house_idx].ownerID;
    mMsg_Set_free_str(mMsg_Get_base_window_p(), 2, pid, 6);
}

void func_8096BDD0_jp(Haniwa* haniwa, Game_Play* play) {
    play->state.unk_74 = 0;
    haniwa->action_state = -1;
    haniwa->timer = 0;
}

void func_8096BDE8_jp(Haniwa* haniwa, Game_Play* play, s32 idx) {
    D_8096C510_jp[idx](haniwa, play);
}

extern HaniwaActionFunc D_8096C548_jp[];
extern s32 func_80094C10_jp(s32 house);

void aHNW_setupAction(Haniwa* haniwa, Game_Play* play, s32 action) {
    s32 house = haniwa->house_idx;
    PersonalID_c* ownerID = &common_data.save.homes[house].ownerID;
    s32 anime = haniwa->anime_no;
    s32 empty = mPr_NullCheckPersonalID(ownerID);
    s32 owner = func_80094C10_jp(house) == common_data.playerNumber;

    haniwa->action = action;
    haniwa->actionProc = D_8096C548_jp[action];

    if (action >= 2) {
        haniwa->targetAnimationSpeed = 0.6f;
    } else if (empty) {
        if (haniwa->targetAnimationSpeed != 0.0f) {
            haniwa->targetAnimationSpeed = 0.15f;
        }
    } else if (owner) {
        if (action == 0 || action == 13) {
            haniwa->targetAnimationSpeed = 0.6f;
        } else {
            haniwa->targetAnimationSpeed = 0.9f;
        }
    } else {
        haniwa->targetAnimationSpeed = 0.2f;
    }

    if (anime == 2) {
        cKF_SkeletonInfo_R_init(&haniwa->keyframe,
                                haniwa->keyframe.skeleton,
                                &D_60019B8,
                                1.0f, 9.0f, 1.0f,
                                haniwa->targetAnimationSpeed,
                                0.0f, ANIMATION_REPEAT, NULL);
        haniwa->unk_174 =
            (s32)haniwa->keyframe.frameControl.currentFrame;
    }

    haniwa->anime_no = 0;
    func_8096BDE8_jp(haniwa, play, action);

    if (empty && action < 2) {
        haniwa->keyframe.frameControl.mode = ANIMATION_STOP;
    } else {
        haniwa->keyframe.frameControl.mode = ANIMATION_REPEAT;
    }
}


#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/actors/ovl_Haniwa/ac_haniwa/func_8096C01C_jp.s")

void aHNW_actor_move(Actor* thisx, Game_Play* play) {
    Haniwa* haniwa = (Haniwa*)thisx;
    ClObjPipe* collider;
    func_8096B0DC_jp(haniwa, play);
    haniwa->keyframeResult = cKF_SkeletonInfo_R_play(&haniwa->keyframe);
    haniwa->actionProc(haniwa, play);
    aHNW_common_process(haniwa, play);
    collider = &haniwa->collider;
    CollisionCheck_Uty_ActorWorldPosSetPipeC(thisx, collider);
    CollisionCheck_setOC(play, &play->unk_2138, (ClObj*)collider);
    Actor_world_to_eye(thisx, 50.0f);
}

void aHNW_actor_init(Actor* thisx, Game_Play* play) {
    Haniwa* haniwa = (Haniwa*)thisx;
    s32 house = haniwa->house_idx;

    mFI_SetFG_common((u16)(house + 0xF0E7), thisx->world.pos, FALSE);
    thisx->update = &aHNW_actor_move;
    thisx->draw = &aHNW_actor_draw;
    aHNW_setupAction(haniwa, play, 0);
    haniwa->keyframe.morphCounter = 0.0f;
    aHNW_actor_move(thisx, play);
}

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/actors/ovl_Haniwa/ac_haniwa/func_8096C29C_jp.s")
