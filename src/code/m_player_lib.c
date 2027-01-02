#include "global.h"
#include "m_actor.h"
#include "overlays/actors/ovl_T_Umbrella/ac_t_umbrella.h"
#include "m_demo.h"
#include "m_name_table.h"
#include "m_field_info.h"
#include "m_event.h"
#include "m_std_dma.h"
#include "m_scene.h"
#include "m_actor_dlftbls.h"
#include "overlays/actors/ovl_Npc/ac_npc.h"
#include "overlays/actors/ovl_Snowman/ac_snowman.h"
#include "overlays/actors/ovl_Uki/ac_uki.h"
#include "m_player_lib.h"
#include "m_player_submenu_request.h"
#include "m_common_data.h"
#include "m_submenu.h"
#include "overlays/gamestates/ovl_play/m_play.h"
#include "overlays/actors/player_actor/m_player.h"

#define mPlib_Get_Item_DataPointer func_800B12C8_jp
#define mPlib_Get_Item_DataPointerType func_800B12F4_jp
#define mPlib_Get_UseFaceTexRom_p func_800B16F8_jp
#define mPlib_check_DynamicLinkFile_m_player func_800B1C90_jp
#define mPlib_get_player_actor_request_main_index func_800B1CE0_jp
#define mPlib_change_player_cloth_info func_800B1E94_jp
#define mPlib_Get_change_data_from_submenu_p func_800B1F74_jp
#define mPlib_Clear_change_data_from_submenu func_800B1F84_jp
#define mPlib_request_main_give_from_submenu func_800B1FAC_jp
#define mPlib_request_main_putin_scoop_from_submenu func_800B2008_jp
#define mPlib_request_main_release_creature_gyoei_from_submenu func_800B2060_jp
#define mPlib_request_main_wait_from_submenu func_800B2170_jp
#define mPlib_Set_unable_wade func_800B21D0_jp
#define mPlib_Get_unable_wade func_800B21E0_jp

#define mPlib_Set_able_force_speak_label func_800B2244_jp
#define mPlib_Reset_able_force_speak_label func_800B2284_jp
#define mPlib_request_main_hold_type1 func_800B24F8_jp
#define mPlib_request_main_recieve_wait_type1 func_800B255C_jp
#define mPlib_request_main_give_type1 func_800B25F4_jp
#define mPlib_request_main_sitdown_type1 func_800B2698_jp
#define mPlib_request_main_close_furniture_type1 func_800B26E8_jp
#define mPlib_request_main_lie_bed_type1 func_800B2720_jp
#define mPlib_request_main_hide_type1 func_800B2778_jp
#define mPlib_request_main_outdoor_type1 func_800B286C_jp
#define mPlib_request_main_wash_car_type1 func_800B28B0_jp
#define mPlib_request_main_rotate_octagon_type1 func_800B2908_jp
#define mPlib_request_main_throw_money_type1 func_800B2A04_jp
#define mPlib_request_main_pray_type1 func_800B2A48_jp
#define mPlib_request_main_mail_jump_type1 func_800B2A8C_jp
#define mPlib_request_main_stung_bee_type1 func_800B2AD0_jp
#define mPlib_request_main_shock_type1 func_800B2B08_jp
#define mPlib_request_main_change_cloth_forNPC_type1 func_800B2B60_jp
#define mPlib_request_main_push_snowball_type1 func_800B2BA0_jp
#define mPlib_request_main_push_snowball_end_type1 func_800B2BE0_jp
#define mPlib_request_main_demo_wait_type1 func_800B2C3C_jp
#define mPlib_request_main_demo_walk_type1 func_800B2C80_jp
#define mPlib_request_main_demo_geton_train_type1 func_800B2CD8_jp
#define mPlib_request_main_demo_getoff_train_type1 func_800B2D18_jp
#define mPlib_request_main_demo_standing_train_type1 func_800B2D74_jp
#define mPlib_Check_SetOrderSubmenu func_800B32FC_jp
#define mPlib_CheckScene_AbleSubmenu func_800B33AC_jp
#define mPlib_check_priority_event_type1 func_800B34B8_jp
#define mPlib_Set_goal_player_demo_walk func_800B35E4_jp
#define mPlib_Get_goal_player_demo_walk func_800B3660_jp
#define mPlib_Set_continue_player_after_demo_walk func_800B36E0_jp
#define mPlib_Get_continue_player_after_demo_walk func_800B370C_jp
#define mPlib_Set_end_player_demo_walk func_800B3730_jp
#define mPlib_Get_end_player_demo_walk func_800B375C_jp
#define mPlib_Get_space_putin_item func_800B3780_jp
#define mPlib_request_player_warp_forEvent func_800B3A48_jp
#define mPlib_cancel_player_warp_forEvent func_800B3A60_jp
#define mPlib_check_player_warp_forEvent func_800B3A74_jp

#define mPlib_Check_HitAxe func_800B3A84_jp
#define mPlib_Check_VibUnit_OneFrame func_800B3AD4_jp
#define mPlib_Check_StopNet func_800B3B24_jp
#define mPlib_Get_item_net_catch_label func_800B3B74_jp
#define mPlib_Change_item_net_catch_label func_800B3BBC_jp
#define mPlib_Check_HitScoop func_800B3C14_jp
#define mPlib_Check_DigScoop func_800B3C64_jp
#define mPlib_Get_address_able_display func_800B3CB4_jp
#define mPlib_Search_exist_npc_or_psnowman_inCircle_forScoop func_800B3CDC_jp
#define mPlib_Search_exist_ball_forScoop func_800B3F30_jp
#define mPlib_Check_RotateOctagon func_800B5598_jp
#define mPlib_Get_status_for_bee func_800B56D0_jp
#define mPlib_Check_end_stung_bee func_800B5718_jp
#define mPlib_Check_Label_main_push_snowball func_800B5760_jp
#define mPlib_Check_Label_main_wade_snowball func_800B579C_jp
#define mPlib_Set_ScrollDemo_forWade_snowball func_800B57D8_jp
#define mPlib_GetSnowballPos_forWadeSnowball func_800B5830_jp
#define mPlib_CheckCondition_forWadeSnowball func_800B5880_jp
#define mPlib_SetParam_for_push_snowball func_800B58C4_jp
#define mPlib_Set_crash_snowball_for_wade func_800B5910_jp
#define mPlib_Clear_controller_data_for_title_demo func_800B594C_jp
#define mPlib_SetData2_controller_data_for_title_demo func_800B5AA0_jp
#define mPlib_Check_UKI_COMEBACK_STATUS func_800B5B1C_jp
#define mPlib_Check_tree_shaken func_800B5B70_jp
#define mPlib_Get_itemNo_forWindow func_800B5C60_jp
#define mPlib_able_birth_bee func_800B5CD4_jp
#define mPlib_check_able_change_camera_normal_index func_800B5D34_jp
#define mPlib_check_player_actor_main_index_OutDoorMove func_800B5F18_jp
#define mPlib_check_player_actor_main_index_OutDoorMove2 func_800B5FD0_jp
#define mPlib_check_player_actor_main_index_AllWade func_800B6074_jp
#define mPlib_Object_Exchange_keep_new_PlayerTex func_800B1960_jp
#define mPlib_Object_Exchange_keep_new_PlayerPallet func_800B19C4_jp
#define mPlib_Object_Exchange_keep_new_PlayerFaceTex func_800B1A60_jp
#define mPlib_get_player_pallet_p func_800B1B3C_jp
#define mPlib_get_player_face_pallet_p func_800B1BB8_jp

/* Callback locations initialized by the native Player constructor.
 * Keep the typed view local until the shared header can be propagated
 * without disturbing other translation units. */
typedef struct PlayerRequestCallbacks {
    /* 0x11B8 */ s32 (*request_main_invade_all_proc)(struct Game*, s32);
    /* 0x11BC */ s32 (*request_main_refuse_all_proc)(struct Game*, s32);
    /* 0x11C0 */ s32 (*request_main_return_demo_all_proc)(struct Game*, s32, f32, s32);
    /* 0x11C4 */ s32 (*request_main_wait_all_proc)(struct Game*, f32, s32, s32);
    /* 0x11C8 */ s32 (*request_main_talk_all_proc)(struct Game*, Actor*, s32, f32, s32, s32);
    /* 0x11CC */ s32 (*request_main_hold_all_proc)(struct Game*, s32, s32, const xyz_t*, f32, s32, s32);
    /* 0x11D0 */ s32 (*request_main_recieve_wait_all_proc)(struct Game*, Actor*, s32, s32, u16, s32, s32);
    /* 0x11D4 */ s32 (*request_main_give_all_proc)(struct Game*, Actor*, s32, s32, u16, s32, s32, s32, s32);
    /* 0x11D8 */ s32 (*request_main_sitdown_all_proc)(struct Game*, s32, const xyz_t*, s32, s32);
    /* 0x11DC */ s32 (*request_main_close_furniture_all_proc)(struct Game*, s32);
    /* 0x11E0 */ s32 (*request_main_lie_bed_all_proc)(struct Game*, s32, const xyz_t*, s32, s32, s32);
    /* 0x11E4 */ s32 (*request_main_hide_all_proc)(struct Game*, s32);
    /* 0x11E8 */ s32 (*request_main_door_all_proc)(struct Game*, const xyz_t*, s16, s32, Actor*, s32);
    /* 0x11EC */ s32 (*request_main_outdoor_all_proc)(struct Game*, s32, s32, s32);
    /* 0x11F0 */ s32 (*request_main_wash_car_all_proc)(struct Game*, const xyz_t*, const xyz_t*, s16, Actor*, s32);
    /* 0x11F4 */ s32 (*request_main_rotate_octagon_all_proc)(struct Game*, Actor*, s32, s32, const xyz_t*, s16, s32);
    /* 0x11F8 */ s32 (*request_main_throw_money_all_proc)(struct Game*, const xyz_t*, s16, s32);
    /* 0x11FC */ s32 (*request_main_pray_all_proc)(struct Game*, const xyz_t*, s16, s32);
    /* 0x1200 */ s32 (*request_main_mail_jump_all_proc)(struct Game*, const xyz_t*, s16, s32);
    /* 0x1204 */ s32 (*request_main_demo_wait_all_proc)(struct Game*, s32, void*, s32);
    /* 0x1208 */ s32 (*request_main_demo_walk_all_proc)(struct Game*, f32, f32, f32, s32, s32);
    /* 0x120C */ s32 (*request_main_demo_geton_train_all_proc)(struct Game*, const xyz_t*, s16, s32);
    /* 0x1210 */ s32 (*request_main_demo_getoff_train_all_proc)(struct Game*, const xyz_t*, s16, s32);
    /* 0x1214 */ s32 (*request_main_demo_standing_train_all_proc)(struct Game*, s32);
    /* 0x1218 */ s32 (*request_main_stung_bee_all_proc)(struct Game*, s32);
    /* 0x121C */ s32 (*request_main_shock_all_proc)(struct Game*, f32, s16, s32, s32, s32);
    /* 0x1220 */ s32 (*request_main_change_cloth_forNPC_proc)(struct Game*, u16, s32);
    /* 0x1224 */ s32 (*request_main_push_snowball_all_proc)(struct Game*, void*, s32, s32);
    /* 0x1228 */ s32 (*check_request_main_priority_proc)(Game*, s32);
} PlayerRequestCallbacks;

typedef struct PlayerControlChecks {
    /* 0x1248 */ s32 (*Check_Label_main_push_snowball_proc)(Game*, void*);
    /* 0x124C */ s32 (*SetParam_for_push_snowball_proc)(Game*, const xyz_t*, s16, f32);
    /* 0x1250 */ s32 (*able_submenu_request_main_index_proc)(Game*);
    /* 0x1254 */ s32 (*check_able_change_camera_normal_index_proc)(Actor*);
    /* 0x1258 */ s32 (*check_cancel_request_change_proc_index_proc)(s32);
    /* 0x125C */ u32 (*Get_item_net_catch_label_proc)(Player*);
    /* 0x1260 */ s32 (*Change_item_net_catch_label_proc)(Player*, u32, s8);
    /* 0x1264 */ s32 (*Check_StopNet_proc)(Player*, xyz_t*);
    /* 0x1268 */ s32 (*Check_HitAxe_proc)(Actor*, xyz_t*);
    /* 0x126C */ s32 (*Check_VibUnit_OneFrame_proc)(Actor*, const xyz_t*);
    /* 0x1270 */ s32 (*Check_HitScoop_proc)(Actor*, xyz_t*);
    /* 0x1274 */ s32 (*Check_DigScoop_proc)(Actor*, xyz_t*);
    /* 0x1278 */ s32 (*check_request_change_item_proc)(Game*);
    /* 0x127C */ s32 (*Check_RotateOctagon_proc)(Game*);
    /* 0x1280 */ s32 (*Check_end_stung_bee_proc)(Actor*);
    /* 0x1284 */ s8 (*Get_status_for_bee_proc)(Player*);
    /* 0x1288 */ s32 (*Set_ScrollDemo_forWade_snowball_proc)(Actor*, s32, const xyz_t*);
    /* 0x128C */ s32 (*Check_tree_shaken_proc)(Actor*, const xyz_t*);
    /* 0x1290 */ s32 (*Check_tree_shaken_little_proc)(Actor*, const xyz_t*);
    /* 0x1294 */ s32 (*Check_tree_shaken_big_proc)(Actor*, const xyz_t*);
    /* 0x1298 */ s32 (*Check_Label_main_wade_snowball_proc)(Game*, void*);
    /* 0x129C */ s32 (*GetSnowballPos_forWadeSnowball_proc)(Actor*, xyz_t*);
    /* 0x12A0 */ s32 (*CheckCondition_forWadeSnowball_proc)(Game*, const xyz_t*, s16);
    /* 0x12A4 */ u16 (*Get_itemNo_forWindow_proc)(Actor*);
    /* 0x12A8 */ s32 (*check_cancel_event_without_priority_proc)(Game*);
    /* 0x12AC */ s32 (*CheckScene_AbleSubmenu_proc)(void);
} PlayerControlChecks;

#define PLAYER_CHECKS(play) ((PlayerControlChecks*)(void*)get_player_actor_withoutCheck(play)->unk_1248)

typedef char PlayerCheckCancelOffset[(offsetof(PlayerControlChecks, check_cancel_request_change_proc_index_proc) == 0x10) ? 1 : -1];
typedef char PlayerCheckSceneOffset[(offsetof(PlayerControlChecks, CheckScene_AbleSubmenu_proc) == 0x64) ? 1 : -1];
typedef char PlayerCheckItemOffset[(offsetof(PlayerControlChecks, check_request_change_item_proc) == 0x30) ? 1 : -1];

s32 mPlib_Check_SetOrderSubmenu(void);
s32 func_800B3330_jp(void);
s32 mPlib_CheckScene_AbleSubmenu(void);
s32 mPlib_check_player_warp_forEvent(void);
s32 func_800B3104_jp(Game_Play*, s32);

typedef struct PlayerForceSpeak {
    s32 (*check)(Game*, Actor*);
    Actor* label;
} PlayerForceSpeak;

typedef struct PlayerTalkData {
    Actor* talkActor;
    s32 turnFlag;
} PlayerTalkData;

#define PLAYER_REQUESTS(play) ((PlayerRequestCallbacks*)(void*)get_player_actor_withoutCheck(play)->unk_11B8)
#define PLAYER_FORCE_SPEAK(play) ((PlayerForceSpeak*)(void*)&get_player_actor_withoutCheck(play)->unk_1248[0x68])
#define PLAYER_TALK_DATA(play) ((PlayerTalkData*)(void*)&get_player_actor_withoutCheck(play)->mainIndexData)
#define PLAYER_EXISTS (common_data.unk_107B8[0x26])
#define PLAYER_WARP_REQUEST (common_data.unk_107B8[0x25])

enum {
    NATIVE_PLAYER_REQUEST_PRIORITY_1 = 1,
    NATIVE_PLAYER_REQUEST_PRIORITY_2 = 2,
    NATIVE_PLAYER_REQUEST_PRIORITY_7 = 7,
    NATIVE_PLAYER_REQUEST_PRIORITY_9 = 9,
    NATIVE_PLAYER_REQUEST_PRIORITY_14 = 14,
    NATIVE_PLAYER_REQUEST_PRIORITY_17 = 17,
    NATIVE_PLAYER_REQUEST_PRIORITY_19 = 19,
    NATIVE_PLAYER_REQUEST_PRIORITY_23 = 23,
    NATIVE_PLAYER_REQUEST_PRIORITY_25 = 25,
    NATIVE_PLAYER_REQUEST_PRIORITY_34 = 34,
    NATIVE_PLAYER_REQUEST_PRIORITY_43 = 43,
};

enum {
    NATIVE_PLAYER_INDEX_WAIT = 7,
    NATIVE_PLAYER_INDEX_TALK = 0x40,
    NATIVE_PLAYER_INDEX_PUSH_SNOWBALL = 0x64,
};

typedef char PlayerRequestCallbackBaseCheck[(offsetof(Player, unk_11B8) == 0x11B8) ? 1 : -1];
typedef char PlayerRequestTalkCallbackCheck[(offsetof(PlayerRequestCallbacks, request_main_talk_all_proc) == 0x10) ? 1 : -1];
typedef char PlayerRequestDoorCallbackCheck[(offsetof(PlayerRequestCallbacks, request_main_door_all_proc) == 0x30) ? 1 : -1];
typedef char PlayerRequestCallbackSizeCheck[(sizeof(PlayerRequestCallbacks) == 0x74) ? 1 : -1];
typedef char PlayerForceSpeakBaseCheck[(offsetof(Player, unk_1248) + 0x68 == 0x12B0) ? 1 : -1];
typedef char PlayerForceSpeakLabelCheck[(offsetof(PlayerForceSpeak, label) == 4) ? 1 : -1];
typedef char PlayerTalkDataBaseCheck[(offsetof(Player, mainIndexData) == 0xD10) ? 1 : -1];

s32 mPlib_request_main_demo_wait_type1(Game_Play*, s32, void*);

/* Original title-demo input record; equipment occupies the final halfword. */
#define controller_data_for_title_demo B_80143960_jp
extern PlayerControllerData controller_data_for_title_demo;
extern u16 B_8014399C_jp;

typedef char PlayerQueryControllerSize[(sizeof(PlayerControllerData) == 0x40) ? 1 : -1];
typedef char PlayerQueryControllerEquipment[(offsetof(PlayerControllerData, equippedItem) == 0x3C) ? 1 : -1];
typedef char PlayerQueryCallbackTreeOffset[(offsetof(PlayerControlChecks, Check_tree_shaken_proc) == 0x44) ? 1 : -1];
typedef char PlayerQueryCallbackItemOffset[(offsetof(PlayerControlChecks, Get_itemNo_forWindow_proc) == 0x5C) ? 1 : -1];

#define CURRENT_PLAYER get_player_actor_withoutCheck((Game_Play*)gamePT)
#define CURRENT_CHECKS PLAYER_CHECKS((Game_Play*)gamePT)

extern s32 D_8010C0D4_jp[2];
extern s32 D_8010C0DC_jp[2];
extern s32 D_8010C0E4_jp;
extern u8 D_B68000[];
extern u8 D_B88000[];
s32 func_800B1838_jp(Game_Play*, s16, u8*, u32);
u32 func_800B11F8_jp(void);
u32 func_800B1590_jp(void);
u8* func_800B1AE0_jp(Game_Play*);
u8* func_800B1B6C_jp(Game_Play*);

f32 func_800DADAC_jp(f32 x, f32 z);

extern u32 D_8010BD10_jp[2];
extern u32 D_8010BD18_jp[2];
extern u32 D_8010BD20_jp[131];
extern u32 D_8010BF88_jp[18];
extern u8 D_B8F000[];
u32 func_800B11B0_jp(s32);
u32 func_800B1364_jp(void);
u32 func_800B1384_jp(void);
u32 func_800B1410_jp(void);
u32 func_800B149C_jp(void);
s32 func_800B14BC_jp(void);
extern void* D_8010BF30_jp[17];
extern u8 D_8010BF74_jp[];
extern u32 D_8010C0D0_jp;
extern u8* D_8010C0E8_jp[];
extern u8* D_8010C2F0_jp[];
extern u32 func_800B1264_jp(s32);
extern u32 func_800B1614_jp(s32);
extern u8 D_B8B000[];
extern u8 D_B36000[];

extern PlayerSubmenuRequest B_80143910_jp;

typedef char PlayerSubmenuRequestSizeCheck[(sizeof(PlayerSubmenuRequest) == 0x50) ? 1 : -1];
typedef char PlayerSubmenuRequestItemCheck[(offsetof(PlayerSubmenuRequest, data.item.item) == 0x14) ? 1 : -1];
typedef char PlayerSubmenuRequestReleaseCheck[(offsetof(PlayerSubmenuRequest, data.release.angle) == 0xC) ? 1 : -1];
typedef char PlayerSubmenuRequestInsectPositionCheck[(offsetof(PlayerSubmenuRequest, data.releaseInsect.insect.position) == 0xC) ? 1 : -1];
typedef char PlayerSubmenuRequestInsectTypeCheck[(offsetof(PlayerSubmenuRequest, data.releaseInsect.insect.insectType) == 0x18) ? 1 : -1];

u32 func_800B1160_jp(void) {
    u32 max = 0;
    s32 i;
    u32 size;

    for (i = 0; i < 2; i++) {
        size = D_8010BD18_jp[i] - D_8010BD10_jp[i];
        if (max < size) {
            max = size;
        }
    }
    return max;
}

u32 func_800B11B0_jp(s32 index) {
    if (index >= 0 && index < 130) {
        u32* entry = &D_8010BD20_jp[index];
        u32 start = entry[0];
        u32 end = entry[1];

        if (start != 0 && end != 0) {
            return end - start - 8;
        }
    }
    return 0;
}

#pragma GLOBAL_ASM("asm/jp/nonmatchings/code/m_player_lib/func_800B11F8_jp.s")

u32 func_800B1264_jp(s32 index) {
    extern u8 D_6000000[];
    u32 offset = 0;
    if (index >= 0 && index < 130) {
        u32 start = D_8010BD20_jp[index];
        offset = start - (u32)D_6000000 + 8;
    }
    return offset;
}

u32 func_800B12A0_jp(s32 index, u32 end) {
    return end - func_800B1264_jp(index);
}

void* mPlib_Get_Item_DataPointer(s32 index) {
    if (index >= 0 && index < 17) {
        return D_8010BF30_jp[index];
    }
    return NULL;
}

u8 mPlib_Get_Item_DataPointerType(s32 index) {
    if (index >= 0 && index < 17) {
        return D_8010BF74_jp[index];
    }
    return 0;
}

s32 func_800B131C_jp(s32 index) {
    if (index >= 0 && index < 17) {
        u32* entry = &D_8010BF88_jp[index];
        u32 start = entry[0];
        u32 end = entry[1];

        if (start != 0 && end != 0) {
            return end - start - 8;
        }
    }
    return 0;
}

u32 func_800B1364_jp(void) {
    return func_800B131C_jp(0);
}

u32 func_800B1384_jp(void) {
    u32 base = func_800B131C_jp(1);
    u32 max = 0;
    s32 i;
    u32 size;

    for (i = 0; i < 17; i++) {
        if (2 == mPlib_Get_Item_DataPointerType(i)) {
            size = func_800B131C_jp(i);
            if (max < size) {
                max = size;
            }
        }
    }
    return base + max;
}

u32 func_800B1410_jp(void) {
    u32 base = func_800B131C_jp(9);
    u32 max = 0;
    s32 i;
    u32 size;

    for (i = 0; i < 17; i++) {
        if (3 == mPlib_Get_Item_DataPointerType(i)) {
            size = func_800B131C_jp(i);
            if (max < size) {
                max = size;
            }
        }
    }
    return base + max;
}

u32 func_800B149C_jp(void) {
    return func_800B131C_jp(16);
}

extern s32 D_8010BFD0_jp[32];
extern s32 D_8010C050_jp[32];

s32 func_800B14BC_jp(void) {
    s32 max = 0;
    s32 i;

    for (i = 0; i < 32; i++) {
        s32 start = D_8010BFD0_jp[i];
        s32 end = D_8010C050_jp[i];
        if (start != 0 && end != 0) {
            s32 size = end - start;

            if (max < size) {
                max = size;
            }
        }
    }
    return max;
}

u32 func_800B1590_jp(void) {
    u32 max = func_800B1364_jp();
    u32 size;

    size = func_800B1384_jp();
    if (size >= max) {
        max = size;
    }
    size = func_800B1410_jp();
    if (size >= max) {
        max = size;
    }
    size = func_800B149C_jp();
    if (size >= max) {
        max = size;
    }
    size = func_800B14BC_jp();
    if (size >= max) {
        max = size;
    }
    return max;
}

u32 func_800B1614_jp(s32 index) {
    extern u8 D_6000000[];
    u32 offset = 0;
    if (index >= 0 && index < 17) {
        u32 start = D_8010BF88_jp[index];
        offset = start - (u32)D_6000000 + 8;
    }
    return offset;
}

u8* func_800B1650_jp(s32 index) {
    return D_B8B000 + func_800B1614_jp(index);
}

void func_800B167C_jp(u8* dest, s32 index) {
    u32 size = func_800B131C_jp(index);
    DmaMgr_RequestSyncDebug(dest, (RomOffset)func_800B1650_jp(index), size, "../m_player_lib.c", 695);
}

u32 func_800B16D0_jp(s32 index, u32 end) {
    return end - func_800B1614_jp(index);
}

u8* mPlib_Get_UseFaceTexRom_p(void) {
    s32 sex = common_data.privateInfo->gender;
    s32 face = common_data.privateInfo->face;
    s32 swell = common_data.beeStingFlag == 0 ? 0 : 1;
    s32 decoy = common_data.playerDecoyFlag == 0 ? 0 : 1;

    return D_B8F000 + decoy * 0x1C400 + (face + sex * 8 + swell * 16) * 0xE20;
}

s32 func_800B1D40_jp(void);

void func_800B1784_jp(Game_Play* play) {
    ObjectExchangeBank* bank = &play->objectExchangeBank;
    ActorEntry* entry = play->unk_1EA8;
    s16 objectId = func_800B1D40_jp();
    u32 size = func_800B1160_jp();
    ObjectStatus* status = &bank->status[bank->num];

    actor_dlftbls[entry->id].profile->objectId = objectId;

    if (func_800C5B74_jp(bank, objectId) == TRUE) {
        bank->unk1800 =
            ALIGN16((uintptr_t)status->vram + size);
    }
}

s32 func_800B1838_jp(Game_Play* play, s16 id, u8* source, u32 size) {
    ObjectExchangeBank* bank = &play->objectExchangeBank;
    ObjectStatus* status = &bank->status[bank->num];

    status->id = id;
    status->vram = (void*)bank->unk1800;
    status->segment = (u8*)bank->unk1800;
    status->size = size;

    if (source != NULL) {
        DmaMgr_RequestSyncDebug(
            status->vram, (RomOffset)source, size,
            "../m_player_lib.c", 0x32E);
    }

    if (bank->num < OBJECT_EXCHANGE_BANK_MAX - 1) {
        bank->unk1800 = ALIGN16(bank->unk1800 + size);
        bank->num++;
    }

    return mSc_bank_regist_check(bank, id);
}

void func_800B190C_jp(Game_Play* play) {
    func_800B1838_jp(play, 9, NULL, func_800B11F8_jp());
}

u32 func_800B1944_jp(void) {
    D_8010C0D0_jp ^= 1;
    return D_8010C0D0_jp;
}

void mPlib_Object_Exchange_keep_new_PlayerTex(Game_Play* play, s32 bankIndex, s32 offset) {
    D_8010C0D4_jp[bankIndex] = offset + func_800B1838_jp(play, 14, D_B68000 + common_data.privateInfo->cloth.id * 0x200, 0x200);
}

void mPlib_Object_Exchange_keep_new_PlayerPallet(Game_Play* play, s32 bankIndex, s32 offset) {
    D_8010C0DC_jp[bankIndex] = offset + func_800B1838_jp(play, 15, D_B88000 + common_data.privateInfo->cloth.id * 0x20, 0x20);
}

void func_800B1A28_jp(Game_Play* play) {
    func_800B1838_jp(play, 35, NULL, func_800B1590_jp());
}

void mPlib_Object_Exchange_keep_new_PlayerFaceTex(Game_Play* play) {
    D_8010C0E4_jp = func_800B1838_jp(play, 52, mPlib_Get_UseFaceTexRom_p(), 0xE20);
}

void mPlib_Object_Exchange_keep_Player_dt(Game_Play* play) {
    D_8010C0E4_jp = -1;
    D_8010C0D0_jp = 0;
    D_8010C0D4_jp[0] = -1;
    D_8010C0D4_jp[1] = -1;
    D_8010C0DC_jp[0] = -1;
    D_8010C0DC_jp[1] = -1;
}

#pragma GLOBAL_ASM("asm/jp/nonmatchings/code/m_player_lib/func_800B1AE0_jp.s")

u8* mPlib_get_player_pallet_p(Game_Play* play) {
    u8* tex = func_800B1AE0_jp(play);
    if (tex != NULL) {
        tex += 0x200;
    }
    return tex;
}

#pragma GLOBAL_ASM("asm/jp/nonmatchings/code/m_player_lib/func_800B1B6C_jp.s")

u8* mPlib_get_player_face_pallet_p(Game_Play* play) {
    u8* face = func_800B1B6C_jp(play);
    if (face != NULL) {
        face += 0xE00;
    }
    return face;
}

#pragma GLOBAL_ASM("asm/jp/nonmatchings/code/m_player_lib/func_800B1BE8_jp.s")

Player* get_player_actor_withoutCheck(Game_Play* play) {
    return (Player*)play->actorInfo.actorLists[ACTOR_PART_PLAYER].head;
}

s32 mPlib_check_DynamicLinkFile_m_player(void) {
    if (SubmenuArea_IsPlayer()) {
        return TRUE;
    }
    return FALSE;
}

s32 mPlib_get_player_actor_main_index(Game_Play* play) {
    return get_player_actor_withoutCheck(play)->nowMainIndex;
}

s32 mPlib_get_player_actor_request_main_index(Game_Play* play) {
    Player* player = get_player_actor_withoutCheck(play);
    if (player->requestedMainIndexChanged) {
        return player->requestedMainIndex;
    }
    return -1;
}

u8* func_800B1D14_jp(void) {
    extern u8 D_6003538[];
    extern u8 D_6003098[];
    s32 gender = common_data.privateInfo->gender;
    if (gender == 0) {
        return D_6003538;
    }
    return D_6003098;
}

s32 func_800B1D40_jp(void) {
    s32 gender = common_data.privateInfo->gender;
    if (gender == 0) {
        return 8;
    }
    return 0x33;
}

u8* func_800B1D68_jp(s32 index) {
    return D_B36000 + func_800B1264_jp(index);
}

UNK_RET func_800B1D94_jp(void* segment, UNK_TYPE index) {
    u32 size = func_800B11B0_jp(index);
    return DmaMgr_RequestSyncDebug(segment, (RomOffset)func_800B1D68_jp(index), size, "../m_player_lib.c", 0x4DA);
}

#pragma GLOBAL_ASM("asm/jp/nonmatchings/code/m_player_lib/func_800B1DE8_jp.s")

void mPlib_change_player_cloth_info(PrivateCloth* cloth, u16 item) {
    cloth->item = item;
    cloth->id = item - 0x2400;
}

void mPlib_change_player_cloth_info_lv2(PrivateInfo* priv, u16 item) {
    mPlib_change_player_cloth_info(&priv->cloth, item);
}

void mPlib_Load_PlayerTexAndPallet(u8* tex, u8* pal, s32 index) {
    if (index >= 0 && index < 256 && tex != NULL && pal != NULL) {
        DmaMgr_RequestSyncDebug(tex, (RomOffset)(D_B68000 + index * 0x200), 0x200, "../m_player_lib.c", 0x54A);
        DmaMgr_RequestSyncDebug(pal, (RomOffset)(D_B88000 + index * 0x20), 0x20, "../m_player_lib.c", 0x54B);
    }
}

PlayerSubmenuRequest* mPlib_Get_change_data_from_submenu_p(void) {
    return &B_80143910_jp;
}

void mPlib_Clear_change_data_from_submenu(void) {
    bzero(&B_80143910_jp, sizeof(B_80143910_jp));
}

void mPlib_request_main_give_from_submenu(u16 item, s32 mode, s32 present, s32 surface) {
    PlayerSubmenuRequest* request = mPlib_Get_change_data_from_submenu_p();
    request->requestedIndex = 0x45;
    request->pending = TRUE;
    request->data.item.item = item;
    request->data.item.mode = mode;
    request->data.item.present = present;
    request->data.item.surface = surface;
}

void mPlib_request_main_putin_scoop_from_submenu(const xyz_t* pos, u16 item) {
    PlayerSubmenuRequest* request = mPlib_Get_change_data_from_submenu_p();
    request->requestedIndex = 0x3F;
    request->pending = TRUE;
    request->data.item.position = *pos;
    request->data.item.item = item;
}

void mPlib_request_main_release_creature_gyoei_from_submenu(s16 angle, s16 item) {
    PlayerSubmenuRequest* request = mPlib_Get_change_data_from_submenu_p();
    request->requestedIndex = 0x51;
    request->pending = TRUE;
    request->data.release.type = 1;
    request->data.release.angle = angle;
    request->data.release.item = item;
}

#define mPlib_request_main_release_creature_insect_from_submenu func_800B20A8_jp
void mPlib_request_main_release_creature_insect_from_submenu(s32 insectType) {
    PlayerSubmenuRequest* request = mPlib_Get_change_data_from_submenu_p();
    PlayerReleaseRequest* release = &request->data.releaseInsect;
    PlayerReleaseInsectRequest* insect = &release->insect;
    Actor* actor = (Actor*)get_player_actor_withoutCheck((Game_Play*)gamePT);

    request->requestedIndex = 0x51;
    request->pending = TRUE;
    release->type = 0;
    insect->position.x = actor->world.pos.x + 7.0f * sin_s(actor->shape.rot.y);
    insect->position.y = actor->world.pos.y + 13.0f;
    insect->position.z = actor->world.pos.z + 7.0f * cos_s(actor->shape.rot.y);
    insect->insectType = insectType;
}

void mPlib_request_main_wait_from_submenu(void) {
    PlayerSubmenuRequest* request = mPlib_Get_change_data_from_submenu_p();
    request->requestedIndex = 7;
    request->pending = TRUE;
}

void func_800B21A0_jp(void) {
    PlayerSubmenuRequest* request = mPlib_Get_change_data_from_submenu_p();
    request->requestedIndex = 0x59;
    request->pending = TRUE;
}

void mPlib_Set_unable_wade(s32 value) {
    common_data.unk_10A3C[0] = value;
}

s32 mPlib_Get_unable_wade(void) {
    return (s8)common_data.unk_10A3C[0];
}

s32 mPlib_Check_able_force_speak_label(Game_Play* play, Actor* label) {
    if (!PLAYER_EXISTS) {
        return FALSE;
    }
    return PLAYER_FORCE_SPEAK(play)->check(&play->state, label);
}

void mPlib_Set_able_force_speak_label(Actor* label) {
    if (PLAYER_EXISTS) {
        PLAYER_FORCE_SPEAK((Game_Play*)gamePT)->label = label;
    }
}

void mPlib_Reset_able_force_speak_label(void) {
    mPlib_Set_able_force_speak_label(NULL);
}

u8* func_800B22A4_jp(s32 index) {
    if (index >= 0 && index < 130) {
        return D_8010C0E8_jp[index];
    }
    return NULL;
}

u8* func_800B22D0_jp(s32 index) {
    if (index >= 0 && index < 130) {
        return D_8010C2F0_jp[index];
    }
    return NULL;
}

u8* func_800B22FC_jp(s32 index) {
    if (index >= 0 && index < 8) {
        u8* face = func_800B1B6C_jp((Game_Play*)gamePT);
        if (face != NULL) {
            face += index * 0x100;
            return face;
        }
    }
    return NULL;
}

u8* func_800B2350_jp(s32 index) {
    if (index >= 0 && index < 6) {
        u8* face = func_800B1B6C_jp((Game_Play*)gamePT);
        if (face != NULL) {
            face += 0x800 + index * 0x100;
            return face;
        }
    }
    return NULL;
}

s32 mPlib_request_main_invade_type1(Game_Play* play) {
    return PLAYER_REQUESTS(play)->request_main_invade_all_proc(&play->state, NATIVE_PLAYER_REQUEST_PRIORITY_2);
}

s32 mPlib_request_main_refuse_type1(Game_Play* play) {
    return PLAYER_REQUESTS(play)->request_main_refuse_all_proc(&play->state, NATIVE_PLAYER_REQUEST_PRIORITY_34);
}

s32 mPlib_request_main_wait_type3(Game_Play* play) {
    return PLAYER_REQUESTS(play)->request_main_return_demo_all_proc(&play->state, NATIVE_PLAYER_INDEX_WAIT, 3.0f, NATIVE_PLAYER_REQUEST_PRIORITY_19);
}

s32 mPlib_request_main_talk_end_type1(Game_Play* play, s32 waitDemo) {
    if (!waitDemo) {
        return PLAYER_REQUESTS(play)->request_main_return_demo_all_proc(&play->state, NATIVE_PLAYER_INDEX_WAIT, 3.0f, NATIVE_PLAYER_REQUEST_PRIORITY_19);
    }
    return mPlib_request_main_demo_wait_type1(play, FALSE, NULL);
}

s32 mPlib_request_main_talk_type1(Game_Play* play, Actor* talkActor, s32 turnFlag, s32 umbrellaFlag) {
    return PLAYER_REQUESTS(play)->request_main_talk_all_proc(&play->state, talkActor, turnFlag, -5.0f, umbrellaFlag, NATIVE_PLAYER_REQUEST_PRIORITY_19);
}

s32 mPlib_request_main_hold_type1(Game_Play* play, s32 furniture, s32 direction, const xyz_t* pos) {
    return PLAYER_REQUESTS(play)->request_main_hold_all_proc(&play->state, furniture, direction, pos, -5.0f, 1, NATIVE_PLAYER_REQUEST_PRIORITY_9);
}

s32 mPlib_request_main_recieve_wait_type1(Game_Play* play, u16 item, s32 counterFlag) {
    return PLAYER_REQUESTS(play)->request_main_recieve_wait_all_proc(&play->state, PLAYER_TALK_DATA(play)->talkActor,
        PLAYER_TALK_DATA(play)->turnFlag, get_player_actor_withoutCheck(play)->nowMainIndex, item, counterFlag, NATIVE_PLAYER_REQUEST_PRIORITY_19);
}

s32 mPlib_request_main_give_type1(Game_Play* play, u16 item, s32 mode, s32 present, s32 surface) {
    Player* player = get_player_actor_withoutCheck(play);
    s32 returnIndex = player->nowMainIndex;
    Actor* talkActor;
    s32 turnFlag;

    if (returnIndex == NATIVE_PLAYER_INDEX_TALK) {
        talkActor = ((PlayerTalkData*)(void*)&player->mainIndexData)->talkActor;
        turnFlag = ((PlayerTalkData*)(void*)&player->mainIndexData)->turnFlag;
    } else {
        talkActor = NULL;
        turnFlag = FALSE;
    }
    return PLAYER_REQUESTS(play)->request_main_give_all_proc(
        &play->state, talkActor, turnFlag, returnIndex, item, mode, present, surface, NATIVE_PLAYER_REQUEST_PRIORITY_19);
}

s32 mPlib_request_main_sitdown_type1(Game_Play* play, s32 direction, const xyz_t* pos, s32 furniture) {
    return PLAYER_REQUESTS(play)->request_main_sitdown_all_proc(&play->state, direction, pos, furniture, NATIVE_PLAYER_REQUEST_PRIORITY_2);
}

s32 mPlib_request_main_close_furniture_type1(Game_Play* play) {
    return PLAYER_REQUESTS(play)->request_main_close_furniture_all_proc(&play->state, NATIVE_PLAYER_REQUEST_PRIORITY_23);
}

s32 mPlib_request_main_lie_bed_type1(Game_Play* play, s32 direction, const xyz_t* pos, s32 headDirection, s32 furniture) {
    return PLAYER_REQUESTS(play)->request_main_lie_bed_all_proc(&play->state, direction, pos, headDirection, furniture, NATIVE_PLAYER_REQUEST_PRIORITY_9);
}

s32 mPlib_request_main_hide_type1(Game_Play* play) {
    return PLAYER_REQUESTS(play)->request_main_hide_all_proc(&play->state, NATIVE_PLAYER_REQUEST_PRIORITY_43);
}

s32 mPlib_request_main_door_type1(Game_Play* play, xyz_t* pos, s16 angle, s32 doorType, Actor* label) {
    if (PLAYER_REQUESTS(play)->request_main_door_all_proc(&play->state, pos, angle, doorType, label, 7)) {
        return TRUE;
    }
    return FALSE;
}

s32 mPlib_request_main_door_type2(Game_Play* play, xyz_t* pos, s16 angle, s32 doorType, Actor* label) {
    return PLAYER_REQUESTS(play)->request_main_door_all_proc(&play->state, pos, angle, doorType, label, NATIVE_PLAYER_REQUEST_PRIORITY_19);
}

s32 mPlib_request_main_outdoor_type1(Game_Play* play, s32 startDemo, s32 doorType) {
    return PLAYER_REQUESTS(play)->request_main_outdoor_all_proc(&play->state, startDemo, doorType, NATIVE_PLAYER_REQUEST_PRIORITY_43);
}

s32 mPlib_request_main_wash_car_type1(Game_Play* play, const xyz_t* carPos, const xyz_t* returnPos, s16 angle, Actor* controller) {
    return PLAYER_REQUESTS(play)->request_main_wash_car_all_proc(&play->state, carPos, returnPos, angle, controller, NATIVE_PLAYER_REQUEST_PRIORITY_19);
}

s32 mPlib_request_main_rotate_octagon_type1(Game_Play* play, const xyz_t* pos, s16 angle) {
    if (mPlib_get_player_actor_main_index(play) == NATIVE_PLAYER_INDEX_TALK) {
        return PLAYER_REQUESTS(play)->request_main_rotate_octagon_all_proc(&play->state, PLAYER_TALK_DATA(play)->talkActor, PLAYER_TALK_DATA(play)->turnFlag, get_player_actor_withoutCheck(play)->nowMainIndex, pos, angle, NATIVE_PLAYER_REQUEST_PRIORITY_19);
    }
    return PLAYER_REQUESTS(play)->request_main_rotate_octagon_all_proc(&play->state, NULL, FALSE, get_player_actor_withoutCheck(play)->nowMainIndex, pos, angle, NATIVE_PLAYER_REQUEST_PRIORITY_19);
}

s32 mPlib_request_main_throw_money_type1(Game_Play* play, const xyz_t* pos, s16 angle) {
    return PLAYER_REQUESTS(play)->request_main_throw_money_all_proc(&play->state, pos, angle, NATIVE_PLAYER_REQUEST_PRIORITY_19);
}

s32 mPlib_request_main_pray_type1(Game_Play* play, const xyz_t* pos, s16 angle) {
    return PLAYER_REQUESTS(play)->request_main_pray_all_proc(&play->state, pos, angle, NATIVE_PLAYER_REQUEST_PRIORITY_19);
}

s32 mPlib_request_main_mail_jump_type1(Game_Play* play, const xyz_t* pos, s16 angle) {
    return PLAYER_REQUESTS(play)->request_main_mail_jump_all_proc(&play->state, pos, angle, NATIVE_PLAYER_REQUEST_PRIORITY_9);
}

s32 mPlib_request_main_stung_bee_type1(Game_Play* play) {
    return PLAYER_REQUESTS(play)->request_main_stung_bee_all_proc(&play->state, NATIVE_PLAYER_REQUEST_PRIORITY_25);
}

s32 mPlib_request_main_shock_type1(Game_Play* play, f32 time, s16 angle, s32 axeSwing) {
    return PLAYER_REQUESTS(play)->request_main_shock_all_proc(&play->state, time, angle, FALSE, axeSwing, NATIVE_PLAYER_REQUEST_PRIORITY_14);
}

s32 mPlib_request_main_change_cloth_forNPC_type1(Game_Play* play, u16 item, s32 clothIndex) {
    return PLAYER_REQUESTS(play)->request_main_change_cloth_forNPC_proc(&play->state, item, clothIndex);
}

s32 mPlib_request_main_push_snowball_type1(Game_Play* play, void* label) {
    return PLAYER_REQUESTS(play)->request_main_push_snowball_all_proc(&play->state, label, FALSE, NATIVE_PLAYER_REQUEST_PRIORITY_2);
}

s32 mPlib_request_main_push_snowball_end_type1(Game_Play* play) {
    if (mPlib_get_player_actor_main_index(play) == NATIVE_PLAYER_INDEX_PUSH_SNOWBALL) {
        return PLAYER_REQUESTS(play)->request_main_wait_all_proc(&play->state, -5.0f, 0, NATIVE_PLAYER_REQUEST_PRIORITY_1);
    }
    return FALSE;
}

s32 mPlib_request_main_demo_wait_type1(Game_Play* play, s32 umbrellaFlag, void* label) {
    return PLAYER_REQUESTS(play)->request_main_demo_wait_all_proc(&play->state, umbrellaFlag, label, NATIVE_PLAYER_REQUEST_PRIORITY_19);
}

s32 mPlib_request_main_demo_walk_type1(Game_Play* play, f32 goalX, f32 goalZ, f32 speed, s32 waitFlag) {
    return PLAYER_REQUESTS(play)->request_main_demo_walk_all_proc(&play->state, goalX, goalZ, speed, waitFlag, NATIVE_PLAYER_REQUEST_PRIORITY_19);
}

s32 mPlib_request_main_demo_geton_train_type1(Game_Play* play, const xyz_t* pos) {
    return PLAYER_REQUESTS(play)->request_main_demo_geton_train_all_proc(&play->state, pos, -0x8000, NATIVE_PLAYER_REQUEST_PRIORITY_19);
}

s32 mPlib_request_main_demo_getoff_train_type1(Game_Play* play) {
    return PLAYER_REQUESTS(play)->request_main_demo_getoff_train_all_proc(
        &play->state, &get_player_actor_withoutCheck(play)->actor.world.pos,
        get_player_actor_withoutCheck(play)->actor.shape.rot.y, NATIVE_PLAYER_REQUEST_PRIORITY_19);
}

s32 mPlib_request_main_demo_standing_train_type1(Game_Play* play) {
    return PLAYER_REQUESTS(play)->request_main_demo_standing_train_all_proc(&play->state, NATIVE_PLAYER_REQUEST_PRIORITY_19);
}

#pragma GLOBAL_ASM("asm/jp/nonmatchings/code/m_player_lib/mPlib_check_request_main_talk_type1_priority.s")

#pragma GLOBAL_ASM("asm/jp/nonmatchings/code/m_player_lib/mPlib_check_request_main_speak_type1_priority.s")

#pragma GLOBAL_ASM("asm/jp/nonmatchings/code/m_player_lib/mPlib_check_request_main_demo_geton_boat_wade_priority.s")

#pragma GLOBAL_ASM("asm/jp/nonmatchings/code/m_player_lib/mPlib_check_request_main_door_type1_priority.s")

#pragma GLOBAL_ASM("asm/jp/nonmatchings/code/m_player_lib/mPlib_check_request_main_wade_priority.s")

#pragma GLOBAL_ASM("asm/jp/nonmatchings/code/m_player_lib/mPlib_check_request_main_demo_wade_priority.s")

#define mPlib_strength_request_main_index_priority func_800B3104_jp
s32 mPlib_strength_request_main_index_priority(Game_Play* play, s32 priority) {
    Player* player = get_player_actor_withoutCheck(play);

    s32 current = player->requestedMainIndexPriority;
    if (current < priority) {
        player->requestedMainIndexPriority = priority;
        return TRUE;
    }

    return FALSE;
}

/* GameCube mPlib_strength_request_main_wade_priority. */
s32 func_800B314C_jp(Game_Play* play) {
    s32 current = mPlib_get_player_actor_main_index(play) == 0xF;
    s32 requested;
    if (current != FALSE) {
        return TRUE;
    }
    requested = mPlib_get_player_actor_request_main_index(play) == 0xF;
    if (requested != FALSE) {
        mPlib_strength_request_main_index_priority(play, NATIVE_PLAYER_REQUEST_PRIORITY_19);
        return TRUE;
    }
    return FALSE;
}

/* GameCube mPlib_strength_request_main_demo_wade_priority. */
s32 func_800B31B4_jp(Game_Play* play) {
    s32 current = mPlib_get_player_actor_main_index(play) == 0x4F;
    s32 requested;
    if (current != FALSE) {
        return TRUE;
    }
    requested = mPlib_get_player_actor_request_main_index(play) == 0x4F;
    if (requested != FALSE) {
        mPlib_strength_request_main_index_priority(play, NATIVE_PLAYER_REQUEST_PRIORITY_19);
        return TRUE;
    }
    return FALSE;
}

/* GameCube mPlib_strength_request_main_wade_snowball_priority. */
s32 func_800B321C_jp(Game_Play* play) {
    s32 current = mPlib_get_player_actor_main_index(play) == 0x66;
    s32 requested;
    if (current != FALSE) {
        return TRUE;
    }
    requested = mPlib_get_player_actor_request_main_index(play) == 0x66;
    if (requested != FALSE) {
        mPlib_strength_request_main_index_priority(play, NATIVE_PLAYER_REQUEST_PRIORITY_19);
        return TRUE;
    }
    return FALSE;
}

s32 mPlib_strength_request_main_door_priority(Game_Play* play) {
    s32 current = mPlib_get_player_actor_main_index(play) == 0x10;
    s32 requested;
    if (current != FALSE) {
        return TRUE;
    }
    requested = mPlib_get_player_actor_request_main_index(play) == 0x10;
    if (requested != FALSE) {
        mPlib_strength_request_main_index_priority(play, NATIVE_PLAYER_REQUEST_PRIORITY_19);
        return TRUE;
    }
    return FALSE;
}

s32 mPlib_check_request_main_outdoor_priority(Game_Play* play) {
    return TRUE;
}

s32 mPlib_Check_SetOrderSubmenu(void) {
    if (mPlib_Get_change_data_from_submenu_p()->pending) {
        return TRUE;
    }
    return FALSE;
}

#pragma GLOBAL_ASM("asm/jp/nonmatchings/code/m_player_lib/func_800B3330_jp.s")

s32 mPlib_CheckScene_AbleSubmenu(void) {
    if (!PLAYER_EXISTS) {
        return FALSE;
    }
    if (!mPlib_check_DynamicLinkFile_m_player()) {
        return FALSE;
    }
    return PLAYER_CHECKS((Game_Play*)gamePT)->CheckScene_AbleSubmenu_proc();
}

#pragma GLOBAL_ASM("asm/jp/nonmatchings/code/m_player_lib/mPlib_able_submenu_type1.s")

s32 mPlib_check_priority_event_type1(Game_Play* play) {
    return PLAYER_REQUESTS(play)->check_request_main_priority_proc(&play->state, 17) > 0;
}

s32 mPlib_check_player_open_umbrella(Game_Play* play) {
    Player* player = get_player_actor_withoutCheck(play);
    T_Umbrella* umbrella = (T_Umbrella*)player->umbrellaActor;
    if (umbrella != NULL && umbrella->openedFully) {
        return TRUE;
    }
    return FALSE;
}

typedef struct PlayerOutdoorState {
    s32 isDemo;
} PlayerOutdoorState;

typedef struct PlayerDemoWaitState {
    s32 effectId;
    u32 label;
} PlayerDemoWaitState;

/* GameCube mPlib_check_player_outdoor_start; native demo-state test. */
s32 func_800B3534_jp(Game_Play* play) {
    if ((mPlib_get_player_actor_main_index(play) == 0x11) != FALSE) {
        Player* player = get_player_actor_withoutCheck(play);
        PlayerOutdoorState* state =
            (PlayerOutdoorState*)&player->mainIndexData;

        if (state->isDemo) {
            return TRUE;
        }
    }
    return FALSE;
}

/* GameCube mPlib_check_label_player_demo_wait; native demo label. */
s32 func_800B3588_jp(Game_Play* play, void* label) {
    if ((mPlib_get_player_actor_main_index(play) == 0x49) != FALSE) {
        Player* player = get_player_actor_withoutCheck(play);
        PlayerDemoWaitState* state =
            (PlayerDemoWaitState*)&player->mainIndexData;

        if (state->label == (u32)label) {
            return TRUE;
        }
    }
    return FALSE;
}

void mPlib_Set_goal_player_demo_walk(f32 goalX, f32 goalZ, f32 speed) {
    mDemo_Set_OrderValue(0, 2, (s32)goalX);
    mDemo_Set_OrderValue(0, 4, (s32)goalZ);
    mDemo_Set_OrderValue(0, 7, (s32)(speed * 100.0f));
}

void mPlib_Get_goal_player_demo_walk(f32* goalX, f32* goalZ, f32* speed) {
    *goalX = (f32)(s32)mDemo_Get_OrderValue(0, 2);
    *goalZ = (f32)(s32)mDemo_Get_OrderValue(0, 4);
    *speed = (f32)(s32)mDemo_Get_OrderValue(0, 7) * 0.01f;
}

void mPlib_Set_continue_player_after_demo_walk(s32 value) {
    mDemo_Set_OrderValue(0, 8, value);
}

s32 mPlib_Get_continue_player_after_demo_walk(void) {
    return mDemo_Get_OrderValue(0, 8);
}

void mPlib_Set_end_player_demo_walk(s32 value) {
    mDemo_Set_OrderValue(0, 9, value);
}

s32 mPlib_Get_end_player_demo_walk(void) {
    return mDemo_Get_OrderValue(0, 9);
}

s32 mPlib_Get_space_putin_item(void) {
    return mPr_GetPossessionItemIdxWithCond(common_data.privateInfo, EMPTY_NO, mPr_ITEM_COND_NORMAL);
}

#define mPlib_Get_space_putin_item_forTICKET func_800B37AC_jp

s32 mPlib_Get_space_putin_item_forTICKET(u16* item_p) {
    u16 item = *item_p;
    if (((item & 0xF000) >> 12) == 2 && ((item & 0xF00) >> 8) == 0xC) {
        s32 month = (item >> 3) & 0xF;
        s32 count = item & 7;
        s32 begin = 0x2C00 | (month << 3);
        s32 end = begin - count + 4;
        s32 idx = mPr_GetPossessionItemIdxKindWithCond(common_data.privateInfo, begin, end, mPr_ITEM_COND_NORMAL);
        if (idx >= 0) {
            *item_p = common_data.privateInfo->inventory.pockets[idx] + count + 1;
            return idx;
        }
    }
    return mPlib_Get_space_putin_item();
}

/* GameCube mPlib_able_player_warp_forEvent; native player state indices. */
#define mPlib_able_player_warp_forEvent func_800B3864_jp
s32 mPlib_able_player_warp_forEvent(void) {
    if (mPlib_check_DynamicLinkFile_m_player() == FALSE) {
        return FALSE;
    }
    if (mPlib_check_player_warp_forEvent()) {
        return FALSE;
    }
    if (mEv_CheckFirstIntro()) {
        return FALSE;
    }
    if ((s8)PLAYER_EXISTS == FALSE) {
        return FALSE;
    }
    if (common_data.paymentType != 0) {
        return FALSE;
    }
    if ((s8)common_data.unk_10A3C[1] != FALSE) {
        return FALSE;
    }
    if (mPlib_Check_SetOrderSubmenu()) {
        return FALSE;
    }
    if (func_800B3330_jp()) {
        return FALSE;
    }
    if (mPlib_check_priority_event_type1((Game_Play*)gamePT)) {
        if (PLAYER_CHECKS((Game_Play*)gamePT)->check_cancel_event_without_priority_proc(gamePT)) {
            return FALSE;
        }
        return TRUE;
    }
    if ((mPlib_get_player_actor_main_index((Game_Play*)gamePT) == 0x33) != FALSE ||
        (mPlib_get_player_actor_main_index((Game_Play*)gamePT) == 0x29) != FALSE ||
        (mPlib_get_player_actor_main_index((Game_Play*)gamePT) == 0x2A) != FALSE ||
        (mPlib_get_player_actor_main_index((Game_Play*)gamePT) == 0x13) != FALSE ||
        (mPlib_get_player_actor_main_index((Game_Play*)gamePT) == 0x23) != FALSE ||
        (mPlib_get_player_actor_main_index((Game_Play*)gamePT) == 0x1B) != FALSE ||
        (mPlib_get_player_actor_main_index((Game_Play*)gamePT) == 0x5C) != FALSE) {
        Player* player = get_player_actor_withoutCheck((Game_Play*)gamePT);
        s32 requestChanged = player->requestedMainIndexChanged;
        if (requestChanged == FALSE) {
            return TRUE;
        }
    }
    return FALSE;
}

s32 mPlib_request_player_warp_forEvent(void) {
    PLAYER_WARP_REQUEST = TRUE;
    return TRUE;
}

s32 mPlib_cancel_player_warp_forEvent(void) {
    PLAYER_WARP_REQUEST = FALSE;
    return TRUE;
}

s32 mPlib_check_player_warp_forEvent(void) {
    return PLAYER_WARP_REQUEST;
}

s32 mPlib_Check_HitAxe(xyz_t* pos) {
    return CURRENT_CHECKS->Check_HitAxe_proc(&CURRENT_PLAYER->actor, pos);
}

s32 mPlib_Check_VibUnit_OneFrame(const xyz_t* pos) {
    return CURRENT_CHECKS->Check_VibUnit_OneFrame_proc(&CURRENT_PLAYER->actor, pos);
}

s32 mPlib_Check_StopNet(xyz_t* pos) {
    return CURRENT_CHECKS->Check_StopNet_proc(CURRENT_PLAYER, pos);
}

Actor* mPlib_Get_item_net_catch_label(void) {
    return (Actor*)CURRENT_CHECKS->Get_item_net_catch_label_proc(CURRENT_PLAYER);
}

s32 mPlib_Change_item_net_catch_label(s32 label, s32 type) {
    return CURRENT_CHECKS->Change_item_net_catch_label_proc(CURRENT_PLAYER, label, (s8)type);
}

s32 mPlib_Check_HitScoop(xyz_t* pos) {
    return CURRENT_CHECKS->Check_HitScoop_proc(&CURRENT_PLAYER->actor, pos);
}

s32 mPlib_Check_DigScoop(xyz_t* pos) {
    return CURRENT_CHECKS->Check_DigScoop_proc(&CURRENT_PLAYER->actor, pos);
}

s32 mPlib_Get_address_able_display(void) {
    return CURRENT_PLAYER->addressAbleDisplay;
}

Actor* mPlib_Search_exist_npc_or_psnowman_inCircle_forScoop(Game_Play* play, const xyz_t* pos, f32 radiusSq) {
    Actor* actor;
    f32 x = pos->x;
    f32 z = pos->z;

    actor = play->actorInfo.actorLists[ACTOR_PART_NPC].head;
    for (; actor != NULL; actor = actor->next) {
        f32 dx = actor->world.pos.x - x;
        f32 dz = actor->world.pos.z - z;
        if (func_800DADAC_jp(dx, dz) < radiusSq) {
            if (((Npc*)actor)->hideFlag == FALSE) {
                return actor;
            }
        }
    }

    actor = play->actorInfo.actorLists[ACTOR_PART_4].head;
    for (; actor != NULL; actor = actor->next) {
        if (actor->name == ACTOR_PSNOWMAN) {
            f32 dx = actor->world.pos.x - x;
            f32 dz = actor->world.pos.z - z;
            if (func_800DADAC_jp(dx, dz) < radiusSq) {
                return actor;
            }
        }
    }
    return NULL;
}

#pragma GLOBAL_ASM("asm/jp/nonmatchings/code/m_player_lib/func_800B3DD0_jp.s")

Actor* mPlib_Search_exist_ball_forScoop(Game_Play* play, const xyz_t* pos) {
    Actor* actor = play->actorInfo.actorLists[ACTOR_PART_4].head;
    f32 x = pos->x;
    f32 y = pos->y;
    f32 z = pos->z;

    for (; actor != NULL; actor = actor->next) {
        if (actor->name == ACTOR_BALL) {
            xyz_t* actorPos = &actor->world.pos;
            f32 dy = actorPos->y - y;
            f32 absY = dy >= 0.0f ? dy : -dy;
            if (absY <= 20.0f) {
                f32 dx = actorPos->x - x;
                f32 dz = actorPos->z - z;
                f32 radius = 39.0f;
                if (func_800DADAC_jp(dx, dz) < radius * radius) {
                    return actor;
                }
            }
        }
    }
    return NULL;
}

#pragma GLOBAL_ASM("asm/jp/nonmatchings/code/m_player_lib/func_800B4038_jp.s")

#pragma GLOBAL_ASM("asm/jp/nonmatchings/code/m_player_lib/func_800B553C_jp.s")

s32 mPlib_Check_RotateOctagon(void) {
    return CURRENT_CHECKS->Check_RotateOctagon_proc(gamePT);
}

#pragma GLOBAL_ASM("asm/jp/nonmatchings/code/m_player_lib/func_800B55D0_jp.s")

#pragma GLOBAL_ASM("asm/jp/nonmatchings/code/m_player_lib/func_800B5620_jp.s")

s32 func_800B5678_jp(void) {
    s32 kind = CURRENT_PLAYER->itemKind;
    return kind >= 0;
}

void mPlib_Set_able_hand_all_item_in_demo(s8 value) {
    CURRENT_PLAYER->ableHandAllItemInDemo = value;
}

s32 mPlib_Get_status_for_bee(void) {
    return CURRENT_CHECKS->Get_status_for_bee_proc(CURRENT_PLAYER);
}

s32 mPlib_Check_end_stung_bee(void) {
    return CURRENT_CHECKS->Check_end_stung_bee_proc(&CURRENT_PLAYER->actor);
}

s32 mPlib_Check_Label_main_push_snowball(void* label) {
    return CURRENT_CHECKS->Check_Label_main_push_snowball_proc(gamePT, label);
}

s32 mPlib_Check_Label_main_wade_snowball(void* label) {
    return CURRENT_CHECKS->Check_Label_main_wade_snowball_proc(gamePT, label);
}

s32 mPlib_Set_ScrollDemo_forWade_snowball(s32 dir, const xyz_t* dist) {
    return CURRENT_CHECKS->Set_ScrollDemo_forWade_snowball_proc(&CURRENT_PLAYER->actor, dir, dist);
}

s32 mPlib_GetSnowballPos_forWadeSnowball(xyz_t* pos) {
    return CURRENT_CHECKS->GetSnowballPos_forWadeSnowball_proc(&CURRENT_PLAYER->actor, pos);
}

s32 mPlib_CheckCondition_forWadeSnowball(const xyz_t* pos, s16 angle) {
    return CURRENT_CHECKS->CheckCondition_forWadeSnowball_proc(gamePT, pos, angle);
}

s32 mPlib_SetParam_for_push_snowball(const xyz_t* pos, s16 angle, f32 speed) {
    return CURRENT_CHECKS->SetParam_for_push_snowball_proc(gamePT, pos, angle, speed);
}

void mPlib_Set_crash_snowball_for_wade(s32 value) {
    *(s32*)(void*)&CURRENT_PLAYER->unk_114F[0x1198 - 0x114F] = value;
}

PlayerControllerData* mPlib_Get_controller_data_for_title_demo_p(void) {
    return &controller_data_for_title_demo;
}

void mPlib_Clear_controller_data_for_title_demo(void) {
    bzero(&controller_data_for_title_demo, sizeof(controller_data_for_title_demo));
    B_8014399C_jp = 0x2000;
}

#pragma GLOBAL_ASM("asm/jp/nonmatchings/code/m_player_lib/func_800B5980_jp.s")

void mPlib_SetData2_controller_data_for_title_demo(u16 item) {
    B_8014399C_jp = item;
}

extern s8 D_8010C538_jp[];

/* GameCube mPlib_Check_CorrectPlayerPos_forEvent. */
s32 func_800B5AB8_jp(void) {
    if (PLAYER_EXISTS) {
        s32 index = CURRENT_PLAYER->nowMainIndex;
        s32 valid = index >= 0 && index < 0x69;
        if (valid != FALSE) {
            return D_8010C538_jp[index];
        }
    }
    return FALSE;
}

s32 mPlib_Check_UKI_COMEBACK_STATUS(void) {
    if (PLAYER_EXISTS) {
        Uki* uki = (Uki*)CURRENT_PLAYER->fishingRodActor;
        if (uki != NULL) {
            return uki->status == 6;
        }
    }
    return FALSE;
}

s32 mPlib_Check_tree_shaken(const xyz_t* pos) {
    return CURRENT_CHECKS->Check_tree_shaken_proc(&CURRENT_PLAYER->actor, pos);
}

s32 mPlib_Check_tree_shaken_little(xyz_t* pos) {
    return CURRENT_CHECKS->Check_tree_shaken_little_proc(&CURRENT_PLAYER->actor, pos);
}

s32 mPlib_Check_tree_shaken_big(xyz_t* pos) {
    return CURRENT_CHECKS->Check_tree_shaken_big_proc(&CURRENT_PLAYER->actor, pos);
}

u16 mPlib_Get_itemNo_forWindow(void) {
    if (!PLAYER_EXISTS) {
        return EMPTY_NO;
    }
    if (!SubmenuArea_IsPlayer()) {
        return EMPTY_NO;
    }
    return CURRENT_CHECKS->Get_itemNo_forWindow_proc(&CURRENT_PLAYER->actor);
}

s32 mPlib_able_birth_bee(void) {
    if (mEv_CheckFirstIntro() != FALSE || common_data.unk_10A68 != FALSE || common_data.unk_10A39 != FALSE || mEv_CheckTitleDemo() > 0) {
        return FALSE;
    }
    return TRUE;
}

s32 mPlib_check_able_change_camera_normal_index(void) {
    if (!PLAYER_EXISTS) {
        return FALSE;
    }
    if (!SubmenuArea_IsPlayer()) {
        return FALSE;
    }
    return CURRENT_CHECKS->check_able_change_camera_normal_index_proc(&CURRENT_PLAYER->actor);
}

#pragma GLOBAL_ASM("asm/jp/nonmatchings/code/m_player_lib/func_800B5DA8_jp.s")

#pragma GLOBAL_ASM("asm/jp/nonmatchings/code/m_player_lib/func_800B5DEC_jp.s")

#pragma GLOBAL_ASM("asm/jp/nonmatchings/code/m_player_lib/func_800B5E30_jp.s")

#pragma GLOBAL_ASM("asm/jp/nonmatchings/code/m_player_lib/func_800B5EA4_jp.s")

s32 mPlib_check_player_actor_main_index_OutDoorMove(Game_Play* play) {
    if (mPlib_get_player_actor_main_index(play) == 0x0 ||
        mPlib_get_player_actor_main_index(play) == 0x1 ||
        mPlib_get_player_actor_main_index(play) == 0x11 ||
        mPlib_get_player_actor_main_index(play) == 0x67 ||
        mPlib_get_player_actor_main_index(play) == 0x5 ||
        mPlib_get_player_actor_main_index(play) == 0x6 ||
        mPlib_get_player_actor_main_index(play) == 0x47) {
        return TRUE;
    }
    return FALSE;
}

s32 mPlib_check_player_actor_main_index_OutDoorMove2(Game_Play* play) {
    if (mPlib_get_player_actor_main_index(play) == 0x0 ||
        mPlib_get_player_actor_main_index(play) == 0x1 ||
        mPlib_get_player_actor_main_index(play) == 0x11 ||
        mPlib_get_player_actor_main_index(play) == 0x5 ||
        mPlib_get_player_actor_main_index(play) == 0x67 ||
        mPlib_get_player_actor_main_index(play) == 0x47) {
        return TRUE;
    }
    return FALSE;
}

s32 mPlib_check_player_actor_main_index_AllWade(Game_Play* play) {
    if (mPlib_get_player_actor_main_index(play) == 0xf ||
        mPlib_get_player_actor_main_index(play) == 0x4f ||
        mPlib_get_player_actor_main_index(play) == 0x66) {
        return TRUE;
    }
    return FALSE;
}
