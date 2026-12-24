#include "global.h"
#include "m_actor.h"
#include "m_player_lib.h"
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

/* Native 0x50-byte request record shared between the submenu and player. */
typedef struct PlayerSubmenuRequest {
    s32 requestedIndex;
    s32 pending;
    union {
        struct {
            xyz_t position;
            u16 item;
            s32 mode;
            s32 present;
            s32 surface;
        } item;
        struct {
            s32 type;
            s16 angle;
            s16 item;
        } release;
        u8 unknown[0x48];
    } data;
} PlayerSubmenuRequest;

extern PlayerSubmenuRequest B_80143910_jp;

typedef char PlayerSubmenuRequestSizeCheck[(sizeof(PlayerSubmenuRequest) == 0x50) ? 1 : -1];
typedef char PlayerSubmenuRequestItemCheck[(offsetof(PlayerSubmenuRequest, data.item.item) == 0x14) ? 1 : -1];
typedef char PlayerSubmenuRequestReleaseCheck[(offsetof(PlayerSubmenuRequest, data.release.angle) == 0xC) ? 1 : -1];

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

#pragma GLOBAL_ASM("asm/jp/nonmatchings/code/m_player_lib/func_800B1264_jp.s")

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

#pragma GLOBAL_ASM("asm/jp/nonmatchings/code/m_player_lib/func_800B14BC_jp.s")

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

#pragma GLOBAL_ASM("asm/jp/nonmatchings/code/m_player_lib/func_800B1614_jp.s")

u8* func_800B1650_jp(s32 index) {
    return D_B8B000 + func_800B1614_jp(index);
}

#pragma GLOBAL_ASM("asm/jp/nonmatchings/code/m_player_lib/func_800B167C_jp.s")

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

#pragma GLOBAL_ASM("asm/jp/nonmatchings/code/m_player_lib/func_800B1784_jp.s")

#pragma GLOBAL_ASM("asm/jp/nonmatchings/code/m_player_lib/func_800B1838_jp.s")

#pragma GLOBAL_ASM("asm/jp/nonmatchings/code/m_player_lib/func_800B190C_jp.s")

u32 func_800B1944_jp(void) {
    D_8010C0D0_jp ^= 1;
    return D_8010C0D0_jp;
}

#pragma GLOBAL_ASM("asm/jp/nonmatchings/code/m_player_lib/func_800B1960_jp.s")

#pragma GLOBAL_ASM("asm/jp/nonmatchings/code/m_player_lib/func_800B19C4_jp.s")

#pragma GLOBAL_ASM("asm/jp/nonmatchings/code/m_player_lib/func_800B1A28_jp.s")

#pragma GLOBAL_ASM("asm/jp/nonmatchings/code/m_player_lib/func_800B1A60_jp.s")

#pragma GLOBAL_ASM("asm/jp/nonmatchings/code/m_player_lib/mPlib_Object_Exchange_keep_Player_dt.s")

#pragma GLOBAL_ASM("asm/jp/nonmatchings/code/m_player_lib/func_800B1AE0_jp.s")

#pragma GLOBAL_ASM("asm/jp/nonmatchings/code/m_player_lib/func_800B1B3C_jp.s")

#pragma GLOBAL_ASM("asm/jp/nonmatchings/code/m_player_lib/func_800B1B6C_jp.s")

#pragma GLOBAL_ASM("asm/jp/nonmatchings/code/m_player_lib/func_800B1BB8_jp.s")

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

#pragma GLOBAL_ASM("asm/jp/nonmatchings/code/m_player_lib/func_800B1D14_jp.s")

#pragma GLOBAL_ASM("asm/jp/nonmatchings/code/m_player_lib/func_800B1D40_jp.s")

u8* func_800B1D68_jp(s32 index) {
    return D_B36000 + func_800B1264_jp(index);
}

#pragma GLOBAL_ASM("asm/jp/nonmatchings/code/m_player_lib/func_800B1D94_jp.s")

#pragma GLOBAL_ASM("asm/jp/nonmatchings/code/m_player_lib/func_800B1DE8_jp.s")

void mPlib_change_player_cloth_info(PrivateCloth* cloth, u16 item) {
    cloth->item = item;
    cloth->id = item - 0x2400;
}

void mPlib_change_player_cloth_info_lv2(PrivateInfo* priv, u16 item) {
    mPlib_change_player_cloth_info(&priv->cloth, item);
}

#pragma GLOBAL_ASM("asm/jp/nonmatchings/code/m_player_lib/mPlib_Load_PlayerTexAndPallet.s")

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

#pragma GLOBAL_ASM("asm/jp/nonmatchings/code/m_player_lib/func_800B20A8_jp.s")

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

#pragma GLOBAL_ASM("asm/jp/nonmatchings/code/m_player_lib/mPlib_Check_able_force_speak_label.s")

#pragma GLOBAL_ASM("asm/jp/nonmatchings/code/m_player_lib/func_800B2244_jp.s")

#pragma GLOBAL_ASM("asm/jp/nonmatchings/code/m_player_lib/func_800B2284_jp.s")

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

#pragma GLOBAL_ASM("asm/jp/nonmatchings/code/m_player_lib/func_800B22FC_jp.s")

#pragma GLOBAL_ASM("asm/jp/nonmatchings/code/m_player_lib/func_800B2350_jp.s")

#pragma GLOBAL_ASM("asm/jp/nonmatchings/code/m_player_lib/mPlib_request_main_invade_type1.s")

#pragma GLOBAL_ASM("asm/jp/nonmatchings/code/m_player_lib/mPlib_request_main_refuse_type1.s")

#pragma GLOBAL_ASM("asm/jp/nonmatchings/code/m_player_lib/mPlib_request_main_wait_type3.s")

#pragma GLOBAL_ASM("asm/jp/nonmatchings/code/m_player_lib/mPlib_request_main_talk_end_type1.s")

#pragma GLOBAL_ASM("asm/jp/nonmatchings/code/m_player_lib/mPlib_request_main_talk_type1.s")

#pragma GLOBAL_ASM("asm/jp/nonmatchings/code/m_player_lib/func_800B24F8_jp.s")

#pragma GLOBAL_ASM("asm/jp/nonmatchings/code/m_player_lib/func_800B255C_jp.s")

#pragma GLOBAL_ASM("asm/jp/nonmatchings/code/m_player_lib/func_800B25F4_jp.s")

#pragma GLOBAL_ASM("asm/jp/nonmatchings/code/m_player_lib/func_800B2698_jp.s")

#pragma GLOBAL_ASM("asm/jp/nonmatchings/code/m_player_lib/func_800B26E8_jp.s")

#pragma GLOBAL_ASM("asm/jp/nonmatchings/code/m_player_lib/func_800B2720_jp.s")

#pragma GLOBAL_ASM("asm/jp/nonmatchings/code/m_player_lib/func_800B2778_jp.s")

#pragma GLOBAL_ASM("asm/jp/nonmatchings/code/m_player_lib/mPlib_request_main_door_type1.s")

#pragma GLOBAL_ASM("asm/jp/nonmatchings/code/m_player_lib/mPlib_request_main_door_type2.s")

#pragma GLOBAL_ASM("asm/jp/nonmatchings/code/m_player_lib/func_800B286C_jp.s")

#pragma GLOBAL_ASM("asm/jp/nonmatchings/code/m_player_lib/func_800B28B0_jp.s")

#pragma GLOBAL_ASM("asm/jp/nonmatchings/code/m_player_lib/func_800B2908_jp.s")

#pragma GLOBAL_ASM("asm/jp/nonmatchings/code/m_player_lib/func_800B2A04_jp.s")

#pragma GLOBAL_ASM("asm/jp/nonmatchings/code/m_player_lib/func_800B2A48_jp.s")

#pragma GLOBAL_ASM("asm/jp/nonmatchings/code/m_player_lib/func_800B2A8C_jp.s")

#pragma GLOBAL_ASM("asm/jp/nonmatchings/code/m_player_lib/func_800B2AD0_jp.s")

#pragma GLOBAL_ASM("asm/jp/nonmatchings/code/m_player_lib/func_800B2B08_jp.s")

#pragma GLOBAL_ASM("asm/jp/nonmatchings/code/m_player_lib/func_800B2B60_jp.s")

#pragma GLOBAL_ASM("asm/jp/nonmatchings/code/m_player_lib/func_800B2BA0_jp.s")

#pragma GLOBAL_ASM("asm/jp/nonmatchings/code/m_player_lib/func_800B2BE0_jp.s")

#pragma GLOBAL_ASM("asm/jp/nonmatchings/code/m_player_lib/func_800B2C3C_jp.s")

#pragma GLOBAL_ASM("asm/jp/nonmatchings/code/m_player_lib/func_800B2C80_jp.s")

#pragma GLOBAL_ASM("asm/jp/nonmatchings/code/m_player_lib/func_800B2CD8_jp.s")

#pragma GLOBAL_ASM("asm/jp/nonmatchings/code/m_player_lib/func_800B2D18_jp.s")

#pragma GLOBAL_ASM("asm/jp/nonmatchings/code/m_player_lib/func_800B2D74_jp.s")

#pragma GLOBAL_ASM("asm/jp/nonmatchings/code/m_player_lib/mPlib_check_request_main_talk_type1_priority.s")

#pragma GLOBAL_ASM("asm/jp/nonmatchings/code/m_player_lib/mPlib_check_request_main_speak_type1_priority.s")

#pragma GLOBAL_ASM("asm/jp/nonmatchings/code/m_player_lib/mPlib_check_request_main_demo_geton_boat_wade_priority.s")

#pragma GLOBAL_ASM("asm/jp/nonmatchings/code/m_player_lib/mPlib_check_request_main_door_type1_priority.s")

#pragma GLOBAL_ASM("asm/jp/nonmatchings/code/m_player_lib/mPlib_check_request_main_wade_priority.s")

#pragma GLOBAL_ASM("asm/jp/nonmatchings/code/m_player_lib/mPlib_check_request_main_demo_wade_priority.s")

#pragma GLOBAL_ASM("asm/jp/nonmatchings/code/m_player_lib/func_800B3104_jp.s")

#pragma GLOBAL_ASM("asm/jp/nonmatchings/code/m_player_lib/func_800B314C_jp.s")

#pragma GLOBAL_ASM("asm/jp/nonmatchings/code/m_player_lib/func_800B31B4_jp.s")

#pragma GLOBAL_ASM("asm/jp/nonmatchings/code/m_player_lib/func_800B321C_jp.s")

#pragma GLOBAL_ASM("asm/jp/nonmatchings/code/m_player_lib/mPlib_strength_request_main_door_priority.s")

#pragma GLOBAL_ASM("asm/jp/nonmatchings/code/m_player_lib/mPlib_check_request_main_outdoor_priority.s")

#pragma GLOBAL_ASM("asm/jp/nonmatchings/code/m_player_lib/func_800B32FC_jp.s")

#pragma GLOBAL_ASM("asm/jp/nonmatchings/code/m_player_lib/func_800B3330_jp.s")

#pragma GLOBAL_ASM("asm/jp/nonmatchings/code/m_player_lib/func_800B33AC_jp.s")

#pragma GLOBAL_ASM("asm/jp/nonmatchings/code/m_player_lib/mPlib_able_submenu_type1.s")

#pragma GLOBAL_ASM("asm/jp/nonmatchings/code/m_player_lib/func_800B34B8_jp.s")

#pragma GLOBAL_ASM("asm/jp/nonmatchings/code/m_player_lib/mPlib_check_player_open_umbrella.s")

#pragma GLOBAL_ASM("asm/jp/nonmatchings/code/m_player_lib/func_800B3534_jp.s")

#pragma GLOBAL_ASM("asm/jp/nonmatchings/code/m_player_lib/func_800B3588_jp.s")

#pragma GLOBAL_ASM("asm/jp/nonmatchings/code/m_player_lib/func_800B35E4_jp.s")

#pragma GLOBAL_ASM("asm/jp/nonmatchings/code/m_player_lib/func_800B3660_jp.s")

#pragma GLOBAL_ASM("asm/jp/nonmatchings/code/m_player_lib/func_800B36E0_jp.s")

#pragma GLOBAL_ASM("asm/jp/nonmatchings/code/m_player_lib/func_800B370C_jp.s")

#pragma GLOBAL_ASM("asm/jp/nonmatchings/code/m_player_lib/func_800B3730_jp.s")

#pragma GLOBAL_ASM("asm/jp/nonmatchings/code/m_player_lib/func_800B375C_jp.s")

#pragma GLOBAL_ASM("asm/jp/nonmatchings/code/m_player_lib/func_800B3780_jp.s")

#pragma GLOBAL_ASM("asm/jp/nonmatchings/code/m_player_lib/func_800B37AC_jp.s")

#pragma GLOBAL_ASM("asm/jp/nonmatchings/code/m_player_lib/func_800B3864_jp.s")

#pragma GLOBAL_ASM("asm/jp/nonmatchings/code/m_player_lib/func_800B3A48_jp.s")

#pragma GLOBAL_ASM("asm/jp/nonmatchings/code/m_player_lib/func_800B3A60_jp.s")

#pragma GLOBAL_ASM("asm/jp/nonmatchings/code/m_player_lib/func_800B3A74_jp.s")

#pragma GLOBAL_ASM("asm/jp/nonmatchings/code/m_player_lib/func_800B3A84_jp.s")

#pragma GLOBAL_ASM("asm/jp/nonmatchings/code/m_player_lib/func_800B3AD4_jp.s")

#pragma GLOBAL_ASM("asm/jp/nonmatchings/code/m_player_lib/func_800B3B24_jp.s")

#pragma GLOBAL_ASM("asm/jp/nonmatchings/code/m_player_lib/func_800B3B74_jp.s")

#pragma GLOBAL_ASM("asm/jp/nonmatchings/code/m_player_lib/func_800B3BBC_jp.s")

#pragma GLOBAL_ASM("asm/jp/nonmatchings/code/m_player_lib/func_800B3C14_jp.s")

#pragma GLOBAL_ASM("asm/jp/nonmatchings/code/m_player_lib/func_800B3C64_jp.s")

#pragma GLOBAL_ASM("asm/jp/nonmatchings/code/m_player_lib/func_800B3CB4_jp.s")

#pragma GLOBAL_ASM("asm/jp/nonmatchings/code/m_player_lib/func_800B3CDC_jp.s")

#pragma GLOBAL_ASM("asm/jp/nonmatchings/code/m_player_lib/func_800B3DD0_jp.s")

#pragma GLOBAL_ASM("asm/jp/nonmatchings/code/m_player_lib/func_800B3F30_jp.s")

#pragma GLOBAL_ASM("asm/jp/nonmatchings/code/m_player_lib/func_800B4038_jp.s")

#pragma GLOBAL_ASM("asm/jp/nonmatchings/code/m_player_lib/func_800B553C_jp.s")

#pragma GLOBAL_ASM("asm/jp/nonmatchings/code/m_player_lib/func_800B5598_jp.s")

#pragma GLOBAL_ASM("asm/jp/nonmatchings/code/m_player_lib/func_800B55D0_jp.s")

#pragma GLOBAL_ASM("asm/jp/nonmatchings/code/m_player_lib/func_800B5620_jp.s")

#pragma GLOBAL_ASM("asm/jp/nonmatchings/code/m_player_lib/func_800B5678_jp.s")

#pragma GLOBAL_ASM("asm/jp/nonmatchings/code/m_player_lib/mPlib_Set_able_hand_all_item_in_demo.s")

#pragma GLOBAL_ASM("asm/jp/nonmatchings/code/m_player_lib/func_800B56D0_jp.s")

#pragma GLOBAL_ASM("asm/jp/nonmatchings/code/m_player_lib/func_800B5718_jp.s")

#pragma GLOBAL_ASM("asm/jp/nonmatchings/code/m_player_lib/func_800B5760_jp.s")

#pragma GLOBAL_ASM("asm/jp/nonmatchings/code/m_player_lib/func_800B579C_jp.s")

#pragma GLOBAL_ASM("asm/jp/nonmatchings/code/m_player_lib/func_800B57D8_jp.s")

#pragma GLOBAL_ASM("asm/jp/nonmatchings/code/m_player_lib/func_800B5830_jp.s")

#pragma GLOBAL_ASM("asm/jp/nonmatchings/code/m_player_lib/func_800B5880_jp.s")

#pragma GLOBAL_ASM("asm/jp/nonmatchings/code/m_player_lib/func_800B58C4_jp.s")

#pragma GLOBAL_ASM("asm/jp/nonmatchings/code/m_player_lib/func_800B5910_jp.s")

#pragma GLOBAL_ASM("asm/jp/nonmatchings/code/m_player_lib/mPlib_Get_controller_data_for_title_demo_p.s")

#pragma GLOBAL_ASM("asm/jp/nonmatchings/code/m_player_lib/func_800B594C_jp.s")

#pragma GLOBAL_ASM("asm/jp/nonmatchings/code/m_player_lib/func_800B5980_jp.s")

#pragma GLOBAL_ASM("asm/jp/nonmatchings/code/m_player_lib/func_800B5AA0_jp.s")

#pragma GLOBAL_ASM("asm/jp/nonmatchings/code/m_player_lib/func_800B5AB8_jp.s")

#pragma GLOBAL_ASM("asm/jp/nonmatchings/code/m_player_lib/func_800B5B1C_jp.s")

#pragma GLOBAL_ASM("asm/jp/nonmatchings/code/m_player_lib/func_800B5B70_jp.s")

#pragma GLOBAL_ASM("asm/jp/nonmatchings/code/m_player_lib/mPlib_Check_tree_shaken_little.s")

#pragma GLOBAL_ASM("asm/jp/nonmatchings/code/m_player_lib/mPlib_Check_tree_shaken_big.s")

#pragma GLOBAL_ASM("asm/jp/nonmatchings/code/m_player_lib/func_800B5C60_jp.s")

#pragma GLOBAL_ASM("asm/jp/nonmatchings/code/m_player_lib/func_800B5CD4_jp.s")

#pragma GLOBAL_ASM("asm/jp/nonmatchings/code/m_player_lib/func_800B5D34_jp.s")

#pragma GLOBAL_ASM("asm/jp/nonmatchings/code/m_player_lib/func_800B5DA8_jp.s")

#pragma GLOBAL_ASM("asm/jp/nonmatchings/code/m_player_lib/func_800B5DEC_jp.s")

#pragma GLOBAL_ASM("asm/jp/nonmatchings/code/m_player_lib/func_800B5E30_jp.s")

#pragma GLOBAL_ASM("asm/jp/nonmatchings/code/m_player_lib/func_800B5EA4_jp.s")

#pragma GLOBAL_ASM("asm/jp/nonmatchings/code/m_player_lib/func_800B5F18_jp.s")

#pragma GLOBAL_ASM("asm/jp/nonmatchings/code/m_player_lib/func_800B5FD0_jp.s")

#pragma GLOBAL_ASM("asm/jp/nonmatchings/code/m_player_lib/func_800B6074_jp.s")
