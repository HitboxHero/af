#include "overlays/actors/ovl_Insect/ac_insect.h"
#include "bg_item_native_clip.h"
#define Player_actor_main_Get_scoop func_808D3404_jp
#define Player_actor_Set_Item_Get_scoop func_808D3318_jp
#define Player_actor_putin_furniture func_808B5644_jp
#include "libc/stddef.h"
#define Player_actor_settle_main_Pray func_808D88F4_jp
#define Player_actor_Movement_Get_scoop func_808D2DD0_jp
#define Player_actor_Request_Demo_Outdoor func_808C49B0_jp
#define Player_actor_Item_draw_umbrella func_808BE880_jp
#define Player_actor_Check_LeftFootMark_AnimeFrame_fromAnimeIndex func_808B93B8_jp
#define Player_actor_Check_RightFootMark_AnimeFrame_fromAnimeIndex func_808B937C_jp
#define Player_actor_Init_ScrollDemo_forDemo_wade func_808B8094_jp
#define Player_actor_Init_ScrollDemo_forWade func_808B8058_jp
#define Player_actor_able_request_proc_index_fromDemo_wade_common func_808D7000_jp
#include "m_player.h"
#include "sys_matrix.h"
#include "code_variables.h"
#include "sys_math3d.h"
#include "m_player_lib.h"
#include "game.h"
extern s32 func_800B3A74_jp(void);
#include "m_player_submenu_request.h"
typedef struct Player_MainTalk {
    Actor* talkActor;
    s32 turnFlag;
    s32 feelType;
} Player_MainTalk;

typedef struct Player_MainDemoWait {
    s32 effectId;
    u32 label;
} Player_MainDemoWait;

typedef struct Player_MainWadeSnowball {
    s32 dir;
    xyz_t startPos;
    xyz_t endPos;
    f32 timer;
    xyz_t snowballDist;
    u32 snowballLabel;
} Player_MainWadeSnowball;

typedef char Player_WadeSnowballDistCheck[(offsetof(Player_MainWadeSnowball, snowballDist) == 0x20) ? 1 : -1];
typedef char Player_WadeSnowballLabelCheck[(offsetof(Player_MainWadeSnowball, snowballLabel) == 0x2C) ? 1 : -1];

typedef struct Player_MainPickupTarget {
    xyz_t targetPos;
} Player_MainPickupTarget;
typedef void (*PlayerLeafPickupProc)(void);
extern s32 func_808B400C_jp(Game*, const xyz_t*, s16, f32, s32, s32);

extern void func_808D373C_jp(Actor*, s32*);
extern void func_808D37C0_jp(Actor*, Game*, s32, s32, s32*);
extern void func_808D391C_jp(Actor*, Game*, s32);
extern s32 func_808D2458_jp(Game*, const xyz_t*, u16, s32);
extern s32 func_808D71F8_jp(Game*, s32, const void*, Actor*, s32);
typedef struct Player_MainGiveWait {
    Actor* talkActor;
    s32 turnFlag;
    s32 prevMainIndex;
    s32 surfaceFlag;
} Player_MainGiveWait;

typedef struct Player_MainStungBee {
    f32 timer;
} Player_MainStungBee;

typedef struct Player_MainShock {
    f32 startTime;
    s16 targetAngle;
    f32 timer;
    f32 endTime;
    s8 flag;
    s32 axeFlag;
    s32 stopFlag;
} Player_MainShock;

typedef void (*PlayerMainProc)(Actor*, Game*);

typedef char Player_GiveWaitSurfaceCheck[(offsetof(Player_MainGiveWait, surfaceFlag) == 0xC) ? 1 : -1];

typedef char Player_ShockAngleCheck[(offsetof(Player_MainShock, targetAngle) == 4) ? 1 : -1];

extern s_xyz D_8010F4AC_jp;
extern void func_808D14A8_jp(Actor*, Game*);
extern s32 func_808D7ADC_jp(Actor*, Game*, f32*);
extern PlayerMainProc D_808DFBF8_jp[];
extern PlayerMainProc D_808DFF40_jp[];
extern s8 D_808E00E4_jp[];
extern PlayerMainProc D_808E0150_jp[];
extern s32 func_808DDA18_jp(Actor*, Game*);

typedef void (*PlayerSubmenuProc)(Actor*, Game*);
extern PlayerSubmenuProc D_808DFA54_jp[];

#include "overlays/gamestates/ovl_play/m_play.h"
#include "m_room_type.h"
#include "audio.h"
#include "m_actor_dlftbls.h"
#include "m_actor_shadow.h"
#include "m_field_info.h"
#include "m_name_table.h"
#include "m_scene_table.h"
#include "m_debug.h"
#include "m_demo.h"
#include "m_choice_main.h"
#include "m_bgm.h"
#include "sys_math_atan.h"
#include "macros.h"
#include "overlays/actors/ovl_Uki/ac_uki.h"
#include "m_lib.h"
#include "overlays/actors/ovl_HandOverItem/ac_handOverItem.h"
#include "overlays/actors/ovl_Npc/ac_npc.h"
#include "683030.h"
#include "overlays/actors/ovl_Tools/ac_tools.h"

extern s32 func_800B314C_jp(Game*);
extern s32 func_800B31B4_jp(Game*);
extern void func_800B3660_jp(f32*, f32*, f32*);
extern s32 func_800B375C_jp(void);
extern s32 func_8006C7B4_jp(const xyz_t*, f32, f32, s16);
extern s32 func_808C3BB8_jp(Game*, s32, s32);
extern s32 func_808D6D3C_jp(Game*, s32, s32);
extern s32 func_808C9C60_jp(Game*, s32, s32);
extern void func_808B8628_jp(Player*, xyz_t*);
extern void func_808BDEF0_jp(Actor*, const xyz_t*);
extern s32 func_808D5C18_jp(Game*, f32, f32, f32, s32, s32);

extern const s16* const D_808DEAC0_jp[];
extern const u8 D_808DECC8_jp[];
extern const s16* const D_808DEF6C_jp[];
extern const u8 D_808DF174_jp[];

/* Native wade callback uses scalar storage overlapping demoTargetActor. */
typedef struct PlayerWadeDirectionView {
    Actor actor;
    u8 unk_0174[0x11A8 - 0x174];
    s32 direction;
} PlayerWadeDirectionView;

typedef struct PlayerGetScoopState {
    xyz_t target;
    u16 item;
    f32 scale;
    s32 successFlag;
    f32 timer;
    s32 msgMode;
    s32 submenuFlag;
} PlayerGetScoopState;

typedef struct PlayerBackupRequestState {
    u8 requestData[0x30];
    s32 requestedIndex;
} PlayerBackupRequestState;

typedef char PlayerWadeDirectionOffsetCheck[
    (offsetof(PlayerWadeDirectionView, direction) == 0x11A8) ? 1 : -1];
typedef char PlayerGetScoopTimerOffsetCheck[
    (offsetof(PlayerGetScoopState, timer) == 0x18) ? 1 : -1];
typedef char PlayerBackupIndexOffsetCheck[
    (offsetof(PlayerBackupRequestState, requestedIndex) == 0x30) ? 1 : -1];

#define Player_actor_settle_main_Fail_emu func_808DD0F0_jp
#define Player_actor_Reset_able_force_speak_label func_808BC3A0_jp
#define Player_actor_settle_main_Pickup_jump func_808C843C_jp
#define Player_actor_settle_main_Pickup_furniture func_808C8B94_jp
#define Player_actor_settle_main_Talk func_808D3614_jp
#define Player_actor_settle_main_Demo_wait func_808D5960_jp
#define Player_actor_settle_main_Struggle_pitfall func_808DA16C_jp
#define Player_actor_SetParam_for_push_snowball func_808BB570_jp
#define Player_actor_GetSnowballPos_forWadeSnowball func_808BB604_jp
#define Player_actor_CheckCondition_forWadeSnowball func_808BB650_jp
#define Player_actor_Check_able_request_main_wait_bed func_808C6EB8_jp
#define Player_actor_Check_able_request_main_roll_bed func_808C721C_jp
#define Player_actor_Check_able_request_main_standup_bed func_808C75AC_jp
#define Player_actor_request_main_putin_scoop_from_submenu func_808D24E0_jp
#define Player_actor_request_main_release_creature_from_submenu func_808D729C_jp
#define Player_actor_Set_Item_net_catch_request_table func_808B5C68_jp
#define Player_actor_Search_exist_npc_inCircle_forWade func_808B3D7C_jp
extern f32 func_800DADAC_jp(f32, f32);
s32 Player_actor_Set_Item_net_catch_request_table(Player* player, Game_Play* play, Actor* label, s8 type, const xyz_t* pos, f32 radius);
s32 Player_actor_Search_exist_npc_inCircle_forWade(Game_Play* play, const xyz_t* origin, f32 radiusSquared);


extern void func_808D0CD0_jp(Actor*, Game*, const xyz_t*);
extern void func_808D034C_jp(Actor*, Game*, const xyz_t*, s32);

/* Original N64 common-player routines; corresponding GameCube source names. */
#define Player_actor_Get_DemoAngleY func_808B6360_jp
#define Player_actor_Set_DemoChangeAngleY func_808B6334_jp
#define Player_actor_Get_DemoChangeAngleY func_808B6310_jp
#define Player_actor_Get_DemoPosition func_808B6284_jp
#define Player_actor_Set_DemoOrder func_808B6258_jp
#define Player_actor_Get_DemoOrder func_808B6234_jp
#define Player_actor_BGcheck_common_type3 func_808B603C_jp
#define Player_actor_BGcheck_common_type2 func_808B5FFC_jp
#define Player_actor_BGcheck_common_type1 func_808B5FB0_jp
#define Player_actor_Reset_force_position_angle func_808B612C_jp
#define Player_actor_Set_Item_net_catch_request_force func_808B5D44_jp
#define Player_actor_Reset_Item_net_catch_request_table func_808B5C58_jp
#define Player_actor_Unset_item_matrix_set func_808B58E4_jp
#define Player_actor_Set_item_matrix_set func_808B58D4_jp
#define Player_actor_recover_lean_angle func_808B5310_jp
#define Player_actor_Setup_status_for_bee func_808B3B08_jp
#define Player_actor_SetupWeight func_808B3A84_jp
#define Player_actor_SetupItemScale func_808B3A44_jp
#define Player_actor_SetupItem_common func_808B39D4_jp
#define Player_actor_SetupTextureAnimation func_808B3960_jp
#define Player_actor_set_mouth_pattern func_808B37F8_jp
#define Player_actor_set_eye_pattern func_808B36E8_jp
#define Player_actor_SetupRequestMainIndexPriority func_808B360C_jp
#define Player_actor_Get_SetupRequestMainIndexPriority func_808B35C8_jp
#define Player_actor_SetupSpeedF func_808B3584_jp
#define Player_actor_Set_force_shadow_position_fromWorldPosition func_808B34C8_jp
#define Player_actor_Set_force_shadow_position_fromAnimePosition func_808B3458_jp
#define Player_actor_Set_force_shadow_position func_808B3438_jp
#define Player_actor_Get_DemoMoveSpeedF func_808B33EC_jp
#define Player_actor_SetupShadow func_808B34E8_jp
#define Player_actor_setup_main_Base2 func_808B3B3C_jp
#define Player_actor_set_lean_angle func_808B527C_jp
#define Player_actor_Check_TradingItemMode func_808B5878_jp
#define Player_actor_CHange_TradingItemMode func_808B589C_jp
#define Player_actor_Change_ItemParent func_808B58F0_jp
#define Player_actor_Check_ItemParent func_808B5944_jp
#define Player_actor_Birth_TradingItem func_808B5960_jp
#define Player_actor_DisappearShadow_fromAnimationFrame func_808B5DE4_jp
#define Player_actor_Get_force_position_angle func_808B6138_jp
#define Player_actor_Reinput_force_position_angle func_808B61E4_jp
extern s8 D_808DE548_jp[];
f32 Player_actor_Get_DemoMoveSpeedF(void);
void Player_actor_SetupShadow(Actor* actor);
void Player_actor_setup_main_Base2(Player* player, Game_Play* play, s32 mainIndex);
void Player_actor_set_eye_PositionAndAngle(Actor* actor);
void Player_actor_set_lean_angle(Actor* actor);
s32 Player_actor_Check_TradingItemMode(u8 mode);
void Player_actor_CHange_TradingItemMode(Actor* actor, u8 mode);
void Player_actor_Change_ItemParent(Actor* actor);
s32 Player_actor_Check_ItemParent(Actor* actor);
void Player_actor_Birth_TradingItem(Actor* actor, u16 item, s32 mode, s32 present);
void Player_actor_DisappearShadow_fromAnimationFrame(Actor* actor, f32 startFrame, f32 endFrame);
u8 Player_actor_Get_force_position_angle(Game_Play* play, xyz_t* position, s_xyz* angle);
void Player_actor_Reinput_force_position_angle(Actor* actor, Game* game);
s32 Player_actor_CheckScene_AbleOutItem(s32 scene);



/*
 * GameCube source-name cross-reference (ACreTeam/ac-decomp, m_player_item_common,
 * m_player_item_net, m_player_item_axe and m_player_lib).
 * These are C source spellings only: retain the original N64 linked symbols and
 * unchanged historical byte audit. A remaining GLOBAL_ASM stays unmatched.
 * N64 item kinds, data tables, segment switching and timing remain authoritative.
 */
#define Player_actor_Get_ItemKind_from_submenu func_808BD3F8_jp
#define mPlib_Get_BasicPlayerAnimeIndex_fromItemKind func_808BD668_jp
#define Player_actor_Get_BasicItemMainIndex_fromItemKind func_808BD690_jp
#define mPlib_Get_BasicItemShapeIndex_fromItemKind func_808BD6B8_jp
#define mPlib_Get_BasicItemAnimeIndex_fromItemKind func_808BD6E0_jp
#define Player_actor_Item_net_CulcJointAngle_dummy_net_common func_808BE1C8_jp
#define Player_actor_Get_ItemKind_fromScene func_808BD584_jp
#define Player_actor_birth_umbrella func_808BD708_jp
#define Player_actor_Get_umbrella_p func_808BD7D8_jp
#define Player_actor_Item_CulcAnimation_Base func_808BD81C_jp
#define Player_actor_Item_CulcAnimation_Base2 func_808BD880_jp
#define Player_actor_Item_Set_Command_forUki func_808BDACC_jp
#define Player_actor_Item_Set_PosSpeed_forUki func_808BDD04_jp
#define Player_actor_Item_Set_AngleSpeedY_forUki func_808BDD30_jp
#define Player_actor_Item_main_axe_normal func_808BE000_jp
#define Player_actor_Item_net_CulcJointAngle_dummy_net_base func_808BE0B0_jp
#define Player_actor_Item_net_CulcJointAngle_dummy_net_reset func_808BE140_jp
#define Player_actor_Item_net_CulcJointAngle_dummy_net_ready func_808BE184_jp
#define Player_actor_Item_net_CulcJointAngle_dummy_net_zero func_808BE4EC_jp
#define Player_actor_Item_net_CulcJointAngle_dummy_net_walk func_808BE4AC_jp
#define Player_actor_Item_net_CulcJointAngle_dummy_net_ready_walk func_808BE530_jp
#define Player_actor_Item_net_CulcJointAngle_dummy_net_turn func_808BE570_jp
#define Player_actor_Item_net_CulcJointAngle_dummy_net_slip func_808BE5A0_jp
#define Player_actor_Item_net_CulcJointAngle_dummy_net func_808BE620_jp
#define Player_actor_Item_main_net_normal func_808BE670_jp
#define Player_actor_Item_main_net_stop func_808BE6A4_jp

void Player_actor_Init_ScrollDemo_forDemo_wade(Actor* actor);

extern ClObjPipe_Init Player_actor_OcInfoData_forStand;
#if 0
ClObjPipe_Init Player_actor_OcInfoData_forStand = { { OC1_1 | OC1_TYPE_8 | OC1_TYPE_10 | OC1_TYPE_20, OC2_TYPE_8, COLSHAPE_TRIS }, { ELEM_FLAG_1 }, { { 0x14, 0x3C, 0, { 0, 0, 0 } } } };
#endif

extern ClObjTrisElem_Init Player_actor_pclobj_tris_base_forItem[];
extern ClObjTris_Init Player_actor_pclobj_tris_data_forItem;
#if 0
ClObjTrisElem_Init Player_actor_pclobj_tris_base_forItem[] = {
    {
        { ELEM_FLAG_NONE },
        {
            {
                { { -70.0f, 176.0f, 0.0f }, { -70.0f, -4.0f, 0.0f }, { 0.0f, -4.0f, 30.0f } },
            },
        },
    },
};
ClObjTris_Init Player_actor_pclobj_tris_data_forItem = { { OC1_TYPE_10 | OC1_TYPE_20, OC2_2, COLSHAPE_TRIS }, ARRAY_COUNT(Player_actor_pclobj_tris_base_forItem), Player_actor_pclobj_tris_base_forItem };
#endif

s8 Player_actor_Get_ItemKind(Actor* actor, s32 kind);
void Player_actor_request_camera2_main_simple_fishing(Actor* actor, Game* game);
void Player_actor_request_camera2_main_simple_return(Actor* actor, Game* game);
void Player_actor_request_camera2_main_normal(Game* game);
void Player_actor_request_camera2_change_priority(Game* game);

void Player_actor_cancel_request_change_proc_index_by_A_btn(Actor* actor);
void Player_actor_request_main_change_from_submenu(Actor* actor, Game* game);
void Player_actor_request_change_item(Game* game);
s32 Player_actor_cancel_request_change_proc_index(Actor* actor);
void Player_actor_change_proc_index(Actor* actor, Game* game);
void Player_actor_Reset_excute_cancel_wade(Actor* actor);
void Player_actor_Set_OldAngle(Actor* actor);
void Player_actor_Culc_player_frame_counter(Actor* actor);

void Player_actor_set_eye_PositionAndAngle(Actor* actor);
void Player_actor_sound_SetStatus(Actor* actor);
void Player_actor_Set_Indoor_Camera_Index(Actor* actor, Game* game);
void Player_actor_check_forward(Actor* actor, Game* game);
void Player_actor_check_little_shake_tree(Actor* actor, Game* game);
void Player_actor_check_shake_tree_timer(Actor* actor);
void Player_actor_check_pitfall(Actor* actor, Game* game);
void Player_actor_set_ripple(Actor* actor, Game* game);

void Player_actor_SetPosition_OBJtoLine_forItem(Actor* actor, Game* game);
void Player_actor_SetFootMark_for_settle_main(Actor* actor, Game* game);
s32 Player_actor_CheckScene_AbleOutItem(s32 sceneNo);

// m_player_controller

s32 Player_actor_CheckController_forPickup(Game* game) {
    if (mEv_CheckTitleDemo() > 0) {
        PlayerControllerData* data = mPlib_Get_controller_data_for_title_demo_p();
        Actor* actor = (Actor*)get_player_actor_withoutCheck((Game_Play*)game);
        Player* player = (Player*)actor;
        s8 kind = Player_actor_Get_ItemKind(actor, player->nowMainIndex);

        return !Player_ITEM_IS_VALID(kind) && (data->triggerButtonA != 0) && (data->buttonB != 0);
    }

    return chkTrigger(B_BUTTON);
}

s32 Player_actor_CheckController_forAxe(Game* game) {
    Actor* actor = (Actor*)get_player_actor_withoutCheck((Game_Play*)game);
    Player* player = (Player*)actor;
    s8 kind = Player_actor_Get_ItemKind(actor, player->nowMainIndex);

    if (Player_ITEM_IS_AXE(kind)) {
        if (mEv_CheckTitleDemo() > 0) {
            return mPlib_Get_controller_data_for_title_demo_p()->triggerButtonA;
        }
        return chkTrigger(A_BUTTON);
    }

    return FALSE;
}

s32 Player_actor_CheckController_forNet(Game* game) {
    Actor* actor = (Actor*)get_player_actor_withoutCheck((Game_Play*)game);
    Player* player = (Player*)actor;
    s8 kind = Player_actor_Get_ItemKind(actor, player->nowMainIndex);

    if (Player_ITEM_IS_NET(kind)) {
        if (mEv_CheckTitleDemo() > 0) {
            return mPlib_Get_controller_data_for_title_demo_p()->buttonA;
        }
        return chkButton(A_BUTTON);
    }

    return FALSE;
}

s32 Player_actor_CheckController_forRod(Game* game) {
    Actor* actor = (Actor*)get_player_actor_withoutCheck((Game_Play*)game);
    Player* player = (Player*)actor;
    s8 kind = Player_actor_Get_ItemKind(actor, player->nowMainIndex);

    if (Player_ITEM_IS_ROD(kind)) {
        if (mEv_CheckTitleDemo() > 0) {
            return mPlib_Get_controller_data_for_title_demo_p()->triggerButtonA;
        }
        return chkTrigger(A_BUTTON);
    }

    return FALSE;
}

s32 Player_actor_CheckController_forScoop(Game* game) {
    Actor* actor = (Actor*)get_player_actor_withoutCheck((Game_Play*)game);
    Player* player = (Player*)actor;
    s8 kind = Player_actor_Get_ItemKind(actor, player->nowMainIndex);

    if (Player_ITEM_IS_SCOOP(kind)) {
        if (mEv_CheckTitleDemo() > 0) {
            return mPlib_Get_controller_data_for_title_demo_p()->triggerButtonA;
        }
        return chkTrigger(A_BUTTON);
    }

    return FALSE;
}

s32 Player_actor_CheckController_forUmbrella(Game* game) {
    Actor* actor = (Actor*)get_player_actor_withoutCheck((Game_Play*)game);
    Player* player = (Player*)actor;
    s8 kind = Player_actor_Get_ItemKind(actor, player->nowMainIndex);

    if (Player_ITEM_IS_UMBRELLA(kind) != FALSE) {
        if (mEv_CheckTitleDemo() > 0) {
            return mPlib_Get_controller_data_for_title_demo_p()->triggerButtonA;
        }
        return chkTrigger(A_BUTTON);
    }

    return FALSE;
}

int Player_actor_CheckController_forShake_tree(Game* game) {
    Actor* actor = (Actor*)get_player_actor_withoutCheck((Game_Play*)game);
    Player* player = (Player*)actor;
    s8 kind = Player_actor_Get_ItemKind(actor, player->nowMainIndex);

    if (!Player_ITEM_IS_VALID(kind) || Player_ITEM_IS_UMBRELLA(kind) != FALSE) {
        if (mEv_CheckTitleDemo() > 0) {
            PlayerControllerData* data = mPlib_Get_controller_data_for_title_demo_p();
            return (data->triggerButtonA != 0) && (data->buttonB == 0);
        } else {
            return chkTrigger(A_BUTTON);
        }
    }
    return FALSE;
}

f32 Player_actor_CheckController_forStruggle_pitfall() {
    if (chkTrigger(A_BUTTON) != 0) {
        return 1.0f;
    } else {
        return 0.0f;
    }
}

s32 Player_actor_CheckController_forDush() {
    if (mEv_CheckTitleDemo() > 0) {
        return mPlib_Get_controller_data_for_title_demo_p()->buttonB;
    } else {
        return chkButton(Z_TRIG);
    }
}

f32 Player_actor_GetController_move_percentX() {
    if (mEv_CheckTitleDemo() > 0) {
        PlayerControllerData* data = mPlib_Get_controller_data_for_title_demo_p();
        return data->controller.moveX;
    } else {
        return gamePT->controller.moveX;
    }
}

f32 Player_actor_GetController_move_percentY() {
    if (mEv_CheckTitleDemo() > 0) {
        PlayerControllerData* data = mPlib_Get_controller_data_for_title_demo_p();

        return data->controller.moveY;
    } else {
        return gamePT->controller.moveY;
    }
}

f32 Player_actor_GetController_move_percentR() {
    if (mEv_CheckTitleDemo() > 0) {
        PlayerControllerData* data = mPlib_Get_controller_data_for_title_demo_p();

        return data->controller.moveR;
    } else {
        return gamePT->controller.moveR;
    }
}

s16 Player_actor_GetController_move_angle() {
    if (mEv_CheckTitleDemo() > 0) {
        PlayerControllerData* data = mPlib_Get_controller_data_for_title_demo_p();

        return data->controller.moveAngle;
    } else {
        return gamePT->controller.moveAngle;
    }
}

s16 Player_actor_GetController_old_move_angle() {
    if (mEv_CheckTitleDemo() > 0) {
        PlayerControllerData* data = mPlib_Get_controller_data_for_title_demo_p();

        return data->controller.lastMoveAngle;
    } else {
        return gamePT->controller.lastMoveAngle;
    }
}

f32 Player_actor_GetController_recognize_percentR() {
    if (mEv_CheckTitleDemo() > 0) {
        PlayerControllerData* data = mPlib_Get_controller_data_for_title_demo_p();

        return data->controller.adjustedR;
    } else {
        return gamePT->controller.adjustedR;
    }
}

f32 Player_actor_GetController_old_recognize_percentR() {
    if (mEv_CheckTitleDemo() > 0) {
        PlayerControllerData* data = mPlib_Get_controller_data_for_title_demo_p();

        return data->controller.lastAdjustedR;
    } else {
        return gamePT->controller.lastAdjustedR;
    }
}

s32 func_808B3308_jp(Game* game, s32 index) {
    Player* player = get_player_actor_withoutCheck((Game_Play*)game);

    return index - player->requestedMainIndexPriority;
}

void func_808B3334_jp(Game_Play* play, s32 mainIndex, s32 index) {
    Player* player = get_player_actor_withoutCheck(play);

    player->requestedMainIndex = mainIndex;
    player->requestedMainIndexPriority = index;
    player->requestedMainIndexChanged = 1;
}

void func_808B3370_jp(Player* player, Game_Play* play) {
    extern s8 D_808DDE88_jp[];
    s32 index = player->nowMainIndex;

    s32 valid = index >= 0;
    if (valid) {
        valid = index < 105;
    }

    if (valid) {
        if (D_808DDE88_jp[index] != 0) {
            play->submenu.unk_E2 = 0;
        } else {
            play->submenu.unk_E2 = 1;
        }
    }
}

void func_808B33B8_jp(Player* player) {
    extern s8 D_808DDEF4_jp[];
    s32 index = player->nowMainIndex;

    s32 valid = index >= 0;
    if (valid) {
        valid = index < 105;
    }

    if (valid) {
        player->addressAbleDisplay = D_808DDEF4_jp[index];
    }
}

f32 Player_actor_Get_DemoMoveSpeedF(void) {
    return (u32)mDemo_Get_OrderValue(0, 7) * 0.01f;
}

void Player_actor_Set_force_shadow_position(Actor* actor, xyz_t* pos) {
    mActorShadow_SetForceShadowPos(actor, pos);
}

void Player_actor_Set_force_shadow_position_fromAnimePosition(Player* player) {
    Actor* actor = &player->actor;
    xyz_t* pos = &player->shadowPosition;
    SkeletonInfoR* skeleton = &player->skeletonInfo0;

    cKF_SkeletonInfo_R_AnimationMove_CulcTransToWorld(pos, &actor->world.pos, 0.0f, 1000.0f, 0.0f,
                                                     actor->shape.rot.y, &actor->scale,
                                                     skeleton, 3);
    Player_actor_Set_force_shadow_position(actor, pos);
}

void Player_actor_Set_force_shadow_position_fromWorldPosition(Actor* actor) {
    Player_actor_Set_force_shadow_position(actor, &actor->world.pos);
}

extern void func_808BDDB4_jp(Player*, s32, s32, f32, f32, f32, s32);
typedef void (*PlayerJointAfterProc)(void*, Game*, SkeletonInfoR*, Gfx**, u8*, s_xyz*, xyz_t*);
extern PlayerJointAfterProc D_808DF7CC_jp[6];
extern PlayerJointAfterProc D_808DF7E4_jp[5];
typedef struct PlayerNoticeBeeState {
    f32 timer;
    s32 mode;
} PlayerNoticeBeeState;
typedef struct PlayerGrassState {
    xyz_t grassPos;
    xyz_t targetPos;
} PlayerGrassState;
typedef struct PlayerFurnitureAnimRequest {
    s32 animationIndex;
} PlayerFurnitureAnimRequest;
#define Player_actor_setup_main_Wait_open_furniture func_808C638C_jp
#define Player_actor_setup_main_Close_furniture func_808C6624_jp
#define Player_actor_setup_main_Demo_geton_train func_808D6448_jp
#define Player_actor_setup_main_Demo_getoff_train func_808D68A8_jp
#define Player_actor_setup_main_Rotate_octagon func_808D8090_jp
#define Player_actor_setup_main_Mail_jump func_808D9484_jp
#define Player_actor_setup_main_Ready_pitfall func_808D9A60_jp
#define Player_actor_setup_main_Notice_bee func_808DAD7C_jp
#define Player_actor_setup_main_Shock func_808DB6AC_jp
#define Player_actor_setup_main_Remove_grass func_808DB280_jp

typedef char PlayerShockStateEnd[(offsetof(Player_MainShock, stopFlag) == 0x18) ? 1 : -1];
typedef char PlayerPitfallFlagOffset[(offsetof(Player, pitfallFlag) == 0x118C) ? 1 : -1];
typedef char PlayerGrassStateTarget[(offsetof(PlayerGrassState, targetPos) == 0xC) ? 1 : -1];

typedef struct PlayerPutawayRodState {
    f32 timer;
    s16 angle;
    s32 exchangeFlag;
} PlayerPutawayRodState;
typedef struct PlayerPickupJumpNativeRequest {
    s32 slot;
    u16 item;
    xyz_t itemPos;
    s32 furnitureFlag;
} PlayerPickupJumpNativeRequest;
extern void Player_actor_putin_furniture(Game*, s32, u16);
typedef struct PlayerPutawayScoopView {
    Actor actor;
    u8 unk_0174[0xD10 - 0x174];
    xyz_t targetPosition;
    u16 item;
    u8 unk_0D1E[2];
    f32 scale;
    s32 submenuFlag;
} PlayerPutawayScoopView;
typedef char PlayerPutawayScoopScaleOffset[(offsetof(PlayerPutawayScoopView, scale) == 0xD20) ? 1 : -1];
typedef char PlayerPutawayRodFlagStateOffset[(offsetof(PlayerPutawayRodState, exchangeFlag) == 8) ? 1 : -1];

#define Player_actor_setup_main_Putaway_net func_808CDB8C_jp
#define Player_actor_setup_main_Swing_net func_808CC178_jp
#define Player_actor_setup_main_Putaway_rod func_808CFEEC_jp
#define Player_actor_setup_main_Putaway_scoop func_808D28CC_jp
#define Player_actor_setup_main_Rotate_umbrella func_808DC8AC_jp
#define Player_actor_setup_main_Collect_rod func_808CEE04_jp
#define Player_actor_setup_main_Air_rod func_808CE758_jp
#define Player_actor_setup_main_Cast_rod func_808CE44C_jp
#define Player_actor_setup_main_Give func_808D4870_jp
#define Player_actor_setup_main_Give_wait func_808D4B98_jp
#define Player_actor_setup_main_Change_cloth func_808DC0A4_jp
#define Player_actor_setup_main_Pickup_jump func_808C82A8_jp

extern void func_808D2FBC_jp(Actor*);
extern s32 func_808D3134_jp(Actor*, s32);
extern void Player_actor_Set_Item_Get_scoop(Actor*);
extern void func_808D3384_jp(Actor*, Game*, s32);
typedef char PlayerGetScoopScaleCheck[(offsetof(PlayerGetScoopState, scale) == 0x10) ? 1 : -1];
typedef char PlayerGetScoopSubmenuCheck[(offsetof(PlayerGetScoopState, submenuFlag) == 0x20) ? 1 : -1];

/* GameCube Player_actor_SetupShadow. */
extern s8 D_808DDF60_jp[];

void func_808B34E8_jp(Actor* actor) {
    Player* player = (Player*)actor;
    s32 idx = player->nowMainIndex;

    if ((idx >= 0 && idx < 0x69) != FALSE) {
        switch (D_808DDF60_jp[idx]) {
            case 2:
                actor->shape.drawShadow = TRUE;
                Player_actor_Set_force_shadow_position_fromAnimePosition(player);
                break;

            case 1:
                actor->shape.drawShadow = TRUE;
                Player_actor_Set_force_shadow_position_fromWorldPosition(actor);
                break;

            case 3:
                actor->shape.drawShadow = FALSE;
                break;

            default:
                actor->shape.drawShadow = TRUE;
                mActorShadow_UnSetForceShadowPos(actor);
                break;
        }
    }
}


void Player_actor_SetupSpeedF(Player* player) {
    extern s8 D_808DDFCC_jp[];
    s32 index = player->nowMainIndex;

    s32 valid = index >= 0;
    if (valid) {
        valid = index < 105;
    }

    if (valid && D_808DDFCC_jp[index] == 0) {
        player->actor.speed = 0.0f;
    }
}

s32 Player_actor_Get_SetupRequestMainIndexPriority(s32 index) {
    extern s8 D_808DE038_jp[];

    s32 valid = index >= 0;
    if (valid) {
        valid = index < 105;
    }

    if (valid) {
        s32 result = D_808DE038_jp[index];

        if (result >= 0 && result < 46) {
            return result;
        }
    }
    return -1;
}

void Player_actor_SetupRequestMainIndexPriority(Player* player) {
    extern s32 Player_actor_Get_SetupRequestMainIndexPriority(s32);
    s32 index = Player_actor_Get_SetupRequestMainIndexPriority(player->nowMainIndex);

    if (index >= 0 && index < 46) {
        player->requestedMainIndexPriority = index;
    }
}

extern s32 func_808D07F4_jp(Actor*, const xyz_t*, f32);
#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/actors/player_actor/m_player/func_808B3648_jp.s")

void Player_actor_set_eye_pattern(Player* player, s32 value) {
    player->unk_0CE8 = value;
}

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/actors/player_actor/m_player/func_808B36F4_jp.s")

s32 func_808B37D4_jp(Player* player) {
    extern s32 func_800B22FC_jp(s32, Player*);

    return func_800B22FC_jp(player->unk_0CE8, player);
}

void Player_actor_set_mouth_pattern(Player* player, s32 value) {
    player->unk_0CEC = value;
}

s32 func_808B3804_jp(Player* player) {
    extern s32 func_800B2350_jp(s32, Player*);

    return func_800B2350_jp(player->unk_0CEC, player);
}

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/actors/player_actor/m_player/func_808B3828_jp.s")

void Player_actor_SetupTextureAnimation(Player* player) {
    extern s8 D_808DE118_jp[];
    extern void Player_actor_set_eye_pattern(Player*, s32);
    extern void Player_actor_set_mouth_pattern(Player*, s32);
    s32 index = player->nowMainIndex;

    s32 valid = index >= 0;
    if (valid) {
        valid = index < 105;
    }

    if (valid) {
        s32 flags = D_808DE118_jp[index];

        if (flags & 2) {
            Player_actor_set_eye_pattern(player, 0);
        }
        if (flags & 4) {
            Player_actor_set_mouth_pattern(player, 0);
        }
    }
}

void Player_actor_SetupItem_common(Player* player) {
    extern void func_808BDDB4_jp(Player*, s32, s32, f32, f32, f32, s32);
    Actor* actor = &player->actor;
    s32 mainIndex = player->nowMainIndex;
    s32 kind = Player_actor_Get_ItemKind(actor, mainIndex);

    if (kind < 0) {
        func_808BDDB4_jp(player, -1, -1, 0.0f, 0.0f, -1.0f, 1);
        player->unk_0CFC = 0;
        player->itemKind = kind;
    }
}

void Player_actor_SetupItemScale(Player* player, Game_Play* play) {
    if (mPlib_get_player_actor_main_index(play) != 0x47) {
        player->unk_0DF0 = 1.0f;
    }
}

void Player_actor_SetupWeight(Player* player) {
    extern u8 D_808DE184_jp[];

    if (mEv_CheckTitleDemo() <= 0) {
        s32 index = player->nowMainIndex;
        s32 valid = index >= 0;

        if (valid) {
            valid = index < 105;
        }

        if (valid) {
            u8 mass = D_808DE184_jp[index];

            if (player->actor.colStatus.mass != mass) {
                player->actor.colStatus.mass = mass;
            }
        }
    }
}

s8 func_808B3AE4_jp(Player* player) {
    return player->unk_11B7;
}

void func_808B3AF0_jp(Player* player, s8 value) {
    player->unk_11B7 = value;
}

void Player_actor_Setup_status_for_bee(Player* player) {
    extern s8 D_808DE1F0_jp[];
    s32 index = player->nowMainIndex;

    s32 valid = index >= 0;
    if (valid) {
        valid = index < 105;
    }

    if (valid) {
        player->unk_11B7 = D_808DE1F0_jp[index];
    }
}

void Player_actor_setup_main_Base2(Player* player, Game_Play* play, s32 mainIndex) {
    player->unk_0CF4 = player->nowMainIndex;
    player->nowMainIndex = mainIndex;
    player->requestedMainIndexChanged = 0;
    player->settledRequestedMainIndexPriority = 0;
    func_808B3370_jp(player, play);
    func_808B33B8_jp(player);
    Player_actor_SetupShadow(&player->actor);
    Player_actor_SetupSpeedF(player);
    Player_actor_SetupRequestMainIndexPriority(player);
    Player_actor_SetupTextureAnimation(player);
    Player_actor_SetupItem_common(player);
    Player_actor_SetupItemScale(player, play);
    Player_actor_SetupWeight(player);
    Player_actor_Setup_status_for_bee(player);
}

void func_808B3BD0_jp(Player* player, Game_Play* play) {
    extern void Player_actor_setup_main_Base2(Player*, Game_Play*, s32);

    Player_actor_setup_main_Base2(player, play, player->requestedMainIndex);
}

void func_808B3BF0_jp(Actor* actor) {
    Actor_position_moveF(actor);
}

s32 func_808B3C10_jp(Actor* actor, f32 brakeAmount) {
    extern void func_808B3BF0_jp(Actor* actor);
    f32 speed = actor->speed;

    speed -= brakeAmount;
    if (speed < 0.0f) {
        speed = 0.0f;
    }

    actor->speed = speed;
    func_808B3BF0_jp(actor);
    return speed == 0.0f;
}

s32 func_808B3C74_jp(Actor* actor) {
    return func_808B3C10_jp(actor, 0.75f);
}

void func_808B3C94_jp(Actor* actor) {
    Player* player = (Player*)actor;
    Actor* ukiActor = player->fishingRodActor;
    xyz_t* ukiPos = &ukiActor->world.pos;
    xyz_t* playerPos = &actor->world.pos;
    f32 dx = ukiPos->x - playerPos->x;
    f32 dz = ukiPos->z - playerPos->z;

    if (dx != 0.0f || dz != 0.0f) {
        s16 targetAngleY = atans_table(dz, dx);

        /* N64 turn interpolation and angle-step limits. */
        add_calc_short_angle2(&actor->shape.rot.y, targetAngleY, 0.5f, 5000, 100);
        actor->world.rot.y = actor->shape.rot.y;
    }
}

void func_808B3D28_jp(Actor* actor, s32 usePositionSpeedY) {
    actor->speed = 0.0f;
    Actor_position_speed_set(actor);

    if (usePositionSpeedY == FALSE) {
        actor->velocity.y = 0.0f;
    }

    Actor_position_move(actor);
}

s32 Player_actor_Search_exist_npc_inCircle_forWade(Game_Play* play, const xyz_t* origin, f32 radiusSquared) {
    Actor* actor = play->actorInfo.actorLists[ACTOR_PART_NPC].head;
    f32 originX = origin->x;
    f32 originZ = origin->z;
    for (; actor != NULL; actor = actor->next) {
        f32 dx = actor->world.pos.x - originX;
        f32 dz = actor->world.pos.z - originZ;
        if (func_800DADAC_jp(dx, dz) < radiusSquared) {
            if (((Npc*)actor)->hideFlag == 0) {
                return TRUE;
            }
        }
    }
    return FALSE;
}

extern xyz_t D_808DE25C_jp;

extern s32 mFI_LposInBKtoWpos(
    xyz_t*, xyz_t, s32, s32);

extern s32 func_80071DB4_jp(
    xyz_t, xyz_t, f32);

#define Player_actor_CheckAbleMoveWadeBG func_808B3E10_jp

s32 Player_actor_CheckAbleMoveWadeBG(Game_Play* play, const xyz_t* pos,
                      s32 direction, s32 checkNpc) {
    xyz_t target;
    xyz_t local = D_808DE25C_jp;
    xyz_t origin;
    s32 bx;
    s32 bz;

    mFI_Wpos2BlockNum(&bx, &bz, *pos);
    mFI_LposInBKtoWpos(&origin, local, bx, bz);

    target = *pos;

    switch (direction) {
        case 1:
            target.x =
                origin.x + 18.00001f + 640.0f;
            break;

        case 2:
            target.x = origin.x - 18.00001f;
            break;

        case 3:
            target.z = origin.z - 18.00001f;
            break;

        case 4:
            target.z =
                origin.z + 18.00001f + 640.0f;
            break;

        default:
            return FALSE;
    }

    if (checkNpc == FALSE ||
        Player_actor_Search_exist_npc_inCircle_forWade(
            play, &target, 36.0f) == FALSE) {
        return func_80071DB4_jp(*pos, target, 18.0f);
    }

    return FALSE;
}

extern s32 mFI_WpostoLposInBK(xyz_t*, xyz_t);
extern s32 mFI_ScrollCheck(xyz_t, u8);

extern u32 func_800741F4_jp(void);
extern s32 func_800B21E0_jp(void);

#define Player_actor_CheckAbleMoveWadeBlock func_808B400C_jp

s32 Player_actor_CheckAbleMoveWadeBlock(
    Game* game, const xyz_t* pos, s16 angleY,
    f32 stickRange, s32 angleRange, s32 checkNpc) {
    f32 movePercentX =
        Player_actor_GetController_move_percentX();
    f32 movePercentY =
        Player_actor_GetController_move_percentY();
    xyz_t localPos;

    mFI_WpostoLposInBK(&localPos, *pos);

    if (movePercentX > stickRange &&
        (0x4000 - angleRange < angleY &&
         angleY < 0x4000 + angleRange) &&
        mFI_ScrollCheck(*pos, 1)) {
        f32 borderX = 640.0f - 18.00001f;

        if (func_800741F4_jp() == 1) {
            borderX -= 40.0f;
        }

        if (localPos.x >= borderX) {
            if (func_800B21E0_jp() == FALSE) {
                if (Player_actor_CheckAbleMoveWadeBG(
                        (Game_Play*)game, pos,
                        1, checkNpc)) {
                    return 1;
                }
            } else {
                return 1;
            }
        }
    } else if (movePercentX < -stickRange &&
               (-0x4000 - angleRange < (s32)angleY &&
                (s32)angleY < -0x4000 + angleRange) &&
               mFI_ScrollCheck(*pos, 2)) {
        f32 borderX = 18.00001f;

        if (func_800741F4_jp() == 1) {
            borderX += 40.0f;
        }

        if (localPos.x <= borderX) {
            if (func_800B21E0_jp() == FALSE) {
                if (Player_actor_CheckAbleMoveWadeBG(
                        (Game_Play*)game, pos,
                        2, checkNpc)) {
                    return 2;
                }
            } else {
                return 2;
            }
        }
    } else if (movePercentY > stickRange &&
               (0x8000 - angleRange < (s32)angleY ||
                (s32)angleY < -0x8000 + angleRange) &&
               mFI_ScrollCheck(*pos, 3)) {
        f32 borderZ = 18.00001f;

        if (func_800741F4_jp() == 1) {
            borderZ += 40.0f;
        }

        if (localPos.z <= borderZ) {
            if (func_800B21E0_jp() == FALSE) {
                if (Player_actor_CheckAbleMoveWadeBG(
                        (Game_Play*)game, pos,
                        3, checkNpc)) {
                    return 3;
                }
            } else {
                return 3;
            }
        }
    } else if (movePercentY < -stickRange &&
               ((-angleRange < (s32)angleY &&
                 (s32)angleY <= 0) ||
                ((s32)angleY >= 0 &&
                 (s32)angleY < angleRange)) &&
               mFI_ScrollCheck(*pos, 4)) {
        f32 borderZ = 640.0f - 18.00001f;

        if (func_800741F4_jp() == 1) {
            borderZ -= 40.0f;
        }

        if (localPos.z >= borderZ) {
            if (func_800B21E0_jp() == FALSE) {
                if (Player_actor_CheckAbleMoveWadeBG(
                        (Game_Play*)game, pos,
                        4, checkNpc)) {
                    return 4;
                }
            } else {
                return 4;
            }
        }
    }

    return 0;
}

#define Player_actor_CheckAbleMoveDemoWadeBlock func_808B4428_jp

s32 Player_actor_CheckAbleMoveDemoWadeBlock(Actor* actor) {
    if (actor->speed != 0.0f) {
        xyz_t localPos;
        s16 angleY = actor->shape.rot.y;
        f32 dirX = sin_s(angleY);
        f32 dirZ = cos_s(angleY);

        mFI_WpostoLposInBK(&localPos, actor->world.pos);

        if (dirX > 0.0f &&
            localPos.x >= (640.0f - 18.00001f)) {
            if (mFI_ScrollCheck(actor->world.pos, 1)) {
                return 1;
            }
        }

        if (dirX < 0.0f && localPos.x <= 18.00001f) {
            if (mFI_ScrollCheck(actor->world.pos, 2)) {
                return 2;
            }
        }

        if (dirZ < 0.0f && localPos.z <= 18.00001f) {
            if (mFI_ScrollCheck(actor->world.pos, 3)) {
                return 3;
            }
        }

        if (dirZ > 0.0f &&
            localPos.z >= (640.0f - 18.00001f)) {
            if (mFI_ScrollCheck(actor->world.pos, 4)) {
                return 4;
            }
        }
    }

    return 0;
}

void func_808B4660_jp(Actor* actor) {
    extern void func_80074208_jp(xyz_t*, Actor*, f32, f32);
    xyz_t pos;

    func_80074208_jp(&pos, actor, 18.0f, 0.0f);
}

BaseAnimationR* func_808B468C_jp(s32 index) {
    extern BaseAnimationR* D_808DE268_jp[];

    if (index >= 0 && index < 130) {
        BaseAnimationR* animation = D_808DE268_jp[index];

        if (animation != NULL) {
            return animation;
        }
    }
    return NULL;
}

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/actors/player_actor/m_player/func_808B46C4_jp.s")

void func_808B47F8_jp(Player* player, s32 index) {
    extern void func_800B1DE8_jp(s8*, s32);
    s32 previous = player->partTableIndex;
    s8* partTable = player->partTable;

    if (index != previous) {
        player->partTableIndex = index;
        func_800B1DE8_jp(partTable, index);
    }
}

s32 func_808B482C_jp(Actor* actor) {
    Player* player = (Player*)actor;
    s32 firstBank = player->unk_0DA4;
    s32 secondBank = player->unk_0DA8;
    s8* partTable = player->partTable;

    if (partTable == NULL) {
        return 0;
    }

    return cKF_SkeletonInfo_R_combine_play(&player->skeletonInfo0, &player->skeletonInfo1, 6, 6, firstBank,
                                          secondBank, partTable);
}

s32 func_808B488C_jp(Actor* actor, f32* lastCurrentFrame) {
    extern s32 func_808B482C_jp(Actor*);
    Player* player = (Player*)actor;
    FrameControl* primary = &player->skeletonInfo0.frameControl;
    FrameControl* secondary = &player->skeletonInfo1.frameControl;

    *lastCurrentFrame = primary->currentFrame;
    if (func_808B482C_jp(actor) == 1) {
        f32 speed = primary->speed;
        f32 halted = 0.0f;

        if (speed == halted) {
            return TRUE;
        }

        primary->speed = halted;
        secondary->speed = halted;
    }
    return FALSE;
}

s32 func_808B48F0_jp(Actor* actor, f32* lastCurrentFrame) {
    extern s32 func_808B482C_jp(Actor* actor);
    Player* player = (Player*)actor;
    SkeletonInfoR* skeleton = &player->skeletonInfo0;
    FrameControl* frameControl = &skeleton->frameControl;

    *lastCurrentFrame = frameControl->currentFrame;
    if (func_808B482C_jp(actor) == 1) {
        return TRUE;
    }

    return FALSE;
}

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/actors/player_actor/m_player/func_808B4924_jp.s")

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/actors/player_actor/m_player/func_808B4A44_jp.s")

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/actors/player_actor/m_player/func_808B4B6C_jp.s")

void func_808B4C88_jp(Actor* actor, xyz_t* pos) {
    *pos = actor->world.pos;
}

void func_808B4CA8_jp(Actor* actor, Game_Play* play) {
    Player* player = (Player*)actor;
    ClObjPipe* pipe = &player->colliderPipe;
    ClObjTris* axeTris = &player->colliderTris1;
    ClObjTris* netTris = &player->colliderTris2;
    ClObjTrisElem* axeElems = (ClObjTrisElem*)player->unk_0F60;
    ClObjTrisElem* netElems = (ClObjTrisElem*)player->unk_0FB8;

    ClObjPipe_ct(play, pipe);
    ClObjPipe_set5(play, pipe, actor, &Player_actor_OcInfoData_forStand);

    ClObjTris_ct(play, axeTris);
    ClObjTris_set5_nzm(play, axeTris, actor, &Player_actor_pclobj_tris_data_forItem, axeElems);

    ClObjTris_ct(play, netTris);
    ClObjTris_set5_nzm(play, netTris, actor, &Player_actor_pclobj_tris_data_forItem, netElems);
}

void func_808B4D5C_jp(Player* player, Game_Play* play) {
    ClObjPipe_dt(play, &player->colliderPipe);
    ClObjTris_dt_nzf(play, &player->colliderTris1);
    ClObjTris_dt_nzf(play, &player->colliderTris2);
}

void func_808B4DAC_jp(Actor* actor, Game* game) {
    Player* player = (Player*)actor;
    ClObjPipe* colPipe = &player->colliderPipe;
    ClObj* colObj = &colPipe->base;
    Game_Play* play = (Game_Play*)game;
    CollisionCheck* colCheck = &play->unk_2138;

    CollisionCheck_Uty_ActorWorldPosSetPipeC(actor, colPipe);
    CollisionCheck_setOC(play, colCheck, colObj);
}

void func_808B4DE8_jp(Actor* actor, Game* game) {
    extern void func_808B4DAC_jp(Actor* actor, Game* game);
    f32 speed = actor->speed;
    u8* weight = &actor->colStatus.mass;

    if (speed != 0.0f) {
        *weight = 50;
    } else {
        *weight = MASS_HEAVY;
    }

    func_808B4DAC_jp(actor, game);
}

void func_808B4E34_jp(Actor* actor, Game* game) {
    Player* player = (Player*)actor;
    SkeletonInfoR* skeleton = &player->skeletonInfo0;
    ClObjPipe* colPipe = &player->colliderPipe;
    s_xyz* pipeCenter = &colPipe->attribute.dim.pos;
    ClObj* colObj = &colPipe->base;
    Game_Play* play = (Game_Play*)game;
    CollisionCheck* colCheck = &play->unk_2138;
    xyz_t worldPos;

    cKF_SkeletonInfo_R_AnimationMove_CulcTransToWorld(&worldPos, &actor->world.pos, 0.0f, 1000.0f, 0.0f,
                                                  actor->shape.rot.y, &actor->scale, skeleton, 1);
    pipeCenter->x = worldPos.x;
    pipeCenter->y = actor->world.pos.y;
    pipeCenter->z = worldPos.z;
    CollisionCheck_setOC(play, colCheck, colObj);
}

s32 func_808B4EE4_jp(Player* player) {
    return player->colliderTris1.base.prop.ocFlags2 & 4;
}

s32 func_808B4EF4_jp(Player* player) {
    return player->colliderTris2.base.prop.ocFlags2 & 4;
}

// clang-format off
#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/actors/player_actor/m_player/Player_actor_SetPosition_OBJtoLine_forItem.s")
// clang-format on

f32 func_808B5150_jp(Actor* actor, const xyz_t* pos) {
    extern f32 func_800DAE5C_jp(const xyz_t* vec);
    f32 overSpeedNormalize;
    xyz_t groundNorm;

    mCoBG_GetBgNorm_FromWpos(&groundNorm, *pos);
    overSpeedNormalize = 1.0f;

    if (groundNorm.x != 0.0f || groundNorm.z != 0.0f) {
        xyz_t moveVec;
        s16 angleY = actor->world.rot.y;

        moveVec.x = sin_s(angleY);
        moveVec.z = cos_s(angleY);
        if (groundNorm.y != 0.0f) {
            moveVec.y = (groundNorm.x * moveVec.x + groundNorm.z * moveVec.z) / -groundNorm.y;
            if (moveVec.y > 0.0f) {
                overSpeedNormalize = func_800DAE5C_jp(&moveVec);
            }
        }
    }

    if (overSpeedNormalize == 0.0f) {
        overSpeedNormalize = 1.0f;
    }

    return overSpeedNormalize;
}

void Player_actor_set_eye_PositionAndAngle(Actor* actor) {
    Actor_world_to_eye(actor, 33.0f);
}

void Player_actor_set_lean_angle(Actor* actor) {
    Player* player = (Player*)actor;
    f32 speed = player->skeletonInfo0.frameControl.speed;
    f32 ratio = speed * speed / 1.44f;
    f32 lean = ratio * ratio;
    lean = lean * lean * lean * 3640.0f;
    if (lean > 3640.0f) {
        lean = 3640.0f;
    }
    add_calc_short_angle2(&actor->shape.rot.x, (s16)lean, 0.5f, 3640, 0);
}

void Player_actor_recover_lean_angle(Actor* actor) {
    add_calc_short_angle2(&actor->shape.rot.x, 0, 0.5f, 3640, 0);
}

s32 func_808B5348_jp(s32 index) {
    extern s16 D_808DE4B4_jp[];

    if (index >= 0 && index < 4) {
        return D_808DE4B4_jp[index];
    }
    return 0;
}

s32 func_808B5374_jp(s32 index) {
    extern s16 D_808DE4BA_jp[];

    if (index >= 1 && index < 5) {
        return D_808DE4BA_jp[index];
    }
    return 0;
}

s32 func_808B53A0_jp(s16 angle) {
    switch (angle) {
        case 0x4000:
            return 1;
        case -0x4000:
            return 2;
        case -0x8000:
            return 3;
        case 0:
            return 4;
    }
    return 0;
}

s32 func_808B53F8_jp(s16 angle) {
    extern s16 D_808DE4B4_jp[], D_808DE4B6_jp, D_808DE4B8_jp, D_808DE4BA_jp[];

    if (angle == D_808DE4B4_jp[0]) {
        return 0;
    }
    if (angle == D_808DE4B6_jp) {
        return 1;
    }
    if (angle == D_808DE4B8_jp) {
        return 2;
    }
    if (angle == D_808DE4BA_jp[0]) {
        return 3;
    }
    return 0;
}

s32 func_808B5470_jp(void) {
    s32 order = mDemo_Get_OrderValue(0, 0);

    if (order > 0) {
        mDemo_Set_OrderValue(0, 0, 0);
    }

    return order;
}

s16 func_808B54B8_jp(Game* game) {
    Game_Play* play = (Game_Play*)game;
    s32 angle = 0xC000 + (s16)Player_actor_GetController_move_angle() + (s16)func_80060548_jp(play);

    return angle;
}

/* GameCube Player_actor_Get_DiffWorldAngleToControllerAngle; native signed angular difference. */
s32 func_808B54FC_jp(Actor* actor) {
    s32 angleY = actor->world.rot.y;
    s16 controllerY = 0x4000 + Player_actor_GetController_move_angle();
    s32 diff = (s16)(angleY - controllerY);
    s32 result;
    result = diff >= 0 ? diff : -diff;
    return result;
}

void func_808B5544_jp(s32 slot, u16 item) {
    if (slot >= 0) {
        mPr_SetPossessionItem(COMMON_GET(privateInfo), slot, item, 0);
    }
}

void func_808B5584_jp(s32 slot, u16 item, xyz_t* pos) {
    extern void func_808B5544_jp(s32 slot, u16 item);

    func_808B5544_jp(slot, item);
    if (pos != NULL) {
        mFI_SetFG_common(EMPTY_NO, *pos, TRUE);
    }
}

void func_808B55E8_jp(s32 slot, u16 item, xyz_t* pos) {
    extern void func_808B5544_jp(s32 slot, u16 item);
    extern s32 func_8008AA98_jp(u16 item, xyz_t pos);

    func_808B5544_jp(slot, item);
    if (pos != NULL) {
        func_8008AA98_jp(EMPTY_NO, *pos);
    }
}

void Player_actor_putin_furniture(Game* game, s32 slot, u16 item) {
    func_808B5544_jp(slot, item);
    if (common_data.clip.myRoomClip != NULL) {
        common_data.clip.myRoomClip->furnitureToItemBag(game);
    }
}

s32 func_808B5698_jp(Actor* actor, f32 frame) {
    Player* player = (Player*)actor;
    f32 current = player->skeletonInfo0.frameControl.currentFrame;
    return current == frame;
}

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/actors/player_actor/m_player/func_808B56C4_jp.s")

s32 func_808B5844_jp(FrameControl* frameControl, f32 frame) {
    extern s32 func_808B56C4_jp(f32, f32, f32, f32);
    f32 end = frameControl->end;
    f32 speed = frameControl->speed;
    f32 current = frameControl->currentFrame;

    return func_808B56C4_jp(current, speed, end, frame);
}

s32 Player_actor_Check_TradingItemMode(u8 mode) {
    return COMMON_GET(clip).handoverClip->request_mode == mode;
}

void Player_actor_CHange_TradingItemMode(Actor* actor, u8 mode) {
    COMMON_GET(clip).handoverClip->change_mode(actor, mode);
}

void Player_actor_Set_item_matrix_set(Player* player) {
    player->unk_1118 = 1;
}

void Player_actor_Unset_item_matrix_set(Player* player) {
    player->unk_1118 = 0;
}

void Player_actor_Change_ItemParent(Actor* actor) {
    if (COMMON_GET(clip).handoverClip->change_master(actor) != NULL) {
        COMMON_GET(clip).handoverClip->change_mode(actor, 4);
    }
}

s32 Player_actor_Check_ItemParent(Actor* actor) {
    return COMMON_GET(clip).handoverClip->master == actor;
}

void Player_actor_Birth_TradingItem(Actor* actor, u16 item, s32 mode, s32 present) {
    HandoverClip* clip = COMMON_GET(clip).handoverClip;
    if (clip != NULL) {
        if (clip->birth(item, mode, present, actor) != NULL) {
            Player_actor_CHange_TradingItemMode(actor, 1);
        }
    }
}

void func_808B59C0_jp(Player* player, Game_Play* play) {
    s32 index0 = player->unk_0DB8[0];
    s32 index1 = player->unk_0DB8[1];
    u8* segment0 =
        play->objectExchangeBank.status[index0].segment;
    u8* segment1 =
        play->objectExchangeBank.status[index1].segment;

    player->unk_0DDC[0] = -1;
    player->unk_0DDC[1] = -1;
    player->unk_0DE4[0] = -1;
    player->unk_0DE4[1] = -1;
    player->unk_0DBC[0] = segment0;
    player->unk_0DBC[1] = segment1;
}

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/actors/player_actor/m_player/func_808B5A10_jp.s")

s32 func_808B5B38_jp(s32 index) {
    extern s8 D_808DE4C4_jp[];

    if (index >= 0 && index < 130) {
        return D_808DE4C4_jp[index];
    }
    return -1;
}

void Player_actor_Set_OldAngle(Actor* actor) {
    Player* player = (Player*)actor;
    s_xyz* world = &actor->world.rot;
    s_xyz* shape = &actor->shape.rot;
    s_xyz* oldWorld = &player->oldWorldAngle;
    s_xyz* oldShape = &player->oldShapeAngle;
    player->worldAngleDelta.x = (s16)(world->x - oldWorld->x);
    player->worldAngleDelta.y = (s16)(world->y - oldWorld->y);
    player->worldAngleDelta.z = (s16)(world->z - oldWorld->z);
    player->shapePitchDelta = (s16)(shape->x - oldShape->x);
    player->shapeYawDelta = (s16)(shape->y - oldShape->y);
    player->shapeRollDelta = (s16)(shape->z - oldShape->z);
    *oldWorld = *world;
    *oldShape = *shape;
}

void Player_actor_Reset_Item_net_catch_request_table(Player* player) {
    player->netCatchRequestUseCount = 0;
    player->netCatchLabelRequestForce = NULL;
}

s32 Player_actor_Set_Item_net_catch_request_table(Player* player, Game_Play* play, Actor* label, s8 type, const xyz_t* pos, f32 radius) {
    if (mPlib_get_player_actor_main_index(play) == 0x2B) {
        s32 count = player->netCatchRequestUseCount;
        if (count >= 0 && count < 8 && type >= 0 && type < 2 && pos != NULL && radius >= 0.0f) {
            player->netCatchLabelRequestTable[count] = label;
            player->netCatchTypeRequestTable[count] = type;
            player->netCatchPositionRequestTable[count] = *pos;
            player->netCatchRadiusRequestTable[count] = radius;
            player->netCatchRequestUseCount = count + 1;
            return TRUE;
        }
    }
    return FALSE;
}

s32 Player_actor_Set_Item_net_catch_request_force(Player* player, Game_Play* play, void* arg, s8 mode) {
    if (mPlib_get_player_actor_main_index(play) == 0x2B && player->netCatchLabelRequestForce == NULL) {
        player->netCatchLabelRequestForce = arg;
        player->netCatchTypeRequestForce = mode;
        return TRUE;
    }
    return FALSE;
}

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/actors/player_actor/m_player/func_808B5DA4_jp.s")

void Player_actor_DisappearShadow_fromAnimationFrame(Actor* actor, f32 startFrame, f32 endFrame) {
    Player* player = (Player*)actor;
    f32 frame = player->skeletonInfo0.frameControl.currentFrame;
    if (frame < startFrame) {
        return;
    }
    if (frame < endFrame) {
        f32 scale = 1.0f - ((frame - startFrame) - 1.0f) / ((endFrame - startFrame) - 1.0f);
        if (scale < 0.0f) {
            scale = 0.0f;
        } else if (scale > 1.0f) {
            scale = 1.0f;
        }
        actor->shape.shadowSizeRate = scale;
        actor->shape.shadowAlphaRate = scale;
    } else {
        actor->shape.shadowSizeRate = 0.0f;
        actor->shape.shadowAlphaRate = 0.0f;
        actor->shape.drawShadow = FALSE;
    }
}

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/actors/player_actor/m_player/func_808B5E8C_jp.s")

s32 func_808B5F6C_jp(Game_Play* play) {
    if (mPlib_get_player_actor_main_index(play) == 0x10) {
        return get_player_actor_withoutCheck(play)->mainIndexData.wade.dir;
    }
    return 0;
}

void Player_actor_BGcheck_common_type1(Actor* actor) {
    extern void func_808B4660_jp(Actor*);

    mCoBG_BgCheckControll(NULL, actor, 18.0f, 0.0f, 1, 0, 1);
    func_808B4660_jp(actor);
}

void Player_actor_BGcheck_common_type2(Actor* actor) {
    mCoBG_BgCheckControll(NULL, actor, 18.0f, 0.0f, 1, 0, 1);
}

void Player_actor_BGcheck_common_type3(Actor* actor) {
    extern void func_800768C8_jp(xyz_t*, Actor*, f32, f32, s32);

    func_800768C8_jp(NULL, actor, 18.0f, 0.0f, 0);
}

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/actors/player_actor/m_player/func_808B606C_jp.s")

void Player_actor_Reset_force_position_angle(Player* player) {
    player->forcePositionAngleFlag = 0;
}

enum {
    PLAYER_FORCE_POS_X = 2,
    PLAYER_FORCE_POS_Y = 4,
    PLAYER_FORCE_POS_Z = 8,
    PLAYER_FORCE_ROT_X = 0x10,
    PLAYER_FORCE_ROT_Y = 0x20,
    PLAYER_FORCE_ROT_Z = 0x40,
};

u8 Player_actor_Get_force_position_angle(Game_Play* play, xyz_t* position, s_xyz* angle) {
    Player* player = get_player_actor_withoutCheck(play);
    u8 flags = player->forcePositionAngleFlag;
    if (flags != 0) {
        if (position != NULL) {
            if (flags & PLAYER_FORCE_POS_X) {
                position->x = player->forcePosition.x;
            }
            if (flags & PLAYER_FORCE_POS_Y) {
                position->y = player->forcePosition.y;
            }
            if (flags & PLAYER_FORCE_POS_Z) {
                position->z = player->forcePosition.z;
            }
        }
        if (angle != NULL) {
            if (flags & PLAYER_FORCE_ROT_X) {
                angle->x = player->forceAngle.x;
            }
            if (flags & PLAYER_FORCE_ROT_Y) {
                angle->y = player->forceAngle.y;
            }
            if (flags & PLAYER_FORCE_ROT_Z) {
                angle->z = player->forceAngle.z;
            }
        }
    }
    return flags;
}

void Player_actor_Reinput_force_position_angle(Actor* actor, Game* game) {
    Player_actor_Get_force_position_angle((Game_Play*)game, &actor->world.pos, &actor->world.rot);
    Player_actor_Get_force_position_angle((Game_Play*)game, NULL, &actor->shape.rot);
    Player_actor_Reset_force_position_angle((Player*)actor);
}

s32 Player_actor_Get_DemoOrder(void) {
    return mDemo_Get_OrderValue(0, 1);
}

void Player_actor_Set_DemoOrder(u16 value) {
    mDemo_Set_OrderValue(0, 1, value);
}

void Player_actor_Get_DemoPosition(xyz_t* pos) {
    f32 x = (s16)mDemo_Get_OrderValue(0, 2);
    f32 y = (s16)mDemo_Get_OrderValue(0, 3);
    f32 z = (s16)mDemo_Get_OrderValue(0, 4);

    pos->x = x;
    pos->y = y;
    pos->z = z;
}

s32 Player_actor_Get_DemoChangeAngleY(void) {
    return mDemo_Get_OrderValue(0, 5);
}

void Player_actor_Set_DemoChangeAngleY(u16 value) {
    mDemo_Set_OrderValue(0, 5, value);
}

s16 Player_actor_Get_DemoAngleY(void) {
    return (s16)mDemo_Get_OrderValue(0, 6);
}

s32 Player_actor_CheckScene_AbleOutItem(s32 scene) {
    if (scene < 0 || scene >= 35) {
        return FALSE;
    }
    return D_808DE548_jp[scene];
}

s32 func_808B63B4_jp(s32 index) {
    extern s8 D_808DE56C_jp[];
    s32 valid = index >= 0;
    if (valid) {
        valid = index < 105;
    }

    if (!valid) {
        return 0;
    }
    return D_808DE56C_jp[index];
}

s32 func_808B63EC_jp(s32 index) {
    extern s8 D_808DE5D8_jp[];
    s32 valid = index >= 0;
    if (valid) {
        valid = index < 105;
    }

    if (!valid) {
        return 0;
    }
    return D_808DE5D8_jp[index];
}

s32 func_808B6424_jp(s32 index) {
    extern s8 D_808DE644_jp[];
    s32 valid = index >= 0;
    if (valid) {
        valid = index < 105;
    }

    if (valid) {
        return D_808DE644_jp[index];
    }
    return 0;
}

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/actors/player_actor/m_player/func_808B6458_jp.s")

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/actors/player_actor/m_player/func_808B7CDC_jp.s")

s32 func_808B7DD8_jp(Game* game, s32 priority) {
    extern s32 func_808DC85C_jp(Game* game, s32 priority);

    if (Player_actor_CheckController_forUmbrella(game)) {
        Player* player = get_player_actor_withoutCheck((Game_Play*)game);

        switch (player->nowMainIndex) {
            case 8:
            case 9:
            case 10: {
                f32 speed = player->skeletonInfo0.frameControl.speed;

                if (speed >= 1.0f) {
                    return FALSE;
                }
                break;
            }
        }

        return func_808DC85C_jp(game, priority);
    }

    return FALSE;
}

void func_808B7E6C_jp(Actor* actor, Game* game) {
    extern s32 func_808B5844_jp(FrameControl* frameControl, f32 frame);
    Player* player = (Player*)actor;

    if (func_808B5844_jp(&player->skeletonInfo0.frameControl, 12.0f)) {
        common_data.clip.unk_090->unk_00(0x3E, actor->world.pos, 2, actor->shape.rot.y, game,
                                       0xFFFF, actor->colCheck.colResult.unk5, 1);
    }
}

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/actors/player_actor/m_player/func_808B7F10_jp.s")

void Player_actor_Init_ScrollDemo_forWade(Actor* actor) {
    PlayerWadeDirectionView* player =
        (PlayerWadeDirectionView*)actor;

    s32 direction = player->direction;

    func_808C3BB8_jp(gamePT, direction, 2);
    func_800B314C_jp(gamePT);
}

void Player_actor_Init_ScrollDemo_forDemo_wade(Actor* actor) {
    PlayerWadeDirectionView* player =
        (PlayerWadeDirectionView*)actor;

    s32 direction = player->direction;

    func_808D6D3C_jp(gamePT, direction, 19);
    func_800B31B4_jp(gamePT);
}

void func_808B80D0_jp(Actor* actor) {
    extern s32 func_808C3FE0_jp(Game*, Actor*, xyz_t*, s32);
    extern void func_800B321C_jp(Game*);
    Player* player = (Player*)actor;

    func_808C3FE0_jp(gamePT, player->demoTargetActor, &player->demoTargetPosition, 2);
    func_800B321C_jp(gamePT);
}

/* GameCube Player_actor_Set_ScrollDemo_forWade; original N64 linker symbol retained. */
s32 func_808B8114_jp(Actor* actor, Game* game, s32 npcCheckFlag) {
    extern s32 func_800B21E0_jp(void);
    xyz_t* pos = &actor->world.pos;
    s16 angle = actor->shape.rot.y;
    s32 direction = func_808B400C_jp(
        game, pos, angle, 0.65f, 0x1C71, npcCheckFlag);

    if (direction != 0) {
        Player* player = (Player*)actor;

        if (func_800B21E0_jp() == FALSE) {
            ((PlayerWadeDirectionView*)actor)->direction = direction;
            mDemo_Request(1, actor, Player_actor_Init_ScrollDemo_forWade);
            return TRUE;
        }

        player->unk_11AC = player->unk_11B4;
        player->unk_11B0 = TRUE;
    }

    return FALSE;
}


s32 func_808B81B4_jp(Actor* actor) {
    PlayerWadeDirectionView* player =
        (PlayerWadeDirectionView*)actor;
    s32 direction =
        Player_actor_CheckAbleMoveDemoWadeBlock(actor);

    if (direction != 0) {
        player->direction = direction;
        mDemo_Request(
            5, actor, Player_actor_Init_ScrollDemo_forDemo_wade);
        return TRUE;
    }

    return FALSE;
}

s32 func_808B8204_jp(Actor* actor, Actor* target, xyz_t* position) {
    extern s32 func_800B21E0_jp(void);
    Player* player = (Player*)actor;

    if (!func_800B21E0_jp()) {
        player->demoTargetActor = target;
        player->demoTargetPosition = *position;
        mDemo_Request(1, actor, func_808B80D0_jp);
        return TRUE;
    }

    player->unk_11AC = player->unk_11B4;
    player->unk_11B0 = TRUE;
    return FALSE;
}

/* Typed draw and wash-action fields shared by player effects. */
typedef struct Player_MainWashCar {
    s32 animationIndex;
    s32 changeAnimation;
    s32 counter;
    xyz_t returnPosition;
    s16 returnAngle;
    u8 unk_1A[2];
    Actor* controlActor;
    s32 returnOrder;
    s32 effectFlag;
} Player_MainWashCar;

typedef struct Player_RequestWashCar {
    xyz_t carPosition;
    xyz_t originalPosition;
    s16 originalAngle;
    Actor* parentActor;
} Player_RequestWashCar;

typedef struct PlayerDrawWashView {
    /* 0x0000 */ Actor actor;
    /* 0x0174 */ SkeletonInfoR skeletonInfo0;
    /* 0x01E4 */ u8 unk_01E4[0xD10 - 0x1E4];
    /* 0x0D10 */ Player_MainWashCar washCar;
    /* 0x0D38 */ u8 unk_0D38[0x20];
    /* 0x0D58 */ Player_RequestWashCar requestWashCar;
    /* 0x0D78 */ u8 unk_0D78[0x1024 - 0xD78];
    /* 0x1024 */ xyz_t headPosition;
    /* 0x1030 */ xyz_t feelPosition;
    /* 0x103C */ xyz_t rightHandPosition;
    /* 0x1048 */ xyz_t leftHandPosition;
    /* 0x1054 */ MtxF rightHandMatrix;
    /* 0x1094 */ MtxF leftHandMatrix;
    /* 0x10D4 */ xyz_t rightFootPosition;
    /* 0x10E0 */ xyz_t leftFootPosition;
    /* 0x10EC */ s_xyz rightFootAngle;
    /* 0x10F2 */ s_xyz leftFootAngle;
    /* 0x10F8 */ s32 drawEffectIndex;
    /* 0x10FC */ u8 unk_10FC[0x1C];
    /* 0x1118 */ s32 itemMatrixSet;
    /* 0x111C */ u8 unk_111C[0x1A];
    /* 0x1136 */ s_xyz headAngle;
} PlayerDrawWashView;

extern s8 D_808DE6F0_jp[];

void Player_actor_SetFootMark_for_settle_main(
    Actor* actor, Game* game) {
    Player* player = (Player*)actor;
    PlayerDrawWashView* draw = (PlayerDrawWashView*)actor;
    s32 index = player->nowMainIndex;

    if ((index >= 0 && index < 105) != FALSE &&
        D_808DE6F0_jp[index] != 0) {
        common_data.clip.unk_090->unk_00(
            0x2C, draw->leftFootPosition, 2,
            draw->leftFootAngle.y, game, 0xFFFF,
            actor->colCheck.colResult.unk5, 0);

        common_data.clip.unk_090->unk_00(
            0x2C, draw->rightFootPosition, 2,
            draw->rightFootAngle.y, game, 0xFFFF,
            actor->colCheck.colResult.unk5, 0);
    }
}

extern s32 func_808BD668_jp(s32);
extern s32 func_808BD690_jp(s32);

void func_808B83B4_jp(Actor* actor, s32 animIndex,
                     s32 itemAnimIndex, f32 itemSpeed,
                     f32 morphSpeed, f32 startFrame,
                     s32* animIndexOut, s32* partTableIndexOut) {
    Player* player = (Player*)actor;
    s32 itemKind =
        Player_actor_Get_ItemKind(actor, player->requestedMainIndex);

    func_808BDDB4_jp(player, itemKind, itemAnimIndex,
                     itemSpeed, morphSpeed, startFrame, TRUE);

    if (itemKind >= 0) {
        *animIndexOut = func_808BD668_jp(itemKind);
    } else {
        *animIndexOut = animIndex;
    }

    player->unk_0CFC = func_808BD690_jp(itemKind);
    player->itemKind = itemKind;
    *partTableIndexOut = func_808B5B38_jp(*animIndexOut);
}


void func_808B846C_jp(Actor* actor, s32 animIndex, f32 morphSpeed, s32* animIndexOut, s32* partTableIndexOut) {
    extern s32 mPlib_Get_BasicItemAnimeIndex_fromItemKind(s32 itemKind);
    extern void func_808B83B4_jp(Actor* actor, s32 animIndex, s32 itemAnimIndex, f32 itemSpeed,
                               f32 morphSpeed, f32 startFrame, s32* animIndexOut, s32* partTableIndexOut);
    Player* player = (Player*)actor;
    s32 itemKind = Player_actor_Get_ItemKind(actor, player->requestedMainIndex);
    s32 itemAnimIndex = mPlib_Get_BasicItemAnimeIndex_fromItemKind(itemKind);
    func_808B83B4_jp(actor, animIndex, itemAnimIndex, 1.0f, morphSpeed, -1.0f, animIndexOut, partTableIndexOut);
}

/* GameCube Player_actor_SetupItem_Base2. */
extern s32 func_808BDF6C_jp(s32 kind, s32 anim);
extern void func_808BDDB4_jp(Player*, s32, s32, f32, f32, f32, s32);

void func_808B84DC_jp(Actor* actor, s32 itemKind, s32 animIndex,
                      s32 itemMainIndex, f32 morphSpeed,
                      f32 startFrame, s32 mode) {
    Player* player = (Player*)actor;
    s32 requestedKind =
        Player_actor_Get_ItemKind(actor, player->requestedMainIndex);

    if (itemKind == requestedKind &&
        func_808BDF6C_jp(itemKind, animIndex) != FALSE) {
        func_808BDDB4_jp(player, itemKind, animIndex, 1.0f,
                         morphSpeed, startFrame, mode);
        player->unk_0CFC = itemMainIndex;
        player->itemKind = itemKind;
    }
}


void func_808B856C_jp(Actor* actor, s32 animIndex, f32 rodSpeed, f32 morphSpeed, s32* animIndexOut,
                      s32* partTableIndexOut) {
    extern s32 mPlib_Get_BasicItemAnimeIndex_fromItemKind(s32 itemKind);
    extern void func_808B83B4_jp(Actor* actor, s32 animIndex, s32 itemAnimIndex, f32 itemSpeed,
                               f32 morphSpeed, f32 startFrame, s32* animIndexOut, s32* partTableIndexOut);
    Player* player = (Player*)actor;
    s32 itemKind = Player_actor_Get_ItemKind(actor, player->requestedMainIndex);

    if (itemKind != Player_ITEM_KIND_ROD) {
        s32 itemAnimIndex = mPlib_Get_BasicItemAnimeIndex_fromItemKind(itemKind);

        func_808B83B4_jp(actor, animIndex, itemAnimIndex, 1.0f, morphSpeed, -1.0f,
                         animIndexOut, partTableIndexOut);
    } else {
        func_808B83B4_jp(actor, animIndex, 11, rodSpeed, morphSpeed, -1.0f,
                         animIndexOut, partTableIndexOut);
    }
}

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/actors/player_actor/m_player/func_808B8628_jp.s")

void func_808B8730_jp(Player* player, xyz_t* pos) {
    extern void func_808B8628_jp(Player*, xyz_t*);

    if (player->unk_0F44) {
        *pos = player->unk_0F38;
    } else {
        func_808B8628_jp(player, pos);
    }
}

s32 func_808B8778_jp(s32 index) {
    extern s8 D_808DE75C_jp[];
    extern s32 func_800B3A74_jp(void);

    if (func_800B3A74_jp()) {
        s32 valid = index >= 0;

        if (valid) {
            valid = index < 105;
        }

        if (valid) {
            return D_808DE75C_jp[index];
        }
    }
    return FALSE;
}

s32 func_808B87C8_jp(s32 index) {
    extern s8 D_808DE7C8_jp[];

    s32 valid = index >= 0;

    if (valid) {
        valid = index < 105;
    }

    if (valid) {
        return D_808DE7C8_jp[index];
    }
    return FALSE;
}

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/actors/player_actor/m_player/func_808B87FC_jp.s")

s32 func_808B8874_jp(Game* game, s32 requestMainIndex, s32 priority) {
    extern s32 func_808B8778_jp(s32 requestMainIndex);
    extern s32 func_808B87FC_jp(s32 requestMainIndex);
    extern s32 func_808B3308_jp(Game* game, s32 priority);

    if (func_808B8778_jp(requestMainIndex) == FALSE &&
        func_808B87FC_jp(requestMainIndex) == FALSE && func_808B3308_jp(game, priority) > 0) {
        return TRUE;
    }

    return FALSE;
}

s32 Player_actor_cancel_request_change_proc_index(Actor* actor) {
    Player* player = (Player*)actor;
    if (player->requestedMainIndexChanged && func_808B8778_jp(player->requestedMainIndex)) {
        player->requestedMainIndexPriority = -1;
        player->requestedMainIndexChanged = FALSE;
        return TRUE;
    }
    return FALSE;
}

extern s32 func_800B4038_jp(Game*, xyz_t*, u16*, Actor**);

s32 func_808B8928_jp(Game* game, xyz_t* pos, u16* item, Actor** actor) {
    return func_800B4038_jp(game, pos, item, actor);
}

typedef struct PlayerStoneClipView {
    u8 unk_00[0x2C];
    s32 (*tenCoinEntryEx)(xyz_t*, s16);
} PlayerStoneClipView;

s32 func_808B8948_jp(Actor* actor, xyz_t* target) {
    u16* fg = mFI_GetUnitFG(*target);

    if (fg != NULL &&
        (((*fg >= 0x6A && *fg < 0x6F) || *fg == 0x6F) != FALSE) &&
        common_data.clip.unk_074 != NULL &&
        ((PlayerStoneClipView*)common_data.clip.unk_074)
            ->tenCoinEntryEx != NULL) {
        ((PlayerStoneClipView*)common_data.clip.unk_074)
            ->tenCoinEntryEx(target, actor->shape.rot.y);
        return TRUE;
    }

    return FALSE;
}

extern s32 func_808B8928_jp(Game*, xyz_t*, u16*, Actor**);
extern s32 func_808D01D0_jp(Game*, const xyz_t*, u16, s32);
extern s32 func_808D0AE4_jp(Game*, const xyz_t*, s32);
extern s32 func_808D12F0_jp(Game*, const xyz_t*, u16, Actor*, s32);
extern s32 func_808D21A8_jp(Game*, s32);
extern s32 func_808D2B7C_jp(Game*, const xyz_t*, u16, s32);

#define Player_actor_CheckAndRequest_main_scoop_all func_808B89F8_jp

s32 Player_actor_CheckAndRequest_main_scoop_all(Game* game, s32 priority) {
    if (Player_actor_CheckController_forScoop(game)) {
        xyz_t target;
        u16 item;
        s32 request;
        Actor* reflectActor;
        request = func_808B8928_jp(game, &target, &item,
                                       &reflectActor);

        if (request == 57) {
            if (func_808D01D0_jp(game, &target, item, priority)) {
                return TRUE;
            }
        } else if (request == 58) {
            if (func_808D0AE4_jp(game, &target, priority)) {
                return TRUE;
            }
        } else if (request == 59) {
            if (func_808D12F0_jp(game, &target, item,
                                 reflectActor, priority)) {
                return TRUE;
            }
        } else if (request == 60) {
            if (func_808D21A8_jp(game, priority)) {
                return TRUE;
            }
        } else if (request == 61) {
            if (func_808D2B7C_jp(game, &target, item, priority)) {
                return TRUE;
            }
        }
    }

    return FALSE;
}

// clang-format off
void Player_actor_cancel_request_change_proc_index_by_A_btn(Actor* actor) {
    extern s8 D_808DE834_jp[];
    Player* player = (Player*)actor;
    if (player->unk_12BC) {
        s32 index = player->requestedMainIndex;
        s32 valid = index >= 0;
        if (valid) {
            valid = index < 105;
        }
        if (valid && D_808DE834_jp[index]) {
            player->requestedMainIndexPriority = -1;
            player->requestedMainIndexChanged = FALSE;
        }
        player->unk_12BC = FALSE;
    }
}
// clang-format on

u32 func_808B8B54_jp(Player* player) {
    switch (player->nowMainIndex) {
        case 0x2B:
        case 0x2C:
        case 0x2E:
        case 0x2F:
            return player->netCatchLabel;
    }
    return 0;
}

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/actors/player_actor/m_player/func_808B8B90_jp.s")

s32 func_808B8C04_jp(Player* player, xyz_t* pos) {
    if (player->changedMainIndex) {
        switch (player->nowMainIndex) {
            case 0x2C:
            case 0x2D:
                if (pos != NULL) {
                    *pos = player->netPos;
                }
                return TRUE;
        }
    }
    return FALSE;
}

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/actors/player_actor/m_player/func_808B8C5C_jp.s")

s32 func_808B8CF4_jp(Actor* actor, const xyz_t* checkPos) {
    extern s32 func_808B8C5C_jp(Actor* actor, xyz_t* axePos);
    xyz_t targetPos;

    if (func_808B8C5C_jp(actor, &targetPos)) {
        s32 checkBlockX;
        s32 checkBlockZ;
        s32 targetBlockX;
        s32 targetBlockZ;

        if (mFI_Wpos2BlockNum(&checkBlockX, &checkBlockZ, *checkPos) == FALSE) {
            return FALSE;
        }
        if (mFI_Wpos2BlockNum(&targetBlockX, &targetBlockZ, targetPos) == FALSE) {
            return FALSE;
        }
        if (checkBlockX == targetBlockX && checkBlockZ == targetBlockZ) {
            return TRUE;
        }
    }
    return FALSE;
}

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/actors/player_actor/m_player/func_808B8DB8_jp.s")

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/actors/player_actor/m_player/func_808B8EA8_jp.s")

// clang-format off
void Player_actor_request_camera2_main_simple_fishing(Actor* actor, Game* game) {
    extern s32 func_800637C8_jp(Game_Play* play, const xyz_t* playerPos, const xyz_t* bobberPos, s32 priority);
    Player* player = (Player*)actor;
    Actor* ukiActor = player->fishingRodActor;
    Game_Play* play = (Game_Play*)game;

    if (ukiActor != NULL) {
        func_80060564_jp(play, 0);
        func_800637C8_jp(play, &actor->eye.pos, &ukiActor->world.pos, 5);
    }
}
// clang-format on

void Player_actor_request_camera2_main_simple_return(Actor* actor, Game* game) {
    extern s32 func_8006393C_jp(Game_Play*, const xyz_t*, s32);
    Game_Play* play = (Game_Play*)game;
    func_80060564_jp(play, 0);
    func_8006393C_jp(play, &actor->eye.pos, 5);
}

void Player_actor_request_camera2_main_normal(Game* game) {
    Game_Play* play = (Game_Play*)game;
    func_80060564_jp(play, 0);
    Camera2_request_main_normal(play, 0, 5);
}

void Player_actor_request_camera2_change_priority(Game* game) {
    func_80060564_jp((Game_Play*)game, 0);
}

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/actors/player_actor/m_player/func_808B9028_jp.s")

void func_808B90C8_jp(Actor* actor, Game* game) {
    Player* player = (Player*)actor;

    if (player->itemKind == 0) {
        common_data.clip.unk_090->unk_00(
            0x57, actor->world.pos, 2, actor->shape.rot.y,
            game, 0xFFFF, 1, 0);
    } else if (player->itemKind == 0x23) {
        common_data.clip.unk_090->unk_00(
            0x57, actor->world.pos, 2, actor->shape.rot.y,
            game, 0xFFFF, 2, 0);
    }
}

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/actors/player_actor/m_player/func_808B91CC_jp.s")

s32 func_808B9248_jp(u16 item) {
    if (((item & 0xF00) >> 8) == 2 && ((item & 0xF000) >> 12) == 3) {
        return TRUE;
    }
    return FALSE;
}

s32 func_808B9288_jp(f32 curFrame, f32 speed, f32 endFrame, s32 animIdx, const s16* const* dataTable,
                     const u8* lenTable) {
    extern s32 func_808B56C4_jp(f32 curFrame, f32 frameSpeed, f32 endFrame, f32 targetFrame);

    if (animIdx >= 0 && animIdx < 130) {
        const s16* data = dataTable[animIdx];

        if (data != NULL) {
            const s32 len = lenTable[animIdx];
            s32 i;

            for (i = 0; i < len; i++) {
                const f32 frame = *data;

                if (frame < 0.0f) {
                    return FALSE;
                }

                if (func_808B56C4_jp(curFrame, speed, endFrame, frame)) {
                    return TRUE;
                }

                data++;
            }
        }
    }

    return FALSE;
}

s32 Player_actor_Check_RightFootMark_AnimeFrame_fromAnimeIndex(
    f32 currentFrame, f32 speed, f32 endFrame, s32 animIndex) {
    return func_808B9288_jp(
        currentFrame, speed, endFrame, animIndex,
        D_808DEAC0_jp, D_808DECC8_jp);
}

s32 Player_actor_Check_LeftFootMark_AnimeFrame_fromAnimeIndex(
    f32 currentFrame, f32 speed, f32 endFrame, s32 animIndex) {
    return func_808B9288_jp(
        currentFrame, speed, endFrame, animIndex,
        D_808DEF6C_jp, D_808DF174_jp);
}

s32 func_808B93F4_jp(Actor* actor, Game* game,
                     s32 disableEffect) {
    Player* player = (Player*)actor;
    FrameControl* frame = &player->skeletonInfo0.frameControl;
    PlayerDrawWashView* draw = (PlayerDrawWashView*)actor;
    f32 current = frame->currentFrame;
    f32 speed = frame->speed;
    f32 end = frame->end;
    s32 index = player->unk_0DAC;
    s32 result = FALSE;

    if (Player_actor_Check_RightFootMark_AnimeFrame_fromAnimeIndex(
            current, speed, end, index)) {
        if (!disableEffect) {
            common_data.clip.unk_090->unk_00(
                0x2C, draw->rightFootPosition, 2,
                draw->rightFootAngle.y, game, 0xFFFF,
                actor->colCheck.colResult.unk5, 0);
        }
        result = TRUE;
    }

    if (Player_actor_Check_LeftFootMark_AnimeFrame_fromAnimeIndex(
            current, speed, end, index)) {
        result = TRUE;
        if (!disableEffect) {
            common_data.clip.unk_090->unk_00(
                0x2C, draw->leftFootPosition, 2,
                draw->leftFootAngle.y, game, 0xFFFF,
                actor->colCheck.colResult.unk5, 0);
        }
    }

    return result;
}

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/actors/player_actor/m_player/func_808B9568_jp.s")

void func_808B9594_jp(Actor* actor, Game* game, s32 disableEffect, s32 disableSound) {
    extern s32 func_808B93F4_jp(Actor* actor, Game* game, s32 disableEffect);
    extern s32 func_808B9568_jp(Actor* actor);
    extern void Player_actor_sound_FootStep2(Actor* actor);
    s32 footprintResult = func_808B93F4_jp(actor, game, disableEffect);

    if (disableSound == FALSE && func_808B9568_jp(actor) && footprintResult) {
        Player_actor_sound_FootStep2(actor);
    }
}

void func_808B95EC_jp(Actor* actor, Game* game, s32 disableEffect, u16 type) {
    extern s32 func_808B93F4_jp(Actor* actor, Game* game, s32 disableEffect);
    extern s32 func_808B9568_jp(Actor* actor);
    extern void Player_actor_sound_FootStep1(Actor* actor, u16 id);

    if (func_808B93F4_jp(actor, game, disableEffect) && func_808B9568_jp(actor)) {
        Player_actor_sound_FootStep1(actor, type);
    }
}

s32 func_808B9634_jp(Game* game) {
    if (mPlib_get_player_actor_main_index((Game_Play*)game) == 0x54) {
        Player* player = get_player_actor_withoutCheck((Game_Play*)game);

        f32 currentFrame = player->skeletonInfo0.frameControl.currentFrame;

        if (currentFrame >= 9.0f) {
            return TRUE;
        }
    }
    return FALSE;
}

void func_808B9698_jp(Player* player, s32 index) {
    if (func_808B6424_jp(index) == 0) {
        player->unk_0E64 = 0;
    }
}

void func_808B96C8_jp(Player* player, s32 index) {
    if (func_808B6424_jp(index) == 0) {
        player->ableHandAllItemInDemo = 0;
    }
}

#define mCoBG_UtNum2UtCenterY_Keep func_80072530_jp
extern f32 mCoBG_UtNum2UtCenterY_Keep(s32, s32);

#define Player_actor_Set_EffectBgTree func_808B96F8_jp

void Player_actor_Set_EffectBgTree(Game_Play* play, u16 item, s16 effectType, s32 utX, s32 utZ) {
    xyz_t pos;

    if (mFI_UtNum2CenterWpos(&pos, utX, utZ)) {
        s16 variant;
        pos.y = mCoBG_UtNum2UtCenterY_Keep(utX, utZ);

        if ((item == 0x60) != FALSE) {
            variant = 3;
        } else if ((item == TREE_S0 ||
                   item == TREE_APPLE_S0 ||
                   item == TREE_ORANGE_S0 ||
                   item == TREE_PEACH_S0 ||
                   item == TREE_PEAR_S0 ||
                   item == TREE_CHERRY_S0 ||
                   item == TREE_1000BELLS_S0 ||
                   item == TREE_10000BELLS_S0 ||
                   item == TREE_30000BELLS_S0 ||
                   item == TREE_1000BELLS_S0 ||
                   item == TREE_10000BELLS_S0 ||
                   item == TREE_30000BELLS_S0 ||
                   item == TREE_100BELLS_S0) != FALSE) {
            variant = -1;
        } else if ((item == TREE_S1 ||
                   item == TREE_APPLE_S1 ||
                   item == TREE_ORANGE_S1 ||
                   item == TREE_PEACH_S1 ||
                   item == TREE_PEAR_S1 ||
                   item == TREE_CHERRY_S1 ||
                   item == TREE_1000BELLS_S1 ||
                   item == TREE_10000BELLS_S1 ||
                   item == TREE_30000BELLS_S1 ||
                   item == TREE_1000BELLS_S1 ||
                   item == TREE_10000BELLS_S1 ||
                   item == TREE_30000BELLS_S1 ||
                   item == TREE_100BELLS_S1) != FALSE) {
            variant = 0;
        } else if ((item == TREE_S2 ||
                   item == TREE_APPLE_S2 ||
                   item == TREE_ORANGE_S2 ||
                   item == TREE_PEACH_S2 ||
                   item == TREE_PEAR_S2 ||
                   item == TREE_CHERRY_S2 ||
                   item == TREE_1000BELLS_S2 ||
                   item == TREE_10000BELLS_S2 ||
                   item == TREE_30000BELLS_S2 ||
                   item == TREE_1000BELLS_S2 ||
                   item == TREE_10000BELLS_S2 ||
                   item == TREE_30000BELLS_S2 ||
                   item == TREE_100BELLS_S2) != FALSE) {
            variant = 1;
        } else {
            variant = 2;
        }

        if (common_data.clip.make_effect_bg_proc != NULL) {
            common_data.clip.make_effect_bg_proc(play, effectType, variant, &pos);
        }
    }
}


#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/actors/player_actor/m_player/func_808B996C_jp.s")

u16 func_808BA0B0_jp(Actor* actor, s32* utX, s32* utZ, xyz_t* pos) {
    extern u16 func_808B996C_jp(Actor* actor, xyz_t* pos);
    u16 item = func_808B996C_jp(actor, pos);

    if (item != EMPTY_NO && mFI_Wpos2UtNum(utX, utZ, *pos)) {
        return item;
    }

    *utX = -1;
    *utZ = -1;
    return EMPTY_NO;
}

/* GameCube Player_actor_Check_able_shake_tree_table. */
s32 func_808BA13C_jp(Actor* actor, s32 treeUtX, s32 treeUtZ,
                      s32 littleFlag, f32 time) {
    if (treeUtX < 0 || treeUtZ < 0) {
        return FALSE;
    } else {
        Player* player = (Player*)actor;
        f32* timer = (f32*)((u8*)player + 0x1150);
        s32* utX = (s32*)((u8*)player + 0x115C);
        s32* utZ = (s32*)((u8*)player + 0x1168);
        s32 i;

        for (i = 0; i < 3; i++) {
            if (treeUtX == *utX && treeUtZ == *utZ) {
                if (littleFlag != FALSE) {
                    return FALSE;
                }

                if (*timer > time) {
                    return FALSE;
                }
            }

            timer++;
            utX++;
            utZ++;
        }
    }

    return TRUE;
}


#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/actors/player_actor/m_player/func_808BA1DC_jp.s")

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/actors/player_actor/m_player/Player_actor_check_little_shake_tree.s")

void Player_actor_check_shake_tree_timer(Actor* actor) {
    Player* player = (Player*)actor;
    f32* timer = (f32*)((u8*)player + 0x1150);
    s32 i;
    for (i = 0; i < 3; i++, timer++) {
        if (*timer > 0.0f) {
            *timer -= 1.0f;
            if (*timer < 0.0f) {
                *timer = 0.0f;
            }
        }
    }
}

extern u16 func_808B996C_jp(Actor*, xyz_t*);
extern s32 func_808D8AD0_jp(Game*, const xyz_t*, u16,
                            s32, s32, s32);

#define Player_actor_CheckAndRequest_main_shake_tree_all func_808BA7BC_jp
s32 Player_actor_CheckAndRequest_main_shake_tree_all(Game* game) {
    if (Player_actor_CheckController_forShake_tree(game)) {
        Actor* actor =
            (Actor*)get_player_actor_withoutCheck((Game_Play*)game);
        xyz_t pos;
        u16 item;

        item = func_808B996C_jp(actor, &pos);
        if (item != 0) {
            s32 utX;
            s32 utZ;

            if (mFI_Wpos2UtNum(&utX, &utZ, pos) &&
                func_808BA13C_jp(actor, utX, utZ, FALSE, 8.0f)) {
                return func_808D8AD0_jp(game, &pos, item,
                                       utX, utZ, 5);
            }
        }
    }

    return FALSE;
}

/* GameCube Player_actor_Get_tree_shaken_table_index. */
s32 func_808BA88C_jp(Actor* actor, const xyz_t* pos) {
    s32 treeUtX;
    s32 treeUtZ;

    if (mFI_Wpos2UtNum(&treeUtX, &treeUtZ, *pos)) {
        Player* player = (Player*)actor;
        f32* timer = (f32*)((u8*)player + 0x1150);
        s32* utX = (s32*)((u8*)player + 0x115C);
        s32* utZ = (s32*)((u8*)player + 0x1168);
        s32 i;

        for (i = 0; i < 3; i++) {
            if (*timer > 0.0f &&
                treeUtX == *utX && treeUtZ == *utZ) {
                return i;
            }

            timer++;
            utX++;
            utZ++;
        }
    }

    return -1;
}


typedef struct PlayerPitfallView {
    u8 unk_0000[0x1180];
    xyz_t pitfallPos;
    s32 pitfallFlag;
} PlayerPitfallView;
typedef char PlayerPitfallPos_offset[(offsetof(PlayerPitfallView, pitfallPos) == 0x1180) ? 1 : -1];
typedef char PlayerPitfallFlag_offset[(offsetof(PlayerPitfallView, pitfallFlag) == 0x118C) ? 1 : -1];

typedef struct PlayerPitfallClipView {
    u8 unk_00[0x1C];
    s32 (*pitFallStop)(u16, s32, s32, u16);
} PlayerPitfallClipView;

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/actors/player_actor/m_player/func_808BA94C_jp.s")

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/actors/player_actor/m_player/func_808BAA18_jp.s")

s32 func_808BAAE4_jp(Actor* actor, const xyz_t* pos) {
    extern s32 func_808BA94C_jp(Actor* actor, const xyz_t* pos);
    extern s32 func_808BAA18_jp(Actor* actor, const xyz_t* pos);

    if (func_808BA94C_jp(actor, pos) || func_808BAA18_jp(actor, pos)) {
        return TRUE;
    }

    return FALSE;
}

/* GameCube Player_actor_reset_pitfall; native N64 parameters retained. */
void func_808BAB34_jp(Actor* actor) {
    PlayerPitfallView* player = (PlayerPitfallView*)actor;

    if (player->pitfallFlag) {
        if (common_data.clip.unk_074 != NULL &&
            ((PlayerPitfallClipView*)common_data.clip.unk_074)
                ->pitFallStop != NULL) {
            xyz_t* pos = &player->pitfallPos;
            u16* fg = mFI_GetUnitFG(*pos);

            if (fg != NULL) {
                u16 item = *fg;

                if (item >= 0x43 && item < 0x5C) {
                    s32 utX;
                    s32 utZ;

                    if (mFI_Wpos2UtNum(&utX, &utZ, *pos)) {
                        ((PlayerPitfallClipView*)
                            common_data.clip.unk_074)
                            ->pitFallStop(item, utX, utZ, 0);
                    }
                }
            }
        }

        player->pitfallFlag = FALSE;
    }
}

void Player_actor_check_pitfall(Actor* actor, Game* game) {
    extern s8 D_808DF2BC_jp[];
    extern f32 func_800DADE8_jp(f32, f32, f32, f32);
    extern s32 func_808D99E4_jp(Game*, const xyz_t*, s32);
    Player* player = (Player*)actor;

    func_808BAB34_jp(actor);

    if (common_data.clip.unk_074 != NULL &&
        ((NativeSeasonClip*)common_data.clip.unk_074)->pitFall != NULL) {
        s32 mainIndex = player->nowMainIndex;

        if ((mainIndex >= 0 && mainIndex < 0x69) != FALSE) {
            if (D_808DF2BC_jp[mainIndex] != FALSE) {
                xyz_t* playerPos = &actor->world.pos;
                xyz_t pitPos;

                if (mFI_Wpos2UtCenterWpos(&pitPos, *playerPos)) {
                    f32 dist = func_800DADE8_jp(
                        pitPos.x, pitPos.y,
                        playerPos->x, playerPos->y);

                    if (dist <= 361.0f) {
                        u16* fg = mFI_GetUnitFG(pitPos);

                        if (fg != NULL) {
                            u16 item = *fg;

                            if (item >= 0x2A && item < 0x43) {
                                pitPos.y =
                                    mCoBG_GetBgY_OnlyCenter_FromWpos2(
                                        pitPos, 0.0f);

                                if (func_808D99E4_jp(game, &pitPos, 26)) {
                                    s32 utX;
                                    s32 utZ;

                                    if (mFI_Wpos2UtNum(&utX, &utZ, pitPos)) {
                                        ((NativeSeasonClip*)
                                            common_data.clip.unk_074)
                                            ->pitFall(item, utX, utZ, 0);

                                        ((PlayerPitfallView*)actor)
                                            ->pitfallPos = pitPos;
                                        ((PlayerPitfallView*)actor)->pitfallFlag = TRUE;
                                    }
                                }
                            }
                        }
                    }
                }
            }
        }
    }
}


s32 func_808BADFC_jp(Actor* actor) {
    Player* player = (Player*)actor;

    s32 index = player->nowMainIndex;
    if (index == 0x5E) {
        if (player->mainIndexData.stungBeeTimer <= 81.0f) {
            return FALSE;
        }
    }
    return TRUE;
}

/* GameCube Player_actor_Check_BirthBee_common; original N64 linker symbol. */
s32 func_808BAE38_jp(Actor* actor, u16 item,
                     s32 treeUtX, s32 treeUtZ, s16* angleY) {
    if (common_data.clip.unk_074 != NULL && ((NativeSeasonClip*)common_data.clip.unk_074)->fruitDrop != NULL) {
        if (treeUtX >= 0 && treeUtZ >= 0) {
            if (item == 0x5E) {
                xyz_t dropPos;

                ((NativeSeasonClip*)common_data.clip.unk_074)->fruitDrop(item, treeUtX, treeUtZ, &dropPos);

                if (dropPos.x >= 0.0f && dropPos.z >= 0.0f) {
                    if (angleY != NULL) {
                        f32 dx = dropPos.x - actor->world.pos.x;
                        f32 dz = dropPos.z - actor->world.pos.z;

                        if (dx != 0.0f || dz != 0.0f) {
                            *angleY = atans_table(dz, dx);
                        } else {
                            *angleY = actor->shape.rot.y;
                        }
                    }

                    return TRUE;
                }
            }
        }
    }

    return FALSE;
}

void Player_actor_set_ripple(Actor* actor, Game* game) {
    Player* player = (Player*)actor;
    PlayerDrawWashView* draw = (PlayerDrawWashView*)actor;

    if (common_data.clip.unk_090 != NULL) {
        f32* timer = &player->rippleTimer;

        *timer += 1.0f;
        if (*timer >= 4.0f) {
            s16 attr = actor->colCheck.colResult.unk5;

            if (player->rippleFootIndex != 0) {
                common_data.clip.unk_090->unk_00(
                    0x61, draw->rightFootPosition, 2,
                    draw->rightFootAngle.y, game,
                    0xFFFF, attr, 0);

                player->rippleFootIndex = 0;
            } else {
                common_data.clip.unk_090->unk_00(
                    0x61, draw->leftFootPosition, 2,
                    draw->leftFootAngle.y, game,
                    0xFFFF, attr, 0);

                player->rippleFootIndex = 1;
            }

            *timer = 0.0f;
        }
    }
}

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/actors/player_actor/m_player/func_808BB098_jp.s")

/* GameCube Player_actor_CheckAndRequest_KnockDoor; original N64 linker symbol retained. */
s32 func_808BB158_jp(Actor* actor, Game* game, s32 mainIndex) {
    extern s32 func_808BB098_jp(Actor*);
    extern s32 func_808DBB90_jp(Game*, const xyz_t*, s16, s32);
    typedef struct {
        s16 angle;
        xyz_t pos;
        s32 type;
        void* label;
    } DoorRequest;
    Player* player = (Player*)actor;

    if (mainIndex == 16) {
        DoorRequest* request = (DoorRequest*)player->unk_0D58;
        Actor* door = request->label;

        if (door != NULL && func_808BB098_jp(door)) {
            if (func_808DBB90_jp(game, &request->pos,
                                  request->angle, 38)) {
                return 98;
            }
        }
    }

    return mainIndex;
}


#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/actors/player_actor/m_player/func_808BB1DC_jp.s")

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/actors/player_actor/m_player/func_808BB43C_jp.s")

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/actors/player_actor/m_player/func_808BB4D0_jp.s")

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/actors/player_actor/m_player/func_808BB520_jp.s")

s32 Player_actor_SetParam_for_push_snowball(Game* game, const xyz_t* pos,
                     s16 angleY, f32 animSpeed) {
    Player* player =
        get_player_actor_withoutCheck((Game_Play*)game);

    s32 mainIndex = player->nowMainIndex;

    if (mainIndex == 0x64) {
        Actor* actor = (Actor*)
            get_player_actor_withoutCheck((Game_Play*)gamePT);

        actor->world.pos = *pos;
        actor->shape.rot.y = angleY;
        actor->world.rot.y = actor->shape.rot.y;
        player->skeletonInfo0.frameControl.speed = animSpeed;
        player->skeletonInfo1.frameControl.speed = animSpeed;
        return TRUE;
    }

    return FALSE;
}

s32 Player_actor_GetSnowballPos_forWadeSnowball(Actor* actor, xyz_t* pos) {
    Player* player = (Player*)actor;

    s32 mainIndex = player->nowMainIndex;

    if (mainIndex == 0x66) {
        xyz_t* dist =
            &((Player_MainWadeSnowball*)
                &player->mainIndexData)->snowballDist;

        pos->x = actor->world.pos.x + dist->x;
        pos->y = actor->world.pos.y + dist->y;
        pos->z = actor->world.pos.z + dist->z;
    }

    return FALSE;
}

s32 Player_actor_CheckCondition_forWadeSnowball(Game* game, const xyz_t* pos,
                     s16 angleY) {
    return func_808B400C_jp(game, pos, angleY, 0.65f,
                            0x38E, mEv_CheckTitleDemo() <= 0);
}

void Player_actor_Culc_player_frame_counter(Actor* actor) {
    Player* player = (Player*)actor;

    player->unk_11B4++;
}

void Player_actor_Reset_excute_cancel_wade(Actor* actor) {
    extern s32 func_800B21E0_jp(void);
    Player* player = (Player*)actor;

    if (player->unk_11B0) {
        if (func_800B21E0_jp()) {
            s32 now = player->unk_11B4;
            s32 prev = player->unk_11AC;
            s32 delta = now - prev;
            s32 elapsed = delta;
            if (delta < 0) {
                elapsed = 0xFFFF - delta;
            }
            if (elapsed > 0) {
                player->unk_11B0 = FALSE;
            }
        } else {
            player->unk_11B0 = FALSE;
        }
    }
}

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/actors/player_actor/m_player/func_808BB724_jp.s")

void func_808BB904_jp(Actor* actor, xyz_t* pos, f32 dist) {
    s16 angleY = actor->shape.rot.y;
    f32 x = dist * sin_s(angleY);
    f32 z = dist * cos_s(angleY);

    *pos = actor->world.pos;
    pos->x += x;
    pos->z += z;
}

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/actors/player_actor/m_player/func_808BB98C_jp.s")

s32 func_808BBA0C_jp(const xyz_t* pos, f32 maxDistSq, f32 maxDistY, xyz_t* targetPos, xyz_t* itemPos) {
    extern void func_808BB98C_jp(xyz_t* itemPos, const xyz_t* centerPos);
    extern f32 func_800DADE8_jp(f32 x1, f32 z1, f32 x2, f32 z2);

    mFI_Wpos2UtCenterWpos(targetPos, *pos);
    if (common_data.unk_10001 != 0) {
        targetPos->y = mCoBG_GetBgY_OnlyCenter_FromWpos2(*targetPos, 0.0f);
    } else {
        targetPos->y = mCoBG_GetBgY_OnlyCenter_FromWpos2(*targetPos, -1.0f);
    }

    func_808BB98C_jp(itemPos, targetPos);
    targetPos->y = mCoBG_GetBgY_OnlyCenter_FromWpos2(*targetPos, 0.0f);
    if (func_800DADE8_jp(itemPos->x, itemPos->z, pos->x, pos->z) <= maxDistSq) {
        f32 dy = targetPos->y - pos->y;

        if (ABS(dy) <= maxDistY) {
            return TRUE;
        }
    }

    return FALSE;
}

u16* func_808BBB7C_jp(const xyz_t* pos, f32 maxDistSq, f32 maxDistY, xyz_t* targetPos, xyz_t* itemPos) {
    extern s32 func_8008C708_jp(xyz_t wpos);

    if (func_8008C708_jp(*pos) == FALSE) {
        u16* fg = mFI_GetUnitFG(*pos);

        if (fg != NULL) {
            if ((*fg >= 8 && *fg <= 10) != FALSE) {
                if (func_808BBA0C_jp(pos, maxDistSq, maxDistY, targetPos, itemPos)) {
                    return fg;
                }
            } else {
                s32 fieldType = common_data.unk_10001;

                switch (GET_NAME_ITEM_TYPE(*fg)) {
                    case 1:
                        if (fieldType != 0) {
                            break;
                        }
                        /* Fallthrough */
                    case 2:
                        if (func_808BBA0C_jp(pos, maxDistSq, maxDistY, targetPos, itemPos)) {
                            return fg;
                        }
                        break;
                    default:
                        break;
                }
            }
        }
    }

    return NULL;
}

u16* func_808BBCA8_jp(Actor* actor, xyz_t* targetPos, xyz_t* itemPos) {
    u16* fg;
    xyz_t pos;

    func_808BB904_jp(actor, &pos, 20.0f);
    fg = func_808BBB7C_jp(&pos, SQ(15.0f), 15.0f, targetPos, itemPos);
    if (fg == NULL) {
        func_808BB904_jp(actor, &pos, 10.0f);
        fg = func_808BBB7C_jp(&pos, SQ(15.0f), 15.0f, targetPos, itemPos);
    }

    return fg;
}

s32 func_808BBD34_jp(Actor* actor, u16* item, xyz_t* targetPos, xyz_t* itemPos) {
    u16* fg = func_808BBCA8_jp(actor, targetPos, itemPos);

    if (fg != NULL) {
        *item = *fg;
        return TRUE;
    } else {
        *item = EMPTY_NO;
        return FALSE;
    }
}

u16 func_808BBD80_jp(Actor* actor) {
    Player* player = (Player*)actor;
    s32 mainIndex = player->nowMainIndex;

    if (mainIndex == 7) {
        u16 item = EMPTY_NO;
        xyz_t itemPos;
        xyz_t targetPos;

        if (func_808BBD34_jp(actor, &item, &targetPos, &itemPos)) {
            if ((item >= 8 && item <= 10) == FALSE) {
                return item;
            }
        }
    }

    return EMPTY_NO;
}

s32 func_808BBDE8_jp(Actor* actor) {
    extern s32 func_800B553C_jp(void);
    extern s8 D_808DF3A0_jp[];
    Player* player = (Player*)actor;

    if (mEv_CheckTitleDemo() <= 0 && func_800B553C_jp()) {
        s32 mainIndex = player->nowMainIndex;

        if ((mainIndex >= 0 && mainIndex < 105) != FALSE) {
            return D_808DF3A0_jp[mainIndex];
        }
    }

    return FALSE;
}

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/actors/player_actor/m_player/Player_actor_Set_Indoor_Camera_Index.s")

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/actors/player_actor/m_player/func_808BBF38_jp.s")

void func_808BBFA0_jp(Game* game) {
    extern void func_808C0624_jp(Actor*);
    Player* player = get_player_actor_withoutCheck((Game_Play*)game);
    mDemo_Request(9, &player->actor, func_808C0624_jp);
}

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/actors/player_actor/m_player/func_808BBFD4_jp.s")

s32 func_808BC2D8_jp(void) {
    extern s8 D_808DF478_jp[];
    s32 scene = common_data.save.sceneNo;
    if (scene < 0 || scene >= 35) {
        return FALSE;
    }
    return D_808DF478_jp[scene];
}

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/actors/player_actor/m_player/func_808BC308_jp.s")

#define Player_actor_Check_able_force_speak_label func_808BC358_jp
s32 Player_actor_Check_able_force_speak_label(Game* game, Actor* label) {
    Player* player = get_player_actor_withoutCheck((Game_Play*)game);
    Actor* forceLabel = *(Actor**)(void*)&player->unk_1248[0x6C];

    if (forceLabel == NULL) {
        return TRUE;
    }
    if (forceLabel != label) {
        return FALSE;
    }
    return TRUE;
}

void Player_actor_Reset_able_force_speak_label(Actor* actor, s32 mainIndex) {
    Player* player = (Player*)actor;

    if (func_808B6424_jp(mainIndex) == FALSE) {
        *(Actor**)(void*)&player->unk_1248[0x6C] = NULL;
    }
}

// m_player_audio

void Player_actor_sound_SetStatus(Actor* actor) {
    Player* player = (Player*)actor;
    u8 status;
    f32 speed;
    f32 frameControlSpeed;

    status = player->nowMainIndex;
    frameControlSpeed = player->skeletonInfo0.frameControl.speed;
    speed = frameControlSpeed / 1.1999999f;

    switch (player->nowMainIndex) {
        case 42:
        case 74:
        case 8:
            status = Player_WALK;
            break;
        case 9:
            status = Player_RUN;
            break;
        case 10:
            status = Player_DASH;
            break;
        default:
            status = Player_WAIT;
            break;
    }

    if (speed > 1.0f) {
        speed = 1.0f;
    } else if (speed < 0.0f) {
        speed = 0.0f;
    }
    sAdo_PlayerStatusLevel(status, speed);
}

void Player_actor_set_sound_common1(xyz_t* pos, u16 id) {
    sAdo_OngenTrgStart(id, pos);
}

void Player_actor_set_sound_common2(Actor* actor, u16 id) {
    Player_actor_set_sound_common1(&actor->world.pos, id);
}

void Player_actor_sound_FootStep1(Actor* actor, u16 id) {
    sAdo_PlyWalkSe(id, &actor->world.pos);
}

void Player_actor_sound_FootStep2(Actor* actor) {
    s32 floorId;

    floorId = common_data.floorIdx;
    if (common_data.floorIdx >= 0) {
        if (common_data.floorIdx < 0x49) {
            sAdo_PlyWalkSeRoom(floorId, &actor->world.pos);
        }
    } else {
        Player_actor_sound_FootStep1(actor, sAdo_Get_WalkLabel(actor->colCheck.colResult.unk5));
    }
}

void Player_actor_sound_Tumble(Actor* actor) {
    Player_actor_set_sound_common2(actor, sAdo_Get_KokeruLabel(actor->colCheck.colResult.unk5));
}

void Player_actor_sound_AMI_FURI(Actor* actor) {
    Player* player = (Player*)actor;

    Player_actor_set_sound_common1(&player->netPos, 0x5A);
}

void Player_actor_sound_AMI_HIT(Actor* actor) {
    Player* player = (Player*)actor;

    Player_actor_set_sound_common1(&player->netPos, 0x5C);
}

void Player_actor_sound_AMI_GET(Actor* actor) {
    Player* player = (Player*)actor;

    Player_actor_set_sound_common1(&player->netPos, 0x5D);
}

void Player_actor_sound_GASAGOSO(Actor* actor) {
    Player_actor_set_sound_common2(actor, 0x69);
}

void Player_actor_sound_AXE_FURI(Actor* actor) {
    Player_actor_set_sound_common2(actor, 0x5A);
}

void Player_actor_sound_AXE_HIT(Actor* actor, Game* game) {
    Player* player = (Player*)actor;
    UNUSED s32 pad;
    UNUSED s32 pad2;
    xyz_t pos;

    if ((mPlib_get_player_actor_main_index((Game_Play*)game) == Player_INDEX_REFLECT_AXE) != FALSE) {

        pos.x = player->mainIndexData.reflectAxe.axeCommon.target.x;
        pos.z = player->mainIndexData.reflectAxe.axeCommon.target.z;
        pos.y = actor->world.pos.y + 20.0f;

        Player_actor_set_sound_common1(&pos, 0x41D);
    }
}

void Player_actor_sound_AXE_CUT(Actor* actor, Game* game) {
    Player* player = (Player*)actor;
    UNUSED s32 pad;
    UNUSED s32 pad2;
    xyz_t pos;

    if ((mPlib_get_player_actor_main_index((Game_Play*)game) == Player_INDEX_SWING_AXE) != FALSE) {

        pos.x = player->mainIndexData.swingAxe.axeCommon.target.x;
        pos.z = player->mainIndexData.swingAxe.axeCommon.target.z;
        pos.y = actor->world.pos.y + 20.0f;

        Player_actor_set_sound_common1(&pos, 0x41E);
    }
}

void Player_actor_sound_SIT(Actor* actor, Game* game) {
    if ((mPlib_get_player_actor_main_index((Game_Play*)game) == Player_INDEX_SITDOWN) != FALSE) {
        Player* player = (Player*)actor;
        s32 id = mRmTp_GetFtrActionSE(player->mainIndexData.sitdown.ftrIdx, mRmTp_CHAIR_ACTION_SIT);

        if (id >= 0) {
            Player_actor_set_sound_common2(actor, id);
        }
    }
}

void Player_actor_sound_STANDUP(Actor* actor, s32 ftrIdx) {
    s32 id = mRmTp_GetFtrActionSE(ftrIdx, mRmTp_CHAIR_ACTION_STAND);

    if (id >= 0) {
        Player_actor_set_sound_common2(actor, id);
    }
}

void Player_actor_sound_JUMP(Actor* actor) {
    Player_actor_set_sound_common2(actor, 0x42A);
}

void Player_actor_sound_LANDING(Actor* actor) {
    Player_actor_set_sound_common2(actor, 0x42B);
}

void Player_actor_sound_ITEM_GET(Actor* actor) {
    Player_actor_set_sound_common2(actor, 0x40);
}

void Player_actor_sound_BED_IN(Actor* actor) {
    Player_actor_set_sound_common2(actor, 0x415);
}

void Player_actor_sound_BED_NEGAERI(Actor* actor) {
    Player_actor_set_sound_common2(actor, 0x416);
}

void Player_actor_sound_BED_OUT(Actor* actor) {
    Player_actor_set_sound_common2(actor, 0x417);
}

void Player_actor_sound_ROD_STROKE(Actor* actor) {
    Player_actor_set_sound_common2(actor, 0x109);
}

void Player_actor_sound_ROD_STROKE_small(Actor* actor) {
    Player_actor_set_sound_common2(actor, 0x445);
}

void Player_actor_sound_ROD_BACK(Actor* actor) {
    Player_actor_set_sound_common2(actor, 0x10A);
}

void Player_actor_sound_scoop1(Actor* actor) {
    Player_actor_set_sound_common2(actor, 0x11E);
}

void Player_actor_sound_scoop_umeru(Actor* actor) {
    Player_actor_set_sound_common2(actor, 0x120);
}

void Player_actor_sound_scoop_hit(Actor* actor) {
    Player_actor_set_sound_common2(actor, 0x121);
}

void Player_actor_sound_scoop_shigemi(Actor* actor) {
    Player_actor_set_sound_common2(actor, 0x401);
}

void Player_actor_sound_ITEM_HORIDASHI(Actor* actor) {
    Player_actor_set_sound_common2(actor, 0x57);
}

void Player_actor_sound_slip(Actor* actor) {
    Player_actor_set_sound_common2(actor, 0x129);
}

void Player_actor_sound_tree_touch(xyz_t* pos) {
    sAdo_OngenTrgStart(0x134, pos);
}

void Player_actor_sound_tree_yurasu(xyz_t* pos) {
    sAdo_OngenTrgStart(0x135, pos);
}

void Player_actor_sound_kirikabu_scoop(Actor* actor) {
    Player_actor_set_sound_common2(actor, 0x148);
}

void Player_actor_sound_kirikabu_out(Actor* actor) {
    Player_actor_set_sound_common2(actor, 0x149);
}

void Player_actor_sound_coin_gasagoso(Actor* actor) {
    Player_actor_set_sound_common2(actor, 0x14A);
}

void Player_actor_sound_knock(Actor* actor) {
    Player_actor_set_sound_common2(actor, 0x14E);
}
void Player_actor_sound_araiiki(Actor* actor) {
    s8 gender = common_data.privateInfo->gender;
    u16 id = (gender == 0) ? 0x158 : 0x15A;

    Player_actor_set_sound_common2(actor, id);
}

void Player_actor_sound_zassou_nuku(xyz_t* pos) {
    sAdo_OngenTrgStart(0x15F, pos);
}

void Player_actor_sound_hachi_sasareru(Actor* actor) {
    Player_actor_set_sound_common2(actor, 0x160);
}

void Player_actor_sound_wear(Actor* actor) {
    Player_actor_set_sound_common2(actor, 0x11C);
}

void Player_actor_sound_dai_ue_kakunou(Actor* actor) {
    Player_actor_set_sound_common2(actor, 0x430);
}

void Player_actor_sound_umbrella_rotate(Actor* actor) {
    Player_actor_set_sound_common2(actor, 0x432);
}

u8 Player_actor_sound_Get_bgm_num_forCompletePayment(void) {
    switch (common_data.paymentType) {
        case 1:
            return 0x49;
        default:
            return 0x4A;
    }
}

void Player_actor_sound_camera_move1(void) {
    sAdo_SysTrgStart(0x40D);
}

void Player_actor_sound_camera_move2(void) {
    sAdo_SysTrgStart(0x40E);
}

void Player_actor_sound_karaburi(Actor* actor) {
    Player_actor_set_sound_common2(actor, 0x43A);
}

void Player_actor_sound_scoop_tree_hit(Actor* actor) {
    Player_actor_set_sound_common2(actor, 0x448);
}

void Player_actor_sound_scoop_item_hit(Actor* actor) {
    Player_actor_set_sound_common2(actor, 0x449);
}

void Player_actor_sound_axe_ball_hit(Actor* actor) {
    Player_actor_set_sound_common2(actor, 0x449);
}

// m_player_other_func

void Player_actor_ct_other_func1(UNUSED Actor* actor, Game* game) {
    Game_Play* play = (Game_Play*)game;

    play->submenu.unk_E2 = TRUE;
    actor->unk_0B4 = 1;

    Actor_info_make_actor(&play->actorInfo, play, ACTOR_FIELD_DRAW, actor->world.pos.x, actor->world.pos.y,
                          actor->world.pos.z, 0, 0, 0, -1, -1, -1, 0, -1, -1, -1);
}

void Player_actor_setup_main_Wade_other_func1(UNUSED Actor* actor, Game* game) {
    Game_Play* play = (Game_Play*)game;

    play->objectExchangeBank.unk1820 = 1;
}

void Player_actor_setup_main_Wade_snowball_other_func1(Actor* actor, Game* game) {
    Player_actor_setup_main_Wade_other_func1(actor, game);
}

void Player_actor_setup_main_Wade_other_func2(Actor* actor, Game* game) {
    Player* player = (Player*)actor;
    Game_Play* play = (Game_Play*)game;

    mFI_SetBearActor(play, player->mainIndexData.wade.endPos, TRUE);

    common_data.unk_104AC = FALSE;
}

void Player_actor_setup_main_Wade_snowball_other_func2(Actor* actor, Game* game) {
    Player_actor_setup_main_Wade_other_func2(actor, game);
}

void Player_actor_setup_main_Demo_wade_other_func2(Actor* actor, Game* game) {
    Player* player = (Player*)actor;
    Game_Play* play = (Game_Play*)game;

    mFI_SetBearActor(play, player->mainIndexData.wade.endPos, TRUE);

    common_data.unk_104AC = FALSE;
}

void Player_actor_main_Wade_other_func1(UNUSED Actor* actor, UNUSED Game* game) {
}

void Player_actor_main_Sitdown_wait_other_func2(Actor* actor, UNUSED Game* game) {
    if (common_data.clip.myRoomClip != NULL) {
        common_data.clip.myRoomClip->unk_5C(&actor->world.pos);
    }
}

void Player_actor_main_Relax_rod_other_func2(Actor* actor, Game* game) {
    Player_actor_request_camera2_main_simple_fishing(actor, game);
}

void Player_actor_main_Vib_rod_other_func2(Actor* actor, Game* game) {
    Player_actor_request_camera2_main_simple_fishing(actor, game);
}

void Player_actor_main_Collect_rod_other_func2(Actor* actor, Game* game) {
    Player_actor_request_camera2_main_simple_return(actor, game);
}

void Player_actor_main_Fly_rod_other_func2(Actor* actor, Game* game) {
    Player_actor_request_camera2_main_simple_return(actor, game);
}

void Player_actor_settle_main_Collect_rod_other_func2(UNUSED Actor* actor, Game* game) {
    Player_actor_request_camera2_main_normal(game);
}

void Player_actor_settle_main_Fly_rod_other_func2(UNUSED Actor* actor, Game* game) {
    Player_actor_request_camera2_change_priority(game);
}

void Player_actor_set_nextgoto_info_type0(Actor* actor) {
    Game_Play* play = (Game_Play*)gamePT;
    Player* player = get_player_actor_withoutCheck(play);

    if (goto_other_scene(play, &common_data.structureExitDoorData, TRUE) != TRUE) {
        mDemo_End(actor);
    } else {
        mBGMPsComp_make_ps_wipe(0x428A);
    }
    player->updateSceneBGMode = TRUE;
}

void Player_actor_set_nextgoto_info_type1(Actor* actor) {
    Game_Play* play = (Game_Play*)gamePT;
    Player* player = (Player*)actor;
    s32 item = player->itemInFront;

    if (goto_next_scene(play, item - DOOR_START, TRUE) != TRUE) {
        mDemo_End(actor);
    } else {
        if (common_data.doorData.nextSceneId - 1 == SCENE_DEPART_2) {
            mBGMForce_room_nonstop_start();
        } else {
            mBGMPsComp_make_ps_wipe(0x28A);
        }
    }
}

void Player_actor_check_nextgoto(Actor* actor, Game* game) {
    Game_Play* play = (Game_Play*)game;
    Player* player = (Player*)actor;
    s32 door;

    s32 item = (u16)player->itemInFront;

    if (ACTOR_FGNAME_GET_F000((u16)player->itemInFront) == FGNAME_F000_4) {
        if (mEv_CheckTitleDemo() <= 0 && play->unk_1EE3 == 0) {
            door = item;

            if (door >= EXIT_DOOR && door < EXIT_DOOR1) {
                mDemo_Request(2, actor, Player_actor_set_nextgoto_info_type0);

                if (player->updateSceneBGMode != FALSE) {
                    mBGMPsComp_scene_mode(0xE);
                    player->updateSceneBGMode = FALSE;
                }
            } else if (door >= DOOR0 && door < EXIT_DOOR) {
                mDemo_Request(2, actor, Player_actor_set_nextgoto_info_type1);
            }
        }
    }
}

void Player_actor_check_forward(Actor* actor, Game* game) {
    s16 rot = actor->shape.rot.y;
    xyz_t pos;
    Player* player = (Player*)actor;
    u16* item;

    pos.x = actor->world.pos.x + 0.00061037019f * sins(rot);
    pos.z = actor->world.pos.z + 0.00061037019f * coss(rot);

    item = mFI_GetUnitFG(pos);

    player->forwardUtPos.x = pos.x;
    player->forwardUtPos.z = pos.z;

    if (item != NULL) {
        player->itemInFront = *item;
    } else {
        player->itemInFront = 0;
    }

    Player_actor_check_nextgoto(actor, game);

    if (chkTrigger(A_BUTTON)) {
        player->pressedAButton = TRUE;
    } else {
        player->pressedAButton = FALSE;
    }
}

void Player_actor_move_other_func1(Actor* actor, Game* game) {
    Player_actor_cancel_request_change_proc_index_by_A_btn(actor);
    Player_actor_request_main_change_from_submenu(actor, game);
    Player_actor_request_change_item(game);
    Player_actor_cancel_request_change_proc_index(actor);
    Player_actor_change_proc_index(actor, game);
    Player_actor_Reset_excute_cancel_wade(actor);
    Player_actor_Set_OldAngle(actor);
    Player_actor_Culc_player_frame_counter(actor);
}

void Player_actor_move_other_func2(Actor* actor, Game* game) {
    Player* player = (Player*)actor;

    Player_actor_set_eye_PositionAndAngle(actor);
    Player_actor_sound_SetStatus(actor);
    Player_actor_Set_Indoor_Camera_Index(actor, game);
    Player_actor_check_forward(actor, game);
    mFI_SetPlayerWade(game);
    Player_actor_check_little_shake_tree(actor, game);
    Player_actor_check_shake_tree_timer(actor);
    Player_actor_check_pitfall(actor, game);
    Player_actor_set_ripple(actor, game);

    PLAYERREG(87) = player->nowMainIndex;
    PLAYERREG(88) = player->requestedMainIndexPriority;
    PLAYERREG(89) = actor->world.rot.y;
    PLAYERREG(90) = actor->shape.rot.y;
    PLAYERREG(91) = actor->world.pos.x;
    PLAYERREG(92) = actor->world.pos.y;
    PLAYERREG(93) = actor->world.pos.z;
}

void Player_actor_draw_other_func2(Actor* actor, Game* game) {
    Player_actor_SetPosition_OBJtoLine_forItem(actor, game);
}

void Player_actor_change_main_index_other_func1(UNUSED Actor* actor, UNUSED Game* game) {
}

void Player_actor_change_main_index_other_func2(UNUSED Actor* actor, UNUSED Game* game) {
}

void Player_actor_settle_main_other_func2(Actor* actor, Game* game) {
    Player_actor_SetFootMark_for_settle_main(actor, game);
}

void Player_actor_SetActorUki(Actor* actor, Game* game) {
    Player* player = (Player*)actor;
    Game_Play* play = (Game_Play*)game;

    if (Player_actor_CheckScene_AbleOutItem(common_data.save.sceneNo) != FALSE && player->fishingRodActor == NULL) {
        player->fishingRodActor = Actor_info_name_search(&play->actorInfo, ACTOR_UKI, ACTOR_PART_4);
    }
}

void Player_actor_Item_main_other_func1(Actor* actor, Game* game) {
    Player_actor_SetActorUki(actor, game);
}

extern s8 Player_actor_Get_ItemKind_from_submenu(void);
extern u8 D_808DF508_jp[];
extern s8 D_808DF52C_jp[];
extern s8 D_808DF550_jp[];
extern s8 D_808DF574_jp[];
extern s_xyz D_808DF598_jp;
extern s_xyz D_808DF5A0_jp;
extern s_xyz D_808DF5D8_jp;
extern void Player_actor_Item_net_CulcJointAngle_dummy_net_common(Actor*, const xyz_t*, const xyz_t*, const xyz_t*, const xyz_t*);
extern xyz_t D_808DF5C0_jp;
extern xyz_t D_808DF5A8_jp;
extern xyz_t D_808DF5CC_jp;
extern xyz_t D_808DF5B4_jp;
extern xyz_t D_808DF5E0_jp;
extern xyz_t D_808DF5EC_jp;
extern xyz_t D_808DF604_jp;
extern xyz_t D_808DF5F8_jp;
extern xyz_t D_808DF610_jp;
extern xyz_t D_808DF61C_jp;
extern void Player_actor_birth_umbrella(Actor* actor, Game* game);
extern s32 Player_actor_Item_CulcAnimation_Base(Actor* actor);
extern s32 Player_actor_Item_CulcAnimation_Base2(Actor* actor);
extern void Player_actor_Item_net_CulcJointAngle_dummy_net(Actor* actor);

/* Shared rod/umbrella routines: native commands and frame timing retained. */
#define Player_actor_Item_Set_RightHandPos_forUki func_808BDAE4_jp
#define Player_actor_Item_Set_LeftHandPos_forUki func_808BDBF4_jp
#define Player_actor_Item_Set_RodTopPos_forUki func_808BDD88_jp
#define Player_actor_Item_SetFrame_forUki_relax func_808BEC2C_jp
#define Player_actor_Item_SetFrame_forUki_vib func_808BEE58_jp
#define Player_actor_Item_main_umbrella_normal func_808BE85C_jp
#define Player_actor_Item_Set_Scale_forUki_normal func_808BE8C4_jp
#define Player_actor_Item_Set_Value_forUki_normal func_808BE968_jp
#define Player_actor_Item_Set_Value_forUki_ready func_808BEA04_jp
#define Player_actor_Item_Set_Value_forUki_cast func_808BEAC4_jp
#define Player_actor_Item_Set_Value_forUki_air func_808BEBA4_jp
#define Player_actor_Item_Set_Value_forUki_relax func_808BECFC_jp
#define Player_actor_Item_Set_Value_forUki_collect func_808BED9C_jp
#define Player_actor_Item_Set_Value_forUki_vib func_808BEF40_jp
#define Player_actor_Item_Set_Value_forUki_fly func_808BF008_jp
#define Player_actor_Item_Set_Value_forUki_putaway func_808BF148_jp
#define Player_actor_Item_Check_Status_forUki_cast func_808BEB18_jp
#define Player_actor_Item_Check_Status_forUki_collect func_808BEDF0_jp
#define Player_actor_Item_Check_Status_forUki_vib func_808BEFA0_jp
#define Player_actor_Item_Check_Status_forUki_fly func_808BF068_jp
#define Player_actor_Item_Check_Status_forUki_relax func_808BED44_jp
#define Player_actor_Item_main_rod_normal func_808BE9CC_jp
#define Player_actor_Item_main_rod_ready func_808BEA58_jp
#define Player_actor_Item_main_rod_air func_808BEBF8_jp
#define Player_actor_Item_main_rod_relax func_808BED64_jp
#define Player_actor_Item_main_rod_collect func_808BEE20_jp
#define Player_actor_Item_main_rod_vib func_808BEFD0_jp
#define Player_actor_Item_main_rod_fly func_808BF098_jp
#define Player_actor_Item_Set_CastGoalPoint_forUki_cast func_808BEA8C_jp
#define Player_actor_Item_main_rod_cast func_808BEB50_jp
#define Player_actor_Item_Set_GyoeiScale_forUki_putaway func_808BF0D0_jp
#define Player_actor_Item_main_rod_putaway func_808BF1A8_jp
#define Player_actor_Item_draw_net_After_main4_sao func_808BF1E8_jp
extern void Player_actor_Item_Set_RightHandPos_forUki(Actor* actor, s32 index);
extern void Player_actor_Item_Set_LeftHandPos_forUki(Actor* actor, s32 index);
extern void Player_actor_Item_Set_RodTopPos_forUki(Actor* actor);
extern void Player_actor_Item_SetFrame_forUki_relax(Actor* actor);
extern void Player_actor_Item_SetFrame_forUki_vib(Actor* actor);
s32 Player_actor_Item_main_umbrella_normal(Actor* actor, Game* game);
void Player_actor_Item_Set_Scale_forUki_normal(Actor* actor, Game* game);
void Player_actor_Item_Set_Value_forUki_normal(Actor* actor, Game* game);
void Player_actor_Item_Set_Value_forUki_ready(Actor* actor);
void Player_actor_Item_Set_Value_forUki_cast(Actor* actor);
void Player_actor_Item_Set_Value_forUki_air(Actor* actor);
void Player_actor_Item_Set_Value_forUki_relax(Actor* actor);
void Player_actor_Item_Set_Value_forUki_collect(Actor* actor);
void Player_actor_Item_Set_Value_forUki_vib(Actor* actor);
void Player_actor_Item_Set_Value_forUki_fly(Actor* actor);
void Player_actor_Item_Set_Value_forUki_putaway(Actor* actor);
s32 Player_actor_Item_Check_Status_forUki_cast(Actor* actor);
s32 Player_actor_Item_Check_Status_forUki_collect(Actor* actor);
s32 Player_actor_Item_Check_Status_forUki_vib(Actor* actor);
s32 Player_actor_Item_Check_Status_forUki_fly(Actor* actor);
s32 Player_actor_Item_Check_Status_forUki_relax(Actor* actor);
s32 Player_actor_Item_main_rod_normal(Actor* actor, Game* game);
s32 Player_actor_Item_main_rod_ready(Actor* actor, Game* game);
s32 Player_actor_Item_main_rod_air(Actor* actor, Game* game);
s32 Player_actor_Item_main_rod_relax(Actor* actor, Game* game);
s32 Player_actor_Item_main_rod_collect(Actor* actor, Game* game);
s32 Player_actor_Item_main_rod_vib(Actor* actor, Game* game);
s32 Player_actor_Item_main_rod_fly(Actor* actor, Game* game);
void Player_actor_Item_Set_CastGoalPoint_forUki_cast(Actor* actor, s32 index);
s32 Player_actor_Item_main_rod_cast(Actor* actor, Game* game);
void Player_actor_Item_Set_GyoeiScale_forUki_putaway(Actor* actor, s32 index);
s32 Player_actor_Item_main_rod_putaway(Actor* actor, Game* game);
void Player_actor_Item_draw_net_After_main4_sao(void* arg, Game* game, SkeletonInfoR* keyframe, Gfx** jointShape, u8* jointFlags, s_xyz* jointRot, xyz_t* jointPos);
s32 func_808BF360_jp(Actor* actor, Game* game);

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/actors/player_actor/m_player/func_808BD3F8_jp.s")

s8 Player_actor_Get_ItemKind_fromScene(void) {
    if (Player_actor_CheckScene_AbleOutItem(common_data.save.sceneNo)) {
        return Player_actor_Get_ItemKind_from_submenu();
    }
    return -1;
}

s8 Player_actor_Get_ItemKind(Actor* actor, s32 kind) {
    Player* player = (Player*)actor;
    s32 able = func_808B63EC_jp(kind);
    s8 sceneKind = Player_actor_Get_ItemKind_fromScene();

    if ((s8)player->unk_0E64 != FALSE) {
        return -1;
    } else if ((s8)player->ableHandAllItemInDemo != FALSE) {
        return sceneKind;
    } else {
        if (able == 0) {
            return sceneKind;
        } else if (able == 1) {
            if ((sceneKind >= 2 && sceneKind < 0x22) != FALSE) {
                return sceneKind;
            }
        }
    }

    return -1;
}

s32 mPlib_Get_BasicPlayerAnimeIndex_fromItemKind(s32 kind) {
    if (Player_ITEM_IS_VALID(kind)) {
        return D_808DF508_jp[kind];
    }
    return -1;
}

s32 Player_actor_Get_BasicItemMainIndex_fromItemKind(s32 kind) {
    if (Player_ITEM_IS_VALID(kind)) {
        return D_808DF52C_jp[kind];
    }
    return 0;
}

s32 mPlib_Get_BasicItemShapeIndex_fromItemKind(s32 kind) {
    if (Player_ITEM_IS_VALID(kind)) {
        return D_808DF550_jp[kind];
    }
    return -1;
}

s32 mPlib_Get_BasicItemAnimeIndex_fromItemKind(s32 kind) {
    if (Player_ITEM_IS_VALID(kind)) {
        return D_808DF574_jp[kind];
    }
    return -1;
}

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/actors/player_actor/m_player/func_808BD708_jp.s")

Actor* Player_actor_Get_umbrella_p(Actor* actor, Game* game) {
    Player* player = (Player*)actor;
    Actor* umbrella;
    Player_actor_birth_umbrella(actor, game);
    umbrella = player->umbrellaActor;
    if (umbrella != NULL) {
        umbrella->unk_149 = FALSE;
        return umbrella;
    }
    return NULL;
}

/* Native item animation uses the two DMA banks selected by 808B5A10.
 * Actor creation clears the instance; the selector then toggles with XOR 1. */
typedef struct PlayerItemAnimationView {
    Actor actor;
    u8 unk_0174[0xA18 - 0x174];
    SkeletonInfoR itemKeyframe;
    u8 unk_0A88[0xDD4 - 0xA88];
    u8* animationBanks[2];
    u8 unk_0DDC[0xDEC - 0xDDC];
    s32 itemBankIndex;
} PlayerItemAnimationView;
typedef char PlayerItemAnimationKeyframeCheck[(offsetof(PlayerItemAnimationView, itemKeyframe) == 0xA18) ? 1 : -1];
typedef char PlayerItemAnimationBankCheck[(offsetof(PlayerItemAnimationView, animationBanks) == 0xDD4) ? 1 : -1];
typedef char PlayerItemAnimationIndexCheck[(offsetof(PlayerItemAnimationView, itemBankIndex) == 0xDEC) ? 1 : -1];

s32 func_808BD81C_jp(Actor* actor) {
    PlayerItemAnimationView* player = (PlayerItemAnimationView*)actor;
    s32 bank = player->itemBankIndex;
    u8* animation = player->animationBanks[bank];
    s32 segment = 6;
    void* prev = OS_PHYSICAL_TO_K0(SegmentBaseAddress[segment]);
    s32 result;

    SegmentBaseAddress[segment] = (uintptr_t)OS_K0_TO_PHYSICAL(animation);
    result = cKF_SkeletonInfo_R_play(&player->itemKeyframe);
    SegmentBaseAddress[segment] = (uintptr_t)OS_K0_TO_PHYSICAL(prev);
    return result;
}

s32 Player_actor_Item_CulcAnimation_Base2(Actor* actor) {
    if (Player_actor_Item_CulcAnimation_Base(actor) == 1) {
        return TRUE;
    }
    return FALSE;
}

/* GameCube Player_actor_Item_SetAnimation_Base. N64 saves/restores segment 6. */
void func_808BD8B0_jp(Actor* actor, f32 frame) {
    PlayerItemAnimationView* player = (PlayerItemAnimationView*)actor;
    s32 bank = player->itemBankIndex;
    u8* animation = player->animationBanks[bank];
    s32 segment = 6;
    SkeletonInfoR* keyframe = &player->itemKeyframe;
    void* prev = OS_PHYSICAL_TO_K0(SegmentBaseAddress[6]);
    FrameControl* frame_control = &keyframe->frameControl;

    SegmentBaseAddress[segment] = (uintptr_t)OS_K0_TO_PHYSICAL(animation);
    frame_control->currentFrame = frame;
    cKF_SkeletonInfo_R_play(keyframe);
    frame_control->currentFrame = frame;
    SegmentBaseAddress[segment] = (uintptr_t)OS_K0_TO_PHYSICAL(prev);
}

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/actors/player_actor/m_player/func_808BD934_jp.s")

void Player_actor_Item_Set_Command_forUki(Actor* actor, s32 command) {
    Uki* rod = (Uki*)((Player*)actor)->fishingRodActor;
    if (rod != NULL) {
        rod->command = command;
    }
}

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/actors/player_actor/m_player/func_808BDAE4_jp.s")

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/actors/player_actor/m_player/func_808BDBF4_jp.s")

void Player_actor_Item_Set_PosSpeed_forUki(Actor* actor) {
    Uki* rod = (Uki*)((Player*)actor)->fishingRodActor;
    if (rod != NULL) {
        rod->handSpeed = actor->velocity;
    }
}

void Player_actor_Item_Set_AngleSpeedY_forUki(Actor* actor) {
    Player* player = (Player*)actor;
    Uki* rod = (Uki*)player->fishingRodActor;
    if (rod != NULL) {
        s32 y = player->shapeYawDelta;
        if (y > 0) {
            if (y > 32768) {
                y = -(65536 - y);
            }
        } else if (y < -32768) {
            y += 65536;
        }
        rod->handYawSpeed = y;
    }
}

void func_808BDD88_jp(Actor* actor) {
    Player* player = (Player*)actor;
    Uki* rod = (Uki*)player->fishingRodActor;

    if (rod != NULL) {
        func_808B8628_jp(player, (xyz_t*)rod->unk_248);
    }
}

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/actors/player_actor/m_player/func_808BDDB4_jp.s")

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/actors/player_actor/m_player/func_808BDEF0_jp.s")

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/actors/player_actor/m_player/func_808BDF6C_jp.s")

s32 Player_actor_Item_main_axe_normal(Actor* actor, Game* game) {
    return 0;
}

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/actors/player_actor/m_player/func_808BE014_jp.s")

/* N64 passes the fraction and step directly; the later GC version adjusts both. */
void Player_actor_Item_net_CulcJointAngle_dummy_net_base(s_xyz* angle, const s_xyz* base, f32 fraction, s16 step, s16 minStep) {
    add_calc_short_angle2(&angle->x, base->x, fraction, step, minStep);
    add_calc_short_angle2(&angle->y, base->y, fraction, step, minStep);
    add_calc_short_angle2(&angle->z, base->z, fraction, step, minStep);
}

void Player_actor_Item_net_CulcJointAngle_dummy_net_reset(Actor* actor) {
    Player_actor_Item_net_CulcJointAngle_dummy_net_base(&((Player*)actor)->netAngle, &D_808DF598_jp, 0.2f, 2730, 100);
}

void Player_actor_Item_net_CulcJointAngle_dummy_net_ready(Actor* actor) {
    Player_actor_Item_net_CulcJointAngle_dummy_net_base(&((Player*)actor)->netAngle, &D_808DF5A0_jp, 0.2f, 2730, 100);
}

void Player_actor_Item_net_CulcJointAngle_dummy_net_common(
    Actor* actor,
    const xyz_t* startAngle,
    const xyz_t* moveAngle,
    const xyz_t* endLeftAngle,
    const xyz_t* endRightAngle) {
    Player* player = (Player*)actor;
    f32 sp = (player->skeletonInfo0.frameControl.speed - 0.44f)
             / 0.75999993f;
    s_xyz base;
    f32 angleY;
    f32 fac;
    s_xyz* netAngle = &player->netAngle;

    if (sp > 1.0f) {
        sp = 1.0f;
    } else if (sp < 0.0f) {
        sp = 0.0f;
    }

    base.x = (s16)(s32)(startAngle->x +
                        (moveAngle->x - startAngle->x) * sp);
    base.y = (s16)(s32)(startAngle->y +
                        (moveAngle->y - startAngle->y) * sp);
    base.z = (s16)(s32)(startAngle->z +
                        (moveAngle->z - startAngle->z) * sp);

    angleY = player->shapeYawDelta;

    if (angleY > 0.0f) {
        if (angleY > 32768.0f) {
            angleY = -(65536.0f - angleY);
        }
    } else if (angleY < -32768.0f) {
        angleY = 65536.0f + angleY;
    }

    fac = angleY / 910.0f;

    if (fac > 1.0f) {
        fac = 1.0f;
    } else if (fac < -1.0f) {
        fac = -1.0f;
    }

    if (fac > 0.0f) {
        base.x += (s16)(s32)((endLeftAngle->x - startAngle->x) * fac);
        base.y += (s16)(s32)((endLeftAngle->y - startAngle->y) * fac);
        base.z += (s16)(s32)((endLeftAngle->z - startAngle->z) * fac);
    } else if (fac < 0.0f) {
        fac = -fac;

        base.x += (s16)(s32)((endRightAngle->x - startAngle->x) * fac);
        base.y += (s16)(s32)((endRightAngle->y - startAngle->y) * fac);
        base.z += (s16)(s32)((endRightAngle->z - startAngle->z) * fac);
    }

    Player_actor_Item_net_CulcJointAngle_dummy_net_base(
        netAngle, &base, 0.2f, 2730, 100);
}


void Player_actor_Item_net_CulcJointAngle_dummy_net_walk(Actor* actor) {
    Player_actor_Item_net_CulcJointAngle_dummy_net_common(actor, &D_808DF5A8_jp, &D_808DF5B4_jp, &D_808DF5C0_jp, &D_808DF5CC_jp);
}

void Player_actor_Item_net_CulcJointAngle_dummy_net_zero(Actor* actor) {
    Player_actor_Item_net_CulcJointAngle_dummy_net_base(&((Player*)actor)->netAngle, &D_808DF5D8_jp, 0.2f, 2730, 100);
}

void Player_actor_Item_net_CulcJointAngle_dummy_net_ready_walk(Actor* actor) {
    Player_actor_Item_net_CulcJointAngle_dummy_net_common(actor, &D_808DF5E0_jp, &D_808DF5EC_jp, &D_808DF5F8_jp, &D_808DF604_jp);
}

void Player_actor_Item_net_CulcJointAngle_dummy_net_turn(Actor* actor) {
    Player_actor_Item_net_CulcJointAngle_dummy_net_common(actor, &D_808DF610_jp, &D_808DF610_jp, &D_808DF610_jp, &D_808DF610_jp);
}

void Player_actor_Item_net_CulcJointAngle_dummy_net_slip(Actor* actor) {
    Player_actor_Item_net_CulcJointAngle_dummy_net_common(actor, &D_808DF61C_jp, &D_808DF61C_jp, &D_808DF61C_jp, &D_808DF61C_jp);
}

/* GameCube Player_actor_Item_net_CulcJointAngle_dummy_net_swing. */
void func_808BE5D0_jp(Actor* actor) {
    Player* player = (Player*)actor;

    f32 frame = player->skeletonInfo0.frameControl.currentFrame;
    if (5.0f <= frame) {
        Player_actor_Item_net_CulcJointAngle_dummy_net_zero(actor);
    } else {
        Player_actor_Item_net_CulcJointAngle_dummy_net_ready(actor);
    }
}


void Player_actor_Item_net_CulcJointAngle_dummy_net(Actor* actor) {
    extern void (*D_808DF628_jp[])(Actor*);
    Player* player = (Player*)actor;
    s32 index = player->nowMainIndex;
    s32 valid = index >= 0;
    if (valid) {
        valid = index < 105;
    }
    if (valid) {
        void (*proc)(Actor*) = D_808DF628_jp[index];
        if (proc != NULL) {
            proc(actor);
        }
    }
}

s32 Player_actor_Item_main_net_normal(Actor* actor, Game* game) {
    Player_actor_Item_CulcAnimation_Base(actor);
    Player_actor_Item_net_CulcJointAngle_dummy_net(actor);
    return 0;
}

s32 Player_actor_Item_main_net_stop(Actor* actor, Game* game) {
    s32 result = Player_actor_Item_CulcAnimation_Base2(actor);
    Player_actor_Item_net_CulcJointAngle_dummy_net(actor);
    return result;
}

#define Player_actor_Item_draw_net_After_dummy_net func_808BE6DC_jp

void Player_actor_Item_draw_net_After_dummy_net(void* arg, Game* game UNUSED, SkeletonInfoR* skeleton UNUSED, Gfx** shape UNUSED,
                      u8* flags UNUSED, s_xyz* rot UNUSED, xyz_t* pos UNUSED) {
    Player* player = arg;
    Matrix_rotateXYZ(player->netAngle.x, player->netAngle.y, player->netAngle.z, 1);
}

s32 func_808BE71C_jp(
    Game* game, SkeletonInfoR* skeleton, s32 joint,
    Gfx** shape, u8* flags, void* arg,
    s_xyz* rot, xyz_t* pos) {
    if (joint >= 0 && joint < 6) {
        if (D_808DF7CC_jp[joint] != NULL) {
            D_808DF7CC_jp[joint](
                arg, game, skeleton, shape, flags, rot, pos);
        }
    }

    return 1;
}

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/actors/player_actor/m_player/func_808BE788_jp.s")

s32 Player_actor_Item_main_umbrella_normal(Actor* actor, Game* game) {
    Player_actor_Get_umbrella_p(actor, game);
    return 0;
}

void Player_actor_Item_draw_umbrella(Actor* actor, Game* game) {
    Player* player = (Player*)actor;
    ToolActor* umbrella =
        (ToolActor*)Player_actor_Get_umbrella_p(actor, game);

    if (umbrella != NULL) {
        Matrix_get(&umbrella->matrixWork);
        umbrella->initMatrix = TRUE;
    }

    player->unk_0F44 = FALSE;
}

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/actors/player_actor/m_player/func_808BE8C4_jp.s")

void Player_actor_Item_Set_Value_forUki_normal(Actor* actor, Game* game) {
    Player* player = (Player*)actor;
    Player_actor_Item_Set_Command_forUki(actor, 1);
    Player_actor_Item_Set_RightHandPos_forUki(actor, player->nowMainIndex);
    Player_actor_Item_Set_PosSpeed_forUki(actor);
    Player_actor_Item_Set_AngleSpeedY_forUki(actor);
    Player_actor_Item_Set_RodTopPos_forUki(actor);
    Player_actor_Item_Set_Scale_forUki_normal(actor, game);
}

s32 Player_actor_Item_main_rod_normal(Actor* actor, Game* game) {
    Player_actor_Item_CulcAnimation_Base(actor);
    Player_actor_Item_Set_Value_forUki_normal(actor, game);
    return 0;
}

void Player_actor_Item_Set_Value_forUki_ready(Actor* actor) {
    Player* player = (Player*)actor;
    Player_actor_Item_Set_Command_forUki(actor, 2);
    Player_actor_Item_Set_RightHandPos_forUki(actor, player->nowMainIndex);
    Player_actor_Item_Set_PosSpeed_forUki(actor);
    Player_actor_Item_Set_AngleSpeedY_forUki(actor);
    Player_actor_Item_Set_RodTopPos_forUki(actor);
}

s32 Player_actor_Item_main_rod_ready(Actor* actor, Game* game) {
    Player_actor_Item_CulcAnimation_Base(actor);
    Player_actor_Item_Set_Value_forUki_ready(actor);
    return 0;
}

void Player_actor_Item_Set_CastGoalPoint_forUki_cast(Actor* actor, s32 index) {
    Player* player = (Player*)actor;
    if (index == 0x31) {
        Uki* rod = (Uki*)player->fishingRodActor;
        if (rod != NULL) {
            rod->castGoalPoint = player->mainIndexData.castRodGoal;
        }
    }
}

void Player_actor_Item_Set_Value_forUki_cast(Actor* actor) {
    Player* player = (Player*)actor;
    Player_actor_Item_Set_Command_forUki(actor, 3);
    Player_actor_Item_Set_RightHandPos_forUki(actor, player->nowMainIndex);
    Player_actor_Item_Set_PosSpeed_forUki(actor);
    Player_actor_Item_Set_AngleSpeedY_forUki(actor);
    Player_actor_Item_Set_RodTopPos_forUki(actor);
}

s32 Player_actor_Item_Check_Status_forUki_cast(Actor* actor) {
    Uki* rod = (Uki*)((Player*)actor)->fishingRodActor;
    if (rod != NULL) {
        if (rod->status == 4 || rod->status == 5) {
            return 1;
        }
    }
    return 0;
}

s32 Player_actor_Item_main_rod_cast(Actor* actor, Game* game) {
    Player* player = (Player*)actor;
    s32 status;
    Player_actor_Item_CulcAnimation_Base(actor);
    Player_actor_Item_Set_Value_forUki_cast(actor);
    status = Player_actor_Item_Check_Status_forUki_cast(actor);
    Player_actor_Item_Set_CastGoalPoint_forUki_cast(actor, player->nowMainIndex);
    return status;
}

void Player_actor_Item_Set_Value_forUki_air(Actor* actor) {
    Player* player = (Player*)actor;
    Player_actor_Item_Set_Command_forUki(actor, 4);
    Player_actor_Item_Set_RightHandPos_forUki(actor, player->nowMainIndex);
    Player_actor_Item_Set_PosSpeed_forUki(actor);
    Player_actor_Item_Set_AngleSpeedY_forUki(actor);
    Player_actor_Item_Set_RodTopPos_forUki(actor);
}

s32 Player_actor_Item_main_rod_air(Actor* actor, Game* game) {
    Player_actor_Item_CulcAnimation_Base(actor);
    Player_actor_Item_Set_Value_forUki_air(actor);
    return 0;
}

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/actors/player_actor/m_player/func_808BEC2C_jp.s")

void Player_actor_Item_Set_Value_forUki_relax(Actor* actor) {
    Player* player = (Player*)actor;
    Player_actor_Item_Set_RightHandPos_forUki(actor, player->nowMainIndex);
    Player_actor_Item_Set_PosSpeed_forUki(actor);
    Player_actor_Item_Set_AngleSpeedY_forUki(actor);
    Player_actor_Item_Set_RodTopPos_forUki(actor);
}

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/actors/player_actor/m_player/func_808BED44_jp.s")

s32 Player_actor_Item_main_rod_relax(Actor* actor, Game* game) {
    Player_actor_Item_SetFrame_forUki_relax(actor);
    Player_actor_Item_Set_Value_forUki_relax(actor);
    return Player_actor_Item_Check_Status_forUki_relax(actor);
}

void Player_actor_Item_Set_Value_forUki_collect(Actor* actor) {
    Player* player = (Player*)actor;
    Player_actor_Item_Set_Command_forUki(actor, 6);
    Player_actor_Item_Set_RightHandPos_forUki(actor, player->nowMainIndex);
    Player_actor_Item_Set_PosSpeed_forUki(actor);
    Player_actor_Item_Set_AngleSpeedY_forUki(actor);
    Player_actor_Item_Set_RodTopPos_forUki(actor);
}

s32 func_808BEDF0_jp(Actor* actor) {
    Uki* rod = (Uki*)((Player*)actor)->fishingRodActor;
    if (rod != NULL) {
        s32 status = rod->status;
        if (status == 7) {
            return FALSE;
        }
    }
    return TRUE;
}

s32 Player_actor_Item_main_rod_collect(Actor* actor, Game* game) {
    Player_actor_Item_CulcAnimation_Base(actor);
    Player_actor_Item_Set_Value_forUki_collect(actor);
    return Player_actor_Item_Check_Status_forUki_collect(actor);
}

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/actors/player_actor/m_player/func_808BEE58_jp.s")

void Player_actor_Item_Set_Value_forUki_vib(Actor* actor) {
    Player* player = (Player*)actor;
    Player_actor_Item_Set_Command_forUki(actor, 6);
    Player_actor_Item_Set_RightHandPos_forUki(actor, player->nowMainIndex);
    Player_actor_Item_Set_LeftHandPos_forUki(actor, player->nowMainIndex);
    Player_actor_Item_Set_PosSpeed_forUki(actor);
    Player_actor_Item_Set_AngleSpeedY_forUki(actor);
    Player_actor_Item_Set_RodTopPos_forUki(actor);
}

s32 func_808BEFA0_jp(Actor* actor) {
    Uki* rod = (Uki*)((Player*)actor)->fishingRodActor;
    if (rod != NULL) {
        s32 status = rod->status;
        if (status == 6) {
            return TRUE;
        }
    }
    return FALSE;
}

s32 Player_actor_Item_main_rod_vib(Actor* actor, Game* game) {
    Player_actor_Item_SetFrame_forUki_vib(actor);
    Player_actor_Item_Set_Value_forUki_vib(actor);
    return Player_actor_Item_Check_Status_forUki_vib(actor);
}

void Player_actor_Item_Set_Value_forUki_fly(Actor* actor) {
    Player* player = (Player*)actor;
    Player_actor_Item_Set_Command_forUki(actor, 6);
    Player_actor_Item_Set_RightHandPos_forUki(actor, player->nowMainIndex);
    Player_actor_Item_Set_LeftHandPos_forUki(actor, player->nowMainIndex);
    Player_actor_Item_Set_PosSpeed_forUki(actor);
    Player_actor_Item_Set_AngleSpeedY_forUki(actor);
    Player_actor_Item_Set_RodTopPos_forUki(actor);
}

s32 func_808BF068_jp(Actor* actor) {
    Uki* rod = (Uki*)((Player*)actor)->fishingRodActor;
    if (rod != NULL) {
        s32 status = rod->status;
        if (status == 7) {
            return TRUE;
        }
    }
    return FALSE;
}

s32 Player_actor_Item_main_rod_fly(Actor* actor, Game* game) {
    Player_actor_Item_CulcAnimation_Base(actor);
    Player_actor_Item_Set_Value_forUki_fly(actor);
    return Player_actor_Item_Check_Status_forUki_fly(actor);
}

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/actors/player_actor/m_player/func_808BF0D0_jp.s")

void Player_actor_Item_Set_Value_forUki_putaway(Actor* actor) {
    Player* player = (Player*)actor;
    Player_actor_Item_Set_Command_forUki(actor, 5);
    Player_actor_Item_Set_RightHandPos_forUki(actor, player->nowMainIndex);
    Player_actor_Item_Set_LeftHandPos_forUki(actor, player->nowMainIndex);
    Player_actor_Item_Set_PosSpeed_forUki(actor);
    Player_actor_Item_Set_AngleSpeedY_forUki(actor);
    Player_actor_Item_Set_RodTopPos_forUki(actor);
}

s32 Player_actor_Item_main_rod_putaway(Actor* actor, Game* game) {
    Player* player = (Player*)actor;
    Player_actor_Item_CulcAnimation_Base(actor);
    Player_actor_Item_Set_Value_forUki_putaway(actor);
    Player_actor_Item_Set_GyoeiScale_forUki_putaway(actor, player->nowMainIndex);
    return 0;
}

void Player_actor_Item_draw_net_After_main4_sao(void* arg, Game* game, SkeletonInfoR* keyframe, Gfx** jointShape, u8* jointFlags, s_xyz* jointRot, xyz_t* jointPos) {
    Matrix_Position_VecX(1050.0f, &((Player*)arg)->rodTopPos);
}

s32 func_808BF21C_jp(
    Game* game, SkeletonInfoR* skeleton, s32 joint,
    Gfx** shape, u8* flags, void* arg,
    s_xyz* rot, xyz_t* pos) {
    if (joint >= 0 && joint < 5) {
        if (D_808DF7E4_jp[joint] != NULL) {
            D_808DF7E4_jp[joint](
                arg, game, skeleton, shape, flags, rot, pos);
        }
    }

    return 1;
}

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/actors/player_actor/m_player/func_808BF288_jp.s")

s32 func_808BF360_jp(Actor* actor, Game* game) {
    return 0;
}

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/actors/player_actor/m_player/func_808BF374_jp.s")

/* GameCube Player_actor_Item_main; original N64 linker symbol retained. */
s32 func_808BF410_jp(Actor* actor, Game* game) {
    extern s32 (*D_808DF7F8_jp[])(Actor*, Game*);
    Player* player = (Player*)actor;
    s32 index = player->unk_0CFC;

    if (index >= 0 && index < 21) {
        Player_actor_Item_main_other_func1(actor, game);

        if (index == 0) {
            Player_actor_Item_Set_Command_forUki(actor, 0);
        } else {
            if (D_808DF7F8_jp[index] != NULL) {
                return D_808DF7F8_jp[index](actor, game);
            }
        }
    }

    return FALSE;
}


#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/actors/player_actor/m_player/func_808BF494_jp.s")

/* Native player draw and wash-car view, checked against N64 offsets.
 * The remainder of Player is intentionally not redefined here.
 */
enum {
    PLAYER_DRAW_JOINT_COUNT = 26,
    PLAYER_WASH_CAR_STATE = 82,
    PLAYER_WASH_CAR_EFFECT = 0x1E
};

typedef struct HandoverMatrixView {
    Actor actor;
    u8 unk_174[4];
    MtxF itemMatrix;
    s32 initMatrix;
} HandoverMatrixView;

#define Player_actor_draw_Before_head func_808BF6C8_jp

void Player_actor_draw_Before_head(Actor* actor, Game_Play* play UNUSED, SkeletonInfoR* kf UNUSED,
                                        Gfx** gfx UNUSED, u8* flag UNUSED, s_xyz* rot, xyz_t* pos UNUSED) {
    PlayerDrawWashView* player = (PlayerDrawWashView*)actor;
    s_xyz* headAngle = &player->headAngle;

    if (headAngle->x != 0 || headAngle->y != 0 || headAngle->z != 0) {
        Matrix_push();
        Matrix_mult(&MtxF_clear, MTXMODE_NEW);
        Matrix_softcv3_mult(&ZeroVec, rot);
        Matrix_RotateX(headAngle->x, MTXMODE_APPLY);
        Matrix_RotateY(headAngle->y, MTXMODE_APPLY);
        Matrix_to_rotate2_new(get_Matrix_now(), rot, 0);
        Matrix_pull();
    }
}

#define Player_actor_draw_Before func_808BF77C_jp
typedef void (*PlayerDrawJointProc)(Actor*, Game_Play*, SkeletonInfoR*, Gfx**, u8*, s_xyz*, xyz_t*);
extern PlayerDrawJointProc D_808DF8A0_jp[];
s32 Player_actor_draw_Before(Game_Play* play, SkeletonInfoR* kf, s32 joint, Gfx** gfx,
                             u8* flag, void* arg, s_xyz* rot, xyz_t* pos) {
    Actor* actor = (Actor*)arg;

    if (joint >= 0 && joint < PLAYER_DRAW_JOINT_COUNT && D_808DF8A0_jp[joint] != NULL) {
        D_808DF8A0_jp[joint](actor, play, kf, gfx, flag, rot, pos);
    }
    return TRUE;
}

#define Player_actor_draw_After_Culc_FootMarkPos func_808BF7E8_jp

void Player_actor_draw_After_Culc_FootMarkPos(xyz_t* pos, s_xyz* rot) {
    Matrix_Position_Zero(pos);
    Matrix_to_rotate_new(get_Matrix_now(), rot, 0);
}

#define Player_actor_draw_After_head func_808BF824_jp

void Player_actor_draw_After_head(Actor* actor, Game_Play* play UNUSED, SkeletonInfoR* kf UNUSED,
                                        Gfx** gfx UNUSED, u8* flag UNUSED, s_xyz* rot UNUSED, xyz_t* pos UNUSED) {
    PlayerDrawWashView* player = (PlayerDrawWashView*)actor;
    Matrix_Position_Zero(&player->headPosition);
}

#define Player_actor_draw_After_Lfoot3 func_808BF858_jp

void Player_actor_draw_After_Lfoot3(Actor* actor, Game_Play* play UNUSED, SkeletonInfoR* kf UNUSED,
                                        Gfx** gfx UNUSED, u8* flag UNUSED, s_xyz* rot UNUSED, xyz_t* pos UNUSED) {
    PlayerDrawWashView* player = (PlayerDrawWashView*)actor;
    Player_actor_draw_After_Culc_FootMarkPos(&player->leftFootPosition, &player->leftFootAngle);
}

#define Player_actor_draw_After_Larm2 func_808BF890_jp

void Player_actor_draw_After_Larm2(Actor* actor, Game_Play* play UNUSED, SkeletonInfoR* kf UNUSED,
                                        Gfx** gfx UNUSED, u8* flag UNUSED, s_xyz* rot UNUSED, xyz_t* pos UNUSED) {
    PlayerDrawWashView* player = (PlayerDrawWashView*)actor;

    if (player->itemMatrixSet) {
        HandoverMatrixView* item = (HandoverMatrixView*)common_data.clip.handoverClip->actor;
        if (item != NULL) {
            Matrix_get(&item->itemMatrix);
            item->initMatrix = TRUE;
        }
        player->itemMatrixSet = FALSE;
    }
    Matrix_Position_VecX(1100.0f, &player->leftHandPosition);
    Matrix_get(&player->leftHandMatrix);
}

#define Player_actor_draw_After_Rfoot3 func_808BF91C_jp

void Player_actor_draw_After_Rfoot3(Actor* actor, Game_Play* play UNUSED, SkeletonInfoR* kf UNUSED,
                                        Gfx** gfx UNUSED, u8* flag UNUSED, s_xyz* rot UNUSED, xyz_t* pos UNUSED) {
    PlayerDrawWashView* player = (PlayerDrawWashView*)actor;
    Player_actor_draw_After_Culc_FootMarkPos(&player->rightFootPosition, &player->rightFootAngle);
}

#define Player_actor_draw_After_feel func_808BF954_jp

void Player_actor_draw_After_feel(Actor* actor, Game_Play* play, SkeletonInfoR* kf UNUSED,
                      Gfx** gfx UNUSED, u8* flag UNUSED, s_xyz* rot UNUSED, xyz_t* pos UNUSED) {
    PlayerDrawWashView* player = (PlayerDrawWashView*)actor;
    Game* game = &play->state;
    xyz_t* feelPos = &player->feelPosition;

    Matrix_Position_Zero(feelPos);
    if (player->drawEffectIndex > 0) {
        common_data.clip.unk_090->unk_00(player->drawEffectIndex - 1, *feelPos, 2,
                                         actor->shape.rot.y, game, 0xFFFF, 0, 0);
        player->drawEffectIndex = 0;
    }
    if ((mPlib_get_player_actor_main_index(play) == 0x52) != FALSE) {
        Player_MainWashCar* wash = &player->washCar;
        if (wash->effectFlag) {
            common_data.clip.unk_090->unk_00(0x1E, *feelPos, 2, 0, game, 0xFFFF, 0, 0);
            wash->effectFlag = FALSE;
        }
    }
}

#define Player_actor_draw_After_hand func_808BFA84_jp

/* Unlike the later GameCube callback, N64 only records position and matrix. */
void Player_actor_draw_After_hand(Actor* actor, Game_Play* play UNUSED, SkeletonInfoR* kf UNUSED,
                                        Gfx** gfx UNUSED, u8* flag UNUSED, s_xyz* rot UNUSED, xyz_t* pos UNUSED) {
    PlayerDrawWashView* player = (PlayerDrawWashView*)actor;
    Matrix_Position_Zero(&player->rightHandPosition);
    Matrix_get(&player->rightHandMatrix);
}

#define Player_actor_draw_After func_808BFAC4_jp
extern PlayerDrawJointProc D_808DF908_jp[];
s32 Player_actor_draw_After(Game_Play* play, SkeletonInfoR* kf, s32 joint, Gfx** gfx,
                             u8* flag, void* arg, s_xyz* rot, xyz_t* pos) {
    Actor* actor = (Actor*)arg;

    if (joint >= 0 && joint < PLAYER_DRAW_JOINT_COUNT && D_808DF908_jp[joint] != NULL) {
        D_808DF908_jp[joint](actor, play, kf, gfx, flag, rot, pos);
    }
    return TRUE;
}

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/actors/player_actor/m_player/func_808BFB30_jp.s")

typedef struct Player_MainReturnDemo {
    f32 timer;
    f32 maxTimer;
    s32 prevMainIndex;
} Player_MainReturnDemo;

typedef struct Player_RequestReturnDemo {
    s32 prevMainIndex;
    f32 time;
    f32 morphSpeed;
} Player_RequestReturnDemo;

/* These original startup/return states share the same native state storage. */
typedef union Player_MainStartupState {
    f32 introTimer;
    Player_MainReturnDemo returnDemo;
} Player_MainStartupState;

typedef struct PlayerReturnView {
    /* 0x0000 */ Actor actor;
    /* 0x0174 */ u8 unk_0174[0xD10 - 0x174];
    /* 0x0D10 */ Player_MainStartupState state;
    /* 0x0D1C */ u8 unk_0D1C[0xD58 - 0xD1C];
    /* 0x0D58 */ Player_RequestReturnDemo returnRequest;
} PlayerReturnView;

/* The receive states share this original request record. */
typedef struct PlayerReceiveRequest {
    Actor* talkActor;
    s32 turnFlag;
    s32 prevMainIndex;
    u16 item;
    s32 surfaceFlag;
} PlayerReceiveRequest;

typedef struct PlayerGiveRequest {
    Actor* talkActor;
    s32 turnFlag;
    s32 prevMainIndex;
    u16 item;
    s32 mode;
    s32 presentFlag;
    s32 surfaceFlag;
} PlayerGiveRequest;

typedef struct PlayerReceiveView {
    Actor actor;
    u8 unk_0174[0xD10 - 0x174];
    PlayerReceiveRequest receive;
} PlayerReceiveView;

typedef char PlayerReceiveRecord_item_offset[((u32)&((PlayerReceiveRequest*)0)->item == 0xC) ? 1 : -1];
typedef char PlayerReceiveRecord_surface_offset[((u32)&((PlayerReceiveRequest*)0)->surfaceFlag == 0x10) ? 1 : -1];
typedef char PlayerReceiveView_state_offset[((u32)&((PlayerReceiveView*)0)->receive == 0xD10) ? 1 : -1];

typedef struct {
    xyz_t pos;
    u16 item;
} PlayerItemPositionRequest;

typedef struct {
    xyz_t pos;
    u16 item;
    Actor* hitActor;
} PlayerReflectScoopRequest;

typedef struct {
    xyz_t pos;
    u16 item;
    s32 value;
} PlayerPutawayScoopRequest;

typedef struct {
    s16 angle;
    s32 exchangeFlag;
} PlayerPutawayRodRequest;

typedef struct {
    f32 morphSpeed;
    s32 flags;
} PlayerLocomotionRequest;

typedef struct {
    s16 angle;
    xyz_t pos;
} PlayerTrainRequest;

typedef struct {
    u8 unk_00[0x30];
    s32 previousMainIndex;
    xyz_t pos;
    s16 angle;
} PlayerItemTransitionRequest;

typedef struct {
    s16 angle;
    xyz_t pos;
    s32 type;
    void* label;
} PlayerDoorRequest;

typedef struct {
    s32 furnitureIndex;
    s16 angle;
    xyz_t pos;
} PlayerPushRequest;

typedef struct {
    s32 furnitureIndex;
    s16 angle;
    xyz_t startPos;
    xyz_t endPos;
    xyz_t offset;
} PlayerPullRequest;

typedef struct {
    s32 furnitureIndex;
    s16 angle;
    xyz_t pos;
    s32 type;
} PlayerRotateFurnitureRequest;

typedef struct {
    s16 angle;
    xyz_t pos;
    s32 animationIndex;
} PlayerOpenFurnitureRequest;

typedef struct {
    f32 morphSpeed;
    xyz_t target;
    u16 item;
    s32 utX;
    s32 utZ;
} PlayerSwingAxeRequest;

typedef struct {
    f32 morphSpeed;
    xyz_t target;
    Actor* hitActor;
    u16 item;
} PlayerReflectAxeRequest;

typedef struct {
    f32 goalX;
    f32 goalZ;
    f32 speed;
    s32 waitFlag;
} PlayerDemoWalkRequest;

typedef struct {
    s32 type;
    PlayerReleaseInsectRequest data;
    Actor* actor;
} PlayerCreatureRequest;

typedef struct {
    Actor* talkActor;
    s32 turnFlag;
    s32 returnIndex;
    xyz_t pos;
    s16 angle;
} PlayerOctagonRequest;

typedef struct {
    xyz_t pos;
    s16 angle;
} PlayerPositionAngleRequest;

typedef struct {
    xyz_t target;
    u16 item;
    s32 utX;
    s32 utZ;
} PlayerShakeTreeRequest;

typedef struct {
    f32 startTime;
    s16 targetAngle;
    s8 flag;
    s32 axeFlag;
} PlayerShockRequest;

typedef struct {
    Actor* talkActor;
    s32 turnFlag;
    s32 previousMainIndex;
    u16 item;
    s32 clothIndex;
} PlayerChangeClothRequest;

typedef struct {
    xyz_t pos;
    f32 morphSpeed;
    s32 flags;
} PlayerWalkRequest;

typedef struct {
    s32 direction;
    s16 angle;
    xyz_t pos;
    s32 flags;
} PlayerLieBedRequest;

typedef struct {
    s16 angle;
    xyz_t pos;
    s32 furnitureIndex;
} PlayerSitdownRequest;

typedef struct {
    void* label;
    s32 wadeFlag;
} PlayerPushSnowballRequest;


typedef struct {
    xyz_t target;
    Actor* hitActor;
    u16 item;
} Player_MainReflectAxeNative;

typedef struct {
    xyz_t target;
    u16 item;
    Actor* hitActor;
} Player_MainReflectScoop;

typedef struct {
    xyz_t target;
    u16 item;
    s32 msgMode;
    s32 submenuFlag;
} Player_MainPickupExchange;

typedef struct {
    s32 isDemo;
} Player_MainOutdoor;

typedef char PlayerReflectAxe_actor_offset[
    (offsetof(Player_MainReflectAxeNative, hitActor) == 0xC) ? 1 : -1];

typedef char PlayerReflectAxe_item_offset[
    (offsetof(Player_MainReflectAxeNative, item) == 0x10) ? 1 : -1];

typedef char PlayerReflectScoop_actor_offset[
    (offsetof(Player_MainReflectScoop, hitActor) == 0x10) ? 1 : -1];

typedef char PlayerPickupExchange_mode_offset[
    (offsetof(Player_MainPickupExchange, msgMode) == 0x10) ? 1 : -1];

typedef char PlayerPickupExchange_submenu_offset[(offsetof(Player_MainPickupExchange, submenuFlag) == 0x14) ? 1 : -1];
typedef char PlayerReflectScoop_item_offset[(offsetof(Player_MainReflectScoop, item) == 0xC) ? 1 : -1];

#define Player_actor_setup_main_Sitdown_wait func_808C9AC8_jp
#define Player_actor_setup_main_Air_axe func_808CAA58_jp
#define Player_actor_setup_main_Fill_scoop func_808D0B60_jp
#define Player_actor_setup_main_Reflect_axe func_808CAE00_jp
#define Player_actor_setup_main_Reflect_scoop func_808D1380_jp
#define Player_actor_setup_main_Swing_axe func_808CA104_jp
#define Player_actor_setup_main_Shake_tree func_808D8B68_jp
#define Player_actor_setup_main_Demo_wait func_808D58BC_jp
#define Player_actor_setup_main_Fall func_808C3908_jp
#define Player_actor_setup_main_Pickup_exchange func_808C91C8_jp
#define Player_actor_setup_main_Outdoor func_808C4810_jp
typedef struct Player_MainReturnTalk {
    Actor* talkActor;
    s32 turnFlag;
    s32 retMainIndex;
} Player_MainReturnTalk;

typedef struct Player_MainTurnDash {
    s16 targetAngleY;
} Player_MainTurnDash;

typedef struct Player_MainPushPull {
    s32 ftrNo;
} Player_MainPushPull;

typedef struct Player_MainReleaseCreature {
    u8 unk_00[8];
    f32 timer;
} Player_MainReleaseCreature;

typedef struct Player_MainPickup {
    xyz_t targetPos;
    xyz_t itemPos;
    xyz_t itemOffset;
    f32 scale;
    f32 timer;
    u16 item;
    s32 exchangeFlag;
} Player_MainPickup;

typedef struct Player_MainPickupJump {
    xyz_t targetPos;
    xyz_t itemPos;
    u8 unk_18[0xC];
    f32 scale;
    u16 item;
    s32 furnitureFlag;
    s32 exchangeFlag;
} Player_MainPickupJump;

typedef struct Player_MainPickupFurniture {
    xyz_t targetPos;
    u8 unk_0C[0x1C];
    u16 item;
    s32 exchangeFlag;
} Player_MainPickupFurniture;

typedef char PlayerPickupItemCheck[
    (offsetof(Player_MainPickup, item) == 0x2C) ? 1 : -1];

typedef char PlayerPickupExchangeCheck[
    (offsetof(Player_MainPickup, exchangeFlag) == 0x30) ? 1 : -1];

typedef char PlayerPickupJumpExchangeCheck[
    (offsetof(Player_MainPickupJump, exchangeFlag) == 0x30) ? 1 : -1];

typedef char PlayerPickupFurnitureExchangeCheck[
    (offsetof(Player_MainPickupFurniture, exchangeFlag) == 0x2C) ? 1 : -1];

typedef char PlayerReleaseTimerCheck[
    (offsetof(Player_MainReleaseCreature, timer) == 8) ? 1 : -1];

typedef struct Player_MainPullNet {
    f32 timer;
    s32 alreadyCollected;
} Player_MainPullNet;

typedef struct Player_MainWaitBed {
    s32 flags;
} Player_MainWaitBed;

typedef struct Player_MainMessageTimer {
    f32 timer;
    s32 msgMode;
} Player_MainMessageTimer;

typedef struct Player_MainStrugglePitfall {
    f32 buttonPresses;
    f32 targetAnimSpeed;
} Player_MainStrugglePitfall;

typedef struct Player_MainRelaxRod {
    s32 beeFlag;
} Player_MainRelaxRod;

typedef struct Player_MainPushSnowball {
    void* label;
} Player_MainPushSnowball;

typedef struct Player_MainRotateFurnitureNative {
    u8 unk_00[0x10];
    s32 unk_10;
} Player_MainRotateFurnitureNative;

typedef char PlayerRotateFurnitureState_offset[(offsetof(Player_MainRotateFurnitureNative, unk_10) == 0x10) ? 1 : -1];
typedef char PlayerStrugglePitfallSpeed_offset[(offsetof(Player_MainStrugglePitfall, targetAnimSpeed) == 4) ? 1 : -1];
typedef char PlayerMessageTimerMode_offset[(offsetof(Player_MainMessageTimer, msgMode) == 4) ? 1 : -1];

typedef struct PlayerSnowballView {
    Actor actor;
    u8 unk_0174[0x1198 - 0x174];
    s32 crashSnowballForWade;
} PlayerSnowballView;
typedef char PlayerSnowballCrash_offset[(offsetof(PlayerSnowballView, crashSnowballForWade) == 0x1198) ? 1 : -1];

#define Player_actor_setup_main_Demo_geton_train_wait func_808D6720_jp
#define Player_actor_setup_main_Air_scoop func_808D21F8_jp
#define Player_actor_setup_main_Tired func_808D7D80_jp
#define Player_actor_setup_main_Ready_net func_808CB834_jp
#define Player_actor_setup_main_Ready_walk_net func_808CBB0C_jp
#define Player_actor_setup_main_Wait_bed func_808C6F54_jp
#define Player_actor_setup_main_Fail_emu func_808DD07C_jp
#define Player_actor_setup_main_Struggle_pitfall func_808DA0D0_jp
#define Player_actor_setup_main_Ready_rod func_808CDF78_jp
#define Player_actor_setup_main_Relax_rod func_808CEAA0_jp
#define Player_actor_setup_main_Vib_rod func_808CF144_jp
#define Player_actor_ChangeAnimation_Wade_snowball func_808C41D4_jp
#define Player_actor_CulcAnimation_Wade_snowball func_808C4260_jp
#define Player_actor_able_request_proc_index_fromWade_snowball_common func_808C4358_jp
#define Player_actor_request_proc_index_fromWade_snowball func_808C43C4_jp
#define Player_actor_main_Wade_snowball func_808C4458_jp
#define Player_actor_setup_main_Push_snowball func_808DC648_jp
#define Player_actor_settle_main_Standup_bed func_808C779C_jp
#define Player_actor_Set_FeelEffect_common func_808D373C_jp
#define Player_actor_settle_main_Give_wait func_808D4CAC_jp
#define Player_actor_settle_main_Release_creature func_808D7460_jp
#define Player_actor_add_calc_head_angle func_808D750C_jp
#define Player_actor_main_Wash_car func_808D7CE8_jp
#define Player_actor_settle_main func_808DD9B4_jp
/* Original overlapping requested-action fields at 0xD58. */
typedef struct PlayerTalkRequest {
    Actor* talkActor;
    s32 turnFlag;
    f32 morphSpeed;
    s32 umbrellaFlag;
} PlayerTalkRequest;
typedef char PlayerTalkRequestSizeCheck[(sizeof(PlayerTalkRequest) == 0x10) ? 1 : -1];

typedef struct PlayerRequestView {
    Actor actor;
    u8 unk_0174[0xD58 - 0x174];
    union {
        struct {
            s32 type;
            s32 startDemo;
        } outdoor;
        struct {
            s32 umbrellaFlag;
            s32 label;
        } demoWait;
        PlayerTalkRequest talk;
        PlayerReceiveRequest receive;
        PlayerGiveRequest give;
        s32 noticeNetAlreadyCollected;
        s32 wadeDirection;
        s32 sitdownFurnitureIndex;
        s32 putawayNetExchangeFlag;
        s32 demoWadeDirection;
        PlayerItemPositionRequest digScoop;
        PlayerItemPositionRequest putinScoop;
        PlayerItemPositionRequest getScoop;
        xyz_t fillScoop;
        xyz_t castRodTarget;
        PlayerReflectScoopRequest reflectScoop;
        PlayerPutawayScoopRequest putawayScoop;
        s16 noticeRodAngle;
        PlayerPutawayRodRequest putawayRod;
        PlayerItemPositionRequest pickupExchange;
        PlayerLocomotionRequest locomotion;
        s32 rollBedDirection;
        PlayerTrainRequest train;
        PlayerItemTransitionRequest itemTransition;
        PlayerDoorRequest door;
        PlayerPushRequest push;
        PlayerPullRequest pull;
        PlayerRotateFurnitureRequest rotateFurniture;
        PlayerOpenFurnitureRequest openFurniture;
        PlayerSwingAxeRequest swingAxe;
        f32 airAxeMorphSpeed;
        PlayerReflectAxeRequest reflectAxe;
        PlayerDemoWalkRequest demoWalk;
        PlayerCreatureRequest creature;
        PlayerOctagonRequest octagon;
        PlayerPositionAngleRequest throwMoney;
        PlayerPositionAngleRequest pray;
        PlayerPositionAngleRequest mailJump;
        PlayerShakeTreeRequest shakeTree;
        xyz_t readyPitfall;
        PlayerShockRequest shock;
        PlayerChangeClothRequest changeCloth;

        PlayerWalkRequest walk;
        PlayerLieBedRequest lieBed;
        PlayerSitdownRequest sitdown;
        PlayerPushSnowballRequest pushSnowball;

        s16 turnDashAngle;
    } request;
} PlayerRequestView;
typedef char PlayerRequestView_offset[(offsetof(PlayerRequestView, request) == 0xD58) ? 1 : -1];
typedef char PlayerPositionItem_offset[(offsetof(PlayerItemPositionRequest, item) == 0xC) ? 1 : -1];
typedef char PlayerReflectActor_offset[(offsetof(PlayerReflectScoopRequest, hitActor) == 0x10) ? 1 : -1];
typedef char PlayerPutawayScoopValue_offset[(offsetof(PlayerPutawayScoopRequest, value) == 0x10) ? 1 : -1];
typedef char PlayerPutawayRodFlag_offset[(offsetof(PlayerPutawayRodRequest, exchangeFlag) == 4) ? 1 : -1];
typedef char PlayerTrainPos_offset[(offsetof(PlayerTrainRequest, pos) == 4) ? 1 : -1];
typedef char PlayerItemTransitionIndex_offset[(offsetof(PlayerItemTransitionRequest, previousMainIndex) == 0x30) ? 1 : -1];
typedef char PlayerDoorPos_offset[
    (offsetof(PlayerDoorRequest, pos) == 0x04) ? 1 : -1];

typedef char PlayerPullOffset_offset[
    (offsetof(PlayerPullRequest, offset) == 0x20) ? 1 : -1];

typedef char PlayerSwingAxeItem_offset[
    (offsetof(PlayerSwingAxeRequest, item) == 0x10) ? 1 : -1];

typedef char PlayerReflectAxeItem_offset[
    (offsetof(PlayerReflectAxeRequest, item) == 0x14) ? 1 : -1];

typedef char PlayerCreatureActor_offset[
    (offsetof(PlayerCreatureRequest, actor) == 0x14) ? 1 : -1];

typedef char PlayerOctagonAngle_offset[
    (offsetof(PlayerOctagonRequest, angle) == 0x18) ? 1 : -1];

typedef char PlayerPositionAngle_offset[
    (offsetof(PlayerPositionAngleRequest, angle) == 0x0C) ? 1 : -1];

typedef char PlayerShockFlag_offset[
    (offsetof(PlayerShockRequest, flag) == 0x06) ? 1 : -1];

typedef char PlayerKnockDoorAngle_offset[
    (offsetof(PlayerItemTransitionRequest, angle) == 0x40) ? 1 : -1];

typedef char PlayerChangeClothIndex_offset[
    (offsetof(PlayerChangeClothRequest, clothIndex) == 0x10) ? 1 : -1];
typedef char PlayerWalkFlags_offset[(offsetof(PlayerWalkRequest, flags) == 0x10) ? 1 : -1];
typedef char PlayerLieBedFlags_offset[(offsetof(PlayerLieBedRequest, flags) == 0x14) ? 1 : -1];
typedef char PlayerSitdownFurniture_offset[(offsetof(PlayerSitdownRequest, furnitureIndex) == 0x10) ? 1 : -1];



#define Player_actor_request_main_dig_scoop_all func_808D01D0_jp
#define Player_actor_request_main_putin_scoop_all func_808D2458_jp
#define Player_actor_request_main_get_scoop_all func_808D2B7C_jp
#define Player_actor_request_main_fill_scoop_all func_808D0AE4_jp
#define Player_actor_request_main_cast_rod func_808CE3D0_jp
#define Player_actor_request_main_reflect_scoop_all func_808D12F0_jp
#define Player_actor_request_main_putaway_scoop_all func_808D283C_jp
#define Player_actor_request_main_putaway_rod func_808CFE6C_jp
#define Player_actor_request_main_pickup_exchange func_808C9134_jp
#define Player_actor_request_main_roll_bed func_808C7250_jp
#define Player_actor_request_main_demo_geton_train func_808D63C0_jp
#define Player_actor_request_main_demo_getoff_train func_808D6820_jp
#define Player_actor_request_main_takeout_item func_808D4E84_jp
#define Player_actor_request_main_putin_item func_808D53D0_jp
#define Player_actor_request_main_door func_808C44E8_jp
#define Player_actor_request_main_push func_808C5260_jp
#define Player_actor_request_main_pull func_808C5618_jp
#define Player_actor_request_main_rotate_furniture func_808C5B54_jp
#define Player_actor_request_main_open_furniture func_808C5F48_jp
#define Player_actor_request_main_swing_axe_all func_808CA060_jp
#define Player_actor_request_main_air_axe_all func_808CA9E4_jp
#define Player_actor_request_main_reflect_axe_all func_808CAD58_jp
#define Player_actor_request_main_demo_walk_all func_808D5C18_jp
#define Player_actor_request_main_release_creature_all func_808D71F8_jp
#define Player_actor_request_main_rotate_octagon_all func_808D7FE4_jp
#define Player_actor_request_main_throw_money_all func_808D8374_jp
#define Player_actor_request_main_shake_tree_all func_808D8AD0_jp
#define Player_actor_request_main_mail_jump_all func_808D93F0_jp
#define Player_actor_request_main_ready_pitfall_all func_808D99E4_jp
#define Player_actor_request_main_shock_all func_808DB628_jp
#define Player_actor_request_main_knock_door func_808DBB90_jp
#define Player_actor_request_main_change_cloth_all func_808DBFA8_jp
#define Player_actor_request_main_lie_bed func_808C6948_jp
#define Player_actor_request_main_sitdown func_808C9688_jp
#define Player_actor_request_main_stung_bee_all func_808DA88C_jp
#define Player_actor_request_main_push_snowball_all func_808DC594_jp
/* Original player startup and return-state routines; N64 state indices and timing retained. */
#define Player_actor_request_main_demo_wait_all func_808D5848_jp
#define Player_actor_request_main_notice_net func_808CD46C_jp
#define Player_actor_request_main_dma func_808BFEB8_jp
#define Player_actor_request_main_intro_all func_808C0188_jp
#define Player_actor_request_main_refuse func_808C0408_jp
#define Player_actor_request_main_refuse_pickup_all func_808C05D4_jp
#define Player_actor_request_main_return_demo_all func_808C0888_jp
#define Player_actor_request_main_return_outdoor_all func_808C0B24_jp
#define Player_actor_request_main_return_outdoor2_all func_808C0DB4_jp
#define Player_actor_setup_main_Dma func_808BFF08_jp
#define Player_actor_request_proc_index_fromDma func_808BFF28_jp
#define Player_actor_main_Dma func_808C0150_jp
#define Player_actor_setup_main_Intro func_808C01D8_jp
#define Player_actor_setup_main_Refuse func_808C0458_jp
#define Player_actor_setup_main_Refuse_pickup func_808C06AC_jp
#define Player_actor_setup_main_Return_demo func_808C08FC_jp
#define Player_actor_setup_main_Return_outdoor func_808C0BA0_jp
#define Player_actor_setup_main_Return_outdoor2 func_808C0E30_jp
#define Player_actor_CulcAnimation_Intro func_808C0260_jp
#define Player_actor_Movement_Intro func_808C0280_jp
#define Player_actor_ObjCheck_Intro func_808C02A0_jp
#define Player_actor_BGcheck_Intro func_808C02C0_jp
#define Player_actor_main_Intro func_808C037C_jp
#define Player_actor_CulcAnimation_Refuse func_808C0500_jp
#define Player_actor_Movement_Refuse func_808C04E0_jp
#define Player_actor_ObjCheck_Refuse func_808C0520_jp
#define Player_actor_BGcheck_Refuse func_808C0540_jp
#define Player_actor_main_Refuse func_808C0560_jp
#define Player_actor_CulcAnimation_Refuse_pickup func_808C0758_jp
#define Player_actor_Movement_Refuse_pickup func_808C0734_jp
#define Player_actor_ObjCheck_Refuse_pickup func_808C0778_jp
#define Player_actor_BGcheck_Refuse_pickup func_808C0798_jp
#define Player_actor_main_Refuse_pickup func_808C0808_jp
#define Player_actor_CulcAnimation_Return_demo func_808C0998_jp
#define Player_actor_Movement_Return_demo func_808C09B8_jp
#define Player_actor_ObjCheck_Return_demo func_808C09D8_jp
#define Player_actor_BGcheck_Return_demo func_808C09F8_jp
#define Player_actor_main_Return_demo func_808C0AA4_jp
#define Player_actor_CulcAnimation_Return_outdoor func_808C0C48_jp
#define Player_actor_Movement_Return_outdoor func_808C0C68_jp
#define Player_actor_ObjCheck_Return_outdoor func_808C0C88_jp
#define Player_actor_BGcheck_Return_outdoor func_808C0CA8_jp
#define Player_actor_main_Return_outdoor func_808C0D34_jp
#define Player_actor_CulcAnimation_Return_outdoor2 func_808C0ED8_jp
#define Player_actor_Movement_Return_outdoor2 func_808C0EF8_jp
#define Player_actor_ObjCheck_Return_outdoor2 func_808C0F18_jp
#define Player_actor_BGcheck_Return_outdoor2 func_808C0F38_jp
#define Player_actor_main_Return_outdoor2 func_808C0FE4_jp
#define Player_actor_ResetCameraPos_Intro func_808C02E0_jp
#define Player_actor_request_proc_index_fromIntro func_808C031C_jp
#define Player_actor_request_proc_index_fromRefuse_pickup func_808C07B8_jp
#define Player_actor_request_proc_index_fromReturn_demo func_808C0A18_jp
#define Player_actor_request_proc_index_fromReturn_outdoor2 func_808C0F58_jp
#define Player_actor_request_proc_index_fromReturn_outdoor func_808C0CC8_jp
#define Player_actor_Refuse_pickup_demo_ct func_808C0624_jp
extern void Player_actor_request_proc_index_fromDma(Actor*, Game*);
extern void Player_actor_Reinput_force_position_angle(Actor*, Game*);
extern void func_808B36F4_jp(Actor*);
extern void func_808B3648_jp(Actor*);
extern s32 func_808BF410_jp(Actor*, Game*);
extern void func_808B846C_jp(Actor*, s32, f32, s32*, s32*);
extern void func_800B36E0_jp(s32);
extern s32 func_800B370C_jp(void);
extern void func_800B3730_jp(s32);
extern f32 func_800DADE8_jp(f32, f32, f32, f32);
extern void func_808B4A44_jp(Actor*, Game*, s32, s32, f32, f32, f32, f32, s32, s32);
extern void func_808B84DC_jp(Actor*, s32, s32, s32, f32, f32, s32);
extern s32 func_8008EE6C_jp(void);
extern s32 Player_actor_request_main_push_snowball_all(Game*, void*, s32, s32);
extern void func_808B4924_jp(Actor*, Game*, s32, s32, f32, f32, f32, f32, s32);
extern s32 func_808C1064_jp(Game*, f32, s32, s32);
extern s32 Player_actor_request_main_demo_wait_all(Game*, s32, s32, s32);
extern s32 Camera2_request_main_normal(Game_Play*, s32, s32);
s32 Player_actor_request_main_dma(Game* game, s32 priority);
s32 Player_actor_request_main_intro_all(Game* game, s32 priority);
s32 Player_actor_request_main_refuse(Game* game, s32 priority);
s32 Player_actor_request_main_refuse_pickup_all(Game* game, s32 priority);
s32 Player_actor_request_main_return_demo_all(Game* game, s32 prevIndex, f32 time, s32 priority);
s32 Player_actor_request_main_return_outdoor_all(Game* game, s32 prevIndex, f32 time, f32 morphSpeed, s32 priority);
s32 Player_actor_request_main_return_outdoor2_all(Game* game, s32 prevIndex, f32 time, f32 morphSpeed, s32 priority);
void Player_actor_setup_main_Dma(Actor* actor, Game* game);
void Player_actor_main_Dma(Actor* actor, Game* game);
void Player_actor_setup_main_Intro(Actor* actor, Game* game);
void Player_actor_setup_main_Refuse(Actor* actor, Game* game);
void Player_actor_setup_main_Refuse_pickup(Actor* actor, Game* game);
void Player_actor_setup_main_Return_demo(Actor* actor, Game* game);
void Player_actor_setup_main_Return_outdoor(Actor* actor, Game* game);
void Player_actor_setup_main_Return_outdoor2(Actor* actor, Game* game);
void Player_actor_CulcAnimation_Intro(Actor* actor);
void Player_actor_Movement_Intro(Actor* actor);
void Player_actor_ObjCheck_Intro(Actor* actor, Game* game);
void Player_actor_BGcheck_Intro(Actor* actor);
void Player_actor_main_Intro(Actor* actor, Game* game);
void Player_actor_CulcAnimation_Refuse(Actor* actor);
void Player_actor_Movement_Refuse(Actor* actor);
void Player_actor_ObjCheck_Refuse(Actor* actor, Game* game);
void Player_actor_BGcheck_Refuse(Actor* actor);
void Player_actor_main_Refuse(Actor* actor, Game* game);
void Player_actor_CulcAnimation_Refuse_pickup(Actor* actor);
void Player_actor_Movement_Refuse_pickup(Actor* actor);
void Player_actor_ObjCheck_Refuse_pickup(Actor* actor, Game* game);
void Player_actor_BGcheck_Refuse_pickup(Actor* actor);
void Player_actor_main_Refuse_pickup(Actor* actor, Game* game);
void Player_actor_CulcAnimation_Return_demo(Actor* actor);
void Player_actor_Movement_Return_demo(Actor* actor);
void Player_actor_ObjCheck_Return_demo(Actor* actor, Game* game);
void Player_actor_BGcheck_Return_demo(Actor* actor);
void Player_actor_main_Return_demo(Actor* actor, Game* game);
void Player_actor_CulcAnimation_Return_outdoor(Actor* actor);
void Player_actor_Movement_Return_outdoor(Actor* actor);
void Player_actor_ObjCheck_Return_outdoor(Actor* actor, Game* game);
void Player_actor_BGcheck_Return_outdoor(Actor* actor);
void Player_actor_main_Return_outdoor(Actor* actor, Game* game);
void Player_actor_CulcAnimation_Return_outdoor2(Actor* actor);
void Player_actor_Movement_Return_outdoor2(Actor* actor);
void Player_actor_ObjCheck_Return_outdoor2(Actor* actor, Game* game);
void Player_actor_BGcheck_Return_outdoor2(Actor* actor);
void Player_actor_main_Return_outdoor2(Actor* actor, Game* game);
void Player_actor_ResetCameraPos_Intro(Game* game);
void Player_actor_request_proc_index_fromIntro(Actor* actor, Game* game);
void Player_actor_request_proc_index_fromRefuse_pickup(Actor* actor, Game* game);
void Player_actor_request_proc_index_fromReturn_demo(Actor* actor, Game* game);
void Player_actor_request_proc_index_fromReturn_outdoor2(Actor* actor, Game* game);
void Player_actor_request_proc_index_fromReturn_outdoor(Actor* actor, Game* game);
void Player_actor_Refuse_pickup_demo_ct(Actor* actor);

s32 Player_actor_request_main_dma(Game* game, s32 priority) {
    if (func_808B8874_jp(game, 0, priority) != FALSE) {
        func_808B3334_jp((Game_Play*)game, 0, priority);
        return TRUE;
    }
    return FALSE;
}

void Player_actor_setup_main_Dma(Actor* actor, Game* game) {
    func_808B3BD0_jp((Player*)actor, (Game_Play*)game);
}

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/actors/player_actor/m_player/func_808BFF28_jp.s")

void Player_actor_main_Dma(Actor* actor, Game* game) {
    Player_actor_Reinput_force_position_angle(actor, game);
    Player_actor_request_proc_index_fromDma(actor, game);
}

s32 Player_actor_request_main_intro_all(Game* game, s32 priority) {
    if (func_808B8874_jp(game, 1, priority) != FALSE) {
        func_808B3334_jp((Game_Play*)game, 1, priority);
        return TRUE;
    }
    return FALSE;
}

void Player_actor_setup_main_Intro(Actor* actor, Game* game) {
    Player* player = (Player*)actor;
    PlayerReturnView* state = (PlayerReturnView*)player;
    s32 animIndex;
    s32 partTableIndex;

    func_808B846C_jp(actor, 0, -5.0f,
                     &animIndex, &partTableIndex);

    state->state.introTimer = 0.0f;

    func_808B4924_jp(actor, game, 0, animIndex,
                     1.0f, 1.0f, 1.0, 0.0f, partTableIndex);
    func_808B3BD0_jp(player, (Game_Play*)game);
}

void Player_actor_CulcAnimation_Intro(Actor* actor) {
    f32 frame;
    func_808B488C_jp(actor, &frame);
}

void Player_actor_Movement_Intro(Actor* actor) {
    func_808B3C74_jp(actor);
}

void Player_actor_ObjCheck_Intro(Actor* actor, Game* game) {
    func_808B4DAC_jp(actor, game);
}

void Player_actor_BGcheck_Intro(Actor* actor) {
    Player_actor_BGcheck_common_type1(actor);
}

void Player_actor_ResetCameraPos_Intro(Game* game) {
    if (func_80060D58_jp((Game_Play*)game, 1) != 0) {
        Camera2_request_main_normal((Game_Play*)game, 1, 1);
    }
}

void Player_actor_request_proc_index_fromIntro(Actor* actor, Game* game) {
    PlayerReturnView* player = (PlayerReturnView*)actor;
    player->state.introTimer += 1.0f;
    if (player->state.introTimer >= 4.0f) {
        func_808C1064_jp(game, 0.0f, 0, 1);
    }
}

void Player_actor_main_Intro(Actor* actor, Game* game) {
    Player_actor_Movement_Intro(actor);
    Player_actor_Reinput_force_position_angle(actor, game);
    Player_actor_CulcAnimation_Intro(actor);
    Player_actor_recover_lean_angle(actor);
    func_808B36F4_jp(actor);
    Player_actor_ObjCheck_Intro(actor, game);
    Player_actor_BGcheck_Intro(actor);
    Player_actor_ResetCameraPos_Intro(game);
    func_808BF410_jp(actor, game);
    Player_actor_request_proc_index_fromIntro(actor, game);
}

s32 Player_actor_request_main_refuse(Game* game, s32 priority) {
    if (func_808B8874_jp(game, 2, priority) != FALSE) {
        func_808B3334_jp((Game_Play*)game, 2, priority);
        return TRUE;
    }
    return FALSE;
}

void Player_actor_setup_main_Refuse(Actor* actor, Game* game) {
    s32 animIndex;
    s32 partTableIndex;

    func_808B846C_jp(actor, 0, -5.0f, &animIndex, &partTableIndex);
    func_808B4924_jp(actor, game, 0, animIndex, 1.0f, 1.0f, 1.0, -5.0f, partTableIndex);
    func_808B3BD0_jp((Player*)actor, (Game_Play*)game);
}

void Player_actor_Movement_Refuse(Actor* actor) {
    func_808B3C74_jp(actor);
}

void Player_actor_CulcAnimation_Refuse(Actor* actor) {
    f32 frame;
    func_808B488C_jp(actor, &frame);
}

void Player_actor_ObjCheck_Refuse(Actor* actor, Game* game) {
    func_808B4DAC_jp(actor, game);
}

void Player_actor_BGcheck_Refuse(Actor* actor) {
    Player_actor_BGcheck_common_type2(actor);
}

void Player_actor_main_Refuse(Actor* actor, Game* game) {
    Player_actor_Movement_Refuse(actor);
    Player_actor_Reinput_force_position_angle(actor, game);
    Player_actor_CulcAnimation_Refuse(actor);
    Player_actor_recover_lean_angle(actor);
    func_808B36F4_jp(actor);
    Player_actor_ObjCheck_Refuse(actor, game);
    Player_actor_BGcheck_Refuse(actor);
    func_808BF410_jp(actor, game);
}

s32 Player_actor_request_main_refuse_pickup_all(Game* game, s32 priority) {
    if (func_808B8874_jp(game, 3, priority) != FALSE) {
        func_808B3334_jp((Game_Play*)game, 3, priority);
        return TRUE;
    }
    return FALSE;
}

void Player_actor_Refuse_pickup_demo_ct(Actor* actor UNUSED) {
    s32 message;
    Color_RGBA8 color;

    Player_actor_request_main_refuse_pickup_all((Game*)gamePT, 19);
    message = common_data.unk_10001 == 0 ? 0x17AD : 0x17AE;
    mDemo_Set_msg_num(message);
    mDemo_Set_talk_display_name(0);
    mDemo_Set_ListenAble();
    color.r = 255;
    color.g = 255;
    color.b = 20;
    color.a = 255;
    mDemo_Set_talk_window_color(&color);
}

void Player_actor_setup_main_Refuse_pickup(Actor* actor, Game* game) {
    s32 animIndex;
    s32 partTableIndex;

    func_808B846C_jp(actor, 0, -5.0f, &animIndex, &partTableIndex);
    func_808B4924_jp(actor, game, 0, animIndex, 1.0f, 1.0f, 1.0, -5.0f, partTableIndex);
    func_808B3BD0_jp((Player*)actor, (Game_Play*)game);
}

void Player_actor_Movement_Refuse_pickup(Actor* actor) {
    func_808B3C10_jp(actor, 0.55f);
}

void Player_actor_CulcAnimation_Refuse_pickup(Actor* actor) {
    f32 frame;
    func_808B488C_jp(actor, &frame);
}

void Player_actor_ObjCheck_Refuse_pickup(Actor* actor, Game* game) {
    func_808B4DAC_jp(actor, game);
}

void Player_actor_BGcheck_Refuse_pickup(Actor* actor) {
    Player_actor_BGcheck_common_type1(actor);
}

void Player_actor_request_proc_index_fromRefuse_pickup(Actor* actor, Game* game) {
    if (mDemo_Check(9, actor) == FALSE) {
        func_808B3648_jp(actor);
        func_808C1064_jp(game, -5.0f, 0, 1);
    }
}

void Player_actor_main_Refuse_pickup(Actor* actor, Game* game) {
    Player_actor_Movement_Refuse_pickup(actor);
    Player_actor_Reinput_force_position_angle(actor, game);
    Player_actor_CulcAnimation_Refuse_pickup(actor);
    Player_actor_recover_lean_angle(actor);
    func_808B36F4_jp(actor);
    Player_actor_ObjCheck_Refuse_pickup(actor, game);
    Player_actor_BGcheck_Refuse_pickup(actor);
    func_808BF410_jp(actor, game);
    Player_actor_request_proc_index_fromRefuse_pickup(actor, game);
}

s32 Player_actor_request_main_return_demo_all(Game* game, s32 prevIndex, f32 time, s32 priority) {
    if (func_808B8874_jp(game, 4, priority)) {
        PlayerReturnView* player = (PlayerReturnView*)get_player_actor_withoutCheck((Game_Play*)game);
        player->returnRequest.prevMainIndex = prevIndex;
        player->returnRequest.time = time;
        func_808B3334_jp((Game_Play*)game, 4, priority);
        return TRUE;
    }
    return FALSE;
}

void Player_actor_setup_main_Return_demo(Actor* actor, Game* game) {
    Player* player = (Player*)actor;
    Player_MainReturnDemo* state = &((PlayerReturnView*)player)->state.returnDemo;
    Player_RequestReturnDemo* req = &((PlayerReturnView*)player)->returnRequest;
    s32 animIndex;
    s32 partTableIndex;


    func_808B846C_jp(actor, 0, -5.0f,
                     &animIndex, &partTableIndex);

    state->timer = 0.0f;
    state->maxTimer = req->time;
    state->prevMainIndex = req->prevMainIndex;

    func_808B4924_jp(actor, game, 0, animIndex,
                     1.0f, 1.0f, 1.0, 0.0f, partTableIndex);
    func_808B3BD0_jp(player, (Game_Play*)game);
}

void Player_actor_CulcAnimation_Return_demo(Actor* actor) {
    f32 frame;
    func_808B488C_jp(actor, &frame);
}

void Player_actor_Movement_Return_demo(Actor* actor) {
    func_808B3C74_jp(actor);
}

void Player_actor_ObjCheck_Return_demo(Actor* actor, Game* game) {
    func_808B4DAC_jp(actor, game);
}

void Player_actor_BGcheck_Return_demo(Actor* actor) {
    Player_actor_BGcheck_common_type1(actor);
}

void Player_actor_request_proc_index_fromReturn_demo(
    Actor* actor, Game* game) {
    Player* player = (Player*)actor;
    Player_MainReturnDemo* state =
        (Player_MainReturnDemo*)&player->mainIndexData;
    f32 maxTimer = state->maxTimer;
    s32 prev = state->prevMainIndex;

    state->timer += 1.0f;

    if (state->timer >= maxTimer) {
        if (prev != 73) {
            if (func_808C1064_jp(game, -5.0f, 0, 1)) {
                return;
            }
        } else {
            Player_actor_request_main_demo_wait_all(
                game, FALSE, 0, 19);
        }
    }
}

void Player_actor_main_Return_demo(Actor* actor, Game* game) {
    Player_actor_Movement_Return_demo(actor);
    Player_actor_Reinput_force_position_angle(actor, game);
    Player_actor_CulcAnimation_Return_demo(actor);
    Player_actor_recover_lean_angle(actor);
    func_808B36F4_jp(actor);
    Player_actor_ObjCheck_Return_demo(actor, game);
    Player_actor_BGcheck_Return_demo(actor);
    func_808BF410_jp(actor, game);
    Player_actor_request_proc_index_fromReturn_demo(actor, game);
}

s32 Player_actor_request_main_return_outdoor_all(Game* game, s32 prevIndex, f32 time, f32 morphSpeed, s32 priority) {
    if (func_808B8874_jp(game, 5, priority)) {
        PlayerReturnView* player = (PlayerReturnView*)get_player_actor_withoutCheck((Game_Play*)game);
        player->returnRequest.prevMainIndex = prevIndex;
        player->returnRequest.time = time;
        player->returnRequest.morphSpeed = morphSpeed;
        func_808B3334_jp((Game_Play*)game, 5, priority);
        return TRUE;
    }
    return FALSE;
}

void Player_actor_setup_main_Return_outdoor(Actor* actor, Game* game) {
    Player* player = (Player*)actor;
    Player_MainReturnDemo* state = &((PlayerReturnView*)player)->state.returnDemo;
    Player_RequestReturnDemo* req = &((PlayerReturnView*)player)->returnRequest;
    s32 animIndex;
    s32 partTableIndex;
    f32 morphSpeed = ((PlayerReturnView*)player)->returnRequest.morphSpeed;


    func_808B846C_jp(actor, 0, -5.0f,
                     &animIndex, &partTableIndex);

    state->timer = 0.0f;
    state->maxTimer = req->time;
    state->prevMainIndex = req->prevMainIndex;

    func_808B4924_jp(actor, game, 0, animIndex,
                     1.0f, 1.0f, 1.0, morphSpeed, partTableIndex);
    func_808B3BD0_jp(player, (Game_Play*)game);
}

void Player_actor_CulcAnimation_Return_outdoor(Actor* actor) {
    f32 frame;
    func_808B488C_jp(actor, &frame);
}

void Player_actor_Movement_Return_outdoor(Actor* actor) {
    func_808B3C74_jp(actor);
}

void Player_actor_ObjCheck_Return_outdoor(Actor* actor, Game* game) {
    func_808B4DAC_jp(actor, game);
}

void Player_actor_BGcheck_Return_outdoor(Actor* actor) {
    Player_actor_BGcheck_common_type1(actor);
}

void func_808C0CC8_jp(Actor* actor, Game* game) {
    Game* game_play = game;
    Player* player = (Player*)actor;
    Player_MainReturnDemo* state =
        (Player_MainReturnDemo*)&player->mainIndexData;
    f32 maxTimer = state->maxTimer;
    s32 previous = state->prevMainIndex;

    state->timer += 1.0f;

    if (state->timer >= maxTimer) {
        Player_actor_request_main_return_outdoor2_all(
            game_play, previous, 3.0f, -5.0f, 1);
    }
}

void Player_actor_main_Return_outdoor(Actor* actor, Game* game) {
    Player_actor_Movement_Return_outdoor(actor);
    Player_actor_Reinput_force_position_angle(actor, game);
    Player_actor_CulcAnimation_Return_outdoor(actor);
    Player_actor_recover_lean_angle(actor);
    func_808B36F4_jp(actor);
    Player_actor_ObjCheck_Return_outdoor(actor, game);
    Player_actor_BGcheck_Return_outdoor(actor);
    func_808BF410_jp(actor, game);
    Player_actor_request_proc_index_fromReturn_outdoor(actor, game);
}

s32 Player_actor_request_main_return_outdoor2_all(Game* game, s32 prevIndex, f32 time, f32 morphSpeed, s32 priority) {
    if (func_808B8874_jp(game, 6, priority)) {
        PlayerReturnView* player = (PlayerReturnView*)get_player_actor_withoutCheck((Game_Play*)game);
        player->returnRequest.prevMainIndex = prevIndex;
        player->returnRequest.time = time;
        player->returnRequest.morphSpeed = morphSpeed;
        func_808B3334_jp((Game_Play*)game, 6, priority);
        return TRUE;
    }
    return FALSE;
}

void Player_actor_setup_main_Return_outdoor2(Actor* actor, Game* game) {
    Player* player = (Player*)actor;
    Player_MainReturnDemo* state = &((PlayerReturnView*)player)->state.returnDemo;
    Player_RequestReturnDemo* req = &((PlayerReturnView*)player)->returnRequest;
    s32 animIndex;
    s32 partTableIndex;
    f32 morphSpeed = ((PlayerReturnView*)player)->returnRequest.morphSpeed;


    func_808B846C_jp(actor, 0, -5.0f,
                     &animIndex, &partTableIndex);

    state->timer = 0.0f;
    state->maxTimer = req->time;
    state->prevMainIndex = req->prevMainIndex;

    func_808B4924_jp(actor, game, 0, animIndex,
                     1.0f, 1.0f, 1.0, morphSpeed, partTableIndex);
    func_808B3BD0_jp(player, (Game_Play*)game);
}

void Player_actor_CulcAnimation_Return_outdoor2(Actor* actor) {
    f32 frame;
    func_808B488C_jp(actor, &frame);
}

void Player_actor_Movement_Return_outdoor2(Actor* actor) {
    func_808B3C74_jp(actor);
}

void Player_actor_ObjCheck_Return_outdoor2(Actor* actor, Game* game) {
    func_808B4DAC_jp(actor, game);
}

void Player_actor_BGcheck_Return_outdoor2(Actor* actor) {
    Player_actor_BGcheck_common_type1(actor);
}

void Player_actor_request_proc_index_fromReturn_outdoor2(
    Actor* actor, Game* game) {
    Player* player = (Player*)actor;
    Player_MainReturnDemo* state =
        (Player_MainReturnDemo*)&player->mainIndexData;
    f32 maxTimer = state->maxTimer;
    s32 prev = state->prevMainIndex;

    state->timer += 1.0f;

    if (state->timer >= maxTimer) {
        if (prev != 73) {
            if (func_808C1064_jp(game, -5.0f, 0, 1)) {
                return;
            }
        } else {
            Player_actor_request_main_demo_wait_all(
                game, FALSE, 0, 19);
        }
    }
}

void Player_actor_main_Return_outdoor2(Actor* actor, Game* game) {
    Player_actor_Movement_Return_outdoor2(actor);
    Player_actor_Reinput_force_position_angle(actor, game);
    Player_actor_CulcAnimation_Return_outdoor2(actor);
    Player_actor_recover_lean_angle(actor);
    func_808B36F4_jp(actor);
    Player_actor_ObjCheck_Return_outdoor2(actor, game);
    Player_actor_BGcheck_Return_outdoor2(actor);
    func_808BF410_jp(actor, game);
    Player_actor_request_proc_index_fromReturn_outdoor2(actor, game);
}

/* Native locomotion state functions, named from corresponding GameCube source. */
#define Player_actor_request_main_wait_all func_808C1064_jp
#define Player_actor_request_main_walk_all func_808C13F0_jp
#define Player_actor_request_main_run_all func_808C1E5C_jp
#define Player_actor_request_main_dash_all func_808C2300_jp
#define Player_actor_request_main_fall_all func_808C3888_jp
#define Player_actor_setup_main_Walk_common func_808C14B0_jp
#define Player_actor_setup_main_Run_common func_808C1EDC_jp
#define Player_actor_CulcAnimation_Walk func_808C1678_jp
#define Player_actor_SetEffect_Walk func_808C1790_jp
#define Player_actor_Movement_Walk func_808C191C_jp
#define Player_actor_SetEffect_Dash func_808C2630_jp
#define Player_actor_request_proc_index_fromDash_common func_808C2994_jp
#define Player_actor_SetEffect_Tumble func_808C2F88_jp
#define Player_actor_request_main_turn_dash func_808C3464_jp
#define Player_actor_setup_main_Turn_dash_common func_808C3504_jp
#define Player_actor_request_main_wade func_808C3B50_jp
#define Player_actor_setup_main_Wade_common func_808C3BE4_jp
#define Player_actor_request_main_wait_from_submenu func_808C10E4_jp
#define Player_actor_Movement_Wait func_808C11EC_jp
#define Player_actor_CulcAnimation_Wait func_808C1210_jp
#define Player_actor_ObjCheck_Wait func_808C1230_jp
#define Player_actor_ObjCheck_Walk func_808C1C08_jp
#define Player_actor_ObjCheck_Run func_808C20B8_jp
#define Player_actor_ObjCheck_Dash func_808C2808_jp
#define Player_actor_ObjCheck_Tumble func_808C30A4_jp
#define Player_actor_ObjCheck_Turn_dash func_808C3748_jp
#define Player_actor_ObjCheck_Fall func_808C39F4_jp
#define Player_actor_BGcheck_Wait func_808C1250_jp
#define Player_actor_BGcheck_Walk func_808C1C28_jp
#define Player_actor_BGcheck_Run func_808C20D8_jp
#define Player_actor_BGcheck_Dash func_808C2828_jp
#define Player_actor_BGcheck_Tumble func_808C30C4_jp
#define Player_actor_BGcheck_Turn_dash func_808C3768_jp
#define Player_actor_BGcheck_Fall func_808C3A14_jp
#define Player_actor_request_proc_index_fromWait func_808C1270_jp
#define Player_actor_main_Wait func_808C1370_jp
#define Player_actor_setup_main_Walk func_808C15D8_jp
#define Player_actor_setup_main_Run func_808C1FC4_jp
#define Player_actor_setup_main_Turn_dash func_808C3610_jp
#define Player_actor_setup_main_Wade func_808C3D2C_jp
#define Player_actor_settle_main_Walk func_808C15F8_jp
#define Player_actor_SearchAnimation_Walk func_808C18C0_jp
#define Player_actor_SearchAnimation_Run func_808C203C_jp
#define Player_actor_SearchAnimation_Dash func_808C278C_jp
#define Player_actor_CulcAnimation_Run func_808C1FE4_jp
#define Player_actor_SetEffect_Run func_808C200C_jp
#define Player_actor_Movement_Run func_808C2098_jp
#define Player_actor_CulcAnimation_Dash func_808C2468_jp
#define Player_actor_Movement_Dash func_808C27E8_jp
#define Player_actor_request_proc_index_fromRun func_808C223C_jp
#define Player_actor_request_proc_index_fromDash func_808C2B78_jp
#define Player_actor_request_proc_index_fromRun_common func_808C20F8_jp
#define Player_actor_request_proc_index_fromWalk func_808C1C48_jp
#define Player_actor_main_Walk func_808C1DB8_jp
#define Player_actor_main_Run func_808C225C_jp
#define Player_actor_main_Dash func_808C2B98_jp
#define Player_actor_request_main_tumble func_808C2C3C_jp
#define Player_actor_request_main_tumble_getup func_808C31BC_jp
#define Player_actor_Get_PlayerAnimeIndex_fromItemKind_Tumble func_808C2D4C_jp
#define Player_actor_Get_PlayerAnimeIndex_fromItemKind_Tumble_getup func_808C32CC_jp
#define Player_actor_Movement_Tumble func_808C2ECC_jp
#define Player_actor_recover_lean_angle_Tumble func_808C2EF0_jp
#define Player_actor_CulcAnimation_Tumble func_808C2F68_jp
#define Player_actor_SearchAnimation_Tumble func_808C305C_jp
#define Player_actor_request_proc_index_fromTumble func_808C30E4_jp
#define Player_actor_main_Tumble func_808C3114_jp
#define Player_actor_request_proc_index_fromTumble_getup func_808C33A0_jp
#define Player_actor_main_Tumble_getup func_808C33E0_jp
#define Player_actor_request_main_turn_dash_all func_808C34CC_jp
#define Player_actor_Movement_Turn_dash func_808C36C4_jp
#define Player_actor_CulcAnimation_Turn_dash func_808C3728_jp
#define Player_actor_request_proc_index_fromTurn_dash_common func_808C3788_jp
#define Player_actor_request_proc_index_fromTurn_dash func_808C37D0_jp
#define Player_actor_ChangeDirection_Turn_dash func_808C36E8_jp
#define Player_actor_main_Turn_dash func_808C37F0_jp
#define Player_actor_CulcAnimation_Fall func_808C39B4_jp
#define Player_actor_Movement_Fall func_808C39D4_jp
#define Player_actor_request_proc_index_fromFall_common func_808C3A34_jp
#define Player_actor_request_proc_index_fromFall func_808C3AB0_jp
#define Player_actor_main_Fall func_808C3AD0_jp
#define Player_actor_request_main_wade_all func_808C3BB8_jp
#define Player_actor_CulcAnimation_Wade func_808C3D70_jp
extern s32 Player_actor_request_main_wait_all(Game*, f32, s32, s32);
extern s32 Player_actor_request_main_walk_all(Game*, xyz_t*, f32, s32, s32);
extern s32 Player_actor_request_main_run_all(Game*, f32, s32, s32);
extern s32 Player_actor_request_main_dash_all(Game*, f32, s32, s32);
extern s32 Player_actor_request_main_fall_all(Game*, f32, s32, s32);
extern void Player_actor_setup_main_Walk_common(Actor*, Game*);
extern void Player_actor_setup_main_Run_common(Actor*, Game*);
extern void Player_actor_CulcAnimation_Walk(Actor*, f32, f32*);
extern void Player_actor_SetEffect_Walk(Actor*, Game*, f32, f32);
extern void Player_actor_Movement_Walk(Actor*, Game*, f32*);
extern void Player_actor_SetEffect_Dash(Actor*, Game*, f32, f32);
extern void Player_actor_request_proc_index_fromDash_common(Actor*, Game*);
extern void Player_actor_SetEffect_Tumble(Actor*, Game*, s32);
extern s32 Player_actor_request_main_turn_dash(Game*, s16, s32);
extern void Player_actor_setup_main_Turn_dash_common(Actor*, Game*);
extern s32 Player_actor_request_main_wade(Game*, s32, s32);
extern void Player_actor_setup_main_Wade_common(Actor*, Game*);
extern void Player_actor_set_lean_angle(Actor*);
extern void func_808B3828_jp(Actor*);
extern s32 func_808B8114_jp(Actor*, Game*, s32);
extern s32 func_808B7CDC_jp(Game*, s32);
extern s32 func_808B89F8_jp(Game*, s32);
extern s32 Player_actor_CheckAndRequest_main_shake_tree_all(Game*);
extern void func_808BBFD4_jp(Game*);
extern s32 func_808CB7E4_jp(Game*, s32);
extern s32 func_808CDF28_jp(Game*, s32);
extern s32 func_808B482C_jp(Actor*);
extern s8 D_808DF9D0_jp[];
extern s8 D_808DF9F4_jp[];
extern s32 Player_actor_ChangeDirection_Turn_dash(Actor*);
void Player_actor_request_main_wait_from_submenu(Actor* actor, Game* game);
void Player_actor_Movement_Wait(Actor* actor);
void Player_actor_CulcAnimation_Wait(Actor* actor);
void Player_actor_ObjCheck_Wait(Actor* actor, Game* game);
void Player_actor_ObjCheck_Walk(Actor* actor, Game* game);
void Player_actor_ObjCheck_Run(Actor* actor, Game* game);
void Player_actor_ObjCheck_Dash(Actor* actor, Game* game);
void Player_actor_ObjCheck_Tumble(Actor* actor, Game* game);
void Player_actor_ObjCheck_Turn_dash(Actor* actor, Game* game);
void Player_actor_ObjCheck_Fall(Actor* actor, Game* game);
void Player_actor_BGcheck_Wait(Actor* actor);
void Player_actor_BGcheck_Walk(Actor* actor);
void Player_actor_BGcheck_Run(Actor* actor);
void Player_actor_BGcheck_Dash(Actor* actor);
void Player_actor_BGcheck_Tumble(Actor* actor);
void Player_actor_BGcheck_Turn_dash(Actor* actor);
void Player_actor_BGcheck_Fall(Actor* actor);
void Player_actor_request_proc_index_fromWait(Actor* actor, Game* game);
void Player_actor_main_Wait(Actor* actor, Game* game);
void Player_actor_setup_main_Walk(Actor* actor, Game* game);
void Player_actor_setup_main_Run(Actor* actor, Game* game);
void Player_actor_setup_main_Turn_dash(Actor* actor, Game* game);
void Player_actor_setup_main_Wade(Actor* actor, Game* game);
void Player_actor_settle_main_Walk(Actor* actor, Game* game);
void Player_actor_SearchAnimation_Walk(Actor* actor, Game* game, f32 frame);
void Player_actor_SearchAnimation_Run(Actor* actor, Game* game, f32 frame);
void Player_actor_SearchAnimation_Dash(Actor* actor, Game* game, f32 frame);
void Player_actor_CulcAnimation_Run(Actor* actor, f32 speed, f32* frame);
void Player_actor_SetEffect_Run(Actor* actor, Game* game, f32 leftFrame, f32 rightFrame);
void Player_actor_Movement_Run(Actor* actor, Game* game, f32* frame);
void Player_actor_CulcAnimation_Dash(Actor* actor, f32 speed, f32* frame);
void Player_actor_Movement_Dash(Actor* actor, Game* game, f32* frame);
void Player_actor_request_proc_index_fromRun(Actor* actor, Game* game);
void Player_actor_request_proc_index_fromDash(Actor* actor, Game* game);
void Player_actor_request_proc_index_fromRun_common(Actor* actor, Game* game);
void Player_actor_request_proc_index_fromWalk(Actor* actor, Game* game);
void Player_actor_main_Walk(Actor* actor, Game* game);
void Player_actor_main_Run(Actor* actor, Game* game);
void Player_actor_main_Dash(Actor* actor, Game* game);
s32 Player_actor_request_main_tumble(Game* game, s32 priority);
s32 Player_actor_request_main_tumble_getup(Game* game, s32 priority);
s32 Player_actor_Get_PlayerAnimeIndex_fromItemKind_Tumble(s32 kind);
s32 Player_actor_Get_PlayerAnimeIndex_fromItemKind_Tumble_getup(s32 kind);
s32 Player_actor_Movement_Tumble(Actor* actor);
void Player_actor_recover_lean_angle_Tumble(Actor* actor);
s32 Player_actor_CulcAnimation_Tumble(Actor* actor, f32* frame);
void Player_actor_SearchAnimation_Tumble(Actor* actor, Game* game, s32 calc, f32 frame);
void Player_actor_request_proc_index_fromTumble(Game* game, s32 stopped, s32 calc);
void Player_actor_main_Tumble(Actor* actor, Game* game);
void Player_actor_request_proc_index_fromTumble_getup(Actor* actor, Game* game, s32 calc);
void Player_actor_main_Tumble_getup(Actor* actor, Game* game);
s32 Player_actor_request_main_turn_dash_all(Game* game, s16 angle, s32 priority);
s32 Player_actor_Movement_Turn_dash(Actor* actor);
s32 Player_actor_CulcAnimation_Turn_dash(Actor* actor);
void Player_actor_request_proc_index_fromTurn_dash_common(Actor* actor, Game* game, s32 stopped, s32 direction);
void Player_actor_request_proc_index_fromTurn_dash(Actor* actor, Game* game, s32 stopped, s32 direction);
void Player_actor_main_Turn_dash(Actor* actor, Game* game);
void Player_actor_CulcAnimation_Fall(Actor* actor);
void Player_actor_Movement_Fall(Actor* actor);
void Player_actor_request_proc_index_fromFall_common(Actor* actor, Game* game);
void Player_actor_request_proc_index_fromFall(Actor* actor, Game* game);
void Player_actor_main_Fall(Actor* actor, Game* game);
s32 Player_actor_request_main_wade_all(Game* game, s32 dir, s32 priority);
void Player_actor_CulcAnimation_Wade(Actor* actor);

s32 Player_actor_request_main_wait_all(Game* game, f32 morphSpeed, s32 flags, s32 priority) {
    if (func_808B8874_jp(game, 7, priority)) {
        PlayerRequestView* player =
            (PlayerRequestView*)get_player_actor_withoutCheck((Game_Play*)game);
        PlayerLocomotionRequest* request = &player->request.locomotion;

        func_808B3334_jp((Game_Play*)game, 7, priority);
        request->morphSpeed = morphSpeed;
        request->flags = flags;
        return TRUE;
    }
    return FALSE;
}

void Player_actor_request_main_wait_from_submenu(Actor* actor, Game* game) {
    Player_actor_request_main_wait_all(game, -5.0f, 0, 31);
}

/* GameCube Player_actor_setup_main_Wait; native N64 state and animation values. */
void func_808C1118_jp(Actor* actor, Game* game) {
    Player* player = (Player*)actor;
    PlayerLocomotionRequest* req =
        &((PlayerRequestView*)actor)->request.locomotion;
    f32 speed = req->morphSpeed;
    s32 flags = req->flags;
    s32 animIndex;
    s32 partTableIndex;

    func_808B846C_jp(actor, 0, -(speed >= 0.0f ? speed : -speed),
                     &animIndex, &partTableIndex);
    func_808B4924_jp(actor, game, 0, animIndex,
                     1.0f, 1.0f, 1.0, speed, partTableIndex);

    if (flags & 1) {
        func_808B90C8_jp(actor, game);
    }
    func_808B3BD0_jp(player, (Game_Play*)game);
}

void Player_actor_Movement_Wait(Actor* actor) {
    func_808B3C10_jp(actor, 0.55f);
}

void Player_actor_CulcAnimation_Wait(Actor* actor) {
    f32 frame;
    func_808B488C_jp(actor, &frame);
}

void Player_actor_ObjCheck_Wait(Actor* actor, Game* game) {
    func_808B4DAC_jp(actor, game);
}

void Player_actor_BGcheck_Wait(Actor* actor) {
    Player_actor_BGcheck_common_type1(actor);
}

void Player_actor_request_proc_index_fromWait(Actor* actor, Game* game) {
    if (!actor->colCheck.colResult.onGround) {
        Player_actor_request_main_fall_all(game, -5.0f, 1, 1);
    }
    func_808B7CDC_jp(game, 4);
    if (Player_actor_CheckController_forNet(game)) {
        func_808CB7E4_jp(game, 4);
    }
    if (Player_actor_CheckController_forRod(game)) {
        func_808CDF28_jp(game, 4);
    }
    func_808B89F8_jp(game, 4);
    func_808B7DD8_jp(game, 4);
    Player_actor_CheckAndRequest_main_shake_tree_all(game);
    if (Player_actor_GetController_move_percentX() || Player_actor_GetController_move_percentY()) {
        Player_actor_request_main_walk_all(game, NULL, -5.0f, 4, 1);
    }
    func_808BBFD4_jp(game);
}

void Player_actor_main_Wait(Actor* actor, Game* game) {
    Player_actor_Movement_Wait(actor);
    Player_actor_Reinput_force_position_angle(actor, game);
    Player_actor_CulcAnimation_Wait(actor);
    Player_actor_recover_lean_angle(actor);
    func_808B36F4_jp(actor);
    Player_actor_ObjCheck_Wait(actor, game);
    Player_actor_BGcheck_Wait(actor);
    func_808BF410_jp(actor, game);
    Player_actor_request_proc_index_fromWait(actor, game);
}

s32 Player_actor_request_main_walk_all(Game* game, xyz_t* pos, f32 morphSpeed, s32 flags, s32 priority) {
    if (func_808B8874_jp(game, 8, priority)) {
        PlayerRequestView* player = (PlayerRequestView*)get_player_actor_withoutCheck((Game_Play*)game);
        PlayerWalkRequest* request = &player->request.walk;
        if (flags & 2) {
            if (pos != NULL) {
                request->pos = *pos;
            } else {
                request->pos.x = 0.0f;
                request->pos.y = 0.0f;
                request->pos.z = 0.0f;
            }
        }
        request->morphSpeed = morphSpeed;
        request->flags = flags;
        func_808B3334_jp((Game_Play*)game, 8, priority);
        return TRUE;
    }
    return FALSE;
}

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/actors/player_actor/m_player/func_808C14B0_jp.s")

void Player_actor_setup_main_Walk(Actor* actor, Game* game) {
    Player_actor_setup_main_Walk_common(actor, game);
}

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/actors/player_actor/m_player/func_808C15F8_jp.s")

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/actors/player_actor/m_player/func_808C1678_jp.s")

void Player_actor_SetEffect_Walk(Actor* actor, Game* game,
                                 f32 leftFrame, f32 rightFrame) {
    PlayerDrawWashView* player = (PlayerDrawWashView*)actor;
    SkeletonInfoR* skeleton = &player->skeletonInfo0;
    FrameControl* fc = &skeleton->frameControl;

    if (func_808B5844_jp(fc, leftFrame) != FALSE) {
        common_data.clip.unk_090->unk_00(
            0x44, player->leftFootPosition, 2,
            player->leftFootAngle.y, game, 0xFFFF,
            actor->colCheck.colResult.unk5, 0);
    } else if (func_808B5844_jp(fc, rightFrame) != FALSE) {
        common_data.clip.unk_090->unk_00(
            0x44, player->rightFootPosition, 2,
            player->rightFootAngle.y, game, 0xFFFF,
            actor->colCheck.colResult.unk5, 0);
    }
}

void Player_actor_SearchAnimation_Walk(Actor* actor, Game* game, f32 frame) {
    if (!func_808B5698_jp(actor, frame)) {
        func_808B9594_jp(actor, game, FALSE, FALSE);
        Player_actor_SetEffect_Walk(actor, game, 1.0f, 9.0f);
    }
}

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/actors/player_actor/m_player/func_808C191C_jp.s")

void Player_actor_ObjCheck_Walk(Actor* actor, Game* game) {
    func_808B4DAC_jp(actor, game);
}

void Player_actor_BGcheck_Walk(Actor* actor) {
    Player_actor_BGcheck_common_type1(actor);
}

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/actors/player_actor/m_player/func_808C1C48_jp.s")

void Player_actor_main_Walk(Actor* actor, Game* game) {
    f32 speed;
    f32 frame;
    Player_actor_Movement_Walk(actor, game, &speed);
    Player_actor_Reinput_force_position_angle(actor, game);
    Player_actor_CulcAnimation_Walk(actor, speed, &frame);
    Player_actor_SearchAnimation_Walk(actor, game, frame);
    Player_actor_set_lean_angle(actor);
    func_808B36F4_jp(actor);
    Player_actor_ObjCheck_Walk(actor, game);
    Player_actor_BGcheck_Walk(actor);
    func_808BF410_jp(actor, game);
    Player_actor_request_proc_index_fromWalk(actor, game);
}

s32 Player_actor_request_main_run_all(Game* game, f32 morphSpeed, s32 flags, s32 priority) {
    if (func_808B8874_jp(game, 9, priority)) {
        PlayerRequestView* player = (PlayerRequestView*)get_player_actor_withoutCheck((Game_Play*)game);
        PlayerLocomotionRequest* request = &player->request.locomotion;
        func_808B3334_jp((Game_Play*)game, 9, priority);
        request->morphSpeed = morphSpeed;
        request->flags = flags;
        return TRUE;
    }
    return FALSE;
}

/* GameCube Player_actor_setup_main_Run_common; native N64 state and animation values. */
void func_808C1EDC_jp(Actor* actor, Game* game) {
    Player* player = (Player*)actor;
    PlayerLocomotionRequest* req =
        &((PlayerRequestView*)actor)->request.locomotion;
    f32 speed = req->morphSpeed;
    s32 flags = req->flags;
    f32 frame = player->skeletonInfo0.frameControl.currentFrame;
    s32 animIndex;
    s32 partTableIndex;

    func_808B856C_jp(actor, 3, 1.0f, -(speed >= 0.0f ? speed : -speed),
                     &animIndex, &partTableIndex);
    func_808B4924_jp(actor, game, 3, animIndex,
                     frame, 1.0f, 1.0, speed, partTableIndex);

    if (flags & 1) {
        func_808B90C8_jp(actor, game);
    }
    func_808B3BD0_jp(player, (Game_Play*)game);
}

void Player_actor_setup_main_Run(Actor* actor, Game* game) {
    Player_actor_setup_main_Run_common(actor, game);
}

void Player_actor_CulcAnimation_Run(Actor* actor, f32 speed, f32* frame) {
    Player_actor_CulcAnimation_Walk(actor, speed, frame);
}

void Player_actor_SetEffect_Run(Actor* actor, Game* game, f32 leftFrame, f32 rightFrame) {
    Player_actor_SetEffect_Walk(actor, game, leftFrame, rightFrame);
}

void Player_actor_SearchAnimation_Run(Actor* actor, Game* game, f32 frame) {
    if (!func_808B5698_jp(actor, frame)) {
        func_808B9594_jp(actor, game, FALSE, FALSE);
        Player_actor_SetEffect_Walk(actor, game, 1.0f, 9.0f);
    }
}

void Player_actor_Movement_Run(Actor* actor, Game* game, f32* frame) {
    Player_actor_Movement_Walk(actor, game, frame);
}

void Player_actor_ObjCheck_Run(Actor* actor, Game* game) {
    func_808B4DAC_jp(actor, game);
}

void Player_actor_BGcheck_Run(Actor* actor) {
    Player_actor_BGcheck_common_type1(actor);
}

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/actors/player_actor/m_player/func_808C20F8_jp.s")

void Player_actor_request_proc_index_fromRun(Actor* actor, Game* game) {
    Player_actor_request_proc_index_fromRun_common(actor, game);
}

void Player_actor_main_Run(Actor* actor, Game* game) {
    f32 speed;
    f32 frame;
    Player_actor_Movement_Run(actor, game, &speed);
    Player_actor_Reinput_force_position_angle(actor, game);
    Player_actor_CulcAnimation_Run(actor, speed, &frame);
    Player_actor_SearchAnimation_Run(actor, game, frame);
    Player_actor_set_lean_angle(actor);
    func_808B36F4_jp(actor);
    Player_actor_ObjCheck_Run(actor, game);
    Player_actor_BGcheck_Run(actor);
    func_808BF410_jp(actor, game);
    Player_actor_request_proc_index_fromRun(actor, game);
}

s32 Player_actor_request_main_dash_all(Game* game, f32 morphSpeed, s32 flags, s32 priority) {
    if (func_808B8874_jp(game, 10, priority)) {
        PlayerRequestView* player = (PlayerRequestView*)get_player_actor_withoutCheck((Game_Play*)game);
        PlayerLocomotionRequest* request = &player->request.locomotion;
        func_808B3334_jp((Game_Play*)game, 10, priority);
        request->morphSpeed = morphSpeed;
        request->flags = flags;
        return TRUE;
    }
    return FALSE;
}

/* GameCube Player_actor_setup_main_Dash; native N64 state and animation values. */
void func_808C2380_jp(Actor* actor, Game* game) {
    Player* player = (Player*)actor;
    PlayerLocomotionRequest* req =
        &((PlayerRequestView*)actor)->request.locomotion;
    f32 speed = req->morphSpeed;
    s32 flags = req->flags;
    f32 frame = player->skeletonInfo0.frameControl.currentFrame;
    s32 animIndex;
    s32 partTableIndex;

    func_808B856C_jp(actor, 0x13, 1.0f, -(speed >= 0.0f ? speed : -speed),
                     &animIndex, &partTableIndex);
    func_808B4924_jp(actor, game, 0x13, animIndex,
                     frame, 1.0f, 1.0, speed, partTableIndex);

    if (flags & 1) {
        func_808B90C8_jp(actor, game);
    }
    func_808B3BD0_jp(player, (Game_Play*)game);
}

void Player_actor_CulcAnimation_Dash(Actor* actor, f32 speed, f32* frame) {
    Player_actor_CulcAnimation_Run(actor, speed, frame);
}

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/actors/player_actor/m_player/func_808C2490_jp.s")

extern s32 func_808C2490_jp(Actor*, Game*, s16);

void func_808C2630_jp(Actor* actor, Game* game,
                      f32 leftFrame, f32 rightFrame) {
    PlayerDrawWashView* player = (PlayerDrawWashView*)actor;
    SkeletonInfoR* skeleton = &player->skeletonInfo0;
    FrameControl* fc = &skeleton->frameControl;

    if (func_808B5844_jp(fc, leftFrame) != FALSE) {
        if (!func_808C2490_jp(
                actor, game, player->leftFootAngle.y)) {
            common_data.clip.unk_090->unk_00(
                0x1F, player->leftFootPosition, 2,
                player->leftFootAngle.y, game, 0xFFFF,
                actor->colCheck.colResult.unk5, 0);
        }
    } else if (func_808B5844_jp(fc, rightFrame) != FALSE) {
        if (!func_808C2490_jp(
                actor, game, player->rightFootAngle.y)) {
            common_data.clip.unk_090->unk_00(
                0x1F, player->rightFootPosition, 2,
                player->rightFootAngle.y, game, 0xFFFF,
                actor->colCheck.colResult.unk5, 0);
        }
    }
}

void Player_actor_SearchAnimation_Dash(Actor* actor, Game* game, f32 frame) {
    if (!func_808B5698_jp(actor, frame)) {
        func_808B9594_jp(actor, game, FALSE, FALSE);
        Player_actor_SetEffect_Dash(actor, game, 1.0f, 9.0f);
    }
}

void Player_actor_Movement_Dash(Actor* actor, Game* game, f32* frame) {
    Player_actor_Movement_Run(actor, game, frame);
}

void Player_actor_ObjCheck_Dash(Actor* actor, Game* game) {
    func_808B4DAC_jp(actor, game);
}

void Player_actor_BGcheck_Dash(Actor* actor) {
    Player_actor_BGcheck_common_type1(actor);
}

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/actors/player_actor/m_player/func_808C2848_jp.s")

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/actors/player_actor/m_player/func_808C2994_jp.s")

void Player_actor_request_proc_index_fromDash(Actor* actor, Game* game) {
    Player_actor_request_proc_index_fromDash_common(actor, game);
}

void Player_actor_main_Dash(Actor* actor, Game* game) {
    f32 speed;
    f32 frame;
    Player_actor_Movement_Dash(actor, game, &speed);
    Player_actor_Reinput_force_position_angle(actor, game);
    Player_actor_CulcAnimation_Dash(actor, speed, &frame);
    Player_actor_SearchAnimation_Dash(actor, game, frame);
    Player_actor_set_lean_angle(actor);
    func_808B36F4_jp(actor);
    Player_actor_ObjCheck_Dash(actor, game);
    Player_actor_BGcheck_Dash(actor);
    func_808BF410_jp(actor, game);
    Player_actor_request_proc_index_fromDash(actor, game);
}

s32 Player_actor_request_main_tumble(Game* game, s32 priority) {
    if (func_808B8874_jp(game, 11, priority)) {
        func_808B3334_jp((Game_Play*)game, 11, priority);
        return TRUE;
    }
    return FALSE;
}

void func_808C2C8C_jp(
    Actor* actor, Game* game, s32 kind, f32 morph) {
    Player* player = (Player*)actor;

    if (kind != 1) {
        func_808BDDB4_jp(
            player, kind,
            mPlib_Get_BasicItemAnimeIndex_fromItemKind(kind),
            1.0f, morph, -1.0f, 1);
        player->unk_0CFC =
            Player_actor_Get_BasicItemMainIndex_fromItemKind(kind);
        player->itemKind = kind;
    } else {
        func_808BDDB4_jp(
            player, kind, 6, 1.0f, morph, -1.0f, 0);
        player->unk_0CFC = 5;
        player->itemKind = kind;
    }
}

s32 Player_actor_Get_PlayerAnimeIndex_fromItemKind_Tumble(s32 kind) {
    if (Player_ITEM_IS_VALID(kind)) {
        return D_808DF9D0_jp[kind];
    }
    return 0x21;
}

void func_808C2D74_jp(Actor* actor, Game* game, s16 arg) {
    common_data.clip.unk_090->unk_00(
        0x35, actor->world.pos, 2, actor->world.rot.y,
        game, 0xFFFF, actor->colCheck.colResult.unk5, arg);
}


/* GameCube Player_actor_setup_main_Tumble; native N64 state and animation values. */
void func_808C2E10_jp(Actor* actor, Game* game) {
    Player* player = (Player*)actor;
    s32 kind = Player_actor_Get_ItemKind(
        actor, player->requestedMainIndex);
    s32 animIndex =
        Player_actor_Get_PlayerAnimeIndex_fromItemKind_Tumble(kind);

    func_808C2C8C_jp(actor, game, kind, -5.0f);
    func_808B4A44_jp(actor, game, animIndex, animIndex,
                     1.0f, 1.0f, 1.0, -5.0f, 0, 0);
    func_808B3BD0_jp(player, (Game_Play*)game);
    Player_actor_sound_Tumble(actor);
    func_808C2D74_jp(actor, game, 0);
}

s32 Player_actor_Movement_Tumble(Actor* actor) {
    return func_808B3C10_jp(actor, 0.35f);
}

void Player_actor_recover_lean_angle_Tumble(Actor* actor) {
    Player* player = (Player*)actor;
    if (player->skeletonInfo0.frameControl.currentFrame < 17.0f) {
        add_calc_short_angle2(&actor->shape.rot.x, 0, 1.0f / (17.0f - player->skeletonInfo0.frameControl.currentFrame), 3640, 0);
    } else {
        actor->shape.rot.x = 0;
    }
}

s32 Player_actor_CulcAnimation_Tumble(Actor* actor, f32* frame) {
    return func_808B488C_jp(actor, frame);
}

void func_808C2F88_jp(Actor* actor, Game* game, s32 calc) {
    Player* player = (Player*)actor;
    SkeletonInfoR* skeleton = &player->skeletonInfo0;
    FrameControl* fc = &skeleton->frameControl;

    if (func_808B5844_jp(fc, 15.0f) != FALSE) {
        func_808C2D74_jp(actor, game, 1);
    } else if (func_808B5844_jp(fc, 17.0f) != FALSE) {
        common_data.clip.unk_090->unk_00(
            0x36, actor->world.pos, 2, actor->world.rot.y,
            game, 0xFFFF, actor->colCheck.colResult.unk5, 0);
    }
}

void Player_actor_SearchAnimation_Tumble(Actor* actor, Game* game, s32 calc, f32 frame) {
    if (!func_808B5698_jp(actor, frame)) {
        Player_actor_SetEffect_Tumble(actor, game, calc);
    }
}

void Player_actor_ObjCheck_Tumble(Actor* actor, Game* game) {
    func_808B4DAC_jp(actor, game);
}

void Player_actor_BGcheck_Tumble(Actor* actor) {
    Player_actor_BGcheck_common_type1(actor);
}

void Player_actor_request_proc_index_fromTumble(Game* game, s32 stopped, s32 calc) {
    if (stopped && calc) {
        Player_actor_request_main_tumble_getup(game, 21);
    }
}

void Player_actor_main_Tumble(Actor* actor, Game* game) {
    s32 stopped;
    s32 calc;
    f32 frame;
    stopped = Player_actor_Movement_Tumble(actor);
    Player_actor_Reinput_force_position_angle(actor, game);
    calc = Player_actor_CulcAnimation_Tumble(actor, &frame);
    Player_actor_SearchAnimation_Tumble(actor, game, calc, frame);
    Player_actor_recover_lean_angle_Tumble(actor);
    func_808B3828_jp(actor);
    Player_actor_ObjCheck_Tumble(actor, game);
    Player_actor_BGcheck_Tumble(actor);
    func_808BF410_jp(actor, game);
    Player_actor_request_proc_index_fromTumble(game, stopped, calc);
}

s32 Player_actor_request_main_tumble_getup(Game* game, s32 priority) {
    if (func_808B8874_jp(game, 12, priority)) {
        func_808B3334_jp((Game_Play*)game, 12, priority);
        return TRUE;
    }
    return FALSE;
}

void func_808C320C_jp(
    Actor* actor, Game* game, s32 kind, f32 morph) {
    Player* player = (Player*)actor;

    if (kind != 1) {
        func_808BDDB4_jp(
            player, kind,
            mPlib_Get_BasicItemAnimeIndex_fromItemKind(kind),
            1.0f, morph, -1.0f, 1);
        player->unk_0CFC =
            Player_actor_Get_BasicItemMainIndex_fromItemKind(kind);
        player->itemKind = kind;
    } else {
        func_808BDDB4_jp(
            player, kind, 5, 1.0f, morph, -1.0f, 0);
        player->unk_0CFC = 6;
        player->itemKind = kind;
    }
}

s32 Player_actor_Get_PlayerAnimeIndex_fromItemKind_Tumble_getup(s32 kind) {
    if (Player_ITEM_IS_VALID(kind)) {
        return D_808DF9F4_jp[kind];
    }
    return 0x22;
}

/* GameCube Player_actor_setup_main_Tumble_getup; native N64 state and animation values. */
void func_808C32F4_jp(Actor* actor, Game* game) {
    Player* player = (Player*)actor;
    s32 kind = Player_actor_Get_ItemKind(
        actor, player->requestedMainIndex);
    s32 animIndex =
        Player_actor_Get_PlayerAnimeIndex_fromItemKind_Tumble_getup(kind);

    func_808C320C_jp(actor, game, kind, -5.0f);
    func_808B4A44_jp(actor, game, animIndex, animIndex,
                     1.0f, 1.0f, 1.0, -5.0f, 0, 0);
    func_808B3828_jp(actor);
    func_808B3BD0_jp(player, (Game_Play*)game);
}

void Player_actor_request_proc_index_fromTumble_getup(Actor* actor, Game* game, s32 calc) {
    if (calc) {
        func_808B3648_jp(actor);
        Player_actor_request_main_wait_all(game, -5.0f, 0, 1);
    }
}

void Player_actor_main_Tumble_getup(Actor* actor, Game* game) {
    s32 calc;
    f32 frame;
    Player_actor_Movement_Tumble(actor);
    calc = Player_actor_CulcAnimation_Tumble(actor, &frame);
    Player_actor_Reinput_force_position_angle(actor, game);
    func_808B3828_jp(actor);
    Player_actor_ObjCheck_Tumble(actor, game);
    Player_actor_BGcheck_Tumble(actor);
    func_808BF410_jp(actor, game);
    Player_actor_request_proc_index_fromTumble_getup(actor, game, calc);
}

s32 Player_actor_request_main_turn_dash(Game* game, s16 angle, s32 priority) {
    if (func_808B8874_jp(game, 13, priority)) {
        PlayerRequestView* player = (PlayerRequestView*)get_player_actor_withoutCheck((Game_Play*)game);
        player->request.turnDashAngle = angle;
        func_808B3334_jp((Game_Play*)game, 13, priority);
        return TRUE;
    }
    return FALSE;
}

s32 Player_actor_request_main_turn_dash_all(Game* game, s16 angle, s32 priority) {
    if (Player_actor_request_main_turn_dash(game, angle, priority)) {
        return TRUE;
    }
    return FALSE;
}

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/actors/player_actor/m_player/func_808C3504_jp.s")

void Player_actor_setup_main_Turn_dash(Actor* actor, Game* game) {
    Player_actor_setup_main_Turn_dash_common(actor, game);
}

void func_808C3630_jp(Actor* actor, Game* game) {
    PlayerDrawWashView* player = (PlayerDrawWashView*)actor;

    common_data.clip.unk_090->unk_00(
        0x2D, player->rightFootPosition, 2, actor->world.rot.y,
        game, 0xFFFF, actor->colCheck.colResult.unk5, 0);

    actor->world.rot.y = actor->shape.rot.y;
}


s32 Player_actor_Movement_Turn_dash(Actor* actor) {
    return func_808B3C10_jp(actor, 0.6f);
}

s32 Player_actor_ChangeDirection_Turn_dash(Actor* actor) {
    Player* player = (Player*)actor;
    Player_MainTurnDash* state =
        (Player_MainTurnDash*)&player->mainIndexData;
    s16* rot = &actor->shape.rot.y;
    s16 target = state->targetAngleY;

    return add_calc_short_angle3(
               rot, target, 0.5f, 5000, 100) == 0;
}

s32 Player_actor_CulcAnimation_Turn_dash(Actor* actor) {
    return func_808B482C_jp(actor);
}

void Player_actor_ObjCheck_Turn_dash(Actor* actor, Game* game) {
    func_808B4DAC_jp(actor, game);
}

void Player_actor_BGcheck_Turn_dash(Actor* actor) {
    Player_actor_BGcheck_common_type1(actor);
}

void Player_actor_request_proc_index_fromTurn_dash_common(Actor* actor, Game* game, s32 stopped, s32 direction) {
    if (stopped && direction) {
        func_808B3648_jp(actor);
        Player_actor_request_main_wait_all(game, -12.0f, 0, 1);
    }
}

void Player_actor_request_proc_index_fromTurn_dash(Actor* actor, Game* game, s32 stopped, s32 direction) {
    Player_actor_request_proc_index_fromTurn_dash_common(actor, game, stopped, direction);
}

void Player_actor_main_Turn_dash(Actor* actor, Game* game) {
    s32 stopped = Player_actor_Movement_Turn_dash(actor);
    s32 direction;
    Player_actor_Reinput_force_position_angle(actor, game);
    direction = Player_actor_ChangeDirection_Turn_dash(actor);
    Player_actor_CulcAnimation_Turn_dash(actor);
    Player_actor_recover_lean_angle(actor);
    func_808B36F4_jp(actor);
    Player_actor_ObjCheck_Turn_dash(actor, game);
    Player_actor_BGcheck_Turn_dash(actor);
    func_808BF410_jp(actor, game);
    Player_actor_request_proc_index_fromTurn_dash(actor, game, stopped, direction);
}

s32 Player_actor_request_main_fall_all(Game* game, f32 morphSpeed, s32 flags, s32 priority) {
    if (func_808B8874_jp(game, 14, priority)) {
        PlayerRequestView* player = (PlayerRequestView*)get_player_actor_withoutCheck((Game_Play*)game);
        PlayerLocomotionRequest* request = &player->request.locomotion;
        func_808B3334_jp((Game_Play*)game, 14, priority);
        request->morphSpeed = morphSpeed;
        request->flags = flags;
        return TRUE;
    }
    return FALSE;
}

void Player_actor_setup_main_Fall(Actor* actor, Game* game) {
    Player* player = (Player*)actor;
    PlayerLocomotionRequest* req = &((PlayerRequestView*)player)->request.locomotion;
    f32 speed = req->morphSpeed;
    s32 flags = req->flags;
    s32 animIndex;
    s32 partTableIndex;

    func_808B846C_jp(actor, 0, -5.0f,
                     &animIndex, &partTableIndex);
    func_808B4924_jp(actor, game, 0, animIndex,
                     1.0f, 1.0f, 1.0, speed, partTableIndex);

    if (flags & 1) {
        actor->velocity.y = 0.0f;
    }

    func_808B3BD0_jp(player, (Game_Play*)game);
}

void Player_actor_CulcAnimation_Fall(Actor* actor) {
    f32 frame;
    func_808B488C_jp(actor, &frame);
}

void Player_actor_Movement_Fall(Actor* actor) {
    func_808B3C74_jp(actor);
}

void Player_actor_ObjCheck_Fall(Actor* actor, Game* game) {
    func_808B4DAC_jp(actor, game);
}

void Player_actor_BGcheck_Fall(Actor* actor) {
    Player_actor_BGcheck_common_type1(actor);
}

void func_808C3A34_jp(Actor* actor, Game* game) {
    Player* player = (Player*)actor;
    Game* game_play = game;
    s8 kind;
    s8 playerKind;

    if (actor->colCheck.colResult.onGround) {
        Player_actor_request_main_walk_all(
            game_play, NULL, -5.0f, 4, 1);
    }

    kind = player->itemKind;
    playerKind =
        Player_actor_Get_ItemKind(actor, player->nowMainIndex);

    if (kind != playerKind) {
        Player_actor_request_main_fall_all(
            game_play, 0.0f, 0, 1);
    }
}

void Player_actor_request_proc_index_fromFall(Actor* actor, Game* game) {
    Player_actor_request_proc_index_fromFall_common(actor, game);
}

void Player_actor_main_Fall(Actor* actor, Game* game) {
    Player_actor_Movement_Fall(actor);
    Player_actor_Reinput_force_position_angle(actor, game);
    Player_actor_CulcAnimation_Fall(actor);
    Player_actor_recover_lean_angle(actor);
    func_808B36F4_jp(actor);
    Player_actor_ObjCheck_Fall(actor, game);
    Player_actor_BGcheck_Fall(actor);
    func_808BF410_jp(actor, game);
    Player_actor_request_proc_index_fromFall(actor, game);
}

s32 Player_actor_request_main_wade(Game* game, s32 direction, s32 priority) {
    if (func_808B8874_jp(game, 15, priority)) {
        PlayerRequestView* player = (PlayerRequestView*)get_player_actor_withoutCheck((Game_Play*)game);
        player->request.wadeDirection = direction;
        func_808B3334_jp((Game_Play*)game, 15, priority);
        return TRUE;
    }
    return FALSE;
}

s32 Player_actor_request_main_wade_all(Game* game, s32 dir, s32 priority) {
    if (Player_actor_request_main_wade(game, dir, priority)) {
        return TRUE;
    }
    return FALSE;
}

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/actors/player_actor/m_player/func_808C3BE4_jp.s")

void Player_actor_setup_main_Wade(Actor* actor, Game* game) {
    Player_actor_setup_main_Wade_common(actor, game);
}

/* Native traversal and furniture state functions, named from corresponding GameCube source. */
#define Player_actor_settle_main_Wade func_808C3D4C_jp
#define Player_actor_settle_main_Wade_snowball func_808C41B0_jp
#define Player_actor_settle_main_Outdoor func_808C48B0_jp
#define Player_actor_ObjCheck_Wade func_808C3E30_jp
#define Player_actor_ObjCheck_Door func_808C470C_jp
#define Player_actor_ObjCheck_Invade func_808C4BEC_jp
#define Player_actor_ObjCheck_Hold func_808C4F18_jp
#define Player_actor_ObjCheck_Push func_808C54C8_jp
#define Player_actor_ObjCheck_Pull func_808C5A04_jp
#define Player_actor_ObjCheck_rotate_furniture func_808C5DC0_jp
#define Player_actor_ObjCheck_Open_furniture func_808C61B8_jp
#define Player_actor_ObjCheck_Wait_open_furniture func_808C64C8_jp
#define Player_actor_ObjCheck_Close_furniture func_808C67A8_jp
#define Player_actor_ObjCheck_Outdoor func_808C492C_jp
#define Player_actor_BGcheck_Wade func_808C3E50_jp
#define Player_actor_BGcheck_Wade_snowball func_808C4338_jp
#define Player_actor_BGcheck_Invade func_808C4C0C_jp
#define Player_actor_BGcheck_Hold func_808C4F38_jp
#define Player_actor_BGcheck_Push func_808C54E8_jp
#define Player_actor_BGcheck_Pull func_808C5A24_jp
#define Player_actor_BGcheck_rotate_furniture func_808C5DE0_jp
#define Player_actor_BGcheck_Open_furniture func_808C61D8_jp
#define Player_actor_BGcheck_Close_furniture func_808C67C8_jp
#define Player_actor_CulcAnimation_Door func_808C4698_jp
#define Player_actor_CulcAnimation_Outdoor func_808C48D4_jp
#define Player_actor_CulcAnimation_Push func_808C5418_jp
#define Player_actor_CulcAnimation_Pull func_808C5858_jp
#define Player_actor_CulcAnimation_Open_furniture func_808C6104_jp
#define Player_actor_CulcAnimation_Close_furniture func_808C66F8_jp
#define Player_actor_CulcAnimation_Lie_bed func_808C6C38_jp
#define Player_actor_CulcAnimation_Invade func_808C4BCC_jp
#define Player_actor_CulcAnimation_Hold func_808C4E4C_jp
#define Player_actor_CulcAnimation_rotate_furniture func_808C5D34_jp
#define Player_actor_CulcAnimation_Wait_open_furniture func_808C64A8_jp
#define Player_actor_CulcAnimation_Wait_bed func_808C7000_jp
#define Player_actor_CulcAnimation_Roll_bed func_808C74B0_jp
#define Player_actor_settle_main_Push func_808C5300_jp
#define Player_actor_settle_main_Open_furniture func_808C5FE8_jp
#define Player_actor_settle_main_Wait_open_furniture func_808C645C_jp
#define Player_actor_settle_main_Close_furniture func_808C65F8_jp
#define Player_actor_settle_main_Roll_bed func_808C72C8_jp
#define Player_actor_SearchAnimation_Push func_808C5480_jp
#define Player_actor_SearchAnimation_Pull func_808C59BC_jp
#define Player_actor_SearchAnimation_Open_furniture func_808C6170_jp
#define Player_actor_SearchAnimation_Close_furniture func_808C6760_jp
#define Player_actor_Movement_Door func_808C46B8_jp
#define Player_actor_Movement_Push func_808C5438_jp
#define Player_actor_Movement_Open_furniture func_808C6124_jp
#define Player_actor_Movement_Close_furniture func_808C6718_jp
#define Player_actor_Movement_Lie_bed func_808C6DCC_jp
#define Player_actor_Movement_Roll_bed func_808C74D0_jp
#define Player_actor_Movement_Invade func_808C4BAC_jp
#define Player_actor_Movement_Rotate_furniture func_808C5D14_jp
#define Player_actor_Movement_Wait_open_furniture func_808C6488_jp
#define Player_actor_Movement_Wait_bed func_808C6FE0_jp
#define Player_actor_Request_Wade func_808C3F34_jp
#define Player_actor_Demo_Outdoor_Demo_ct func_808C49A4_jp
#define Player_actor_Movement_Outdoor func_808C48F4_jp
#define Player_actor_Movement_Wade func_808C3D90_jp
#define Player_actor_Movement_Wade_snowball func_808C4298_jp
#define Player_actor_able_request_proc_index_fromWade_common func_808C3E70_jp
#define Player_actor_request_proc_index_fromWade func_808C3EDC_jp
#define Player_actor_main_Wade func_808C3F44_jp
#define Player_actor_request_main_invade func_808C4AA8_jp
#define Player_actor_main_Invade func_808C4C2C_jp
#define Player_actor_Movement_Hold func_808C4E6C_jp
#define Player_actor_request_proc_index_fromHold func_808C4F58_jp
#define Player_actor_main_Hold func_808C51E0_jp
#define Player_actor_main_Wait_open_furniture func_808C64E8_jp
#define Player_actor_main_Door func_808C472C_jp
#define Player_actor_request_proc_index_fromPush func_808C5508_jp
#define Player_actor_main_Push func_808C5578_jp
#define Player_actor_Movement_Pull func_808C5878_jp
#define Player_actor_request_proc_index_fromPull func_808C5A44_jp
#define Player_actor_main_Pull func_808C5AB4_jp
#define Player_actor_request_proc_index_fromOpen_furniture func_808C61F8_jp
#define Player_actor_main_Open_furniture func_808C6258_jp
#define Player_actor_request_proc_index_fromClose_furniture func_808C67E8_jp
#define Player_actor_main_Close_furniture func_808C685C_jp
#define Player_actor_ChangeAnimationHold_rotate_furniture func_808C5D54_jp
#define Player_actor_request_proc_index_fromRotate_furniture func_808C5E00_jp
#define Player_actor_main_Rotate_furniture func_808C5EB4_jp
#define Player_actor_request_main_wait_bed func_808C6EF4_jp
#define Player_actor_request_proc_index_fromLie_bed func_808C6E18_jp
#define Player_actor_request_proc_index_fromRoll_bed func_808C751C_jp
#define Player_actor_SearchAnimation_Lie_bed func_808C6C94_jp
#define Player_actor_main_Lie_bed func_808C6E40_jp
#define Player_actor_request_proc_index_fromWait_bed func_808C7020_jp
#define Player_actor_main_Wait_bed func_808C71C0_jp
#define Player_actor_main_Roll_bed func_808C7544_jp
extern s32 func_808C4CF4_jp(Game*, s32, s32, const xyz_t*, f32, s32, s32);
extern void Player_actor_Movement_Hold(Actor*);
extern void Player_actor_request_proc_index_fromHold(Actor*, Game*);
extern void Player_actor_request_proc_index_fromPush(Actor*, Game*, s32);
extern void Player_actor_Movement_Pull(Actor*);
extern void Player_actor_request_proc_index_fromPull(Actor*, Game*, s32);
extern void Player_actor_request_proc_index_fromOpen_furniture(Actor*, Game*, s32);
extern void Player_actor_request_proc_index_fromClose_furniture(Actor*, Game*, s32);
extern void Player_actor_ChangeAnimationHold_rotate_furniture(Actor*, Game*, s32);
extern void Player_actor_request_proc_index_fromRotate_furniture(Actor*, Game*);
extern s32 Player_actor_request_main_wait_bed(Game*, s32);
extern void Player_actor_SearchAnimation_Lie_bed(Actor*, f32);
extern void Player_actor_request_proc_index_fromWait_bed(Actor*, Game*);
void Player_actor_settle_main_Wade(Actor* actor, Game* game);
void Player_actor_settle_main_Wade_snowball(Actor* actor, Game* game);
void Player_actor_settle_main_Outdoor(Actor* actor, Game* game);
void Player_actor_ObjCheck_Wade(Actor* actor, Game* game);
void Player_actor_ObjCheck_Door(Actor* actor, Game* game);
void Player_actor_ObjCheck_Invade(Actor* actor, Game* game);
void Player_actor_ObjCheck_Hold(Actor* actor, Game* game);
void Player_actor_ObjCheck_Push(Actor* actor, Game* game);
void Player_actor_ObjCheck_Pull(Actor* actor, Game* game);
void Player_actor_ObjCheck_rotate_furniture(Actor* actor, Game* game);
void Player_actor_ObjCheck_Open_furniture(Actor* actor, Game* game);
void Player_actor_ObjCheck_Wait_open_furniture(Actor* actor, Game* game);
void Player_actor_ObjCheck_Close_furniture(Actor* actor, Game* game);
void Player_actor_ObjCheck_Outdoor(Actor* actor, Game* game);
void Player_actor_BGcheck_Wade(Actor* actor);
void Player_actor_BGcheck_Wade_snowball(Actor* actor);
void Player_actor_BGcheck_Invade(Actor* actor);
void Player_actor_BGcheck_Hold(Actor* actor);
void Player_actor_BGcheck_Push(Actor* actor);
void Player_actor_BGcheck_Pull(Actor* actor);
void Player_actor_BGcheck_rotate_furniture(Actor* actor);
void Player_actor_BGcheck_Open_furniture(Actor* actor);
void Player_actor_BGcheck_Close_furniture(Actor* actor);
s32 Player_actor_CulcAnimation_Door(Actor* actor, f32* frame);
s32 Player_actor_CulcAnimation_Outdoor(Actor* actor, f32* frame);
s32 Player_actor_CulcAnimation_Push(Actor* actor, f32* frame);
s32 Player_actor_CulcAnimation_Pull(Actor* actor, f32* frame);
s32 Player_actor_CulcAnimation_Open_furniture(Actor* actor, f32* frame);
s32 Player_actor_CulcAnimation_Close_furniture(Actor* actor, f32* frame);
s32 Player_actor_CulcAnimation_Lie_bed(Actor* actor, f32* frame);
void Player_actor_CulcAnimation_Invade(Actor* actor);
s32 Player_actor_CulcAnimation_Hold(Actor* actor);
s32 Player_actor_CulcAnimation_rotate_furniture(Actor* actor);
s32 Player_actor_CulcAnimation_Wait_open_furniture(Actor* actor);
s32 Player_actor_CulcAnimation_Wait_bed(Actor* actor);
s32 Player_actor_CulcAnimation_Roll_bed(Actor* actor);
void Player_actor_settle_main_Push(Actor* actor, Game* game);
void Player_actor_settle_main_Open_furniture(Actor* actor, Game* game);
void Player_actor_settle_main_Wait_open_furniture(Actor* actor, Game* game);
void Player_actor_settle_main_Close_furniture(Actor* actor, Game* game);
void Player_actor_settle_main_Roll_bed(Actor* actor, Game* game);
void Player_actor_SearchAnimation_Push(Actor* actor, Game* game, f32 frame);
void Player_actor_SearchAnimation_Pull(Actor* actor, Game* game, f32 frame);
void Player_actor_SearchAnimation_Open_furniture(Actor* actor, Game* game, f32 frame);
void Player_actor_SearchAnimation_Close_furniture(Actor* actor, Game* game, f32 frame);
void Player_actor_Movement_Door(Actor* actor);
void Player_actor_Movement_Push(Actor* actor);
void Player_actor_Movement_Open_furniture(Actor* actor);
void Player_actor_Movement_Close_furniture(Actor* actor);
void Player_actor_Movement_Lie_bed(Actor* actor);
void Player_actor_Movement_Roll_bed(Actor* actor);
void Player_actor_Movement_Invade(Actor* actor);
void Player_actor_Movement_Rotate_furniture(Actor* actor);
void Player_actor_Movement_Wait_open_furniture(Actor* actor);
void Player_actor_Movement_Wait_bed(Actor* actor);
s32 Player_actor_Request_Wade(Actor* actor);
void Player_actor_Demo_Outdoor_Demo_ct(Actor* actor);
s32 Player_actor_Movement_Outdoor(Actor* actor, s32 end);
void Player_actor_Movement_Wade(Actor* actor);
void Player_actor_Movement_Wade_snowball(Actor* actor);
s32 Player_actor_able_request_proc_index_fromWade_common(Actor* actor);
void Player_actor_request_proc_index_fromWade(Actor* actor, Game* game);
void Player_actor_main_Wade(Actor* actor, Game* game);
s32 Player_actor_request_main_invade(Game* game, s32 priority);
void Player_actor_main_Invade(Actor* actor, Game* game);
void Player_actor_main_Hold(Actor* actor, Game* game);
void Player_actor_main_Wait_open_furniture(Actor* actor, Game* game);
void Player_actor_main_Door(Actor* actor, Game* game);
void Player_actor_main_Push(Actor* actor, Game* game);
void Player_actor_main_Pull(Actor* actor, Game* game);
void Player_actor_main_Open_furniture(Actor* actor, Game* game);
void Player_actor_main_Close_furniture(Actor* actor, Game* game);
void Player_actor_main_Rotate_furniture(Actor* actor, Game* game);
void Player_actor_request_proc_index_fromLie_bed(Game* game, s32 end);
void Player_actor_request_proc_index_fromRoll_bed(Game* game, s32 end);
void Player_actor_main_Lie_bed(Actor* actor, Game* game);
void Player_actor_main_Wait_bed(Actor* actor, Game* game);
void Player_actor_main_Roll_bed(Actor* actor, Game* game);

void Player_actor_settle_main_Wade(Actor* actor, Game* game) {
    mDemo_End(actor);
}

void Player_actor_CulcAnimation_Wade(Actor* actor) {
    f32 frame;
    func_808B488C_jp(actor, &frame);
}

void Player_actor_Movement_Wade(Actor* actor) {
    Player* player = (Player*)actor;
    Player_MainWade* wade = &player->mainIndexData.wade;
    xyz_t* start = &wade->startPos;
    xyz_t* end = &wade->endPos;
    xyz_t* pos = &actor->world.pos;
    f32 percent = get_percent_forAccelBrake(wade->timer, 0.0f, 18.0f, 0.59999996f, 17.4f);
    pos->x = start->x + percent * (end->x - start->x);
    pos->y = start->y + percent * (end->y - start->y);
    pos->z = start->z + percent * (end->z - start->z);
    func_808B3D28_jp(actor, FALSE);
}

void Player_actor_ObjCheck_Wade(Actor* actor, Game* game) {
    func_808B4DAC_jp(actor, game);
}

void Player_actor_BGcheck_Wade(Actor* actor) {
    Player_actor_BGcheck_common_type2(actor);
}

s32 Player_actor_able_request_proc_index_fromWade_common(Actor* actor) {
    Player* player = (Player*)actor;
    Player_MainWade* state = &player->mainIndexData.wade;

    f32* timer = &state->timer;

    if (*timer > 18.0f) {
        if (func_8008EE6C_jp() == 0) {
            return TRUE;
        }
    } else {
        *timer += 1.0f;
    }

    return FALSE;
}

void Player_actor_request_proc_index_fromWade(Actor* actor, Game* game) {
    Player* player = (Player*)actor;
    if (Player_actor_able_request_proc_index_fromWade_common(actor)) {
        func_808B3648_jp(actor);
        Player_actor_request_main_walk_all(game, &player->mainIndexData.wade.endPos, -5.0f, 6, 1);
    }
}

s32 Player_actor_Request_Wade(Actor* actor) {
    return TRUE;
}

void Player_actor_main_Wade(Actor* actor, Game* game) {
    if (Player_actor_Request_Wade(actor)) {
        Player_actor_main_Wade_other_func1(actor, game);
        Player_actor_Movement_Wade(actor);
        Player_actor_Reinput_force_position_angle(actor, game);
        Player_actor_CulcAnimation_Wade(actor);
        Player_actor_recover_lean_angle(actor);
        func_808B36F4_jp(actor);
        Player_actor_ObjCheck_Wade(actor, game);
        Player_actor_BGcheck_Wade(actor);
        func_808BF410_jp(actor, game);
        Player_actor_request_proc_index_fromWade(actor, game);
    }
}

typedef struct PlayerWadeSnowballRequestNative {
    Actor* target;
    xyz_t position;
    void* label;
} PlayerWadeSnowballRequestNative;

typedef char PlayerWadeSnowballRequestLabelCheck[
    (offsetof(PlayerWadeSnowballRequestNative, label) == 0x10)
        ? 1 : -1];

s32 func_808C3FE0_jp(Game* game, Actor* target,
                     xyz_t* position, s32 priority) {
    Game_Play* play = (Game_Play*)game;
    s32 current = get_player_actor_withoutCheck(play)->nowMainIndex;

    if (current == 100) {
        Player* player =
            get_player_actor_withoutCheck(play);
        Player_MainPushSnowball* state =
            (Player_MainPushSnowball*)&player->mainIndexData;

        if (func_808B8874_jp(game, 102, priority)) {
            PlayerWadeSnowballRequestNative* request =
                (PlayerWadeSnowballRequestNative*)player->unk_0D58;

            request->target = target;
            request->position = *position;
            request->label = state->label;

            func_808B3334_jp(play, 102, priority);
            return TRUE;
        }
    }

    return FALSE;
}

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/actors/player_actor/m_player/func_808C4098_jp.s")

void Player_actor_settle_main_Wade_snowball(Actor* actor, Game* game) {
    mDemo_End(actor);
}

void Player_actor_ChangeAnimation_Wade_snowball(Actor* actor, Game* game) {
    Player* player = (Player*)actor;

    s32 animationIndex = player->unk_0DAC;

    if (animationIndex != 0 &&
        ((PlayerSnowballView*)actor)->crashSnowballForWade != FALSE) {
        s32 animIndex;
        s32 partTableIndex;

        func_808B846C_jp(actor, 0, -5.0f,
                         &animIndex, &partTableIndex);
        func_808B4924_jp(actor, game, 0, animIndex,
                         1.0f, 1.0f, 1.0, -5.0f, partTableIndex);
    }
}

s32 Player_actor_CulcAnimation_Wade_snowball(Actor* actor) {
    Player* player = (Player*)actor;

    s32 animationIndex = player->unk_0DAC;

    if (animationIndex == 0) {
        f32 frame;

        return func_808B488C_jp(actor, &frame);
    } else {
        return FALSE;
    }
}

void Player_actor_Movement_Wade_snowball(Actor* actor) {
    Player* player = (Player*)actor;
    Player_MainWade* wade = &player->mainIndexData.wade;
    xyz_t* start = &wade->startPos;
    xyz_t* end = &wade->endPos;
    xyz_t* pos = &actor->world.pos;
    f32 percent = get_percent_forAccelBrake(wade->timer, 0.0f, 18.0f, 0.59999996f, 17.4f);
    pos->x = start->x + percent * (end->x - start->x);
    pos->y = start->y + percent * (end->y - start->y);
    pos->z = start->z + percent * (end->z - start->z);
    func_808B3D28_jp(actor, FALSE);
}

void Player_actor_BGcheck_Wade_snowball(Actor* actor) {
    Player_actor_BGcheck_common_type2(actor);
}

s32 Player_actor_able_request_proc_index_fromWade_snowball_common(Actor* actor) {
    Player* player = (Player*)actor;
    Player_MainWadeSnowball* state =
        (Player_MainWadeSnowball*)&player->mainIndexData;

    f32* timer = &state->timer;

    if (*timer > 18.0f) {
        if (func_8008EE6C_jp() == 0) {
            return TRUE;
        }
    } else {
        *timer += 1.0f;
    }

    return FALSE;
}

void Player_actor_request_proc_index_fromWade_snowball(Actor* actor, Game* game) {
    Player* player = (Player*)actor;

    if (Player_actor_able_request_proc_index_fromWade_snowball_common(actor)) {
        s32 animIndex = player->unk_0DAC;

        func_808B3648_jp(actor);

        if (animIndex != 0 &&
            ((PlayerSnowballView*)actor)->crashSnowballForWade == FALSE) {
            Player_actor_request_main_push_snowball_all(
                game, (void*)((Player_MainWadeSnowball*)&player->mainIndexData)->snowballLabel, 1, 2);
        } else {
            Player_actor_request_main_walk_all(
                game, &((Player_MainWadeSnowball*)&player->mainIndexData)->endPos, -5.0f, 6, 1);
        }
    }
}

void Player_actor_main_Wade_snowball(Actor* actor, Game* game) {
    if (Player_actor_Request_Wade(actor)) {
        Player_actor_Movement_Wade_snowball(actor);
        Player_actor_Reinput_force_position_angle(actor, game);
        Player_actor_ChangeAnimation_Wade_snowball(actor, game);
        Player_actor_CulcAnimation_Wade_snowball(actor);
        Player_actor_recover_lean_angle(actor);
        func_808B36F4_jp(actor);
        Player_actor_BGcheck_Wade_snowball(actor);
        func_808BF410_jp(actor, game);
        Player_actor_request_proc_index_fromWade_snowball(actor, game);
    }
}

s32 Player_actor_request_main_door(Game* game, const xyz_t* pos, s16 angle,
                     s32 type, void* label, s32 priority) {
    if (func_808B8874_jp(game, 16, priority)) {
        PlayerRequestView* player =
            (PlayerRequestView*)get_player_actor_withoutCheck((Game_Play*)game);

        player->request.door.pos = *pos;
        player->request.door.pos.y = player->actor.world.pos.y;
        player->request.door.angle = angle;
        player->request.door.type = type;
        player->request.door.label = label;
        func_808B3334_jp((Game_Play*)game, 16, priority);
        return TRUE;
    }
    return FALSE;
}

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/actors/player_actor/m_player/func_808C4588_jp.s")

s32 Player_actor_CulcAnimation_Door(Actor* actor, f32* frame) {
    return func_808B488C_jp(actor, frame);
}

void Player_actor_Movement_Door(Actor* actor) {
    Player* player = (Player*)actor;
    cKF_SkeletonInfo_R_AnimationMove_base(&actor->world.pos, &actor->shape.rot.y, &actor->scale,
                                         actor->world.rot.y, &player->skeletonInfo0);
    func_808B3D28_jp(actor, FALSE);
    Player_actor_Set_force_shadow_position_fromWorldPosition(actor);
}

void Player_actor_ObjCheck_Door(Actor* actor, Game* game) {
    func_808B4DAC_jp(actor, game);
}

void Player_actor_main_Door(Actor* actor, Game* game) {
    f32 frame;
    Player_actor_CulcAnimation_Door(actor, &frame);
    Player_actor_Movement_Door(actor);
    Player_actor_Reinput_force_position_angle(actor, game);
    Player_actor_recover_lean_angle(actor);
    func_808B36F4_jp(actor);
    Player_actor_ObjCheck_Door(actor, game);
    func_808BF410_jp(actor, game);
}

#define Player_actor_request_main_outdoor func_808C479C_jp

s32 Player_actor_request_main_outdoor(Game* game, s32 type, s32 startDemo, s32 priority) {
    if (func_808B8874_jp(game, 17, priority)) {
        PlayerRequestView* player = (PlayerRequestView*)get_player_actor_withoutCheck((Game_Play*)game);
        player->request.outdoor.type = type;
        player->request.outdoor.startDemo = startDemo;
        func_808B3334_jp((Game_Play*)game, 17, priority);
        return TRUE;
    }
    return FALSE;
}

void Player_actor_setup_main_Outdoor(Actor* actor, Game* game) {
    Player* player = (Player*)actor;
    PlayerRequestView* request = (PlayerRequestView*)actor;
    Player_MainOutdoor* state =
        (Player_MainOutdoor*)&player->mainIndexData;
    s32 animIndex;
    f32 frame;
    s32 type = request->request.outdoor.type;
    s32 demo = request->request.outdoor.startDemo;

    state->isDemo = FALSE;

    if (!demo) {
        animIndex = 0x39;
        if (type != 0) {
            frame = 1.0f;
        } else {
            frame = 25.0f;
        }
    } else {
        animIndex = 0x3A;
        frame = 1.0f;
    }

    func_808B4A44_jp(actor, game, animIndex, animIndex,
                     frame, frame, 1.0f, 0.0f, 0, 0);
    func_808B3BD0_jp(player, (Game_Play*)game);
}

void Player_actor_settle_main_Outdoor(Actor* actor, Game* game) {
    mDemo_End(actor);
}

s32 Player_actor_CulcAnimation_Outdoor(Actor* actor, f32* frame) {
    return func_808B488C_jp(actor, frame);
}

s32 Player_actor_Movement_Outdoor(Actor* actor, s32 end) {
    Player_actor_Set_force_shadow_position_fromAnimePosition((Player*)actor);
    func_808B3D28_jp(actor, FALSE);
    return end;
}

void Player_actor_ObjCheck_Outdoor(Actor* actor, Game* game) {
    func_808B4E34_jp(actor, game);
}

/* GameCube Player_actor_request_proc_index_fromOutdoor. */
extern s32 func_808DCBA4_jp(Game*, s32);

void func_808C494C_jp(Game* game, s32 end) {
    if (end != 0) {
        if (common_data.paymentType != 0) {
            if (func_808DCBA4_jp(game, 44)) {
                return;
            }
        } else {
            Player_actor_request_main_return_outdoor_all(
                game, 7, 3.0f, 0.0f, 45);
        }
    }
}


void Player_actor_Demo_Outdoor_Demo_ct(Actor* actor) {

}

s32 Player_actor_Request_Demo_Outdoor(Actor* actor) {
    Player* player = (Player*)actor;
    Player_MainOutdoor* state =
        (Player_MainOutdoor*)&player->mainIndexData;

    if (!state->isDemo) {
        if (mDemo_Check(10, actor)) {
            state->isDemo = TRUE;
            return FALSE;
        } else {
            mDemo_Request(
                10, actor, Player_actor_Demo_Outdoor_Demo_ct);
            return FALSE;
        }
    }

    return TRUE;
}

extern void func_808C494C_jp(Game*, s32);

/* Advance the outdoor demo only after its request has been accepted. */
void func_808C4A18_jp(Actor* actor, Game* game) {
    if (Player_actor_Request_Demo_Outdoor(actor)) {
        f32 frame;
        s32 animEnd = Player_actor_CulcAnimation_Outdoor(actor, &frame);
        s32 end = Player_actor_Movement_Outdoor(actor, animEnd);
        Player_actor_Reinput_force_position_angle(actor, game);
        Player_actor_recover_lean_angle(actor);
        func_808B36F4_jp(actor);
        Player_actor_ObjCheck_Outdoor(actor, game);
        func_808BF410_jp(actor, game);
        func_808C494C_jp(game, end);
    }
}

s32 Player_actor_request_main_invade(Game* game, s32 priority) {
    if (func_808B8874_jp(game, 18, priority)) {
        func_808B3334_jp((Game_Play*)game, 18, priority);
        return TRUE;
    }
    return FALSE;
}

#define Player_actor_request_main_invade_all func_808C4AF8_jp

s32 Player_actor_request_main_invade_all(Game* game, s32 priority) {
    if (Player_actor_request_main_invade(game, priority)) {
        return TRUE;
    }
    return FALSE;
}

#define Player_actor_setup_main_Invade func_808C4B24_jp

void Player_actor_setup_main_Invade(Actor* actor, Game* game) {
    s32 animIndex;
    s32 partTableIndex;

    func_808B846C_jp(actor, 0, -5.0f, &animIndex, &partTableIndex);
    func_808B4924_jp(actor, game, 0, animIndex, 1.0f, 1.0f, 1.0, -5.0f, partTableIndex);
    func_808B3BD0_jp((Player*)actor, (Game_Play*)game);
}

void Player_actor_Movement_Invade(Actor* actor) {
    func_808B3C74_jp(actor);
}

void Player_actor_CulcAnimation_Invade(Actor* actor) {
    f32 frame;
    func_808B488C_jp(actor, &frame);
}

void Player_actor_ObjCheck_Invade(Actor* actor, Game* game) {
    func_808B4DAC_jp(actor, game);
}

void Player_actor_BGcheck_Invade(Actor* actor) {
    Player_actor_BGcheck_common_type2(actor);
}

void Player_actor_main_Invade(Actor* actor, Game* game) {
    Player_actor_Movement_Invade(actor);
    Player_actor_Reinput_force_position_angle(actor, game);
    Player_actor_CulcAnimation_Invade(actor);
    Player_actor_recover_lean_angle(actor);
    func_808B36F4_jp(actor);
    Player_actor_ObjCheck_Invade(actor, game);
    Player_actor_BGcheck_Invade(actor);
    func_808BF410_jp(actor, game);
}

s32 func_808C4CA0_jp(Game* game) {
    Player* player = get_player_actor_withoutCheck((Game_Play*)game);
    s32 index = player->nowMainIndex;
    switch (index) {
        case 7:
        case 8:
        case 9:
        case 10:
        case 19:
        case 20:
        case 21:
        case 22:
            return TRUE;
        default:
            return FALSE;
    }
}

typedef struct PlayerHoldRequestNative {
    s32 furnitureIndex;
    s16 angle;
    xyz_t pos;
    f32 morphSpeed;
    s32 flags;
} PlayerHoldRequestNative;

typedef char PlayerHoldRequestPositionCheck[
    (offsetof(PlayerHoldRequestNative, pos) == 8) ? 1 : -1];

typedef char PlayerHoldRequestFlagsCheck[
    (offsetof(PlayerHoldRequestNative, flags) == 0x18) ? 1 : -1];

s32 func_808C4CF4_jp(Game* game, s32 furnitureIndex,
                     s32 index, const xyz_t* pos,
                     f32 morphSpeed, s32 flags, s32 priority) {
    if (func_808B8874_jp(game, 19, priority) &&
        func_808C4CA0_jp(game)) {
        Player* player =
            get_player_actor_withoutCheck((Game_Play*)game);
        PlayerHoldRequestNative* request =
            (PlayerHoldRequestNative*)player->unk_0D58;

        request->furnitureIndex = furnitureIndex;
        request->angle = func_808B5348_jp(index);
        request->pos = *pos;
        request->morphSpeed = morphSpeed;
        request->flags = flags;

        func_808B3334_jp((Game_Play*)game, 19, priority);
        return TRUE;
    }

    return FALSE;
}

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/actors/player_actor/m_player/func_808C4DB4_jp.s")

s32 Player_actor_CulcAnimation_Hold(Actor* actor) {
    f32 frame;
    return func_808B488C_jp(actor, &frame);
}

typedef struct PlayerHoldStateNative {
    s32 furnitureNo;
    s16 angleY;
    xyz_t playerPos;
} PlayerHoldStateNative;

typedef char PlayerHoldPositionOffset[
    (offsetof(PlayerHoldStateNative, playerPos) == 8) ? 1 : -1];


void Player_actor_Movement_Hold(Actor* actor) {
    Player* player = (Player*)actor;
    PlayerHoldStateNative* state =
        (PlayerHoldStateNative*)&player->mainIndexData;
    s16 angle = state->angleY;
    f32 x = state->playerPos.x;
    f32 z = state->playerPos.z;

    add_calc_short_angle2(&actor->shape.rot.y, angle,
                          0.5f, 0x4000, 100);
    actor->world.rot.y = actor->shape.rot.y;

    add_calc(&actor->world.pos.x, x, 0.1f, 1000.0f, 1.0f);
    add_calc(&actor->world.pos.z, z, 0.1f, 1000.0f, 1.0f);
    func_808B3D28_jp(actor, FALSE);
}


void Player_actor_ObjCheck_Hold(Actor* actor, Game* game) {
    func_808B4DAC_jp(actor, game);
}

void Player_actor_BGcheck_Hold(Actor* actor) {
    Player_actor_BGcheck_common_type3(actor);
}

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/actors/player_actor/m_player/func_808C4F58_jp.s")

void Player_actor_main_Hold(Actor* actor, Game* game) {
    Player_actor_Movement_Hold(actor);
    Player_actor_Reinput_force_position_angle(actor, game);
    Player_actor_CulcAnimation_Hold(actor);
    Player_actor_recover_lean_angle(actor);
    func_808B36F4_jp(actor);
    Player_actor_ObjCheck_Hold(actor, game);
    Player_actor_BGcheck_Hold(actor);
    func_808BF410_jp(actor, game);
    Player_actor_request_proc_index_fromHold(actor, game);
}

s32 Player_actor_request_main_push(Game* game, s32 furnitureIndex, s16 angle,
                     xyz_t* pos, s32 priority) {
    if (mPlib_get_player_actor_main_index((Game_Play*)game) == 19 &&
        func_808B8874_jp(game, 20, priority)) {
        PlayerRequestView* player =
            (PlayerRequestView*)get_player_actor_withoutCheck((Game_Play*)game);

        player->request.push.furnitureIndex = furnitureIndex;
        player->request.push.angle = angle;
        player->request.push.pos = *pos;
        func_808B3334_jp((Game_Play*)game, 20, priority);
        return TRUE;
    }
    return FALSE;
}

void Player_actor_settle_main_Push(Actor* actor, Game* game) {
    Player* player = (Player*)actor;
    cKF_SkeletonInfo_R_AnimationMove_dt(&player->skeletonInfo0);
}

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/actors/player_actor/m_player/func_808C532C_jp.s")

s32 Player_actor_CulcAnimation_Push(Actor* actor, f32* frame) {
    return func_808B488C_jp(actor, frame);
}

void Player_actor_Movement_Push(Actor* actor) {
    Player* player = (Player*)actor;
    cKF_SkeletonInfo_R_AnimationMove_base(&actor->world.pos, &actor->shape.rot.y, &actor->scale,
                                         actor->world.rot.y, &player->skeletonInfo0);
    Actor_position_moveF(actor);
}

void Player_actor_SearchAnimation_Push(Actor* actor, Game* game, f32 frame) {
    if (!func_808B5698_jp(actor, frame)) {
        func_808B9594_jp(actor, game, FALSE, FALSE);
    }
}

void Player_actor_ObjCheck_Push(Actor* actor, Game* game) {
    func_808B4DAC_jp(actor, game);
}

void Player_actor_BGcheck_Push(Actor* actor) {
    Player_actor_BGcheck_common_type3(actor);
}

void Player_actor_request_proc_index_fromPush(
    Actor* actor, Game* game, s32 end) {
    Player* player = (Player*)actor;
    Player_MainPushPull* state =
        (Player_MainPushPull*)&player->mainIndexData;

    if (end) {
        s32 ftr = state->ftrNo;
        s32 angle = func_808B53F8_jp(actor->world.rot.y);

        func_808C4CF4_jp(
            game, ftr, angle, &actor->world.pos,
            -12.0f, 1, 22);
    }
}

void Player_actor_main_Push(Actor* actor, Game* game) {
    f32 frame;
    s32 end = Player_actor_CulcAnimation_Push(actor, &frame);
    Player_actor_Movement_Push(actor);
    Player_actor_Reinput_force_position_angle(actor, game);
    Player_actor_SearchAnimation_Push(actor, game, frame);
    Player_actor_recover_lean_angle(actor);
    func_808B36F4_jp(actor);
    Player_actor_ObjCheck_Push(actor, game);
    Player_actor_BGcheck_Push(actor);
    func_808BF410_jp(actor, game);
    Player_actor_request_proc_index_fromPush(actor, game, end);
}

s32 Player_actor_request_main_pull(Game* game, s32 furnitureIndex, s16 angle,
                     const xyz_t* startPos, const xyz_t* endPos,
                     const xyz_t* offset, s32 priority) {
    if (mPlib_get_player_actor_main_index((Game_Play*)game) == 19 &&
        func_808B8874_jp(game, 21, priority)) {
        PlayerRequestView* player =
            (PlayerRequestView*)get_player_actor_withoutCheck((Game_Play*)game);

        player->request.pull.furnitureIndex = furnitureIndex;
        player->request.pull.angle = angle;
        player->request.pull.startPos = *startPos;
        player->request.pull.endPos = *endPos;
        player->request.pull.offset = *offset;
        func_808B3334_jp((Game_Play*)game, 21, priority);
        return TRUE;
    }
    return FALSE;
}

void func_808C56F0_jp(Actor* actor, Game* game) {
    typedef struct PlayerPullSettleView {
        s32 furnitureIndex;
        xyz_t target;
    } PlayerPullSettleView;
    Player* player = (Player*)actor;
    xyz_t* target = &((PlayerPullSettleView*)&player->mainIndexData)->target;
    cKF_SkeletonInfo_R_AnimationMove_dt(&player->skeletonInfo0);
    actor->world.pos.x = target->x;
    actor->world.pos.z = target->z;
}

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/actors/player_actor/m_player/func_808C5734_jp.s")

s32 Player_actor_CulcAnimation_Pull(Actor* actor, f32* frame) {
    return func_808B488C_jp(actor, frame);
}

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/actors/player_actor/m_player/func_808C5878_jp.s")

void Player_actor_SearchAnimation_Pull(Actor* actor, Game* game, f32 frame) {
    if (!func_808B5698_jp(actor, frame)) {
        func_808B9594_jp(actor, game, FALSE, FALSE);
    }
}

void Player_actor_ObjCheck_Pull(Actor* actor, Game* game) {
    func_808B4DAC_jp(actor, game);
}

void Player_actor_BGcheck_Pull(Actor* actor) {
    Player_actor_BGcheck_common_type3(actor);
}

void Player_actor_request_proc_index_fromPull(
    Actor* actor, Game* game, s32 end) {
    Player* player = (Player*)actor;
    Player_MainPushPull* state =
        (Player_MainPushPull*)&player->mainIndexData;

    if (end) {
        s32 ftr = state->ftrNo;
        s32 angle = func_808B53F8_jp(actor->world.rot.y);

        func_808C4CF4_jp(
            game, ftr, angle, &actor->world.pos,
            -12.0f, 1, 22);
    }
}

void Player_actor_main_Pull(Actor* actor, Game* game) {
    f32 frame;
    s32 end = Player_actor_CulcAnimation_Pull(actor, &frame);
    Player_actor_Movement_Pull(actor);
    Player_actor_Reinput_force_position_angle(actor, game);
    Player_actor_SearchAnimation_Pull(actor, game, frame);
    Player_actor_recover_lean_angle(actor);
    func_808B36F4_jp(actor);
    Player_actor_ObjCheck_Pull(actor, game);
    Player_actor_BGcheck_Pull(actor);
    func_808BF410_jp(actor, game);
    Player_actor_request_proc_index_fromPull(actor, game, end);
}

s32 Player_actor_request_main_rotate_furniture(Game* game, s32 furnitureIndex, s16 angle,
                     xyz_t* pos, s32 type, s32 priority) {
    if (mPlib_get_player_actor_main_index((Game_Play*)game) == 19 &&
        func_808B8874_jp(game, 22, priority)) {
        PlayerRequestView* player =
            (PlayerRequestView*)get_player_actor_withoutCheck((Game_Play*)game);

        player->request.rotateFurniture.furnitureIndex = furnitureIndex;
        player->request.rotateFurniture.angle = angle;
        player->request.rotateFurniture.pos = *pos;
        player->request.rotateFurniture.type = type;
        func_808B3334_jp((Game_Play*)game, 22, priority);
        return TRUE;
    }
    return FALSE;
}

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/actors/player_actor/m_player/func_808C5BFC_jp.s")

void Player_actor_Movement_Rotate_furniture(Actor* actor) {
    func_808B3D28_jp(actor, FALSE);
}

s32 Player_actor_CulcAnimation_rotate_furniture(Actor* actor) {
    f32 frame;
    return func_808B488C_jp(actor, &frame);
}

void Player_actor_ChangeAnimationHold_rotate_furniture(
    Actor* actor, Game* game, s32 arg) {
    Player* player = (Player*)actor;

    if (arg != 0 && ((Player_MainRotateFurnitureNative*)&player->mainIndexData)->unk_10 == 0) {
        func_808B4924_jp(actor, game, 6, 6,
                         1.0f, 1.0f, 1.0, -12.0f, 0);
        ((Player_MainRotateFurnitureNative*)&player->mainIndexData)->unk_10 = 1;
    }
}

void Player_actor_ObjCheck_rotate_furniture(Actor* actor, Game* game) {
    func_808B4DAC_jp(actor, game);
}

void Player_actor_BGcheck_rotate_furniture(Actor* actor) {
    Player_actor_BGcheck_common_type3(actor);
}

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/actors/player_actor/m_player/func_808C5E00_jp.s")

void Player_actor_main_Rotate_furniture(Actor* actor, Game* game) {
    Player_actor_Movement_Rotate_furniture(actor);
    Player_actor_Reinput_force_position_angle(actor, game);
    Player_actor_ChangeAnimationHold_rotate_furniture(actor, game, Player_actor_CulcAnimation_rotate_furniture(actor));
    Player_actor_recover_lean_angle(actor);
    func_808B36F4_jp(actor);
    Player_actor_ObjCheck_rotate_furniture(actor, game);
    Player_actor_BGcheck_rotate_furniture(actor);
    func_808BF410_jp(actor, game);
    Player_actor_request_proc_index_fromRotate_furniture(actor, game);
}

s32 Player_actor_request_main_open_furniture(Game* game, s16 angle, xyz_t* pos,
                     s32 animationIndex, s32 priority) {
    if (mPlib_get_player_actor_main_index((Game_Play*)game) == 19 &&
        func_808B8874_jp(game, 23, priority)) {
        PlayerRequestView* player =
            (PlayerRequestView*)get_player_actor_withoutCheck((Game_Play*)game);

        player->request.openFurniture.angle = angle;
        player->request.openFurniture.pos = *pos;
        player->request.openFurniture.animationIndex = animationIndex;
        func_808B3334_jp((Game_Play*)game, 23, priority);
        return TRUE;
    }
    return FALSE;
}

void Player_actor_settle_main_Open_furniture(Actor* actor, Game* game) {
    Player* player = (Player*)actor;
    cKF_SkeletonInfo_R_AnimationMove_dt(&player->skeletonInfo0);
}

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/actors/player_actor/m_player/func_808C6014_jp.s")

s32 Player_actor_CulcAnimation_Open_furniture(Actor* actor, f32* frame) {
    return func_808B488C_jp(actor, frame);
}

void Player_actor_Movement_Open_furniture(Actor* actor) {
    Player* player = (Player*)actor;
    cKF_SkeletonInfo_R_AnimationMove_base(&actor->world.pos, &actor->shape.rot.y, &actor->scale,
                                         actor->world.rot.y, &player->skeletonInfo0);
    func_808B3D28_jp(actor, TRUE);
}

void Player_actor_SearchAnimation_Open_furniture(Actor* actor, Game* game, f32 frame) {
    if (!func_808B5698_jp(actor, frame)) {
        func_808B9594_jp(actor, game, FALSE, FALSE);
    }
}

void Player_actor_ObjCheck_Open_furniture(Actor* actor, Game* game) {
    func_808B4DAC_jp(actor, game);
}

void Player_actor_BGcheck_Open_furniture(Actor* actor) {
    Player_actor_BGcheck_common_type3(actor);
}

extern s32 func_808C62F8_jp(Game*, s32);
void Player_actor_request_proc_index_fromOpen_furniture(Actor* actor, Game* game, s32 finished) {
    Player* player = (Player*)actor;

    if (finished != 0) {
        f32 speed = player->skeletonInfo0.frameControl.speed;
        if (speed == 0.0f) {
            if (func_808C62F8_jp(game, 0x16)) {
                return;
            }
        } else {
            player->skeletonInfo0.frameControl.speed = 0.0f;
            player->skeletonInfo1.frameControl.speed = 0.0f;
        }
    }
}

void Player_actor_main_Open_furniture(Actor* actor, Game* game) {
    f32 frame;
    s32 end = Player_actor_CulcAnimation_Open_furniture(actor, &frame);
    Player_actor_Movement_Open_furniture(actor);
    Player_actor_Reinput_force_position_angle(actor, game);
    Player_actor_SearchAnimation_Open_furniture(actor, game, frame);
    Player_actor_recover_lean_angle(actor);
    func_808B36F4_jp(actor);
    Player_actor_ObjCheck_Open_furniture(actor, game);
    Player_actor_BGcheck_Open_furniture(actor);
    func_808BF410_jp(actor, game);
    Player_actor_request_proc_index_fromOpen_furniture(actor, game, end);
}

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/actors/player_actor/m_player/func_808C62F8_jp.s")

void Player_actor_setup_main_Wait_open_furniture(Actor* actor, Game* game) {
    Player* player = (Player*)actor;
    SkeletonInfoR* keyf;
    PlayerFurnitureAnimRequest* request =
        (PlayerFurnitureAnimRequest*)&player->unk_0D58;
    s32 animIndex;

    keyf = &player->skeletonInfo0;
    animIndex = request->animationIndex;

    cKF_SkeletonInfo_R_Animation_Set_base_shape_trs(
        keyf, 0.0f, 1000.0f, 200.0f, 0, 0, 0x4000);

    cKF_SkeletonInfo_R_AnimationMove_ct_base(
        &actor->world.pos, &actor->world.pos,
        actor->shape.rot.y, 0, 5.0f, keyf, 1);

    func_808B4924_jp(actor, game, animIndex, animIndex,
                     1.0f, 1.0f, 1.0, -5.0f, 0);

    func_808B3BD0_jp(player, (Game_Play*)game);
}

void Player_actor_settle_main_Wait_open_furniture(Actor* actor, Game* game) {
    Player* player = (Player*)actor;
    cKF_SkeletonInfo_R_AnimationMove_dt(&player->skeletonInfo0);
}

void Player_actor_Movement_Wait_open_furniture(Actor* actor) {
    func_808B3D28_jp(actor, FALSE);
}

s32 Player_actor_CulcAnimation_Wait_open_furniture(Actor* actor) {
    f32 frame;
    return func_808B488C_jp(actor, &frame);
}

void Player_actor_ObjCheck_Wait_open_furniture(Actor* actor, Game* game) {
    func_808B4DAC_jp(actor, game);
}

void Player_actor_main_Wait_open_furniture(Actor* actor, Game* game) {
    Player_actor_Movement_Wait_open_furniture(actor);
    Player_actor_Reinput_force_position_angle(actor, game);
    Player_actor_CulcAnimation_Wait_open_furniture(actor);
    Player_actor_recover_lean_angle(actor);
    func_808B36F4_jp(actor);
    Player_actor_ObjCheck_Wait_open_furniture(actor, game);
    func_808BF410_jp(actor, game);
}

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/actors/player_actor/m_player/func_808C6554_jp.s")

void Player_actor_settle_main_Close_furniture(Actor* actor, Game* game) {
    Player* player = (Player*)actor;
    cKF_SkeletonInfo_R_AnimationMove_dt(&player->skeletonInfo0);
}

void Player_actor_setup_main_Close_furniture(Actor* actor, Game* game) {
    Player* player = (Player*)actor;
    SkeletonInfoR* keyf;
    PlayerFurnitureAnimRequest* request =
        (PlayerFurnitureAnimRequest*)&player->unk_0D58;
    s32 animIndex;

    keyf = &player->skeletonInfo0;
    animIndex = request->animationIndex;

    cKF_SkeletonInfo_R_Animation_Set_base_shape_trs(
        keyf, 0.0f, 1000.0f, 200.0f, 0, 0, 0x4000);

    cKF_SkeletonInfo_R_AnimationMove_ct_base(
        &actor->world.pos, &actor->world.pos,
        actor->shape.rot.y, 0, 5.0f, keyf, 1);

    func_808B4A44_jp(actor, game, animIndex, animIndex,
                     1.0f, 1.0f, 1.0, -5.0f, 0, 0);

    func_808B3BD0_jp(player, (Game_Play*)game);
}

s32 Player_actor_CulcAnimation_Close_furniture(Actor* actor, f32* frame) {
    return func_808B488C_jp(actor, frame);
}

void Player_actor_Movement_Close_furniture(Actor* actor) {
    Player* player = (Player*)actor;
    cKF_SkeletonInfo_R_AnimationMove_base(&actor->world.pos, &actor->shape.rot.y, &actor->scale,
                                         actor->world.rot.y, &player->skeletonInfo0);
    Actor_position_moveF(actor);
}

void Player_actor_SearchAnimation_Close_furniture(Actor* actor, Game* game, f32 frame) {
    if (!func_808B5698_jp(actor, frame)) {
        func_808B9594_jp(actor, game, FALSE, FALSE);
    }
}

void Player_actor_ObjCheck_Close_furniture(Actor* actor, Game* game) {
    func_808B4DAC_jp(actor, game);
}

void Player_actor_BGcheck_Close_furniture(Actor* actor) {
    Player_actor_BGcheck_common_type3(actor);
}

void Player_actor_request_proc_index_fromClose_furniture(
    Actor* actor, Game* game, s32 end) {
    Player* player = (Player*)actor;

    if (end) {
        f32 speed = player->skeletonInfo0.frameControl.speed;
        f32 zero = 0.0f;

        if (speed == zero) {
            func_808B3648_jp(actor);

            if (func_808C1064_jp(game, -10.0f, 0, 1)) {
                return;
            }
        } else {
            player->skeletonInfo0.frameControl.speed = zero;
            player->skeletonInfo1.frameControl.speed = zero;
        }
    }
}

void Player_actor_main_Close_furniture(Actor* actor, Game* game) {
    f32 frame;
    s32 end = Player_actor_CulcAnimation_Close_furniture(actor, &frame);
    Player_actor_Movement_Close_furniture(actor);
    Player_actor_Reinput_force_position_angle(actor, game);
    Player_actor_SearchAnimation_Close_furniture(actor, game, frame);
    Player_actor_recover_lean_angle(actor);
    func_808B36F4_jp(actor);
    Player_actor_ObjCheck_Close_furniture(actor, game);
    Player_actor_BGcheck_Close_furniture(actor);
    func_808BF410_jp(actor, game);
    Player_actor_request_proc_index_fromClose_furniture(actor, game, end);
}

s32 func_808C68FC_jp(Game* game) {
    Player* player = get_player_actor_withoutCheck((Game_Play*)game);
    s32 index = player->nowMainIndex;
    if (index == 7 || index == 8 || index == 9 || index == 10) {
        return TRUE;
    }
    return FALSE;
}

s32 Player_actor_request_main_lie_bed(Game* game, s32 direction, const xyz_t* pos, s32 dir, s32 flags, s32 priority) {
    if (func_808B8874_jp(game, 26, priority) && func_808C68FC_jp(game)) {
        Player* player = get_player_actor_withoutCheck((Game_Play*)game);
        PlayerRequestView* requestPlayer = (PlayerRequestView*)player;
        PlayerLieBedRequest* request = &requestPlayer->request.lieBed;
        request->direction = dir;
        request->angle = func_808B5374_jp(direction);
        request->pos = *pos;
        request->pos.y = player->actor.world.pos.y;
        request->flags = flags;
        func_808B3334_jp((Game_Play*)game, 26, priority);
        return TRUE;
    }
    return FALSE;
}

#define Player_actor_Get_BasicPlayerAnimeIndex_Lie_bed func_808C6A10_jp

s32 Player_actor_Get_BasicPlayerAnimeIndex_Lie_bed(s32 direction, s16 angle) {
    enum {
        Player_ANIM_INBED_L1 = 40,
        Player_ANIM_INBED_R1 = 41,
    };
    if (angle == 0) {
        if (direction == 1) {
            return Player_ANIM_INBED_L1;
        }
        if (direction == 2) {
            return Player_ANIM_INBED_R1;
        }
    } else if (angle == 0x4000) {
        if (direction == 3) {
            return Player_ANIM_INBED_L1;
        }
        if (direction == 4) {
            return Player_ANIM_INBED_R1;
        }
    } else if (angle == -0x8000) {
        if (direction == 1) {
            return Player_ANIM_INBED_R1;
        }
        if (direction == 2) {
            return Player_ANIM_INBED_L1;
        }
    } else if (angle == -0x4000) {
        if (direction == 3) {
            return Player_ANIM_INBED_R1;
        }
        if (direction == 4) {
            return Player_ANIM_INBED_L1;
        }
    }
    return Player_ANIM_INBED_R1;
}

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/actors/player_actor/m_player/func_808C6AE4_jp.s")

#define Player_actor_settle_main_Lie_bed func_808C6BE8_jp

void Player_actor_settle_main_Lie_bed(Actor* actor, Game* game) {
    Player* player = (Player*)actor;
    cKF_SkeletonInfo_R_AnimationMove_dt(&player->skeletonInfo0);
    actor->shape.rot.x = -0x4000;
    actor->shape.shadowSizeRate = 0.0f;
    actor->shape.shadowAlphaRate = 0.0f;
    actor->world.rot.y = actor->shape.rot.y;
}

s32 Player_actor_CulcAnimation_Lie_bed(Actor* actor, f32* frame) {
    return func_808B488C_jp(actor, frame);
}

#define Player_actor_SetSound_Lie_bed func_808C6C58_jp

void Player_actor_SetSound_Lie_bed(Actor* actor) {
    Player* player = (Player*)actor;
    if (func_808B5844_jp(&player->skeletonInfo0.frameControl, 20.0f)) {
        Player_actor_sound_BED_IN(actor);
    }
}

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/actors/player_actor/m_player/func_808C6C94_jp.s")

void Player_actor_Movement_Lie_bed(Actor* actor) {
    Player* player = (Player*)actor;
    cKF_SkeletonInfo_R_AnimationMove_base(&actor->world.pos, &actor->shape.rot.y, &actor->scale,
                                         actor->world.rot.y, &player->skeletonInfo0);
    func_808B3D28_jp(actor, FALSE);
}

void Player_actor_request_proc_index_fromLie_bed(Game* game, s32 end) {
    if (end) {
        Player_actor_request_main_wait_bed(game, 21);
    }
}

void Player_actor_main_Lie_bed(Actor* actor, Game* game) {
    f32 frame;
    s32 end = Player_actor_CulcAnimation_Lie_bed(actor, &frame);
    Player_actor_SearchAnimation_Lie_bed(actor, frame);
    Player_actor_Movement_Lie_bed(actor);
    Player_actor_Reinput_force_position_angle(actor, game);
    func_808B36F4_jp(actor);
    func_808BF410_jp(actor, game);
    Player_actor_request_proc_index_fromLie_bed(game, end);
}

s32 Player_actor_Check_able_request_main_wait_bed(Game* game) {
    Player* player = get_player_actor_withoutCheck((Game_Play*)game);
    s32 index = player->nowMainIndex;

    switch (index) {
        case 26:
        case 28:
            return TRUE;
        default:
            return FALSE;
    }
}

s32 Player_actor_request_main_wait_bed(Game* game, s32 priority) {
    if (func_808B8874_jp(game, 27, priority) &&
        Player_actor_Check_able_request_main_wait_bed(game)) {
        func_808B3334_jp((Game_Play*)game, 27, priority);
        return TRUE;
    }

    return FALSE;
}

void Player_actor_setup_main_Wait_bed(Actor* actor, Game* game) {
    Player* player = (Player*)actor;
    Player_MainWaitBed* state =
        (Player_MainWaitBed*)&player->mainIndexData;

    state->flags = 0;
    actor->world.rot = actor->shape.rot;

    func_808B4924_jp(actor, game, 0x27, 0x27,
                     1.0f, 1.0f, 1.0, 0.0f, 0);
    Player_actor_set_eye_pattern(player, 2);
    func_808B3BD0_jp(player, (Game_Play*)game);
}

void Player_actor_Movement_Wait_bed(Actor* actor) {
    func_808B3D28_jp(actor, FALSE);
}

s32 Player_actor_CulcAnimation_Wait_bed(Actor* actor) {
    f32 frame;
    return func_808B488C_jp(actor, &frame);
}

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/actors/player_actor/m_player/func_808C7020_jp.s")

void Player_actor_main_Wait_bed(Actor* actor, Game* game) {
    Player_actor_Movement_Wait_bed(actor);
    Player_actor_Reinput_force_position_angle(actor, game);
    Player_actor_CulcAnimation_Wait_bed(actor);
    func_808BF410_jp(actor, game);
    Player_actor_request_proc_index_fromWait_bed(actor, game);
}

s32 Player_actor_Check_able_request_main_roll_bed(Game* game) {
    Player* player = get_player_actor_withoutCheck((Game_Play*)game);
    s32 index = player->nowMainIndex;

    switch (index) {
        case 27:
            return TRUE;
        default:
            return FALSE;
    }
}

s32 Player_actor_request_main_roll_bed(Game* game, s32 direction, s32 priority) {
    if (func_808B8874_jp(game, 28, priority) && Player_actor_Check_able_request_main_roll_bed(game)) {
        PlayerRequestView* player = (PlayerRequestView*)get_player_actor_withoutCheck((Game_Play*)game);
        player->request.rollBedDirection = direction;
        func_808B3334_jp((Game_Play*)game, 28, priority);
        return TRUE;
    }
    return FALSE;
}

void Player_actor_settle_main_Roll_bed(Actor* actor, Game* game) {
    Player* player = (Player*)actor;
    cKF_SkeletonInfo_R_AnimationMove_dt(&player->skeletonInfo0);
}

#define Player_actor_Get_BasicPlayerAnimeIndex_Roll_bed func_808C72F4_jp

s32 Player_actor_Get_BasicPlayerAnimeIndex_Roll_bed(s32 direction, s16 angle) {
    enum {
        Player_ANIM_NEGAERI_L1 = 46,
        Player_ANIM_NEGAERI_R1 = 47,
    };
    if (angle == 0) {
        if (direction == 1) {
            return Player_ANIM_NEGAERI_R1;
        }
        if (direction == 2) {
            return Player_ANIM_NEGAERI_L1;
        }
    } else if (angle == 0x4000) {
        if (direction == 3) {
            return Player_ANIM_NEGAERI_R1;
        }
        if (direction == 4) {
            return Player_ANIM_NEGAERI_L1;
        }
    } else if (angle == -0x8000) {
        if (direction == 1) {
            return Player_ANIM_NEGAERI_L1;
        }
        if (direction == 2) {
            return Player_ANIM_NEGAERI_R1;
        }
    } else if (angle == -0x4000) {
        if (direction == 3) {
            return Player_ANIM_NEGAERI_L1;
        }
        if (direction == 4) {
            return Player_ANIM_NEGAERI_R1;
        }
    }
    return Player_ANIM_NEGAERI_R1;
}

/* GameCube Player_actor_setup_main_Roll_bed; native N64 parameters retained. */
void func_808C73C8_jp(Actor* actor, Game* game) {
    Player* player = (Player*)actor;
    SkeletonInfoR* keyf;
    PlayerRequestView* request = (PlayerRequestView*)actor;
    s32 animIndex;

    keyf = &player->skeletonInfo0;
    animIndex = Player_actor_Get_BasicPlayerAnimeIndex_Roll_bed(
        request->request.rollBedDirection, actor->shape.rot.y);

    cKF_SkeletonInfo_R_Animation_Set_base_shape_trs(
        keyf, 0.0f, 1000.0f, 0.0f, 0, 0, 0x4000);

    cKF_SkeletonInfo_R_AnimationMove_ct_base(
        &actor->world.pos, &actor->world.pos,
        actor->shape.rot.y, 0, 5.0f, keyf, 1);

    func_808B4A44_jp(actor, game, animIndex, animIndex,
                     1.0f, 1.0f, 1.0, -5.0f, 0, 0);

    func_808B3BD0_jp(player, (Game_Play*)game);
    Player_actor_sound_BED_NEGAERI(actor);
}

s32 Player_actor_CulcAnimation_Roll_bed(Actor* actor) {
    f32 frame;
    return func_808B488C_jp(actor, &frame);
}

void Player_actor_Movement_Roll_bed(Actor* actor) {
    Player* player = (Player*)actor;
    cKF_SkeletonInfo_R_AnimationMove_base(&actor->world.pos, &actor->shape.rot.y, &actor->scale,
                                         actor->world.rot.y, &player->skeletonInfo0);
    func_808B3D28_jp(actor, FALSE);
}

void Player_actor_request_proc_index_fromRoll_bed(Game* game, s32 end) {
    if (end) {
        Player_actor_request_main_wait_bed(game, 26);
    }
}

void Player_actor_main_Roll_bed(Actor* actor, Game* game) {
    s32 end = Player_actor_CulcAnimation_Roll_bed(actor);
    Player_actor_Movement_Roll_bed(actor);
    Player_actor_Reinput_force_position_angle(actor, game);
    func_808B36F4_jp(actor);
    func_808BF410_jp(actor, game);
    Player_actor_request_proc_index_fromRoll_bed(game, end);
}

s32 Player_actor_Check_able_request_main_standup_bed(Game* game) {
    Player* player = get_player_actor_withoutCheck((Game_Play*)game);
    s32 index = player->nowMainIndex;

    switch (index) {
        case 27:
            return TRUE;
        default:
            return FALSE;
    }
}

/* Native item pickup, chair and bed state functions, named from corresponding GameCube source. */
#define Player_actor_ObjCheck_Standup_bed func_808C7BB0_jp
#define Player_actor_ObjCheck_Pickup func_808C7EC0_jp
#define Player_actor_ObjCheck_Pickup_jump func_808C8558_jp
#define Player_actor_ObjCheck_Pickup_furniture func_808C8CB0_jp
#define Player_actor_ObjCheck_Pickup_exchange func_808C9374_jp
#define Player_actor_ObjCheck_Sitdown func_808C9974_jp
#define Player_actor_ObjCheck_Standup func_808C9F70_jp
#define Player_actor_BGcheck_Pickup func_808C7EE0_jp
#define Player_actor_BGcheck_Pickup_jump func_808C8578_jp
#define Player_actor_BGcheck_Pickup_furniture func_808C8CD0_jp
#define Player_actor_BGcheck_Pickup_exchange func_808C9394_jp
#define Player_actor_CulcAnimation_Standup_bed func_808C79C0_jp
#define Player_actor_CulcAnimation_Pickup func_808C7EA0_jp
#define Player_actor_CulcAnimation_Pickup_jump func_808C8538_jp
#define Player_actor_CulcAnimation_Pickup_furniture func_808C8C90_jp
#define Player_actor_CulcAnimation_Sitdown func_808C9878_jp
#define Player_actor_CulcAnimation_Standup func_808C9E60_jp
#define Player_actor_CulcAnimation_Pickup_exchange func_808C9354_jp
#define Player_actor_CulcAnimation_Sitdown_wait func_808C9B58_jp
#define Player_actor_Movement_Standup_bed func_808C7B64_jp
#define Player_actor_Movement_Sitdown func_808C9928_jp
#define Player_actor_Movement_Standup func_808C9F24_jp
#define Player_actor_Movement_Pickup func_808C7E80_jp
#define Player_actor_Movement_Sitdown_wait func_808C9B38_jp
#define Player_actor_Movement_Pickup_exchange func_808C9330_jp
#define Player_actor_SetSound_Standup_bed func_808C79E0_jp
#define Player_actor_SetSound_Standup func_808C9EA4_jp
#define Player_actor_SetSound_Pickup func_808C7F00_jp
#define Player_actor_SetSound_Pickup_furniture func_808C8F64_jp
#define Player_actor_SetSound_Sitdown func_808C9898_jp
#define Player_actor_SearchAnimation_Pickup func_808C7F5C_jp
#define Player_actor_Set_Item_Pickup_jump func_808C8598_jp
#define Player_actor_Set_Item_Pickup_furniture func_808C8CF0_jp
#define Player_actor_SearchAnimation_Pickup_jump func_808C8898_jp
#define Player_actor_SearchAnimation_Pickup_furniture func_808C8FC4_jp
#define Player_actor_SearchAnimation_Sitdown func_808C98D8_jp
#define Player_actor_ControlShadow_Standup func_808C9E80_jp
#define Player_actor_SearchAnimation_Standup func_808C9EE0_jp
#define Player_actor_request_proc_index_fromStandup_bed func_808C7BD0_jp
#define Player_actor_request_proc_index_fromStandup func_808C9F90_jp
#define Player_actor_settle_main_Sitdown func_808C9748_jp
#define Player_actor_settle_main_Standup func_808C9E20_jp
#define Player_actor_Get_BasicPlayerAnimeIndex_Standup_bed func_808C7800_jp
#define Player_actor_Movement_Pickup_jump_common func_808C8478_jp
#define Player_actor_Movement_Pickup_furniture_common func_808C8BD0_jp
#define Player_actor_request_main_sitdown_wait func_808C9A60_jp
#define Player_actor_request_proc_index_fromSitdown func_808C9994_jp
#define Player_actor_request_proc_index_fromSitdown_wait func_808C9B78_jp
#define Player_actor_SearchAnimation_Standup_bed func_808C7A1C_jp
#define Player_actor_main_Standup_bed func_808C7C10_jp
#define Player_actor_main_Sitdown func_808C99C8_jp
#define Player_actor_main_Standup func_808C9FD0_jp
#define Player_actor_Set_Item_Pickup func_808C7FB0_jp
#define Player_actor_request_proc_index_fromPickup func_808C8100_jp
#define Player_actor_main_Pickup func_808C8170_jp
#define Player_actor_Movement_Pickup_jump func_808C850C_jp
#define Player_actor_request_proc_index_fromPickup_jump func_808C88D4_jp
#define Player_actor_main_Pickup_jump func_808C8944_jp
#define Player_actor_Movement_Pickup_furniture func_808C8C64_jp
#define Player_actor_request_proc_index_fromPickup_furniture func_808C9024_jp
#define Player_actor_main_Pickup_furniture func_808C9094_jp
#define Player_actor_request_proc_index_fromPickup_exchange func_808C9578_jp
#define Player_actor_MessageControl_Pickup_exchange func_808C943C_jp
#define Player_actor_main_Pickup_exchange func_808C95A8_jp
#define Player_actor_main_Sitdown_wait func_808C9BE8_jp
s32 Player_actor_request_main_pickup_exchange(Game*, const xyz_t*, u16, s32);
extern void Player_actor_DisappearShadow_fromAnimationFrame(Actor*, f32, f32);
extern void func_808B5E8C_jp(Actor*, f32, f32);
extern void Player_actor_Set_Item_Pickup_jump(Actor*);
extern void Player_actor_Set_Item_Pickup_furniture(Actor*);
extern s32 Player_actor_request_main_sitdown_wait(Game*, s32, s32);
extern void Player_actor_SearchAnimation_Standup_bed(Actor*, f32);
extern void Player_actor_Set_Item_Pickup(Actor*);
extern void Player_actor_request_proc_index_fromPickup(Actor*, Game*, s32);
extern void Player_actor_Movement_Pickup_jump(Actor*);
extern void Player_actor_request_proc_index_fromPickup_jump(Actor*, Game*, s32);
extern void Player_actor_Movement_Pickup_furniture(Actor*);
extern void Player_actor_request_proc_index_fromPickup_furniture(Actor*, Game*, s32);
extern s32 Player_actor_MessageControl_Pickup_exchange(Actor*, Game*);
void Player_actor_ObjCheck_Standup_bed(Actor* actor, Game* game);
void Player_actor_ObjCheck_Pickup(Actor* actor, Game* game);
void Player_actor_ObjCheck_Pickup_jump(Actor* actor, Game* game);
void Player_actor_ObjCheck_Pickup_furniture(Actor* actor, Game* game);
void Player_actor_ObjCheck_Pickup_exchange(Actor* actor, Game* game);
void Player_actor_ObjCheck_Sitdown(Actor* actor, Game* game);
void Player_actor_ObjCheck_Standup(Actor* actor, Game* game);
void Player_actor_BGcheck_Pickup(Actor* actor);
void Player_actor_BGcheck_Pickup_jump(Actor* actor);
void Player_actor_BGcheck_Pickup_furniture(Actor* actor);
void Player_actor_BGcheck_Pickup_exchange(Actor* actor);
s32 Player_actor_CulcAnimation_Standup_bed(Actor* actor, f32* frame);
s32 Player_actor_CulcAnimation_Pickup(Actor* actor, f32* frame);
s32 Player_actor_CulcAnimation_Pickup_jump(Actor* actor, f32* frame);
s32 Player_actor_CulcAnimation_Pickup_furniture(Actor* actor, f32* frame);
s32 Player_actor_CulcAnimation_Sitdown(Actor* actor, f32* frame);
s32 Player_actor_CulcAnimation_Standup(Actor* actor, f32* frame);
s32 Player_actor_CulcAnimation_Pickup_exchange(Actor* actor);
s32 Player_actor_CulcAnimation_Sitdown_wait(Actor* actor);
void Player_actor_Movement_Standup_bed(Actor* actor);
void Player_actor_Movement_Sitdown(Actor* actor);
void Player_actor_Movement_Standup(Actor* actor);
void Player_actor_Movement_Pickup(Actor* actor);
void Player_actor_Movement_Sitdown_wait(Actor* actor);
void Player_actor_Movement_Pickup_exchange(Actor* actor);
void Player_actor_SetSound_Standup_bed(Actor* actor);
void Player_actor_SetSound_Standup(Actor* actor);
void Player_actor_SetSound_Pickup(Actor* actor);
void Player_actor_SetSound_Pickup_furniture(Actor* actor, Game* game);
void Player_actor_SetSound_Sitdown(Actor* actor, Game* game);
void Player_actor_SearchAnimation_Pickup(Actor* actor, Game* game, f32 frame);
void Player_actor_SearchAnimation_Pickup_jump(Actor* actor, f32 frame);
void Player_actor_SearchAnimation_Pickup_furniture(Actor* actor, Game* game, f32 frame);
void Player_actor_SearchAnimation_Sitdown(Actor* actor, Game* game, f32 frame);
void Player_actor_ControlShadow_Standup(Actor* actor);
void Player_actor_SearchAnimation_Standup(Actor* actor, f32 frame);
void Player_actor_request_proc_index_fromStandup_bed(Actor* actor, Game* game, s32 end);
void Player_actor_request_proc_index_fromStandup(Actor* actor, Game* game, s32 end);
void Player_actor_settle_main_Sitdown(Actor* actor, Game* game);
void Player_actor_settle_main_Standup(Actor* actor, Game* game);
s32 Player_actor_Get_BasicPlayerAnimeIndex_Standup_bed(s32 dir, s16 angle);
void Player_actor_Movement_Pickup_jump_common(Actor* actor, const xyz_t* target);
void Player_actor_Movement_Pickup_furniture_common(Actor* actor, const xyz_t* target);
void Player_actor_request_proc_index_fromSitdown(Actor* actor, Game* game, s32 end);
void Player_actor_request_proc_index_fromSitdown_wait(Actor* actor, Game* game);
void Player_actor_main_Standup_bed(Actor* actor, Game* game);
void Player_actor_main_Sitdown(Actor* actor, Game* game);
void Player_actor_main_Standup(Actor* actor, Game* game);
void Player_actor_main_Pickup(Actor* actor, Game* game);
void Player_actor_main_Pickup_jump(Actor* actor, Game* game);
void Player_actor_main_Pickup_furniture(Actor* actor, Game* game);
void Player_actor_request_proc_index_fromPickup_exchange(Game* game, s32 index);
void Player_actor_main_Pickup_exchange(Actor* actor, Game* game);
void Player_actor_main_Sitdown_wait(Actor* actor, Game* game);

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/actors/player_actor/m_player/func_808C75E0_jp.s")

void Player_actor_settle_main_Standup_bed(Actor* actor, Game* game) {
    Player* player = (Player*)actor;

    cKF_SkeletonInfo_R_AnimationMove_dt(&player->skeletonInfo0);

    actor->world.rot.y = actor->shape.rot.y;
    actor->shape.rot.x = 0;
    actor->world.rot.x = actor->shape.rot.x;
    actor->shape.rot.z = 0;
    actor->world.rot.z = actor->shape.rot.z;
    actor->shape.shadowSizeRate = 1.0f;
    actor->shape.shadowAlphaRate = 1.0f;
}

s32 Player_actor_Get_BasicPlayerAnimeIndex_Standup_bed(s32 direction, s16 angle) {
    enum {
        Player_ANIM_OUTBED_L1 = 48,
        Player_ANIM_OUTBED_R1 = 49,
    };

    if (angle == 0) {
        if (direction == 1) {
            return Player_ANIM_OUTBED_R1;
        }
        if (direction == 2) {
            return Player_ANIM_OUTBED_L1;
        }
    } else if (angle == 0x4000) {
        if (direction == 3) {
            return Player_ANIM_OUTBED_R1;
        }
        if (direction == 4) {
            return Player_ANIM_OUTBED_L1;
        }
    } else if (angle == -0x8000) {
        if (direction == 1) {
            return Player_ANIM_OUTBED_L1;
        }
        if (direction == 2) {
            return Player_ANIM_OUTBED_R1;
        }
    } else if (angle == -0x4000) {
        if (direction == 3) {
            return Player_ANIM_OUTBED_L1;
        }
        if (direction == 4) {
            return Player_ANIM_OUTBED_R1;
        }
    }
    return Player_ANIM_OUTBED_R1;
}

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/actors/player_actor/m_player/func_808C78D4_jp.s")

s32 Player_actor_CulcAnimation_Standup_bed(Actor* actor, f32* frame) {
    return func_808B488C_jp(actor, frame);
}

void Player_actor_SetSound_Standup_bed(Actor* actor) {
    Player* player = (Player*)actor;
    if (func_808B5844_jp(&player->skeletonInfo0.frameControl, 23.0f)) {
        Player_actor_sound_LANDING(actor);
    }
}

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/actors/player_actor/m_player/func_808C7A1C_jp.s")

void Player_actor_Movement_Standup_bed(Actor* actor) {
    Player* player = (Player*)actor;
    cKF_SkeletonInfo_R_AnimationMove_base(&actor->world.pos, &actor->shape.rot.y, &actor->scale,
                                         actor->world.rot.y, &player->skeletonInfo0);
    func_808B3D28_jp(actor, FALSE);
}

void Player_actor_ObjCheck_Standup_bed(Actor* actor, Game* game) {
    func_808B4DAC_jp(actor, game);
}

void Player_actor_request_proc_index_fromStandup_bed(Actor* actor, Game* game, s32 end) {
    if (end) {
        func_808B3648_jp(actor);
        Player_actor_request_main_wait_all(game, -5.0f, 0, 1);
    }
}

void Player_actor_main_Standup_bed(Actor* actor, Game* game) {
    f32 frame;
    s32 end = Player_actor_CulcAnimation_Standup_bed(actor, &frame);
    Player_actor_SearchAnimation_Standup_bed(actor, frame);
    Player_actor_Movement_Standup_bed(actor);
    Player_actor_Reinput_force_position_angle(actor, game);
    func_808B36F4_jp(actor);
    Player_actor_ObjCheck_Standup_bed(actor, game);
    func_808BF410_jp(actor, game);
    Player_actor_request_proc_index_fromStandup_bed(actor, game, end);
}

typedef struct PlayerPickupNativeRequest {
    s32 slot;
    u16 item;
    xyz_t targetPos;
    xyz_t itemPos;
} PlayerPickupNativeRequest;

/* GameCube Player_actor_request_main_pickup; native request ends at itemPos. */
s32 func_808C7C98_jp(Game* game, u16 item, const xyz_t* target, const xyz_t* pos, s32 slot) {
    extern s32 func_808B87FC_jp(s32);
    if (func_808B87FC_jp(0x1E) == FALSE) {
        Player* player = get_player_actor_withoutCheck((Game_Play*)game);
        PlayerPickupNativeRequest* request = (PlayerPickupNativeRequest*)player->unk_0D58;
        request->slot = slot;
        request->item = item;
        request->targetPos = *target;
        request->itemPos = *pos;
        func_808B3334_jp((Game_Play*)game, 0x1E, 8);
        return TRUE;
    }
    return FALSE;
}

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/actors/player_actor/m_player/func_808C7D3C_jp.s")

void Player_actor_Movement_Pickup(Actor* actor) {
    func_808B3D28_jp(actor, FALSE);
}

s32 Player_actor_CulcAnimation_Pickup(Actor* actor, f32* frame) {
    return func_808B488C_jp(actor, frame);
}

void Player_actor_ObjCheck_Pickup(Actor* actor, Game* game) {
    func_808B4DAC_jp(actor, game);
}

void Player_actor_BGcheck_Pickup(Actor* actor) {
    Player_actor_BGcheck_common_type1(actor);
}

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/actors/player_actor/m_player/func_808C7F00_jp.s")

void Player_actor_SearchAnimation_Pickup(Actor* actor, Game* game, f32 frame) {
    if (!func_808B5698_jp(actor, frame)) {
        Player_actor_SetSound_Pickup(actor);
        func_808B9594_jp(actor, game, FALSE, FALSE);
    }
}

void Player_actor_Set_Item_Pickup(Actor* actor) {
    Player* player = (Player*)actor;
    Player_MainPickup* state = (Player_MainPickup*)&player->mainIndexData;
    f32* scale = &state->scale;
    xyz_t* pos = &state->itemPos;
    xyz_t* hand = &((PlayerDrawWashView*)actor)->leftHandPosition;
    f32* timer = &state->timer;

    *timer += 1.0f;

    if (*timer > 20.0f) {
        *timer = 20.0f;
        *scale = 0.0f;
        *pos = *hand;
    } else {
        xyz_t* offset = &state->itemOffset;

        if (*timer < 10.0f) {
            offset->x = pos->x - hand->x;
            offset->y = pos->y - hand->y;
            offset->z = pos->z - hand->z;
        } else {
            f32 p = (*timer - 10.0f) / 10.0f;
            p = 1.0f - p;

            if (p < 0.0f) {
                p = 0.0f;
            } else if (p > 1.0f) {
                p = 1.0f;
            }

            *scale = 0.01f * p;
            pos->x = hand->x + p * offset->x;
            pos->y = hand->y + p * offset->y;
            pos->z = hand->z + p * offset->z;
        }
    }
}

void Player_actor_request_proc_index_fromPickup(
    Actor* actor, Game* game, s32 end) {
    Player* player = (Player*)actor;

    if (end) {
        Player_MainPickup* state =
            (Player_MainPickup*)&player->mainIndexData;

        if (state->exchangeFlag) {
            if (Player_actor_request_main_pickup_exchange(
                    game, &state->targetPos, state->item, 21)) {
                return;
            }
        } else {
            func_808B3648_jp(actor);
            func_808C1064_jp(game, -5.0f, 0, 1);
        }
    }
}

void Player_actor_main_Pickup(Actor* actor, Game* game) {
    f32 frame;
    s32 end;
    Player_actor_Movement_Pickup(actor);
    Player_actor_Reinput_force_position_angle(actor, game);
    end = Player_actor_CulcAnimation_Pickup(actor, &frame);
    Player_actor_SearchAnimation_Pickup(actor, game, frame);
    Player_actor_Set_Item_Pickup(actor);
    Player_actor_recover_lean_angle(actor);
    func_808B36F4_jp(actor);
    Player_actor_ObjCheck_Pickup(actor, game);
    Player_actor_BGcheck_Pickup(actor);
    func_808BF410_jp(actor, game);
    Player_actor_request_proc_index_fromPickup(actor, game, end);
}

/* GameCube Player_actor_request_main_pickup_jump; N64 has no knife-and-fork flag. */
s32 func_808C8218_jp(Game* game, s32 slot, u16 item, const xyz_t* pos, s32 furnitureFlag) {
    extern s32 func_808B87FC_jp(s32);
    if (func_808B87FC_jp(0x1F) == FALSE) {
        Player* player = get_player_actor_withoutCheck((Game_Play*)game);
        PlayerPickupJumpNativeRequest* request = (PlayerPickupJumpNativeRequest*)player->unk_0D58;
        request->slot = slot;
        request->item = item;
        request->furnitureFlag = furnitureFlag;
        request->itemPos = *pos;
        func_808B3334_jp((Game_Play*)game, 0x1F, 8);
        return TRUE;
    }
    return FALSE;
}

void Player_actor_setup_main_Pickup_jump(Actor* actor, Game* game) {
    Player* player = (Player*)actor;
    PlayerPickupJumpNativeRequest* request =
        (PlayerPickupJumpNativeRequest*)player->unk_0D58;
    Player_MainPickupJump* state =
        (Player_MainPickupJump*)&player->mainIndexData;
    s32 slot;
    u16 item;
    xyz_t* itemPos;
    s32 furnitureFlag;
    s32 anim0Index;
    s32 anim1Index;
    s32 partTableIndex;

    slot = request->slot;
    item = request->item;
    itemPos = &request->itemPos;
    furnitureFlag = request->furnitureFlag;

    anim0Index = furnitureFlag ? 0x51 : 0x4D;

    state->furnitureFlag = furnitureFlag;
    state->targetPos = state->itemPos = *itemPos;
    state->scale = 0.01f;
    state->item = item;

    func_808B846C_jp(actor, anim0Index, -5.0f,
                     &anim1Index, &partTableIndex);

    if (furnitureFlag == FALSE) {
        func_808B55E8_jp(slot, item, itemPos);
    } else {
        Player_actor_putin_furniture(game, slot, item);
    }

    if (slot >= 0) {
        state->exchangeFlag = FALSE;
    } else {
        state->exchangeFlag = TRUE;
    }

    func_808B4A44_jp(actor, game, anim0Index, anim1Index,
                     1.0f, 1.0f, 1.0, 0.0f, 0, 2);
    func_808B3BD0_jp(player, (Game_Play*)game);
    Player_actor_sound_dai_ue_kakunou(actor);
}

void Player_actor_settle_main_Pickup_jump(Actor* actor, Game* game) {
    MyRoomClip* room = common_data.clip.myRoomClip;

    if (room != NULL) {
        (*(PlayerLeafPickupProc*)(void*)
            &room->unk_38[0x18])();
    }
}

void Player_actor_Movement_Pickup_jump_common(Actor* actor, const xyz_t* target) {
    f32 dx = target->x - actor->world.pos.x;
    f32 dz = target->z - actor->world.pos.z;
    if (dx != 0.0f || dz != 0.0f) {
        s16 yaw = atans_table(dz, dx);
        add_calc_short_angle2(&actor->shape.rot.y, yaw, 0.5f, 5000, 100);
    }
    func_808B3C10_jp(actor, 0.75f);
}

void Player_actor_Movement_Pickup_jump(Actor* actor) {
    Player* player = (Player*)actor;
    Player_MainPickupTarget* pickup =
        (Player_MainPickupTarget*)&player->mainIndexData;

    Player_actor_Movement_Pickup_jump_common(
        actor, &pickup->targetPos);
    actor->world.rot.y = actor->shape.rot.y;
}

s32 Player_actor_CulcAnimation_Pickup_jump(Actor* actor, f32* frame) {
    return func_808B488C_jp(actor, frame);
}

void Player_actor_ObjCheck_Pickup_jump(Actor* actor, Game* game) {
    func_808B4DAC_jp(actor, game);
}

void Player_actor_BGcheck_Pickup_jump(Actor* actor) {
    Player_actor_BGcheck_common_type3(actor);
}

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/actors/player_actor/m_player/func_808C8598_jp.s")

void Player_actor_SearchAnimation_Pickup_jump(Actor* actor, f32 frame) {
    if (!func_808B5698_jp(actor, frame)) {
        Player_actor_Set_Item_Pickup_jump(actor);
    }
}

void Player_actor_request_proc_index_fromPickup_jump(
    Actor* actor, Game* game, s32 end) {
    Player* player = (Player*)actor;

    if (end) {
        Player_MainPickupJump* state =
            (Player_MainPickupJump*)&player->mainIndexData;

        if (state->exchangeFlag) {
            if (Player_actor_request_main_pickup_exchange(
                    game, &state->targetPos, state->item, 21)) {
                return;
            }
        } else {
            func_808B3648_jp(actor);
            func_808C1064_jp(game, -5.0f, 0, 1);
        }
    }
}

void Player_actor_main_Pickup_jump(Actor* actor, Game* game) {
    f32 frame;
    s32 end;
    Player_actor_Movement_Pickup_jump(actor);
    Player_actor_Reinput_force_position_angle(actor, game);
    end = Player_actor_CulcAnimation_Pickup_jump(actor, &frame);
    Player_actor_SearchAnimation_Pickup_jump(actor, frame);
    Player_actor_recover_lean_angle(actor);
    func_808B36F4_jp(actor);
    Player_actor_ObjCheck_Pickup_jump(actor, game);
    Player_actor_BGcheck_Pickup_jump(actor);
    func_808BF410_jp(actor, game);
    Player_actor_request_proc_index_fromPickup_jump(actor, game, end);
}

/* GameCube Player_actor_request_main_pickup_furniture. */
s32 func_808C89DC_jp(Game* game, s32 slot, u16 item, const xyz_t* pos) {
    extern s32 func_808B87FC_jp(s32);
    if (func_808B87FC_jp(0x20) == FALSE) {
        Player* player = get_player_actor_withoutCheck((Game_Play*)game);
        PlayerPickupJumpNativeRequest* request = (PlayerPickupJumpNativeRequest*)player->unk_0D58;
        request->slot = slot;
        request->item = item;
        request->itemPos = *pos;
        func_808B3334_jp((Game_Play*)game, 0x20, 8);
        return TRUE;
    }
    return FALSE;
}

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/actors/player_actor/m_player/func_808C8A64_jp.s")

void Player_actor_settle_main_Pickup_furniture(Actor* actor, Game* game) {
    MyRoomClip* room = common_data.clip.myRoomClip;

    if (room != NULL) {
        (*(PlayerLeafPickupProc*)(void*)
            &room->unk_38[0x18])();
    }
}

void Player_actor_Movement_Pickup_furniture_common(Actor* actor, const xyz_t* target) {
    f32 dx = target->x - actor->world.pos.x;
    f32 dz = target->z - actor->world.pos.z;
    if (dx != 0.0f || dz != 0.0f) {
        s16 yaw = atans_table(dz, dx);
        add_calc_short_angle2(&actor->shape.rot.y, yaw, 0.5f, 5000, 100);
    }
    func_808B3C10_jp(actor, 0.75f);
}

void Player_actor_Movement_Pickup_furniture(Actor* actor) {
    Player* player = (Player*)actor;
    Player_MainPickupTarget* pickup =
        (Player_MainPickupTarget*)&player->mainIndexData;

    Player_actor_Movement_Pickup_furniture_common(
        actor, &pickup->targetPos);
    actor->world.rot.y = actor->shape.rot.y;
}

s32 Player_actor_CulcAnimation_Pickup_furniture(Actor* actor, f32* frame) {
    return func_808B488C_jp(actor, frame);
}

void Player_actor_ObjCheck_Pickup_furniture(Actor* actor, Game* game) {
    func_808B4DAC_jp(actor, game);
}

void Player_actor_BGcheck_Pickup_furniture(Actor* actor) {
    Player_actor_BGcheck_common_type3(actor);
}

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/actors/player_actor/m_player/func_808C8CF0_jp.s")

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/actors/player_actor/m_player/func_808C8F64_jp.s")

void Player_actor_SearchAnimation_Pickup_furniture(Actor* actor, Game* game, f32 frame) {
    if (!func_808B5698_jp(actor, frame)) {
        Player_actor_Set_Item_Pickup_furniture(actor);
        Player_actor_SetSound_Pickup_furniture(actor, game);
        func_808B9594_jp(actor, game, FALSE, FALSE);
    }
}

void Player_actor_request_proc_index_fromPickup_furniture(
    Actor* actor, Game* game, s32 end) {
    Player* player = (Player*)actor;

    if (end) {
        Player_MainPickupFurniture* state =
            (Player_MainPickupFurniture*)&player->mainIndexData;

        if (state->exchangeFlag) {
            if (Player_actor_request_main_pickup_exchange(
                    game, &state->targetPos, state->item, 21)) {
                return;
            }
        } else {
            func_808B3648_jp(actor);
            func_808C1064_jp(game, -5.0f, 0, 1);
        }
    }
}

void Player_actor_main_Pickup_furniture(Actor* actor, Game* game) {
    f32 frame;
    s32 end;
    Player_actor_Movement_Pickup_furniture(actor);
    Player_actor_Reinput_force_position_angle(actor, game);
    end = Player_actor_CulcAnimation_Pickup_furniture(actor, &frame);
    Player_actor_SearchAnimation_Pickup_furniture(actor, game, frame);
    Player_actor_recover_lean_angle(actor);
    func_808B36F4_jp(actor);
    Player_actor_ObjCheck_Pickup_furniture(actor, game);
    Player_actor_BGcheck_Pickup_furniture(actor);
    func_808BF410_jp(actor, game);
    Player_actor_request_proc_index_fromPickup_furniture(actor, game, end);
}

s32 Player_actor_request_main_pickup_exchange(Game* game, const xyz_t* pos,
                     u16 item, s32 priority) {
    if (func_808B8874_jp(game, 33, priority)) {
        PlayerRequestView* player =
            (PlayerRequestView*)get_player_actor_withoutCheck(
                (Game_Play*)game);
        PlayerItemPositionRequest* request =
            &player->request.pickupExchange;

        func_808B3334_jp((Game_Play*)game, 33, priority);
        request->pos = *pos;
        request->item = item;
        return TRUE;
    }
    return FALSE;
}

void Player_actor_setup_main_Pickup_exchange(Actor* actor, Game* game) {
    Player* player = (Player*)actor;
    PlayerItemPositionRequest* req =
        &((PlayerRequestView*)actor)->request.pickupExchange;
    Player_MainPickupExchange* state =
        (Player_MainPickupExchange*)&player->mainIndexData;
    s32 animIndex;
    s32 partTableIndex;

    state->target = req->pos;
    state->item = req->item;
    state->msgMode = 0;
    state->submenuFlag = FALSE;

    func_808B846C_jp(actor, 0x7F, -5.0f,
                     &animIndex, &partTableIndex);

    if (animIndex != 0x7F) {
        partTableIndex = 3;
    }

    func_808B4924_jp(actor, game, 0x7F, animIndex,
                     1.0f, 1.0f, 1.0, -5.0f, partTableIndex);
    func_808B3BD0_jp(player, (Game_Play*)game);
}

void func_808C9288_jp(Actor* actor, Game* game) {
    Player* player = (Player*)actor;
    Player_MainPickupExchange* state =
        (Player_MainPickupExchange*)&player->mainIndexData;

    if (state->submenuFlag == FALSE &&
        common_data.clip.unk_074 != NULL &&
        common_data.clip.unk_074->playerDropEntry != NULL) {
        u16 item = state->item;
        Player_MainPickupExchange* current = state;
        s32 utX;
        s32 utZ;

        if (mFI_Wpos2UtNum(&utX, &utZ, current->target)) {
            common_data.clip.unk_074->playerDropEntry(
                (Game_Play*)game, item, utX, utZ, 0);
        }
    }
}

void Player_actor_Movement_Pickup_exchange(Actor* actor) {
    func_808B3C10_jp(actor, 0.55f);
}

s32 Player_actor_CulcAnimation_Pickup_exchange(Actor* actor) {
    f32 frame;
    return func_808B488C_jp(actor, &frame);
}

void Player_actor_ObjCheck_Pickup_exchange(Actor* actor, Game* game) {
    func_808B4DAC_jp(actor, game);
}

void Player_actor_BGcheck_Pickup_exchange(Actor* actor) {
    Player_actor_BGcheck_common_type1(actor);
}

void func_808C93B4_jp(Actor* actor UNUSED) {
    s32 message;
    Color_RGBA8 color;

    message = common_data.unk_10001 == 0 ? 0x17B2 : 0x17B3;
    mDemo_Set_msg_num(message);
    mDemo_Set_talk_display_name(0);
    mDemo_Set_ListenAble();

    color.r = 255;
    color.g = 255;
    color.b = 20;
    color.a = 255;

    mDemo_Set_talk_window_color(&color);
    mChoice_Clear_ChoseNum(mChoice_Get_base_window_p());
}


s32 Player_actor_MessageControl_Pickup_exchange(Actor* actor, Game* game) {
    Player* player = (Player*)actor;
    Player_MainPickupExchange* state =
        (Player_MainPickupExchange*)&player->mainIndexData;
    s32* mode = &state->msgMode;

    switch (*mode) {
        case 0:
            if (mDemo_Check(9, actor) == FALSE) {
                mDemo_Request(9, actor, func_808C93B4_jp);
            } else {
                *mode = 1;
            }
            return -1;

        case 1: {
            s32 choice =
                mChoice_Get_ChoseNum(mChoice_Get_base_window_p());

            if (choice == 0) {
                *mode = 2;
                state->submenuFlag = TRUE;
            } else if (choice == 1) {
                *mode = 3;
                state->submenuFlag = FALSE;
            }
            return -1;
        }

        case 2:
            if (mDemo_Check(9, actor) == FALSE) {
                Game_Play* play = (Game_Play*)game;
                Submenu* submenu = &play->submenu;

                mSM_open_submenu_new2(
                    submenu, 1, 13, state->item, 0,
                    actor->shape.rot.y);
            }
            return -1;

        case 3:
            if (mDemo_Check(9, actor) == FALSE) {
                return 7;
            }
            return -1;

        default:
            return -1;
    }
}

void Player_actor_request_proc_index_fromPickup_exchange(Game* game, s32 index) {
    if (index == 7) {
        Player_actor_request_main_wait_all(game, -5.0f, 0, 34);
    }
}

void Player_actor_main_Pickup_exchange(Actor* actor, Game* game) {
    s32 index;
    Player_actor_Movement_Pickup_exchange(actor);
    Player_actor_CulcAnimation_Pickup_exchange(actor);
    Player_actor_Reinput_force_position_angle(actor, game);
    Player_actor_recover_lean_angle(actor);
    func_808B3828_jp(actor);
    Player_actor_ObjCheck_Pickup_exchange(actor, game);
    Player_actor_BGcheck_Pickup_exchange(actor);
    index = Player_actor_MessageControl_Pickup_exchange(actor, game);
    func_808BF410_jp(actor, game);
    Player_actor_request_proc_index_fromPickup_exchange(game, index);
}

s32 func_808C963C_jp(Game* game) {
    Player* player = get_player_actor_withoutCheck((Game_Play*)game);
    s32 index = player->nowMainIndex;
    if (index == 7 || index == 8 || index == 9 || index == 10) {
        return TRUE;
    }
    return FALSE;
}

s32 Player_actor_request_main_sitdown(Game* game, s32 index, const xyz_t* pos, s32 furnitureIndex, s32 priority) {
    if (func_808B8874_jp(game, 34, priority) && func_808C963C_jp(game)) {
        Player* player = get_player_actor_withoutCheck((Game_Play*)game);
        PlayerRequestView* requestPlayer = (PlayerRequestView*)player;
        PlayerSitdownRequest* request = &requestPlayer->request.sitdown;
        request->angle = func_808B5348_jp(index);
        request->pos = *pos;
        request->pos.y = player->actor.world.pos.y;
        request->furnitureIndex = furnitureIndex;
        func_808B3334_jp((Game_Play*)game, 34, priority);
        return TRUE;
    }
    return FALSE;
}

void Player_actor_settle_main_Sitdown(Actor* actor, Game* game) {
    Player* player = (Player*)actor;
    cKF_SkeletonInfo_R_AnimationMove_dt(&player->skeletonInfo0);
    actor->world.rot.y = actor->shape.rot.y;
    actor->shape.shadowSizeRate = 0.0f;
    actor->shape.shadowAlphaRate = 0.0f;
}

/* GameCube Player_actor_setup_main_Sitdown; native N64 parameters retained. */
void func_808C978C_jp(Actor* actor, Game* game) {
    Player* player = (Player*)actor;
    SkeletonInfoR* keyf;
    Player_MainSitdown* mainSitdown =
        &player->mainIndexData.sitdown;
    PlayerSitdownRequest* request =
        &((PlayerRequestView*)actor)->request.sitdown;

    keyf = &player->skeletonInfo0;

    mainSitdown->ftrIdx = request->furnitureIndex;
    actor->world.rot.y = request->angle;

    cKF_SkeletonInfo_R_Animation_Set_base_shape_trs(
        keyf, 0.0f, 1000.0f, 0.0f, 0, 0, 0x4000);

    cKF_SkeletonInfo_R_AnimationMove_ct_base(
        &actor->world.pos, &request->pos,
        actor->shape.rot.y, request->angle, 5.0f, keyf, 5);

    func_808B4A44_jp(actor, game, 0x23, 0x23,
                     1.0f, 1.0f, 1.0, -3.0f, 0, 0);

    func_808B3BD0_jp(player, (Game_Play*)game);
    Player_actor_sound_JUMP(actor);
}

s32 Player_actor_CulcAnimation_Sitdown(Actor* actor, f32* frame) {
    return func_808B488C_jp(actor, frame);
}

void Player_actor_SetSound_Sitdown(Actor* actor, Game* game) {
    Player* player = (Player*)actor;
    if (func_808B5844_jp(&player->skeletonInfo0.frameControl, 18.0f)) {
        Player_actor_sound_SIT(actor, game);
    }
}

void Player_actor_SearchAnimation_Sitdown(Actor* actor, Game* game, f32 frame) {
    if (!func_808B5698_jp(actor, frame)) {
        Player_actor_SetSound_Sitdown(actor, game);
    }
    Player_actor_DisappearShadow_fromAnimationFrame(actor, 0.0f, 15.0f);
}

void Player_actor_Movement_Sitdown(Actor* actor) {
    Player* player = (Player*)actor;
    cKF_SkeletonInfo_R_AnimationMove_base(&actor->world.pos, &actor->shape.rot.y, &actor->scale,
                                         actor->world.rot.y, &player->skeletonInfo0);
    func_808B3D28_jp(actor, FALSE);
}

void Player_actor_ObjCheck_Sitdown(Actor* actor, Game* game) {
    func_808B4DAC_jp(actor, game);
}

void Player_actor_request_proc_index_fromSitdown(Actor* actor, Game* game, s32 end) {
    Player* player = (Player*)actor;
    if (end) {
        Player_actor_request_main_sitdown_wait(game, player->mainIndexData.sitdown.ftrIdx, 21);
    }
}

void Player_actor_main_Sitdown(Actor* actor, Game* game) {
    f32 frame;
    s32 end = Player_actor_CulcAnimation_Sitdown(actor, &frame);
    Player_actor_SearchAnimation_Sitdown(actor, game, frame);
    Player_actor_Movement_Sitdown(actor);
    Player_actor_Reinput_force_position_angle(actor, game);
    Player_actor_recover_lean_angle(actor);
    func_808B36F4_jp(actor);
    Player_actor_ObjCheck_Sitdown(actor, game);
    func_808BF410_jp(actor, game);
    Player_actor_request_proc_index_fromSitdown(actor, game, end);
}

s32 Player_actor_request_main_sitdown_wait(Game* game, s32 furnitureIndex, s32 priority) {
    if (func_808B8874_jp(game, 35, priority)) {
        PlayerRequestView* player = (PlayerRequestView*)get_player_actor_withoutCheck((Game_Play*)game);
        player->request.sitdownFurnitureIndex = furnitureIndex;
        func_808B3334_jp((Game_Play*)game, 35, priority);
        return TRUE;
    }
    return FALSE;
}

void Player_actor_setup_main_Sitdown_wait(Actor* actor, Game* game) {
    Player* player = (Player*)actor;
    PlayerRequestView* request = (PlayerRequestView*)actor;

    player->mainIndexData.sitdown.ftrIdx =
        request->request.sitdownFurnitureIndex;

    func_808B4924_jp(actor, game, 0x24, 0x24,
                     1.0f, 1.0f, 1.0, -5.0f, 0);
    func_808B3BD0_jp(player, (Game_Play*)game);
}

void Player_actor_Movement_Sitdown_wait(Actor* actor) {
    func_808B3D28_jp(actor, FALSE);
}

s32 Player_actor_CulcAnimation_Sitdown_wait(Actor* actor) {
    f32 frame;
    return func_808B488C_jp(actor, &frame);
}

void func_808C9B78_jp(Actor* actor, Game* game) {
    Player* player = (Player*)actor;
    Game* game_play = game;
    s32 furniture = player->mainIndexData.sitdown.ftrIdx;

    if (Player_actor_GetController_move_percentX() ||
        Player_actor_GetController_move_percentY()) {
        func_808C9C60_jp(game_play, furniture, 0x16);
    }
}

void Player_actor_main_Sitdown_wait(Actor* actor, Game* game) {
    Player_actor_Movement_Sitdown_wait(actor);
    Player_actor_Reinput_force_position_angle(actor, game);
    Player_actor_CulcAnimation_Sitdown_wait(actor);
    Player_actor_recover_lean_angle(actor);
    func_808B36F4_jp(actor);
    func_808BF410_jp(actor, game);
    Player_actor_request_proc_index_fromSitdown_wait(actor, game);
    Player_actor_main_Sitdown_wait_other_func2(actor, game);
}

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/actors/player_actor/m_player/func_808C9C60_jp.s")

/* GameCube Player_actor_setup_main_Standup; native N64 parameters retained. */
void func_808C9D40_jp(Actor* actor, Game* game) {
    Player* player = (Player*)actor;
    SkeletonInfoR* keyf;
    PlayerRequestView* request = (PlayerRequestView*)actor;
    s32 furnitureIndex;

    keyf = &player->skeletonInfo0;
    furnitureIndex = request->request.sitdownFurnitureIndex;

    cKF_SkeletonInfo_R_Animation_Set_base_shape_trs(
        keyf, 0.0f, 1000.0f, 0.0f, 0, 0, 0x4000);

    cKF_SkeletonInfo_R_AnimationMove_ct_base(
        &actor->world.pos, &actor->world.pos,
        actor->shape.rot.y, 0, 0.0f, keyf, 1);

    func_808B4A44_jp(actor, game, 0x25, 0x25,
                     1.0f, 1.0f, 1.0, -3.0f, 0, 0);

    func_808B3BD0_jp(player, (Game_Play*)game);
    Player_actor_sound_STANDUP(actor, furnitureIndex);
}

void Player_actor_settle_main_Standup(Actor* actor, Game* game) {
    Player* player = (Player*)actor;
    cKF_SkeletonInfo_R_AnimationMove_dt(&player->skeletonInfo0);
    actor->shape.shadowSizeRate = 1.0f;
    actor->shape.shadowAlphaRate = 1.0f;
}

s32 Player_actor_CulcAnimation_Standup(Actor* actor, f32* frame) {
    return func_808B488C_jp(actor, frame);
}

void Player_actor_ControlShadow_Standup(Actor* actor) {
    func_808B5E8C_jp(actor, 12.0f, 8.0f);
}

void Player_actor_SetSound_Standup(Actor* actor) {
    Player* player = (Player*)actor;
    if (func_808B5844_jp(&player->skeletonInfo0.frameControl, 17.0f)) {
        Player_actor_sound_LANDING(actor);
    }
}

void Player_actor_SearchAnimation_Standup(Actor* actor, f32 frame) {
    if (!func_808B5698_jp(actor, frame)) {
        Player_actor_SetSound_Standup(actor);
    }
    Player_actor_ControlShadow_Standup(actor);
}

void Player_actor_Movement_Standup(Actor* actor) {
    Player* player = (Player*)actor;
    cKF_SkeletonInfo_R_AnimationMove_base(&actor->world.pos, &actor->shape.rot.y, &actor->scale,
                                         actor->world.rot.y, &player->skeletonInfo0);
    func_808B3D28_jp(actor, FALSE);
}

void Player_actor_ObjCheck_Standup(Actor* actor, Game* game) {
    func_808B4DAC_jp(actor, game);
}

void Player_actor_request_proc_index_fromStandup(Actor* actor, Game* game, s32 end) {
    if (end) {
        func_808B3648_jp(actor);
        Player_actor_request_main_wait_all(game, -5.0f, 0, 1);
    }
}

void Player_actor_main_Standup(Actor* actor, Game* game) {
    f32 frame;
    s32 end = Player_actor_CulcAnimation_Standup(actor, &frame);
    Player_actor_SearchAnimation_Standup(actor, frame);
    Player_actor_Movement_Standup(actor);
    Player_actor_Reinput_force_position_angle(actor, game);
    Player_actor_recover_lean_angle(actor);
    func_808B36F4_jp(actor);
    Player_actor_ObjCheck_Standup(actor, game);
    func_808BF410_jp(actor, game);
    Player_actor_request_proc_index_fromStandup(actor, game, end);
}

/* Native axe and insect-net state functions, named from corresponding GameCube source. */
#define Player_actor_ObjCheck_Swing_axe func_808CA798_jp
#define Player_actor_ObjCheck_Slip_net func_808CB598_jp
#define Player_actor_ObjCheck_Ready_net func_808CB8FC_jp
#define Player_actor_ObjCheck_Ready_walk_net func_808CBEF8_jp
#define Player_actor_ObjCheck_Swing_net func_808CCB70_jp
#define Player_actor_ObjCheck_Pull_net func_808CCF54_jp
#define Player_actor_ObjCheck_Stop_net func_808CD380_jp
#define Player_actor_ObjCheck_Notice_net func_808CD76C_jp
#define Player_actor_BGcheck_Swing_axe func_808CA7B8_jp
#define Player_actor_BGcheck_Slip_net func_808CB5B8_jp
#define Player_actor_BGcheck_Ready_net func_808CB91C_jp
#define Player_actor_BGcheck_Ready_walk_net func_808CBF18_jp
#define Player_actor_BGcheck_Swing_net func_808CCB90_jp
#define Player_actor_BGcheck_Pull_net func_808CCF74_jp
#define Player_actor_BGcheck_Stop_net func_808CD3A0_jp
#define Player_actor_BGcheck_Notice_net func_808CD78C_jp
#define Player_actor_CulcAnimation_Swing_axe func_808CA268_jp
#define Player_actor_CulcAnimation_Air_axe func_808CAAEC_jp
#define Player_actor_CulcAnimation_Reflect_axe func_808CAF04_jp
#define Player_actor_CulcAnimation_Pull_net func_808CCF34_jp
#define Player_actor_CulcAnimation_Putaway_net func_808CDC60_jp
#define Player_actor_CulcAnimation_Slip_net func_808CB578_jp
#define Player_actor_CulcAnimation_Ready_net func_808CB8DC_jp
#define Player_actor_CulcAnimation_Stop_net func_808CD360_jp
#define Player_actor_CulcAnimation_Notice_net func_808CD6F4_jp
#define Player_actor_Movement_Air_axe func_808CAACC_jp
#define Player_actor_Movement_Slip_net func_808CB554_jp
#define Player_actor_Movement_Ready_net func_808CB8B8_jp
#define Player_actor_Movement_Swing_net func_808CCABC_jp
#define Player_actor_Movement_Stop_net func_808CD340_jp
#define Player_actor_Movement_Notice_net func_808CD6B4_jp
#define Player_actor_Movement_Putaway_net func_808CDC40_jp
#define Player_actor_SearchAnimation_Swing_net func_808CCB28_jp
#define Player_actor_SearchAnimation_Pull_net func_808CCF94_jp
#define Player_actor_Movement_Swing_axe func_808CA23C_jp
#define Player_actor_SetEffect_Swing_axe func_808CA3C4_jp
#define Player_actor_Check_BirthBee_Swing_axe func_808CA724_jp
#define Player_actor_SetEffect_Air_axe func_808CAB0C_jp
#define Player_actor_SetSound_Air_axe func_808CAB2C_jp
#define Player_actor_settle_main_Reflect_axe func_808CAE90_jp
#define Player_actor_Movement_Reflect_axe func_808CAEAC_jp
#define Player_actor_SetEffectHit_Reflect_axe func_808CAF24_jp
#define Player_actor_SetEffect_Reflect_axe func_808CAF50_jp
#define Player_actor_SetAngleSpeedF_Reflect_axe func_808CAF8C_jp
#define Player_actor_request_proc_index_fromSwing_axe func_808CA7D8_jp
#define Player_actor_main_Swing_axe func_808CA93C_jp
#define Player_actor_request_proc_index_fromAir_axe func_808CABA8_jp
#define Player_actor_main_Air_axe func_808CACB8_jp
#define Player_actor_request_proc_index_fromReflect_axe func_808CB17C_jp
#define Player_actor_main_Reflect_axe func_808CB28C_jp
#define Player_actor_request_main_slip_net func_808CB32C_jp
#define Player_actor_request_main_swing_net func_808CC108_jp
#define Player_actor_request_main_pull_net func_808CCCF4_jp
#define Player_actor_request_main_ready_net func_808CB7E4_jp
#define Player_actor_request_main_ready_walk_net func_808CBABC_jp
#define Player_actor_request_main_stop_net func_808CD280_jp
#define Player_actor_Set_FootMark func_808CB4A4_jp
#define Player_actor_settle_main_Slip_net func_808CB534_jp
#define Player_actor_SearchAnimation_Slip_net func_808CB5D8_jp
#define Player_actor_request_proc_index_fromSlip_net func_808CB6BC_jp
#define Player_actor_main_Slip_net func_808CB74C_jp
#define Player_actor_request_proc_index_fromReady_net func_808CB93C_jp
#define Player_actor_main_Ready_net func_808CBA3C_jp
#define Player_actor_SearchAnimation_Ready_walk_net func_808CBC8C_jp
#define Player_actor_Movement_Ready_walk_net func_808CBCE8_jp
#define Player_actor_CulcAnimation_Ready_walk_net func_808CBB90_jp
#define Player_actor_request_proc_index_fromReady_walk_net func_808CBF38_jp
#define Player_actor_main_Ready_walk_net func_808CC064_jp
#define Player_actor_SetEffect_Swing_net func_808CC240_jp
#define Player_actor_settle_main_Swing_net func_808CC380_jp
#define Player_actor_CheckCaptureForce_forNet func_808CC7B4_jp
#define Player_actor_CatchSomethingCheck_common func_808CC988_jp
#define Player_actor_CatchSomethingCheck_Swing_net func_808CCA60_jp
#define Player_actor_CulcAnimation_Swing_net func_808CCADC_jp
#define Player_actor_request_proc_index_fromSwing_net func_808CCBB0_jp
#define Player_actor_HitBGCheck_Swing_net func_808CC3A0_jp
#define Player_actor_CorrectSomething_Swing_net func_808CCA80_jp
#define Player_actor_main_Swing_net func_808CCC20_jp
#define Player_actor_Movement_Pull_net func_808CCE5C_jp
#define Player_actor_CorrectSomething_Pull_net func_808CCEC8_jp
#define Player_actor_MessageControl_Pull_net func_808CD0EC_jp
#define Player_actor_request_proc_index_fromPull_net func_808CD188_jp
#define Player_actor_main_Pull_net func_808CD1C8_jp
#define Player_actor_request_proc_index_fromStop_net func_808CD3C0_jp
#define Player_actor_main_Stop_net func_808CD3EC_jp
#define Player_actor_set_eye_pattern_Notice_net func_808CD714_jp
#define Player_actor_CorrectSomething_Notice_net func_808CD6D4_jp
#define Player_actor_MessageControl_Notice_net func_808CD7AC_jp
#define Player_actor_request_proc_index_fromNotice_net func_808CD9E8_jp
#define Player_actor_main_Notice_net func_808CDA78_jp
extern s32 func_808BAE38_jp(Actor*, u16, s32, s32, s16*);
extern void func_808CA288_jp(Actor*, Game*, s16);
extern void Player_actor_request_proc_index_fromSwing_axe(Actor*, Game*, s32);
extern void Player_actor_request_proc_index_fromAir_axe(Actor*, Game*, s32);
extern void Player_actor_request_proc_index_fromReflect_axe(Actor*, Game*, s32);
extern void Player_actor_Set_FootMark(Actor*, Game*);
extern void Player_actor_SearchAnimation_Slip_net(Actor*, Game*);
extern void Player_actor_request_proc_index_fromSlip_net(Actor*, Game*, s32);
extern void Player_actor_request_proc_index_fromReady_net(Actor*, Game*);
extern void Player_actor_Movement_Ready_walk_net(Actor*, Game*, f32*);
extern void Player_actor_CulcAnimation_Ready_walk_net(Actor*, f32, f32*);
extern void Player_actor_request_proc_index_fromReady_walk_net(Actor*, Game*);
extern void Player_actor_SetEffect_Swing_net(Actor*, Game*);
extern s32 Player_actor_CatchSomethingCheck_common(Actor*, f32);
extern s32 Player_actor_HitBGCheck_Swing_net(Actor*, Game*);
extern void Player_actor_CorrectSomething_Swing_net(Actor*);
extern void Player_actor_CorrectSomething_Pull_net(Actor*);
extern s32 Player_actor_MessageControl_Pull_net(Actor*);
extern void Player_actor_request_proc_index_fromPull_net(Actor*, Game*, s32, s32);
extern void Player_actor_CorrectSomething_Notice_net(Actor*);
extern s32 Player_actor_MessageControl_Notice_net(Actor*, Game*, s32);
extern void Player_actor_request_proc_index_fromNotice_net(Actor*, Game*, s32);
void Player_actor_ObjCheck_Swing_axe(Actor* actor, Game* game);
void Player_actor_ObjCheck_Slip_net(Actor* actor, Game* game);
void Player_actor_ObjCheck_Ready_net(Actor* actor, Game* game);
void Player_actor_ObjCheck_Ready_walk_net(Actor* actor, Game* game);
void Player_actor_ObjCheck_Swing_net(Actor* actor, Game* game);
void Player_actor_ObjCheck_Pull_net(Actor* actor, Game* game);
void Player_actor_ObjCheck_Stop_net(Actor* actor, Game* game);
void Player_actor_ObjCheck_Notice_net(Actor* actor, Game* game);
void Player_actor_BGcheck_Swing_axe(Actor* actor);
void Player_actor_BGcheck_Slip_net(Actor* actor);
void Player_actor_BGcheck_Ready_net(Actor* actor);
void Player_actor_BGcheck_Ready_walk_net(Actor* actor);
void Player_actor_BGcheck_Swing_net(Actor* actor);
void Player_actor_BGcheck_Pull_net(Actor* actor);
void Player_actor_BGcheck_Stop_net(Actor* actor);
void Player_actor_BGcheck_Notice_net(Actor* actor);
s32 Player_actor_CulcAnimation_Swing_axe(Actor* actor, f32* frame);
s32 Player_actor_CulcAnimation_Air_axe(Actor* actor, f32* frame);
s32 Player_actor_CulcAnimation_Reflect_axe(Actor* actor, f32* frame);
s32 Player_actor_CulcAnimation_Pull_net(Actor* actor, f32* frame);
s32 Player_actor_CulcAnimation_Putaway_net(Actor* actor, f32* frame);
void Player_actor_CulcAnimation_Slip_net(Actor* actor);
void Player_actor_CulcAnimation_Ready_net(Actor* actor);
s32 Player_actor_CulcAnimation_Stop_net(Actor* actor);
s32 Player_actor_CulcAnimation_Notice_net(Actor* actor);
void Player_actor_Movement_Air_axe(Actor* actor);
s32 Player_actor_Movement_Slip_net(Actor* actor);
s32 Player_actor_Movement_Ready_net(Actor* actor);
void Player_actor_Movement_Swing_net(Actor* actor);
void Player_actor_Movement_Stop_net(Actor* actor);
void Player_actor_Movement_Notice_net(Actor* actor);
void Player_actor_Movement_Putaway_net(Actor* actor);
void Player_actor_SearchAnimation_Swing_net(Actor* actor, Game* game, f32 frame);
void Player_actor_SearchAnimation_Pull_net(Actor* actor, Game* game, f32 frame);
void Player_actor_Movement_Swing_axe(Actor* actor);
void Player_actor_SetEffect_Swing_axe(Actor* actor, Game* game);
void Player_actor_Check_BirthBee_Swing_axe(Actor* actor);
void Player_actor_SetEffect_Air_axe(Actor* actor, Game* game);
void Player_actor_SetSound_Air_axe(Actor* actor);
void Player_actor_settle_main_Reflect_axe(Actor* actor, Game* game);
void Player_actor_Movement_Reflect_axe(Actor* actor);
void Player_actor_SetEffectHit_Reflect_axe(Actor* actor, Game* game, s16 type);
void Player_actor_SetEffect_Reflect_axe(Actor* actor, Game* game);
void Player_actor_SetAngleSpeedF_Reflect_axe(Actor* actor);
void Player_actor_main_Swing_axe(Actor* actor, Game* game);
void Player_actor_main_Air_axe(Actor* actor, Game* game);
void Player_actor_main_Reflect_axe(Actor* actor, Game* game);
s32 Player_actor_request_main_slip_net(Game* game, s32 priority);
s32 Player_actor_request_main_swing_net(Game* game, s32 priority);
s32 Player_actor_request_main_pull_net(Game* game, s32 priority);
s32 Player_actor_request_main_ready_net(Game* game, s32 priority);
s32 Player_actor_request_main_ready_walk_net(Game* game, s32 priority);
s32 Player_actor_request_main_stop_net(Game* game, s32 priority);
void Player_actor_settle_main_Slip_net(Actor* actor, Game* game);
void Player_actor_main_Slip_net(Actor* actor, Game* game);
void Player_actor_main_Ready_net(Actor* actor, Game* game);
void Player_actor_SearchAnimation_Ready_walk_net(Actor* actor, Game* game, f32 frame);
void Player_actor_main_Ready_walk_net(Actor* actor, Game* game);
void Player_actor_settle_main_Swing_net(Actor* actor, Game* game);
s32 Player_actor_CheckCaptureForce_forNet(Actor* actor, u32* label, s8* type);
s32 Player_actor_CatchSomethingCheck_Swing_net(Actor* actor);
s32 Player_actor_CulcAnimation_Swing_net(Actor* actor, f32* frame, s32 checkType);
void Player_actor_request_proc_index_fromSwing_net(Actor* actor, Game* game, s32 end, s32 hit, s32 caught);
void Player_actor_main_Swing_net(Actor* actor, Game* game);
void Player_actor_Movement_Pull_net(Actor* actor);
void Player_actor_main_Pull_net(Actor* actor, Game* game);
void Player_actor_request_proc_index_fromStop_net(Game* game, s32 ready);
void Player_actor_main_Stop_net(Actor* actor, Game* game);
void Player_actor_set_eye_pattern_Notice_net(Actor* actor, s32 end);
void Player_actor_main_Notice_net(Actor* actor, Game* game);

s32 Player_actor_request_main_swing_axe_all(Game* game, xyz_t* pos, u16 item,
                     s32 utX, s32 utZ, s32 priority) {
    if (func_808B8874_jp(game, 37, priority)) {
        PlayerRequestView* player =
            (PlayerRequestView*)get_player_actor_withoutCheck((Game_Play*)game);

        player->request.swingAxe.target = *pos;
        player->request.swingAxe.item = item;
        player->request.swingAxe.utX = utX;
        player->request.swingAxe.utZ = utZ;
        player->request.swingAxe.morphSpeed = -5.0f;
        func_808B3334_jp((Game_Play*)game, 37, priority);
        return TRUE;
    }
    return FALSE;
}

void Player_actor_setup_main_Swing_axe(Actor* actor, Game* game) {
    Player* player = (Player*)actor;
    PlayerSwingAxeRequest* req =
        &((PlayerRequestView*)actor)->request.swingAxe;
    Player_MainSwingAxe* state = &player->mainIndexData.swingAxe;

    f32 speed;

    state->axeCommon.target = req->target;
    state->axeCommon.item = req->item;
    state->treeUtX = req->utX;
    state->treeUtZ = req->utZ;
    state->beeFlag = FALSE;
    state->beeAngle = 0;
    state->beeCounter = 0;

    speed = req->morphSpeed;

    func_808B4A44_jp(actor, game, 0x1F, 0x1F,
                     1.0f, 1.0f, 1.0, speed, 0, 0);
    func_808B3BD0_jp(player, (Game_Play*)game);
}

void func_808CA1A8_jp(Actor* actor, const xyz_t* axePos) {
    f32 z;
    f32 x;

    x = axePos->x - actor->world.pos.x;
    z = axePos->z - actor->world.pos.z;
    if (x != 0.0f || z != 0.0f) {
        s16 target = atans_table(z, x);

        add_calc_short_angle2(&actor->shape.rot.y, target, 0.5f, 5000, 100);
    }
    func_808B3C10_jp(actor, 0.75f);
}

void Player_actor_Movement_Swing_axe(Actor* actor) {
    Player* player = (Player*)actor;
    func_808CA1A8_jp(actor, &player->mainIndexData.swingAxe.axeCommon.target);
    actor->world.rot.y = actor->shape.rot.y;
}

s32 Player_actor_CulcAnimation_Swing_axe(Actor* actor, f32* frame) {
    return func_808B488C_jp(actor, frame);
}

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/actors/player_actor/m_player/func_808CA288_jp.s")

void Player_actor_SetEffect_Swing_axe(Actor* actor, Game* game) {
    func_808CA288_jp(actor, game, 0);
    func_808B7E6C_jp(actor, game);
}


extern s32 func_800B5CD4_jp(void);

s32 func_808CA400_jp(Actor* actor, Game_Play* play,
                     u16 item, s32 utX, s32 utZ) {
    s32 count;
    xyz_t pos;
    Player* player = (Player*)actor;
    NativeSeasonClip* clip =
        (NativeSeasonClip*)common_data.clip.unk_074;

    if (clip != NULL && clip->cutCount != NULL) {
        count = clip->cutCount(play, utX, utZ);

        if (item != 0x5E) {
            ((NativeSeasonClip*)common_data.clip.unk_074)
                ->fruitDrop(item, utX, utZ, &pos);
        } else if (func_800B5CD4_jp()) {
            player->mainIndexData.swingAxe.beeCounter = 5;
        }

        if (count <= 0) {
            return bg_item_fg_sub(item, 0);
        }
    }

    return item;
}

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/actors/player_actor/m_player/func_808CA4C8_jp.s")

void func_808CA62C_jp(Actor* actor) {
    extern s32 func_808B5844_jp(FrameControl* frameControl, f32 frame);
    Player* player = (Player*)actor;

    if (func_808B5844_jp(&player->skeletonInfo0.frameControl, 10.0f)) {
        Player_actor_sound_AXE_FURI(actor);
    }
}

void func_808CA668_jp(Actor* actor, Game* game) {
    extern s32 func_808B5844_jp(FrameControl* frameControl, f32 frame);
    Player* player = (Player*)actor;

    func_808CA62C_jp(actor);
    if (func_808B5844_jp(&player->skeletonInfo0.frameControl, 16.0f)) {
        Player_actor_sound_AXE_CUT(actor, game);
    }
}

void func_808CA6B0_jp(Actor* actor, Game* game, f32 frame) {
    extern s32 func_808B5698_jp(Actor* actor, f32 frame);
    extern void func_808CA3C4_jp(Actor* actor, Game* game);
    extern void func_808CA4C8_jp(Actor* actor, Game* game);
    extern void func_808B9594_jp(Actor* actor, Game* game, s32 disableEffect, s32 disableSound);

    if (!func_808B5698_jp(actor, frame)) {
        func_808CA3C4_jp(actor, game);
        func_808CA4C8_jp(actor, game);
        func_808CA668_jp(actor, game);
        func_808B9594_jp(actor, game, 0, 0);
    }
}

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/actors/player_actor/m_player/func_808CA724_jp.s")

void Player_actor_ObjCheck_Swing_axe(Actor* actor, Game* game) {
    func_808B4DAC_jp(actor, game);
}

void Player_actor_BGcheck_Swing_axe(Actor* actor) {
    Player_actor_BGcheck_common_type1(actor);
}

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/actors/player_actor/m_player/func_808CA7D8_jp.s")

void Player_actor_main_Swing_axe(Actor* actor, Game* game) {
    f32 frame;
    s32 end;
    Player_actor_Movement_Swing_axe(actor);
    Player_actor_Reinput_force_position_angle(actor, game);
    end = Player_actor_CulcAnimation_Swing_axe(actor, &frame);
    func_808CA6B0_jp(actor, game, frame);
    Player_actor_Check_BirthBee_Swing_axe(actor);
    Player_actor_recover_lean_angle(actor);
    func_808B3828_jp(actor);
    Player_actor_ObjCheck_Swing_axe(actor, game);
    Player_actor_BGcheck_Swing_axe(actor);
    func_808BF410_jp(actor, game);
    Player_actor_request_proc_index_fromSwing_axe(actor, game, end);
}

s32 Player_actor_request_main_air_axe_all(Game* game, s32 priority) {
    if (func_808B8874_jp(game, 38, priority)) {
        PlayerRequestView* player =
            (PlayerRequestView*)get_player_actor_withoutCheck((Game_Play*)game);
        f32* morphSpeed = &player->request.airAxeMorphSpeed;

        func_808B3334_jp((Game_Play*)game, 38, priority);
        *morphSpeed = -5.0f;
        return TRUE;
    }
    return FALSE;
}

void Player_actor_setup_main_Air_axe(Actor* actor, Game* game) {
    PlayerRequestView* player = (PlayerRequestView*)actor;
    f32 speed = player->request.airAxeMorphSpeed;

    func_808B4A44_jp(actor, game, 0x3D, 0x3D,
                     1.0f, 1.0f, 1.0, speed, 0, 0);
    func_808B7E6C_jp(actor, game);
    func_808B3BD0_jp((Player*)actor, (Game_Play*)game);
}

void Player_actor_Movement_Air_axe(Actor* actor) {
    func_808B3C10_jp(actor, 0.75f);
}

s32 Player_actor_CulcAnimation_Air_axe(Actor* actor, f32* frame) {
    return func_808B488C_jp(actor, frame);
}

void Player_actor_SetEffect_Air_axe(Actor* actor, Game* game) {
    func_808B7E6C_jp(actor, game);
}

void Player_actor_SetSound_Air_axe(Actor* actor) {
    func_808CA62C_jp(actor);
}

void func_808CAB4C_jp(Actor* actor, Game* game, f32 frame) {
    extern s32 func_808B5698_jp(Actor* actor, f32 frame);
    extern void func_808CAB0C_jp(Actor* actor, Game* game);
    extern void func_808CAB2C_jp(Actor* actor);

    if (!func_808B5698_jp(actor, frame)) {
        func_808CAB0C_jp(actor, game);
        func_808CAB2C_jp(actor);
        func_808B9594_jp(actor, game, 0, 0);
    }
}

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/actors/player_actor/m_player/func_808CABA8_jp.s")

void Player_actor_main_Air_axe(Actor* actor, Game* game) {
    f32 frame;
    s32 end;
    Player_actor_Movement_Air_axe(actor);
    Player_actor_Reinput_force_position_angle(actor, game);
    end = Player_actor_CulcAnimation_Air_axe(actor, &frame);
    func_808CAB4C_jp(actor, game, frame);
    Player_actor_recover_lean_angle(actor);
    func_808B3828_jp(actor);
    Player_actor_ObjCheck_Swing_axe(actor, game);
    Player_actor_BGcheck_Swing_axe(actor);
    func_808BF410_jp(actor, game);
    Player_actor_request_proc_index_fromAir_axe(actor, game, end);
}

s32 Player_actor_request_main_reflect_axe_all(Game* game, xyz_t* pos, Actor* hitActor,
                     u16 item, s32 priority) {
    if (func_808B8874_jp(game, 39, priority)) {
        PlayerRequestView* player =
            (PlayerRequestView*)get_player_actor_withoutCheck((Game_Play*)game);
        PlayerReflectAxeRequest* request = &player->request.reflectAxe;

        request->target = *pos;
        request->hitActor = hitActor;
        request->item = item;
        func_808B3334_jp((Game_Play*)game, 39, priority);
        request->morphSpeed = -5.0f;
        return TRUE;
    }
    return FALSE;
}

void Player_actor_setup_main_Reflect_axe(Actor* actor, Game* game) {
    Player* player = (Player*)actor;
    PlayerReflectAxeRequest* req =
        &((PlayerRequestView*)actor)->request.reflectAxe;
    Player_MainReflectAxeNative* state =
        (Player_MainReflectAxeNative*)&player->mainIndexData;

    f32 speed;

    state->target = req->target;
    state->hitActor = req->hitActor;
    state->item = req->item;

    speed = req->morphSpeed;

    func_808B4A44_jp(actor, game, 0x3C, 0x3C,
                     1.0f, 1.0f, 1.0, speed, 0, 0);
    func_808B3BD0_jp(player, (Game_Play*)game);
}

void Player_actor_settle_main_Reflect_axe(Actor* actor, Game* game) {
    actor->speed = 0.0f;
    actor->world.rot.y = actor->shape.rot.y;
}

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/actors/player_actor/m_player/func_808CAEAC_jp.s")

s32 Player_actor_CulcAnimation_Reflect_axe(Actor* actor, f32* frame) {
    return func_808B488C_jp(actor, frame);
}

void Player_actor_SetEffectHit_Reflect_axe(Actor* actor, Game* game, s16 type) {
    func_808CA288_jp(actor, game, type);
}

void Player_actor_SetEffect_Reflect_axe(Actor* actor, Game* game) {
    Player_actor_SetEffectHit_Reflect_axe(actor, game, 2);
    func_808B7E6C_jp(actor, game);
}

void Player_actor_SetAngleSpeedF_Reflect_axe(Actor* actor) {
    Player* player = (Player*)actor;
    if (func_808B5844_jp(&player->skeletonInfo0.frameControl, 16.0f)) {
        actor->speed = 4.8f;
        actor->world.rot.y = actor->shape.rot.y + 0x8000;
    }
}

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/actors/player_actor/m_player/func_808CAFDC_jp.s")

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/actors/player_actor/m_player/func_808CB088_jp.s")

void func_808CB104_jp(Actor* actor, Game* game, f32 frame) {
    extern s32 func_808B5698_jp(Actor* actor, f32 frame);
    extern void func_808CAF50_jp(Actor* actor, Game* game);
    extern void func_808CAF8C_jp(Actor* actor);
    extern void func_808CAFDC_jp(Actor* actor);
    extern void func_808CB088_jp(Actor* actor, Game* game);

    if (!func_808B5698_jp(actor, frame)) {
        func_808CAF50_jp(actor, game);
        func_808CAF8C_jp(actor);
        func_808CAFDC_jp(actor);
        func_808CB088_jp(actor, game);
        func_808B9594_jp(actor, game, 0, 0);
    }
}

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/actors/player_actor/m_player/func_808CB17C_jp.s")

void Player_actor_main_Reflect_axe(Actor* actor, Game* game) {
    f32 frame;
    s32 end;
    Player_actor_Movement_Reflect_axe(actor);
    Player_actor_Reinput_force_position_angle(actor, game);
    end = Player_actor_CulcAnimation_Reflect_axe(actor, &frame);
    func_808CB104_jp(actor, game, frame);
    Player_actor_recover_lean_angle(actor);
    func_808B3828_jp(actor);
    Player_actor_ObjCheck_Swing_axe(actor, game);
    Player_actor_BGcheck_Swing_axe(actor);
    func_808BF410_jp(actor, game);
    Player_actor_request_proc_index_fromReflect_axe(actor, game, end);
}

s32 Player_actor_request_main_slip_net(Game* game, s32 priority) {
    if (func_808B8874_jp(game, 40, priority)) {
        Player* player = get_player_actor_withoutCheck((Game_Play*)game);
        if (Player_actor_Get_ItemKind((Actor*)player, player->nowMainIndex) == Player_ITEM_KIND_NET) {
            func_808B3334_jp((Game_Play*)game, 40, priority);
            return TRUE;
        }
    }
    return FALSE;
}

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/actors/player_actor/m_player/func_808CB39C_jp.s")

void func_808CB4A4_jp(Actor* actor, Game* game) {
    PlayerDrawWashView* player = (PlayerDrawWashView*)actor;

    common_data.clip.unk_090->unk_00(
        0x43, player->rightFootPosition, 2, actor->world.rot.y,
        game, 0xFFFF, actor->colCheck.colResult.unk5, 0);
}


void Player_actor_settle_main_Slip_net(Actor* actor, Game* game) {
    Player_actor_Set_FootMark(actor, game);
}

s32 Player_actor_Movement_Slip_net(Actor* actor) {
    return func_808B3C10_jp(actor, 0.55f);
}

void Player_actor_CulcAnimation_Slip_net(Actor* actor) {
    f32 frame;
    func_808B488C_jp(actor, &frame);
}

void Player_actor_ObjCheck_Slip_net(Actor* actor, Game* game) {
    func_808B4DAC_jp(actor, game);
}

void Player_actor_BGcheck_Slip_net(Actor* actor) {
    Player_actor_BGcheck_common_type1(actor);
}

/* GameCube Player_actor_SearchAnimation_Slip_net; original N64 linker symbol retained. */
void func_808CB5D8_jp(Actor* actor, Game* game) {
    typedef struct {
        f32 timer;
    } SlipNetState;
    Player* player = (Player*)actor;
    SlipNetState* state = (SlipNetState*)&player->mainIndexData;
    s32 arg;

    state->timer += 1.0f;

    if (state->timer > 1000.0f) {
        state->timer = 1000.0f;
    }

    arg = (s32)state->timer;

    if (!(arg & 1)) {
        common_data.clip.unk_090->unk_00(
            0x37, actor->world.pos, 2, actor->world.rot.y,
            game, 0xFFFF, actor->colCheck.colResult.unk5, arg);
    }
}


/* GameCube Player_actor_request_proc_index_fromSlip_net; original N64 linker symbol retained. */
void func_808CB6BC_jp(Actor* actor, Game* game, s32 arg) {
    Player* player = (Player*)actor;
    s8 item = Player_actor_Get_ItemKind(actor, player->nowMainIndex);

    if (item != Player_ITEM_KIND_NET) {
        if (func_808C1064_jp(game, -5.0f, 0, 34)) {
            return;
        }
    } else if (!Player_actor_CheckController_forNet(game)) {
        if (Player_actor_request_main_swing_net(game, 22)) {
            return;
        }
    } else if (arg != 0) {
        Player_actor_request_main_ready_net(game, 13);
    }
}


void Player_actor_main_Slip_net(Actor* actor, Game* game) {
    s32 end = Player_actor_Movement_Slip_net(actor);
    Player_actor_Reinput_force_position_angle(actor, game);
    Player_actor_CulcAnimation_Slip_net(actor);
    Player_actor_SearchAnimation_Slip_net(actor, game);
    Player_actor_recover_lean_angle(actor);
    func_808B36F4_jp(actor);
    Player_actor_ObjCheck_Slip_net(actor, game);
    Player_actor_BGcheck_Slip_net(actor);
    func_808BF410_jp(actor, game);
    Player_actor_request_proc_index_fromSlip_net(actor, game, end);
}

s32 Player_actor_request_main_ready_net(Game* game, s32 priority) {
    if (func_808B8874_jp(game, 41, priority)) {
        func_808B3334_jp((Game_Play*)game, 41, priority);
        return TRUE;
    }
    return FALSE;
}

void Player_actor_setup_main_Ready_net(Actor* actor, Game* game) {
    s32 animIndex;
    s32 partTableIndex;

    func_808B846C_jp(actor, 0x18, -5.0f,
                     &animIndex, &partTableIndex);
    func_808B4924_jp(actor, game, 0x18, 0x18,
                     1.0f, 1.0f, 1.0, -5.0f, 0);
    func_808B3BD0_jp((Player*)actor, (Game_Play*)game);
}

s32 Player_actor_Movement_Ready_net(Actor* actor) {
    return func_808B3C10_jp(actor, 0.55f);
}

void Player_actor_CulcAnimation_Ready_net(Actor* actor) {
    f32 frame;
    func_808B488C_jp(actor, &frame);
}

void Player_actor_ObjCheck_Ready_net(Actor* actor, Game* game) {
    func_808B4DAC_jp(actor, game);
}

void Player_actor_BGcheck_Ready_net(Actor* actor) {
    Player_actor_BGcheck_common_type1(actor);
}

void Player_actor_request_proc_index_fromReady_net(Actor* actor, Game* game) {
    Player* player = (Player*)actor;

    if (func_800B3A74_jp()) {
        if (func_808C1064_jp(game, -5.0f, 0, 34)) {
            return;
        }
    } else {
        s8 kind = player->itemKind;
        s8 getKind =
            Player_actor_Get_ItemKind(actor, player->nowMainIndex);

        if (kind != getKind) {
            if (func_808C1064_jp(game, 0.0f, 0, 34)) {
                return;
            }
        } else if (!Player_actor_CheckController_forNet(game)) {
            if (func_808CC108_jp(game, 22)) {
                return;
            }
        } else if (Player_actor_GetController_move_percentX() ||
                   Player_actor_GetController_move_percentY()) {
            func_808CBABC_jp(game, 12);
        }
    }
}

void Player_actor_main_Ready_net(Actor* actor, Game* game) {
    Player_actor_Movement_Ready_net(actor);
    Player_actor_Reinput_force_position_angle(actor, game);
    Player_actor_CulcAnimation_Ready_net(actor);
    Player_actor_recover_lean_angle(actor);
    func_808B36F4_jp(actor);
    Player_actor_ObjCheck_Ready_net(actor, game);
    Player_actor_BGcheck_Ready_net(actor);
    func_808BF410_jp(actor, game);
    Player_actor_request_proc_index_fromReady_net(actor, game);
}

s32 Player_actor_request_main_ready_walk_net(Game* game, s32 priority) {
    if (func_808B8874_jp(game, 42, priority)) {
        func_808B3334_jp((Game_Play*)game, 42, priority);
        return TRUE;
    }
    return FALSE;
}

void Player_actor_setup_main_Ready_walk_net(Actor* actor, Game* game) {
    s32 animIndex;
    s32 partTableIndex;

    func_808B846C_jp(actor, 0x17, -5.0f,
                     &animIndex, &partTableIndex);
    func_808B4924_jp(actor, game, 0x17, 0x17,
                     1.0f, 1.0f, 1.0, -5.0f, 0);
    func_808B3BD0_jp((Player*)actor, (Game_Play*)game);
}

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/actors/player_actor/m_player/func_808CBB90_jp.s")

void Player_actor_SearchAnimation_Ready_walk_net(Actor* actor, Game* game, f32 frame) {
    if (!func_808B5698_jp(actor, frame)) {
        func_808B9594_jp(actor, game, FALSE, FALSE);
        Player_actor_SetEffect_Walk(actor, game, 6.0f, 9.0f);
    }
}

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/actors/player_actor/m_player/func_808CBCE8_jp.s")

void Player_actor_ObjCheck_Ready_walk_net(Actor* actor, Game* game) {
    func_808B4DAC_jp(actor, game);
}

void Player_actor_BGcheck_Ready_walk_net(Actor* actor) {
    Player_actor_BGcheck_common_type1(actor);
}

void Player_actor_request_proc_index_fromReady_walk_net(Actor* actor, Game* game) {
    Player* player = (Player*)actor;
    f32 speed;
    f32 percentX;
    s8 getKind;
    f32 percentY;
    s8 kind;

    if (func_800B3A74_jp()) {
        if (func_808C13F0_jp(game, NULL, -5.0f, 0, 22)) {
            return;
        }
    } else {
        if (!actor->colCheck.colResult.onGround) {
            func_808C3888_jp(game, -5.0f, 1, 1);
        }

        if (!Player_actor_CheckController_forNet(game)) {
            func_808CC108_jp(game, 22);
        }

        speed = actor->speed;
        percentX = Player_actor_GetController_move_percentX();
        percentY = Player_actor_GetController_move_percentY();

        if (speed == 0.0f &&
            percentX == 0.0f &&
            percentY == 0.0f) {
            func_808CB7E4_jp(game, 13);
        }

        kind = player->itemKind;
        getKind =
            Player_actor_Get_ItemKind(actor, player->nowMainIndex);

        if (kind != getKind) {
            func_808C13F0_jp(game, NULL, 0.0f, 0, 22);
        }
    }
}

void Player_actor_main_Ready_walk_net(Actor* actor, Game* game) {
    f32 speed, frame;
    Player_actor_Movement_Ready_walk_net(actor, game, &speed);
    Player_actor_Reinput_force_position_angle(actor, game);
    Player_actor_CulcAnimation_Ready_walk_net(actor, speed, &frame);
    Player_actor_SearchAnimation_Ready_walk_net(actor, game, frame);
    Player_actor_recover_lean_angle(actor);
    func_808B36F4_jp(actor);
    Player_actor_ObjCheck_Ready_walk_net(actor, game);
    Player_actor_BGcheck_Ready_walk_net(actor);
    func_808BF410_jp(actor, game);
    Player_actor_request_proc_index_fromReady_walk_net(actor, game);
}

s32 Player_actor_request_main_swing_net(Game* game, s32 priority) {
    if (func_808B8874_jp(game, 43, priority)) {
        Player* player = get_player_actor_withoutCheck((Game_Play*)game);
        if (Player_actor_Get_ItemKind((Actor*)player, player->nowMainIndex) == Player_ITEM_KIND_NET) {
            func_808B3334_jp((Game_Play*)game, 43, priority);
            return TRUE;
        }
    }
    return FALSE;
}

void Player_actor_setup_main_Swing_net(Actor* actor, Game* game) {
    Player* player = (Player*)actor;

    player->mainIndexData.swingNetTimer = 0.0f;

    func_808B84DC_jp(actor, 1, 3, 3, -5.0f, -1.0f, 1);
    func_808B4A44_jp(actor, game, 0x1E, 0x1E,
                     1.0f, 1.0f, 1.0, -5.0f, 0, 0);
    func_808B3BD0_jp(player, (Game_Play*)game);
    Player_actor_Reset_Item_net_catch_request_table(player);

    player->netCatchLabel = 0;
    player->netCatchType = 0;

    Player_actor_sound_AMI_FURI(actor);
}

extern u32 func_80070D28_jp(xyz_t, s8*);

void Player_actor_SetEffect_Swing_net(Actor* actor, Game* game) {
    Player* player = (Player*)actor;
    SkeletonInfoR* kf = &player->skeletonInfo0;
    FrameControl* fc = &kf->frameControl;
    f32 cur = fc->currentFrame;

    if (8.0f < cur) {
        if (cur <= 9.0f) {
            s16 rot = actor->world.rot.y;
            s16 attr;
            xyz_t pos;

            pos = actor->world.pos;
            pos.x += 50.0f * sin_s(rot);
            pos.z += 50.0f * cos_s(rot);

            attr = func_80070D28_jp(pos, NULL);
            common_data.clip.unk_090->unk_00(0x39, pos, 2, rot, game,
                         0xFFFF, attr, 0);
        }
    }
}

void Player_actor_settle_main_Swing_net(Actor* actor, Game* game) {
    Player_actor_SetEffect_Swing_net(actor, game);
}

extern s32 func_80075B28_jp(xyz_t* rev,
                            xyz_t start_pos,
                            xyz_t end_pos,
                            u16 exclude_start,
                            u16 exclude_end,
                            s32 line_check_type);

s32 Player_actor_HitBGCheck_Swing_net(Actor* actor, Game* game) {
    Player* player = (Player*)actor;
    SkeletonInfoR* kf = &player->skeletonInfo0;
    FrameControl* fc = &kf->frameControl;
    f32 cur = fc->currentFrame;

    if (6.0f < cur) {
        xyz_t rev;
        s32 result;

        if (func_808B4EF4_jp(player)) {
            return TRUE;
        }

        result = func_80075B28_jp(&rev, player->unk_111C,
                                  player->unk_1128, 0, 0, 7);

        if ((result & 4) && common_data.clip.unk_090 != NULL) {
            xyz_t pos;
            s16 attr;

            pos = player->unk_1128;
            pos.y = 20.0f;
            attr = func_80070D28_jp(pos, NULL);

            common_data.clip.unk_090->unk_00(
                0x39, pos, 2, actor->world.rot.y,
                game, 0xFFFF, attr, 1);
        }

        if ((result & 1) || (result & 2)) {
            return TRUE;
        }
    }

    return FALSE;
}

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/actors/player_actor/m_player/func_808CC54C_jp.s")

s32 Player_actor_CheckCaptureForce_forNet(Actor* actor, u32* label, s8* type) {
    Player* player = (Player*)actor;
    if (player->netCatchLabelRequestForce != NULL) {
        *label = (u32)player->netCatchLabelRequestForce;
        *type = player->netCatchTypeRequestForce;
        return TRUE;
    }
    return FALSE;
}

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/actors/player_actor/m_player/func_808CC7E0_jp.s")

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/actors/player_actor/m_player/func_808CC988_jp.s")

s32 Player_actor_CatchSomethingCheck_Swing_net(Actor* actor) {
    return Player_actor_CatchSomethingCheck_common(actor, 6.0f);
}

/* Native net swing correction: hide a caught actor only for catch type zero. */
void func_808CCA80_jp(Actor* actor) {
    Player* player = (Player*)actor;
    Actor* caught;
    caught = (Actor*)player->netCatchLabel;

    if (caught != NULL) {
        s8 catchType = player->netCatchType;
        if (catchType == 0) {
            caught->isDrawn = FALSE;
        }
    }
    func_808BDEF0_jp(actor, &player->netPos);
}


void Player_actor_Movement_Swing_net(Actor* actor) {
    func_808B3C10_jp(actor, 0.75f);
}

s32 Player_actor_CulcAnimation_Swing_net(Actor* actor, f32* frame, s32 checkType) {
    Player* player = (Player*)actor;
    if (checkType == 0) {
        return func_808B488C_jp(actor, frame);
    }
    player->skeletonInfo0.frameControl.currentFrame -= 1.0f;
    *frame = player->skeletonInfo0.frameControl.currentFrame;
    return FALSE;
}

void Player_actor_SearchAnimation_Swing_net(Actor* actor, Game* game, f32 frame) {
    if (!func_808B5698_jp(actor, frame)) {
        func_808B9594_jp(actor, game, FALSE, FALSE);
    }
}

void Player_actor_ObjCheck_Swing_net(Actor* actor, Game* game) {
    func_808B4DAC_jp(actor, game);
}

void Player_actor_BGcheck_Swing_net(Actor* actor) {
    Player_actor_BGcheck_common_type1(actor);
}

void Player_actor_request_proc_index_fromSwing_net(Actor* actor, Game* game, s32 end, s32 hit, s32 caught) {
    if (end != FALSE || hit != FALSE) {
        if (caught != 0) {
            if (Player_actor_request_main_pull_net(game, 26) && caught == 2) {
                Player_actor_sound_AMI_HIT(actor);
            }
        } else {
            Player_actor_request_main_stop_net(game, 26);
        }
    }
}

void Player_actor_main_Swing_net(Actor* actor, Game* game) {
    f32 frame;
    s32 end;
    s32 hit = Player_actor_HitBGCheck_Swing_net(actor, game);
    s32 caught = Player_actor_CatchSomethingCheck_Swing_net(actor);
    Player_actor_CorrectSomething_Swing_net(actor);
    Player_actor_Movement_Swing_net(actor);
    Player_actor_Reinput_force_position_angle(actor, game);
    end = Player_actor_CulcAnimation_Swing_net(actor, &frame, hit);
    Player_actor_SearchAnimation_Swing_net(actor, game, frame);
    Player_actor_recover_lean_angle(actor);
    func_808B36F4_jp(actor);
    Player_actor_ObjCheck_Swing_net(actor, game);
    Player_actor_BGcheck_Swing_net(actor);
    func_808BF410_jp(actor, game);
    Player_actor_request_proc_index_fromSwing_net(actor, game, end, hit, caught);
}

s32 Player_actor_request_main_pull_net(Game* game, s32 priority) {
    if (func_808B8874_jp(game, 44, priority)) {
        Player* player = get_player_actor_withoutCheck((Game_Play*)game);
        if (Player_actor_Get_ItemKind((Actor*)player, player->nowMainIndex) == Player_ITEM_KIND_NET) {
            func_808B3334_jp((Game_Play*)game, 44, priority);
            return TRUE;
        }
    }
    return FALSE;
}

#define Player_actor_setup_main_Pull_net func_808CCD64_jp
void Player_actor_setup_main_Pull_net(
    Actor* actor, Game* game) {
    Player* player = (Player*)actor;
    Player_MainPullNet* state =
        (Player_MainPullNet*)&player->mainIndexData;

    state->timer = 0.0f;

    func_808B84DC_jp(actor, 1, 2, 7,
                     -10.0f, -1.0f, 0);

    func_808B4A44_jp(actor, game, 0x16, 0x16,
                     1.0f, 1.0f, 1.0, 10.0f, 0, 0);

    {
        u32 label = player->netCatchLabel;
        if (label != 0) {
            s8 type = player->netCatchType;
            s32 index = player->netCatchInsectIndex;

            if (type != 0 || index < 0) {
                index = 8;
            }

            state->alreadyCollected =
                ((common_data.privateInfo->completedInsect ^
                  (1U << index)) == 0xFFFFFFFFU);
        } else {
            state->alreadyCollected = FALSE;
        }
    }
    func_808B3BD0_jp(player, (Game_Play*)game);
}

void func_808CCE5C_jp(Actor* actor) {
    Player* player = (Player*)actor;

    f32 frame = player->skeletonInfo0.frameControl.currentFrame;
    if (frame > 17.0f) {
        add_calc_short_angle2(
            &actor->shape.rot.y, 0, 0.5f, 5000, 100);
        actor->world.rot.y = actor->shape.rot.y;
    }

    func_808B3C10_jp(actor, 0.75f);
}

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/actors/player_actor/m_player/func_808CCEC8_jp.s")

s32 Player_actor_CulcAnimation_Pull_net(Actor* actor, f32* frame) {
    return func_808B488C_jp(actor, frame);
}

void Player_actor_ObjCheck_Pull_net(Actor* actor, Game* game) {
    func_808B4DAC_jp(actor, game);
}

void Player_actor_BGcheck_Pull_net(Actor* actor) {
    Player_actor_BGcheck_common_type1(actor);
}

void Player_actor_SearchAnimation_Pull_net(Actor* actor, Game* game, f32 frame) {
    if (!func_808B5698_jp(actor, frame)) {
        func_808B9594_jp(actor, game, FALSE, FALSE);
    }
}

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/actors/player_actor/m_player/func_808CCFDC_jp.s")

typedef struct PlayerPullNetView {
    Actor actor;
    u8 unk_0174[0xD10 - 0x174];
    f32 timer;
    s32 alreadyCollected;
} PlayerPullNetView;

/* GameCube Player_actor_MessageControl_Pull_net; preserve native N64 constants and flow. */
s32 func_808CD0EC_jp(Actor* actor) {
    extern void func_808CCFDC_jp(Actor*);
    PlayerPullNetView* player = (PlayerPullNetView*)actor;

    f32* timer = &player->timer;
    *timer += 1.0f;

    if (*timer > 25.0f) {
        *timer = 25.0f;
    }

    if (*timer >= 25.0f) {
        if (!mDemo_Check(9, actor)) {
            mDemo_Request(9, actor, func_808CCFDC_jp);
        } else {
            return TRUE;
        }
    }

    return FALSE;
}


extern s32 Player_actor_request_main_notice_net(Game*, s32, s32);
void Player_actor_request_proc_index_fromPull_net(Actor* actor, Game* game, s32 end, s32 pull) {
    PlayerPullNetView* player = (PlayerPullNetView*)actor;
    if (end && pull) {
        Player_actor_request_main_notice_net(game, player->alreadyCollected, 27);
    }
}

void Player_actor_main_Pull_net(Actor* actor, Game* game) {
    f32 frame;
    s32 end, ctrl;
    Player_actor_Movement_Pull_net(actor);
    Player_actor_Reinput_force_position_angle(actor, game);
    Player_actor_CorrectSomething_Pull_net(actor);
    end = Player_actor_CulcAnimation_Pull_net(actor, &frame);
    Player_actor_SearchAnimation_Pull_net(actor, game, frame);
    Player_actor_recover_lean_angle(actor);
    func_808B36F4_jp(actor);
    Player_actor_ObjCheck_Pull_net(actor, game);
    Player_actor_BGcheck_Pull_net(actor);
    ctrl = Player_actor_MessageControl_Pull_net(actor);
    func_808BF410_jp(actor, game);
    Player_actor_request_proc_index_fromPull_net(actor, game, end, ctrl);
}

s32 Player_actor_request_main_stop_net(Game* game, s32 priority) {
    if (func_808B8874_jp(game, 45, priority)) {
        func_808B3334_jp((Game_Play*)game, 45, priority);
        return TRUE;
    }
    return FALSE;
}

void func_808CD2D0_jp(Actor* actor, Game* game) {
    Player* player = (Player*)actor;

    func_808B84DC_jp(actor, 1, 7, 4, -5.0f, -1.0f, 0);
    player->mainIndexData.stopNetState = 0;
    player->skeletonInfo0.frameControl.speed = 0.0f;
    player->skeletonInfo1.frameControl.speed = 0.0f;
    func_808B3BD0_jp(player, (Game_Play*)game);
    Player_actor_sound_AMI_HIT(actor);
}

void Player_actor_Movement_Stop_net(Actor* actor) {
    func_808B3C10_jp(actor, 0.75f);
}

s32 Player_actor_CulcAnimation_Stop_net(Actor* actor) {
    f32 frame;
    return func_808B488C_jp(actor, &frame);
}

void Player_actor_ObjCheck_Stop_net(Actor* actor, Game* game) {
    func_808B4DAC_jp(actor, game);
}

void Player_actor_BGcheck_Stop_net(Actor* actor) {
    Player_actor_BGcheck_common_type1(actor);
}

void Player_actor_request_proc_index_fromStop_net(Game* game, s32 ready) {
    if (ready) {
        Player_actor_request_main_wait_all(game, -5.0f, 0, 34);
    }
}

void Player_actor_main_Stop_net(Actor* actor, Game* game) {
    Player_actor_Movement_Stop_net(actor);
    Player_actor_Reinput_force_position_angle(actor, game);
    Player_actor_CulcAnimation_Stop_net(actor);
    Player_actor_recover_lean_angle(actor);
    func_808B36F4_jp(actor);
    Player_actor_ObjCheck_Stop_net(actor, game);
    Player_actor_BGcheck_Stop_net(actor);
    Player_actor_request_proc_index_fromStop_net(game, func_808BF410_jp(actor, game));
}

s32 Player_actor_request_main_notice_net(Game* game, s32 alreadyCollected, s32 priority) {
    if (func_808B8874_jp(game, 46, priority)) {
        PlayerRequestView* player = (PlayerRequestView*)get_player_actor_withoutCheck((Game_Play*)game);
        player->request.noticeNetAlreadyCollected = alreadyCollected;
        func_808B3334_jp((Game_Play*)game, 46, priority);
        return TRUE;
    }
    return FALSE;
}

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/actors/player_actor/m_player/func_808CD4D4_jp.s")

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/actors/player_actor/m_player/func_808CD5C4_jp.s")

void Player_actor_Movement_Notice_net(Actor* actor) {
    func_808B3C10_jp(actor, 0.75f);
}

void func_808CD6D4_jp(Actor* actor) {
    PlayerDrawWashView* player = (PlayerDrawWashView*)actor;

    func_808BDEF0_jp(actor, &player->leftHandPosition);
}

s32 Player_actor_CulcAnimation_Notice_net(Actor* actor) {
    f32 frame;
    return func_808B488C_jp(actor, &frame);
}

void Player_actor_set_eye_pattern_Notice_net(Actor* actor, s32 end) {
    Player* player = (Player*)actor;

    if (end) {
        func_808B36F4_jp(actor);
    } else {
        s32 anim = player->unk_0DAC;

        if (anim == 129) {
            func_808B3828_jp(actor);
        } else {
            func_808B36F4_jp(actor);
        }
    }
}

void Player_actor_ObjCheck_Notice_net(Actor* actor, Game* game) {
    func_808B4DAC_jp(actor, game);
}

void Player_actor_BGcheck_Notice_net(Actor* actor) {
    Player_actor_BGcheck_common_type1(actor);
}

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/actors/player_actor/m_player/func_808CD7AC_jp.s")

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/actors/player_actor/m_player/func_808CD9E8_jp.s")

void Player_actor_main_Notice_net(Actor* actor, Game* game) {
    s32 end, ctrl;
    Player_actor_Movement_Notice_net(actor);
    Player_actor_Reinput_force_position_angle(actor, game);
    Player_actor_CorrectSomething_Notice_net(actor);
    end = Player_actor_CulcAnimation_Notice_net(actor);
    Player_actor_recover_lean_angle(actor);
    Player_actor_set_eye_pattern_Notice_net(actor, end);
    Player_actor_ObjCheck_Notice_net(actor, game);
    Player_actor_BGcheck_Notice_net(actor);
    ctrl = Player_actor_MessageControl_Notice_net(actor, game, end);
    func_808BF410_jp(actor, game);
    Player_actor_request_proc_index_fromNotice_net(actor, game, ctrl);
}

#define Player_actor_request_main_putaway_net func_808CDB24_jp

s32 Player_actor_request_main_putaway_net(Game* game, s32 exchangeFlag, s32 priority) {
    if (func_808B8874_jp(game, 47, priority)) {
        PlayerRequestView* player = (PlayerRequestView*)get_player_actor_withoutCheck((Game_Play*)game);
        player->request.putawayNetExchangeFlag = exchangeFlag;
        func_808B3334_jp((Game_Play*)game, 47, priority);
        return TRUE;
    }
    return FALSE;
}

void Player_actor_setup_main_Putaway_net(Actor* actor, Game* game) {
    Player* player = (Player*)actor;
    PlayerRequestView* request = (PlayerRequestView*)actor;

    player->mainIndexData.putawayNetExchangeFlag =
        request->request.putawayNetExchangeFlag;

    func_808B84DC_jp(actor, 1, 4, 8, -5.0f, -1.0f, 0);
    func_808B4A44_jp(actor, game, 0x26, 0x26,
                     1.0f, 1.0f, 1.0, -5.0f, 0, 0);
    func_808B3BD0_jp(player, (Game_Play*)game);
    Player_actor_sound_GASAGOSO(actor);
}

void Player_actor_Movement_Putaway_net(Actor* actor) {
    func_808B3C10_jp(actor, 0.75f);
}

s32 Player_actor_CulcAnimation_Putaway_net(Actor* actor, f32* frame) {
    return func_808B488C_jp(actor, frame);
}

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/actors/player_actor/m_player/func_808CDC80_jp.s")

/* Native net putaway callbacks. */
#define Player_actor_CorrectSomething_Putaway_net func_808CDC80_jp
#define Player_actor_SearchAnimation_Putaway_net func_808CDD70_jp
#define Player_actor_ObjCheck_Putaway_net func_808CDDB0_jp
#define Player_actor_BGcheck_Putaway_net func_808CDDD0_jp
#define Player_actor_request_proc_index_fromPutaway_net func_808CDDF0_jp
#define Player_actor_main_Putaway_net func_808CDE88_jp
extern void Player_actor_CorrectSomething_Putaway_net(Actor*, Game*);
extern void Player_actor_request_proc_index_fromPutaway_net(Actor*, Game*, s32);

void Player_actor_SearchAnimation_Putaway_net(Actor* actor, Game* game, f32 frame) {
    if (!func_808B5698_jp(actor, frame)) {
        Player_actor_CorrectSomething_Putaway_net(actor, game);
    }
}

void Player_actor_ObjCheck_Putaway_net(Actor* actor, Game* game) {
    func_808B4DAC_jp(actor, game);
}

void Player_actor_BGcheck_Putaway_net(Actor* actor) {
    Player_actor_BGcheck_common_type1(actor);
}

void Player_actor_request_proc_index_fromPutaway_net(
    Actor* actor, Game* game, s32 end
) {
    Player* player = (Player*)actor;

    if (end) {
        if (player->mainIndexData.putawayNetExchangeFlag) {
            s8 type = player->netCatchType;
            Submenu* submenu = &((Game_Play*)game)->submenu;

            if (type == 0) {
                InsectSlot* slot = (InsectSlot*)player->netCatchLabel;
                s32 insectType = slot->type;

                mSM_open_submenu_new2(
                    submenu, 1, 13, (u16)(insectType + 0x2D00),
                    0, actor->shape.rot.y);
            }
        } else {
            func_808B3648_jp(actor);
            func_808C1064_jp(game, -5.0f, 0, 1);
        }
    }
}

void Player_actor_main_Putaway_net(Actor* actor, Game* game) {
    f32 frame;
    s32 end;
    Player_actor_Movement_Putaway_net(actor);
    Player_actor_Reinput_force_position_angle(actor, game);
    end = Player_actor_CulcAnimation_Putaway_net(actor, &frame);
    Player_actor_SearchAnimation_Putaway_net(actor, game, frame);
    Player_actor_recover_lean_angle(actor);
    func_808B36F4_jp(actor);
    Player_actor_ObjCheck_Putaway_net(actor, game);
    Player_actor_BGcheck_Putaway_net(actor);
    func_808BF410_jp(actor, game);
    Player_actor_request_proc_index_fromPutaway_net(actor, game, end);
}

/* Native fishing rod and shovel state functions, named from corresponding GameCube source. */
#define Player_actor_ObjCheck_Ready_rod func_808CE058_jp
#define Player_actor_BGcheck_Ready_rod func_808CE078_jp
#define Player_actor_ObjCheck_Cast_rod func_808CE604_jp
#define Player_actor_BGcheck_Cast_rod func_808CE624_jp
#define Player_actor_ObjCheck_Air_rod func_808CE930_jp
#define Player_actor_BGcheck_Air_rod func_808CE950_jp
#define Player_actor_ObjCheck_Relax_rod func_808CEB94_jp
#define Player_actor_BGcheck_Relax_rod func_808CEBB4_jp
#define Player_actor_ObjCheck_Collect_rod func_808CEFBC_jp
#define Player_actor_BGcheck_Collect_rod func_808CEFDC_jp
#define Player_actor_ObjCheck_Vib_rod func_808CF230_jp
#define Player_actor_BGcheck_Vib_rod func_808CF250_jp
#define Player_actor_ObjCheck_Fly_rod func_808CF4C0_jp
#define Player_actor_BGcheck_Fly_rod func_808CF4E0_jp
#define Player_actor_ObjCheck_Notice_rod func_808CF8A4_jp
#define Player_actor_BGcheck_Notice_rod func_808CF8C4_jp
#define Player_actor_ObjCheck_Putaway_rod func_808CFFF0_jp
#define Player_actor_BGcheck_Putaway_rod func_808D0010_jp
#define Player_actor_ObjCheck_Dig_scoop func_808D07B4_jp
#define Player_actor_BGcheck_Dig_scoop func_808D07D4_jp
#define Player_actor_ObjCheck_Fill_scoop func_808D102C_jp
#define Player_actor_BGcheck_Fill_scoop func_808D104C_jp
#define Player_actor_ObjCheck_Reflect_scoop func_808D1FB8_jp
#define Player_actor_BGcheck_Reflect_scoop func_808D1FD8_jp
#define Player_actor_Movement_Ready_rod func_808CE018_jp
#define Player_actor_Movement_Cast_rod func_808CE534_jp
#define Player_actor_Movement_Air_rod func_808CE860_jp
#define Player_actor_Movement_Collect_rod func_808CEF34_jp
#define Player_actor_Movement_Fly_rod func_808CF438_jp
#define Player_actor_Movement_Putaway_rod func_808CFFB0_jp
#define Player_actor_Movement_Relax_rod func_808CEB44_jp
#define Player_actor_Movement_Vib_rod func_808CF1E0_jp
#define Player_actor_CulcAnimation_Ready_rod func_808CE038_jp
#define Player_actor_CulcAnimation_Cast_rod func_808CE554_jp
#define Player_actor_CulcAnimation_Air_rod func_808CE880_jp
#define Player_actor_CulcAnimation_Collect_rod func_808CEF54_jp
#define Player_actor_CulcAnimation_Fly_rod func_808CF458_jp
#define Player_actor_CulcAnimation_Notice_rod func_808CF84C_jp
#define Player_actor_CulcAnimation_Putaway_rod func_808CFFD0_jp
#define Player_actor_CulcAnimation_Dig_scoop func_808D032C_jp
#define Player_actor_CulcAnimation_Fill_scoop func_808D0C10_jp
#define Player_actor_CulcAnimation_Reflect_scoop func_808D1488_jp
#define Player_actor_CulcAnimation_Relax_rod func_808CEB74_jp
#define Player_actor_CulcAnimation_Vib_rod func_808CF210_jp
#define Player_actor_SearchAnimation_Ready_rod func_808CE098_jp
#define Player_actor_SearchAnimation_Collect_rod func_808CEF74_jp
#define Player_actor_SearchAnimation_Fly_rod func_808CF478_jp
#define Player_actor_SearchAnimation_Notice_rod func_808CF8E4_jp
#define Player_actor_SearchAnimation_Putaway_rod func_808D0030_jp
#define Player_actor_request_main_ready_rod func_808CDF28_jp
#define Player_actor_request_main_air_rod func_808CE708_jp
#define Player_actor_request_main_relax_rod func_808CEA50_jp
#define Player_actor_request_main_collect_rod func_808CEDB4_jp
#define Player_actor_request_main_vib_rod func_808CF0F4_jp
#define Player_actor_request_main_fly_rod func_808CF328_jp
#define Player_actor_SetSound_Cast_rod func_808CE574_jp
#define Player_actor_SearchAnimation_Cast_rod func_808CE5B0_jp
#define Player_actor_SetSound_Air_rod func_808CE8A0_jp
#define Player_actor_SearchAnimation_Air_rod func_808CE8DC_jp
#define Player_actor_settle_main_Collect_rod func_808CEF14_jp
#define Player_actor_settle_main_Fly_rod func_808CF418_jp
#define Player_actor_request_proc_index_fromCast_rod func_808CE644_jp
#define Player_actor_request_proc_index_fromVib_rod func_808CF270_jp
#define Player_actor_request_proc_index_fromAir_rod func_808CE970_jp
#define Player_actor_request_proc_index_fromCollect_rod func_808CEFFC_jp
#define Player_actor_request_main_notice_rod func_808CF5F0_jp
#define Player_actor_request_proc_index_fromFly_rod func_808CF500_jp
#define Player_actor_Movement_Notice_rod func_808CF7FC_jp
#define Player_actor_set_eye_pattern_Notice_rod func_808CF86C_jp
#define Player_actor_request_proc_index_fromReady_rod func_808CE0E0_jp
#define Player_actor_main_Ready_rod func_808CE338_jp
#define Player_actor_main_Cast_rod func_808CE66C_jp
#define Player_actor_main_Air_rod func_808CE9B0_jp
#define Player_actor_main_Collect_rod func_808CF044_jp
#define Player_actor_main_Fly_rod func_808CF540_jp
#define Player_actor_request_proc_index_fromRelax_rod func_808CEBD4_jp
#define Player_actor_main_Relax_rod func_808CED20_jp
#define Player_actor_main_Vib_rod func_808CF298_jp
#define Player_actor_MessageControl_Notice_rod func_808CFA54_jp
#define Player_actor_request_proc_index_fromNotice_rod func_808CFD10_jp
#define Player_actor_main_Notice_rod func_808CFDB4_jp
#define Player_actor_SetTimer_Putaway_rod func_808D0078_jp
#define Player_actor_request_proc_index_fromPutaway_rod func_808D0094_jp
#define Player_actor_main_Putaway_rod func_808D0128_jp
#define Player_actor_settle_main_Reflect_scoop func_808D1414_jp
#define Player_actor_SetAngleSpeedF_Reflect_scoop func_808D1A98_jp
#define Player_actor_SetEffect_Dig_scoop func_808D0508_jp
#define Player_actor_Put_Hole_Dig_scoop func_808D052C_jp
#define Player_actor_SetSound_Dig_scoop func_808D0640_jp
#define Player_actor_Reset_Hole_Fill_scoop func_808D0C30_jp
#define Player_actor_SetEffect_Fill_scoop func_808D0F0C_jp
#define Player_actor_SetSound_Fill_scoop func_808D0F2C_jp
#define Player_actor_SetEffect_Reflect_scoop func_808D1A78_jp
#define Player_actor_SetSound_Reflect_scoop func_808D1AE8_jp
#define Player_actor_SearchAnimation_Dig_scoop func_808D0748_jp
#define Player_actor_SearchAnimation_Fill_scoop func_808D0FBC_jp
#define Player_actor_SearchAnimation_Reflect_scoop func_808D1F4C_jp
#define Player_actor_Movement_Dig_scoop func_808D0300_jp
#define Player_actor_request_proc_index_fromDig_scoop func_808D08D4_jp
#define Player_actor_lean_angle_Dig_scoop func_808D08B0_jp
#define Player_actor_main_Dig_scoop func_808D0A44_jp
#define Player_actor_Movement_Fill_scoop func_808D0BE4_jp
#define Player_actor_request_proc_index_fromFill_scoop func_808D10D8_jp
#define Player_actor_lean_angle_Fill_scoop func_808D106C_jp
#define Player_actor_main_Fill_scoop func_808D1248_jp
#define Player_actor_Movement_Reflect_scoop func_808D1430_jp
#define Player_actor_request_proc_index_fromReflect_scoop func_808D1FF8_jp
#define Player_actor_main_Reflect_scoop func_808D2108_jp
extern s32 Player_actor_request_main_notice_rod(Game*, s16, s32);
extern void Player_actor_request_proc_index_fromReady_rod(Actor*, Game*);
extern void Player_actor_request_proc_index_fromRelax_rod(Actor*, Game*, s32);
extern s32 Player_actor_MessageControl_Notice_rod(Actor*, Game*, s32);
extern void Player_actor_request_proc_index_fromNotice_rod(Actor*, Game*, s32);
extern void Player_actor_SetTimer_Putaway_rod(Actor*);
extern void Player_actor_request_proc_index_fromPutaway_rod(Actor*, Game*, s32);
extern void Player_actor_SetEffect_Dig_scoop(Actor*, Game*);
extern void Player_actor_Put_Hole_Dig_scoop(Actor*);
extern void Player_actor_SetSound_Dig_scoop(Actor*);
extern void Player_actor_Reset_Hole_Fill_scoop(Actor*);
extern void Player_actor_SetEffect_Fill_scoop(Actor*, Game*);
extern void Player_actor_SetSound_Fill_scoop(Actor*);
extern void Player_actor_SetEffect_Reflect_scoop(Actor*, Game*);
extern void Player_actor_SetSound_Reflect_scoop(Actor*);
extern void Player_actor_Movement_Dig_scoop(Actor*);
extern void Player_actor_request_proc_index_fromDig_scoop(Actor*, Game*, s32);
extern void Player_actor_lean_angle_Dig_scoop(Actor*);
extern void Player_actor_Movement_Fill_scoop(Actor*);
extern void Player_actor_request_proc_index_fromFill_scoop(Actor*, Game*, s32);
extern void Player_actor_lean_angle_Fill_scoop(Actor*);
extern void Player_actor_Movement_Reflect_scoop(Actor*);
extern void Player_actor_request_proc_index_fromReflect_scoop(Actor*, Game*, s32);
void Player_actor_ObjCheck_Ready_rod(Actor* actor, Game* game);
void Player_actor_BGcheck_Ready_rod(Actor* actor);
void Player_actor_ObjCheck_Cast_rod(Actor* actor, Game* game);
void Player_actor_BGcheck_Cast_rod(Actor* actor);
void Player_actor_ObjCheck_Air_rod(Actor* actor, Game* game);
void Player_actor_BGcheck_Air_rod(Actor* actor);
void Player_actor_ObjCheck_Relax_rod(Actor* actor, Game* game);
void Player_actor_BGcheck_Relax_rod(Actor* actor);
void Player_actor_ObjCheck_Collect_rod(Actor* actor, Game* game);
void Player_actor_BGcheck_Collect_rod(Actor* actor);
void Player_actor_ObjCheck_Vib_rod(Actor* actor, Game* game);
void Player_actor_BGcheck_Vib_rod(Actor* actor);
void Player_actor_ObjCheck_Fly_rod(Actor* actor, Game* game);
void Player_actor_BGcheck_Fly_rod(Actor* actor);
void Player_actor_ObjCheck_Notice_rod(Actor* actor, Game* game);
void Player_actor_BGcheck_Notice_rod(Actor* actor);
void Player_actor_ObjCheck_Putaway_rod(Actor* actor, Game* game);
void Player_actor_BGcheck_Putaway_rod(Actor* actor);
void Player_actor_ObjCheck_Dig_scoop(Actor* actor, Game* game);
void Player_actor_BGcheck_Dig_scoop(Actor* actor);
void Player_actor_ObjCheck_Fill_scoop(Actor* actor, Game* game);
void Player_actor_BGcheck_Fill_scoop(Actor* actor);
void Player_actor_ObjCheck_Reflect_scoop(Actor* actor, Game* game);
void Player_actor_BGcheck_Reflect_scoop(Actor* actor);
void Player_actor_Movement_Ready_rod(Actor* actor);
void Player_actor_Movement_Cast_rod(Actor* actor);
void Player_actor_Movement_Air_rod(Actor* actor);
void Player_actor_Movement_Collect_rod(Actor* actor);
void Player_actor_Movement_Fly_rod(Actor* actor);
void Player_actor_Movement_Putaway_rod(Actor* actor);
void Player_actor_Movement_Relax_rod(Actor* actor);
void Player_actor_Movement_Vib_rod(Actor* actor);
void Player_actor_CulcAnimation_Ready_rod(Actor* actor, f32* frame);
s32 Player_actor_CulcAnimation_Cast_rod(Actor* actor, f32* frame);
s32 Player_actor_CulcAnimation_Air_rod(Actor* actor, f32* frame);
s32 Player_actor_CulcAnimation_Collect_rod(Actor* actor, f32* frame);
s32 Player_actor_CulcAnimation_Fly_rod(Actor* actor, f32* frame);
s32 Player_actor_CulcAnimation_Notice_rod(Actor* actor, f32* frame);
s32 Player_actor_CulcAnimation_Putaway_rod(Actor* actor, f32* frame);
s32 Player_actor_CulcAnimation_Dig_scoop(Actor* actor, f32* frame);
s32 Player_actor_CulcAnimation_Fill_scoop(Actor* actor, f32* frame);
s32 Player_actor_CulcAnimation_Reflect_scoop(Actor* actor, f32* frame);
s32 Player_actor_CulcAnimation_Relax_rod(Actor* actor);
s32 Player_actor_CulcAnimation_Vib_rod(Actor* actor);
void Player_actor_SearchAnimation_Ready_rod(Actor* actor, Game* game, f32 frame);
void Player_actor_SearchAnimation_Collect_rod(Actor* actor, Game* game, f32 frame);
void Player_actor_SearchAnimation_Fly_rod(Actor* actor, Game* game, f32 frame);
void Player_actor_SearchAnimation_Notice_rod(Actor* actor, Game* game, f32 frame);
void Player_actor_SearchAnimation_Putaway_rod(Actor* actor, Game* game, f32 frame);
s32 Player_actor_request_main_ready_rod(Game* game, s32 priority);
s32 Player_actor_request_main_air_rod(Game* game, s32 priority);
s32 Player_actor_request_main_relax_rod(Game* game, s32 priority);
s32 Player_actor_request_main_collect_rod(Game* game, s32 priority);
s32 Player_actor_request_main_vib_rod(Game* game, s32 priority);
s32 Player_actor_request_main_fly_rod(Game* game, s32 priority);
void Player_actor_SetSound_Cast_rod(Actor* actor);
void Player_actor_SearchAnimation_Cast_rod(Actor* actor, Game* game, f32 frame);
void Player_actor_SetSound_Air_rod(Actor* actor);
void Player_actor_SearchAnimation_Air_rod(Actor* actor, Game* game, f32 frame);
void Player_actor_settle_main_Collect_rod(Actor* actor, Game* game);
void Player_actor_settle_main_Fly_rod(Actor* actor, Game* game);
void Player_actor_request_proc_index_fromCast_rod(Game* game, s32 ready);
void Player_actor_request_proc_index_fromVib_rod(Game* game, s32 ready);
void Player_actor_request_proc_index_fromAir_rod(Actor* actor, Game* game, s32 end);
void Player_actor_request_proc_index_fromCollect_rod(Actor* actor, Game* game, s32 ready, s32 status);
void Player_actor_request_proc_index_fromFly_rod(Actor* actor, Game* game, s32 ready, s32 status);
void Player_actor_Movement_Notice_rod(Actor* actor);
void Player_actor_set_eye_pattern_Notice_rod(Actor* actor, s32 end);
void Player_actor_main_Ready_rod(Actor* actor, Game* game);
void Player_actor_main_Cast_rod(Actor* actor, Game* game);
void Player_actor_main_Air_rod(Actor* actor, Game* game);
void Player_actor_main_Collect_rod(Actor* actor, Game* game);
void Player_actor_main_Fly_rod(Actor* actor, Game* game);
void Player_actor_main_Relax_rod(Actor* actor, Game* game);
void Player_actor_main_Vib_rod(Actor* actor, Game* game);
void Player_actor_main_Notice_rod(Actor* actor, Game* game);
void Player_actor_main_Putaway_rod(Actor* actor, Game* game);
void Player_actor_settle_main_Reflect_scoop(Actor* actor, Game* game);
void Player_actor_SetAngleSpeedF_Reflect_scoop(Actor* actor);
void Player_actor_SearchAnimation_Dig_scoop(Actor* actor, Game* game, f32 frame);
void Player_actor_SearchAnimation_Fill_scoop(Actor* actor, Game* game, f32 frame);
void Player_actor_SearchAnimation_Reflect_scoop(Actor* actor, Game* game, f32 frame);
void Player_actor_main_Dig_scoop(Actor* actor, Game* game);
void Player_actor_main_Fill_scoop(Actor* actor, Game* game);
void Player_actor_main_Reflect_scoop(Actor* actor, Game* game);

s32 Player_actor_request_main_ready_rod(Game* game, s32 priority) {
    if (func_808B8874_jp(game, 48, priority)) {
        func_808B3334_jp((Game_Play*)game, 48, priority);
        return TRUE;
    }
    return FALSE;
}

void Player_actor_setup_main_Ready_rod(Actor* actor, Game* game) {
    Player* player = (Player*)actor;

    func_808B84DC_jp(actor, 0x22, 0xD, 0xC,
                     -5.0f, -1.0f, 0);
    func_808B4A44_jp(actor, game, 0x44, 0x44,
                     1.0f, 1.0f, 1.0, -5.0f, 0, 0);
    func_808B3BD0_jp(player, (Game_Play*)game);

    *(s16*)&player->unk_0F48[0] = 0;
}

void Player_actor_Movement_Ready_rod(Actor* actor) {
    func_808B3C10_jp(actor, 0.75f);
}

void Player_actor_CulcAnimation_Ready_rod(Actor* actor, f32* frame) {
    func_808B488C_jp(actor, frame);
}

void Player_actor_ObjCheck_Ready_rod(Actor* actor, Game* game) {
    func_808B4DAC_jp(actor, game);
}

void Player_actor_BGcheck_Ready_rod(Actor* actor) {
    Player_actor_BGcheck_common_type1(actor);
}

void Player_actor_SearchAnimation_Ready_rod(Actor* actor, Game* game, f32 frame) {
    if (!func_808B5698_jp(actor, frame)) {
        func_808B9594_jp(actor, game, FALSE, FALSE);
    }
}

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/actors/player_actor/m_player/func_808CE0E0_jp.s")

void Player_actor_main_Ready_rod(Actor* actor, Game* game) {
    f32 frame;
    Player_actor_Movement_Ready_rod(actor);
    Player_actor_CulcAnimation_Ready_rod(actor, &frame);
    Player_actor_Reinput_force_position_angle(actor, game);
    Player_actor_SearchAnimation_Ready_rod(actor, game, frame);
    Player_actor_recover_lean_angle(actor);
    func_808B36F4_jp(actor);
    Player_actor_ObjCheck_Ready_rod(actor, game);
    Player_actor_BGcheck_Ready_rod(actor);
    func_808BF410_jp(actor, game);
    Player_actor_request_proc_index_fromReady_rod(actor, game);
}

s32 Player_actor_request_main_cast_rod(Game* game, const xyz_t* pos,
                     s32 priority) {
    if (func_808B8874_jp(game, 49, priority)) {
        PlayerRequestView* player =
            (PlayerRequestView*)get_player_actor_withoutCheck(
                (Game_Play*)game);

        player->request.castRodTarget = *pos;
        func_808B3334_jp((Game_Play*)game, 49, priority);
        return TRUE;
    }
    return FALSE;
}

void Player_actor_setup_main_Cast_rod(Actor* actor, Game* game) {
    Player* player =
        get_player_actor_withoutCheck((Game_Play*)game);
    PlayerRequestView* request = (PlayerRequestView*)player;
    f32 frame = *(f32*)((u8*)player + 0xA28);

    player->mainIndexData.castRodGoal =
        request->request.castRodTarget;

    func_808B84DC_jp(actor, 0x22, 0xD, 0xD,
                     0.0f, frame, 0);
    func_808B3BD0_jp((Player*)actor, (Game_Play*)game);

    common_data.clip.unk_090->unk_00(
        0x4E, actor->world.pos, 2, actor->shape.rot.y,
        game, 0xFFFF, actor->colCheck.colResult.unk5, 0);
}

void Player_actor_Movement_Cast_rod(Actor* actor) {
    func_808B3C10_jp(actor, 0.75f);
}

s32 Player_actor_CulcAnimation_Cast_rod(Actor* actor, f32* frame) {
    return func_808B488C_jp(actor, frame);
}

void Player_actor_SetSound_Cast_rod(Actor* actor) {
    Player* player = (Player*)actor;
    if (func_808B5844_jp(&player->skeletonInfo0.frameControl, 20.0f)) {
        Player_actor_sound_ROD_STROKE(actor);
    }
}

void Player_actor_SearchAnimation_Cast_rod(Actor* actor, Game* game, f32 frame) {
    if (!func_808B5698_jp(actor, frame)) {
        Player_actor_SetSound_Cast_rod(actor);
        func_808B9594_jp(actor, game, FALSE, FALSE);
    }
}

void Player_actor_ObjCheck_Cast_rod(Actor* actor, Game* game) {
    func_808B4DAC_jp(actor, game);
}

void Player_actor_BGcheck_Cast_rod(Actor* actor) {
    Player_actor_BGcheck_common_type1(actor);
}

void Player_actor_request_proc_index_fromCast_rod(Game* game, s32 ready) {
    if (ready) {
        Player_actor_request_main_relax_rod(game, 22);
    }
}

void Player_actor_main_Cast_rod(Actor* actor, Game* game) {
    f32 frame;
    s32 end;
    Player_actor_Movement_Cast_rod(actor);
    Player_actor_Reinput_force_position_angle(actor, game);
    end = Player_actor_CulcAnimation_Cast_rod(actor, &frame);
    Player_actor_SearchAnimation_Cast_rod(actor, game, frame);
    Player_actor_recover_lean_angle(actor);
    func_808B36F4_jp(actor);
    Player_actor_ObjCheck_Cast_rod(actor, game);
    Player_actor_BGcheck_Cast_rod(actor);
    func_808BF410_jp(actor, game);
    Player_actor_request_proc_index_fromCast_rod(game, end);
}

s32 Player_actor_request_main_air_rod(Game* game, s32 priority) {
    if (func_808B8874_jp(game, 50, priority)) {
        func_808B3334_jp((Game_Play*)game, 50, priority);
        return TRUE;
    }
    return FALSE;
}

void Player_actor_setup_main_Air_rod(Actor* actor, Game* game) {
    Player* player = (Player*)actor;
    f32 playerFrame =
        player->skeletonInfo0.frameControl.currentFrame;
    f32 frame = *(f32*)((u8*)player + 0xA28);

    func_808B84DC_jp(actor, 0x22, 0xF, 0xE,
                     0.0f, frame, 0);
    func_808B4A44_jp(actor, game, 0x4B, 0x4B,
                     playerFrame, playerFrame, 1.0, 0.0f, 0, 0);
    func_808B3BD0_jp(player, (Game_Play*)game);

    common_data.clip.unk_090->unk_00(
        0x4E, actor->world.pos, 2, actor->shape.rot.y,
        game, 0xFFFF, actor->colCheck.colResult.unk5, 0);
}

void Player_actor_Movement_Air_rod(Actor* actor) {
    func_808B3C10_jp(actor, 0.75f);
}

s32 Player_actor_CulcAnimation_Air_rod(Actor* actor, f32* frame) {
    return func_808B488C_jp(actor, frame);
}

void Player_actor_SetSound_Air_rod(Actor* actor) {
    Player* player = (Player*)actor;
    if (func_808B5844_jp(&player->skeletonInfo0.frameControl, 20.0f)) {
        Player_actor_sound_ROD_STROKE_small(actor);
    }
}

void Player_actor_SearchAnimation_Air_rod(Actor* actor, Game* game, f32 frame) {
    if (!func_808B5698_jp(actor, frame)) {
        Player_actor_SetSound_Air_rod(actor);
        func_808B9594_jp(actor, game, FALSE, FALSE);
    }
}

void Player_actor_ObjCheck_Air_rod(Actor* actor, Game* game) {
    func_808B4DAC_jp(actor, game);
}

void Player_actor_BGcheck_Air_rod(Actor* actor) {
    Player_actor_BGcheck_common_type1(actor);
}

void Player_actor_request_proc_index_fromAir_rod(Actor* actor, Game* game, s32 end) {
    if (end) {
        func_808B3648_jp(actor);
        Player_actor_request_main_wait_all(game, -5.0f, 0, 1);
    }
}

void Player_actor_main_Air_rod(Actor* actor, Game* game) {
    s32 end;
    f32 frame;
    Player_actor_Movement_Air_rod(actor);
    Player_actor_Reinput_force_position_angle(actor, game);
    end = Player_actor_CulcAnimation_Air_rod(actor, &frame);
    Player_actor_SearchAnimation_Air_rod(actor, game, frame);
    Player_actor_recover_lean_angle(actor);
    func_808B3828_jp(actor);
    Player_actor_ObjCheck_Air_rod(actor, game);
    Player_actor_BGcheck_Air_rod(actor);
    func_808BF410_jp(actor, game);
    Player_actor_request_proc_index_fromAir_rod(actor, game, end);
}

s32 Player_actor_request_main_relax_rod(Game* game, s32 priority) {
    if (func_808B8874_jp(game, 51, priority)) {
        func_808B3334_jp((Game_Play*)game, 51, priority);
        return TRUE;
    }
    return FALSE;
}

void Player_actor_setup_main_Relax_rod(Actor* actor, Game* game) {
    Player* player = (Player*)actor;
    Player_MainRelaxRod* state =
        (Player_MainRelaxRod*)&player->mainIndexData;

    state->beeFlag = FALSE;

    func_808B84DC_jp(actor, 0x22, 0xC, 0xF,
                     -5.0f, 180.0f, 1);
    func_808B4A44_jp(actor, game, 0x46, 0x46,
                     1.0f, 1.0f, 1.0, -3.0f, 1, 0);
    func_808B3BD0_jp(player, (Game_Play*)game);
}

void Player_actor_Movement_Relax_rod(Actor* actor) {
    func_808B3C94_jp(actor);
    func_808B3C10_jp(actor, 0.75f);
}

s32 Player_actor_CulcAnimation_Relax_rod(Actor* actor) {
    f32 frame;
    return func_808B488C_jp(actor, &frame);
}

void Player_actor_ObjCheck_Relax_rod(Actor* actor, Game* game) {
    func_808B4DAC_jp(actor, game);
}

void Player_actor_BGcheck_Relax_rod(Actor* actor) {
    Player_actor_BGcheck_common_type1(actor);
}

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/actors/player_actor/m_player/func_808CEBD4_jp.s")

void Player_actor_main_Relax_rod(Actor* actor, Game* game) {
    Player_actor_Movement_Relax_rod(actor);
    Player_actor_Reinput_force_position_angle(actor, game);
    Player_actor_CulcAnimation_Relax_rod(actor);
    Player_actor_recover_lean_angle(actor);
    func_808B36F4_jp(actor);
    Player_actor_ObjCheck_Relax_rod(actor, game);
    Player_actor_BGcheck_Relax_rod(actor);
    Player_actor_request_proc_index_fromRelax_rod(actor, game, func_808BF410_jp(actor, game));
    Player_actor_main_Relax_rod_other_func2(actor, game);
}

s32 Player_actor_request_main_collect_rod(Game* game, s32 priority) {
    if (func_808B8874_jp(game, 52, priority)) {
        func_808B3334_jp((Game_Play*)game, 52, priority);
        return TRUE;
    }
    return FALSE;
}

void Player_actor_setup_main_Collect_rod(Actor* actor, Game* game) {
    func_808B84DC_jp(actor, 0x22, 0xA, 0x10,
                     -5.0f, -1.0f, 0);
    func_808B4A44_jp(actor, game, 0x47, 0x47,
                     1.0f, 1.0f, 1.0, 0.0f, 0, 0);
    func_808B3BD0_jp((Player*)actor, (Game_Play*)game);
    Player_actor_sound_ROD_BACK(actor);

    common_data.clip.unk_090->unk_00(
        0x4E, actor->world.pos, 2, actor->shape.rot.y,
        game, 0xFFFF, actor->colCheck.colResult.unk5, 0);
}

void Player_actor_settle_main_Collect_rod(Actor* actor, Game* game) {
    Player_actor_settle_main_Collect_rod_other_func2(actor, game);
}

void Player_actor_Movement_Collect_rod(Actor* actor) {
    func_808B3C10_jp(actor, 0.75f);
}

s32 Player_actor_CulcAnimation_Collect_rod(Actor* actor, f32* frame) {
    return func_808B488C_jp(actor, frame);
}

void Player_actor_SearchAnimation_Collect_rod(Actor* actor, Game* game, f32 frame) {
    if (!func_808B5698_jp(actor, frame)) {
        func_808B9594_jp(actor, game, FALSE, FALSE);
    }
}

void Player_actor_ObjCheck_Collect_rod(Actor* actor, Game* game) {
    func_808B4DAC_jp(actor, game);
}

void Player_actor_BGcheck_Collect_rod(Actor* actor) {
    Player_actor_BGcheck_common_type1(actor);
}

void Player_actor_request_proc_index_fromCollect_rod(Actor* actor, Game* game, s32 ready, s32 status) {
    if (ready && status) {
        func_808B3648_jp(actor);
        Player_actor_request_main_wait_all(game, -5.0f, 0, 1);
    }
}

void Player_actor_main_Collect_rod(Actor* actor, Game* game) {
    s32 end, status;
    f32 frame;
    Player_actor_Movement_Collect_rod(actor);
    Player_actor_Reinput_force_position_angle(actor, game);
    end = Player_actor_CulcAnimation_Collect_rod(actor, &frame);
    Player_actor_SearchAnimation_Collect_rod(actor, game, frame);
    Player_actor_recover_lean_angle(actor);
    func_808B3828_jp(actor);
    Player_actor_ObjCheck_Collect_rod(actor, game);
    Player_actor_BGcheck_Collect_rod(actor);
    status = func_808BF410_jp(actor, game);
    Player_actor_request_proc_index_fromCollect_rod(actor, game, end, status);
    Player_actor_main_Collect_rod_other_func2(actor, game);
}

s32 Player_actor_request_main_vib_rod(Game* game, s32 priority) {
    if (func_808B8874_jp(game, 53, priority)) {
        func_808B3334_jp((Game_Play*)game, 53, priority);
        return TRUE;
    }
    return FALSE;
}

void Player_actor_setup_main_Vib_rod(Actor* actor, Game* game) {
    Player* player = (Player*)actor;
    f32 frame = *(f32*)((u8*)player + 0xA28);

    func_808B84DC_jp(actor, 0x22, 0xC, 0x11,
                     -5.0f, frame, 1);
    func_808B4A44_jp(actor, game, 0x45, 0x45,
                     1.0f, 1.0f, 1.0, -3.0f, 1, 0);
    func_808B3BD0_jp(player, (Game_Play*)game);
}

void Player_actor_Movement_Vib_rod(Actor* actor) {
    func_808B3C94_jp(actor);
    func_808B3C10_jp(actor, 0.75f);
}

s32 Player_actor_CulcAnimation_Vib_rod(Actor* actor) {
    f32 frame;
    return func_808B488C_jp(actor, &frame);
}

void Player_actor_ObjCheck_Vib_rod(Actor* actor, Game* game) {
    func_808B4DAC_jp(actor, game);
}

void Player_actor_BGcheck_Vib_rod(Actor* actor) {
    Player_actor_BGcheck_common_type1(actor);
}

void Player_actor_request_proc_index_fromVib_rod(Game* game, s32 ready) {
    if (ready) {
        Player_actor_request_main_fly_rod(game, 27);
    }
}

void Player_actor_main_Vib_rod(Actor* actor, Game* game) {
    Player_actor_Movement_Vib_rod(actor);
    Player_actor_Reinput_force_position_angle(actor, game);
    Player_actor_CulcAnimation_Vib_rod(actor);
    Player_actor_recover_lean_angle(actor);
    func_808B36F4_jp(actor);
    Player_actor_ObjCheck_Vib_rod(actor, game);
    Player_actor_BGcheck_Vib_rod(actor);
    Player_actor_request_proc_index_fromVib_rod(game, func_808BF410_jp(actor, game));
    Player_actor_main_Vib_rod_other_func2(actor, game);
}

s32 Player_actor_request_main_fly_rod(Game* game, s32 priority) {
    if (func_808B8874_jp(game, 54, priority)) {
        func_808B3334_jp((Game_Play*)game, 54, priority);
        return TRUE;
    }
    return FALSE;
}

void func_808CF378_jp(Actor* actor, Game* game) {
    func_808B84DC_jp(actor, 0x22, 0xA, 0x12,
                     -5.0f, -1.0f, 0);

    func_808B4A44_jp(actor, game, 0x40, 0x40,
                     1.0f, 1.0f, 1.0, 0.0f, 0, 0);

    Player_actor_sound_ROD_BACK(actor);
    func_808B3BD0_jp((Player*)actor, (Game_Play*)game);
}


void Player_actor_settle_main_Fly_rod(Actor* actor, Game* game) {
    Player_actor_settle_main_Fly_rod_other_func2(actor, game);
}

void Player_actor_Movement_Fly_rod(Actor* actor) {
    func_808B3C10_jp(actor, 0.75f);
}

s32 Player_actor_CulcAnimation_Fly_rod(Actor* actor, f32* frame) {
    return func_808B488C_jp(actor, frame);
}

void Player_actor_SearchAnimation_Fly_rod(Actor* actor, Game* game, f32 frame) {
    if (!func_808B5698_jp(actor, frame)) {
        func_808B9594_jp(actor, game, FALSE, FALSE);
    }
}

void Player_actor_ObjCheck_Fly_rod(Actor* actor, Game* game) {
    func_808B4DAC_jp(actor, game);
}

void Player_actor_BGcheck_Fly_rod(Actor* actor) {
    Player_actor_BGcheck_common_type1(actor);
}

void Player_actor_request_proc_index_fromFly_rod(Actor* actor, Game* game, s32 ready, s32 status) {
    if (ready && status) {
        Player_actor_request_main_notice_rod(game, actor->shape.rot.y, 28);
    }
}

void Player_actor_main_Fly_rod(Actor* actor, Game* game) {
    s32 end, status;
    f32 frame;
    Player_actor_Movement_Fly_rod(actor);
    Player_actor_Reinput_force_position_angle(actor, game);
    end = Player_actor_CulcAnimation_Fly_rod(actor, &frame);
    Player_actor_SearchAnimation_Fly_rod(actor, game, frame);
    Player_actor_recover_lean_angle(actor);
    func_808B3828_jp(actor);
    Player_actor_ObjCheck_Fly_rod(actor, game);
    Player_actor_BGcheck_Fly_rod(actor);
    status = func_808BF410_jp(actor, game);
    Player_actor_request_proc_index_fromFly_rod(actor, game, end, status);
    Player_actor_main_Fly_rod_other_func2(actor, game);
}

s32 Player_actor_request_main_notice_rod(Game* game, s16 angle,
                     s32 priority) {
    if (func_808B8874_jp(game, 55, priority)) {
        PlayerRequestView* player =
            (PlayerRequestView*)get_player_actor_withoutCheck(
                (Game_Play*)game);
        s16* request = &player->request.noticeRodAngle;

        func_808B3334_jp((Game_Play*)game, 55, priority);
        *request = angle;
        return TRUE;
    }
    return FALSE;
}

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/actors/player_actor/m_player/func_808CF664_jp.s")

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/actors/player_actor/m_player/func_808CF7B4_jp.s")

void Player_actor_Movement_Notice_rod(Actor* actor) {
    add_calc_short_angle2(&actor->shape.rot.y, 0, 0.5f, 5000, 100);
    actor->world.rot.y = actor->shape.rot.y;
    func_808B3C10_jp(actor, 0.75f);
}

s32 Player_actor_CulcAnimation_Notice_rod(Actor* actor, f32* frame) {
    return func_808B488C_jp(actor, frame);
}

void Player_actor_set_eye_pattern_Notice_rod(Actor* actor, s32 end) {
    if (end) {
        func_808B36F4_jp(actor);
    } else {
        func_808B3828_jp(actor);
    }
}

void Player_actor_ObjCheck_Notice_rod(Actor* actor, Game* game) {
    func_808B4DAC_jp(actor, game);
}

void Player_actor_BGcheck_Notice_rod(Actor* actor) {
    Player_actor_BGcheck_common_type1(actor);
}

void Player_actor_SearchAnimation_Notice_rod(Actor* actor, Game* game, f32 frame) {
    if (!func_808B5698_jp(actor, frame)) {
        func_808B9594_jp(actor, game, FALSE, FALSE);
    }
}

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/actors/player_actor/m_player/func_808CF92C_jp.s")

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/actors/player_actor/m_player/func_808CFA54_jp.s")

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/actors/player_actor/m_player/func_808CFD10_jp.s")

void Player_actor_main_Notice_rod(Actor* actor, Game* game) {
    f32 frame;
    s32 end, control;
    Player_actor_Movement_Notice_rod(actor);
    end = Player_actor_CulcAnimation_Notice_rod(actor, &frame);
    Player_actor_Reinput_force_position_angle(actor, game);
    Player_actor_SearchAnimation_Notice_rod(actor, game, frame);
    Player_actor_recover_lean_angle(actor);
    Player_actor_set_eye_pattern_Notice_rod(actor, end);
    Player_actor_ObjCheck_Notice_rod(actor, game);
    Player_actor_BGcheck_Notice_rod(actor);
    control = Player_actor_MessageControl_Notice_rod(actor, game, end);
    func_808BF410_jp(actor, game);
    Player_actor_request_proc_index_fromNotice_rod(actor, game, control);
}

s32 Player_actor_request_main_putaway_rod(Game* game, s16 angle,
                     s32 exchangeFlag, s32 priority) {
    if (func_808B8874_jp(game, 56, priority)) {
        PlayerRequestView* player =
            (PlayerRequestView*)get_player_actor_withoutCheck(
                (Game_Play*)game);
        PlayerPutawayRodRequest* request =
            &player->request.putawayRod;

        func_808B3334_jp((Game_Play*)game, 56, priority);
        request->angle = angle;
        request->exchangeFlag = exchangeFlag;
        return TRUE;
    }
    return FALSE;
}

void Player_actor_setup_main_Putaway_rod(Actor* actor, Game* game) {
    Player* player = (Player*)actor;
    PlayerPutawayRodState* state =
        (PlayerPutawayRodState*)&player->mainIndexData;
    PlayerPutawayRodRequest* request =
        &((PlayerRequestView*)actor)->request.putawayRod;

    state->timer = 0.0f;
    state->angle = request->angle;
    state->exchangeFlag = request->exchangeFlag;

    func_808B84DC_jp(actor, 0x22, 0xA, 0x13,
                     -5.0f, -1.0f, 0);
    func_808B4A44_jp(actor, game, 0x42, 0x42,
                     1.0f, 1.0f, 1.0, -3.0f, 0, 0);
    func_808B3BD0_jp(player, (Game_Play*)game);
    Player_actor_sound_GASAGOSO(actor);
}

void Player_actor_Movement_Putaway_rod(Actor* actor) {
    func_808B3C10_jp(actor, 0.75f);
}

s32 Player_actor_CulcAnimation_Putaway_rod(Actor* actor, f32* frame) {
    return func_808B488C_jp(actor, frame);
}

void Player_actor_ObjCheck_Putaway_rod(Actor* actor, Game* game) {
    func_808B4DAC_jp(actor, game);
}

void Player_actor_BGcheck_Putaway_rod(Actor* actor) {
    Player_actor_BGcheck_common_type1(actor);
}

void Player_actor_SearchAnimation_Putaway_rod(Actor* actor, Game* game, f32 frame) {
    if (!func_808B5698_jp(actor, frame)) {
        func_808B9594_jp(actor, game, FALSE, FALSE);
    }
}

void Player_actor_SetTimer_Putaway_rod(Actor* actor) {
    Player* player = (Player*)actor;
    player->mainIndexData.putawayRodTimer += 1.0f;
}

void Player_actor_request_proc_index_fromPutaway_rod(
    Actor* actor, Game* game, s32 end
) {
    Player* player = (Player*)actor;

    if (end) {
        if (((PlayerPutawayRodState*)&player->mainIndexData)->exchangeFlag) {
            Uki* rod = (Uki*)player->fishingRodActor;
            u16 item = rod->getFishType(rod);

            mSM_open_submenu_new2(
                &((Game_Play*)game)->submenu,
                1, 13, item, 0, ((PlayerPutawayRodState*)&player->mainIndexData)->angle);
        } else {
            func_808B3648_jp(actor);
            func_808C1064_jp(game, -5.0f, 0, 1);
        }
    }
}

void Player_actor_main_Putaway_rod(Actor* actor, Game* game) {
    f32 frame;
    s32 end;
    Player_actor_Movement_Putaway_rod(actor);
    Player_actor_Reinput_force_position_angle(actor, game);
    end = Player_actor_CulcAnimation_Putaway_rod(actor, &frame);
    Player_actor_SearchAnimation_Putaway_rod(actor, game, frame);
    Player_actor_recover_lean_angle(actor);
    func_808B3828_jp(actor);
    Player_actor_ObjCheck_Putaway_rod(actor, game);
    Player_actor_BGcheck_Putaway_rod(actor);
    Player_actor_SetTimer_Putaway_rod(actor);
    func_808BF410_jp(actor, game);
    Player_actor_request_proc_index_fromPutaway_rod(actor, game, end);
}

s32 Player_actor_request_main_dig_scoop_all(Game* game, const xyz_t* pos,
                     u16 item, s32 priority) {
    if (func_808B8874_jp(game, 57, priority)) {
        PlayerRequestView* player =
            (PlayerRequestView*)get_player_actor_withoutCheck(
                (Game_Play*)game);

        player->request.digScoop.pos = *pos;
        player->request.digScoop.item = item;
        func_808B3334_jp((Game_Play*)game, 57, priority);
        return TRUE;
    }
    return FALSE;
}

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/actors/player_actor/m_player/func_808D0258_jp.s")

void Player_actor_Movement_Dig_scoop(Actor* actor) {
    Player* player = (Player*)actor;
    func_808CA1A8_jp(actor, &player->mainIndexData.scoopTarget);
    actor->world.rot.y = actor->shape.rot.y;
}

s32 Player_actor_CulcAnimation_Dig_scoop(Actor* actor, f32* frame) {
    return func_808B488C_jp(actor, frame);
}

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/actors/player_actor/m_player/func_808D034C_jp.s")

void Player_actor_SetEffect_Dig_scoop(Actor* actor, Game* game) {
    Player* player = (Player*)actor;
    func_808D034C_jp(actor, game, &player->mainIndexData.scoopTarget, player->nowMainIndex);
}

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/actors/player_actor/m_player/func_808D052C_jp.s")

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/actors/player_actor/m_player/func_808D0640_jp.s")

void Player_actor_SearchAnimation_Dig_scoop(Actor* actor, Game* game, f32 frame) {
    if (!func_808B5698_jp(actor, frame)) {
        Player_actor_SetEffect_Dig_scoop(actor, game);
        Player_actor_Put_Hole_Dig_scoop(actor);
        Player_actor_SetSound_Dig_scoop(actor);
        func_808B9594_jp(actor, game, FALSE, FALSE);
    }
}

void Player_actor_ObjCheck_Dig_scoop(Actor* actor, Game* game) {
    func_808B4DAC_jp(actor, game);
}

void Player_actor_BGcheck_Dig_scoop(Actor* actor) {
    Player_actor_BGcheck_common_type1(actor);
}

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/actors/player_actor/m_player/func_808D07F4_jp.s")

void Player_actor_lean_angle_Dig_scoop(Actor* actor) {
    extern s32 func_808D07F4_jp(Actor*, const xyz_t*, f32);
    Player* player = (Player*)actor;
    func_808D07F4_jp(actor, &player->mainIndexData.scoopTarget, 21.0f);
}

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/actors/player_actor/m_player/func_808D08D4_jp.s")

void Player_actor_main_Dig_scoop(Actor* actor, Game* game) {
    f32 frame;
    s32 end;
    Player_actor_Movement_Dig_scoop(actor);
    Player_actor_Reinput_force_position_angle(actor, game);
    end = Player_actor_CulcAnimation_Dig_scoop(actor, &frame);
    Player_actor_SearchAnimation_Dig_scoop(actor, game, frame);
    func_808B3828_jp(actor);
    Player_actor_ObjCheck_Dig_scoop(actor, game);
    Player_actor_BGcheck_Dig_scoop(actor);
    Player_actor_lean_angle_Dig_scoop(actor);
    func_808BF410_jp(actor, game);
    Player_actor_request_proc_index_fromDig_scoop(actor, game, end);
}

s32 Player_actor_request_main_fill_scoop_all(Game* game, const xyz_t* pos,
                     s32 priority) {
    if (func_808B8874_jp(game, 58, priority)) {
        PlayerRequestView* player =
            (PlayerRequestView*)get_player_actor_withoutCheck(
                (Game_Play*)game);

        player->request.fillScoop = *pos;
        func_808B3334_jp((Game_Play*)game, 58, priority);
        return TRUE;
    }
    return FALSE;
}

void Player_actor_setup_main_Fill_scoop(Actor* actor, Game* game) {
    Player* player = (Player*)actor;
    PlayerRequestView* request = (PlayerRequestView*)actor;

    player->mainIndexData.scoopTarget = request->request.fillScoop;

    func_808B4A44_jp(actor, game, 0x4F, 0x4F,
                     1.0f, 1.0f, 1.0, -5.0f, 0, 0);
    func_808B3BD0_jp(player, (Game_Play*)game);
}

void Player_actor_Movement_Fill_scoop(Actor* actor) {
    Player* player = (Player*)actor;
    func_808CA1A8_jp(actor, &player->mainIndexData.scoopTarget);
    actor->world.rot.y = actor->shape.rot.y;
}

s32 Player_actor_CulcAnimation_Fill_scoop(Actor* actor, f32* frame) {
    return func_808B488C_jp(actor, frame);
}

void Player_actor_Reset_Hole_Fill_scoop(Actor* actor) {
    Player* player = (Player*)actor;
    s32 special = player->unk_0DAC;
    f32 frame;

    switch (special) {
        case 0x59:
            special = TRUE;
            break;

        default:
            special = FALSE;
            break;
    }

    frame = special ? 7.0f : 0.0f;

    if (func_808B5844_jp(
            &player->skeletonInfo0.frameControl, 18.0f + frame)) {
        NativeSeasonClip* clip =
            (NativeSeasonClip*)common_data.clip.unk_074;

        if (clip != NULL) {
            clip->bury(0, &player->mainIndexData.scoopTarget, 0x17);
        }
    }
}

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/actors/player_actor/m_player/func_808D0CD0_jp.s")

void Player_actor_SetEffect_Fill_scoop(Actor* actor, Game* game) {
    Player* player = (Player*)actor;
    func_808D0CD0_jp(actor, game, &player->mainIndexData.scoopTarget);
}

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/actors/player_actor/m_player/func_808D0F2C_jp.s")

void Player_actor_SearchAnimation_Fill_scoop(Actor* actor, Game* game, f32 frame) {
    if (!func_808B5698_jp(actor, frame)) {
        Player_actor_Reset_Hole_Fill_scoop(actor);
        Player_actor_SetEffect_Fill_scoop(actor, game);
        Player_actor_SetSound_Fill_scoop(actor);
        func_808B9594_jp(actor, game, FALSE, FALSE);
    }
}

void Player_actor_ObjCheck_Fill_scoop(Actor* actor, Game* game) {
    func_808B4DAC_jp(actor, game);
}

void Player_actor_BGcheck_Fill_scoop(Actor* actor) {
    Player_actor_BGcheck_common_type1(actor);
}

/* Native scoop lean frame offset for action 0x59. */
void func_808D106C_jp(Actor* actor) {
    Player* player = (Player*)actor;
    s32 special = player->unk_0DAC;
    f32 frame;

    switch (special) {
        case 0x59:
            special = TRUE;
            break;
        default:
            special = FALSE;
            break;
    }

    frame = special ? 7.0f : 0.0f;
    func_808D07F4_jp(actor,
                     &player->mainIndexData.scoopTarget,
                     42.0f + frame);
}


#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/actors/player_actor/m_player/func_808D10D8_jp.s")

void Player_actor_main_Fill_scoop(Actor* actor, Game* game) {
    f32 frame;
    s32 end;
    Player_actor_Movement_Fill_scoop(actor);
    Player_actor_Reinput_force_position_angle(actor, game);
    end = Player_actor_CulcAnimation_Fill_scoop(actor, &frame);
    Player_actor_SearchAnimation_Fill_scoop(actor, game, frame);
    Player_actor_recover_lean_angle(actor);
    func_808B36F4_jp(actor);
    Player_actor_ObjCheck_Fill_scoop(actor, game);
    Player_actor_BGcheck_Fill_scoop(actor);
    Player_actor_lean_angle_Fill_scoop(actor);
    func_808BF410_jp(actor, game);
    Player_actor_request_proc_index_fromFill_scoop(actor, game, end);
}

s32 Player_actor_request_main_reflect_scoop_all(Game* game, const xyz_t* pos,
                     u16 item, Actor* hitActor, s32 priority) {
    if (func_808B8874_jp(game, 59, priority)) {
        PlayerRequestView* player =
            (PlayerRequestView*)get_player_actor_withoutCheck(
                (Game_Play*)game);

        player->request.reflectScoop.pos = *pos;
        player->request.reflectScoop.item = item;
        player->request.reflectScoop.hitActor = hitActor;
        func_808B3334_jp((Game_Play*)game, 59, priority);
        return TRUE;
    }
    return FALSE;
}

void Player_actor_setup_main_Reflect_scoop(Actor* actor, Game* game) {
    Player* player = (Player*)actor;
    PlayerReflectScoopRequest* req =
        &((PlayerRequestView*)actor)->request.reflectScoop;
    Player_MainReflectScoop* state =
        (Player_MainReflectScoop*)&player->mainIndexData;

    state->target = req->pos;
    state->item = req->item;
    state->hitActor = req->hitActor;

    func_808B4A44_jp(actor, game, 0x50, 0x50,
                     1.0f, 1.0f, 1.0, -5.0f, 0, 0);
    func_808B3BD0_jp(player, (Game_Play*)game);
}

void Player_actor_settle_main_Reflect_scoop(Actor* actor, Game* game) {
    actor->speed = 0.0f;
    actor->world.rot.y = actor->shape.rot.y;
}

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/actors/player_actor/m_player/func_808D1430_jp.s")

s32 Player_actor_CulcAnimation_Reflect_scoop(Actor* actor, f32* frame) {
    return func_808B488C_jp(actor, frame);
}

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/actors/player_actor/m_player/func_808D14A8_jp.s")

void Player_actor_SetEffect_Reflect_scoop(Actor* actor, Game* game) {
    func_808D14A8_jp(actor, game);
}

void Player_actor_SetAngleSpeedF_Reflect_scoop(Actor* actor) {
    Player* player = (Player*)actor;
    if (func_808B5844_jp(&player->skeletonInfo0.frameControl, 13.0f)) {
        actor->speed = 4.8f;
        actor->world.rot.y = actor->shape.rot.y + 0x8000;
    }
}

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/actors/player_actor/m_player/func_808D1AE8_jp.s")

void Player_actor_SearchAnimation_Reflect_scoop(Actor* actor, Game* game, f32 frame) {
    if (!func_808B5698_jp(actor, frame)) {
        Player_actor_SetEffect_Reflect_scoop(actor, game);
        Player_actor_SetAngleSpeedF_Reflect_scoop(actor);
        Player_actor_SetSound_Reflect_scoop(actor);
        func_808B9594_jp(actor, game, FALSE, FALSE);
    }
}

void Player_actor_ObjCheck_Reflect_scoop(Actor* actor, Game* game) {
    func_808B4DAC_jp(actor, game);
}

void Player_actor_BGcheck_Reflect_scoop(Actor* actor) {
    Player_actor_BGcheck_common_type1(actor);
}

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/actors/player_actor/m_player/func_808D1FF8_jp.s")

void Player_actor_main_Reflect_scoop(Actor* actor, Game* game) {
    f32 frame;
    s32 end;
    Player_actor_Movement_Reflect_scoop(actor);
    Player_actor_Reinput_force_position_angle(actor, game);
    end = Player_actor_CulcAnimation_Reflect_scoop(actor, &frame);
    Player_actor_SearchAnimation_Reflect_scoop(actor, game, frame);
    Player_actor_recover_lean_angle(actor);
    func_808B3828_jp(actor);
    Player_actor_ObjCheck_Reflect_scoop(actor, game);
    Player_actor_BGcheck_Reflect_scoop(actor);
    func_808BF410_jp(actor, game);
    Player_actor_request_proc_index_fromReflect_scoop(actor, game, end);
}

/* Native shovel, conversation and item exchange state functions, named from corresponding GameCube source. */
#define Player_actor_Movement_Air_scoop func_808D2268_jp
#define Player_actor_CulcAnimation_Air_scoop func_808D2288_jp
#define Player_actor_ObjCheck_Air_scoop func_808D2338_jp
#define Player_actor_BGcheck_Air_scoop func_808D2358_jp
#define Player_actor_Movement_Putaway_scoop func_808D2974_jp
#define Player_actor_CulcAnimation_Putaway_scoop func_808D2994_jp
#define Player_actor_ObjCheck_Putaway_scoop func_808D29B4_jp
#define Player_actor_BGcheck_Putaway_scoop func_808D29D4_jp
#define Player_actor_Movement_Takeout_item func_808D50A8_jp
#define Player_actor_CulcAnimation_Takeout_item func_808D50C8_jp
#define Player_actor_ObjCheck_Takeout_item func_808D50E8_jp
#define Player_actor_BGcheck_Takeout_item func_808D5150_jp
#define Player_actor_Movement_Putin_item func_808D55DC_jp
#define Player_actor_CulcAnimation_Putin_item func_808D55FC_jp
#define Player_actor_ObjCheck_Putin_item func_808D561C_jp
#define Player_actor_BGcheck_Putin_item func_808D563C_jp
#define Player_actor_CulcAnimation_Get_scoop func_808D2E40_jp
#define Player_actor_ObjCheck_Get_scoop func_808D2F7C_jp
#define Player_actor_BGcheck_Get_scoop func_808D2F9C_jp
#define Player_actor_CulcAnimation_Talk func_808D371C_jp
#define Player_actor_ObjCheck_Talk func_808D3A44_jp
#define Player_actor_BGcheck_Talk func_808D3A64_jp
#define Player_actor_SearchAnimation_Putaway_scoop func_808D29F4_jp
#define Player_actor_SearchAnimation_Takeout_item func_808D5108_jp
#define Player_actor_SearchAnimation_Putin_item func_808D56FC_jp
#define Player_actor_request_main_air_scoop_all func_808D21A8_jp
#define Player_actor_SetSound_Air_scoop func_808D22A8_jp
#define Player_actor_SearchAnimation_Air_scoop func_808D22E4_jp
#define Player_actor_request_proc_index_fromAir_scoop func_808D2378_jp
#define Player_actor_main_Air_scoop func_808D23B8_jp
#define Player_actor_Movement_Putin_scoop func_808D2648_jp
#define Player_actor_CulcAnimation_Putin_scoop func_808D2674_jp
#define Player_actor_SetEffect_Putin_scoop func_808D2694_jp
#define Player_actor_SearchAnimation_Putin_scoop func_808D26B4_jp
#define Player_actor_ObjCheck_Putin_scoop func_808D2710_jp
#define Player_actor_BGcheck_Putin_scoop func_808D2730_jp
#define Player_actor_lean_angle_Putin_scoop func_808D2750_jp
#define Player_actor_request_proc_index_fromPutin_scoop func_808D2774_jp
#define Player_actor_main_Putin_scoop func_808D2794_jp
#define Player_actor_SetEffect_Get_scoop func_808D2E60_jp
#define Player_actor_Put_Hole_Get_scoop func_808D2E84_jp
#define Player_actor_SearchAnimation_Get_scoop func_808D2ED8_jp
#define Player_actor_set_eye_pattern_Get_scoop func_808D2F44_jp
#define Player_actor_Movement_Recieve_wait func_808D3C8C_jp
#define Player_actor_CulcAnimation_Recieve_wait func_808D3CAC_jp
#define Player_actor_ObjCheck_Recieve_wait func_808D3CCC_jp
#define Player_actor_request_proc_index_fromRecieve_wait func_808D3CEC_jp
#define Player_actor_main_Recieve_wait func_808D3D88_jp
#define Player_actor_Movement_Recieve_stretch func_808D3F88_jp
#define Player_actor_CulcAnimation_Recieve_stretch func_808D3FA8_jp
#define Player_actor_ObjCheck_Recieve_stretch func_808D3FC8_jp
#define Player_actor_request_proc_index_fromRecieve_stretch func_808D3FE8_jp
#define Player_actor_main_Recieve_stretch func_808D406C_jp
#define Player_actor_Movement_Recieve func_808D4284_jp
#define Player_actor_CulcAnimation_Recieve func_808D42A4_jp
#define Player_actor_ObjCheck_Recieve func_808D42C4_jp
#define Player_actor_request_proc_index_fromRecieve func_808D42E4_jp
#define Player_actor_main_Recieve func_808D4380_jp
#define Player_actor_Movement_Recieve_putaway func_808D45CC_jp
#define Player_actor_CulcAnimation_Recieve_putaway func_808D45EC_jp
#define Player_actor_ObjCheck_Recieve_putaway func_808D460C_jp
#define Player_actor_request_proc_index_fromRecieve_putaway func_808D462C_jp
#define Player_actor_main_Recieve_putaway func_808D46B4_jp
#define Player_actor_Movement_Give func_808D4990_jp
#define Player_actor_CulcAnimation_Give func_808D49B0_jp
#define Player_actor_ObjCheck_Give func_808D49D0_jp
#define Player_actor_request_proc_index_fromGive func_808D49F0_jp
#define Player_actor_main_Give func_808D4A70_jp
#define Player_actor_Movement_Give_wait func_808D4CDC_jp
#define Player_actor_CulcAnimation_Give_wait func_808D4CFC_jp
#define Player_actor_ObjCheck_Give_wait func_808D4D1C_jp
#define Player_actor_request_proc_index_fromGive_wait func_808D4D68_jp
#define Player_actor_main_Give_wait func_808D4DFC_jp
#define Player_actor_Set_item_matrix_set_Give_wait func_808D4D3C_jp
#define Player_actor_settle_main_Recieve_putaway func_808D45A8_jp
#define Player_actor_set_eye_pattern_Talk func_808D39C8_jp
#define Player_actor_Movement_Talk func_808D3660_jp
#define Player_actor_SearchAnimation_Talk func_808D3788_jp
#define Player_actor_ChangeAnimation_FromDemoOrder_Talk func_808D38F8_jp
#define Player_actor_SetEffect_FromDemoOrder_Talk func_808D39A8_jp
#define Player_actor_main_Talk func_808D3A84_jp
#define Player_actor_settle_main_Takeout_item func_808D5088_jp
#define Player_actor_SearchTimer_Takeout_item func_808D5170_jp
#define Player_actor_request_proc_index_fromTakeout_item func_808D5274_jp
#define Player_actor_main_Takeout_item func_808D5324_jp
#define Player_actor_SetItemScale_Putin_item func_808D565C_jp
#define Player_actor_request_proc_index_fromPutin_item func_808D5744_jp
#define Player_actor_main_Putin_item func_808D57A0_jp
#define Player_actor_CulcAnimation_Demo_wait func_808D5A34_jp
#define Player_actor_ObjCheck_Demo_wait func_808D5AD0_jp
#define Player_actor_Movement_Demo_wait func_808D59AC_jp
#define Player_actor_SearchAnimation_Demo_wait func_808D5A54_jp
#define Player_actor_ChangeAnimation_FromDemoOrder_Demo_wait func_808D5A8C_jp
#define Player_actor_SetEffect_FromDemoOrder_Demo_wait func_808D5AB0_jp
#define Player_actor_request_proc_index_fromDemo_wait func_808D5AF0_jp
#define Player_actor_main_Demo_wait func_808D5B54_jp
extern void func_808D0CD0_jp(Actor*, Game*, const xyz_t*);
extern void func_808D034C_jp(Actor*, Game*, const xyz_t*, s32);
extern void func_808D0640_jp(Actor*);
extern void Player_actor_Put_Hole_Get_scoop(Actor*);
extern s32 func_808D3E08_jp(Game*, Actor*, s32, s32, u16, s32, s32);
extern s32 func_808D40F4_jp(Game*, Actor*, s32, s32, u16, s32, s32);
extern s32 func_808D4410_jp(Game*, Actor*, s32, s32, u16, s32, s32);
extern s32 func_808D4B00_jp(Game*, Actor*, s32, s32, u16, s32, s32);
extern s32 func_808D34C0_jp(Game*, Actor*, s32, f32, s32, s32);
extern void Player_actor_request_proc_index_fromRecieve_wait(Actor*, Game*);
extern void Player_actor_request_proc_index_fromRecieve_stretch(Actor*, Game*, s32);
extern void Player_actor_request_proc_index_fromRecieve(Actor*, Game*, s32);
extern void Player_actor_request_proc_index_fromRecieve_putaway(Actor*, Game*, s32);
extern void Player_actor_request_proc_index_fromGive(Actor*, Game*, s32);
extern void Player_actor_request_proc_index_fromGive_wait(Actor*, Game*);
extern void Player_actor_Set_item_matrix_set_Give_wait(Actor*);
extern void Player_actor_Movement_Talk(Actor*);
extern void Player_actor_SearchAnimation_Talk(Actor*, f32);
extern void Player_actor_ChangeAnimation_FromDemoOrder_Talk(Actor*, Game*, s32, s32);
extern void Player_actor_SetEffect_FromDemoOrder_Talk(Actor*, Game*, s32);
extern void func_808B90C8_jp(Actor*, Game*);
extern void Player_actor_SearchTimer_Takeout_item(Actor*, Game*);
extern void Player_actor_request_proc_index_fromTakeout_item(Actor*, Game*, s32);
extern void Player_actor_SetItemScale_Putin_item(Actor*);
extern void Player_actor_request_proc_index_fromPutin_item(Actor*, Game*, s32);
extern void Player_actor_Movement_Demo_wait(Actor*);
extern void Player_actor_SearchAnimation_Demo_wait(Actor*, f32);
extern void Player_actor_ChangeAnimation_FromDemoOrder_Demo_wait(Actor*, Game*, s32, s32);
extern void Player_actor_SetEffect_FromDemoOrder_Demo_wait(Actor*, Game*, s32);
extern void Player_actor_request_proc_index_fromDemo_wait(Game*);
void Player_actor_Movement_Air_scoop(Actor* actor);
s32 Player_actor_CulcAnimation_Air_scoop(Actor* actor, f32* frame);
void Player_actor_ObjCheck_Air_scoop(Actor* actor, Game* game);
void Player_actor_BGcheck_Air_scoop(Actor* actor);
void Player_actor_Movement_Putaway_scoop(Actor* actor);
s32 Player_actor_CulcAnimation_Putaway_scoop(Actor* actor, f32* frame);
void Player_actor_ObjCheck_Putaway_scoop(Actor* actor, Game* game);
void Player_actor_BGcheck_Putaway_scoop(Actor* actor);
void Player_actor_Movement_Takeout_item(Actor* actor);
s32 Player_actor_CulcAnimation_Takeout_item(Actor* actor, f32* frame);
void Player_actor_ObjCheck_Takeout_item(Actor* actor, Game* game);
void Player_actor_BGcheck_Takeout_item(Actor* actor);
void Player_actor_Movement_Putin_item(Actor* actor);
s32 Player_actor_CulcAnimation_Putin_item(Actor* actor, f32* frame);
void Player_actor_ObjCheck_Putin_item(Actor* actor, Game* game);
void Player_actor_BGcheck_Putin_item(Actor* actor);
s32 Player_actor_CulcAnimation_Get_scoop(Actor* actor, f32* frame);
void Player_actor_ObjCheck_Get_scoop(Actor* actor, Game* game);
void Player_actor_BGcheck_Get_scoop(Actor* actor);
s32 Player_actor_CulcAnimation_Talk(Actor* actor, f32* frame);
void Player_actor_ObjCheck_Talk(Actor* actor, Game* game);
void Player_actor_BGcheck_Talk(Actor* actor);
void Player_actor_SearchAnimation_Putaway_scoop(Actor* actor, Game* game, f32 frame);
void Player_actor_SearchAnimation_Takeout_item(Actor* actor, Game* game, f32 frame);
void Player_actor_SearchAnimation_Putin_item(Actor* actor, Game* game, f32 frame);
s32 Player_actor_request_main_air_scoop_all(Game* game, s32 priority);
void Player_actor_SetSound_Air_scoop(Actor* actor);
void Player_actor_SearchAnimation_Air_scoop(Actor* actor, Game* game, f32 frame);
void Player_actor_request_proc_index_fromAir_scoop(Actor* actor, Game* game, s32 end);
void Player_actor_main_Air_scoop(Actor* actor, Game* game);
void Player_actor_Movement_Putin_scoop(Actor* actor);
s32 Player_actor_CulcAnimation_Putin_scoop(Actor* actor, f32* frame);
void Player_actor_SetEffect_Putin_scoop(Actor* actor, Game* game);
void Player_actor_SearchAnimation_Putin_scoop(Actor* actor, Game* game, f32 frame);
void Player_actor_ObjCheck_Putin_scoop(Actor* actor, Game* game);
void Player_actor_BGcheck_Putin_scoop(Actor* actor);
void Player_actor_lean_angle_Putin_scoop(Actor* actor);
void Player_actor_request_proc_index_fromPutin_scoop(Actor* actor, Game* game, s32 end);
void Player_actor_main_Putin_scoop(Actor* actor, Game* game);
void Player_actor_SetEffect_Get_scoop(Actor* actor, Game* game);
void Player_actor_SearchAnimation_Get_scoop(Actor* actor, Game* game, f32 frame);
void Player_actor_set_eye_pattern_Get_scoop(Actor* actor, s32 end);
void Player_actor_Movement_Recieve_wait(Actor* actor);
void Player_actor_CulcAnimation_Recieve_wait(Actor* actor);
void Player_actor_ObjCheck_Recieve_wait(Actor* actor, Game* game);
void Player_actor_main_Recieve_wait(Actor* actor, Game* game);
void Player_actor_Movement_Recieve_stretch(Actor* actor);
s32 Player_actor_CulcAnimation_Recieve_stretch(Actor* actor);
void Player_actor_ObjCheck_Recieve_stretch(Actor* actor, Game* game);
void Player_actor_main_Recieve_stretch(Actor* actor, Game* game);
void Player_actor_Movement_Recieve(Actor* actor);
s32 Player_actor_CulcAnimation_Recieve(Actor* actor);
void Player_actor_ObjCheck_Recieve(Actor* actor, Game* game);
void Player_actor_main_Recieve(Actor* actor, Game* game);
void Player_actor_Movement_Recieve_putaway(Actor* actor);
s32 Player_actor_CulcAnimation_Recieve_putaway(Actor* actor);
void Player_actor_ObjCheck_Recieve_putaway(Actor* actor, Game* game);
void Player_actor_main_Recieve_putaway(Actor* actor, Game* game);
void Player_actor_Movement_Give(Actor* actor);
s32 Player_actor_CulcAnimation_Give(Actor* actor);
void Player_actor_ObjCheck_Give(Actor* actor, Game* game);
void Player_actor_main_Give(Actor* actor, Game* game);
void Player_actor_Movement_Give_wait(Actor* actor);
s32 Player_actor_CulcAnimation_Give_wait(Actor* actor);
void Player_actor_ObjCheck_Give_wait(Actor* actor, Game* game);
void Player_actor_main_Give_wait(Actor* actor, Game* game);
void Player_actor_settle_main_Recieve_putaway(Actor* actor, Game* game);
void Player_actor_set_eye_pattern_Talk(Actor* actor);
void Player_actor_main_Talk(Actor* actor, Game* game);
void Player_actor_settle_main_Takeout_item(Actor* actor, Game* game);
void Player_actor_main_Takeout_item(Actor* actor, Game* game);
void Player_actor_main_Putin_item(Actor* actor, Game* game);
s32 Player_actor_CulcAnimation_Demo_wait(Actor* actor, f32* frame);
void Player_actor_ObjCheck_Demo_wait(Actor* actor, Game* game);
void Player_actor_main_Demo_wait(Actor* actor, Game* game);

s32 Player_actor_request_main_air_scoop_all(Game* game, s32 priority) {
    if (func_808B8874_jp(game, 60, priority)) {
        func_808B3334_jp((Game_Play*)game, 60, priority);
        return TRUE;
    }
    return FALSE;
}

void Player_actor_setup_main_Air_scoop(Actor* actor, Game* game) {
    func_808B4A44_jp(actor, game, 0x55, 0x55,
                     1.0f, 1.0f, 1.0, -5.0f, 0, 0);
    func_808B3BD0_jp((Player*)actor, (Game_Play*)game);
}

void Player_actor_Movement_Air_scoop(Actor* actor) {
    func_808B3C10_jp(actor, 0.75f);
}

s32 Player_actor_CulcAnimation_Air_scoop(Actor* actor, f32* frame) {
    return func_808B488C_jp(actor, frame);
}

void Player_actor_SetSound_Air_scoop(Actor* actor) {
    Player* player = (Player*)actor;
    if (func_808B5844_jp(&player->skeletonInfo0.frameControl, 13.0f)) {
        Player_actor_sound_karaburi(actor);
    }
}

void Player_actor_SearchAnimation_Air_scoop(Actor* actor, Game* game, f32 frame) {
    if (!func_808B5698_jp(actor, frame)) {
        Player_actor_SetSound_Air_scoop(actor);
        func_808B9594_jp(actor, game, FALSE, FALSE);
    }
}

void Player_actor_ObjCheck_Air_scoop(Actor* actor, Game* game) {
    func_808B4DAC_jp(actor, game);
}

void Player_actor_BGcheck_Air_scoop(Actor* actor) {
    Player_actor_BGcheck_common_type1(actor);
}

void Player_actor_request_proc_index_fromAir_scoop(Actor* actor, Game* game, s32 end) {
    if (end) {
        func_808B3648_jp(actor);
        Player_actor_request_main_wait_all(game, -5.0f, 0, 1);
    }
}

void Player_actor_main_Air_scoop(Actor* actor, Game* game) {
    f32 frame;
    s32 end;
    Player_actor_Movement_Air_scoop(actor);
    Player_actor_Reinput_force_position_angle(actor, game);
    end = Player_actor_CulcAnimation_Air_scoop(actor, &frame);
    Player_actor_SearchAnimation_Air_scoop(actor, game, frame);
    Player_actor_recover_lean_angle(actor);
    func_808B3828_jp(actor);
    Player_actor_ObjCheck_Air_scoop(actor, game);
    Player_actor_BGcheck_Air_scoop(actor);
    func_808BF410_jp(actor, game);
    Player_actor_request_proc_index_fromAir_scoop(actor, game, end);
}

s32 Player_actor_request_main_putin_scoop_all(Game* game, const xyz_t* pos,
                     u16 item, s32 priority) {
    if (func_808B8874_jp(game, 63, priority)) {
        PlayerRequestView* player =
            (PlayerRequestView*)get_player_actor_withoutCheck(
                (Game_Play*)game);

        player->request.putinScoop.pos = *pos;
        player->request.putinScoop.item = item;
        func_808B3334_jp((Game_Play*)game, 63, priority);
        return TRUE;
    }
    return FALSE;
}

void Player_actor_request_main_putin_scoop_from_submenu(Actor* actor, Game* game) {
    PlayerSubmenuRequest* request = func_800B1F74_jp();

    func_808D2458_jp(game, &request->data.item.position,
                     request->data.item.item, 31);
}

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/actors/player_actor/m_player/func_808D251C_jp.s")

void Player_actor_Movement_Putin_scoop(Actor* actor) {
    Player* player = (Player*)actor;
    func_808CA1A8_jp(actor, &player->mainIndexData.scoopTarget);
    actor->world.rot.y = actor->shape.rot.y;
}

s32 Player_actor_CulcAnimation_Putin_scoop(Actor* actor, f32* frame) {
    return func_808B488C_jp(actor, frame);
}

void Player_actor_SetEffect_Putin_scoop(Actor* actor, Game* game) {
    Player* player = (Player*)actor;
    func_808D0CD0_jp(actor, game, &player->mainIndexData.scoopTarget);
}

void Player_actor_SearchAnimation_Putin_scoop(Actor* actor, Game* game, f32 frame) {
    if (!func_808B5698_jp(actor, frame)) {
        Player_actor_SetEffect_Putin_scoop(actor, game);
        Player_actor_SetSound_Fill_scoop(actor);
        func_808B9594_jp(actor, game, FALSE, FALSE);
    }
}

void Player_actor_ObjCheck_Putin_scoop(Actor* actor, Game* game) {
    Player_actor_ObjCheck_Fill_scoop(actor, game);
}

void Player_actor_BGcheck_Putin_scoop(Actor* actor) {
    Player_actor_BGcheck_Fill_scoop(actor);
}

void Player_actor_lean_angle_Putin_scoop(Actor* actor) {
    extern s32 func_808D07F4_jp(Actor*, const xyz_t*, f32);
    Player* player = (Player*)actor;
    func_808D07F4_jp(actor, &player->mainIndexData.scoopTarget, 49.0f);
}

void Player_actor_request_proc_index_fromPutin_scoop(Actor* actor, Game* game, s32 end) {
    Player_actor_request_proc_index_fromFill_scoop(actor, game, end);
}

void Player_actor_main_Putin_scoop(Actor* actor, Game* game) {
    f32 frame;
    s32 end;
    Player_actor_Movement_Putin_scoop(actor);
    Player_actor_Reinput_force_position_angle(actor, game);
    end = Player_actor_CulcAnimation_Putin_scoop(actor, &frame);
    Player_actor_SearchAnimation_Putin_scoop(actor, game, frame);
    Player_actor_recover_lean_angle(actor);
    func_808B36F4_jp(actor);
    Player_actor_ObjCheck_Putin_scoop(actor, game);
    Player_actor_BGcheck_Putin_scoop(actor);
    Player_actor_lean_angle_Putin_scoop(actor);
    func_808BF410_jp(actor, game);
    Player_actor_request_proc_index_fromPutin_scoop(actor, game, end);
}

s32 Player_actor_request_main_putaway_scoop_all(Game* game, const xyz_t* pos,
                     u16 item, s32 value, s32 priority) {
    if (func_808B8874_jp(game, 62, priority)) {
        PlayerRequestView* player =
            (PlayerRequestView*)get_player_actor_withoutCheck(
                (Game_Play*)game);

        player->request.putawayScoop.pos = *pos;
        player->request.putawayScoop.item = item;
        player->request.putawayScoop.value = value;
        func_808B3334_jp((Game_Play*)game, 62, priority);
        return TRUE;
    }
    return FALSE;
}

void Player_actor_setup_main_Putaway_scoop(Actor* actor, Game* game) {
    Player* player = (Player*)actor;
    PlayerPutawayScoopView* state = (PlayerPutawayScoopView*)player;
    PlayerPutawayScoopRequest* request =
        &((PlayerRequestView*)actor)->request.putawayScoop;

    state->targetPosition = request->pos;
    state->item = request->item;
    state->scale = 0.01f;
    state->submenuFlag = request->value;

    func_808B4A44_jp(actor, game, 0x57, 0x57,
                     1.0f, 1.0f, 1.0, -3.0f, 0, 0);
    func_808B3BD0_jp(player, (Game_Play*)game);
    Player_actor_sound_GASAGOSO(actor);
}

void Player_actor_Movement_Putaway_scoop(Actor* actor) {
    func_808B3C10_jp(actor, 0.75f);
}

s32 Player_actor_CulcAnimation_Putaway_scoop(Actor* actor, f32* frame) {
    return func_808B488C_jp(actor, frame);
}

void Player_actor_ObjCheck_Putaway_scoop(Actor* actor, Game* game) {
    func_808B4DAC_jp(actor, game);
}

void Player_actor_BGcheck_Putaway_scoop(Actor* actor) {
    Player_actor_BGcheck_common_type1(actor);
}

void Player_actor_SearchAnimation_Putaway_scoop(Actor* actor, Game* game, f32 frame) {
    if (!func_808B5698_jp(actor, frame)) {
        func_808B9594_jp(actor, game, FALSE, FALSE);
    }
}

#define Player_actor_Set_Item_Putaway_scoop func_808D2A3C_jp

void Player_actor_Set_Item_Putaway_scoop(Actor* actor) {
    PlayerPutawayScoopView* player = (PlayerPutawayScoopView*)actor;
    /* N64 item shrink rate; later GameCube uses a different factor. */
    player->scale *= 0.75f;
}

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/actors/player_actor/m_player/func_808D2A58_jp.s")

#define Player_actor_main_Putaway_scoop func_808D2AD4_jp
#define Player_actor_request_proc_index_fromPutaway_scoop func_808D2A58_jp
extern void Player_actor_request_proc_index_fromPutaway_scoop(Actor*, Game*, s32);
void Player_actor_main_Putaway_scoop(Actor* actor, Game* game) {
    f32 frame;
    s32 end;
    Player_actor_Movement_Putaway_scoop(actor);
    Player_actor_Reinput_force_position_angle(actor, game);
    end = Player_actor_CulcAnimation_Putaway_scoop(actor, &frame);
    Player_actor_SearchAnimation_Putaway_scoop(actor, game, frame);
    Player_actor_recover_lean_angle(actor);
    func_808B3828_jp(actor);
    Player_actor_ObjCheck_Putaway_scoop(actor, game);
    Player_actor_BGcheck_Putaway_scoop(actor);
    Player_actor_Set_Item_Putaway_scoop(actor);
    func_808BF410_jp(actor, game);
    Player_actor_request_proc_index_fromPutaway_scoop(actor, game, end);
}

s32 Player_actor_request_main_get_scoop_all(Game* game, const xyz_t* pos,
                     u16 item, s32 priority) {
    if (func_808B8874_jp(game, 61, priority)) {
        PlayerRequestView* player =
            (PlayerRequestView*)get_player_actor_withoutCheck(
                (Game_Play*)game);

        player->request.getScoop.pos = *pos;
        player->request.getScoop.item = item;
        func_808B3334_jp((Game_Play*)game, 61, priority);
        return TRUE;
    }
    return FALSE;
}

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/actors/player_actor/m_player/func_808D2C04_jp.s")

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/actors/player_actor/m_player/func_808D2D5C_jp.s")

void Player_actor_Movement_Get_scoop(Actor* actor) {
    Player* player = (Player*)actor;
    PlayerGetScoopState* state =
        (PlayerGetScoopState*)&player->mainIndexData;
    f32 timer = state->timer;
    xyz_t* pos = &state->target;

    if (timer < 43.0f) {
        func_808CA1A8_jp(actor, pos);
    } else {
        add_calc_short_angle2(
            &actor->shape.rot.y, 0, 0.5f, 5000, 100);
    }

    actor->world.rot.y = actor->shape.rot.y;
}

s32 Player_actor_CulcAnimation_Get_scoop(Actor* actor, f32* frame) {
    return func_808B488C_jp(actor, frame);
}

void Player_actor_SetEffect_Get_scoop(Actor* actor, Game* game) {
    Player* player = (Player*)actor;
    func_808D034C_jp(actor, game, &player->mainIndexData.scoopTarget, player->nowMainIndex);
}

void func_808D2E84_jp(Actor* actor) {
    Player* player = (Player*)actor;
    FrameControl* frame = &player->skeletonInfo0.frameControl;

    if (func_808B5844_jp(frame, 20.0f) &&
        common_data.clip.unk_074 != NULL) {
        func_8006C7B4_jp(
            &player->mainIndexData.scoopTarget,
            0.0f, 19.0f, 6);
    }
}

void Player_actor_SearchAnimation_Get_scoop(Actor* actor, Game* game, f32 frame) {
    if (!func_808B5698_jp(actor, frame)) {
        Player_actor_SetEffect_Get_scoop(actor, game);
        Player_actor_Put_Hole_Get_scoop(actor);
        func_808D0640_jp(actor);
        func_808B9594_jp(actor, game, FALSE, FALSE);
    }
}

void Player_actor_set_eye_pattern_Get_scoop(Actor* actor, s32 end) {
    if (end) {
        func_808B36F4_jp(actor);
    } else {
        func_808B3828_jp(actor);
    }
}

void Player_actor_ObjCheck_Get_scoop(Actor* actor, Game* game) {
    func_808B4DAC_jp(actor, game);
}

void Player_actor_BGcheck_Get_scoop(Actor* actor) {
    Player_actor_BGcheck_common_type1(actor);
}

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/actors/player_actor/m_player/func_808D2FBC_jp.s")

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/actors/player_actor/m_player/func_808D307C_jp.s")

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/actors/player_actor/m_player/func_808D3134_jp.s")

void Player_actor_Set_Item_Get_scoop(Actor* actor) {
    Player* player = (Player*)actor;
    PlayerGetScoopState* state = (PlayerGetScoopState*)&player->mainIndexData;
    f32 frame = player->skeletonInfo0.frameControl.currentFrame;

    if (frame <= 21.0f) {
        state->scale = 0.0f;
    } else if (frame < 27.0f) {
        state->scale = (frame - 21.0f) * 0.001666666591f;
    } else {
        state->scale = 0.01f;
    }
}

/* GameCube Player_actor_request_proc_index_fromGet_scoop; native N64 state and animation values. */
void func_808D3384_jp(Actor* actor, Game* game, s32 control) {
    Player* player = (Player*)actor;
    PlayerGetScoopState* state =
        (PlayerGetScoopState*)&player->mainIndexData;

    switch (control) {
        case 0x3E:
            if (Player_actor_request_main_putaway_scoop_all(
                    game, &state->target, state->item,
                    state->submenuFlag, 21)) {
                return;
            }
            break;
        case 0x3F:
            func_808D2458_jp(game, &state->target, 0, 21);
            break;
    }
}

void Player_actor_main_Get_scoop(Actor* actor, Game* game) {
    f32 frame;
    s32 control;
    s32 end;

    Player_actor_Movement_Get_scoop(actor);
    Player_actor_Reinput_force_position_angle(actor, game);
    end = Player_actor_CulcAnimation_Get_scoop(actor, &frame);
    Player_actor_SearchAnimation_Get_scoop(actor, game, frame);
    Player_actor_set_eye_pattern_Get_scoop(actor, end);
    Player_actor_ObjCheck_Get_scoop(actor, game);
    Player_actor_BGcheck_Get_scoop(actor);
    func_808D2FBC_jp(actor);
    Player_actor_Set_Item_Get_scoop(actor);
    control = func_808D3134_jp(actor, end);
    func_808BF410_jp(actor, game);
    func_808D3384_jp(actor, game, control);
}

/* GameCube Player_actor_request_main_talk_all */
s32 func_808D34C0_jp(Game* game, Actor* talkActor, s32 turnFlag, f32 morphSpeed, s32 umbrellaFlag, s32 priority) {
    if (func_808B8874_jp(game, 64, priority)) {
        PlayerRequestView* player = (PlayerRequestView*)get_player_actor_withoutCheck((Game_Play*)game);
        player->request.talk.talkActor = talkActor;
        player->request.talk.turnFlag = turnFlag;
        player->request.talk.morphSpeed = morphSpeed;
        player->request.talk.umbrellaFlag = umbrellaFlag;
        func_808B3334_jp((Game_Play*)game, 64, priority);
        return TRUE;
    }
    return FALSE;
}

/* GameCube Player_actor_setup_main_Talk; native N64 state and animation values. */
void func_808D3544_jp(Actor* actor, Game* game) {
    Player* player = (Player*)actor;
    PlayerTalkRequest* request = &((PlayerRequestView*)actor)->request.talk;
    Player_MainTalk* state =
        (Player_MainTalk*)&player->mainIndexData;
    f32 speed = request->morphSpeed;
    s32 animIndex;
    s32 partTableIndex;

    if (request->umbrellaFlag) {
        player->unk_0E64 = TRUE;
    }

    state->talkActor = request->talkActor;
    state->turnFlag = request->turnFlag;
    state->feelType = 0;

    func_808B846C_jp(actor, 0,
                     -(speed >= 0.0f ? speed : -speed),
                     &animIndex, &partTableIndex);
    func_808B4924_jp(actor, game, 0, animIndex,
                     1.0f, 1.0f, 1.0, speed, partTableIndex);
    func_808B3BD0_jp(player, (Game_Play*)game);
}

void Player_actor_settle_main_Talk(Actor* actor, Game* game) {
    Player* player = (Player*)actor;
    Player_MainTalk* talk =
        (Player_MainTalk*)&player->mainIndexData;

    if (talk->feelType > 0) {
        common_data.clip.unk_090->effect_kill_proc(
            talk->feelType - 1, 0xFFFF);
    }
}

void Player_actor_Movement_Talk(Actor* actor) {
    Player* player = (Player*)actor;
    Player_MainTalk* talk = (Player_MainTalk*)&player->mainIndexData;
    Actor* talkActor = talk->talkActor;
    s32 turnFlag = talk->turnFlag;

    func_808B3C74_jp(actor);

    if (turnFlag) {
        if (talkActor != NULL) {
            s16 targetAngle = -0x8000 + talkActor->yawTowardsPlayer;
            s16 currentAngle = add_calc_short_angle2(
                &actor->shape.rot.y, targetAngle, 0.5f, 5000, 100);

            actor->world.rot.y = actor->shape.rot.y;

            if (mDemo_Check_SpeakerAble() == FALSE &&
                mDemo_Check_DiffAngle_forTalk(currentAngle)) {
                mDemo_Set_SpeakerAble();
            }
        }
    } else {
        mDemo_Set_SpeakerAble();
    }
}


s32 Player_actor_CulcAnimation_Talk(Actor* actor, f32* frame) {
    return func_808B488C_jp(actor, frame);
}

void Player_actor_Set_FeelEffect_common(Actor* actor, s32* feelType) {
    Player* player = (Player*)actor;
    s32 anim = player->unk_0DAC;

    if (anim == 110 &&
        func_808B5844_jp(&player->skeletonInfo0.frameControl, 5.0f)) {
        ((PlayerDrawWashView*)player)->drawEffectIndex = 1;
    }
}

void Player_actor_SearchAnimation_Talk(Actor* actor, f32 frame) {
    Player* player = (Player*)actor;

    if (func_808B5698_jp(actor, frame) == FALSE) {
        func_808D373C_jp(actor,
                         &((Player_MainTalk*)&player->mainIndexData)->feelType);
    }
}

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/actors/player_actor/m_player/func_808D37C0_jp.s")

void Player_actor_ChangeAnimation_FromDemoOrder_Talk(
    Actor* actor, Game* game, s32 order, s32 end) {
    Player* player = (Player*)actor;

    func_808D37C0_jp(actor, game, order, end,
                     &((Player_MainTalk*)&player->mainIndexData)->feelType);
}

void func_808D391C_jp(Actor* actor, Game* game, s32 order) {
    if (order > 0) {
        if (order == 0xFD) {
            common_data.clip.unk_090->unk_00(
                0x68, ((PlayerDrawWashView*)actor)->feelPosition,
                2, actor->shape.rot.y, game, 0xFFFF, 0, 0);
        }
    }
}


void Player_actor_SetEffect_FromDemoOrder_Talk(
    Actor* actor, Game* game, s32 order) {
    func_808D391C_jp(actor, game, order);
}

void Player_actor_set_eye_pattern_Talk(Actor* actor) {
    Player* player = (Player*)actor;
    s32 anim = player->unk_0DAC;
    if (anim == 110 || anim == 118) {
        func_808B3828_jp(actor);
    } else if (anim == 111) {
        Player_actor_set_eye_pattern(player, 6);
        Player_actor_set_mouth_pattern(player, 5);
    } else {
        func_808B36F4_jp(actor);
        Player_actor_set_mouth_pattern(player, 0);
    }
}

void Player_actor_ObjCheck_Talk(Actor* actor, Game* game) {
    func_808B4DE8_jp(actor, game);
}

void Player_actor_BGcheck_Talk(Actor* actor) {
    Player_actor_BGcheck_common_type1(actor);
}

void Player_actor_main_Talk(Actor* actor, Game* game) {
    s32 order;
    f32 frame;
    s32 end;

    order = func_808B5470_jp();
    Player_actor_Movement_Talk(actor);
    Player_actor_Reinput_force_position_angle(actor, game);
    end = Player_actor_CulcAnimation_Talk(actor, &frame);
    Player_actor_SearchAnimation_Talk(actor, frame);
    Player_actor_ChangeAnimation_FromDemoOrder_Talk(actor, game, order, end);
    Player_actor_SetEffect_FromDemoOrder_Talk(actor, game, order);
    Player_actor_recover_lean_angle(actor);
    Player_actor_set_eye_pattern_Talk(actor);
    Player_actor_ObjCheck_Talk(actor, game);
    Player_actor_BGcheck_Talk(actor);
    func_808BF410_jp(actor, game);
}

/* GameCube Player_actor_request_main_recieve_wait */
s32 func_808D3B40_jp(Game* game, Actor* talkActor, s32 turnFlag, s32 prevMainIndex, u16 item, s32 surfaceFlag, s32 priority) {
    if (func_808B8874_jp(game, 65, priority)) {
        PlayerRequestView* player = (PlayerRequestView*)get_player_actor_withoutCheck((Game_Play*)game);
        PlayerReceiveRequest* request = &player->request.receive;

        func_808B3334_jp((Game_Play*)game, 65, priority);
        request->talkActor = talkActor;
        request->turnFlag = turnFlag;
        request->prevMainIndex = prevMainIndex;
        request->item = item;
        request->surfaceFlag = surfaceFlag;
        return TRUE;
    }
    return FALSE;
}

/* GameCube Player_actor_setup_main_Recieve_wait; original N64 linker symbol retained. */
void func_808D3BD8_jp(Actor* actor, Game* game) {
    Player* player = (Player*)actor;
    PlayerReceiveRequest* request =
        &((PlayerRequestView*)actor)->request.receive;
    PlayerReceiveRequest* state =
        (PlayerReceiveRequest*)&player->mainIndexData;
    s32 animIndex;
    s32 partTableIndex;

    func_808B846C_jp(actor, 0, -5.0f,
                     &animIndex, &partTableIndex);

    state->talkActor = request->talkActor;
    state->turnFlag = request->turnFlag;
    state->prevMainIndex = request->prevMainIndex;
    state->item = request->item;
    state->surfaceFlag = request->surfaceFlag;

    func_808B4924_jp(actor, game, 0, animIndex,
                     1.0f, 1.0f, 1.0, -5.0f,
                     partTableIndex);

    func_808B3BD0_jp(player, (Game_Play*)game);
}


void Player_actor_Movement_Recieve_wait(Actor* actor) {
    func_808B3D28_jp(actor, FALSE);
}

void Player_actor_CulcAnimation_Recieve_wait(Actor* actor) {
    f32 frame;
    func_808B488C_jp(actor, &frame);
}

void Player_actor_ObjCheck_Recieve_wait(Actor* actor, Game* game) {
    func_808B4DAC_jp(actor, game);
}

void Player_actor_request_proc_index_fromRecieve_wait(Actor* actor, Game* game) {
    PlayerReceiveView* player = (PlayerReceiveView*)actor;
    if (func_808B5878_jp(2) || func_808B5878_jp(10)) {
        PlayerReceiveRequest* state = &player->receive;
        Actor* talkActor = state->talkActor;
        s32 turnFlag = state->turnFlag;
        s32 prevMainIndex = state->prevMainIndex;
        u16 item = state->item;

        func_808B3648_jp(actor);
        func_808D3E08_jp(game, talkActor, turnFlag, prevMainIndex, item, state->surfaceFlag, 19);
    }
}

void Player_actor_main_Recieve_wait(Actor* actor, Game* game) {
    Player_actor_Movement_Recieve_wait(actor);
    Player_actor_Reinput_force_position_angle(actor, game);
    Player_actor_CulcAnimation_Recieve_wait(actor);
    Player_actor_recover_lean_angle(actor);
    func_808B36F4_jp(actor);
    Player_actor_ObjCheck_Recieve_wait(actor, game);
    Player_actor_BGcheck_Wait(actor);
    func_808BF410_jp(actor, game);
    Player_actor_request_proc_index_fromRecieve_wait(actor, game);
}

/* GameCube Player_actor_request_main_recieve_stretch */
s32 func_808D3E08_jp(Game* game, Actor* talkActor, s32 turnFlag, s32 prevMainIndex, u16 item, s32 surfaceFlag, s32 priority) {
    if (func_808B8874_jp(game, 66, priority)) {
        PlayerRequestView* player = (PlayerRequestView*)get_player_actor_withoutCheck((Game_Play*)game);
        PlayerReceiveRequest* request = &player->request.receive;

        func_808B3334_jp((Game_Play*)game, 66, priority);
        request->talkActor = talkActor;
        request->turnFlag = turnFlag;
        request->prevMainIndex = prevMainIndex;
        request->item = item;
        request->surfaceFlag = surfaceFlag;
        return TRUE;
    }
    return FALSE;
}

/* GameCube Player_actor_setup_main_Recieve_stretch; native N64 state and animation values. */
void func_808D3EA0_jp(Actor* actor, Game* game) {
    Player* player = (Player*)actor;
    PlayerReceiveRequest* req =
        &((PlayerRequestView*)actor)->request.receive;
    PlayerReceiveRequest* state =
        (PlayerReceiveRequest*)&player->mainIndexData;
    u16 item = req->item;
    s32 anim0;
    s32 anim1;
    s32 part;

    state->talkActor = req->talkActor;
    state->turnFlag = req->turnFlag;
    state->prevMainIndex = req->prevMainIndex;
    state->item = item;
    state->surfaceFlag = req->surfaceFlag;

    if (func_808B9248_jp(item)) {
        anim0 = 0x5B;
    } else if (state->surfaceFlag) {
        anim0 = 0x6A;
    } else {
        anim0 = 0xA;
    }

    func_808B846C_jp(actor, anim0, -5.0f, &anim1, &part);
    func_808B4A44_jp(actor, game, anim0, anim1,
                     1.0f, 1.0f, 1.0, -5.0f, 0, part);
    func_808B3BD0_jp(player, (Game_Play*)game);
}

void Player_actor_Movement_Recieve_stretch(Actor* actor) {
    func_808B3D28_jp(actor, FALSE);
}

s32 Player_actor_CulcAnimation_Recieve_stretch(Actor* actor) {
    f32 frame;
    return func_808B488C_jp(actor, &frame);
}

void Player_actor_ObjCheck_Recieve_stretch(Actor* actor, Game* game) {
    func_808B4DAC_jp(actor, game);
}

void Player_actor_request_proc_index_fromRecieve_stretch(Actor* actor, Game* game, s32 end) {
    PlayerReceiveView* player = (PlayerReceiveView*)actor;
    if (end) {
        PlayerReceiveRequest* state = &player->receive;
        Actor* talkActor = state->talkActor;
        s32 turnFlag = state->turnFlag;
        s32 prevMainIndex = state->prevMainIndex;
        u16 item = state->item;

        func_808B3648_jp(actor);
        func_808D40F4_jp(game, talkActor, turnFlag, prevMainIndex, item, state->surfaceFlag, 19);
    }
}

void Player_actor_main_Recieve_stretch(Actor* actor, Game* game) {
    s32 end;
    Player_actor_Movement_Recieve_stretch(actor);
    Player_actor_Reinput_force_position_angle(actor, game);
    end = Player_actor_CulcAnimation_Recieve_stretch(actor);
    Player_actor_recover_lean_angle(actor);
    func_808B36F4_jp(actor);
    Player_actor_ObjCheck_Recieve_stretch(actor, game);
    Player_actor_BGcheck_Wait(actor);
    func_808BF410_jp(actor, game);
    Player_actor_request_proc_index_fromRecieve_stretch(actor, game, end);
}

/* GameCube Player_actor_request_main_recieve */
s32 func_808D40F4_jp(Game* game, Actor* talkActor, s32 turnFlag, s32 prevMainIndex, u16 item, s32 surfaceFlag, s32 priority) {
    if (func_808B8874_jp(game, 67, priority)) {
        PlayerRequestView* player = (PlayerRequestView*)get_player_actor_withoutCheck((Game_Play*)game);
        PlayerReceiveRequest* request = &player->request.receive;

        func_808B3334_jp((Game_Play*)game, 67, priority);
        request->talkActor = talkActor;
        request->turnFlag = turnFlag;
        request->prevMainIndex = prevMainIndex;
        request->item = item;
        request->surfaceFlag = surfaceFlag;
        return TRUE;
    }
    return FALSE;
}

/* GameCube Player_actor_setup_main_Recieve; native N64 state and animation values. */
void func_808D418C_jp(Actor* actor, Game* game) {
    Player* player = (Player*)actor;
    PlayerReceiveRequest* req =
        &((PlayerRequestView*)actor)->request.receive;
    PlayerReceiveRequest* state =
        (PlayerReceiveRequest*)&player->mainIndexData;
    u16 item = req->item;
    s32 anim0;
    s32 anim1;
    s32 part;

    state->talkActor = req->talkActor;
    state->turnFlag = req->turnFlag;
    state->prevMainIndex = req->prevMainIndex;
    state->item = item;
    state->surfaceFlag = req->surfaceFlag;

    if (func_808B9248_jp(item)) {
        anim0 = 0x5C;
    } else if (state->surfaceFlag) {
        anim0 = 0x6B;
    } else {
        anim0 = 0x15;
    }

    func_808B846C_jp(actor, anim0, -5.0f, &anim1, &part);
    func_808B4A44_jp(actor, game, anim0, anim1,
                     1.0f, 1.0f, 1.0, -5.0f, 0, part);
    func_808B3BD0_jp(player, (Game_Play*)game);
    Player_actor_Change_ItemParent(actor);
    Player_actor_Set_item_matrix_set(player);
}

void Player_actor_Movement_Recieve(Actor* actor) {
    func_808B3D28_jp(actor, FALSE);
}

s32 Player_actor_CulcAnimation_Recieve(Actor* actor) {
    f32 frame;
    return func_808B488C_jp(actor, &frame);
}

void Player_actor_ObjCheck_Recieve(Actor* actor, Game* game) {
    func_808B4DAC_jp(actor, game);
}

/* GameCube Player_actor_request_proc_index_fromRecieve; native N64 state and animation values. */
void func_808D42E4_jp(Actor* actor, Game* game, s32 end) {
    if (end) {
        u8 afterMode = COMMON_GET(clip).handoverClip->after_mode;
        PlayerReceiveView* player = (PlayerReceiveView*)actor;
        PlayerReceiveRequest* state = &player->receive;
        Actor* talkActor = state->talkActor;
        s32 turnFlag = state->turnFlag;
        s32 prevMainIndex = state->prevMainIndex;
        u16 item = state->item;

        func_808B3648_jp(actor);
        if (afterMode == 7) {
            func_808D4410_jp(game, talkActor, turnFlag,
                             prevMainIndex, item,
                             state->surfaceFlag, 19);
        }
    }
}

void Player_actor_main_Recieve(Actor* actor, Game* game) {
    s32 end;
    Player_actor_Movement_Recieve(actor);
    Player_actor_Reinput_force_position_angle(actor, game);
    end = Player_actor_CulcAnimation_Recieve(actor);
    Player_actor_recover_lean_angle(actor);
    func_808B36F4_jp(actor);
    Player_actor_ObjCheck_Recieve(actor, game);
    Player_actor_BGcheck_Wait(actor);
    Player_actor_Set_item_matrix_set((Player*)actor);
    func_808BF410_jp(actor, game);
    Player_actor_request_proc_index_fromRecieve(actor, game, end);
}

/* GameCube Player_actor_request_main_recieve_putaway */
s32 func_808D4410_jp(Game* game, Actor* talkActor, s32 turnFlag, s32 prevMainIndex, u16 item, s32 surfaceFlag, s32 priority) {
    if (func_808B8874_jp(game, 68, priority)) {
        PlayerRequestView* player = (PlayerRequestView*)get_player_actor_withoutCheck((Game_Play*)game);
        PlayerReceiveRequest* request = &player->request.receive;

        func_808B3334_jp((Game_Play*)game, 68, priority);
        request->talkActor = talkActor;
        request->turnFlag = turnFlag;
        request->prevMainIndex = prevMainIndex;
        request->item = item;
        request->surfaceFlag = surfaceFlag;
        return TRUE;
    }
    return FALSE;
}

/* GameCube Player_actor_setup_main_Recieve_putaway; native N64 state and animation values. */
void func_808D44A8_jp(Actor* actor, Game* game) {
    Player* player = (Player*)actor;
    PlayerReceiveRequest* req =
        &((PlayerRequestView*)actor)->request.receive;
    Player_MainGiveWait* state =
        (Player_MainGiveWait*)&player->mainIndexData;
    u16 item = req->item;
    s32 anim0;
    s32 anim1;
    s32 part;

    state->talkActor = req->talkActor;
    state->turnFlag = req->turnFlag;
    state->prevMainIndex = req->prevMainIndex;
    state->surfaceFlag = req->surfaceFlag;

    if (func_808B9248_jp(item)) {
        anim0 = 0x5D;
    } else if (state->surfaceFlag) {
        anim0 = 0x6C;
    } else {
        anim0 = 0xC;
    }

    func_808B846C_jp(actor, anim0, -5.0f, &anim1, &part);
    func_808B4A44_jp(actor, game, anim0, anim1,
                     1.0f, 1.0f, 1.0, -5.0f, 0, part);
    func_808B3BD0_jp(player, (Game_Play*)game);
    Player_actor_CHange_TradingItemMode(actor, 7);
    Player_actor_Set_item_matrix_set(player);
    Player_actor_sound_GASAGOSO(actor);
}

void Player_actor_settle_main_Recieve_putaway(Actor* actor, Game* game) {
    Player_actor_Unset_item_matrix_set((Player*)actor);
}

void Player_actor_Movement_Recieve_putaway(Actor* actor) {
    func_808B3D28_jp(actor, FALSE);
}

s32 Player_actor_CulcAnimation_Recieve_putaway(Actor* actor) {
    f32 frame;
    return func_808B488C_jp(actor, &frame);
}

void Player_actor_ObjCheck_Recieve_putaway(Actor* actor, Game* game) {
    func_808B4DAC_jp(actor, game);
}

void Player_actor_request_proc_index_fromRecieve_putaway(
    Actor* actor, Game* game, s32 end) {
    Player* player = (Player*)actor;

    if (end) {
        Player_MainReturnTalk* state =
            (Player_MainReturnTalk*)&player->mainIndexData;
        s32 retMainIndex = state->retMainIndex;

        func_808B3648_jp(actor);

        if (retMainIndex != 64) {
            if (Player_actor_request_main_demo_wait_all(
                    game, FALSE, 0, 19)) {
                return;
            }
        } else {
            Actor* talkActor = state->talkActor;
            s32 turnFlag = state->turnFlag;

            func_808D34C0_jp(
                game, talkActor, turnFlag,
                -12.0f, FALSE, 19);
        }
    }
}

void Player_actor_main_Recieve_putaway(Actor* actor, Game* game) {
    s32 end;
    Player_actor_Movement_Recieve_putaway(actor);
    Player_actor_Reinput_force_position_angle(actor, game);
    end = Player_actor_CulcAnimation_Recieve_putaway(actor);
    Player_actor_recover_lean_angle(actor);
    func_808B36F4_jp(actor);
    Player_actor_ObjCheck_Recieve_putaway(actor, game);
    Player_actor_BGcheck_Wait(actor);
    Player_actor_Set_item_matrix_set((Player*)actor);
    func_808BF410_jp(actor, game);
    Player_actor_request_proc_index_fromRecieve_putaway(actor, game, end);
}

/* GameCube Player_actor_request_main_give_all */
s32 func_808D4744_jp(Game* game, Actor* talkActor, s32 turnFlag, s32 prevMainIndex, u16 item, s32 mode, s32 presentFlag, s32 surfaceFlag, s32 priority) {
    if (func_808B8874_jp(game, 69, priority)) {
        PlayerRequestView* player = (PlayerRequestView*)get_player_actor_withoutCheck((Game_Play*)game);
        PlayerGiveRequest* request = &player->request.give;

        func_808B3334_jp((Game_Play*)game, 69, priority);
        request->talkActor = talkActor;
        request->turnFlag = turnFlag;
        request->prevMainIndex = prevMainIndex;
        request->item = item;
        request->mode = mode;
        request->presentFlag = presentFlag;
        request->surfaceFlag = surfaceFlag;
        return TRUE;
    }
    return FALSE;
}

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/actors/player_actor/m_player/func_808D47EC_jp.s")

void Player_actor_setup_main_Give(Actor* actor, Game* game) {
    Player* player = (Player*)actor;
    PlayerGiveRequest* request =
        &((PlayerRequestView*)actor)->request.give;
    PlayerReceiveRequest* state =
        &((PlayerReceiveView*)actor)->receive;
    u16 item;
    s32 mode;
    s32 presentFlag;
    s32 anim0Index;
    s32 anim1Index;
    s32 partTableIndex;

    item = request->item;
    mode = request->mode;
    presentFlag = request->presentFlag;

    state->talkActor = request->talkActor;
    state->turnFlag = request->turnFlag;
    state->prevMainIndex = request->prevMainIndex;
    state->item = request->item;
    state->surfaceFlag = request->surfaceFlag;

    if (func_808B9248_jp(item)) {
        anim0Index = 95;
    } else if (state->surfaceFlag) {
        anim0Index = 90;
    } else {
        anim0Index = 16;
    }

    func_808B846C_jp(actor, anim0Index, -5.0f,
                     &anim1Index, &partTableIndex);
    func_808B4A44_jp(actor, game, anim0Index, anim1Index,
                     1.0f, 1.0f, 1.0, -5.0f,
                     0, partTableIndex);
    func_808B3BD0_jp(player, (Game_Play*)game);
    Player_actor_Birth_TradingItem(actor, item, mode, presentFlag);
    Player_actor_Set_item_matrix_set(player);
    Player_actor_sound_GASAGOSO(actor);
}

void Player_actor_Movement_Give(Actor* actor) {
    func_808B3D28_jp(actor, FALSE);
}

s32 Player_actor_CulcAnimation_Give(Actor* actor) {
    f32 frame;
    return func_808B488C_jp(actor, &frame);
}

void Player_actor_ObjCheck_Give(Actor* actor, Game* game) {
    func_808B4DAC_jp(actor, game);
}

void func_808D49F0_jp(Actor* actor, Game* game, s32 end) {
    Player* player = (Player*)actor;

    if (end) {
        PlayerReceiveRequest* state =
            (PlayerReceiveRequest*)&player->mainIndexData;
        Actor* talkActor = state->talkActor;
        s32 turnFlag = state->turnFlag;
        s32 prevMainIndex = state->prevMainIndex;

        func_808B3648_jp(actor);
        func_808D4B00_jp(game, talkActor, turnFlag,
                         prevMainIndex, state->item,
                         state->surfaceFlag, 19);
    }
}


void Player_actor_main_Give(Actor* actor, Game* game) {
    s32 end;
    Player_actor_Movement_Give(actor);
    Player_actor_Reinput_force_position_angle(actor, game);
    end = Player_actor_CulcAnimation_Give(actor);
    Player_actor_recover_lean_angle(actor);
    func_808B36F4_jp(actor);
    Player_actor_ObjCheck_Give(actor, game);
    Player_actor_BGcheck_Wait(actor);
    Player_actor_Set_item_matrix_set((Player*)actor);
    func_808BF410_jp(actor, game);
    Player_actor_request_proc_index_fromGive(actor, game, end);
}

/* GameCube Player_actor_request_main_give_wait_all */
s32 func_808D4B00_jp(Game* game, Actor* talkActor, s32 turnFlag, s32 prevMainIndex, u16 item, s32 surfaceFlag, s32 priority) {
    if (func_808B8874_jp(game, 70, priority)) {
        PlayerRequestView* player = (PlayerRequestView*)get_player_actor_withoutCheck((Game_Play*)game);
        PlayerReceiveRequest* request = &player->request.receive;

        func_808B3334_jp((Game_Play*)game, 70, priority);
        request->talkActor = talkActor;
        request->turnFlag = turnFlag;
        request->prevMainIndex = prevMainIndex;
        request->item = item;
        request->surfaceFlag = surfaceFlag;
        return TRUE;
    }
    return FALSE;
}

void Player_actor_setup_main_Give_wait(Actor* actor, Game* game) {
    Player* player = (Player*)actor;
    PlayerReceiveRequest* request =
        &((PlayerRequestView*)actor)->request.receive;
    Player_MainGiveWait* state =
        (Player_MainGiveWait*)&player->mainIndexData;
    u16 item = request->item;
    s32 anim0Index;
    s32 anim1Index;
    s32 partTableIndex;

    state->talkActor = request->talkActor;
    state->turnFlag = request->turnFlag;
    state->prevMainIndex = request->prevMainIndex;
    state->surfaceFlag = request->surfaceFlag;

    if (func_808B9248_jp(item)) {
        anim0Index = 94;
    } else if (state->surfaceFlag) {
        anim0Index = 0;
    } else {
        anim0Index = 15;
    }

    func_808B846C_jp(actor, anim0Index, -5.0f,
                     &anim1Index, &partTableIndex);
    func_808B4924_jp(actor, game, anim0Index, anim1Index,
                     1.0f, 1.0f, 1.0, -5.0f,
                     partTableIndex);
    func_808B3BD0_jp(player, (Game_Play*)game);
    Player_actor_CHange_TradingItemMode(actor, 2);

    if (state->surfaceFlag == FALSE) {
        Player_actor_Set_item_matrix_set(player);
    }
}

void Player_actor_settle_main_Give_wait(Actor* actor, Game* game) {
    Player* player = (Player*)actor;
    Player_MainGiveWait* state =
        (Player_MainGiveWait*)&player->mainIndexData;

    if (state->surfaceFlag == FALSE) {
        Player_actor_Unset_item_matrix_set(player);
    }
}

void Player_actor_Movement_Give_wait(Actor* actor) {
    func_808B3D28_jp(actor, FALSE);
}

s32 Player_actor_CulcAnimation_Give_wait(Actor* actor) {
    f32 frame;
    return func_808B488C_jp(actor, &frame);
}

void Player_actor_ObjCheck_Give_wait(Actor* actor, Game* game) {
    func_808B4DAC_jp(actor, game);
}

void Player_actor_Set_item_matrix_set_Give_wait(Actor* actor) {
    Player* player = (Player*)actor;
    Player_MainGiveWait* state =
        (Player_MainGiveWait*)&player->mainIndexData;

    if (state->surfaceFlag == FALSE) {
        Player_actor_Set_item_matrix_set(player);
    }
}

void func_808D4D68_jp(Actor* actor, Game* game) {
    Player* player = (Player*)actor;

    if (Player_actor_Check_ItemParent(actor) == FALSE) {
        Player_MainGiveWait* state =
            (Player_MainGiveWait*)&player->mainIndexData;
        s32 retMainIndex = state->prevMainIndex;

        func_808B3648_jp(actor);

        if (retMainIndex != 64) {
            if (Player_actor_request_main_demo_wait_all(
                    game, FALSE, 0, 19)) {
                return;
            }
        } else {
            Actor* talkActor = state->talkActor;
            s32 turnFlag = state->turnFlag;

            func_808D34C0_jp(game, talkActor, turnFlag,
                             -12.0f, FALSE, 19);
        }
    }
}


void Player_actor_main_Give_wait(Actor* actor, Game* game) {
    Player_actor_Movement_Give_wait(actor);
    Player_actor_Reinput_force_position_angle(actor, game);
    Player_actor_CulcAnimation_Give_wait(actor);
    Player_actor_recover_lean_angle(actor);
    func_808B36F4_jp(actor);
    Player_actor_ObjCheck_Give_wait(actor, game);
    Player_actor_BGcheck_Wait(actor);
    Player_actor_Set_item_matrix_set_Give_wait(actor);
    func_808BF410_jp(actor, game);
    Player_actor_request_proc_index_fromGive_wait(actor, game);
}

s32 Player_actor_request_main_takeout_item(Game* game, s32 priority) {
    if (func_808B8874_jp(game, 71, priority)) {
        Player* player = get_player_actor_withoutCheck((Game_Play*)game);
        PlayerRequestView* requestPlayer = (PlayerRequestView*)player;
        requestPlayer->request.itemTransition.previousMainIndex = player->requestedMainIndex;
        func_808B3334_jp((Game_Play*)game, 71, priority);
        return TRUE;
    }
    return FALSE;
}

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/actors/player_actor/m_player/func_808D4EE8_jp.s")

void Player_actor_settle_main_Takeout_item(Actor* actor, Game* game) {
    func_808B90C8_jp(actor, game);
}

void Player_actor_Movement_Takeout_item(Actor* actor) {
    func_808B3C10_jp(actor, 0.75f);
}

s32 Player_actor_CulcAnimation_Takeout_item(Actor* actor, f32* frame) {
    return func_808B488C_jp(actor, frame);
}

void Player_actor_ObjCheck_Takeout_item(Actor* actor, Game* game) {
    func_808B4DAC_jp(actor, game);
}

void Player_actor_SearchAnimation_Takeout_item(Actor* actor, Game* game, f32 frame) {
    if (!func_808B5698_jp(actor, frame)) {
        func_808B9594_jp(actor, game, FALSE, FALSE);
    }
}

void Player_actor_BGcheck_Takeout_item(Actor* actor) {
    Player_actor_BGcheck_common_type1(actor);
}

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/actors/player_actor/m_player/func_808D5170_jp.s")

/* GameCube Player_actor_request_proc_index_fromTakeout_item; original N64 linker symbol retained. */
void func_808D5274_jp(Actor* actor, Game* game, s32 end) {
    typedef struct {
        PlayerBackupRequestState backup;
        u8 unk_34[4];
        f32 timer;
    } TakeoutItemState;
    Player* player = (Player*)actor;
    TakeoutItemState* state =
        (TakeoutItemState*)&player->mainIndexData;
    s32 itemKind = Player_actor_Get_ItemKind_from_submenu();
    s32 umbrella = itemKind >= 2;

    if (umbrella) {
        umbrella = itemKind < 34;
    }

    if (umbrella != FALSE) {
        if (end == FALSE) {
            return;
        }
    } else {
        f32 timer = state->timer;

        if (timer < 27.0f) {
            return;
        }
    }

    func_808B3648_jp(actor);
    bcopy(state->backup.requestData, player->unk_0D58,
          sizeof(state->backup.requestData));
    func_808B3334_jp((Game_Play*)game,
                     state->backup.requestedIndex, 37);
}


void Player_actor_main_Takeout_item(Actor* actor, Game* game) {
    f32 frame;
    s32 end;
    Player_actor_Movement_Takeout_item(actor);
    end = Player_actor_CulcAnimation_Takeout_item(actor, &frame);
    Player_actor_Reinput_force_position_angle(actor, game);
    Player_actor_SearchTimer_Takeout_item(actor, game);
    Player_actor_SearchAnimation_Takeout_item(actor, game, frame);
    Player_actor_recover_lean_angle(actor);
    func_808B36F4_jp(actor);
    Player_actor_ObjCheck_Takeout_item(actor, game);
    Player_actor_BGcheck_Takeout_item(actor);
    func_808BF410_jp(actor, game);
    Player_actor_request_proc_index_fromTakeout_item(actor, game, end);
}

s32 Player_actor_request_main_putin_item(Game* game, s32 priority) {
    if (func_808B8874_jp(game, 72, priority)) {
        Player* player = get_player_actor_withoutCheck((Game_Play*)game);
        PlayerRequestView* requestPlayer = (PlayerRequestView*)player;
        requestPlayer->request.itemTransition.previousMainIndex = player->requestedMainIndex;
        func_808B3334_jp((Game_Play*)game, 72, priority);
        return TRUE;
    }
    return FALSE;
}

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/actors/player_actor/m_player/func_808D5434_jp.s")

void Player_actor_Movement_Putin_item(Actor* actor) {
    func_808B3C10_jp(actor, 0.75f);
}

s32 Player_actor_CulcAnimation_Putin_item(Actor* actor, f32* frame) {
    return func_808B488C_jp(actor, frame);
}

void Player_actor_ObjCheck_Putin_item(Actor* actor, Game* game) {
    func_808B4DAC_jp(actor, game);
}

void Player_actor_BGcheck_Putin_item(Actor* actor) {
    Player_actor_BGcheck_common_type1(actor);
}

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/actors/player_actor/m_player/func_808D565C_jp.s")

void Player_actor_SearchAnimation_Putin_item(Actor* actor, Game* game, f32 frame) {
    if (!func_808B5698_jp(actor, frame)) {
        func_808B9594_jp(actor, game, FALSE, FALSE);
    }
}

void func_808D5744_jp(Actor* actor, Game* game, s32 end) {
    if (end) {
        Player* player = (Player*)actor;
        PlayerBackupRequestState* state =
            (PlayerBackupRequestState*)&player->mainIndexData;

        func_808B3648_jp(actor);
        bcopy(state->requestData, player->unk_0D58,
              sizeof(state->requestData));

        func_808B3334_jp(
            (Game_Play*)game, state->requestedIndex, 0x25);
    }
}

void Player_actor_main_Putin_item(Actor* actor, Game* game) {
    f32 frame;
    s32 end;
    Player_actor_Movement_Putin_item(actor);
    end = Player_actor_CulcAnimation_Putin_item(actor, &frame);
    Player_actor_Reinput_force_position_angle(actor, game);
    Player_actor_SetItemScale_Putin_item(actor);
    Player_actor_SearchAnimation_Putin_item(actor, game, frame);
    Player_actor_recover_lean_angle(actor);
    func_808B36F4_jp(actor);
    Player_actor_ObjCheck_Putin_item(actor, game);
    Player_actor_BGcheck_Putin_item(actor);
    func_808BF410_jp(actor, game);
    Player_actor_request_proc_index_fromPutin_item(actor, game, end);
}

s32 Player_actor_request_main_demo_wait_all(Game* game, s32 umbrellaFlag, s32 label, s32 priority) {
    if (func_808B8874_jp(game, 73, priority)) {
        PlayerRequestView* player = (PlayerRequestView*)get_player_actor_withoutCheck((Game_Play*)game);
        player->request.demoWait.umbrellaFlag = umbrellaFlag;
        player->request.demoWait.label = label;
        func_808B3334_jp((Game_Play*)game, 73, priority);
        return TRUE;
    }
    return FALSE;
}

void Player_actor_setup_main_Demo_wait(Actor* actor, Game* game) {
    Player* player = (Player*)actor;
    PlayerRequestView* request = (PlayerRequestView*)actor;
    Player_MainDemoWait* state =
        (Player_MainDemoWait*)&player->mainIndexData;
    s32 animIndex;
    s32 partTableIndex;

    if (request->request.demoWait.umbrellaFlag) {
        player->unk_0E64 = TRUE;
    }

    state->effectId = 0;
    state->label = request->request.demoWait.label;

    func_808B846C_jp(actor, 0, -5.0f,
                     &animIndex, &partTableIndex);
    func_808B4924_jp(actor, game, 0, animIndex,
                     1.0f, 1.0f, 1.0, -5.0f, partTableIndex);
    func_808B3BD0_jp(player, (Game_Play*)game);
}

void Player_actor_settle_main_Demo_wait(Actor* actor, Game* game) {
    Player* player = (Player*)actor;
    Player_MainDemoWait* demoWait =
        (Player_MainDemoWait*)&player->mainIndexData;

    if (demoWait->effectId > 0) {
        common_data.clip.unk_090->effect_kill_proc(
            demoWait->effectId - 1, 0xFFFF);
    }
}

void Player_actor_Movement_Demo_wait(Actor* actor) {
    if (Player_actor_Get_DemoChangeAngleY()) {
        s16 target = Player_actor_Get_DemoAngleY();

        add_calc_short_angle2(
            &actor->world.rot.y, target, 0.5f, 5000, 100);
        actor->shape.rot.y = actor->world.rot.y;

        if (target == actor->world.rot.y) {
            Player_actor_Set_DemoChangeAngleY(FALSE);
        }
    }

    func_808B3D28_jp(actor, FALSE);
}

s32 Player_actor_CulcAnimation_Demo_wait(Actor* actor, f32* frame) {
    return func_808B488C_jp(actor, frame);
}

void Player_actor_SearchAnimation_Demo_wait(Actor* actor, f32 frame) {
    if (func_808B5698_jp(actor, frame) == FALSE) {
        Player* player = (Player*)actor;
        Player_MainDemoWait* demoWait = (Player_MainDemoWait*)&player->mainIndexData;

        func_808D373C_jp(actor, &demoWait->effectId);
    }
}

void Player_actor_ChangeAnimation_FromDemoOrder_Demo_wait(
    Actor* actor, Game* game, s32 order, s32 end) {
    Player* player = (Player*)actor;

    func_808D37C0_jp(actor, game, order, end,
                     &((Player_MainDemoWait*)&player->mainIndexData)->effectId);
}

void Player_actor_SetEffect_FromDemoOrder_Demo_wait(
    Actor* actor, Game* game, s32 order) {
    func_808D391C_jp(actor, game, order);
}

void Player_actor_ObjCheck_Demo_wait(Actor* actor, Game* game) {
    func_808B4DE8_jp(actor, game);
}

void func_808D5AF0_jp(Game* game) {
    if (Player_actor_Get_DemoOrder() == 1) {
        f32 goalX;
        f32 goalZ;
        f32 speed;

        func_800B3660_jp(&goalX, &goalZ, &speed);

        func_808D5C18_jp(
            game, goalX, goalZ, speed,
            func_800B375C_jp(), 19);
    }
}

void Player_actor_main_Demo_wait(Actor* actor, Game* game) {
    s32 order;
    f32 frame;
    s32 end;

    order = func_808B5470_jp();
    Player_actor_Movement_Demo_wait(actor);
    Player_actor_Reinput_force_position_angle(actor, game);
    end = Player_actor_CulcAnimation_Demo_wait(actor, &frame);
    Player_actor_SearchAnimation_Demo_wait(actor, frame);
    Player_actor_ChangeAnimation_FromDemoOrder_Demo_wait(actor, game, order, end);
    Player_actor_SetEffect_FromDemoOrder_Demo_wait(actor, game, order);
    Player_actor_recover_lean_angle(actor);
    func_808B36F4_jp(actor);
    Player_actor_ObjCheck_Demo_wait(actor, game);
    Player_actor_BGcheck_Wait(actor);
    func_808BF410_jp(actor, game);
    Player_actor_request_proc_index_fromDemo_wait(game);
}

/* Native demonstration and action state functions, named from corresponding GameCube source. */
#define Player_actor_request_main_demo_geton_train_wait_all func_808D66D0_jp
#define Player_actor_request_main_demo_standing_train_all func_808D6B5C_jp
#define Player_actor_request_main_hide func_808D715C_jp
#define Player_actor_request_main_tired_all func_808D7D30_jp
#define Player_actor_request_main_mail_land_all func_808D96DC_jp
#define Player_actor_request_main_fall_pitfall_all func_808D9D78_jp
#define Player_actor_request_main_struggle_pitfall_all func_808DA080_jp
#define Player_actor_request_main_climbup_pitfall_all func_808DA49C_jp
#define Player_actor_request_main_notice_bee_all func_808DAD2C_jp
#define Player_actor_request_main_rotate_umbrella_all func_808DC85C_jp
#define Player_actor_request_main_complete_payment func_808DCBA4_jp
#define Player_actor_request_main_fail_emu func_808DD02C_jp
#define Player_actor_CulcAnimation_Demo_geton_train func_808D655C_jp
#define Player_actor_CulcAnimation_Demo_getoff_train func_808D69BC_jp
#define Player_actor_CulcAnimation_Tired func_808D7E24_jp
#define Player_actor_CulcAnimation_Rotate_octagon func_808D8200_jp
#define Player_actor_CulcAnimation_Throw_money func_808D8544_jp
#define Player_actor_CulcAnimation_Pray func_808D8958_jp
#define Player_actor_CulcAnimation_Shake_tree func_808D8C58_jp
#define Player_actor_CulcAnimation_Ready_pitfall func_808D9BA0_jp
#define Player_actor_CulcAnimation_Fall_pitfall func_808D9F2C_jp
#define Player_actor_CulcAnimation_Climbup_pitfall func_808DA6F0_jp
#define Player_actor_CulcAnimation_Stung_bee func_808DAA4C_jp
#define Player_actor_CulcAnimation_Notice_bee func_808DAEC0_jp
#define Player_actor_CulcAnimation_Remove_grass func_808DB358_jp
#define Player_actor_CulcAnimation_Shock func_808DB7F8_jp
#define Player_actor_CulcAnimation_Knock_door func_808DBD84_jp
#define Player_actor_CulcAnimation_Change_cloth func_808DC274_jp
#define Player_actor_CulcAnimation_Push_snowball func_808DC6F4_jp
#define Player_actor_CulcAnimation_Rotate_umbrella func_808DC9A8_jp
#define Player_actor_CulcAnimation_Complete_payment func_808DCCB4_jp
#define Player_actor_CulcAnimation_Demo_geton_train_wait func_808D67AC_jp
#define Player_actor_CulcAnimation_Demo_standing_train func_808D6C34_jp
#define Player_actor_CulcAnimation_Demo_wade func_808D6F00_jp
#define Player_actor_CulcAnimation_Release_creature func_808D74AC_jp
#define Player_actor_CulcAnimation_Mail_jump func_808D95BC_jp
#define Player_actor_CulcAnimation_Mail_land func_808D97FC_jp
#define Player_actor_CulcAnimation_Struggle_pitfall func_808DA380_jp
#define Player_actor_CulcAnimation_Fail_emu func_808DD12C_jp
#define Player_actor_ObjCheck_Demo_walk func_808D6258_jp
#define Player_actor_BGcheck_Demo_walk func_808D6278_jp
#define Player_actor_ObjCheck_Demo_wade func_808D6FC0_jp
#define Player_actor_BGcheck_Demo_wade func_808D6FE0_jp
#define Player_actor_ObjCheck_Release_creature func_808D74CC_jp
#define Player_actor_BGcheck_Release_creature func_808D74EC_jp
#define Player_actor_ObjCheck_Tired func_808D7F24_jp
#define Player_actor_BGcheck_Tired func_808D7F44_jp
#define Player_actor_ObjCheck_Rotate_octagon func_808D8220_jp
#define Player_actor_BGcheck_Rotate_octagon func_808D8240_jp
#define Player_actor_ObjCheck_Throw_money func_808D85B0_jp
#define Player_actor_BGcheck_Throw_money func_808D85D0_jp
#define Player_actor_ObjCheck_Pray func_808D89C4_jp
#define Player_actor_BGcheck_Pray func_808D89E4_jp
#define Player_actor_ObjCheck_Shake_tree func_808D91B8_jp
#define Player_actor_BGcheck_Shake_tree func_808D91D8_jp
#define Player_actor_ObjCheck_Mail_jump func_808D9628_jp
#define Player_actor_BGcheck_Mail_jump func_808D9648_jp
#define Player_actor_ObjCheck_Mail_land func_808D981C_jp
#define Player_actor_BGcheck_Mail_land func_808D983C_jp
#define Player_actor_ObjCheck_Ready_pitfall func_808D9CA4_jp
#define Player_actor_ObjCheck_Fall_pitfall func_808D9FB8_jp
#define Player_actor_ObjCheck_Struggle_pitfall func_808DA3D0_jp
#define Player_actor_ObjCheck_Climbup_pitfall func_808DA7A0_jp
#define Player_actor_ObjCheck_Stung_bee func_808DABD8_jp
#define Player_actor_BGcheck_Stung_bee func_808DABF8_jp
#define Player_actor_ObjCheck_Notice_bee func_808DAF70_jp
#define Player_actor_BGcheck_Notice_bee func_808DAF90_jp
#define Player_actor_ObjCheck_Remove_grass func_808DB508_jp
#define Player_actor_BGcheck_Remove_grass func_808DB528_jp
#define Player_actor_ObjCheck_Shock func_808DB9E0_jp
#define Player_actor_BGcheck_Shock func_808DBA00_jp
#define Player_actor_ObjCheck_Knock_door func_808DBE7C_jp
#define Player_actor_BGcheck_Knock_door func_808DBE9C_jp
#define Player_actor_ObjCheck_Change_cloth func_808DC450_jp
#define Player_actor_ObjCheck_Rotate_umbrella func_808DC9C8_jp
#define Player_actor_BGcheck_Rotate_umbrella func_808DC9E8_jp
#define Player_actor_ObjCheck_Complete_payment func_808DCD5C_jp
#define Player_actor_BGcheck_Complete_payment func_808DCD7C_jp
#define Player_actor_ObjCheck_Fail_emu func_808DD14C_jp
#define Player_actor_BGcheck_Fail_emu func_808DD16C_jp
#define Player_actor_Movement_Demo_geton_train func_808D65C4_jp
#define Player_actor_Movement_Demo_getoff_train func_808D6A24_jp
#define Player_actor_Movement_Rotate_octagon func_808D81B4_jp
#define Player_actor_Movement_Throw_money func_808D8564_jp
#define Player_actor_Movement_Pray func_808D8978_jp
#define Player_actor_Movement_Mail_jump func_808D95DC_jp
#define Player_actor_Movement_Ready_pitfall func_808D9BC0_jp
#define Player_actor_Movement_Fall_pitfall func_808D9F4C_jp
#define Player_actor_Movement_Climbup_pitfall func_808DA710_jp
#define Player_actor_Movement_Notice_bee func_808DAEE0_jp
#define Player_actor_Movement_Knock_door func_808DBDA4_jp
#define Player_actor_settle_main_Demo_geton_train func_808D6524_jp
#define Player_actor_settle_main_Demo_getoff_train func_808D6984_jp
#define Player_actor_settle_main_Rotate_octagon func_808D817C_jp
#define Player_actor_settle_main_Throw_money func_808D850C_jp
#define Player_actor_settle_main_Mail_jump func_808D9584_jp
#define Player_actor_settle_main_Knock_door func_808DBD4C_jp
#define Player_actor_settle_main_Fall_pitfall func_808D9F00_jp
#define Player_actor_settle_main_Climbup_pitfall func_808DA6C4_jp
#define Player_actor_Movement_Demo_geton_train_wait func_808D678C_jp
#define Player_actor_Movement_Struggle_pitfall func_808DA1A8_jp
#define Player_actor_Movement_Remove_grass func_808DB338_jp
#define Player_actor_Movement_Release_creature func_808D7488_jp
#define Player_actor_Movement_Tired func_808D7E00_jp
#define Player_actor_Movement_Mail_land func_808D97D8_jp
#define Player_actor_Movement_Rotate_umbrella func_808DC988_jp
#define Player_actor_Movement_Fail_emu func_808DD108_jp
#define Player_actor_set_eye_pattern_Ready_pitfall func_808D9C84_jp
#define Player_actor_set_eye_pattern_Fall_pitfall func_808D9F98_jp
#define Player_actor_set_eye_pattern_Climbup_pitfall func_808DA780_jp
#define Player_actor_set_tex_anime_Stung_bee func_808DABB8_jp
#define Player_actor_set_eye_pattern_Change_cloth func_808DC430_jp
#define Player_actor_request_proc_index_fromReady_pitfall func_808D9CC4_jp
#define Player_actor_request_proc_index_fromFall_pitfall func_808D9FD8_jp
#define Player_actor_request_proc_index_fromStruggle_pitfall func_808DA3F0_jp
#define Player_actor_request_proc_index_fromClimbup_pitfall func_808DA7C0_jp
#define Player_actor_request_proc_index_fromRemove_grass func_808DB548_jp
#define Player_actor_request_proc_index_fromFail_emu func_808DD2D8_jp
#define Player_actor_request_proc_index_fromNotice_bee func_808DB10C_jp
#define Player_actor_request_proc_index_fromDemo_geton_train func_808D6610_jp
#define Player_actor_request_proc_index_fromDemo_getoff_train func_808D6A70_jp
#define Player_actor_request_proc_index_fromPray func_808D8A04_jp
#define Player_actor_request_main_mail_land_from_submenu func_808D972C_jp
#define Player_actor_Get_PlayerAnimeIndex_fromItemKind_Fall_pitfall func_808D9DC8_jp
#define Player_actor_Get_PlayerAnimeIndex_fromItemKind_Climbup_pitfall func_808DA4EC_jp
#define Player_actor_SearchAnimation_Climbup_pitfall func_808DA75C_jp
#define Player_actor_set_eye_pattern_Struggle_pitfall func_808DA3A0_jp
#define Player_actor_set_eye_pattern_Complete_payment func_808DCD24_jp
#define Player_actor_Movement_Complete_payment func_808DCCD4_jp
#define Player_actor_request_proc_index_fromComplete_payment func_808DCF6C_jp
#define Player_actor_Movement_Shake_tree func_808D8C2C_jp
#define Player_actor_settle_main_Demo_wade func_808D6EDC_jp
#define Player_actor_setup_main_Hide func_808D71AC_jp
#define Player_actor_main_Hide func_808D71CC_jp
#define Player_actor_CulcAnimation_Demo_walk func_808D5DA0_jp
#define Player_actor_SearchAnimation_Demo_walk func_808D5DE4_jp
#define Player_actor_SearchAnimation_Demo_geton_train func_808D657C_jp
#define Player_actor_SearchAnimation_Demo_getoff_train func_808D69DC_jp
#define Player_actor_SetEffect_Tired func_808D7E44_jp
#define Player_actor_SearchAnimation_Tired func_808D7EE4_jp
#define Player_actor_ChangeFGNumber_Remove_grass func_808DB378_jp
#define Player_actor_SearchAnimation_Remove_grass func_808DB4C8_jp
#define Player_actor_SetSound_Throw_money func_808D85F0_jp
#define Player_actor_SetSound_Knock_door func_808DBDF0_jp
#define Player_actor_SearchAnimation_Throw_money func_808D862C_jp
#define Player_actor_SearchAnimation_Knock_door func_808DBE40_jp
#define Player_actor_SetEffect_Ready_pitfall func_808D9C0C_jp
#define Player_actor_SearchAnimation_Ready_pitfall func_808D9C48_jp
#define Player_actor_Set_FeelEffect_Shock func_808DB818_jp
#define Player_actor_SearchAnimation_Shock func_808DB860_jp
#define Player_actor_set_eye_pattern_Shock func_808DB96C_jp
#define Player_actor_SetEffect_Push_snowball func_808DC714_jp
#define Player_actor_SearchAnimation_Push_snowball func_808DC744_jp
#define Player_actor_main_Demo_geton_train func_808D6648_jp
#define Player_actor_main_Demo_getoff_train func_808D6AD4_jp
#define Player_actor_request_proc_index_fromRotate_octagon func_808D8260_jp
#define Player_actor_main_Rotate_octagon func_808D82E8_jp
#define Player_actor_request_proc_index_fromThrow_money func_808D8668_jp
#define Player_actor_main_Throw_money func_808D86B0_jp
#define Player_actor_main_Pray func_808D8A44_jp
#define Player_actor_main_Ready_pitfall func_808D9CEC_jp
#define Player_actor_main_Fall_pitfall func_808DA000_jp
#define Player_actor_main_Climbup_pitfall func_808DA800_jp
#define Player_actor_request_proc_index_fromKnock_door func_808DBEBC_jp
#define Player_actor_main_Knock_door func_808DBF10_jp
#define Player_actor_main_Demo_geton_train_wait func_808D67CC_jp
#define Player_actor_main_Demo_standing_train func_808D6CDC_jp
#define Player_actor_main_Demo_wade func_808D70DC_jp
#define Player_actor_main_Release_creature func_808D787C_jp
#define Player_actor_Movement_Demo_wade func_808D6F20_jp
#define Player_actor_request_proc_index_fromDemo_wade func_808D706C_jp
#define Player_actor_Look_Release_creature func_808D7570_jp
#define Player_actor_request_proc_index_fromRelease_creature func_808D7814_jp
#define Player_actor_Movement_Demo_standing_train func_808D6C54_jp
#define Player_actor_Movement_Demo_walk func_808D5E18_jp
#define Player_actor_request_proc_index_fromDemo_walk func_808D6298_jp
#define Player_actor_main_Demo_walk func_808D6318_jp
#define Player_actor_main_Tired func_808D7F64_jp
#define Player_actor_main_Mail_jump func_808D9668_jp
#define Player_actor_request_proc_index_fromMail_land func_808D985C_jp
#define Player_actor_main_Mail_land func_808D995C_jp
#define Player_actor_ControlAnimationSpeed_Struggle_pitfall func_808DA1C8_jp
#define Player_actor_main_Struggle_pitfall func_808DA418_jp
#define Player_actor_Movement_Stung_bee func_808DA9E4_jp
#define Player_actor_ChangeAnimation_Stung_bee func_808DAA6C_jp
#define Player_actor_SearchAnimation_Stung_bee func_808DAAFC_jp
#define Player_actor_request_proc_index_fromStung_bee func_808DAC18_jp
#define Player_actor_set_eye_pattern_Notice_bee func_808DAF2C_jp
#define Player_actor_MessageControl_Notice_bee func_808DB028_jp
#define Player_actor_main_Stung_bee func_808DAC84_jp
#define Player_actor_main_Notice_bee func_808DB154_jp
#define Player_actor_main_Remove_grass func_808DB588_jp
#define Player_actor_Movement_Shock func_808DB7AC_jp
#define Player_actor_ChangeAnimation_Shock func_808DB89C_jp
#define Player_actor_request_proc_index_fromShock func_808DBA20_jp
#define Player_actor_Movement_Change_cloth func_808DC1E8_jp
#define Player_actor_SearchAnimation_Change_cloth func_808DC3E4_jp
#define Player_actor_request_proc_index_fromChange_cloth func_808DC470_jp
#define Player_actor_request_proc_index_fromPush_snowball func_808DC7A0_jp
#define Player_actor_request_proc_index_fromRotate_umbrella func_808DCA08_jp
#define Player_actor_MessageControl_Complete_payment func_808DCE40_jp
#define Player_actor_MessageControl_Fail_emu func_808DD1F8_jp
#define Player_actor_main_Shock func_808DBAE8_jp
#define Player_actor_main_Change_cloth func_808DC4F8_jp
#define Player_actor_main_Push_snowball func_808DC7E4_jp
#define Player_actor_main_Rotate_umbrella func_808DCB18_jp
#define Player_actor_main_Complete_payment func_808DCFA0_jp
#define Player_actor_main_Fail_emu func_808DD318_jp
#define Player_actor_SetEffect_Shake_tree func_808D8C78_jp
#define Player_actor_SetSound_Shake_tree func_808D90B8_jp
#define Player_actor_Check_BirthBee_Shake_tree func_808D9144_jp
#define Player_actor_request_proc_index_fromShake_tree func_808D91F8_jp
#define Player_actor_SearchAnimation_Shake_tree func_808D90FC_jp
#define Player_actor_main_Shake_tree func_808D9348_jp
#define Player_actor_request_main_pray_all func_808D8748_jp
extern void Player_actor_Movement_Shake_tree(Actor*);
extern void Player_actor_SetEffect_Tired(Actor*, Game*);
extern void Player_actor_ChangeFGNumber_Remove_grass(Actor*, Game*);
extern void Player_actor_SetEffect_Ready_pitfall(Actor*);
extern void Player_actor_Set_FeelEffect_Shock(Actor*);
extern void Player_actor_request_proc_index_fromRotate_octagon(Actor*, Game*, s32);
extern void Player_actor_request_proc_index_fromThrow_money(Actor*, Game*, s32);
extern void Player_actor_request_proc_index_fromKnock_door(Actor*, Game*, s32);
extern void Player_actor_Movement_Demo_wade(Actor*);
extern void Player_actor_request_proc_index_fromDemo_wade(Actor*, Game*);
extern s32 Player_actor_Look_Release_creature(Actor*);
extern void Player_actor_request_proc_index_fromRelease_creature(Actor*, Game*);
extern s32 Player_actor_Movement_Demo_walk(Actor*, f32*);
extern void Player_actor_request_proc_index_fromDemo_walk(Actor*, Game*, s32);
extern void Player_actor_request_proc_index_fromMail_land(Actor*, Game*, s32);
extern s32 Player_actor_ControlAnimationSpeed_Struggle_pitfall(Actor*);
extern void Player_actor_Movement_Stung_bee(Actor*);
extern void Player_actor_ChangeAnimation_Stung_bee(Actor*, Game*, s32);
extern void Player_actor_SearchAnimation_Stung_bee(Actor*, Game*, f32);
extern void Player_actor_request_proc_index_fromStung_bee(Actor*, Game*);
extern void Player_actor_set_eye_pattern_Notice_bee(Actor*, s32);
extern s32 Player_actor_MessageControl_Notice_bee(Actor*);
extern void Player_actor_Movement_Shock(Actor*);
extern void Player_actor_ChangeAnimation_Shock(Actor*, Game*, s32);
extern void Player_actor_request_proc_index_fromShock(Actor*, Game*);
extern void Player_actor_Movement_Change_cloth(Actor*, Game*);
extern void Player_actor_SearchAnimation_Change_cloth(Actor*, Game*, f32);
extern void Player_actor_request_proc_index_fromChange_cloth(Actor*, Game*, s32);
extern void Player_actor_request_proc_index_fromPush_snowball(Actor*, Game*);
extern void Player_actor_request_proc_index_fromRotate_umbrella(Actor*, Game*, s32);
extern s32 Player_actor_MessageControl_Complete_payment(Actor*, s32);
extern s32 Player_actor_MessageControl_Fail_emu(Actor*);
extern void Player_actor_SetEffect_Shake_tree(Actor*, Game*);
extern void Player_actor_SetSound_Shake_tree(Actor*);
extern void Player_actor_Check_BirthBee_Shake_tree(Actor*);
extern void Player_actor_request_proc_index_fromShake_tree(Actor*, Game*, s32);
extern s32 Player_actor_request_main_pray_all(Game*, const xyz_t*, s16, s32);
s32 Player_actor_request_main_demo_geton_train_wait_all(Game* game, s32 priority);
s32 Player_actor_request_main_demo_standing_train_all(Game* game, s32 priority);
s32 Player_actor_request_main_hide(Game* game, s32 priority);
s32 Player_actor_request_main_tired_all(Game* game, s32 priority);
s32 Player_actor_request_main_mail_land_all(Game* game, s32 priority);
s32 Player_actor_request_main_fall_pitfall_all(Game* game, s32 priority);
s32 Player_actor_request_main_struggle_pitfall_all(Game* game, s32 priority);
s32 Player_actor_request_main_climbup_pitfall_all(Game* game, s32 priority);
s32 Player_actor_request_main_notice_bee_all(Game* game, s32 priority);
s32 Player_actor_request_main_rotate_umbrella_all(Game* game, s32 priority);
s32 Player_actor_request_main_complete_payment(Game* game, s32 priority);
s32 Player_actor_request_main_fail_emu(Game* game, s32 priority);
s32 Player_actor_CulcAnimation_Demo_geton_train(Actor* actor, f32* frame);
s32 Player_actor_CulcAnimation_Demo_getoff_train(Actor* actor, f32* frame);
void Player_actor_CulcAnimation_Tired(Actor* actor, f32* frame);
s32 Player_actor_CulcAnimation_Rotate_octagon(Actor* actor, f32* frame);
s32 Player_actor_CulcAnimation_Throw_money(Actor* actor, f32* frame);
s32 Player_actor_CulcAnimation_Pray(Actor* actor, f32* frame);
s32 Player_actor_CulcAnimation_Shake_tree(Actor* actor, f32* frame);
s32 Player_actor_CulcAnimation_Ready_pitfall(Actor* actor, f32* frame);
s32 Player_actor_CulcAnimation_Fall_pitfall(Actor* actor, f32* frame);
s32 Player_actor_CulcAnimation_Climbup_pitfall(Actor* actor, f32* frame);
s32 Player_actor_CulcAnimation_Stung_bee(Actor* actor, f32* frame);
s32 Player_actor_CulcAnimation_Notice_bee(Actor* actor, f32* frame);
s32 Player_actor_CulcAnimation_Remove_grass(Actor* actor, f32* frame);
s32 Player_actor_CulcAnimation_Shock(Actor* actor, f32* frame);
s32 Player_actor_CulcAnimation_Knock_door(Actor* actor, f32* frame);
s32 Player_actor_CulcAnimation_Change_cloth(Actor* actor, f32* frame);
s32 Player_actor_CulcAnimation_Push_snowball(Actor* actor, f32* frame);
s32 Player_actor_CulcAnimation_Rotate_umbrella(Actor* actor, f32* frame);
s32 Player_actor_CulcAnimation_Complete_payment(Actor* actor, f32* frame);
void Player_actor_CulcAnimation_Demo_geton_train_wait(Actor* actor);
void Player_actor_CulcAnimation_Demo_standing_train(Actor* actor);
void Player_actor_CulcAnimation_Demo_wade(Actor* actor);
void Player_actor_CulcAnimation_Release_creature(Actor* actor);
s32 Player_actor_CulcAnimation_Mail_jump(Actor* actor);
s32 Player_actor_CulcAnimation_Mail_land(Actor* actor);
s32 Player_actor_CulcAnimation_Struggle_pitfall(Actor* actor);
s32 Player_actor_CulcAnimation_Fail_emu(Actor* actor);
void Player_actor_ObjCheck_Demo_walk(Actor* actor, Game* game);
void Player_actor_BGcheck_Demo_walk(Actor* actor);
void Player_actor_ObjCheck_Demo_wade(Actor* actor, Game* game);
void Player_actor_BGcheck_Demo_wade(Actor* actor);
void Player_actor_ObjCheck_Release_creature(Actor* actor, Game* game);
void Player_actor_BGcheck_Release_creature(Actor* actor);
void Player_actor_ObjCheck_Tired(Actor* actor, Game* game);
void Player_actor_BGcheck_Tired(Actor* actor);
void Player_actor_ObjCheck_Rotate_octagon(Actor* actor, Game* game);
void Player_actor_BGcheck_Rotate_octagon(Actor* actor);
void Player_actor_ObjCheck_Throw_money(Actor* actor, Game* game);
void Player_actor_BGcheck_Throw_money(Actor* actor);
void Player_actor_ObjCheck_Pray(Actor* actor, Game* game);
void Player_actor_BGcheck_Pray(Actor* actor);
void Player_actor_ObjCheck_Shake_tree(Actor* actor, Game* game);
void Player_actor_BGcheck_Shake_tree(Actor* actor);
void Player_actor_ObjCheck_Mail_jump(Actor* actor, Game* game);
void Player_actor_BGcheck_Mail_jump(Actor* actor);
void Player_actor_ObjCheck_Mail_land(Actor* actor, Game* game);
void Player_actor_BGcheck_Mail_land(Actor* actor);
void Player_actor_ObjCheck_Ready_pitfall(Actor* actor, Game* game);
void Player_actor_ObjCheck_Fall_pitfall(Actor* actor, Game* game);
void Player_actor_ObjCheck_Struggle_pitfall(Actor* actor, Game* game);
void Player_actor_ObjCheck_Climbup_pitfall(Actor* actor, Game* game);
void Player_actor_ObjCheck_Stung_bee(Actor* actor, Game* game);
void Player_actor_BGcheck_Stung_bee(Actor* actor);
void Player_actor_ObjCheck_Notice_bee(Actor* actor, Game* game);
void Player_actor_BGcheck_Notice_bee(Actor* actor);
void Player_actor_ObjCheck_Remove_grass(Actor* actor, Game* game);
void Player_actor_BGcheck_Remove_grass(Actor* actor);
void Player_actor_ObjCheck_Shock(Actor* actor, Game* game);
void Player_actor_BGcheck_Shock(Actor* actor);
void Player_actor_ObjCheck_Knock_door(Actor* actor, Game* game);
void Player_actor_BGcheck_Knock_door(Actor* actor);
void Player_actor_ObjCheck_Change_cloth(Actor* actor, Game* game);
void Player_actor_ObjCheck_Rotate_umbrella(Actor* actor, Game* game);
void Player_actor_BGcheck_Rotate_umbrella(Actor* actor);
void Player_actor_ObjCheck_Complete_payment(Actor* actor, Game* game);
void Player_actor_BGcheck_Complete_payment(Actor* actor);
void Player_actor_ObjCheck_Fail_emu(Actor* actor, Game* game);
void Player_actor_BGcheck_Fail_emu(Actor* actor);
void Player_actor_Movement_Demo_geton_train(Actor* actor);
void Player_actor_Movement_Demo_getoff_train(Actor* actor);
void Player_actor_Movement_Rotate_octagon(Actor* actor);
void Player_actor_Movement_Throw_money(Actor* actor);
void Player_actor_Movement_Pray(Actor* actor);
void Player_actor_Movement_Mail_jump(Actor* actor);
void Player_actor_Movement_Ready_pitfall(Actor* actor);
void Player_actor_Movement_Fall_pitfall(Actor* actor);
void Player_actor_Movement_Climbup_pitfall(Actor* actor);
void Player_actor_Movement_Notice_bee(Actor* actor);
void Player_actor_Movement_Knock_door(Actor* actor);
void Player_actor_settle_main_Demo_geton_train(Actor* actor, Game* game);
void Player_actor_settle_main_Demo_getoff_train(Actor* actor, Game* game);
void Player_actor_settle_main_Rotate_octagon(Actor* actor, Game* game);
void Player_actor_settle_main_Throw_money(Actor* actor, Game* game);
void Player_actor_settle_main_Mail_jump(Actor* actor, Game* game);
void Player_actor_settle_main_Knock_door(Actor* actor, Game* game);
void Player_actor_settle_main_Fall_pitfall(Actor* actor, Game* game);
void Player_actor_settle_main_Climbup_pitfall(Actor* actor, Game* game);
void Player_actor_Movement_Demo_geton_train_wait(Actor* actor);
void Player_actor_Movement_Struggle_pitfall(Actor* actor);
void Player_actor_Movement_Remove_grass(Actor* actor);
void Player_actor_Movement_Release_creature(Actor* actor);
void Player_actor_Movement_Tired(Actor* actor);
void Player_actor_Movement_Mail_land(Actor* actor);
void Player_actor_Movement_Rotate_umbrella(Actor* actor);
void Player_actor_Movement_Fail_emu(Actor* actor);
void Player_actor_set_eye_pattern_Ready_pitfall(Actor* actor);
void Player_actor_set_eye_pattern_Fall_pitfall(Actor* actor);
void Player_actor_set_eye_pattern_Climbup_pitfall(Actor* actor);
void Player_actor_set_tex_anime_Stung_bee(Actor* actor);
void Player_actor_set_eye_pattern_Change_cloth(Actor* actor);
void Player_actor_request_proc_index_fromReady_pitfall(Game* game, s32 end);
void Player_actor_request_proc_index_fromFall_pitfall(Game* game, s32 end);
void Player_actor_request_proc_index_fromStruggle_pitfall(Game* game, s32 end);
void Player_actor_request_proc_index_fromClimbup_pitfall(Actor* actor, Game* game, s32 end);
void Player_actor_request_proc_index_fromRemove_grass(Actor* actor, Game* game, s32 end);
void Player_actor_request_proc_index_fromFail_emu(Actor* actor, Game* game, s32 end);
void Player_actor_request_proc_index_fromNotice_bee(Actor* actor, Game* game, s32 end, s32 messageEnd);
void Player_actor_request_proc_index_fromDemo_geton_train(Actor* actor, Game* game, s32 end);
void Player_actor_request_proc_index_fromDemo_getoff_train(Actor* actor, Game* game, s32 end);
void Player_actor_request_proc_index_fromPray(Actor* actor, Game* game, s32 end);
void Player_actor_request_main_mail_land_from_submenu(Actor* actor, Game* game);
s32 Player_actor_Get_PlayerAnimeIndex_fromItemKind_Fall_pitfall(s32 kind);
s32 Player_actor_Get_PlayerAnimeIndex_fromItemKind_Climbup_pitfall(s32 kind);
void Player_actor_SearchAnimation_Climbup_pitfall(Actor* actor);
void Player_actor_set_eye_pattern_Struggle_pitfall(Actor* actor);
void Player_actor_set_eye_pattern_Complete_payment(Actor* actor, s32 end);
void Player_actor_Movement_Complete_payment(Actor* actor);
void Player_actor_request_proc_index_fromComplete_payment(Game* game, s32 end);
void Player_actor_settle_main_Demo_wade(Actor* actor, Game* game);
void Player_actor_setup_main_Hide(Actor* actor, Game* game);
void Player_actor_main_Hide(Actor* actor, Game* game);
void Player_actor_CulcAnimation_Demo_walk(Actor* actor, f32 speed, f32* frame);
void Player_actor_SearchAnimation_Demo_walk(Actor* actor, Game* game, f32 frame);
void Player_actor_SearchAnimation_Demo_geton_train(Actor* actor, Game* game, f32 frame);
void Player_actor_SearchAnimation_Demo_getoff_train(Actor* actor, Game* game, f32 frame);
void Player_actor_SearchAnimation_Tired(Actor* actor, Game* game, f32 frame);
void Player_actor_SearchAnimation_Remove_grass(Actor* actor, Game* game, f32 frame);
void Player_actor_SetSound_Throw_money(Actor* actor);
void Player_actor_SetSound_Knock_door(Actor* actor);
void Player_actor_SearchAnimation_Throw_money(Actor* actor, f32 frame);
void Player_actor_SearchAnimation_Knock_door(Actor* actor, f32 frame);
void Player_actor_SearchAnimation_Ready_pitfall(Actor* actor, f32 frame);
void Player_actor_SearchAnimation_Shock(Actor* actor, f32 frame);
void Player_actor_set_eye_pattern_Shock(Actor* actor);
void Player_actor_SetEffect_Push_snowball(Actor* actor, Game* game, f32 leftFrame, f32 rightFrame);
void Player_actor_SearchAnimation_Push_snowball(Actor* actor, Game* game, f32 frame);
void Player_actor_main_Demo_geton_train(Actor* actor, Game* game);
void Player_actor_main_Demo_getoff_train(Actor* actor, Game* game);
void Player_actor_main_Rotate_octagon(Actor* actor, Game* game);
void Player_actor_main_Throw_money(Actor* actor, Game* game);
void Player_actor_main_Pray(Actor* actor, Game* game);
void Player_actor_main_Ready_pitfall(Actor* actor, Game* game);
void Player_actor_main_Fall_pitfall(Actor* actor, Game* game);
void Player_actor_main_Climbup_pitfall(Actor* actor, Game* game);
void Player_actor_main_Knock_door(Actor* actor, Game* game);
void Player_actor_main_Demo_geton_train_wait(Actor* actor, Game* game);
void Player_actor_main_Demo_standing_train(Actor* actor, Game* game);
void Player_actor_main_Demo_wade(Actor* actor, Game* game);
void Player_actor_main_Release_creature(Actor* actor, Game* game);
void Player_actor_Movement_Demo_standing_train(Actor* actor);
void Player_actor_main_Demo_walk(Actor* actor, Game* game);
void Player_actor_main_Tired(Actor* actor, Game* game);
void Player_actor_main_Mail_jump(Actor* actor, Game* game);
void Player_actor_main_Mail_land(Actor* actor, Game* game);
void Player_actor_main_Struggle_pitfall(Actor* actor, Game* game);
void Player_actor_main_Stung_bee(Actor* actor, Game* game);
void Player_actor_main_Notice_bee(Actor* actor, Game* game);
void Player_actor_main_Remove_grass(Actor* actor, Game* game);
void Player_actor_main_Shock(Actor* actor, Game* game);
void Player_actor_main_Change_cloth(Actor* actor, Game* game);
void Player_actor_main_Push_snowball(Actor* actor, Game* game);
void Player_actor_main_Rotate_umbrella(Actor* actor, Game* game);
void Player_actor_main_Complete_payment(Actor* actor, Game* game);
void Player_actor_main_Fail_emu(Actor* actor, Game* game);
void Player_actor_SearchAnimation_Shake_tree(Actor* actor, Game* game, f32 frame);
void Player_actor_main_Shake_tree(Actor* actor, Game* game);
void Player_actor_request_proc_index_fromThrow_money(Actor* actor, Game* game, s32 end);

s32 Player_actor_request_main_demo_walk_all(Game* game, f32 goalX, f32 goalZ, f32 speed,
                     s32 waitFlag, s32 priority) {
    if (func_808B8874_jp(game, 74, priority)) {
        PlayerRequestView* player =
            (PlayerRequestView*)get_player_actor_withoutCheck((Game_Play*)game);

        player->request.demoWalk.goalX = goalX;
        player->request.demoWalk.goalZ = goalZ;
        player->request.demoWalk.speed = speed;
        player->request.demoWalk.waitFlag = waitFlag;
        func_808B3334_jp((Game_Play*)game, 74, priority);
        return TRUE;
    }
    return FALSE;
}

/* GameCube Player_actor_setup_main_Demo_walk; native animation rates. */
void func_808D5C9C_jp(Actor* actor, Game* game) {
    Player* player = (Player*)actor;
        PlayerRequestView* requestPlayer = (PlayerRequestView*)player;
    s32 anim0Index = 1;
    s32 anim1Index;
    s32 partTableIndex;
    PlayerDemoWalkRequest* request = &requestPlayer->request.demoWalk;
    Actor* base = &player->actor;
    func_800B35E4_jp(request->goalX, request->goalZ, request->speed);
    func_800B36E0_jp(request->waitFlag);
    func_800B3730_jp(FALSE);
    if (func_800B370C_jp() == FALSE) {
        xyz_t demoPos;
        f32 dist;
        Player_actor_Get_DemoPosition(&demoPos);
        dist = func_800DADE8_jp(demoPos.x, demoPos.z, base->world.pos.x, base->world.pos.z);
        if (dist < 100.0f) {
            anim0Index = 0;
        }
    }
    func_808B846C_jp(actor, anim0Index, -5.0f, &anim1Index, &partTableIndex);
    func_808B4924_jp(actor, game, anim0Index, anim1Index, 1.0f, 1.0f, 1.0, -5.0f, partTableIndex);
    func_808B3BD0_jp(player, (Game_Play*)game);
}

void Player_actor_CulcAnimation_Demo_walk(
    Actor* actor, f32 speed, f32* frame) {
    Player* player = (Player*)actor;
    s32 animIndex = player->unk_0DAC;

    if (animIndex != 0) {
        Player_actor_CulcAnimation_Walk(actor, speed, frame);
    } else {
        f32 dummy;

        func_808B488C_jp(actor, &dummy);
    }
}

void Player_actor_SearchAnimation_Demo_walk(
    Actor* actor, Game* game, f32 frame) {
    Player* player = (Player*)actor;

    s32 animIndex = player->unk_0DAC;

    if (animIndex != 0) {
        Player_actor_SearchAnimation_Walk(actor, game, frame);
    }
}

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/actors/player_actor/m_player/func_808D5E18_jp.s")

void Player_actor_ObjCheck_Demo_walk(Actor* actor, Game* game) {
    func_808B4DAC_jp(actor, game);
}

void Player_actor_BGcheck_Demo_walk(Actor* actor) {
    Player_actor_BGcheck_common_type1(actor);
}

void func_808D6298_jp(Actor* actor, Game* game, s32 end) {
    if (end) {
        func_800B3730_jp(TRUE);

        if (func_800B370C_jp() == FALSE) {
            if (Player_actor_request_main_demo_wait_all(
                    game, FALSE, 0, 19)) {
                if (Player_actor_Get_DemoOrder() == 1) {
                    Player_actor_Set_DemoOrder(0);
                }
            }
        }
    } else {
        func_808B81B4_jp(actor);
    }
}


void Player_actor_main_Demo_walk(Actor* actor, Game* game) {
    f32 speed;
    f32 frame;
    s32 end;
    end = Player_actor_Movement_Demo_walk(actor, &speed);
    Player_actor_Reinput_force_position_angle(actor, game);
    Player_actor_CulcAnimation_Demo_walk(actor, speed, &frame);
    Player_actor_SearchAnimation_Demo_walk(actor, game, frame);
    Player_actor_set_lean_angle(actor);
    func_808B36F4_jp(actor);
    Player_actor_ObjCheck_Demo_walk(actor, game);
    Player_actor_BGcheck_Demo_walk(actor);
    func_808BF410_jp(actor, game);
    Player_actor_request_proc_index_fromDemo_walk(actor, game, end);
}

s32 Player_actor_request_main_demo_geton_train(Game* game, const xyz_t* pos, s16 angle, s32 priority) {
    if (func_808B8874_jp(game, 75, priority)) {
        PlayerRequestView* player = (PlayerRequestView*)get_player_actor_withoutCheck((Game_Play*)game);
        player->request.train.pos = *pos;
        player->request.train.angle = angle;
        func_808B3334_jp((Game_Play*)game, 75, priority);
        return TRUE;
    }
    return FALSE;
}

void Player_actor_setup_main_Demo_geton_train(Actor* actor, Game* game) {
    Player* player = (Player*)actor;
    SkeletonInfoR* keyf = &player->skeletonInfo0;
    PlayerTrainRequest* request =
        &((PlayerRequestView*)actor)->request.train;

    actor->world.rot.y = request->angle;

    cKF_SkeletonInfo_R_Animation_Set_base_shape_trs(
        keyf, 0.0f, 1000.0f, 0.0f, 0, 0, 0x4000);

    cKF_SkeletonInfo_R_AnimationMove_ct_base(
        &actor->world.pos, &request->pos,
        actor->shape.rot.y, request->angle,
        5.0f, keyf, 7);

    func_808B4A44_jp(actor, game, 0x2A, 0x2A,
                     1.0f, 1.0f, 1.0, -5.0f, 0, 0);

    func_808B3BD0_jp(player, (Game_Play*)game);
}

void Player_actor_settle_main_Demo_geton_train(Actor* actor, Game* game) {
    Player* player = (Player*)actor;
    cKF_SkeletonInfo_R_AnimationMove_dt(&player->skeletonInfo0);
    actor->world.rot.y = actor->shape.rot.y;
}

s32 Player_actor_CulcAnimation_Demo_geton_train(Actor* actor, f32* frame) {
    return func_808B488C_jp(actor, frame);
}

void Player_actor_SearchAnimation_Demo_geton_train(Actor* actor, Game* game, f32 frame) {
    if (!func_808B5698_jp(actor, frame)) {
        func_808B95EC_jp(actor, game, TRUE, 0x204);
    }
}

void Player_actor_Movement_Demo_geton_train(Actor* actor) {
    Player* player = (Player*)actor;
    cKF_SkeletonInfo_R_AnimationMove_base(&actor->world.pos, &actor->shape.rot.y, &actor->scale,
                                         actor->world.rot.y, &player->skeletonInfo0);
    func_808B3D28_jp(actor, FALSE);
}

void Player_actor_request_proc_index_fromDemo_geton_train(Actor* actor, Game* game, s32 end) {
    if (end) {
        func_808B3648_jp(actor);
        Player_actor_request_main_demo_geton_train_wait_all(game, 19);
    }
}

void Player_actor_main_Demo_geton_train(Actor* actor, Game* game) {
    f32 frame;
    s32 end;
    end = Player_actor_CulcAnimation_Demo_geton_train(actor, &frame);
    Player_actor_Movement_Demo_geton_train(actor);
    Player_actor_Reinput_force_position_angle(actor, game);
    Player_actor_SearchAnimation_Demo_geton_train(actor, game, frame);
    Player_actor_recover_lean_angle(actor);
    func_808B36F4_jp(actor);
    func_808BF410_jp(actor, game);
    Player_actor_request_proc_index_fromDemo_geton_train(actor, game, end);
}

s32 Player_actor_request_main_demo_geton_train_wait_all(Game* game, s32 priority) {
    if (func_808B8874_jp(game, 76, priority)) {
        func_808B3334_jp((Game_Play*)game, 76, priority);
        return TRUE;
    }
    return FALSE;
}

void Player_actor_setup_main_Demo_geton_train_wait(Actor* actor, Game* game) {
    func_808B4924_jp(actor, game, 0x4C, 0x4C,
                     1.0f, 1.0f, 1.0, -5.0f, 0);
    func_808B3BD0_jp((Player*)actor, (Game_Play*)game);
}

void Player_actor_Movement_Demo_geton_train_wait(Actor* actor) {
    func_808B3D28_jp(actor, FALSE);
}

void Player_actor_CulcAnimation_Demo_geton_train_wait(Actor* actor) {
    f32 frame;
    func_808B488C_jp(actor, &frame);
}

void Player_actor_main_Demo_geton_train_wait(Actor* actor, Game* game) {
    Player_actor_Movement_Demo_geton_train_wait(actor);
    Player_actor_Reinput_force_position_angle(actor, game);
    Player_actor_CulcAnimation_Demo_geton_train_wait(actor);
    Player_actor_recover_lean_angle(actor);
    func_808B36F4_jp(actor);
}

s32 Player_actor_request_main_demo_getoff_train(Game* game, const xyz_t* pos, s16 angle, s32 priority) {
    if (func_808B8874_jp(game, 77, priority)) {
        PlayerRequestView* player = (PlayerRequestView*)get_player_actor_withoutCheck((Game_Play*)game);
        player->request.train.pos = *pos;
        player->request.train.angle = angle;
        func_808B3334_jp((Game_Play*)game, 77, priority);
        return TRUE;
    }
    return FALSE;
}

void Player_actor_setup_main_Demo_getoff_train(Actor* actor, Game* game) {
    Player* player = (Player*)actor;
    SkeletonInfoR* keyf = &player->skeletonInfo0;
    PlayerTrainRequest* request =
        &((PlayerRequestView*)actor)->request.train;

    actor->world.rot.y = request->angle;

    cKF_SkeletonInfo_R_Animation_Set_base_shape_trs(
        keyf, 0.0f, 1000.0f, 0.0f, 0, 0, 0x4000);

    cKF_SkeletonInfo_R_AnimationMove_ct_base(
        &actor->world.pos, &request->pos,
        actor->shape.rot.y, request->angle,
        5.0f, keyf, 7);

    func_808B4A44_jp(actor, game, 0x32, 0x32,
                     1.0f, 1.0f, 1.0, -5.0f, 0, 0);

    func_808B3BD0_jp(player, (Game_Play*)game);
}

void Player_actor_settle_main_Demo_getoff_train(Actor* actor, Game* game) {
    Player* player = (Player*)actor;
    cKF_SkeletonInfo_R_AnimationMove_dt(&player->skeletonInfo0);
    actor->world.rot.y = actor->shape.rot.y;
}

s32 Player_actor_CulcAnimation_Demo_getoff_train(Actor* actor, f32* frame) {
    return func_808B488C_jp(actor, frame);
}

void Player_actor_SearchAnimation_Demo_getoff_train(Actor* actor, Game* game, f32 frame) {
    if (!func_808B5698_jp(actor, frame)) {
        func_808B9594_jp(actor, game, TRUE, FALSE);
    }
}

void Player_actor_Movement_Demo_getoff_train(Actor* actor) {
    Player* player = (Player*)actor;
    cKF_SkeletonInfo_R_AnimationMove_base(&actor->world.pos, &actor->shape.rot.y, &actor->scale,
                                         actor->world.rot.y, &player->skeletonInfo0);
    func_808B3D28_jp(actor, FALSE);
}

void Player_actor_request_proc_index_fromDemo_getoff_train(Actor* actor, Game* game, s32 end) {
    if (end) {
        func_808B3648_jp(actor);
        if (Player_actor_request_main_demo_wait_all(game, FALSE, 0, 19)) {
            if (Player_actor_Get_DemoOrder() == 3) {
                Player_actor_Set_DemoOrder(0);
            }
        }
    }
}

void Player_actor_main_Demo_getoff_train(Actor* actor, Game* game) {
    f32 frame;
    s32 end;
    end = Player_actor_CulcAnimation_Demo_getoff_train(actor, &frame);
    Player_actor_Movement_Demo_getoff_train(actor);
    Player_actor_Reinput_force_position_angle(actor, game);
    Player_actor_SearchAnimation_Demo_getoff_train(actor, game, frame);
    Player_actor_recover_lean_angle(actor);
    func_808B36F4_jp(actor);
    func_808BF410_jp(actor, game);
    Player_actor_request_proc_index_fromDemo_getoff_train(actor, game, end);
}

s32 Player_actor_request_main_demo_standing_train_all(Game* game, s32 priority) {
    if (func_808B8874_jp(game, 78, priority)) {
        func_808B3334_jp((Game_Play*)game, 78, priority);
        return TRUE;
    }
    return FALSE;
}

#define Player_actor_setup_main_Demo_standing_train func_808D6BAC_jp

void Player_actor_setup_main_Demo_standing_train(Actor* actor, Game* game) {
    s32 animIndex;
    s32 partTableIndex;

    func_808B846C_jp(actor, 0, -5.0f, &animIndex, &partTableIndex);
    func_808B4924_jp(actor, game, 0, animIndex, 1.0f, 1.0f, 1.0, -5.0f, partTableIndex);
    func_808B3BD0_jp((Player*)actor, (Game_Play*)game);
}

void Player_actor_CulcAnimation_Demo_standing_train(Actor* actor) {
    f32 frame;
    func_808B488C_jp(actor, &frame);
}

void Player_actor_Movement_Demo_standing_train(Actor* actor) {
    if (Player_actor_Get_DemoChangeAngleY()) {
        s16 target = Player_actor_Get_DemoAngleY();

        add_calc_short_angle2(
            &actor->world.rot.y, target, 0.5f, 5000, 100);
        actor->shape.rot.y = actor->world.rot.y;

        if (target == actor->world.rot.y) {
            Player_actor_Set_DemoChangeAngleY(FALSE);
        }
    }

    func_808B3D28_jp(actor, FALSE);
}

void Player_actor_main_Demo_standing_train(Actor* actor, Game* game) {
    Player_actor_Movement_Demo_standing_train(actor);
    Player_actor_Reinput_force_position_angle(actor, game);
    Player_actor_CulcAnimation_Demo_standing_train(actor);
    Player_actor_recover_lean_angle(actor);
    func_808B36F4_jp(actor);
    func_808BF410_jp(actor, game);
}

#define Player_actor_request_main_demo_wade_all func_808D6D3C_jp

s32 Player_actor_request_main_demo_wade_all(Game* game, s32 direction, s32 priority) {
    if (func_808B8874_jp(game, 79, priority)) {
        PlayerRequestView* player = (PlayerRequestView*)get_player_actor_withoutCheck((Game_Play*)game);
        player->request.demoWadeDirection = direction;
        func_808B3334_jp((Game_Play*)game, 79, priority);
        return TRUE;
    }
    return FALSE;
}

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/actors/player_actor/m_player/func_808D6DA4_jp.s")

void Player_actor_settle_main_Demo_wade(Actor* actor, Game* game) {
    mDemo_End(actor);
}

void Player_actor_CulcAnimation_Demo_wade(Actor* actor) {
    f32 frame;
    func_808B488C_jp(actor, &frame);
}


void Player_actor_Movement_Demo_wade(Actor* actor) {
    Player* player = (Player*)actor;
    Player_MainWade* wade = &player->mainIndexData.wade;
    xyz_t* start = &wade->startPos;
    xyz_t* end = &wade->endPos;
    xyz_t* pos = &actor->world.pos;
    f32 percent = get_percent_forAccelBrake(wade->timer, 0.0f, 18.0f, 0.59999996f, 17.4f);
    pos->x = start->x + percent * (end->x - start->x);
    pos->y = start->y + percent * (end->y - start->y);
    pos->z = start->z + percent * (end->z - start->z);
    func_808B3D28_jp(actor, FALSE);
}

void Player_actor_ObjCheck_Demo_wade(Actor* actor, Game* game) {
    func_808B4DAC_jp(actor, game);
}

void Player_actor_BGcheck_Demo_wade(Actor* actor) {
    Player_actor_BGcheck_common_type2(actor);
}

s32 Player_actor_able_request_proc_index_fromDemo_wade_common(Actor* actor) {
    Player* player = (Player*)actor;
    Player_MainWade* state = &player->mainIndexData.wade;

    f32* timer = &state->timer;

    if (*timer > 18.0f) {
        if (func_8008EE6C_jp() == 0) {
            return TRUE;
        }
    } else {
        *timer += 1.0f;
    }

    return FALSE;
}

void func_808D706C_jp(Actor* actor, Game* game) {
    if (Player_actor_able_request_proc_index_fromDemo_wade_common(
            actor)) {
        f32 goalX;
        f32 goalZ;
        f32 speed;

        func_808B3648_jp(actor);
        func_800B3660_jp(&goalX, &goalZ, &speed);

        func_808D5C18_jp(
            game, goalX, goalZ, speed,
            func_800B375C_jp(), 19);
    }
}

void Player_actor_main_Demo_wade(Actor* actor, Game* game) {
    Player_actor_Movement_Demo_wade(actor);
    Player_actor_Reinput_force_position_angle(actor, game);
    Player_actor_CulcAnimation_Demo_wade(actor);
    Player_actor_recover_lean_angle(actor);
    func_808B36F4_jp(actor);
    Player_actor_ObjCheck_Demo_wade(actor, game);
    Player_actor_BGcheck_Demo_wade(actor);
    func_808BF410_jp(actor, game);
    Player_actor_request_proc_index_fromDemo_wade(actor, game);
}

s32 Player_actor_request_main_hide(Game* game, s32 priority) {
    if (func_808B8874_jp(game, 80, priority)) {
        func_808B3334_jp((Game_Play*)game, 80, priority);
        return TRUE;
    }
    return FALSE;
}

void Player_actor_setup_main_Hide(Actor* actor, Game* game) {
    func_808B3BD0_jp((Player*)actor, (Game_Play*)game);
}

void Player_actor_main_Hide(Actor* actor, Game* game) {
    Player_actor_Reinput_force_position_angle(actor, game);
    Player_actor_recover_lean_angle(actor);
}

s32 Player_actor_request_main_release_creature_all(Game* game, s32 type, const void* data,
                     Actor* actor, s32 priority) {
    if (func_808B8874_jp(game, 81, priority)) {
        PlayerRequestView* player =
            (PlayerRequestView*)get_player_actor_withoutCheck((Game_Play*)game);
        PlayerCreatureRequest* request = &player->request.creature;

        func_808B3334_jp((Game_Play*)game, 81, priority);
        request->type = type;
        request->data = *(const PlayerReleaseInsectRequest*)data;
        request->actor = actor;
        return TRUE;
    }
    return FALSE;
}

void Player_actor_request_main_release_creature_from_submenu(Actor* actor, Game* game) {
    PlayerSubmenuRequest* request = func_800B1F74_jp();

    func_808D71F8_jp(game, request->data.release.type,
                     &request->data.releaseInsect.insect,
                     NULL, 31);
}

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/actors/player_actor/m_player/func_808D72E0_jp.s")

void Player_actor_settle_main_Release_creature(Actor* actor, Game* game) {
    PlayerDrawWashView* player = (PlayerDrawWashView*)actor;

    player->headAngle = D_8010F4AC_jp;
}

void Player_actor_Movement_Release_creature(Actor* actor) {
    func_808B3C10_jp(actor, 0.55f);
}

void Player_actor_CulcAnimation_Release_creature(Actor* actor) {
    f32 frame;
    func_808B488C_jp(actor, &frame);
}

void Player_actor_ObjCheck_Release_creature(Actor* actor, Game* game) {
    func_808B4DAC_jp(actor, game);
}

void Player_actor_BGcheck_Release_creature(Actor* actor) {
    Player_actor_BGcheck_common_type1(actor);
}

void Player_actor_add_calc_head_angle(Actor* actor, const s_xyz* targetAngle) {
    PlayerDrawWashView* player = (PlayerDrawWashView*)actor;
    s_xyz* headAngle = &player->headAngle;

    add_calc_short_angle2(&headAngle->x, targetAngle->x,
                          0.5f, 1000, 0);
    add_calc_short_angle2(&headAngle->y, targetAngle->y,
                          0.5f, 1000, 0);
}

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/actors/player_actor/m_player/func_808D7570_jp.s")

void Player_actor_request_proc_index_fromRelease_creature(
    Actor* actor, Game* game) {
    Player* player = (Player*)actor;
    Player_MainReleaseCreature* state =
        (Player_MainReleaseCreature*)&player->mainIndexData;
    f32* timer = &state->timer;

    *timer += 1.0f;

    if (*timer >= 42.0f) {
        func_808B3648_jp(actor);
        func_808C1064_jp(game, -5.0f, 0, 1);
    }
}

void Player_actor_main_Release_creature(Actor* actor, Game* game) {
    Player_actor_Movement_Release_creature(actor);
    Player_actor_Reinput_force_position_angle(actor, game);
    Player_actor_CulcAnimation_Release_creature(actor);
    Player_actor_recover_lean_angle(actor);
    func_808B36F4_jp(actor);
    Player_actor_ObjCheck_Release_creature(actor, game);
    Player_actor_BGcheck_Release_creature(actor);
    Player_actor_Look_Release_creature(actor);
    func_808BF410_jp(actor, game);
    Player_actor_request_proc_index_fromRelease_creature(actor, game);
}

#define Player_actor_request_main_wash_car_all func_808D7904_jp

s32 Player_actor_request_main_wash_car_all(Game* game, const xyz_t* carPosition, const xyz_t* originalPosition,
                                          s16 originalAngle, Actor* parentActor, s32 priority) {
    if (func_808B8874_jp(game, PLAYER_WASH_CAR_STATE, priority)) {
        PlayerDrawWashView* player = (PlayerDrawWashView*)get_player_actor_withoutCheck((Game_Play*)game);
        Player_RequestWashCar* request = &player->requestWashCar;

        func_808B3334_jp((Game_Play*)game, PLAYER_WASH_CAR_STATE, priority);
        request->carPosition = *carPosition;
        request->originalPosition = *originalPosition;
        request->parentActor = parentActor;
        request->originalAngle = originalAngle;
        return TRUE;
    }
    return FALSE;
}

#define Player_actor_setup_main_Wash_car func_808D79BC_jp
void Player_actor_setup_main_Wash_car(Actor* actor, Game* game) {
    PlayerDrawWashView* player = (PlayerDrawWashView*)actor;
    Player_RequestWashCar* request = &player->requestWashCar;
    Player_MainWashCar* state = &player->washCar;

    actor->world.pos = request->carPosition;
    state->returnPosition = request->originalPosition;
    state->returnAngle = request->originalAngle;
    state->controlActor = request->parentActor;
    state->animationIndex = 0;
    state->changeAnimation = 0;
    state->counter = 0;
    state->returnOrder = FALSE;
    state->effectFlag = FALSE;
    actor->shape.rot.y = 0;
    actor->world.rot.y = actor->shape.rot.y;
    func_808B4A44_jp(actor, game, 0x62, 0x62, 1.0f, 1.0f, 0.0f, 0.0f, 0, 0);
    func_808B3BD0_jp((Player*)actor, (Game_Play*)game);
}

#define Player_actor_settle_main_Wash_car func_808D7A7C_jp

void Player_actor_settle_main_Wash_car(Actor* actor, Game* game UNUSED) {
    PlayerDrawWashView* player = (PlayerDrawWashView*)actor;
    Player_MainWashCar* state = &player->washCar;

    actor->world.pos = state->returnPosition;
    actor->world.rot.y = actor->shape.rot.y = state->returnAngle;
    common_data.clip.unk_090->effect_kill_proc(PLAYER_WASH_CAR_EFFECT, 0xFFFF);
}

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/actors/player_actor/m_player/func_808D7ADC_jp.s")

#define Player_actor_SetEffect_Wash_car func_808D7C0C_jp

void Player_actor_SetEffect_Wash_car(Actor* actor, f32 frame) {
    if (func_808B5698_jp(actor, frame) == FALSE) {
        PlayerDrawWashView* player = (PlayerDrawWashView*)actor;
        if (player->washCar.changeAnimation == FALSE) {
            player->washCar.effectFlag = TRUE;
        }
    } else {
        common_data.clip.unk_090->effect_kill_proc(PLAYER_WASH_CAR_EFFECT, 0xFFFF);
    }
}

#define Player_actor_SearchAnimation_Wash_car func_808D7C74_jp
void Player_actor_SearchAnimation_Wash_car(Actor* actor, f32 frame) {
    func_808B5698_jp(actor, frame);
    Player_actor_SetEffect_Wash_car(actor, frame);
}

#define Player_actor_request_proc_index_fromWash_car func_808D7CAC_jp

void Player_actor_request_proc_index_fromWash_car(Actor* actor, Game* game) {
    PlayerDrawWashView* player = (PlayerDrawWashView*)actor;
    s32 returnOrder = player->washCar.returnOrder;
    if (returnOrder) {
        func_808B3648_jp(actor);
        Player_actor_request_main_tired_all(game, 19);
    }
}

void Player_actor_main_Wash_car(Actor* actor, Game* game) {
    f32 frame;

    func_808D7ADC_jp(actor, game, &frame);
    Player_actor_SearchAnimation_Wash_car(actor, frame);
    Player_actor_request_proc_index_fromWash_car(actor, game);
}

s32 Player_actor_request_main_tired_all(Game* game, s32 priority) {
    if (func_808B8874_jp(game, 83, priority)) {
        func_808B3334_jp((Game_Play*)game, 83, priority);
        return TRUE;
    }
    return FALSE;
}

void Player_actor_setup_main_Tired(Actor* actor, Game* game) {
    func_808B4924_jp(actor, game, 0x61, 0x61,
                     1.0f, 1.0f, 1.0, 0.0f, 0);
    Player_actor_set_eye_pattern((Player*)actor, 4);
    Player_actor_set_mouth_pattern((Player*)actor, 4);
    func_808B3BD0_jp((Player*)actor, (Game_Play*)game);
}

void Player_actor_Movement_Tired(Actor* actor) {
    func_808B3C10_jp(actor, 0.55f);
}

void Player_actor_CulcAnimation_Tired(Actor* actor, f32* frame) {
    func_808B488C_jp(actor, frame);
}

void Player_actor_SetEffect_Tired(Actor* actor, Game* game) {
    Player* player = (Player*)actor;

    if (func_808B5844_jp(&player->skeletonInfo0.frameControl, 10.0f)) {
        Player_actor_sound_araiiki(actor);
        common_data.clip.unk_090->unk_00(
            1, ((PlayerDrawWashView*)actor)->feelPosition,
            2, actor->shape.rot.y, game, 0xFFFF, 0, 0);
    }
}

void Player_actor_SearchAnimation_Tired(Actor* actor, Game* game, f32 frame) {
    if (!func_808B5698_jp(actor, frame)) {
        Player_actor_SetEffect_Tired(actor, game);
    }
}

void Player_actor_ObjCheck_Tired(Actor* actor, Game* game) {
    func_808B4DAC_jp(actor, game);
}

void Player_actor_BGcheck_Tired(Actor* actor) {
    Player_actor_BGcheck_common_type1(actor);
}

void Player_actor_main_Tired(Actor* actor, Game* game) {
    f32 frame;
    Player_actor_Movement_Tired(actor);
    Player_actor_Reinput_force_position_angle(actor, game);
    Player_actor_CulcAnimation_Tired(actor, &frame);
    Player_actor_SearchAnimation_Tired(actor, game, frame);
    Player_actor_recover_lean_angle(actor);
    Player_actor_ObjCheck_Tired(actor, game);
    Player_actor_BGcheck_Tired(actor);
    func_808BF410_jp(actor, game);
}

s32 Player_actor_request_main_rotate_octagon_all(Game* game, Actor* talkActor, s32 turnFlag,
                     s32 returnIndex, const xyz_t* pos,
                     s16 angle, s32 priority) {
    if (func_808B8874_jp(game, 84, priority)) {
        PlayerRequestView* player =
            (PlayerRequestView*)get_player_actor_withoutCheck((Game_Play*)game);
        PlayerOctagonRequest* request = &player->request.octagon;

        func_808B3334_jp((Game_Play*)game, 84, priority);
        request->talkActor = talkActor;
        request->turnFlag = turnFlag;
        request->returnIndex = returnIndex;
        request->pos = *pos;
        request->angle = angle;
        return TRUE;
    }
    return FALSE;
}

void Player_actor_setup_main_Rotate_octagon(Actor* actor, Game* game) {
    Player* player = (Player*)actor;
    SkeletonInfoR* keyf = &player->skeletonInfo0;
    PlayerOctagonRequest* request =
        &((PlayerRequestView*)actor)->request.octagon;
    Player_MainReturnTalk* state =
        (Player_MainReturnTalk*)&player->mainIndexData;

    state->talkActor = request->talkActor;
    state->turnFlag = request->turnFlag;
    state->retMainIndex = request->returnIndex;

    cKF_SkeletonInfo_R_Animation_Set_base_shape_trs(
        keyf, 0.0f, 1000.0f, 0.0f, 0, 0, 0x4000);

    cKF_SkeletonInfo_R_AnimationMove_ct_base(
        &actor->world.pos, &request->pos,
        actor->shape.rot.y, request->angle,
        5.0f, keyf, 5);

    func_808B4A44_jp(actor, game, 0x67, 0x67,
                     1.0f, 1.0f, 1.0, -5.0f, 0, 0);

    func_808B3BD0_jp(player, (Game_Play*)game);
}

void Player_actor_settle_main_Rotate_octagon(Actor* actor, Game* game) {
    Player* player = (Player*)actor;
    cKF_SkeletonInfo_R_AnimationMove_dt(&player->skeletonInfo0);
    actor->world.rot.y = actor->shape.rot.y;
}

void Player_actor_Movement_Rotate_octagon(Actor* actor) {
    Player* player = (Player*)actor;
    cKF_SkeletonInfo_R_AnimationMove_base(&actor->world.pos, &actor->shape.rot.y, &actor->scale,
                                         actor->world.rot.y, &player->skeletonInfo0);
    func_808B3D28_jp(actor, FALSE);
}

s32 Player_actor_CulcAnimation_Rotate_octagon(Actor* actor, f32* frame) {
    return func_808B488C_jp(actor, frame);
}

void Player_actor_ObjCheck_Rotate_octagon(Actor* actor, Game* game) {
    func_808B4DAC_jp(actor, game);
}

void Player_actor_BGcheck_Rotate_octagon(Actor* actor) {
    Player_actor_BGcheck_common_type1(actor);
}

void Player_actor_request_proc_index_fromRotate_octagon(
    Actor* actor, Game* game, s32 end) {
    Player* player = (Player*)actor;

    if (end) {
        Player_MainReturnTalk* state =
            (Player_MainReturnTalk*)&player->mainIndexData;
        s32 retMainIndex = state->retMainIndex;

        func_808B3648_jp(actor);

        if (retMainIndex != 64) {
            if (Player_actor_request_main_demo_wait_all(
                    game, FALSE, 0, 19)) {
                return;
            }
        } else {
            Actor* talkActor = state->talkActor;
            s32 turnFlag = state->turnFlag;

            func_808D34C0_jp(
                game, talkActor, turnFlag,
                -5.0f, FALSE, 19);
        }
    }
}

void Player_actor_main_Rotate_octagon(Actor* actor, Game* game) {
    f32 frame;
    s32 end;
    end = Player_actor_CulcAnimation_Rotate_octagon(actor, &frame);
    Player_actor_Movement_Rotate_octagon(actor);
    Player_actor_Reinput_force_position_angle(actor, game);
    Player_actor_recover_lean_angle(actor);
    func_808B36F4_jp(actor);
    Player_actor_ObjCheck_Rotate_octagon(actor, game);
    Player_actor_BGcheck_Rotate_octagon(actor);
    func_808BF410_jp(actor, game);
    Player_actor_request_proc_index_fromRotate_octagon(actor, game, end);
}

s32 Player_actor_request_main_throw_money_all(Game* game, const xyz_t* pos,
                     s16 angle, s32 priority) {
    if (func_808B8874_jp(game, 85, priority)) {
        PlayerRequestView* player =
            (PlayerRequestView*)get_player_actor_withoutCheck((Game_Play*)game);
        PlayerPositionAngleRequest* request = &player->request.throwMoney;

        func_808B3334_jp((Game_Play*)game, 85, priority);
        request->pos = *pos;
        request->angle = angle;
        return TRUE;
    }
    return FALSE;
}

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/actors/player_actor/m_player/func_808D8408_jp.s")

void Player_actor_settle_main_Throw_money(Actor* actor, Game* game) {
    Player* player = (Player*)actor;
    cKF_SkeletonInfo_R_AnimationMove_dt(&player->skeletonInfo0);
    actor->world.rot.y = actor->shape.rot.y;
}

s32 Player_actor_CulcAnimation_Throw_money(Actor* actor, f32* frame) {
    return func_808B488C_jp(actor, frame);
}

void Player_actor_Movement_Throw_money(Actor* actor) {
    Player* player = (Player*)actor;
    cKF_SkeletonInfo_R_AnimationMove_base(&actor->world.pos, &actor->shape.rot.y, &actor->scale,
                                         actor->world.rot.y, &player->skeletonInfo0);
    func_808B3D28_jp(actor, FALSE);
}

void Player_actor_ObjCheck_Throw_money(Actor* actor, Game* game) {
    func_808B4DAC_jp(actor, game);
}

void Player_actor_BGcheck_Throw_money(Actor* actor) {
    Player_actor_BGcheck_common_type1(actor);
}

void Player_actor_SetSound_Throw_money(Actor* actor) {
    Player* player = (Player*)actor;
    if (func_808B5844_jp(&player->skeletonInfo0.frameControl, 41.0f)) {
        Player_actor_sound_knock(actor);
    }
}

void Player_actor_SearchAnimation_Throw_money(Actor* actor, f32 frame) {
    if (!func_808B5698_jp(actor, frame)) {
        Player_actor_SetSound_Throw_money(actor);
    }
}

void Player_actor_request_proc_index_fromThrow_money(Actor* actor, Game* game, s32 end) {
    if (end) {
        func_808B3648_jp(actor);
        Player_actor_request_main_pray_all(game, &actor->world.pos, actor->shape.rot.y, 19);
    }
}

void Player_actor_main_Throw_money(Actor* actor, Game* game) {
    f32 frame;
    s32 end;
    end = Player_actor_CulcAnimation_Throw_money(actor, &frame);
    Player_actor_Movement_Throw_money(actor);
    Player_actor_Reinput_force_position_angle(actor, game);
    Player_actor_SearchAnimation_Throw_money(actor, frame);
    Player_actor_recover_lean_angle(actor);
    func_808B36F4_jp(actor);
    Player_actor_ObjCheck_Throw_money(actor, game);
    Player_actor_BGcheck_Throw_money(actor);
    func_808BF410_jp(actor, game);
    Player_actor_request_proc_index_fromThrow_money(actor, game, end);
}

s32 Player_actor_request_main_pray_all(Game* game, const xyz_t* pos,
                     s16 angle, s32 priority) {
    if (func_808B8874_jp(game, 86, priority)) {
        PlayerRequestView* player =
            (PlayerRequestView*)get_player_actor_withoutCheck((Game_Play*)game);
        PlayerPositionAngleRequest* request = &player->request.pray;

        func_808B3334_jp((Game_Play*)game, 86, priority);
        request->pos = *pos;
        request->angle = angle;
        return TRUE;
    }
    return FALSE;
}

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/actors/player_actor/m_player/func_808D87DC_jp.s")

void Player_actor_settle_main_Pray(Actor* actor, Game* game) {
    Game_Play* play = (Game_Play*)game;
    Player* player = (Player*)actor;
    SkeletonInfoR* skeleton = &player->skeletonInfo0;

    cKF_SkeletonInfo_R_AnimationMove_dt(skeleton);
    actor->world.rot.y = actor->shape.rot.y;

    if (func_80060D58_jp(play, 8)) {
        func_80060564_jp(play, 0);
        Camera2_request_main_normal(play, 0, 9);
    }
}

s32 Player_actor_CulcAnimation_Pray(Actor* actor, f32* frame) {
    return func_808B488C_jp(actor, frame);
}

void Player_actor_Movement_Pray(Actor* actor) {
    Player* player = (Player*)actor;
    cKF_SkeletonInfo_R_AnimationMove_base(&actor->world.pos, &actor->shape.rot.y, &actor->scale,
                                         actor->world.rot.y, &player->skeletonInfo0);
    func_808B3D28_jp(actor, FALSE);
}

void Player_actor_ObjCheck_Pray(Actor* actor, Game* game) {
    func_808B4DAC_jp(actor, game);
}

void Player_actor_BGcheck_Pray(Actor* actor) {
    Player_actor_BGcheck_common_type1(actor);
}

void Player_actor_request_proc_index_fromPray(Actor* actor, Game* game, s32 end) {
    if (end) {
        func_808B3648_jp(actor);
        Player_actor_request_main_demo_wait_all(game, FALSE, 0, 19);
    }
}

void Player_actor_main_Pray(Actor* actor, Game* game) {
    f32 frame;
    s32 end;
    end = Player_actor_CulcAnimation_Pray(actor, &frame);
    Player_actor_Movement_Pray(actor);
    Player_actor_Reinput_force_position_angle(actor, game);
    Player_actor_recover_lean_angle(actor);
    func_808B36F4_jp(actor);
    Player_actor_ObjCheck_Pray(actor, game);
    Player_actor_BGcheck_Pray(actor);
    func_808BF410_jp(actor, game);
    Player_actor_request_proc_index_fromPray(actor, game, end);
}

s32 Player_actor_request_main_shake_tree_all(Game* game, const xyz_t* target, u16 item,
                     s32 utX, s32 utZ, s32 priority) {
    if (func_808B8874_jp(game, 87, priority)) {
        PlayerRequestView* player =
            (PlayerRequestView*)get_player_actor_withoutCheck((Game_Play*)game);

        player->request.shakeTree.target = *target;
        player->request.shakeTree.item = item;
        player->request.shakeTree.utX = utX;
        player->request.shakeTree.utZ = utZ;
        func_808B3334_jp((Game_Play*)game, 87, priority);
        return TRUE;
    }
    return FALSE;
}

void Player_actor_setup_main_Shake_tree(Actor* actor, Game* game) {
    Player* player = (Player*)actor;
    PlayerShakeTreeRequest* req =
        &((PlayerRequestView*)actor)->request.shakeTree;
    Player_MainSwingAxe* state =
        (Player_MainSwingAxe*)&player->mainIndexData;
    s32 animIndex;
    s32 partTableIndex;

    state->axeCommon.target = req->target;
    state->axeCommon.item = req->item;
    state->treeUtX = req->utX;
    state->treeUtZ = req->utZ;
    state->beeFlag = FALSE;
    state->beeAngle = 0;
    state->beeCounter = 0;

    func_808B846C_jp(actor, 0x60, -5.0f,
                     &animIndex, &partTableIndex);
    func_808B4A44_jp(actor, game, 0x60, animIndex,
                     1.0f, 1.0f, 1.0, -5.0f,
                     0, partTableIndex);
    func_808B3BD0_jp(player, (Game_Play*)game);
}

void Player_actor_Movement_Shake_tree(Actor* actor) {
    Player* player = (Player*)actor;
    func_808CA1A8_jp(actor, &player->mainIndexData.shakeTarget);
    actor->world.rot.y = actor->shape.rot.y;
}

s32 Player_actor_CulcAnimation_Shake_tree(Actor* actor, f32* frame) {
    return func_808B488C_jp(actor, frame);
}

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/actors/player_actor/m_player/func_808D8C78_jp.s")

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/actors/player_actor/m_player/func_808D90B8_jp.s")

void Player_actor_SearchAnimation_Shake_tree(Actor* actor, Game* game, f32 frame) {
    if (!func_808B5698_jp(actor, frame)) {
        Player_actor_SetEffect_Shake_tree(actor, game);
        Player_actor_SetSound_Shake_tree(actor);
    }
}

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/actors/player_actor/m_player/func_808D9144_jp.s")

void Player_actor_ObjCheck_Shake_tree(Actor* actor, Game* game) {
    func_808B4DAC_jp(actor, game);
}

void Player_actor_BGcheck_Shake_tree(Actor* actor) {
    Player_actor_BGcheck_common_type1(actor);
}

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/actors/player_actor/m_player/func_808D91F8_jp.s")

void Player_actor_main_Shake_tree(Actor* actor, Game* game) {
    f32 frame;
    s32 end;
    Player_actor_Movement_Shake_tree(actor);
    Player_actor_Reinput_force_position_angle(actor, game);
    end = Player_actor_CulcAnimation_Shake_tree(actor, &frame);
    Player_actor_SearchAnimation_Shake_tree(actor, game, frame);
    Player_actor_Check_BirthBee_Shake_tree(actor);
    Player_actor_recover_lean_angle(actor);
    func_808B3828_jp(actor);
    Player_actor_ObjCheck_Shake_tree(actor, game);
    Player_actor_BGcheck_Shake_tree(actor);
    func_808BF410_jp(actor, game);
    Player_actor_request_proc_index_fromShake_tree(actor, game, end);
}

s32 Player_actor_request_main_mail_jump_all(Game* game, const xyz_t* pos,
                     s16 angle, s32 priority) {
    if (func_808B8874_jp(game, 88, priority)) {
        PlayerRequestView* player =
            (PlayerRequestView*)get_player_actor_withoutCheck((Game_Play*)game);
        PlayerPositionAngleRequest* request = &player->request.mailJump;

        func_808B3334_jp((Game_Play*)game, 88, priority);
        request->pos = *pos;
        request->angle = angle;
        return TRUE;
    }
    return FALSE;
}

void Player_actor_setup_main_Mail_jump(Actor* actor, Game* game) {
    Player* player = (Player*)actor;
    SkeletonInfoR* keyf = &player->skeletonInfo0;
    PlayerPositionAngleRequest* request =
        &((PlayerRequestView*)actor)->request.mailJump;
    s32 animIndex;
    s32 partTableIndex;

    func_808B846C_jp(actor, 0x54, -8.0f,
                     &animIndex, &partTableIndex);

    if (partTableIndex != 0) {
        partTableIndex = 3;
    }

    cKF_SkeletonInfo_R_Animation_Set_base_shape_trs(
        keyf, 0.0f, 1000.0f, 0.0f, 0, 0, 0x4000);

    cKF_SkeletonInfo_R_AnimationMove_ct_base(
        &actor->world.pos, &request->pos,
        actor->shape.rot.y, request->angle,
        8.0f, keyf, 5);

    func_808B4A44_jp(actor, game, 0x54, animIndex,
                     1.0f, 1.0f, 1.0, -8.0f,
                     0, partTableIndex);

    func_808B3BD0_jp(player, (Game_Play*)game);
}

void Player_actor_settle_main_Mail_jump(Actor* actor, Game* game) {
    Player* player = (Player*)actor;
    cKF_SkeletonInfo_R_AnimationMove_dt(&player->skeletonInfo0);
    actor->world.rot.y = actor->shape.rot.y;
}

s32 Player_actor_CulcAnimation_Mail_jump(Actor* actor) {
    f32 frame;
    return func_808B488C_jp(actor, &frame);
}

void Player_actor_Movement_Mail_jump(Actor* actor) {
    Player* player = (Player*)actor;
    cKF_SkeletonInfo_R_AnimationMove_base(&actor->world.pos, &actor->shape.rot.y, &actor->scale,
                                         actor->world.rot.y, &player->skeletonInfo0);
    func_808B3D28_jp(actor, FALSE);
}

void Player_actor_ObjCheck_Mail_jump(Actor* actor, Game* game) {
    func_808B4DAC_jp(actor, game);
}

void Player_actor_BGcheck_Mail_jump(Actor* actor) {
    Player_actor_BGcheck_common_type1(actor);
}

void Player_actor_main_Mail_jump(Actor* actor, Game* game) {
    Player_actor_CulcAnimation_Mail_jump(actor);
    Player_actor_Movement_Mail_jump(actor);
    Player_actor_Reinput_force_position_angle(actor, game);
    Player_actor_recover_lean_angle(actor);
    func_808B36F4_jp(actor);
    Player_actor_ObjCheck_Mail_jump(actor, game);
    Player_actor_BGcheck_Mail_jump(actor);
    func_808BF410_jp(actor, game);
}

s32 Player_actor_request_main_mail_land_all(Game* game, s32 priority) {
    if (func_808B8874_jp(game, 89, priority)) {
        func_808B3334_jp((Game_Play*)game, 89, priority);
        return TRUE;
    }
    return FALSE;
}

void Player_actor_request_main_mail_land_from_submenu(Actor* actor, Game* game) {
    Player_actor_request_main_mail_land_all(game, 31);
}

extern void func_808B4B6C_jp(Actor*, Game*, s32, s32,
                            f32, f32, s32, s32);

void func_808D9758_jp(Actor* actor, Game* game) {
    s32 anim1Index;
    s32 partTableIndex;

    func_808B846C_jp(actor, 0x54, -5.0f,
                     &anim1Index, &partTableIndex);
    func_808B4B6C_jp(actor, game, 0x54, anim1Index,
                     1.0f, -5.0f, 0, partTableIndex);
    func_808B3BD0_jp((Player*)actor, (Game_Play*)game);
}


void Player_actor_Movement_Mail_land(Actor* actor) {
    func_808B3C10_jp(actor, 0.55f);
}

s32 Player_actor_CulcAnimation_Mail_land(Actor* actor) {
    f32 frame;
    return func_808B488C_jp(actor, &frame);
}

void Player_actor_ObjCheck_Mail_land(Actor* actor, Game* game) {
    func_808B4DAC_jp(actor, game);
}

void Player_actor_BGcheck_Mail_land(Actor* actor) {
    Player_actor_BGcheck_common_type1(actor);
}

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/actors/player_actor/m_player/func_808D985C_jp.s")

void Player_actor_main_Mail_land(Actor* actor, Game* game) {
    s32 end;
    Player_actor_Movement_Mail_land(actor);
    end = Player_actor_CulcAnimation_Mail_land(actor);
    Player_actor_Reinput_force_position_angle(actor, game);
    Player_actor_recover_lean_angle(actor);
    func_808B36F4_jp(actor);
    Player_actor_ObjCheck_Mail_land(actor, game);
    Player_actor_BGcheck_Mail_land(actor);
    func_808BF410_jp(actor, game);
    Player_actor_request_proc_index_fromMail_land(actor, game, end);
}

s32 Player_actor_request_main_ready_pitfall_all(Game* game, const xyz_t* pos, s32 priority) {
    if (func_808B8874_jp(game, 90, priority)) {
        PlayerRequestView* player =
            (PlayerRequestView*)get_player_actor_withoutCheck((Game_Play*)game);

        player->request.readyPitfall = *pos;
        func_808B3334_jp((Game_Play*)game, 90, priority);
        return TRUE;
    }
    return FALSE;
}

void Player_actor_setup_main_Ready_pitfall(Actor* actor, Game* game) {
    Player* player = (Player*)actor;
    SkeletonInfoR* keyf = &player->skeletonInfo0;
    xyz_t* pos =
        &((PlayerRequestView*)actor)->request.readyPitfall;
    s32 animIndex;
    s32 partTableIndex;

    player->pitfallFlag = FALSE;

    func_808B846C_jp(actor, 0x71, -5.0f,
                     &animIndex, &partTableIndex);

    cKF_SkeletonInfo_R_Animation_Set_base_shape_trs(
        keyf, 0.0f, 1000.0f, 0.0f, 0, 0, 0x4000);

    cKF_SkeletonInfo_R_AnimationMove_ct_base(
        &actor->world.pos, pos,
        actor->shape.rot.y, actor->shape.rot.y,
        5.0f, keyf, 3);

    func_808B4A44_jp(actor, game, 0x71, animIndex,
                     1.0f, 1.0f, 1.0, -5.0f,
                     0, partTableIndex);

    func_808B3BD0_jp(player, (Game_Play*)game);
}

/* GameCube role: Player_actor_settle_main_Ready_pitfall. */
void func_808D9B58_jp(Actor* actor, Game* game UNUSED) {
    Player* player = (Player*)actor;

    cKF_SkeletonInfo_R_AnimationMove_dt(&player->skeletonInfo0);
    common_data.clip.unk_090->effect_kill_proc(0x1E, 0xFFFF);
}

s32 Player_actor_CulcAnimation_Ready_pitfall(Actor* actor, f32* frame) {
    return func_808B488C_jp(actor, frame);
}

void Player_actor_Movement_Ready_pitfall(Actor* actor) {
    Player* player = (Player*)actor;
    cKF_SkeletonInfo_R_AnimationMove_base(&actor->world.pos, &actor->shape.rot.y, &actor->scale,
                                         actor->world.rot.y, &player->skeletonInfo0);
    func_808B3D28_jp(actor, FALSE);
}

void Player_actor_SetEffect_Ready_pitfall(Actor* actor) {
    Player* player = (Player*)actor;

    if (func_808B5844_jp(&player->skeletonInfo0.frameControl, 5.0f)) {
        ((PlayerDrawWashView*)player)->drawEffectIndex = 0x1F;
    }
}

void Player_actor_SearchAnimation_Ready_pitfall(Actor* actor, f32 frame) {
    if (!func_808B5698_jp(actor, frame)) {
        Player_actor_SetEffect_Ready_pitfall(actor);
    }
}

void Player_actor_set_eye_pattern_Ready_pitfall(Actor* actor) {
    func_808B3828_jp(actor);
}

void Player_actor_ObjCheck_Ready_pitfall(Actor* actor, Game* game) {
    func_808B4DAC_jp(actor, game);
}

void Player_actor_request_proc_index_fromReady_pitfall(Game* game, s32 end) {
    if (end) {
        Player_actor_request_main_fall_pitfall_all(game, 28);
    }
}

void Player_actor_main_Ready_pitfall(Actor* actor, Game* game) {
    f32 frame;
    s32 end;
    end = Player_actor_CulcAnimation_Ready_pitfall(actor, &frame);
    Player_actor_Movement_Ready_pitfall(actor);
    Player_actor_Reinput_force_position_angle(actor, game);
    Player_actor_SearchAnimation_Ready_pitfall(actor, frame);
    Player_actor_recover_lean_angle(actor);
    Player_actor_set_eye_pattern_Ready_pitfall(actor);
    Player_actor_ObjCheck_Ready_pitfall(actor, game);
    func_808BF410_jp(actor, game);
    Player_actor_request_proc_index_fromReady_pitfall(game, end);
}

s32 Player_actor_request_main_fall_pitfall_all(Game* game, s32 priority) {
    if (func_808B8874_jp(game, 91, priority)) {
        func_808B3334_jp((Game_Play*)game, 91, priority);
        return TRUE;
    }
    return FALSE;
}

s32 Player_actor_Get_PlayerAnimeIndex_fromItemKind_Fall_pitfall(s32 kind) {
    if (Player_ITEM_IS_UMBRELLA(kind) != FALSE) {
        return 124;
    }
    return 115;
}

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/actors/player_actor/m_player/func_808D9DF8_jp.s")

void Player_actor_settle_main_Fall_pitfall(Actor* actor, Game* game) {
    Player* player = (Player*)actor;
    cKF_SkeletonInfo_R_AnimationMove_dt(&player->skeletonInfo0);
}

s32 Player_actor_CulcAnimation_Fall_pitfall(Actor* actor, f32* frame) {
    return func_808B488C_jp(actor, frame);
}

void Player_actor_Movement_Fall_pitfall(Actor* actor) {
    Player* player = (Player*)actor;
    cKF_SkeletonInfo_R_AnimationMove_base(&actor->world.pos, &actor->shape.rot.y, &actor->scale,
                                         actor->world.rot.y, &player->skeletonInfo0);
    func_808B3D28_jp(actor, FALSE);
}

void Player_actor_set_eye_pattern_Fall_pitfall(Actor* actor) {
    func_808B3828_jp(actor);
}

void Player_actor_ObjCheck_Fall_pitfall(Actor* actor, Game* game) {
    func_808B4DAC_jp(actor, game);
}

void Player_actor_request_proc_index_fromFall_pitfall(Game* game, s32 end) {
    if (end) {
        Player_actor_request_main_struggle_pitfall_all(game, 28);
    }
}

void Player_actor_main_Fall_pitfall(Actor* actor, Game* game) {
    f32 frame;
    s32 end;
    end = Player_actor_CulcAnimation_Fall_pitfall(actor, &frame);
    Player_actor_Movement_Fall_pitfall(actor);
    Player_actor_Reinput_force_position_angle(actor, game);
    Player_actor_recover_lean_angle(actor);
    Player_actor_set_eye_pattern_Fall_pitfall(actor);
    Player_actor_ObjCheck_Fall_pitfall(actor, game);
    func_808BF410_jp(actor, game);
    Player_actor_request_proc_index_fromFall_pitfall(game, end);
}

s32 Player_actor_request_main_struggle_pitfall_all(Game* game, s32 priority) {
    if (func_808B8874_jp(game, 92, priority)) {
        func_808B3334_jp((Game_Play*)game, 92, priority);
        return TRUE;
    }
    return FALSE;
}

void Player_actor_setup_main_Struggle_pitfall(Actor* actor, Game* game) {
    Player* player = (Player*)actor;
    Player_MainStrugglePitfall* state =
        (Player_MainStrugglePitfall*)&player->mainIndexData;
    s32 animIndex;
    s32 partTableIndex;

    state->buttonPresses = 0.0f;
    state->targetAnimSpeed = 1.0f;

    func_808B846C_jp(actor, 0x72, -5.0f,
                     &animIndex, &partTableIndex);
    func_808B4924_jp(actor, game, 0x72, 0x72,
                     1.0f, 1.0f, 1.0, -5.0f, 0);

    ((PlayerDrawWashView*)player)->drawEffectIndex = 0x1F;

    func_808B3BD0_jp(player, (Game_Play*)game);
}

void Player_actor_settle_main_Struggle_pitfall(Actor* actor, Game* game) {
    common_data.clip.unk_090->effect_kill_proc(
        0x1E, 0xFFFF);
}

void Player_actor_Movement_Struggle_pitfall(Actor* actor) {
    func_808B3D28_jp(actor, FALSE);
}

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/actors/player_actor/m_player/func_808DA1C8_jp.s")

s32 Player_actor_CulcAnimation_Struggle_pitfall(Actor* actor) {
    f32 frame;
    return func_808B488C_jp(actor, &frame);
}

void Player_actor_set_eye_pattern_Struggle_pitfall(Actor* actor) {
    func_808B3828_jp(actor);
    Player_actor_set_eye_pattern((Player*)actor, 6);
}

void Player_actor_ObjCheck_Struggle_pitfall(Actor* actor, Game* game) {
    func_808B4DAC_jp(actor, game);
}

void Player_actor_request_proc_index_fromStruggle_pitfall(Game* game, s32 end) {
    if (end) {
        Player_actor_request_main_climbup_pitfall_all(game, 29);
    }
}

void Player_actor_main_Struggle_pitfall(Actor* actor, Game* game) {
    s32 end;
    Player_actor_Movement_Struggle_pitfall(actor);
    Player_actor_Reinput_force_position_angle(actor, game);
    end = Player_actor_ControlAnimationSpeed_Struggle_pitfall(actor);
    Player_actor_CulcAnimation_Struggle_pitfall(actor);
    Player_actor_recover_lean_angle(actor);
    Player_actor_set_eye_pattern_Struggle_pitfall(actor);
    Player_actor_ObjCheck_Struggle_pitfall(actor, game);
    func_808BF410_jp(actor, game);
    Player_actor_request_proc_index_fromStruggle_pitfall(game, end);
}

s32 Player_actor_request_main_climbup_pitfall_all(Game* game, s32 priority) {
    if (func_808B8874_jp(game, 93, priority)) {
        func_808B3334_jp((Game_Play*)game, 93, priority);
        return TRUE;
    }
    return FALSE;
}

s32 Player_actor_Get_PlayerAnimeIndex_fromItemKind_Climbup_pitfall(s32 kind) {
    if (Player_ITEM_IS_UMBRELLA(kind) != FALSE) {
        return 123;
    }
    return 112;
}

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/actors/player_actor/m_player/func_808DA51C_jp.s")

void Player_actor_settle_main_Climbup_pitfall(Actor* actor, Game* game) {
    Player* player = (Player*)actor;
    cKF_SkeletonInfo_R_AnimationMove_dt(&player->skeletonInfo0);
}

s32 Player_actor_CulcAnimation_Climbup_pitfall(Actor* actor, f32* frame) {
    return func_808B488C_jp(actor, frame);
}

void Player_actor_Movement_Climbup_pitfall(Actor* actor) {
    Player* player = (Player*)actor;
    cKF_SkeletonInfo_R_AnimationMove_base(&actor->world.pos, &actor->shape.rot.y, &actor->scale,
                                         actor->world.rot.y, &player->skeletonInfo0);
    func_808B3D28_jp(actor, FALSE);
}

void Player_actor_SearchAnimation_Climbup_pitfall(Actor* actor) {
    func_808B5E8C_jp(actor, 6.0f, 22.0f);
}

void Player_actor_set_eye_pattern_Climbup_pitfall(Actor* actor) {
    func_808B3828_jp(actor);
}

void Player_actor_ObjCheck_Climbup_pitfall(Actor* actor, Game* game) {
    func_808B4DAC_jp(actor, game);
}

void Player_actor_request_proc_index_fromClimbup_pitfall(Actor* actor, Game* game, s32 end) {
    if (end) {
        func_808B3648_jp(actor);
        Player_actor_request_main_wait_all(game, -5.0f, 0, 1);
    }
}

void Player_actor_main_Climbup_pitfall(Actor* actor, Game* game) {
    f32 frame;
    s32 end;
    end = Player_actor_CulcAnimation_Climbup_pitfall(actor, &frame);
    Player_actor_Movement_Climbup_pitfall(actor);
    Player_actor_Reinput_force_position_angle(actor, game);
    Player_actor_SearchAnimation_Climbup_pitfall(actor);
    Player_actor_recover_lean_angle(actor);
    Player_actor_set_eye_pattern_Climbup_pitfall(actor);
    Player_actor_ObjCheck_Climbup_pitfall(actor, game);
    func_808BF410_jp(actor, game);
    Player_actor_request_proc_index_fromClimbup_pitfall(actor, game, end);
}

s32 Player_actor_request_main_stung_bee_all(Game* game, s32 priority) {
    Player* player = get_player_actor_withoutCheck((Game_Play*)game);
    s32 mainIndex = player->nowMainIndex;
    if (mainIndex == 51) {
        s32* beeFlag = (s32*)&player->mainIndexData;
        *beeFlag = TRUE;
        return FALSE;
    } else if (func_808B6424_jp(mainIndex)) {
        return FALSE;
    } else if (func_808B8874_jp(game, 94, priority)) {
        func_808B3334_jp((Game_Play*)game, 94, priority);
        return TRUE;
    }
    return FALSE;
}

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/actors/player_actor/m_player/func_808DA91C_jp.s")

void Player_actor_Movement_Stung_bee(Actor* actor) {
    Player* player = (Player*)actor;
    Player_MainStungBee* state =
        (Player_MainStungBee*)&player->mainIndexData;

    func_808B3C74_jp(actor);

    if (state->timer > 47.0f) {
        add_calc_short_angle2(&actor->shape.rot.y, -0x8000,
                              0.5f, 5000, 100);
        actor->world.rot.y = actor->shape.rot.y;
    }
}

s32 Player_actor_CulcAnimation_Stung_bee(Actor* actor, f32* frame) {
    return func_808B488C_jp(actor, frame);
}

/* GameCube Player_actor_ChangeAnimation_Stung_bee; native N64 state and animation values. */
void func_808DAA6C_jp(Actor* actor, Game* game, s32 end) {
    Player* player = (Player*)actor;

    s32 now;
    s32 animIndex;
    s32 partTableIndex;
    if (end) {
        now = player->unk_0DAC;
        if (now == 0x77) {

            func_808B846C_jp(actor, 0x78, -5.0f,
                             &animIndex, &partTableIndex);
            func_808B4A44_jp(actor, game, 0x78, animIndex,
                             1.0f, 1.0f, 1.0, -5.0f,
                             0, partTableIndex);
        }
    }
}

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/actors/player_actor/m_player/func_808DAAFC_jp.s")

void Player_actor_set_tex_anime_Stung_bee(Actor* actor) {
    func_808B3828_jp(actor);
}

void Player_actor_ObjCheck_Stung_bee(Actor* actor, Game* game) {
    func_808B4DAC_jp(actor, game);
}

void Player_actor_BGcheck_Stung_bee(Actor* actor) {
    Player_actor_BGcheck_common_type1(actor);
}

void Player_actor_request_proc_index_fromStung_bee(Actor* actor, Game* game) {
    Player* player = (Player*)actor;
    f32* timer = &player->mainIndexData.stungBeeTimer;
    if (*timer > 126.0f) {
        if (Player_actor_request_main_notice_bee_all(game, 26)) {
            return;
        }
    } else {
        *timer += 1.0f;
    }
}

void Player_actor_main_Stung_bee(Actor* actor, Game* game) {
    f32 frame;
    Player_actor_Movement_Stung_bee(actor);
    Player_actor_Reinput_force_position_angle(actor, game);
    Player_actor_ChangeAnimation_Stung_bee(actor, game, Player_actor_CulcAnimation_Stung_bee(actor, &frame));
    Player_actor_SearchAnimation_Stung_bee(actor, game, frame);
    Player_actor_recover_lean_angle(actor);
    Player_actor_set_tex_anime_Stung_bee(actor);
    Player_actor_ObjCheck_Stung_bee(actor, game);
    Player_actor_BGcheck_Stung_bee(actor);
    func_808BF410_jp(actor, game);
    Player_actor_request_proc_index_fromStung_bee(actor, game);
}

s32 Player_actor_request_main_notice_bee_all(Game* game, s32 priority) {
    if (func_808B8874_jp(game, 95, priority)) {
        func_808B3334_jp((Game_Play*)game, 95, priority);
        return TRUE;
    }
    return FALSE;
}

void Player_actor_setup_main_Notice_bee(Actor* actor, Game* game) {
    Player* player = (Player*)actor;
    PlayerNoticeBeeState* state =
        (PlayerNoticeBeeState*)&player->mainIndexData;
    SkeletonInfoR* keyf = &player->skeletonInfo0;
    s32 animIndex;
    s32 partTableIndex;

    state->timer = 0.0f;
    state->mode = 0;

    func_808B846C_jp(actor, 0x79, -5.0f,
                     &animIndex, &partTableIndex);

    cKF_SkeletonInfo_R_Animation_Set_base_shape_trs(
        keyf, 0.0f, 1000.0f, 0.0f, 0, 0, 0x4000);

    cKF_SkeletonInfo_R_AnimationMove_ct_base(
        &actor->world.pos, &actor->world.pos,
        actor->shape.rot.y, actor->shape.rot.y,
        5.0f, keyf, 4);

    func_808B4A44_jp(actor, game, 0x79, animIndex,
                     1.0f, 1.0f, 1.0, -5.0f,
                     0, partTableIndex);

    func_808B3BD0_jp(player, (Game_Play*)game);
}

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/actors/player_actor/m_player/func_808DAE7C_jp.s")

s32 Player_actor_CulcAnimation_Notice_bee(Actor* actor, f32* frame) {
    return func_808B488C_jp(actor, frame);
}

void Player_actor_Movement_Notice_bee(Actor* actor) {
    Player* player = (Player*)actor;
    cKF_SkeletonInfo_R_AnimationMove_base(&actor->world.pos, &actor->shape.rot.y, &actor->scale,
                                         actor->world.rot.y, &player->skeletonInfo0);
    func_808B3D28_jp(actor, FALSE);
}

void Player_actor_set_eye_pattern_Notice_bee(Actor* actor, s32 end) {
    if (end) {
        if (common_data.playerDecoyFlag == FALSE) {
            func_808B36F4_jp(actor);
        }
    } else {
        func_808B3828_jp(actor);
    }
}

void Player_actor_ObjCheck_Notice_bee(Actor* actor, Game* game) {
    func_808B4DAC_jp(actor, game);
}

void Player_actor_BGcheck_Notice_bee(Actor* actor) {
    Player_actor_BGcheck_common_type1(actor);
}

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/actors/player_actor/m_player/func_808DAFB0_jp.s")

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/actors/player_actor/m_player/func_808DB028_jp.s")

void Player_actor_request_proc_index_fromNotice_bee(Actor* actor, Game* game, s32 end, s32 messageEnd) {
    if (end && messageEnd) {
        func_808B3648_jp(actor);
        Player_actor_request_main_wait_all(game, -5.0f, 0, 1);
    }
}

void Player_actor_main_Notice_bee(Actor* actor, Game* game) {
    f32 frame;
    s32 end;
    end = Player_actor_CulcAnimation_Notice_bee(actor, &frame);
    Player_actor_Movement_Notice_bee(actor);
    Player_actor_Reinput_force_position_angle(actor, game);
    Player_actor_recover_lean_angle(actor);
    Player_actor_set_eye_pattern_Notice_bee(actor, end);
    Player_actor_ObjCheck_Notice_bee(actor, game);
    Player_actor_BGcheck_Notice_bee(actor);
    func_808BF410_jp(actor, game);
    Player_actor_request_proc_index_fromNotice_bee(actor, game, end, Player_actor_MessageControl_Notice_bee(actor));
}

/* GameCube Player_actor_request_main_remove_grass. */
s32 func_808DB1F0_jp(Game* game, const xyz_t* target, const xyz_t* grass) {
    extern s32 func_808B87FC_jp(s32);
    if (func_808B87FC_jp(0x60) == FALSE) {
        Player* player = get_player_actor_withoutCheck((Game_Play*)game);
        PlayerGrassState* request = (PlayerGrassState*)player->unk_0D58;
        request->targetPos = *target;
        request->grassPos = *grass;
        func_808B3334_jp((Game_Play*)game, 0x60, 8);
        return TRUE;
    }
    return FALSE;
}

void Player_actor_setup_main_Remove_grass(Actor* actor, Game* game) {
    Player* player = (Player*)actor;
    PlayerGrassState* request =
        (PlayerGrassState*)&player->unk_0D58;
    PlayerGrassState* state =
        (PlayerGrassState*)&player->mainIndexData;
    s32 animIndex;
    s32 partTableIndex;

    state->targetPos = request->targetPos;
    state->grassPos = request->grassPos;

    func_808B846C_jp(actor, 0x74, -6.0f,
                     &animIndex, &partTableIndex);

    func_808B4A44_jp(actor, game, 0x74, animIndex,
                     1.0f, 1.0f, 1.0, -6.0f, 0, 2);

    func_808B3BD0_jp(player, (Game_Play*)game);
}

void Player_actor_Movement_Remove_grass(Actor* actor) {
    func_808B3D28_jp(actor, FALSE);
}

s32 Player_actor_CulcAnimation_Remove_grass(Actor* actor, f32* frame) {
    return func_808B488C_jp(actor, frame);
}

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/actors/player_actor/m_player/func_808DB378_jp.s")

void Player_actor_SearchAnimation_Remove_grass(Actor* actor, Game* game, f32 frame) {
    if (!func_808B5698_jp(actor, frame)) {
        Player_actor_ChangeFGNumber_Remove_grass(actor, game);
    }
}

void Player_actor_ObjCheck_Remove_grass(Actor* actor, Game* game) {
    func_808B4DAC_jp(actor, game);
}

void Player_actor_BGcheck_Remove_grass(Actor* actor) {
    Player_actor_BGcheck_common_type1(actor);
}

void Player_actor_request_proc_index_fromRemove_grass(Actor* actor, Game* game, s32 end) {
    if (end) {
        func_808B3648_jp(actor);
        Player_actor_request_main_wait_all(game, -5.0f, 0, 1);
    }
}

void Player_actor_main_Remove_grass(Actor* actor, Game* game) {
    f32 frame;
    s32 end;
    Player_actor_Movement_Remove_grass(actor);
    Player_actor_Reinput_force_position_angle(actor, game);
    end = Player_actor_CulcAnimation_Remove_grass(actor, &frame);
    Player_actor_SearchAnimation_Remove_grass(actor, game, frame);
    Player_actor_recover_lean_angle(actor);
    func_808B36F4_jp(actor);
    Player_actor_ObjCheck_Remove_grass(actor, game);
    Player_actor_BGcheck_Remove_grass(actor);
    func_808BF410_jp(actor, game);
    Player_actor_request_proc_index_fromRemove_grass(actor, game, end);
}

s32 Player_actor_request_main_shock_all(Game* game, f32 startTime, s16 targetAngle,
                     s8 flag, s32 axeFlag, s32 priority) {
    if (func_808B8874_jp(game, 97, priority)) {
        PlayerRequestView* player =
            (PlayerRequestView*)get_player_actor_withoutCheck((Game_Play*)game);

        player->request.shock.startTime = startTime;
        player->request.shock.targetAngle = targetAngle;
        player->request.shock.flag = flag;
        player->request.shock.axeFlag = axeFlag;
        func_808B3334_jp((Game_Play*)game, 97, priority);
        return TRUE;
    }
    return FALSE;
}

void Player_actor_setup_main_Shock(Actor* actor, Game* game) {
    Player* player = (Player*)actor;
    PlayerShockRequest* request =
        &((PlayerRequestView*)actor)->request.shock;
    Player_MainShock* state =
        (Player_MainShock*)&player->mainIndexData;
    s32 animIndex;
    s32 partTableIndex;

    state->startTime = request->startTime;
    state->targetAngle = request->targetAngle;
    state->timer = 0.0f;
    state->endTime = request->startTime + 22.0f;
    state->flag = request->flag;
    state->axeFlag = request->axeFlag;
    state->stopFlag = FALSE;

    func_808B846C_jp(actor, 0, -5.0f,
                     &animIndex, &partTableIndex);

    func_808B4924_jp(actor, game, 0, animIndex,
                     1.0f, 1.0f, 1.0, -5.0f,
                     partTableIndex);

    func_808B3BD0_jp(player, (Game_Play*)game);
}

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/actors/player_actor/m_player/func_808DB76C_jp.s")

void Player_actor_Movement_Shock(Actor* actor) {
    Player* player = (Player*)actor;
    Player_MainShock* state =
        (Player_MainShock*)&player->mainIndexData;

    func_808B3C74_jp(actor);
    add_calc_short_angle2(&actor->shape.rot.y, state->targetAngle,
                          0.5f, 5000, 100);
    actor->world.rot.y = actor->shape.rot.y;
}

s32 Player_actor_CulcAnimation_Shock(Actor* actor, f32* frame) {
    return func_808B488C_jp(actor, frame);
}

void Player_actor_Set_FeelEffect_Shock(Actor* actor) {
    Player* player = (Player*)actor;
    s32 anim = player->unk_0DAC;

    if (anim == 110 &&
        func_808B5844_jp(&player->skeletonInfo0.frameControl, 5.0f)) {
        ((PlayerDrawWashView*)player)->drawEffectIndex = 1;
    }
}

void Player_actor_SearchAnimation_Shock(Actor* actor, f32 frame) {
    if (!func_808B5698_jp(actor, frame)) {
        Player_actor_Set_FeelEffect_Shock(actor);
    }
}

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/actors/player_actor/m_player/func_808DB89C_jp.s")

void Player_actor_set_eye_pattern_Shock(Actor* actor) {
    Player* player = (Player*)actor;
    s32 anim = player->unk_0DAC;
    if (anim == 110) {
        func_808B3828_jp(actor);
    } else if (anim == 111) {
        Player_actor_set_eye_pattern(player, 6);
        Player_actor_set_mouth_pattern(player, 5);
    } else {
        func_808B36F4_jp(actor);
        Player_actor_set_mouth_pattern(player, 0);
    }
}

void Player_actor_ObjCheck_Shock(Actor* actor, Game* game) {
    func_808B4DAC_jp(actor, game);
}

void Player_actor_BGcheck_Shock(Actor* actor) {
    Player_actor_BGcheck_common_type1(actor);
}

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/actors/player_actor/m_player/func_808DBA20_jp.s")

void Player_actor_main_Shock(Actor* actor, Game* game) {
    f32 frame;
    s32 end;
    Player_actor_Movement_Shock(actor);
    Player_actor_Reinput_force_position_angle(actor, game);
    end = Player_actor_CulcAnimation_Shock(actor, &frame);
    Player_actor_SearchAnimation_Shock(actor, frame);
    Player_actor_ChangeAnimation_Shock(actor, game, end);
    Player_actor_recover_lean_angle(actor);
    Player_actor_set_eye_pattern_Shock(actor);
    Player_actor_ObjCheck_Shock(actor, game);
    Player_actor_BGcheck_Shock(actor);
    func_808BF410_jp(actor, game);
    Player_actor_request_proc_index_fromShock(actor, game);
}

s32 Player_actor_request_main_knock_door(Game* game, const xyz_t* pos,
                     s16 angle, s32 priority) {
    if (func_808B8874_jp(game, 98, priority)) {
        Player* player = get_player_actor_withoutCheck((Game_Play*)game);
        PlayerRequestView* requestPlayer = (PlayerRequestView*)player;

        requestPlayer->request.itemTransition.previousMainIndex =
            player->requestedMainIndex;
        requestPlayer->request.itemTransition.pos = *pos;
        requestPlayer->request.itemTransition.angle = angle;
        func_808B3334_jp((Game_Play*)game, 98, priority);
        return TRUE;
    }
    return FALSE;
}

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/actors/player_actor/m_player/func_808DBC20_jp.s")

void Player_actor_settle_main_Knock_door(Actor* actor, Game* game) {
    Player* player = (Player*)actor;
    cKF_SkeletonInfo_R_AnimationMove_dt(&player->skeletonInfo0);
    actor->world.rot.y = actor->shape.rot.y;
}

s32 Player_actor_CulcAnimation_Knock_door(Actor* actor, f32* frame) {
    return func_808B488C_jp(actor, frame);
}

void Player_actor_Movement_Knock_door(Actor* actor) {
    Player* player = (Player*)actor;
    cKF_SkeletonInfo_R_AnimationMove_base(&actor->world.pos, &actor->shape.rot.y, &actor->scale,
                                         actor->world.rot.y, &player->skeletonInfo0);
    func_808B3D28_jp(actor, FALSE);
}

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/actors/player_actor/m_player/func_808DBDF0_jp.s")

void Player_actor_SearchAnimation_Knock_door(Actor* actor, f32 frame) {
    if (!func_808B5698_jp(actor, frame)) {
        Player_actor_SetSound_Knock_door(actor);
    }
}

void Player_actor_ObjCheck_Knock_door(Actor* actor, Game* game) {
    func_808B4DAC_jp(actor, game);
}

void Player_actor_BGcheck_Knock_door(Actor* actor) {
    Player_actor_BGcheck_common_type1(actor);
}

void func_808DBEBC_jp(Actor* actor, Game* game, s32 end) {
    if (end) {
        Player* player = (Player*)actor;
        PlayerBackupRequestState* state =
            (PlayerBackupRequestState*)&player->mainIndexData;

        bcopy(state->requestData, player->unk_0D58,
              sizeof(state->requestData));

        func_808B3334_jp(
            (Game_Play*)game, state->requestedIndex, 0x27);
    }
}

void Player_actor_main_Knock_door(Actor* actor, Game* game) {
    f32 frame;
    s32 end;
    end = Player_actor_CulcAnimation_Knock_door(actor, &frame);
    Player_actor_Movement_Knock_door(actor);
    Player_actor_Reinput_force_position_angle(actor, game);
    Player_actor_SearchAnimation_Knock_door(actor, frame);
    Player_actor_recover_lean_angle(actor);
    func_808B36F4_jp(actor);
    Player_actor_ObjCheck_Knock_door(actor, game);
    Player_actor_BGcheck_Knock_door(actor);
    func_808BF410_jp(actor, game);
    Player_actor_request_proc_index_fromKnock_door(actor, game, end);
}

s32 Player_actor_request_main_change_cloth_all(Game* game, Actor* talkActor, s32 turnFlag,
                     s32 previousMainIndex, u16 item,
                     s32 clothIndex, s32 priority) {
    if (func_808B8874_jp(game, 99, priority)) {
        PlayerRequestView* player =
            (PlayerRequestView*)get_player_actor_withoutCheck((Game_Play*)game);

        player->request.changeCloth.talkActor = talkActor;
        player->request.changeCloth.turnFlag = turnFlag;
        player->request.changeCloth.previousMainIndex = previousMainIndex;
        player->request.changeCloth.item = item;
        player->request.changeCloth.clothIndex = clothIndex;
        func_808B3334_jp((Game_Play*)game, 99, priority);
        return TRUE;
    }
    return FALSE;
}

#define Player_actor_request_main_change_cloth_forNPC func_808DC034_jp
s32 Player_actor_request_main_change_cloth_forNPC(Game* game, u16 item, s32 clothIndex) {
    typedef struct PlayerTalkView {
        Actor* talkActor;
        s32 turnFlag;
    } PlayerTalkView;
    extern s32 func_808DBFA8_jp(Game*, Actor*, s32, s32, u16, s32, s32);
    Player* player = get_player_actor_withoutCheck((Game_Play*)game);
    s32 returnIndex = player->nowMainIndex;
    Actor* talkActor;
    s32 turnFlag;

    if (returnIndex == 0x40) {
        PlayerTalkView* talk = (PlayerTalkView*)(void*)&player->mainIndexData;
        talkActor = talk->talkActor;
        turnFlag = talk->turnFlag;
    } else {
        talkActor = NULL;
        turnFlag = FALSE;
    }
    return func_808DBFA8_jp(game, talkActor, turnFlag, returnIndex, item, clothIndex, 19);
}

void Player_actor_setup_main_Change_cloth(Actor* actor, Game* game) {
    Player* player = (Player*)actor;
    PlayerChangeClothRequest* request =
        &((PlayerRequestView*)actor)->request.changeCloth;
    PlayerChangeClothRequest* state =
        (PlayerChangeClothRequest*)&player->mainIndexData;
    s32 clothIndex;
    s32 anim0Index;
    s32 anim1Index;
    s32 partTableIndex;

    clothIndex = request->clothIndex;

    anim0Index = clothIndex ? 0x49 : 0x7D;

    state->talkActor = request->talkActor;
    state->turnFlag = request->turnFlag;
    state->previousMainIndex = request->previousMainIndex;
    state->item = request->item;

    func_808B846C_jp(actor, anim0Index, -5.0f,
                     &anim1Index, &partTableIndex);
    func_808B4A44_jp(actor, game, anim0Index, anim1Index,
                     1.0f, 1.0f, 1.0, -5.0f,
                     0, partTableIndex);
    func_808B3BD0_jp(player, (Game_Play*)game);

    if (clothIndex == 0) {
        common_data.clip.unk_090->unk_00(
            0x68, ((PlayerDrawWashView*)actor)->feelPosition,
            2, actor->shape.rot.y, game, 0xFFFF, 0, 0);
    }
}

void func_808DC1E8_jp(Actor* actor, Game* game) {
    Player* player = (Player*)actor;
    s32 animIndex = player->unk_0DAC;

    if (animIndex != 0x49) {
        func_808B3D28_jp(actor, FALSE);
    } else {
        Game_Play* play = (Game_Play*)game;
        Camera2* camera = &play->camera;
        s_xyz* direction = (s_xyz*)&camera->unk18[0x20];
        s16 target = direction->y + (u16)0x8000;

        add_calc_short_angle2(&actor->shape.rot.y, target,
                              0.5f, 5000, 100);
        actor->world.rot.y = actor->shape.rot.y;
        func_808B3D28_jp(actor, FALSE);
    }
}


s32 Player_actor_CulcAnimation_Change_cloth(Actor* actor, f32* frame) {
    return func_808B488C_jp(actor, frame);
}

void func_808DC294_jp(Actor* actor, Game* game) {
    Player* player = (Player*)actor;
    s32 animIndex = player->unk_0DAC;

    if (animIndex == 0x49 &&
        func_808B5844_jp(&player->skeletonInfo0.frameControl, 8.0f)) {
        Player_actor_sound_wear(actor);
        common_data.clip.unk_090->unk_00(
            0x56, ((PlayerDrawWashView*)actor)->feelPosition,
            2, actor->shape.rot.y, game, 0xFFFF, 0, 0);
    }
}

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/actors/player_actor/m_player/func_808DC344_jp.s")

extern void func_808DC294_jp(Actor*, Game*);
extern void func_808DC344_jp(Actor*, Game*);
void Player_actor_SearchAnimation_Change_cloth(Actor* actor, Game* game, f32 frame) {
    if (!func_808B5698_jp(actor, frame)) {
        func_808DC294_jp(actor, game);
        func_808DC344_jp(actor, game);
    }
}

void Player_actor_set_eye_pattern_Change_cloth(Actor* actor) {
    func_808B3828_jp(actor);
}

void Player_actor_ObjCheck_Change_cloth(Actor* actor, Game* game) {
    func_808B4DAC_jp(actor, game);
}

void Player_actor_request_proc_index_fromChange_cloth(
    Actor* actor, Game* game, s32 end) {
    Player* player = (Player*)actor;

    if (end) {
        Player_MainReturnTalk* state =
            (Player_MainReturnTalk*)&player->mainIndexData;
        s32 retMainIndex = state->retMainIndex;

        func_808B3648_jp(actor);

        if (retMainIndex != 64) {
            if (Player_actor_request_main_demo_wait_all(
                    game, FALSE, 0, 19)) {
                return;
            }
        } else {
            Actor* talkActor = state->talkActor;
            s32 turnFlag = state->turnFlag;

            func_808D34C0_jp(
                game, talkActor, turnFlag,
                -12.0f, FALSE, 19);
        }
    }
}

void Player_actor_main_Change_cloth(Actor* actor, Game* game) {
    f32 frame;
    s32 end;
    Player_actor_Movement_Change_cloth(actor, game);
    end = Player_actor_CulcAnimation_Change_cloth(actor, &frame);
    Player_actor_Reinput_force_position_angle(actor, game);
    Player_actor_SearchAnimation_Change_cloth(actor, game, frame);
    Player_actor_recover_lean_angle(actor);
    Player_actor_set_eye_pattern_Change_cloth(actor);
    Player_actor_ObjCheck_Change_cloth(actor, game);
    func_808BF410_jp(actor, game);
    Player_actor_request_proc_index_fromChange_cloth(actor, game, end);
}

s32 Player_actor_request_main_push_snowball_all(Game* game, void* label, s32 wadeFlag, s32 priority) {
    Player* player = get_player_actor_withoutCheck((Game_Play*)game);
    PlayerPushSnowballRequest* request = &((PlayerRequestView*)player)->request.pushSnowball;
    s32 mainIndex = player->nowMainIndex;
    if (mainIndex == 100) {
        return FALSE;
    }
    if (mainIndex == 102) {
        Player_MainWadeSnowball* state = (Player_MainWadeSnowball*)&player->mainIndexData;
        if (state->snowballLabel != (u32)label) {
            return FALSE;
        }
    }
    if (func_808B8874_jp(game, 100, priority)) {
        request->label = label;
        request->wadeFlag = wadeFlag;
        func_808B3334_jp((Game_Play*)game, 100, priority);
        return TRUE;
    }
    return FALSE;
}

void Player_actor_setup_main_Push_snowball(Actor* actor, Game* game) {
    Player* player = (Player*)actor;
    PlayerPushSnowballRequest* req =
        &((PlayerRequestView*)player)->request.pushSnowball;
    Player_MainPushSnowball* state =
        (Player_MainPushSnowball*)&player->mainIndexData;
    s32 animIndex;
    s32 partTableIndex;

    state->label = req->label;

    if (req->wadeFlag == FALSE) {
        ((PlayerSnowballView*)actor)->crashSnowballForWade = FALSE;
    }

    func_808B846C_jp(actor, 0x7A, -5.0f,
                     &animIndex, &partTableIndex);

    if (animIndex != 0x7A) {
        partTableIndex = 3;
    }

    func_808B4924_jp(actor, game, 0x7A, animIndex,
                     0.0f, 0.0f, 1.0, -5.0f, partTableIndex);
    func_808B3BD0_jp(player, (Game_Play*)game);
}

s32 Player_actor_CulcAnimation_Push_snowball(Actor* actor, f32* frame) {
    return func_808B488C_jp(actor, frame);
}

void Player_actor_SetEffect_Push_snowball(Actor* actor, Game* game, f32 leftFrame, f32 rightFrame) {
    Player_actor_SetEffect_Run(actor, game, leftFrame, rightFrame);
}

void Player_actor_SearchAnimation_Push_snowball(Actor* actor, Game* game, f32 frame) {
    if (!func_808B5698_jp(actor, frame)) {
        func_808B9594_jp(actor, game, FALSE, FALSE);
        Player_actor_SetEffect_Push_snowball(actor, game, 1.0f, 9.0f);
    }
}

void Player_actor_request_proc_index_fromPush_snowball(Actor* actor, Game* game) {
    PlayerSnowballView* player = (PlayerSnowballView*)actor;
    if (player->crashSnowballForWade) {
        func_808B3648_jp(actor);
        Player_actor_request_main_wait_all(game, -5.0f, 0, 1);
    }
}

void Player_actor_main_Push_snowball(Actor* actor, Game* game) {
    f32 frame;
    Player_actor_Reinput_force_position_angle(actor, game);
    Player_actor_CulcAnimation_Push_snowball(actor, &frame);
    Player_actor_SearchAnimation_Push_snowball(actor, game, frame);
    Player_actor_recover_lean_angle(actor);
    func_808B36F4_jp(actor);
    func_808BF410_jp(actor, game);
    Player_actor_request_proc_index_fromPush_snowball(actor, game);
}

s32 Player_actor_request_main_rotate_umbrella_all(Game* game, s32 priority) {
    if (func_808B8874_jp(game, 101, priority)) {
        func_808B3334_jp((Game_Play*)game, 101, priority);
        return TRUE;
    }
    return FALSE;
}

void Player_actor_setup_main_Rotate_umbrella(Actor* actor, Game* game) {
    func_808B4A44_jp(actor, game, 0x7E, 0x7E,
                     1.0f, 1.0f, 1.0, -5.0f, 0, 0);
    func_808B3BD0_jp((Player*)actor, (Game_Play*)game);

    common_data.clip.unk_090->unk_00(
        0x6B, actor->world.pos, 2, actor->shape.rot.y,
        game, 0xFFFF, 0, 0);

    Player_actor_sound_umbrella_rotate(actor);
}

void Player_actor_Movement_Rotate_umbrella(Actor* actor) {
    func_808B3C10_jp(actor, 0.75f);
}

s32 Player_actor_CulcAnimation_Rotate_umbrella(Actor* actor, f32* frame) {
    return func_808B488C_jp(actor, frame);
}

void Player_actor_ObjCheck_Rotate_umbrella(Actor* actor, Game* game) {
    func_808B4DAC_jp(actor, game);
}

void Player_actor_BGcheck_Rotate_umbrella(Actor* actor) {
    Player_actor_BGcheck_common_type1(actor);
}

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/actors/player_actor/m_player/func_808DCA08_jp.s")

void Player_actor_main_Rotate_umbrella(Actor* actor, Game* game) {
    f32 frame;
    s32 end;
    Player_actor_Movement_Rotate_umbrella(actor);
    Player_actor_Reinput_force_position_angle(actor, game);
    end = Player_actor_CulcAnimation_Rotate_umbrella(actor, &frame);
    Player_actor_recover_lean_angle(actor);
    func_808B3828_jp(actor);
    Player_actor_ObjCheck_Rotate_umbrella(actor, game);
    Player_actor_BGcheck_Rotate_umbrella(actor);
    func_808BF410_jp(actor, game);
    Player_actor_request_proc_index_fromRotate_umbrella(actor, game, end);
}

s32 Player_actor_request_main_complete_payment(Game* game, s32 priority) {
    if (func_808B8874_jp(game, 103, priority)) {
        func_808B3334_jp((Game_Play*)game, 103, priority);
        return TRUE;
    }
    return FALSE;
}

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/actors/player_actor/m_player/func_808DCBF4_jp.s")

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/actors/player_actor/m_player/func_808DCC78_jp.s")

s32 Player_actor_CulcAnimation_Complete_payment(Actor* actor, f32* frame) {
    return func_808B488C_jp(actor, frame);
}

void Player_actor_Movement_Complete_payment(Actor* actor) {
    add_calc_short_angle2(&actor->shape.rot.y, 0, 0.5f, 5000, 100);
    actor->world.rot.y = actor->shape.rot.y;
    func_808B3C10_jp(actor, 0.75f);
}

void Player_actor_set_eye_pattern_Complete_payment(Actor* actor, s32 end) {
    if (end) {
        func_808B36F4_jp(actor);
    } else {
        func_808B3828_jp(actor);
    }
}

void Player_actor_ObjCheck_Complete_payment(Actor* actor, Game* game) {
    func_808B4DAC_jp(actor, game);
}

void Player_actor_BGcheck_Complete_payment(Actor* actor) {
    Player_actor_BGcheck_common_type2(actor);
}

#include "m_msg_main.h"
extern void func_8009E9F8_jp(MessageWindow*);

extern void func_8009E9E8_jp(MessageWindow*);

void func_808DCD9C_jp(Actor* actor) {
    MessageWindow* window = mMsg_Get_base_window_p();
    s32 message;
    Color_RGBA8 color;

    switch (common_data.paymentType) {
        case 1:
            message = 0x17B6;
            break;

        default:
            message = 0x17B7;
            break;
    }

    mDemo_Set_msg_num(message);
    mDemo_Set_talk_display_name(FALSE);
    mDemo_Set_camera(5);
    mDemo_Set_ListenAble();
    func_8009E9E8_jp(window);

    color.r = 185;
    color.g = 245;
    color.b = 80;
    color.a = 255;

    mDemo_Set_talk_window_color(&color);
    mChoice_Clear_ChoseNum(mChoice_Get_base_window_p());
}


s32 Player_actor_MessageControl_Complete_payment(Actor* actor, s32 end) {
    Player* player = (Player*)actor;
    Player_MainMessageTimer* state =
        (Player_MainMessageTimer*)&player->mainIndexData;
    f32* timer = &state->timer;
    s32* mode = &state->msgMode;
    MessageWindow* window = mMsg_Get_base_window_p();

    if (*timer < 21.0f) {
        *timer += 1.0f;
        return FALSE;
    }

    switch (*mode) {
        case 0:
            if (mDemo_Check(9, actor) == FALSE) {
                mDemo_Request(9, actor, func_808DCD9C_jp);
            } else {
                *mode = 1;
            }
            return FALSE;

        case 1:
            if (end) {
                func_8009E9F8_jp(window);
                *mode = 2;
            }
            return FALSE;

        case 2:
            if (mDemo_Check(9, actor) == FALSE) {
                *mode = 3;
            }
            return FALSE;

        default:
            return TRUE;
    }
}

void Player_actor_request_proc_index_fromComplete_payment(Game* game, s32 end) {
    if (end) {
        Player_actor_request_main_return_outdoor_all(game, 7, 3.0f, -5.0f, 45);
    }
}

void Player_actor_main_Complete_payment(Actor* actor, Game* game) {
    f32 frame;
    s32 end;
    end = Player_actor_CulcAnimation_Complete_payment(actor, &frame);
    Player_actor_Movement_Complete_payment(actor);
    Player_actor_Reinput_force_position_angle(actor, game);
    Player_actor_recover_lean_angle(actor);
    Player_actor_set_eye_pattern_Complete_payment(actor, end);
    Player_actor_ObjCheck_Complete_payment(actor, game);
    Player_actor_BGcheck_Complete_payment(actor);
    Player_actor_request_proc_index_fromComplete_payment(game, Player_actor_MessageControl_Complete_payment(actor, end));
}

s32 Player_actor_request_main_fail_emu(Game* game, s32 priority) {
    if (func_808B8874_jp(game, 104, priority)) {
        func_808B3334_jp((Game_Play*)game, 104, priority);
        return TRUE;
    }
    return FALSE;
}

void Player_actor_setup_main_Fail_emu(Actor* actor, Game* game) {
    Player* player = (Player*)actor;
    Player_MainMessageTimer* state =
        (Player_MainMessageTimer*)&player->mainIndexData;

    state->timer = 0.0f;
    state->msgMode = 0;

    func_808B4A44_jp(actor, game, 0, 0,
                     1.0f, 1.0f, 1.0, 0.0f, 1, 0);
    func_808B3BD0_jp(player, (Game_Play*)game);
}

void Player_actor_settle_main_Fail_emu(Actor* actor, Game* game) {
    common_data.unk_10A3C[1] = FALSE;
}

void Player_actor_Movement_Fail_emu(Actor* actor) {
    func_808B3C10_jp(actor, 0.55f);
}

s32 Player_actor_CulcAnimation_Fail_emu(Actor* actor) {
    f32 frame;
    return func_808B488C_jp(actor, &frame);
}

void Player_actor_ObjCheck_Fail_emu(Actor* actor, Game* game) {
    func_808B4DAC_jp(actor, game);
}

void Player_actor_BGcheck_Fail_emu(Actor* actor) {
    Player_actor_BGcheck_common_type1(actor);
}

void func_808DD18C_jp(Actor* actor) {
    Color_RGBA8 color;

    mDemo_Set_msg_num(0x2B6A);
    mDemo_Set_talk_display_name(FALSE);
    mDemo_Set_ListenAble();

    color.r = 255;
    color.g = 255;
    color.b = 20;
    color.a = 255;

    mDemo_Set_talk_window_color(&color);
    mChoice_Clear_ChoseNum(mChoice_Get_base_window_p());
}

/* GameCube Player_actor_MessageControl_Fail_emu. */
s32 func_808DD1F8_jp(Actor* actor) {
    Player* player = (Player*)actor;
    Player_MainMessageTimer* state =
        (Player_MainMessageTimer*)&player->mainIndexData;
    f32* timer = &state->timer;
    s32* mode = &state->msgMode;

    if (*timer < 21.0f) {
        (*timer) += 1.0f;
        return FALSE;
    }

    switch (*mode) {
        case 0:
            if (mDemo_Check(9, actor) == FALSE) {
                mDemo_Request(9, actor, func_808DD18C_jp);
            } else {
                *mode = 1;
            }
            return FALSE;

        case 1:
            if (mDemo_Check(9, actor) == FALSE) {
                *mode = 2;
            }
            return FALSE;

        default:
            return TRUE;
    }
}


void Player_actor_request_proc_index_fromFail_emu(Actor* actor, Game* game, s32 end) {
    if (end) {
        func_808B3648_jp(actor);
        Player_actor_request_main_wait_all(game, -5.0f, 0, 1);
    }
}

void Player_actor_main_Fail_emu(Actor* actor, Game* game) {
    Player_actor_Movement_Fail_emu(actor);
    Player_actor_CulcAnimation_Fail_emu(actor);
    Player_actor_Reinput_force_position_angle(actor, game);
    Player_actor_recover_lean_angle(actor);
    func_808B3828_jp(actor);
    Player_actor_ObjCheck_Fail_emu(actor, game);
    Player_actor_BGcheck_Fail_emu(actor);
    Player_actor_request_proc_index_fromFail_emu(actor, game, Player_actor_MessageControl_Fail_emu(actor));
}

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/actors/player_actor/m_player/func_808DD398_jp.s")

extern void func_808DD398_jp(Actor*, Game*);

void Player_actor_ct(Actor* actor, Game_Play* play) {
    Game* game = &play->state;

    if (mEv_CheckTitleDemo() > 0) {
        actor->colStatus.mass = 0xFF;
    } else {
        actor->colStatus.mass = 50;
    }

    func_808DD398_jp(actor, game);
    common_data.unk_107B8[0x26] = TRUE;
    Player_actor_ct_other_func1(actor, game);
    Player_actor_set_eye_PositionAndAngle(actor);
    Camera2_request_main_normal(play, 1, 1);
    Shape_Info_init(actor, 0.0f, mAc_ActorShadowCircle,
                    18.0f, 18.0f);
    actor->shape.unk_08 = 200.0f;
    func_800B1F84_jp();
    Player_actor_request_main_dma(game, 41);
    Player_actor_change_proc_index(actor, game);
}

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/actors/player_actor/m_player/Player_actor_dt.s")

// clang-format off
void Player_actor_request_main_change_from_submenu(
    Actor* actor, Game* game) {
    if (func_800B32FC_jp()) {
        PlayerSubmenuRequest* request = func_800B1F74_jp();
        s32 index = request->requestedIndex;

        if ((index >= 0 && index < 105) == FALSE ||
            D_808DFA54_jp[index] == NULL) {
            return;
        }

        (*D_808DFA54_jp[index])(actor, game);
    }

    func_800B1F84_jp();
}

extern s32 func_808B91CC_jp(Game*);

void Player_actor_request_change_item(Game* game) {
    s32 itemKind = func_808B91CC_jp(game);

    switch (itemKind) {
        case 7:
            if (Player_actor_request_main_wait_all(game, 0.0f, 1, 16)) {
                return;
            }
            break;

        case 8:
            if (Player_actor_request_main_walk_all(game, NULL,
                                                   0.0f, 1, 16)) {
                return;
            }
            break;

        case 9:
            if (Player_actor_request_main_run_all(game, 0.0f, 1, 16)) {
                return;
            }
            break;

        case 10:
            Player_actor_request_main_dash_all(game, 0.0f, 1, 16);
            break;
    }
}

void Player_actor_settle_main(Actor* actor, Game* game) {
    Player* player = (Player*)actor;
    s32 index = player->nowMainIndex;

    if ((index >= 0 && index < 105) != FALSE) {
        PlayerMainProc proc = D_808DFBF8_jp[index];

        if (proc != NULL) {
            (*proc)(actor, game);
        }

        Player_actor_settle_main_other_func2(actor, game);
    }
}

extern PlayerMainProc D_808DFD9C_jp[];
extern s32 func_808BB1DC_jp(Actor*, Game*, s32);
extern void func_808BB43C_jp(Actor*, s32);

/* GameCube Player_actor_change_main_index; original N64 linker symbol. */
s32 func_808DDA18_jp(Actor* actor, Game* game) {
    Player* player = (Player*)actor;

    if (player->requestedMainIndexChanged) {
        s32 index = player->requestedMainIndex;

        if ((index >= 0 && index < 105) == FALSE ||
            D_808DFD9C_jp[index] == NULL) {
            return FALSE;
        }

        index = func_808BB158_jp(
            actor, game,
            func_808BB1DC_jp(actor, game, index));

        func_808BB43C_jp(actor, index);
        Player_actor_settle_main(actor, game);

        func_808B9698_jp(player, index);
        func_808B96C8_jp(player, index);
        Player_actor_Reset_able_force_speak_label(actor, index);

        Player_actor_change_main_index_other_func1(actor, game);
        (*D_808DFD9C_jp[index])(actor, game);
        Player_actor_change_main_index_other_func2(actor, game);

        return TRUE;
    }

    return FALSE;
}

void Player_actor_change_proc_index(Actor* actor, Game* game) {
    Player* player = (Player*)actor;

    player->changedMainIndex = func_808DDA18_jp(actor, game);
}

void Player_actor_move(Actor* actor, Game_Play* play) {
    Player* player = (Player*)actor;
    s32 index;

    Player_actor_move_other_func1(actor, &play->state);

    index = player->nowMainIndex;

    if ((index >= 0 && index < 105) != FALSE) {
        PlayerMainProc proc = D_808DFF40_jp[index];

        if (proc != NULL) {
            (*proc)(actor, &play->state);
            Player_actor_move_other_func2(actor, &play->state);
        }
    }
}

void Player_actor_draw(Actor* actor, Game_Play* play) {
    Player* player = (Player*)actor;
    s32 index = player->nowMainIndex;

    if ((index >= 0 && index < 105) != FALSE) {
        s32 drawIndex = D_808E00E4_jp[index];

        if (drawIndex >= 0 && drawIndex < 2) {
            PlayerMainProc proc = D_808E0150_jp[drawIndex];

            if (proc != NULL) {
                (*proc)(actor, &play->state);
                Player_actor_draw_other_func2(actor, &play->state);
            }
        }
    }
}
