#include "m_rcp.h"
#define aNPC_act_get_chg_cloth func_8099BC04_jp
#define aNPC_act_get_pull_wait func_8099BAC8_jp
#define aNPC_check_cond_to_greeting func_809A0F98_jp

#define aNPC_keep_cloth_data_area func_809965EC_jp

#include "audio.h"
#include "libc/stddef.h"
#include "libc/math.h"
#include "game.h"
#include "overlays/actors/ovl_Tools/ac_tools.h"
#include "overlays/actors/ovl_HandOverItem/ac_handOverItem.h"

#define aNPC_actor_dt func_8099FCFC_jp
#define aNPC_setupActor_proc func_809A08B0_jp
#define aNPC_actor_save_for_special func_8099FE88_jp
#define aNPC_actor_save func_8099FED8_jp

#define aNPC_actor_birth_check func_8099FF40_jp
#define aNPC_set_start_pos func_8099F710_jp
#define aNPC_dma_draw_data_proc func_809A0AB8_jp

#define aNPC_set_safe_ut func_809A0074_jp
#define aNPC_make_unitInfo_sub func_809A0114_jp
#define aNPC_make_unitInfo func_809A01B0_jp
#define aNPC_check_dma_cloth_data func_809A0654_jp
#define aNPC_setupNpc_check func_809A06F0_jp
#define aNPC_setupActor_sub func_809A07F4_jp

#define aNPC_turn_to_another_route func_8099D354_jp
#define aNPC_think_wander_decide_next func_8099E020_jp
#define aNPC_love_player func_8099D940_jp
#define aNPC_hate_player func_8099D594_jp
#define aNPC_think_chk_interrupt_proc func_8099DE30_jp
#define aNPC_think_exit_wait_decide_next_act_idx func_8099E77C_jp
#define aNPC_think_exit_wait_setup_exit_info func_8099E8A8_jp
#define aNPC_think_exit_wait_chk_interrupt func_8099E908_jp
#define aNPC_think_exit_wait_main_proc func_8099E980_jp
#define aNPC_think_exit_wait_init_proc func_8099EA14_jp
#define aNPC_think_exit_wait_proc func_8099EA74_jp
#define aNPC_think_into_room_main_proc func_8099EAA4_jp
#define aNPC_think_into_room_proc func_8099EBC8_jp

#define aNPC_chk_request_act func_8099C478_jp
#define aNPC_avoid_obstacle func_8099D4E8_jp
#define aNPC_think_out_of_room_route_check func_8099E4BC_jp
#define aNPC_think_out_of_room_chk_interrupt func_8099E5B4_jp
#define aNPC_think_out_of_room_main_proc func_8099E668_jp
#define aNPC_field_schedule_main_proc func_8099EDB8_jp
#define aNPC_in_house_schedule_main_proc func_8099EF28_jp
#define aNPC_set_request_act func_8099C578_jp
#define aNPC_think_out_of_room_init_proc func_8099E708_jp
#define aNPC_think_out_of_room_proc func_8099E74C_jp
#define aNPC_think_init_proc func_8099EC1C_jp
#define aNPC_think_main_proc func_8099EC68_jp
#define aNPC_field_schedule_think_init func_8099ED88_jp
#define aNPC_field_schedule_init_proc func_8099EE5C_jp
#define aNPC_field_schedule_proc func_8099EEC8_jp
#define aNPC_in_house_schedule_think_init func_8099EEF8_jp

#define aNPC_talk_end_check func_8099B064_jp
#define aNPC_act_talk_wait func_8099B168_jp
#define aNPC_act_trans_init_proc func_8099B7C8_jp
#define aNPC_act_get_init_proc func_8099BE0C_jp
#define aNPC_talk_demo_proc func_8099B030_jp
#define aNPC_act_talk_turn func_8099B130_jp
#define aNPC_act_talk func_8099B25C_jp
#define aNPC_act_talk_main_proc func_8099B2B0_jp
#define aNPC_act_talk_init_proc func_8099B2E4_jp
#define aNPC_act_talk_proc func_8099B358_jp

typedef struct NpcDrawJointView {
    Actor actor;
    u8 unk_174[0x848 - 0x174];
    ToolActor* leftTool;
    xyz_t leftHandPosition;
    u8 unk_858[8];
    ToolActor* rightTool;
    xyz_t rightHandPosition;
    u8 unk_870[0x18];
    xyz_t feet[2];
} NpcDrawJointView;

typedef struct NpcFaceFrame {
    u8 texture;
    u8 duration;
} NpcFaceFrame;

typedef struct NpcFaceSequence {
    u8 type;
    u8 previousType;
    u8 pattern;
    u8 framesLeft;
    u8 texture;
    u8 ticksLeft;
    s8 stoppedTexture;
    u8 loopsLeft;
} NpcFaceSequence;

struct NpcFollowTimerView;
#include "m_demo.h"
#include "m_event.h"
#include "c_keyframe.h"
#include "sys_math_atan.h"
#include "sys_matrix.h"
#include "ac_npc2.h"
#include "overlays/actors/ovl_Npc/ac_npc.h"
#include "m_lib.h"
#include "m_scene.h"
#include "m_malloc.h"
#include "sys_math.h"
#include "m_npc.h"
#include "m_npc_schedule.h"
#include "m_player_lib.h"
#include "6A5B00.h"
#include "m_actor_dlftbls.h"
#include "m_object.h"
#include "m_std_dma.h"
#include "overlays/gamestates/ovl_play/m_play.h"

void func_80545034(Actor* thisx, Game_Play* game_play);
void func_805453b8(Actor* thisx, Game_Play* game_play);
void func_80545604(Actor* thisx, Game_Play* game_play);

#if 0
ActorProfile Npc2_Profile = {
    /* */ ACTOR_NPC,
    /* */ ACTOR_PART_7,
    /* */ ACTOR_FLAG_10 | ACTOR_FLAG_20,
    /* */ 0x0000,
    /* */ GAMEPLAY_KEEP,
    /* */ sizeof(Npc2),
    /* */ func_80545034,
    /* */ func_805453b8,
    /* */ func_80545604,
    /* */ (void*)none_proc1,
    /* */ NULL,
};
#endif

/* Animation-triggered effects in the native NPC2 draw path. */
#include "m_npc_frame.h"


void func_80999AEC_jp(Game_Play*, NpcFrameView*, s32, s16, s16);

/* Shared GameCube roles, retaining the original native linker symbols. */
#define aNPC_set_over_friendship func_80999244_jp
#define aNPC_angle_calc func_8099941C_jp
#define aNPC_set_shadow_pos func_80999798_jp
#define aNPC_set_chn_base func_80999818_jp
#define aNPC_set_left_hand_item func_80999A0C_jp
#define aNPC_setupAction func_80999508_jp
#define aNPC_BGcheck func_8099910C_jp
#define aNPC_actor_draw_before func_8099991C_jp
#define aNPC_set_right_hand_item func_80999968_jp
#define aNPC_set_foot_eff func_80999AA4_jp
#define aNPC_actor_move_hide func_809995AC_jp
#define aNPC_actor_move_show_after func_80999634_jp
#define aNPC_actor_move_show_before func_809995EC_jp
#define aNPC_actor_move_show func_809996BC_jp
#define aNPC_actor_move func_8099973C_jp
#define aNPC_actor_init_for_special func_8099F458_jp
#define aNPC_act_to_point_move func_8099A80C_jp
#define aNPC_act_return_trans_item func_8099AA38_jp
#define aNPC_check_live_target func_8099A5B4_jp
#define aNPC_act_wait func_8099A5E4_jp
#define aNPC_act_anm_seq func_8099A9DC_jp
#define aNPC_trace_route func_8099A3BC_jp
#define aNPC_actor_init_common_proc func_8099F39C_jp
#define aNPC_actor_init_for_normal func_8099F40C_jp
#define aNPC_check_arrive_destination func_8099A36C_jp
#define aNPC_sleep_schedule_main_proc func_8099F064_jp
#define aNPC_takeout_right_item func_80997FC8_jp
#define aNPC_check_look_range func_80998280_jp
#define aNPC_look_target func_809982E4_jp
#define aNPC_putaway_right_item func_80997F3C_jp
#define aNPC_chk_right_hand func_809980FC_jp
#define aNPC_clear_left_hand_info func_80998180_jp
#define aNPC_chk_left_hand func_8099819C_jp
#define aNPC_set_talk_info_talk_request_check func_80998C5C_jp
#define aNPC_talk_request_event_npc func_80998CB8_jp
#define aNPC_normal_talk_request func_80998D78_jp
#define aNPC_set_talk_info_force_call func_80998DDC_jp
#define aNPC_force_talk_request func_80998E14_jp
#define aNPC_talk_request_normal_npc func_80998F44_jp
#define aNPC_talk_request_check func_80999008_jp
#define aNPC_set_be_out_home func_8099A32C_jp
#define aNPC_act_search_move func_8099A670_jp
#define aNPC_act_talk_chg_step func_8099B0E4_jp
#define aNPC_chk_talk_start func_8099C6A0_jp
#define aNPC_chk_friendship_sub func_8099DD10_jp
#define aNPC_chk_friendship func_8099DD9C_jp
#define aNPC_in_house_schedule_init_proc func_8099EFB0_jp
#define aNPC_setP_friendship func_8099F584_jp
#define aNPC_actor_save_for_normal func_8099FDE0_jp
#define aNPC_get_rev_val func_809990B0_jp
#define aNPC_change_cloth_data func_80996714_jp
#define aNPC_act_special_proc func_8099C454_jp
#define aNPC_think_special_proc func_8099EBF8_jp
#define aNPC_special_schedule_proc func_8099F260_jp

/* Known native NPC2 action prefix, not the complete 0xA44-byte actor. */
typedef struct NpcActionView {
    Actor actor;
    Animal_c* animal;
    NpcList* list;
    NpsSchedule* schedule;
    NpcEvent* event;
    s32 animationFrame;
    s32 animationState;
    u8 unk_18C[0x2C];
    f32 mainMorphCounter;
    u8 unk_1BC[0x1B8];
    f32 subMorphCounter;
    u8 unk_378[0x1B8];
    f32 blendMorphCounter;
    u8 unk_534[0x1F1];
    u8 clothChangeStep;
    u16 cloth;
    s8 clothBankIndex;
    u8 unk_729;
    u8 unk_72A[0x6E];
    s32 thinkIndex;
    u8 thinkEnd;
    u8 forceCallFlag;
    u16 forceCallTimer;
    s32 forceCallMessage;
    u8 unk_7A4[4];
    u32 interruptFlags;
    u8 scheduleType;
    u8 scheduleStep;
    u8 unk_7AE[2];
    NpsSchedule fallbackSchedule;
    u8 unk_7C0[4];
    u8 actionPriority;
    u8 actionIndex;
    u8 actionStep;
    u8 actionType;
    u8 actionMood;
    u8 actionObject;
    u16 actionObjectId;
    s16 moveX;
    s16 moveZ;
    u8 unk_7D0[4];
    u8 requestPriority;
    u8 requestAction;
    u8 requestType;
    u8 unk_7D7;
    u16 requestArgs[6];
    u8 requestUmbFlag;
    u8 unk_7E5;
    u8 requestEventType;
    u8 requestEventPriority;
    u32 requestEventData;
    xyz_t requestEventPos;
    u8 unk_7F8[4];
    u8 hidden;
    u8 hideRequest;
    u8 conditionAction;
    u8 talkCondition;
    u8 greetingFlag;
    u8 unk_801;
    u16 fatigue;
    s32 feelTimer;
    u8 unk_808[4];
    u32 demoFlags;
    u32 talkDemoFlagsSave;
    u32 greetingDemoFlagsSave;
    u8 unk_818[0x14];
    s8* friendship;
    s32 overFriendship;
    u8 unk_834[0xC];
    u8 leftHandType;
    u8 leftHandRequestType;
    u16 leftHandItem;
    u8 leftHandAfterMode;
    u8 leftHandPresent;
    u8 unk_846[2];
    Actor* leftHandActor;
    u8 unk_84C[0xC];
    u8 rightHandItemType;
    u8 rightHandRequestType;
    u8 unk_85A[5];
    u8 umbrellaType;
    ToolActor* rightHandActor;
    u8 unk_864[0x3C];
    ActorFunc moveProc;
    ActorFunc drawProc;
    Actor* palActor;
    s32 palActorIgnoreTimer;
    f32 maxSpeed;
    f32 acceleration;
    f32 deceleration;
    f32 dstPosX;
    f32 dstPosZ;
    f32 avoidPosX;
    f32 avoidPosZ;
    s16 moveTimer;
    u8 avoidDirection;
    u8 unk_8CF[0xD];
    s16 movementAngle;
    s16 movementAngleAdd;
    f32 arrivalRadiusSquared;
    Actor* moveTarget;
    s8 moveUnitX;
    s8 moveUnitZ;
    s16 bodyAngle;
    u8 overrideBodyAngle;
    u8 demoMoveTimer;
    u8 unk_8EE[2];
    ClObjPipe collider;
    f32 bgCheckRadius;
    u8 collisionFlags;
    u8 unk_911[7];
    f32 collisionCorrectionLimit;
    ActorFunc talkRequestProc;
    s32 (*talkInitProc)(Actor*, Game_Play*);
    s32 (*talkEndCheck)(Actor*, Game_Play*);
    u8 unk_928;
    u8 talkDefaultAction;
    u8 demoCode;
    u8 talkTurn;
    u8 unk_92C[4];
    s32 melody;
    u8 talkFeel;
    u8 talkMemory;
    u8 unk_936[2];
} NpcActionView;

typedef char Npc2CollisionRadiusOffsetCheck[(offsetof(NpcActionView, bgCheckRadius) == 0x90C) ? 1 : -1];
typedef char Npc2CorrectionLimitOffsetCheck[(offsetof(NpcActionView, collisionCorrectionLimit) == 0x918) ? 1 : -1];

typedef char Npc2UmbrellaTypeOffsetCheck[(offsetof(NpcActionView, umbrellaType) == 0x85F) ? 1 : -1];
typedef char Npc2RightHandTypeOffsetCheck[(offsetof(NpcActionView, rightHandItemType) == 0x858) ? 1 : -1];
typedef char Npc2RightHandRequestOffsetCheck[(offsetof(NpcActionView, rightHandRequestType) == 0x859) ? 1 : -1];
typedef char Npc2TalkRequestOffsetCheck[(offsetof(NpcActionView, talkRequestProc) == 0x91C) ? 1 : -1];
typedef char Npc2ListOffsetCheck[(offsetof(NpcActionView, list) == 0x178) ? 1 : -1];
typedef char Npc2ClothOffsetCheck[(offsetof(NpcActionView, cloth) == 0x726) ? 1 : -1];
typedef char Npc2ClothBankOffsetCheck[(offsetof(NpcActionView, clothBankIndex) == 0x728) ? 1 : -1];
typedef char Npc2RequestEventOffsetCheck[(offsetof(NpcActionView, requestEventPos) == 0x7EC) ? 1 : -1];
typedef char Npc2FriendshipOffsetCheck[(offsetof(NpcActionView, friendship) == 0x82C) ? 1 : -1];
typedef char Npc2TalkDefaultOffsetCheck[(offsetof(NpcActionView, talkDefaultAction) == 0x929) ? 1 : -1];

extern ClObjPipe_Init aNPC2_CoInfoData;
extern CollisionCheck_Status_Init aNPC2_StatusData;
#if 0
ClObjPipe_Init aNPC_CoInfoData = { { OC1_1 | OC1_TYPE_8 | OC1_TYPE_10 | OC1_TYPE_20, OC2_TYPE_20, COLSHAPE_PIPE }, { ELEM_FLAG_1 }, { { 0x14, 0x1E, 0, { 0, 0, 0 } } } };
CollisionCheck_Status_Init aNPC_StatusData = { 0, 0x14, 0x1E, 0, 50 };
#endif

typedef struct NpcClothBank {
    s16 bankIndex;
    u8 unk_02[2];
    void* dst;
    u8 unk_08[8];
    u32 allocationSize;
    DmaRequest request;
    OSMesgQueue queue;
    OSMesg message;
    u8 unk_50[4];
} NpcClothBank;

extern u8 D_B68000[];
extern u8 D_B88000[];

typedef struct NpcClothLoadEntry {
    /* 0x00 */ u8 loading;
    /* 0x01 */ u8 initFlag;
    /* 0x02 */ u8 unk_02[2];
    /* 0x04 */ u16 item;
    /* 0x06 */ s8 useCount;
    /* 0x07 */ u8 bankId;
    /* 0x08 */ NpcClothBank texture;
    /* 0x5C */ NpcClothBank palette;
} NpcClothLoadEntry; // size = 0xB0

const char RO_STR_809A3180_jp[24] = "../ac_npc_cloth.c_inc";
const char RO_STR_809A3198_jp[24] = "../ac_npc_cloth.c_inc";
const char RO_STR_809A31B0_jp[24] = "../ac_npc_cloth.c_inc";
const char RO_STR_809A31C8_jp[24] = "../ac_npc_cloth.c_inc";

s32 func_80995BF0_jp(NpcClothLoadEntry* entry, s32 index) {
    OSMesgQueue* queue;
    NpcClothBank* bank = &entry->texture;
    s32 done = 0;

    if (bank->request.vrom == 0) {
        queue = &bank->queue;

        osCreateMesgQueue(queue, &bank->message, 1);
        DmaMgr_RequestAsync(&bank->request, bank->dst, (RomOffset)D_B68000 + index * 512, 512, 0, queue,
                            NULL, RO_STR_809A3180_jp, 61);
    } else if (osRecvMesg(&bank->queue, NULL, OS_MESG_NOBLOCK) == 0) {
        done = 1;
    }
    return done;
}

s32 func_80995CAC_jp(NpcClothLoadEntry* entry, s32 index) {
    OSMesgQueue* queue;
    NpcClothBank* bank = &entry->palette;
    s32 done = 0;

    if (bank->request.vrom == 0) {
        queue = &bank->queue;

        osCreateMesgQueue(queue, &bank->message, 1);
        DmaMgr_RequestAsync(&bank->request, bank->dst, (RomOffset)D_B88000 + index * 32, 32, 0, queue,
                            NULL, RO_STR_809A3198_jp, 98);
    } else if (osRecvMesg(&bank->queue, NULL, OS_MESG_NOBLOCK) == 0) {
        done = 1;
    }
    return done;
}

void func_80995D68_jp(Actor* actor) {
    NpcClothLoadEntry* entry = (NpcClothLoadEntry*)(actor + 1);
    s32 i;
    s32 index;
    s32 done;
    s32 item;

    for (i = 0; i < 10; i++, entry++) {
        item = entry->item;
        if (item != 0 && entry->loading == 1) {
            if (((item & 0xF000) >> 12) != 2 || ((item & 0xF00) >> 8) != 4) {
                item = entry->item = 0x2400;
            }
            index = item - 0x2400;
            done = func_80995BF0_jp(entry, index);
            if (!func_80995CAC_jp(entry, index)) {
                done = 0;
            }
            if (done == 1) {
                entry->loading = 0;
            }
        }
    }
}

void func_80995E5C_jp(NpcClothLoadEntry* entry, s32 index) {
    DmaMgr_RequestSyncDebug(entry->texture.dst, (RomOffset)D_B68000 + index * 512, 512, RO_STR_809A31B0_jp, 182);
}

void func_80995EB0_jp(NpcClothLoadEntry* entry, s32 index) {
    DmaMgr_RequestSyncDebug(entry->palette.dst, (RomOffset)D_B88000 + index * 32, 32, RO_STR_809A31C8_jp, 217);
}

extern Actor* D_809A1350_jp;

void func_80995F04_jp(void) {
    Actor* control = D_809A1350_jp;
    NpcClothLoadEntry* entry = (NpcClothLoadEntry*)(control + 1);
    s32 i;
    s32 index;
    s32 item;

    for (i = 0; i < 10; i++, entry++) {
        item = entry->item;
        if (item != 0 && entry->loading == 1) {
            if (((item & 0xF000) >> 12) != 2 || ((item & 0xF00) >> 8) != 4) {
                item = entry->item = 0x2400;
            }
            index = item - 0x2400;
            func_80995E5C_jp(entry, index);
            func_80995EB0_jp(entry, index);
            entry->loading = 0;
        }
    }
}

void func_80995FE0_jp(void) {
    Actor* control = D_809A1350_jp;
    NpcClothLoadEntry* entry = (NpcClothLoadEntry*)(control + 1);
    s32 i;

    for (i = 0; i < 10; i++, entry++) {
        if (entry->bankId != 0xFF && entry->item != 0) {
            entry->loading = 1;
        } else {
            entry->item = 0;
            entry->useCount = 0;
        }
    }
}

s32 func_80996118_jp(NpcClothLoadEntry* entry, u16 item) {
    s32 i;

    for (i = 0; i < 10; i++, entry++) {
        if (entry->item == item) {
            return i;
        }
    }
    return -1;
}

s32 func_809961CC_jp(NpcClothLoadEntry* entry, u16 item) {
    s32 index = func_80996118_jp(entry, item);

    if (index != -1) {
        entry[index].initFlag = 0;
        entry[index].useCount++;
    }
    return index + 1;
}

s32 func_80996234_jp(NpcClothLoadEntry* entry) {
    s32 i;

    for (i = 0; i < 10; i++, entry++) {
        if (entry->bankId != 0xFF && entry->item == 0) {
            return i;
        }
    }
    return -1;
}

s32 func_80996328_jp(NpcClothLoadEntry* entry) {
    s32 i;

    for (i = 0; i < 10; i++, entry++) {
        if (entry->bankId != 0xFF && entry->loading == 0 && entry->initFlag == 0 && entry->useCount == 0) {
            return i;
        }
    }
    return -1;
}

void func_809964AC_jp(Actor* actor) {
    s32 index = ((NpcActionView*)actor)->clothBankIndex - 1;
    if (index >= 0) {
        Actor* control = D_809A1350_jp;
        NpcClothLoadEntry* entry = (NpcClothLoadEntry*)(control + 1);
        entry[index].useCount--;
    }
}

void func_809964EC_jp(u16 item) {
    Actor* control = D_809A1350_jp;
    NpcClothLoadEntry* entry = (NpcClothLoadEntry*)(control + 1);
    s32 i = func_80996118_jp(entry, item);

    if (i == -1) {
        i = func_80996234_jp(entry);
        if (i == -1) {
            i = func_80996328_jp(entry);
        }
        if (i != -1) {
            entry += i;
            entry->loading = 1;
            entry->initFlag = 1;
            entry->useCount = 0;
            entry->item = item;
            entry->texture.request.vrom = 0;
            entry->palette.request.vrom = 0;
        }
    }
}

s32 func_80996590_jp(u16 item) {
    s32 i;
    Actor* control = D_809A1350_jp;
    NpcClothLoadEntry* entry = (NpcClothLoadEntry*)(control + 1);
    s32 ready = 0;

    for (i = 0; i < 10; i++) {
        if (entry->item == item && entry->loading == 0) {
            ready = 1;
            break;
        }
        entry++;
    }
    return ready;
}

/* Established GameCube NPC roles on the native NPC2 overlay. Original linked names are retained. */
#define aNPC_set_act_obj func_8099A540_jp
#define aNPC_act_turn func_8099A8D4_jp
#define aNPC_act_wait_main_proc func_8099AAA4_jp
#define aNPC_act_turn_main_proc func_8099AED4_jp
#define aNPC_act_trans_set_arg_data func_8099B580_jp
#define aNPC_act_trans_move func_8099B5A8_jp
#define aNPC_act_trans_wait func_8099B674_jp
#define aNPC_act_get_move func_8099B970_jp
#define aNPC_action_proc func_8099C5F4_jp
#define aNPC_set_hide_request func_8099ED0C_jp
#define aNPC_set_schedule func_8099F2E4_jp
#define aNPC_setup_talk_end func_80998C10_jp
#define aNPC_set_avoid_pos func_80999318_jp
#define aNPC_set_dst_pos func_80999344_jp
#define aNPC_set_body_angle func_80999454_jp
#define aNPC_act_walk_main_proc func_8099ABE4_jp
#define aNPC_act_run_main_proc func_8099AD5C_jp
#define aNPC_act_turn_init_proc func_8099AF8C_jp
#define aNPC_act_get func_8099BF74_jp
#define aNPC_position_move func_809993C0_jp
#define aNPC_calc_fatigue func_809994C4_jp
#define aNPC_act_search_turn func_8099A8F8_jp
#define aNPC_act_to_point_turn func_8099A974_jp
#define aNPC_check_fatigue func_8099C730_jp
extern void aNPC_set_dst_pos(NpcActionView*, f32, f32);
extern void aNPC_act_trans_set_arg_data(NpcActionView*);
extern void aNPC_set_avoid_pos(NpcActionView*, f32, f32);
extern void aNPC_calc_fatigue(NpcActionView*);
extern void aNPC_actor_move_show(Actor*, Game_Play*);
extern void aNPC_action_proc(Actor*, Game_Play*);
extern s32 aNPC_set_request_act(NpcActionView*, u8, u8, u8, u8*);
extern u8 D_809A1320_jp[12];
extern void aNPC_set_schedule(NpcActionView*, Game_Play*);

void aNPC_keep_cloth_data_area(ObjectExchangeBank* exc) {
    Actor* control = D_809A1350_jp;
    NpcClothLoadEntry* entry = (NpcClothLoadEntry*)(control + 1);
    int bankId = exc->num;
    ObjectStatus* bank = exc->status + bankId;
    int i;
    int size = 0x220;
    for (i = 0; i < 10; i++) {
        if (mSc_secure_exchange_keep_bank(exc, 0, size) != 0) {
            entry->texture.allocationSize = size;
            entry->texture.dst = bank->segment;
            entry->palette.dst = (u8*)entry->texture.dst + 0x200;
            entry->bankId = bankId;
            bankId++;
            bank++;
        } else {
            entry->texture.dst = NULL;
            entry->palette.dst = NULL;
            entry->bankId = 0xFF;
        }
        entry->item = 0;
        entry->texture.bankIndex = -1;
        entry->palette.bankIndex = -1;
        entry->useCount = 0;
        entry->loading = FALSE;
        entry++;
    }
}


void func_809966EC_jp(void) {
    func_80995FE0_jp();
    func_80995F04_jp();
}

s32 aNPC_change_cloth_data(NpcActionView* npc) {
    Actor* control = D_809A1350_jp;
    u16 cloth = common_data.npcClothChangeItem;
    s32 ret = FALSE;
    func_809964EC_jp(cloth);
    func_80995F04_jp();
    if (func_80996590_jp(cloth) == TRUE) {
        if (((cloth & 0xF000) >> 12) != 2 || ((cloth & 0xF00) >> 8) != 4) {
            common_data.npcClothChangeItem = cloth = 0x2400;
        }
        npc->clothBankIndex = func_809961CC_jp((NpcClothLoadEntry*)(control + 1), cloth);
        ret = TRUE;
    }
    return ret;
}

typedef struct NpcMoodView {
    Actor actor;
    Animal_c* animal;
    u8 unk_178[0x694];
    u32 demoFlags;
} NpcMoodView;

s32 func_809967C4_jp(NpcMoodView* npc) {
    s32 mood = 0;

    if (!(npc->demoFlags & 0x1000)) {
        Animal_c* animal = npc->animal;

        if (animal != NULL) {
            mood = animal->mood;
        }
    }
    return mood;
}

#include "code_variables.h"

typedef struct NpcAnimEffectView {
    u8 unk_00[4];
    void* data;
} NpcAnimEffectView;

typedef struct NpcAnimDataView {
    BaseAnimationR animation;        /* 00 */
    f32 startFrame;                  /* 14 */
    f32 endFrame;                    /* 18 */
    AnimationMode mode;              /* 1C */
    f32 morphCounter;                /* 20 */
    void* eyeSequence;               /* 24 */
    s16 eyeType;                     /* 28 */
    s16 eyeStop;                     /* 2A */
    void* mouthSequence;             /* 2C */
    s16 mouthType;                   /* 30 */
    s16 mouthStop;                   /* 32 */
    s16 effectFrame;                 /* 34 */
    s16 effectType;                  /* 36 */
    NpcAnimEffectView* effect;        /* 38 */
    void* unk_3C;                    /* 3C */
} NpcAnimDataView;

typedef struct NpcAnimFaceView {
    NpcFaceSequence sequence;
    void* fixedSequence;
} NpcAnimFaceView;

typedef struct NpcAnimActorView {
    Actor actor;                     /* 000 */
    u8 unk_174[0x10];
    s32 mainFrame;                   /* 184 */
    s32 mainState;                   /* 188 */
    s32 frameChanged;                /* 18C */
    s32 subState0;                   /* 190 */
    s32 subState1;                   /* 194 */
    SkeletonInfoR main;              /* 198 */
    u8 unk_208[0x144];
    u8* mainData;                    /* 34C */
    s8 mainBank;                     /* 350 */
    u8 unk_351[3];
    SkeletonInfoR sub0;              /* 354 */
    u8 unk_3C4[0x144];
    u8* subData0;                    /* 508 */
    s8 subBank0;                     /* 50C */
    u8 unk_50D[3];
    SkeletonInfoR sub1;              /* 510 */
    u8 unk_580[0x144];
    u8* subData1;                    /* 6C4 */
    s8 subBank1;                     /* 6C8 */
    u8 unk_6C9[0x3B];
    s32 animationId;                 /* 704 */
    u8 unk_708[4];
    NpcAnimFaceView face[2];         /* 70C */
    u8 unk_724[5];
    u8 subAnimType;                  /* 729 */
    u8 unk_72A[2];
    s16 effectFrame;                 /* 72C */
    s16 effectType;                  /* 72E */
    NpcAnimEffectView* effect;        /* 730 */
    u8 unk_734[8];
    f32 frameSpeed;                  /* 73C */
    u8 unk_740[0x1E8];
    u8 talkType;                     /* 928 */
} NpcAnimActorView;

typedef char NpcAnimMainCheck[
    offsetof(NpcAnimActorView, main) == 0x198 ? 1 : -1];

typedef char NpcAnimSub0Check[
    offsetof(NpcAnimActorView, sub0) == 0x354 ? 1 : -1];

typedef char NpcAnimSub1Check[
    offsetof(NpcAnimActorView, sub1) == 0x510 ? 1 : -1];

typedef char NpcAnimFaceCheck[
    offsetof(NpcAnimActorView, face) == 0x70C ? 1 : -1];

typedef char NpcAnimTalkCheck[
    offsetof(NpcAnimActorView, talkType) == 0x928 ? 1 : -1];

typedef char NpcAnimDataCheck[
    offsetof(NpcAnimDataView, effect) == 0x38 ? 1 : -1];


typedef struct NpcAnimationBank {
    s16 id;
    s8 useCount;
    u8 unk_03[5];
} NpcAnimationBank;

typedef struct NpcAnimationBanksView {
    u8 unk_000[0x854];
    s32 objectBankIndex;
    s32 allocatedCount;
    u8* bankStorage;
    NpcAnimationBank banks[3];
} NpcAnimationBanksView;

void func_809967F4_jp(ObjectExchangeBank* exc) {
    NpcAnimationBanksView* ctrl = (NpcAnimationBanksView*)D_809A1350_jp;
    int bankId = exc->num;
    NpcAnimationBank* bank;
    int i;
    if (mSc_secure_exchange_keep_bank(exc, 0, 0x2400) != 0) {
        ctrl->objectBankIndex = bankId;
        ctrl->bankStorage = exc->status[bankId].segment;
    } else {
        ctrl->objectBankIndex = -1;
    }
    bank = ctrl->banks;
    for (i = 0; i < 3; i++) {
        bank->id = -1;
        bank->useCount = 0;
        bank++;
    }
    ctrl->allocatedCount = 0;
}



void func_80996898_jp(NpcAnimationBank* bank, s32 idx) {
    if (idx >= 0) {
        bank += idx;
        bank->useCount--;
        if (bank->useCount < 0) {
            bank->useCount = 0;
        }
    }
}



typedef struct NpcAnimationSlotsView {
    u8 unk_000[0x34C];
    u8* mainBankData;
    s8 mainBank;
    u8 unk_351[0x1B7];
    u8* subBank0Data;
    s8 subBank0;
    u8 unk_50D[0x1B7];
    u8* subBank1Data;
    s8 subBank1;
} NpcAnimationSlotsView;

void func_809968C8_jp(NpcAnimationBanksView* actor, NpcAnimationSlotsView* slots) {
    NpcAnimationBank* banks = actor->banks;

    func_80996898_jp(banks, slots->mainBank);
    func_80996898_jp(banks, slots->subBank0);
    func_80996898_jp(banks, slots->subBank1);
}

s32 func_8099691C_jp(NpcAnimationBanksView* actor, s32 id) {
    NpcAnimationBank* bank = actor->banks;
    s32 i;

    for (i = 0; i < 3; i++, bank++) {
        if (id == bank->id) {
            bank->useCount++;
            return i;
        }
    }
    return -1;
}

s32 func_80996960_jp(NpcAnimationBanksView* actor) {
    int count = actor->allocatedCount;
    NpcAnimationBank* bank;
    int i;
    if (count < 3) {
        bank = actor->banks;
        for (i = 0; i < 3; i++) {
            if (bank->id < 0) {
                bank->useCount = 0;
                actor->allocatedCount++;
                return i;
            }
            bank++;
        }
    } else {
        bank = &actor->banks[2];
        for (i = 2; i >= 0; i--) {
            if (bank->useCount == 0) {
                return i;
            }
            bank--;
        }
    }
    return -1;
}

extern u8* D_809A1B80_jp[];
extern u8 D_6000000[];

u8* func_809969E4_jp(NpcAnimationBanksView* actor, s32 slot, s32 part) {
    u32 bank = (u32)actor->bankStorage + (u32)slot * 0xC00;
    u32 off = ((u32)D_809A1B80_jp[part] - (u32)D_6000000 + 8);
    return (u8*)(bank - off);
}

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/actors/ovl_Npc2/ac_npc2/func_80996A24_jp.s")

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/actors/ovl_Npc2/ac_npc2/func_80996B54_jp.s")

typedef struct NpcAnimationBankRequest {
    NpcAnimDataView* animation;
    s32 id;
} NpcAnimationBankRequest;

s8 func_80996B54_jp(NpcAnimationBanksView* actor, NpcAnimationBankRequest* request, u8** data);

void func_80996C00_jp(NpcAnimationBanksView* actor, NpcAnimationSlotsView* slots, NpcAnimationBankRequest* main,
                      NpcAnimationBankRequest* sub0, NpcAnimationBankRequest* sub1) {
    func_809968C8_jp(actor, slots);
    slots->mainBank = func_80996B54_jp(actor, main, &slots->mainBankData);
    slots->subBank0 = func_80996B54_jp(actor, sub0, &slots->subBank0Data);
    slots->subBank1 = func_80996B54_jp(actor, sub1, &slots->subBank1Data);
}

extern u8* func_80996A24_jp(NpcAnimationBanksView*, s32, s32, s32);

void func_80996C78_jp(void) {
    NpcAnimationBanksView* ctrl = (NpcAnimationBanksView*)D_809A1350_jp;
    NpcAnimationBank* bank = ctrl->banks;
    int i;
    for (i = 0; i < 3; i++) {
        if (bank->useCount != 0) {
            func_80996A24_jp(ctrl, i, bank->id, 0);
        } else {
            bank->id = -1;
        }
        bank++;
    }
}

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/actors/ovl_Npc2/ac_npc2/func_80996D00_jp.s")

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/actors/ovl_Npc2/ac_npc2/func_80996DC8_jp.s")

extern NpcAnimationBankRequest D_809A1354_jp[];
extern NpcAnimationBankRequest D_809A1AA4_jp;
extern s32 D_809A1B58_jp[];

extern s32 func_80996D00_jp(Actor*, s32);
extern void func_80996DC8_jp(Actor*, NpcAnimDataView*);

void func_80996F14_jp(Actor* actor, s32 seqNo, s32 talkFlag) {
    NpcAnimActorView* npc = (NpcAnimActorView*)actor;
    NpcAnimationBanksView* ctrl =
        (NpcAnimationBanksView*)D_809A1350_jp;
    NpcAnimationBankRequest* mainInfo;
    NpcAnimationBankRequest* subInfo0;
    NpcAnimationBankRequest* subInfo1;
    NpcAnimDataView* mainAnim;
    NpcAnimDataView* anim0;
    NpcAnimDataView* anim1;
    f32 current;

    seqNo = func_80996D00_jp(actor, seqNo);
    mainInfo = &D_809A1354_jp[seqNo];

    if (npc->subAnimType == 0) {
        subInfo0 = mainInfo;
    } else {
        subInfo0 =
            &D_809A1354_jp[D_809A1B58_jp[npc->subAnimType]];
    }

    if (npc->talkType == 0) {
        subInfo1 = mainInfo;
    } else {
        subInfo1 = &D_809A1AA4_jp;
    }

    func_80996C00_jp(
        ctrl, (NpcAnimationSlotsView*)actor,
        mainInfo, subInfo0, subInfo1);

    SegmentBaseAddress[6] =
        (u32)npc->mainData + 0x80000000U;

    mainAnim = Lib_SegmentedToVirtual(mainInfo->animation);

    current = seqNo == npc->animationId
        ? npc->main.frameControl.currentFrame
        : mainAnim->startFrame;

    cKF_SkeletonInfo_R_init(
        &npc->main, npc->main.skeleton,
        &mainAnim->animation,
        mainAnim->startFrame, mainAnim->endFrame,
        current, npc->frameSpeed,
        mainAnim->morphCounter, mainAnim->mode, NULL);

    if (mainAnim->eyeSequence != NULL) {
        npc->face[0].fixedSequence =
            Lib_SegmentedToVirtual(mainAnim->eyeSequence);
    } else {
        npc->face[0].fixedSequence = NULL;
    }

    npc->face[0].sequence.type = mainAnim->eyeType;
    npc->face[0].sequence.stoppedTexture = mainAnim->eyeStop;

    if (mainAnim->mouthSequence != NULL) {
        npc->face[1].fixedSequence =
            Lib_SegmentedToVirtual(mainAnim->mouthSequence);
    } else {
        npc->face[1].fixedSequence = NULL;
    }

    npc->face[1].sequence.type = mainAnim->mouthType;
    npc->face[1].sequence.stoppedTexture = mainAnim->mouthStop;

    if (npc->effectType != -1 &&
        npc->effectType != mainAnim->effectType) {
        common_data.clip.unk_090->effect_kill_proc(
            npc->effectType, actor->fgName);
    }

    npc->effectType = mainAnim->effectType;
    npc->effectFrame = mainAnim->effectFrame;

    if (mainAnim->effect != NULL) {
        npc->effect = Lib_SegmentedToVirtual(mainAnim->effect);
    } else {
        npc->effect = NULL;
    }

    SegmentBaseAddress[6] =
        (u32)npc->subData0 + 0x80000000U;

    anim0 = Lib_SegmentedToVirtual(subInfo0->animation);

    cKF_SkeletonInfo_R_init(
        &npc->sub0, npc->sub0.skeleton,
        &anim0->animation,
        anim0->startFrame, anim0->endFrame,
        anim0->startFrame, npc->frameSpeed,
        anim0->morphCounter, anim0->mode, NULL);

    SegmentBaseAddress[6] =
        (u32)npc->subData1 + 0x80000000U;

    anim1 = Lib_SegmentedToVirtual(subInfo1->animation);

    cKF_SkeletonInfo_R_init(
        &npc->sub1, npc->sub1.skeleton,
        &anim1->animation,
        anim1->startFrame, anim1->endFrame,
        anim1->startFrame, npc->frameSpeed,
        anim1->morphCounter, anim1->mode, NULL);

    {
        f32 speed = 1.0f;

        if (mainAnim->mouthType == 0 &&
            mainAnim->mouthSequence == NULL &&
            talkFlag != TRUE) {
            npc->sub1.frameControl.currentFrame = 1.0f;
            speed = 0.0f;
        }

        npc->sub1.frameControl.speed = speed;
    }

    npc->animationId = seqNo;
    npc->mainState = 0;
    npc->subState0 = 0;
    npc->subState1 = 0;
    npc->mainFrame = (s32)npc->main.frameControl.currentFrame;
    npc->frameChanged = TRUE;

    func_80996DC8_jp(actor, mainAnim);
}


typedef struct NpcSoundTiming {
    s32 count;
    s32* frames;
} NpcSoundTiming;

typedef struct NpcPoseFrameView {
    Actor actor;
    u8 unk_174[0x198 - 0x174];
    FrameControl mainFrameControl;
    u8 unk_1B0[0x6CC - 0x1B0];
    NpcSoundTiming footstepTiming[2];
    s32 soundCount;
    u8 soundData[0x80C - 0x6E0];
    u32 demoFlags;
    u8 unk_810[0x888 - 0x810];
    xyz_t feet[2];
} NpcPoseFrameView;

typedef struct NpcAnimationSound {
    NpcSoundTiming timing;
    u16 soundId;
} NpcAnimationSound;

s32 func_80997240_jp(Actor* actor, NpcSoundTiming* timing) {
    s32 found = FALSE;
    s32 count = timing->count;
    s32* frame = timing->frames;
    FrameControl* control = &((NpcPoseFrameView*)actor)->mainFrameControl;

    while (count != 0) {
        if (cKF_FrameControl_passCheck_now(control, (f32)*frame) == TRUE) {
            found = TRUE;
            break;
        }
        frame++;
        count--;
    }
    return found;
}

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/actors/ovl_Npc2/ac_npc2/func_809972CC_jp.s")

void func_8099742C_jp(Actor* actor, NpcAnimationSound* sound) {
    extern s32 func_80997240_jp(Actor*, NpcSoundTiming*);
    extern void func_80997EA4_jp(Actor*, u16);

    if (func_80997240_jp(actor, &sound->timing) == TRUE) {
        func_80997EA4_jp(actor, sound->soundId);
    }
}

void func_80997470_jp(Actor* actor, Game_Play* play) {
    extern void func_809972CC_jp(Actor*, Game_Play*, xyz_t*, NpcSoundTiming*);
    extern void func_8099742C_jp(Actor*, NpcAnimationSound*);
    NpcPoseFrameView* npc = (NpcPoseFrameView*)actor;

    if (!(npc->demoFlags & 0x800)) {
        func_809972CC_jp(actor, play, &npc->feet[0], &npc->footstepTiming[0]);
        func_809972CC_jp(actor, play, &npc->feet[1], &npc->footstepTiming[1]);
    }
    {
        s32 count = npc->soundCount;
        NpcAnimationSound* sound = (NpcAnimationSound*)npc->soundData;

        while (count != 0) {
            func_8099742C_jp(actor, sound);
            sound++;
            count--;
        }
    }
}

extern s8* D_809A2348_jp[2][2];

void func_809974FC_jp(NpcAnimActorView* npc, Game_Play* play) {
    FrameControl* fc = &npc->main.frameControl;
    s32 lastCur = (s32)fc->currentFrame;
    s32 mainData = (s32)npc->mainData;
    s32 subData0 = (s32)npc->subData0;
    s32 subData1 = (s32)npc->subData1;
    s8* partTable =
        D_809A2348_jp[npc->subAnimType != 0][npc->talkType == 1];

    cKF_SkeletonInfo_R_T_combine_play(
        &npc->mainState,
        &npc->subState0,
        &npc->subState1,
        &npc->main,
        &npc->sub0,
        &npc->sub1,
        6, 6, 6,
        mainData,
        subData0,
        subData1,
        partTable);

    npc->frameChanged = lastCur != (s32)fc->currentFrame;
    npc->mainFrame = (s32)fc->currentFrame;

    func_80997470_jp(&npc->actor, play);
}


typedef struct NpcTalkAnimationView {
    Actor actor;
    u8 unk_174[0x800 - 0x174];
    u8 forceTalking;
} NpcTalkAnimationView;

s32 func_80997604_jp(Actor* actor) {
    extern s32 func_8009E6D4_jp(void);
    NpcTalkAnimationView* npc = (NpcTalkAnimationView*)actor;
    s32 active = FALSE;

    if (((mDemo_Check(DEMO_TYPE_SPEAK, actor) == TRUE || mDemo_Check(DEMO_TYPE_TALK, actor) == TRUE) &&
         func_8009E6D4_jp() == TRUE) || npc->forceTalking != 0) {
        active = TRUE;
    }
    return active;
}

NpcFaceFrame* func_8099767C_jp(s32 type, s32 pattern, s32 frame, s32 part) {
    extern NpcFaceFrame*** D_809A2478_jp[];

    return &D_809A2478_jp[part][pattern][type][frame];
}

u8 func_809976B4_jp(s32 type, s32 pattern, s32 part) {
    extern u8** D_809A24A8_jp[];

    return D_809A24A8_jp[part][pattern][type];
}

void func_809976E0_jp(NpcFaceSequence* sequence, u8 type, s32 part, s32 wait, u8 loops) {
    extern f32 D_FLT_809A24B0_jp[];
    extern NpcFaceFrame* func_8099767C_jp(s32, s32, s32, s32);
    extern u8 func_809976B4_jp(s32, s32, s32);
    u8 pattern = (u8)(fqrand() * D_FLT_809A24B0_jp[part]);
    NpcFaceFrame* frame = func_8099767C_jp(type, pattern, 0, part);

    sequence->type = type;
    sequence->pattern = pattern;
    sequence->framesLeft = func_809976B4_jp(type, pattern, part);
    sequence->texture = frame->texture;
    if (wait == -1) {
        sequence->ticksLeft = frame->duration;
    } else {
        sequence->ticksLeft = wait;
    }
    sequence->loopsLeft = loops;
}

void func_80997824_jp(NpcFaceSequence* sequence) {
    sequence->texture = sequence->stoppedTexture;
    sequence->ticksLeft = 0;
    sequence->framesLeft = 0;
    sequence->loopsLeft = 1;
}

void func_80997844_jp(NpcFaceSequence* sequence, s32 part) {
    extern NpcFaceFrame* func_8099767C_jp(s32, s32, s32, s32);
    NpcFaceFrame* frame;

    sequence->framesLeft--;
    frame = func_8099767C_jp(sequence->type, sequence->pattern, sequence->framesLeft, part);
    sequence->texture = frame->texture;
    sequence->ticksLeft = frame->duration;
}

void func_80997894_jp(NpcFaceSequence* sequence, s32 part) {
    extern void func_809976E0_jp(NpcFaceSequence*, u8, s32, s32, u8);
    extern void func_80997844_jp(NpcFaceSequence*, s32);

    if (sequence->previousType != sequence->type) {
        func_809976E0_jp(sequence, sequence->type, part, -1, 1.0f + RANDOM_F(3));
    } else if (sequence->ticksLeft == 0) {
        if (sequence->framesLeft == 0) {
            sequence->loopsLeft--;
            if (sequence->loopsLeft == 0) {
                func_809976E0_jp(sequence, sequence->type, part, 32 + RANDOM(16), 1.0f + RANDOM_F(3));
            } else {
                func_809976E0_jp(sequence, sequence->type, part, -1, sequence->loopsLeft);
            }
        } else {
            func_80997844_jp(sequence, part);
        }
    } else {
        sequence->ticksLeft--;
    }
}

void func_80997AC4_jp(NpcFaceSequence* sequence, s32 part) {
    extern void func_809976E0_jp(NpcFaceSequence*, u8, s32, s32, u8);
    extern void func_80997844_jp(NpcFaceSequence*, s32);

    if (sequence->previousType != sequence->type) {
        func_809976E0_jp(sequence, sequence->type, part, 0, 1.0f + RANDOM_F(3));
    } else if (sequence->ticksLeft == 0) {
        if (sequence->framesLeft == 0) {
            sequence->loopsLeft--;
            if (sequence->loopsLeft == 0) {
                func_809976E0_jp(sequence, sequence->type, part, 0, 1.0f + RANDOM_F(3));
            } else {
                func_809976E0_jp(sequence, sequence->type, part, 0, sequence->loopsLeft);
            }
        } else {
            func_80997844_jp(sequence, part);
        }
    } else {
        sequence->ticksLeft--;
    }
}

typedef struct NpcSampleDataView {
    u8 unk_000[0x184];
    u8* samples;
} NpcSampleDataView;

typedef struct NpcSampleCursorView {
    u8 unk_00[4];
    u8 sample;
    u8 unk_05[3];
    s32 index;
} NpcSampleCursorView;

void func_80997CD8_jp(NpcSampleDataView* actor, NpcSampleCursorView* cursor) {
    cursor->sample = (cursor->index + actor->samples)[-1];
}

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/actors/ovl_Npc2/ac_npc2/func_80997CF4_jp.s")

typedef struct NpcRangeView {
    u8 unk_000[0x1A4];
    f32 unk_1A4;
    u8 unk_1A8[0x582];
    u8 unk_72A;
    u8 unk_72B[0x11];
    f32 unk_73C;
} NpcRangeView;

void func_80997E78_jp(NpcRangeView* npc) {
    if (npc->unk_72A == 0) {
        npc->unk_73C = 1.0f;
    }
    npc->unk_1A4 = npc->unk_73C;
}

void func_80997EA4_jp(Actor* actor, u16 id) {
    sAdo_OngenTrgStart((u16)id, &actor->world.pos);
}

void func_80997ED4_jp(xyz_t* pos) {
    if (common_data.save.sceneNo == 15 || common_data.save.sceneNo == 16) {
        sAdo_NpcWalkSe(0x207, pos);
    } else {
        s8 floor = common_data.floorIdx;
        if (floor >= 0 && floor < 73) {
            sAdo_NpcWalkSeRoom((u8)floor, pos);
        }
    }
}

s32 aNPC_putaway_right_item(NpcActionView* npc) {
    extern u8 D_809A24B8_jp[];
    s32 result = TRUE;
    if (common_data.clip.toolClip != NULL) {
        if (common_data.clip.toolClip->aTOL_chg_request_mode_proc(&npc->actor, npc->rightHandActor, 1) == TRUE) {
            s32 index = npc->rightHandItemType - 1;
            aNPC_set_request_act(npc, 4, D_809A24B8_jp[index], 0, D_809A1320_jp);
            result = FALSE;
        }
    }
    return result;
}

s32 func_80997FC8_jp(NpcActionView* npc) {
    extern s32 D_809A24BC_jp[];
    extern u8 D_809A24BB_jp[];
    s32 result = TRUE;
    if (common_data.clip.toolClip != NULL) {
        s32 requested = npc->rightHandRequestType;
        ToolActor* tool;
        s32 kind;
        s32 mode = 0;
        s32 bank;
        if (requested == 1) {
            if (npc->talkCondition != 0) {
                return TRUE;
            }
            kind = npc->umbrellaType;
            if (npc->requestUmbFlag == TRUE) {
                mode = 3;
            }
        } else {
            kind = D_809A24BC_jp[requested];
        }
        tool = common_data.clip.toolClip->aTOL_birth_proc(kind, mode, (ToolActor*)npc, (Game_Play*)gamePT, -1, &bank);
        if (tool == NULL) {
            if (bank != -1 && npc->requestUmbFlag == TRUE) {
                npc->requestUmbFlag = FALSE;
            }
        } else {
            npc->rightHandItemType = requested;
            npc->rightHandRequestType = 0;
            npc->rightHandActor = tool;
            aNPC_set_request_act(npc, 4, D_809A24BB_jp[requested], 0, D_809A1320_jp);
            xyz_t_move(&tool->actor.world.pos, &npc->actor.world.pos);
            result = FALSE;
        }
    }
    return result;
}

s32 aNPC_chk_right_hand(NpcActionView* npc) {
    extern s32 func_80997FC8_jp(NpcActionView*);
    s32 requested = npc->rightHandRequestType;
    s32 result = TRUE;
    switch (requested) {
        case 0:
            break;
        case 3:
            if (!aNPC_putaway_right_item(npc)) {
                npc->rightHandRequestType = 0;
                result = FALSE;
            }
            break;
        default:
            if (npc->rightHandItemType == 0) {
                result = func_80997FC8_jp(npc);
            } else {
                result = aNPC_putaway_right_item(npc);
            }
            break;
    }
    return result;
}

void aNPC_clear_left_hand_info(NpcActionView* npc) {
    npc->leftHandType = 0;
    npc->leftHandItem = 0;
    npc->leftHandAfterMode = 0;
    npc->leftHandPresent = 0;
    npc->leftHandActor = NULL;
}

s32 aNPC_chk_left_hand(NpcActionView* npc) {
    s32 result = TRUE;
    if (npc->leftHandRequestType != 0) {
        if (npc->rightHandItemType == 0 || npc->rightHandItemType == 1) {
            Actor* item = common_data.clip.handoverClip->birth(npc->leftHandItem, npc->leftHandAfterMode,
                        npc->leftHandPresent, &npc->actor);
            if (item != NULL) {
                common_data.clip.handoverClip->change_mode(&npc->actor, 1);
                npc->leftHandRequestType = 0;
                npc->leftHandType = 4;
                npc->leftHandActor = item;
                aNPC_set_request_act(npc, 4, 0xA, 0, D_809A1320_jp);
                result = FALSE;
            }
        } else {
            npc->rightHandRequestType = 3;
            aNPC_chk_right_hand(npc);
        }
        result = FALSE;
    }
    return result;
}

s32 func_80998280_jp(NpcActionView* npc, xyz_t* pos) {
    s16 angle;
    s32 result = FALSE;
    angle = search_position_angleY(&npc->actor.world.pos, pos);
    angle -= npc->actor.shape.rot.y;
    if ((angle >= 0 ? angle : -angle) < 0x3000) {
        result = TRUE;
    }
    return result;
}

void func_809982E4_jp(NpcActionView* npc, Game_Play* play) {
    extern s32 func_8099867C_jp(NpcActionView*, u8, u8, Actor*, xyz_t*);
    Actor* target = NULL;
    u8 priority = 1;
    if (npc->palActor != NULL) {
        if (npc->actionIndex == 5 && npc->talkTurn != 2) {
            target = npc->palActor;
            priority = 4;
        }
    } else {
        if (npc->actor.xzDistToPlayer < 120.0f) {
            s16 angle = npc->actor.yawTowardsPlayer - npc->actor.shape.rot.y;
            if ((angle >= 0 ? angle : -angle) < 0x3000) {
                target = (Actor*)get_player_actor_withoutCheck(play);
            }
        }
    }
    if (target != NULL) {
        func_8099867C_jp(npc, priority, 1, target, NULL);
    }
    {
        NpcAttention* attention = &common_data.clip.unk_040->attention;
        xyz_t pos;
        if (attention->type != 0) {
            if (attention->type == 1) {
                xyz_t_move(&pos, &attention->actor->world.pos);
            } else {
                xyz_t_move(&pos, &attention->pos);
            }
            if (func_80998280_jp(npc, &pos) == TRUE) {
                func_8099867C_jp(npc, 2, attention->type, attention->actor, &attention->pos);
            }
        }
    }
}

s32 func_8099844C_jp(NpcMoodView* npc) {
    return func_809967C4_jp(npc) != 4;
}

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/actors/ovl_Npc2/ac_npc2/func_80998474_jp.s")

void func_80998614_jp(NpcActionView* npc, u8 type, u8 priority, u32 data, xyz_t* pos) {
    npc->requestEventType = type;
    npc->requestEventPriority = priority;
    npc->requestEventData = data;
    if (pos != NULL) {
        xyz_t_move(&npc->requestEventPos, pos);
    } else {
        bzero(&npc->requestEventPos, sizeof(xyz_t));
    }
}

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/actors/ovl_Npc2/ac_npc2/func_8099867C_jp.s")

typedef struct NpcDemoRequestView {
    u8 unk_000[0x79D];
    u8 pending;
    u8 unk_79E[2];
    s32 message;
} NpcDemoRequestView;

s32 func_80998714_jp(NpcDemoRequestView* npc, s32 message) {
    s32 accepted = 0;

    if (npc->pending == 0) {
        npc->pending = 1;
        npc->message = message;
        accepted = 1;
    }
    return accepted;
}

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/actors/ovl_Npc2/ac_npc2/func_80998740_jp.s")

void func_80998898_jp(void) {
    mDemo_Set_OrderValue(4, 1, 0);
    mDemo_Set_OrderValue(5, 0, 0);
    mDemo_Set_OrderValue(5, 1, 0);
    mDemo_Set_OrderValue(5, 2, 0);
}

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/actors/ovl_Npc2/ac_npc2/func_809988F0_jp.s")

void func_80998B28_jp(Actor* actor) {
    extern void func_8099A4CC_jp(struct NpcFollowTimerView*, s32, s32);
    s32 cmd = mDemo_Get_OrderValue(DEMO_ORDER_NPC0, 2);

    if (cmd != 0) {
        s32 ticks = mDemo_Get_OrderValue(DEMO_ORDER_NPC0, 8);

        if (cmd == 5) {
            cmd = 0;
        }
        func_8099A4CC_jp((struct NpcFollowTimerView*)actor, cmd, ticks);
        mDemo_Set_OrderValue(DEMO_ORDER_NPC0, 2, 0);
        mDemo_Set_OrderValue(DEMO_ORDER_NPC0, 8, 0);
    }
}

void func_80998BA4_jp(NpcActionView* npc, Game_Play* play) {
    Actor* player = (Actor*)get_player_actor_withoutCheck(play);
    npc->palActor = player;
    if (npc->talkTurn == 0) {
        aNPC_set_dst_pos(npc, player->world.pos.x, player->world.pos.z);
    }
    npc->requestUmbFlag = 0;
    npc->greetingFlag = 0;
    npc->talkCondition = 1;
    npc->talkDemoFlagsSave = npc->demoFlags;
}

void aNPC_setup_talk_end(NpcActionView* npc) {
    npc->palActor = NULL;
    if (npc->palActorIgnoreTimer >= 0) {
        npc->palActorIgnoreTimer = 300;
    }
    npc->talkCondition = 0;
    if (npc->forceCallFlag != 0) {
        npc->forceCallTimer = 150;
        npc->forceCallFlag = 0;
    }
    npc->talkFeel = 0xFF;
    npc->melody = 0;
    npc->demoFlags = npc->talkDemoFlagsSave;
}

void aNPC_set_talk_info_talk_request_check(Actor* actor) {
    NpcActionView* npc = (NpcActionView*)actor;
    s32 msg = (s32)(fqrand() * 2.9f) + npc->animal->id.looks * 3 + 0x75F;
    mDemo_Set_msg_num(msg);
}

void aNPC_talk_request_event_npc(Actor* actor, Game_Play* play) {
    NpcActionView* npc = (NpcActionView*)actor;
    if ((mDemo_Check(DEMO_TYPE_SPEAK, actor) == TRUE || mDemo_Check(DEMO_TYPE_TALK, actor) == TRUE) && !mDemo_Check_ListenAble()) {
        func_80998BA4_jp(npc, play);
    } else {
        if (play->submenu.moveProcIndex == 0 && play->submenu.unk_20 == 0) {
            if (npc->talkRequestProc != NULL) {
                npc->talkRequestProc(actor, play);
            } else {
                mDemo_Request(DEMO_TYPE_TALK, actor, NULL);
            }
        }
    }
}

s32 aNPC_normal_talk_request(NpcActionView* npc, Game_Play* play) {
    s32 (*request)(Actor*) = (s32 (*)(Actor*))common_data.clip.unk_06C->unk_00;
    s32 result = FALSE;
    if (request != NULL) {
        if (request(&npc->actor) == TRUE) {
            ((NpcDemoRequestView*)npc)->pending = FALSE;
            func_80998BA4_jp(npc, play);
            result = TRUE;
        }
    }
    return result;
}

void aNPC_set_talk_info_force_call(Actor* actor) {
    NpcDemoRequestView* npc = (NpcDemoRequestView*)actor;
    mDemo_Set_msg_num(npc->message);
    mDemo_Set_camera(1);
    npc->message = -1;
}

s32 aNPC_force_talk_request(Actor* actor) {
    NpcActionView* npc = (NpcActionView*)actor;
    s8* friendship = npc->friendship;
    s32 result = FALSE;
    if (friendship != NULL) {
        s32 total = *friendship + npc->overFriendship;
        if (npc->forceCallMessage != -1) {
            mDemo_Request(DEMO_TYPE_SPEAK, actor, aNPC_set_talk_info_force_call);
            npc->forceCallFlag = 2;
            result = TRUE;
        } else if (total > 0x80 && func_809967C4_jp((NpcMoodView*)npc) == 0 &&
                   npc->actionType == 2 && npc->actionObject == 1 &&
                   npc->forceCallTimer == 0 && actor->xzDistToPlayer < 80.0f &&
                   (actor->playerHeightRel >= 0.0f ? actor->playerHeightRel : -actor->playerHeightRel) < 60.0f) {
            mDemo_Request(DEMO_TYPE_SPEAK, actor, aNPC_set_talk_info_talk_request_check);
            npc->forceCallFlag = 2;
            result = TRUE;
        }
    }
    return result;
}

void aNPC_talk_request_normal_npc(Actor* actor, Game_Play* play) {
    extern s32 aNPC_force_talk_request(Actor*);
    NpcActionView* npc = (NpcActionView*)actor;
    switch (npc->forceCallFlag) {
        case 0:
            aNPC_normal_talk_request(npc, play);
            break;
        case 1:
            if (!aNPC_force_talk_request(actor) && aNPC_normal_talk_request(npc, play) == TRUE) {
                npc->forceCallFlag = 0;
            }
            break;
        case 2:
            if (mDemo_Check(DEMO_TYPE_SPEAK, actor) == TRUE) {
                func_80998BA4_jp(npc, play);
                npc->forceCallFlag = 3;
            }
            break;
    }
}

void aNPC_talk_request_check(Actor* actor, Game_Play* play) {
    NpcActionView* npc = (NpcActionView*)actor;
    if (!(npc->demoFlags & 0x80) && npc->talkCondition == 0 && npc->hidden == 0) {
        if (mEv_CheckTitleDemo() == 0 || mEv_CheckTitleDemo() == -9) {
            if (npc->actionIndex != 5) {
                if (((actor->fgName & 0xF000) >> 12) == 0xD) {
                    aNPC_talk_request_event_npc(actor, play);
                } else {
                    aNPC_talk_request_normal_npc(actor, play);
                }
            }
        }
    }
}

f32 aNPC_get_rev_val(f32 value, f32 max) {
    if ((value >= 0.0f ? value : -value) >= max) {
        if (value < 0.0f) {
            value = -max;
        } else {
            value = max;
        }
    }
    return value;
}

extern void func_800713CC_jp(mCoBG_CheckResult*);

void aNPC_BGcheck(NpcActionView* npc, Actor* actor) {
    if (!(npc->demoFlags & 0x10)) {
        if (npc->collider.base.prop.ocFlags1 & OC1_2) {
            mCoBG_BgCheckControll(NULL, actor, npc->bgCheckRadius, 0.0f, TRUE, FALSE, 0);
            npc->collisionCorrectionLimit = 0.0f;
        } else {
            xyz_t revised;
            f32 limit;
            mCoBG_BgCheckControll(&revised, actor, npc->bgCheckRadius, 0.0f, TRUE, TRUE, 0);
            limit = npc->collisionCorrectionLimit;
            limit += 1.0f;
            if (limit > 4.0f) {
                limit = 4.0f;
            }
            npc->collisionCorrectionLimit = limit;
            actor->world.pos.x += aNPC_get_rev_val(revised.x, limit);
            actor->world.pos.y += aNPC_get_rev_val(revised.y, limit);
            actor->world.pos.z += aNPC_get_rev_val(revised.z, limit);
        }
    } else {
        func_800713CC_jp(&actor->colCheck.colResult);
        npc->collisionCorrectionLimit = 0.0f;
    }
}

void aNPC_set_over_friendship(Actor* actor) {
    s32 overFriendship;
    NpcActionView* npc = (NpcActionView*)actor;
    if (((actor->fgName & 0xF000) >> 12) != 0xD) {
        overFriendship = 0;
        switch (common_data.privateInfo->destiny.type) {
            case 2:
                overFriendship = -0x100;
                break;
            case 1:
                if (mNpc_GetLooks2Sex(npc->animal->id.looks) != common_data.privateInfo->gender) {
                    overFriendship = 0x100;
                }
                break;
        }
        npc->overFriendship = overFriendship;
    }
}

typedef struct NpcFacingView {
    Actor actor;
    u8 unk_174[0x750];
    f32 targetX;
    f32 targetZ;
    u8 unk_8CC[0x10];
    s16 targetYaw;
    s16 turnStep;
} NpcFacingView;

void func_809992DC_jp(NpcFacingView* npc) {
    npc->targetYaw = atans_table(npc->targetZ - npc->actor.world.pos.z, npc->targetX - npc->actor.world.pos.x);
}

void aNPC_set_avoid_pos(NpcActionView* npc, f32 x, f32 z) {
    npc->avoidPosX = x;
    npc->avoidPosZ = z;
    func_809992DC_jp((NpcFacingView*)npc);
}

void aNPC_set_dst_pos(NpcActionView* npc, f32 x, f32 z) {
    npc->dstPosX = x;
    npc->dstPosZ = z;
    npc->moveTimer = 0;
    aNPC_set_avoid_pos(npc, x, z);
}

typedef struct NpcFollowTimerTarget {
    u8 unk_000[0x51E];
    u8 unk_51E;
} NpcFollowTimerTarget;

typedef struct NpcFollowTimerView {
    u8 unk_000[0x174];
    NpcFollowTimerTarget* target;
    u8 unk_178[0x68C];
    s32 timer;
    u8 unk_808[4];
    u32 flags;
} NpcFollowTimerView;

void func_8099937C_jp(NpcFollowTimerView* npc) {
    NpcFollowTimerTarget* target = npc->target;
    if (target != NULL) {
        if (!(npc->flags & 0x1000) && npc->timer > 0) {
            npc->timer--;
        }
        if (npc->timer == 0) {
            target->unk_51E = 0;
        }
    }
}

void aNPC_position_move(Actor* actor) {
    NpcActionView* npc = (NpcActionView*)actor;
    f32 accel;

    if (actor->speed < npc->maxSpeed) {
        accel = npc->acceleration;
    } else {
        accel = npc->deceleration;
    }
    chase_f(&actor->speed, npc->maxSpeed, accel);
    Actor_position_moveF(actor);
}

void aNPC_angle_calc(NpcFacingView* npc) {
    chase_angle(&npc->actor.shape.rot.y, npc->targetYaw, npc->turnStep);
    npc->actor.world.rot.y = npc->actor.shape.rot.y;
}

void aNPC_set_body_angle(Actor* actor) {
    NpcActionView* npc = (NpcActionView*)actor;
    s16 angle;
    if (npc->overrideBodyAngle == 1) {
        angle = npc->bodyAngle;
    } else {
        angle = (s16)(npc->actor.speed * 3640.0f / 3.0f);
    }
    chase_angle(&npc->actor.shape.rot.x, angle, 0xE0);
}

void aNPC_calc_fatigue(NpcActionView* npc) {
    extern s32 D_809A28B8_jp[];
    s32 fatigue = npc->fatigue;

    fatigue += D_809A28B8_jp[npc->conditionAction];
    if (fatigue < 0) {
        fatigue = 0;
    } else if (fatigue > 800) {
        fatigue = 800;
    }
    npc->fatigue = fatigue;
}

typedef struct NpcSetupData {
    s32 talkFlag;
    s16 angleStep;
    u8 speedType;
} NpcSetupData;

typedef struct NpcSpeedData {
    f32 maxSpeed;
    f32 acceleration;
    f32 deceleration;
} NpcSpeedData;

extern void func_80996F14_jp(Actor*, s32, s32);

void aNPC_setupAction(NpcActionView* npc, u8 action) {
    extern NpcSetupData D_809A2964_jp[];
    extern NpcSpeedData D_FLT_809A2358_jp[];
    extern s32 D_809A1AAC_jp[];
    NpcSetupData* data = &D_809A2964_jp[action];
    NpcSpeedData* speed = &D_FLT_809A2358_jp[data->speedType];

    npc->conditionAction = action;
    npc->movementAngleAdd = data->angleStep;
    npc->maxSpeed = speed->maxSpeed;
    npc->acceleration = speed->acceleration;
    npc->deceleration = speed->deceleration;
    if (data->speedType == 0) {
        npc->actor.speed = 0.0f;
    }
    npc->demoCode = 0;
    func_80996F14_jp(&npc->actor, D_809A1AAC_jp[action], data->talkFlag);
}

void aNPC_actor_move_hide(Actor* actor, Game_Play* play) {
    extern void func_8099F308_jp(Actor*, Game_Play*);
    extern void aNPC_action_proc(Actor*, Game_Play*);

    func_8099F308_jp(actor, play);
    aNPC_action_proc(actor, play);
    func_8099937C_jp((NpcFollowTimerView*)actor);
}

void aNPC_actor_move_show_before(Actor* actor, Game_Play* play) {
    extern void func_809974FC_jp(NpcAnimActorView*, Game_Play*);
    extern void func_80997CF4_jp(Actor*);
    extern void aNPC_position_move(Actor*);
    extern void aNPC_BGcheck(NpcActionView*, Actor*);

    func_809974FC_jp((NpcAnimActorView*)actor, play);
    func_80997CF4_jp(actor);
    aNPC_position_move(actor);
    aNPC_BGcheck((NpcActionView*)actor, actor);
}

typedef struct NpcFrameCollisionView {
    Actor actor;
    u8 unk_174[0x7F8 - 0x174];
    f32 eyeOffset;
    u8 unk_7FC[0x10];
    u32 flags;
    u8 unk_810[0xE0];
    ClObjPipe collider;
} NpcFrameCollisionView;

void aNPC_actor_move_show_after(Actor* actor, Game* game);

extern void func_80998474_jp(Actor*, Game_Play*);
void aNPC_actor_move_show_after(Actor* actor, Game* game) {
    NpcFrameCollisionView* npc = (NpcFrameCollisionView*)actor;
    Game_Play* play = (Game_Play*)game;
    func_80997E78_jp((NpcRangeView*)npc);
    aNPC_set_body_angle(&npc->actor);
    func_8099937C_jp((NpcFollowTimerView*)npc);
    Actor_world_to_eye(&npc->actor, npc->eyeOffset);
    func_80998474_jp(&npc->actor, play);
    if (!(npc->flags & 8)) {
        CollisionCheck_Uty_ActorWorldPosSetPipeC(&npc->actor, &npc->collider);
        CollisionCheck_setOC(play, &play->unk_2138, (ClObj*)&npc->collider);
    }
}

void aNPC_actor_move_show(Actor* actor, Game_Play* play) {
    extern void aNPC_set_over_friendship(Actor*);
    extern void func_8099F308_jp(Actor*, Game_Play*);
    aNPC_set_over_friendship(actor);
    aNPC_actor_move_show_before(actor, play);
    func_8099F308_jp(actor, play);
    aNPC_action_proc(actor, play);
    aNPC_talk_request_check(actor, play);
    aNPC_angle_calc((NpcFacingView*)actor);
    aNPC_calc_fatigue((NpcActionView*)actor);
    aNPC_actor_move_show_after(actor, &play->state);
}

void aNPC_actor_move(Actor* actor, Game_Play* play) {
    extern void aNPC_actor_move_show(Actor*, Game_Play*);
    NpcActionView* npc = (NpcActionView*)actor;
    if (npc->hidden != npc->hideRequest) {
        u8 hidden = npc->hideRequest;
        npc->hidden = hidden;
        actor->shape.drawShadow = hidden ^ 1;
    }
    if (npc->hidden == TRUE) {
        aNPC_actor_move_hide(actor, play);
    } else {
        aNPC_actor_move_show(actor, play);
    }
}

typedef struct NpcShadowView {
    Actor actor;
    u8 unk_174[0x198 - 0x174];
    SkeletonInfoR skeleton;
    u8 unk_208[0x354 - 0x208];
    SkeletonInfoR subSkeleton0;
    u8 unk_3C4[0x510 - 0x3C4];
    SkeletonInfoR subSkeleton1;
    u8 unk_580[0x740 - 0x580];
    xyz_t shadowPosition;
} NpcShadowView;

typedef char NpcShadowSkeletonOffsetCheck[(offsetof(NpcShadowView, skeleton) == 0x198) ? 1 : -1];
typedef char Npc2SubSkeleton0OffsetCheck[(offsetof(NpcShadowView, subSkeleton0) == 0x354) ? 1 : -1];
typedef char Npc2SubSkeleton1OffsetCheck[(offsetof(NpcShadowView, subSkeleton1) == 0x510) ? 1 : -1];
typedef char NpcShadowPositionOffsetCheck[(offsetof(NpcShadowView, shadowPosition) == 0x740) ? 1 : -1];

void aNPC_set_shadow_pos(NpcShadowView* npc) {
    xyz_t scale;
    scale.x = 0.01f;
    scale.y = npc->actor.scale.y;
    scale.z = 0.01f;
    cKF_SkeletonInfo_R_AnimationMove_CulcTransToWorld(&npc->shadowPosition, &npc->actor.world.pos,
        0.0f, 1000.0f, 0.0f, npc->actor.shape.rot.y, &scale, &npc->skeleton, 3);
    npc->actor.shape.shadowPosition = &npc->shadowPosition;
}

void aNPC_set_chn_base(Game_Play* play, Actor* actor, xyz_t* trans) {
    Matrix_softcv3_load(actor->world.pos.x,
        actor->world.pos.y + actor->shape.unk_08 * actor->scale.y,
        actor->world.pos.z, &actor->shape.rot);
    Matrix_scale(0.01f, actor->scale.y, 0.01f, MTXMODE_APPLY);
    Matrix_translate(trans->x, trans->y, trans->z, MTXMODE_APPLY);
    Matrix_scale(actor->scale.x * 100.0f, 1.0f, actor->scale.z * 100.0f, MTXMODE_APPLY);
    bzero(trans, sizeof(xyz_t));
}

typedef struct NpcMatrixRotationView {
    u8 unk_000[0x870];
    s16 y;
    s16 x;
} NpcMatrixRotationView;

void func_809998D8_jp(void* arg0, NpcMatrixRotationView* npc, void* arg2) {
    Matrix_RotateX(npc->x, 1);
    Matrix_RotateY(npc->y, 1);
}

s32 aNPC_actor_draw_before(Game_Play* play, SkeletonInfoR* skeleton, s32 joint, Gfx** shape, u8* flags, void* arg, s_xyz* rotation, xyz_t* position) {
    extern void (*D_809A2AC8_jp[])(Game_Play*, void*, xyz_t*);

    D_809A2AC8_jp[joint](play, arg, position);
    return TRUE;
}

void aNPC_set_right_hand_item(Game_Play* play, NpcDrawJointView* npc, s32 joint) {
    extern xyz_t D_809A2ABC_jp;
    ToolActor* tool;

    Matrix_Position(&D_809A2ABC_jp, &npc->rightHandPosition);
    tool = npc->rightTool;
    if (tool != NULL) {
        f32 scale = 1.0f / (npc->actor.scale.x * 100.0f);

        Matrix_push();
        Matrix_scale(scale, scale, scale, MTXMODE_APPLY);
        Matrix_get(&tool->matrixWork);
        tool->initMatrix = TRUE;
        Matrix_pull();
    }
}

void aNPC_set_left_hand_item(Game_Play* play, NpcDrawJointView* npc, s32 joint) {
    extern xyz_t D_809A2ABC_jp;
    ToolActor* tool;
    Matrix_Position(&D_809A2ABC_jp, &npc->leftHandPosition);
    tool = npc->leftTool;
    if (tool != NULL) {
        Matrix_push();
        Matrix_translate(npc->leftHandPosition.x, npc->leftHandPosition.y, npc->leftHandPosition.z, MTXMODE_NEW);
        Matrix_scale(0.01f, 0.01f, 0.01f, MTXMODE_APPLY);
        Matrix_get(&tool->matrixWork);
        tool->initMatrix = TRUE;
        Matrix_pull();
    }
}

void aNPC_set_foot_eff(Game_Play* play, NpcDrawJointView* npc, s32 joint) {
    extern xyz_t D_809A2ABC_jp;

    Matrix_Position(&D_809A2ABC_jp, &npc->feet[joint == 9]);
}

void func_80999AEC_jp(Game_Play* play, NpcFrameView* npc, s32 effect, s16 arg3, s16 arg4) {
    extern xyz_t D_809A2ABC_jp;
    Actor* actor = &npc->actor;
    xyz_t pos;
    Matrix_Position(&D_809A2ABC_jp, &pos);
    common_data.clip.unk_090->unk_00(effect, pos, 1, actor->shape.rot.y, &play->state, actor->fgName, arg3, arg4);
}

void func_80999B90_jp(Game_Play* play, NpcFrameView* npc) {
    typedef struct NpcEffectEntry {
        s32 id;
        s16 arg1;
        s16 arg2;
    } NpcEffectEntry;
    typedef struct NpcEffectTable {
        NpcEffectEntry entries[6];
    } NpcEffectTable;
    extern NpcEffectTable D_809A2B30_jp;
    NpcEffectTable table = D_809A2B30_jp;
    NpcEffectTiming* timing = npc->effectTiming;
    u32 frame = npc->effectTimer;
    NpcEffectEntry* effect = &table.entries[timing->effectIndex];
    s32 count = timing->count;
    u32* trigger = timing->triggerFrames;
    frame++;
    while (count != 0) {
        if (frame == *trigger) {
            func_80999AEC_jp(play, npc, effect->id, effect->arg1, effect->arg2);
        }
        count--;
        trigger++;
    }
    if (frame > timing->endFrame) {
        frame = 0;
    }
    npc->effectTimer = frame;
}

void func_80999C8C_jp(Game_Play* play, NpcFrameView* npc) {
    if (cKF_FrameControl_passCheck_now(&npc->frame, npc->effectFrame) == TRUE) {
        func_80999AEC_jp(play, npc, npc->effectId, 0, 0);
    }
}

void func_80999CF0_jp(Game_Play* play, NpcFrameView* npc, s32 joint UNUSED) {
    if (npc->effectTiming != NULL) {
        func_80999B90_jp(play, npc);
    } else {
        func_80999C8C_jp(play, npc);
    }
}

/* Same skeletal after-draw dispatch role as the GameCube implementation. */
#define aNPC_actor_draw_after func_80999D30_jp
s32 aNPC_actor_draw_after(Game_Play* play, SkeletonInfoR* skel, s32 joint, Gfx** shape, u8* flags, void* npc,
                          s_xyz* rotation, xyz_t* position) {
    extern void (*D_809A2B60_jp[])(Game_Play*, void*, s32);
    D_809A2B60_jp[joint](play, npc, joint);
    return TRUE;
}

typedef struct NpcModelTextureView {
    /* 0x00 */ void* texture;
    /* 0x04 */ void* palette;
    /* 0x08 */ void* textureTable0[8];
    /* 0x28 */ void* textureTable1[6];
    /* 0x40 */ s32 tmem0;
    /* 0x44 */ s32 tmem1;
    /* 0x48 */ s32 clothTmem;
} NpcModelTextureView;

typedef struct NpcModelDrawView {
    /* 0x000 */ Actor actor;
    /* 0x174 */ u8 unk_174[0x198 - 0x174];
    /* 0x198 */ SkeletonInfoR skeleton;
    /* 0x208 */ u8 unk_208[0x708 - 0x208];
    /* 0x708 */ s32 objectBankIndex;
    /* 0x70C */ u8 unk_70C[4];
    /* 0x710 */ u8 textureIndex0;
    /* 0x711 */ u8 unk_711[0x71C - 0x711];
    /* 0x71C */ u8 textureIndex1;
    /* 0x71D */ u8 unk_71D[0x728 - 0x71D];
    /* 0x728 */ s8 clothBankIndex;
    /* 0x729 */ u8 unk_729[0x74C - 0x729];
    /* 0x74C */ NpcModelTextureView textures;
} NpcModelDrawView;

typedef char NpcModelSkeletonOffsetCheck[(offsetof(NpcModelDrawView,skeleton)==0x198)?1:-1];
typedef char NpcModelTexturesOffsetCheck[(offsetof(NpcModelDrawView,textures)==0x74C)?1:-1];
typedef char NpcModelBankOffsetCheck[(offsetof(NpcModelDrawView,objectBankIndex)==0x708)?1:-1];
void func_80999D70_jp(NpcActionView* npc, Game_Play* play) {
    NpcModelDrawView* model = (NpcModelDrawView*)npc;
    SkeletonInfoR* skeleton = &model->skeleton;
    GraphicsContext* gfx = play->state.gfxCtx;
    Mtx* mtx;

    mtx = GRAPH_ALLOC_NO_ALIGN(
        gfx, skeleton->skeleton->unk01 * sizeof(Mtx));

    if (mtx != NULL) {
        NpcModelTextureView* textures = &model->textures;
        ObjectExchangeBank* bank = &play->objectExchangeBank;
        s32 actorBank = model->actor.unk_026;
        s32 modelBank = model->objectBankIndex;
        void* texture0 = textures->textureTable0[model->textureIndex0];
        void* texture1 = textures->textureTable1[model->textureIndex1];

        _texture_z_light_fog_prim_npc(gfx);

        OPEN_POLY_OPA_DISP(gfx);

        gSPSegment(__polyOpa++, 6,
                   bank->status[modelBank].segment);

        gDPLoadTextureBlockS(
            __polyOpa++, textures->texture,
            G_IM_FMT_I, G_IM_SIZ_8b, 64, 64, 0,
            G_TX_MIRROR | G_TX_WRAP,
            G_TX_MIRROR | G_TX_WRAP,
            7, 7, 0, 0);

        if (texture0 != NULL) {
            gDPLoadMultiBlock_4b(
                __polyOpa++, texture0, textures->tmem0,
                G_TX_RENDERTILE, G_IM_FMT_CI,
                32, 16, 15,
                G_TX_CLAMP, G_TX_CLAMP,
                5, 4, 0, 0);
        }

        if (texture1 != NULL) {
            gDPLoadMultiBlock_4b(
                __polyOpa++, texture1, textures->tmem1,
                G_TX_RENDERTILE, G_IM_FMT_CI,
                32, 16, 15,
                G_TX_CLAMP, G_TX_CLAMP,
                5, 4, 0, 0);
        }

        gDPLoadTLUT_pal16(__polyOpa++, 15, textures->palette);

        if (model->clothBankIndex != 0) {
            Actor* control = D_809A1350_jp;
            NpcClothLoadEntry* entry =
                &((NpcClothLoadEntry*)(control + 1))
                    [model->clothBankIndex - 1];

            gSPSegment(__polyOpa++, 6, entry->texture.dst);

            gDPLoadMultiBlock_4b(
                __polyOpa++, entry->texture.dst,
                textures->clothTmem, G_TX_RENDERTILE,
                G_IM_FMT_CI, 32, 32, 14,
                G_TX_CLAMP, G_TX_CLAMP,
                5, 5, 0, 0);

            gSPSegment(__polyOpa++, 6, entry->palette.dst);
            gDPLoadTLUT_pal16(__polyOpa++, 14,
                              entry->palette.dst);
        }

        gSPSegment(__polyOpa++, 6,
                   bank->status[actorBank].segment);

        CLOSE_POLY_OPA_DISP(gfx);

        cKF_Si3_draw_R_SV(play, skeleton, mtx,
                          func_8099991C_jp,
                          func_80999D30_jp, npc);
    }
}

/* Native NPC action, animation, hand-item, think and schedule fields. */


extern void func_80999D70_jp(NpcActionView*, Game_Play*);
extern void aNPC_set_shadow_pos(NpcShadowView*);
extern void aNPC_set_dst_pos(NpcActionView*, f32, f32);
extern s32 aNPC_trace_route(NpcActionView*);
extern s32 aNPC_check_arrive_destination(NpcActionView*);
extern s32 aNPC_act_turn(NpcActionView*);
extern u8 D_809A2BC8_jp[], D_809A2BDC_jp[], D_809A2C00_jp[];
extern void (*D_809A2BD0_jp[])(NpcActionView*, Game_Play*);
extern void (*D_809A2BF4_jp[])(NpcActionView*, Game_Play*);
extern void (*D_809A2C18_jp[])(NpcActionView*, Game_Play*);
extern void (*D_809A2C34_jp[])(NpcActionView*, Game_Play*);

/* Draw the visible NPC model and update its skeletal world transform. */
void func_8099A2F8_jp(NpcActionView* npc, Game_Play* play) {
    if (!npc->hidden) {
        func_80999D70_jp(npc, play);
        aNPC_set_shadow_pos((NpcShadowView*)npc);
    }
}

void aNPC_set_be_out_home(NpcActionView* npc) {
    NpcList* list;
    npc->animal->isHome = FALSE;
    list = npc->list;
    list->position.x = list->homePosition.x + 20.0f;
    list->position.y = list->homePosition.y;
    list->position.z = list->homePosition.z + 20.0f;
}

s32 aNPC_check_arrive_destination(NpcActionView* npc) {
    f32 range = npc->arrivalRadiusSquared;
    f32 dist;
    f32 distX = npc->avoidPosX - npc->actor.world.pos.x;
    f32 distZ = npc->avoidPosZ - npc->actor.world.pos.z;
    s32 ret = FALSE;

    dist = distX * distX + distZ * distZ;
    if (dist < range) {
        ret = TRUE;
    }
    return ret;
}

typedef struct Npc2RouteNode {
    s32 x;
    s32 z;
    s32 direction;
} Npc2RouteNode;

typedef struct Npc2RouteView {
    u8 unk_000[0x888];
    int unitInfo[7][6];
    Npc2RouteNode route[20];
    s32 routeNodeCount;
    int safeX[4];
    int safeZ[4];
} Npc2RouteView;

typedef char Npc2GridOffsetCheck[(offsetof(Npc2RouteView, unitInfo) == 0x888) ? 1 : -1];
typedef char Npc2SafeXOffsetCheck[(offsetof(Npc2RouteView, safeX) == 0xA24) ? 1 : -1];
typedef char Npc2SafeZOffsetCheck[(offsetof(Npc2RouteView, safeZ) == 0xA34) ? 1 : -1];
typedef char Npc2RouteCountOffsetCheck[(offsetof(Npc2RouteView, routeNodeCount) == 0xA20) ? 1 : -1];
typedef char Npc2AvoidDirectionOffsetCheck[(offsetof(NpcActionView, avoidDirection) == 0x8CE) ? 1 : -1];

s32 aNPC_trace_route(NpcActionView* npc) {
    s32 ret = TRUE;
    if (aNPC_check_arrive_destination(npc) == TRUE) {
        switch (npc->scheduleType) {
            case NPS_SCHEDULE_FIELD:
            case NPS_SCHEDULE_IN_HOUSE:
            case NPS_SCHEDULE_WANDER: {
                Npc2RouteView* ctrl = (Npc2RouteView*)D_809A1350_jp;
                Npc2RouteNode* route = ctrl->route + npc->avoidDirection;
                aNPC_set_avoid_pos(npc, (route->x + 1.5f) * 40.0f, (route->z + 1.5f) * 40.0f);
                if (ctrl->routeNodeCount == npc->avoidDirection) {
                    aNPC_set_dst_pos(npc, npc->avoidPosX, npc->avoidPosZ);
                    ret = FALSE;
                } else {
                    npc->avoidDirection++;
                }
                break;
            }
            default:
                ret = FALSE;
                break;
        }
    }
    return ret;
}

void func_8099A4CC_jp(NpcFollowTimerView* npc, s32 state, s32 duration) {
    NpcFollowTimerTarget* target = npc->target;

    if (target != NULL) {
        s32 timer = npc->timer;

        if (state != target->unk_51E) {
            target->unk_51E = state;
            if (state == 0) {
                timer = 0;
            } else {
                timer = duration * 1800;
            }
        } else {
            timer += duration * 1800;
            if (timer > 18000) {
                timer = 18000;
            }
        }
        npc->timer = timer;
    }
}

void aNPC_set_act_obj(NpcActionView* npc, Game_Play* play) {
    switch (npc->actionObject) {
        case 1:
            npc->moveTarget = (Actor*)get_player_actor_withoutCheck(play);
            break;
        case 3:
            npc->moveTarget = Actor_info_fgName_search(&play->actorInfo, npc->actionObjectId, 3);
            break;
        default:
            npc->moveTarget = NULL;
            break;
    }
}

s32 aNPC_check_live_target(Actor* actor) {
    s32 active = 1;

    if (actor == NULL || (actor->update == NULL && actor->draw == NULL)) {
        active = 0;
    }
    return active;
}

extern void aNPC_setupAction(NpcActionView*, u8);
extern void aNPC_act_talk_chg_step(NpcActionView*, u8);
extern void func_8099B4AC_jp(NpcActionView*, u8);
extern void func_8099B85C_jp(NpcActionView*, u8);
extern s32 aNPC_act_anm_seq(NpcActionView*);
extern void aNPC_setup_talk_end(NpcActionView*);
extern void aNPC_act_return_trans_item(NpcActionView*);
extern u8 D_809A2CBB_jp[];
extern u8 D_809A2CF8_jp[];
extern void (*D_809A2C48_jp[])(NpcActionView*, Game_Play*);
extern void (*D_809A2C54_jp[])(NpcActionView*, Game_Play*);
extern void (*D_809A2C60_jp[])(NpcActionView*, Game_Play*);
extern void (*D_809A2C6C_jp[])(NpcActionView*, Game_Play*);
extern void (*D_809A2C80_jp[])(NpcActionView*, Game_Play*);
extern void (*D_809A2C9C_jp[])(NpcActionView*, Game_Play*);
extern void (*D_809A2CC4_jp[])(NpcActionView*, Game_Play*);
extern void (*D_809A2CEC_jp[])(NpcActionView*, Game_Play*);
void func_8099BEC4_jp(NpcActionView* npc, u8 step);
extern s32 func_8099BEF8_jp(NpcActionView*);
extern void (*D_809A2CFC_jp[])(NpcActionView*, Game_Play*);
extern void (*D_809A2D08_jp[])(NpcActionView*, Game_Play*);
extern void (*D_809A2D18_jp[])(NpcActionView*, Game_Play*);
extern void (*D_809A2D1C_jp[])(NpcActionView*, Game_Play*);
extern void (*D_809A2D28_jp[])(NpcActionView*, Game_Play*);
extern u8 D_809A2D14_jp[];
extern u16* func_8008A410_jp(s32, s32);
void func_8099C1C4_jp(NpcActionView* npc, u8 step);

extern u8 D_809A1320_jp[12];
extern s32 aNPC_think_chk_interrupt_proc(NpcActionView*, Game_Play*);
extern s32 aNPC_chk_talk_start(NpcActionView*);
extern s32 aNPC_chk_right_hand(NpcActionView*);
extern s32 aNPC_chk_left_hand(NpcActionView*);
extern void aNPC_think_wander_decide_next(NpcActionView*, Game_Play*);
extern u8 aNPC_think_out_of_room_route_check(NpcActionView*, Game_Play*);
extern void aNPC_think_exit_wait_decide_next_act_idx(NpcActionView*);
extern void aNPC_set_be_out_home(NpcActionView*);
extern void aNPC_actor_init_for_special(NpcActionView*, Game_Play*);
extern void aNPC_actor_init_for_normal(NpcActionView*, Game_Play*);
extern void func_809974FC_jp(NpcAnimActorView*, Game_Play*);
extern void aNPC_action_proc(Actor*, Game_Play*);
extern s32 D_809A2E48_jp[];
extern s32 D_809A2E5C_jp[];
extern void (*D_809A2E2C_jp[])(NpcActionView*, Game_Play*, s32);
extern void (*D_809A2E88_jp[])(NpcActionView*, Game_Play*, s32);
extern void (*D_809A2E04_jp[])(NpcActionView*, Game_Play*);
extern void (*D_809A2E0C_jp[])(NpcActionView*, Game_Play*);
extern void (*D_809A2E14_jp[])(NpcActionView*, Game_Play*);
extern void (*D_809A2E1C_jp[])(NpcActionView*, Game_Play*);
extern void (*D_809A2E24_jp[])(NpcActionView*, Game_Play*);
extern void (*D_809A2E54_jp[])(NpcActionView*, Game_Play*);
extern void (*D_809A2E68_jp[])(NpcActionView*, Game_Play*);
extern void (*D_809A2E70_jp[])(NpcActionView*, Game_Play*);
extern void (*D_809A2E78_jp[])(NpcActionView*, Game_Play*);
extern void (*D_809A2E80_jp[])(NpcActionView*, Game_Play*);
void func_8099DF30_jp(NpcActionView* npc, Game_Play* play);
void func_8099E3E0_jp(NpcActionView* npc, Game_Play* play);
void aNPC_think_exit_wait_setup_exit_info(NpcActionView* npc);
s32 aNPC_think_exit_wait_chk_interrupt(NpcActionView* npc, Game_Play* play);
void aNPC_think_init_proc(NpcActionView* npc, Game_Play* play, s32 index);
void aNPC_think_main_proc(NpcActionView* npc, Game_Play* play);
void aNPC_set_hide_request(NpcActionView* npc, u8 hide);
void func_8099ED4C_jp(NpcActionView* npc, u8 hide);
void aNPC_field_schedule_think_init(NpcActionView* npc, Game_Play* play);
void func_8099F284_jp(NpcActionView* npc, Game_Play* play);
void func_8099F308_jp(Actor* actor, Game_Play* play);

typedef struct NpcTimerTestView {
    u8 unk_000[0x188];
    s32 state;
    u8 unk_18C[0x59F];
    u8 countdown;
    u8 unk_72C[0xD6];
    u16 elapsed;
} NpcTimerTestView;

s32 aNPC_act_wait(NpcTimerTestView* npc) {
    s32 ready = 1;

    if (npc->state == 2) {
        if (npc->countdown == 0) {
            if (npc->elapsed < 100) {
                ready = 0;
            }
        } else {
            npc->countdown--;
        }
    }
    return ready;
}

/* Update the facing direction and check the current route. */
s32 func_8099A62C_jp(NpcActionView* npc) {
    s32 moving = TRUE;
    func_809992DC_jp((NpcFacingView*)npc);
    if (!aNPC_trace_route(npc)) {
        moving = FALSE;
    }
    return moving;
}

s32 aNPC_act_search_move(NpcActionView* npc, Game_Play* play) {
    extern s32 func_8099CFA4_jp(NpcActionView*, Game_Play*, s32, s32, s32);
    Actor* target = npc->moveTarget;
    s32 ret = TRUE;
    xyz_t pos;
    s32 ux, uz;
    if (!aNPC_check_live_target(target)) {
        ret = FALSE;
    } else {
        xyz_t_move(&pos, &target->world.pos);
        mFI_Wpos2UtNum(&ux, &uz, pos);
        func_8099CFA4_jp(npc, play, ux, uz, 0);
        func_809992DC_jp((NpcFacingView*)npc);
        if (!aNPC_trace_route(npc)) {
            ret = FALSE;
        }
    }
    return ret;
}

s32 func_8099A728_jp(NpcActionView* npc) {
    Actor* target = npc->moveTarget;
    s32 moving = TRUE;
    if (!aNPC_check_live_target(target)) {
        moving = FALSE;
    } else {
        func_809992DC_jp((NpcFacingView*)npc);
        if (!aNPC_trace_route(npc)) {
            moving = FALSE;
        }
    }
    return moving;
}

/* Pursue a live target until the arrival test succeeds. */
s32 func_8099A788_jp(NpcActionView* npc) {
    Actor* target = npc->moveTarget;
    s32 moving = TRUE;
    if (!aNPC_check_live_target(target)) {
        moving = FALSE;
    } else {
        xyz_t pos;
        xyz_t_move(&pos, &target->world.pos);
        aNPC_set_dst_pos(npc, pos.x, pos.z);
        func_809992DC_jp((NpcFacingView*)npc);
        if (aNPC_check_arrive_destination(npc) == TRUE) {
            moving = FALSE;
        }
    }
    return moving;
}

s32 aNPC_act_to_point_move(NpcActionView* npc) {
    s32 ret = TRUE;
    if (npc->dstPosX == npc->avoidPosX && npc->dstPosZ == npc->avoidPosZ) {
        aNPC_set_dst_pos(npc, npc->moveX, npc->moveZ);
    } else {
        npc->dstPosX = npc->moveX;
        npc->dstPosZ = npc->moveZ;
    }
    func_809992DC_jp((NpcFacingView*)npc);
    if (aNPC_check_arrive_destination(npc) == TRUE) {
        ret = FALSE;
    }
    return ret;
}

s32 aNPC_act_turn(NpcActionView* npc) {
    s32 ret = TRUE;
    if (npc->actor.shape.rot.y == npc->movementAngle) {
        ret = FALSE;
    }
    return ret;
}

s32 aNPC_act_search_turn(NpcActionView* npc) {
    Actor* target = npc->moveTarget;
    s32 result = TRUE;

    if (!aNPC_check_live_target(target)) {
        result = FALSE;
    } else {
        aNPC_set_dst_pos(npc, target->world.pos.x, target->world.pos.z);
        if (npc->actor.shape.rot.y == npc->movementAngle) {
            result = FALSE;
        }
    }
    return result;
}

s32 aNPC_act_to_point_turn(NpcActionView* npc) {
    s32 result = TRUE;
    aNPC_set_dst_pos(npc, npc->moveX, npc->moveZ);
    if (npc->actor.shape.rot.y == npc->movementAngle) {
        result = FALSE;
    }
    return result;
}

s32 aNPC_act_anm_seq(NpcActionView* npc) {
    s32 active = TRUE;
    if (npc->animationState == 1) {
        active = FALSE;
    }
    return active;
}

void func_8099AA00_jp(NpcActionView* npc, Game_Play* play) {
    if (!aNPC_act_anm_seq(npc)) {
        npc->actionStep = 0xFF;
    }
}

void aNPC_act_return_trans_item(NpcActionView* npc) {
    if (npc->talkCondition != 0) {
        if (aNPC_set_request_act(npc, 4, 5, 0, D_809A1320_jp) == TRUE) {
            npc->demoFlags = npc->greetingDemoFlagsSave;
            npc->actionStep = 0xFF;
        }
    } else {
        npc->demoFlags = 0;
        npc->actionStep = 0xFF;
    }
}

void aNPC_act_wait_main_proc(NpcActionView* npc, Game_Play* play) {
    if (npc->animationState == 2) {
        u8 feel = func_809967C4_jp((NpcMoodView*)npc);
        if (npc->actionMood != feel) {
            npc->actionMood = feel;
            aNPC_setupAction(npc, D_809A2BC8_jp[feel]);
        }
    }
    if (!aNPC_act_wait((NpcTimerTestView*)npc)) {
        npc->actionStep = 0xFF;
    }
}

/* Refresh the action object and restart if the mood changed. */
void func_8099AB20_jp(NpcActionView* npc, Game_Play* play) {
    npc->actionObject = npc->requestArgs[0];
    npc->actionObjectId = npc->requestArgs[1];
    if (npc->actionMood != (u8)func_809967C4_jp((NpcMoodView*)npc)) {
        npc->actionStep = 0;
    }
}

void func_8099AB6C_jp(NpcActionView* npc, Game_Play* play) {
    npc->actionStep = 0;
    npc->actionMood = func_809967C4_jp((NpcMoodView*)npc);
    aNPC_setupAction(npc, D_809A2BC8_jp[func_809967C4_jp((NpcMoodView*)npc)]);
}

void func_8099ABB4_jp(NpcActionView* npc, Game_Play* play, s32 index) {
    D_809A2BD0_jp[index](npc, play);
}

void aNPC_act_walk_main_proc(NpcActionView* npc, Game_Play* play) {
    extern s32 (*D_809A2BE4_jp[])(NpcActionView*,Game_Play*);
    if (npc->animationState == 2) {
        u8 feel = func_809967C4_jp((NpcMoodView*)npc);
        if (npc->actionMood != feel) {
            npc->actionMood = feel;
            aNPC_setupAction(npc, D_809A2BDC_jp[feel]);
        }
    }
    if (!D_809A2BE4_jp[npc->actionType](npc, play)) {
        npc->actionStep = 0xFF;
    }
}

/* Refresh the destination and restart a finished movement when it changes. */
void func_8099AC7C_jp(NpcActionView* npc, Game_Play* play) {
    u16* args = npc->requestArgs;
    s16 oldX = npc->moveX;
    s16 oldZ = npc->moveZ;
    npc->actionObject = args[0];
    npc->actionObjectId = args[1];
    npc->moveX = args[2];
    npc->moveZ = args[3];
    if (npc->actionStep == 0xFF && (oldX != npc->moveX || oldZ != npc->moveZ)) {
        npc->actionStep = 0;
    }
}

/* Begin the original walk action using its mood-specific animation. */
void func_8099ACD8_jp(NpcActionView* npc, Game_Play* play) {
    npc->actionStep = 0;
    npc->arrivalRadiusSquared = 72.0f;
    npc->actionMood = func_809967C4_jp((NpcMoodView*)npc);
    aNPC_setupAction(npc, D_809A2BDC_jp[func_809967C4_jp((NpcMoodView*)npc)]);
}

void func_8099AD2C_jp(NpcActionView* npc, Game_Play* play, s32 index) {
    D_809A2BF4_jp[index](npc, play);
}

void aNPC_act_run_main_proc(NpcActionView* npc, Game_Play* play) {
    extern s32 (*D_809A2C08_jp[])(NpcActionView*,Game_Play*);
    if (npc->animationState == 2) {
        u8 feel = func_809967C4_jp((NpcMoodView*)npc);
        if (npc->actionMood != feel) {
            npc->actionMood = feel;
            aNPC_setupAction(npc, D_809A2C00_jp[feel]);
        }
    }
    if (!D_809A2C08_jp[npc->actionType](npc, play)) {
        npc->actionStep = 0xFF;
    }
}

void func_8099ADF4_jp(NpcActionView* npc, Game_Play* play) {
    u16* args = npc->requestArgs;
    s16 oldX = npc->moveX;
    s16 oldZ = npc->moveZ;
    npc->actionObject = args[0];
    npc->actionObjectId = args[1];
    npc->moveX = args[2];
    npc->moveZ = args[3];
    if (npc->actionStep == 0xFF && (oldX != npc->moveX || oldZ != npc->moveZ)) {
        npc->actionStep = 0;
    }
}

/* Begin the related run action with its own mood animation table. */
void func_8099AE50_jp(NpcActionView* npc, Game_Play* play) {
    npc->actionStep = 0;
    npc->arrivalRadiusSquared = 72.0f;
    npc->actionMood = func_809967C4_jp((NpcMoodView*)npc);
    aNPC_setupAction(npc, D_809A2C00_jp[func_809967C4_jp((NpcMoodView*)npc)]);
}

void func_8099AEA4_jp(NpcActionView* npc, Game_Play* play, s32 index) {
    D_809A2C18_jp[index](npc, play);
}

void aNPC_act_turn_main_proc(NpcActionView* npc, Game_Play* play) {
    extern s32 (*D_809A2C24_jp[])(NpcActionView*);
    if (!D_809A2C24_jp[npc->actionType](npc)) {
        npc->actionStep = 0xFF;
    }
}

void func_8099AF20_jp(NpcActionView* npc, Game_Play* play) {
    u16* args = npc->requestArgs;
    s16 oldX = npc->moveX;
    s16 oldZ = npc->moveZ;
    npc->actionObject = args[0];
    npc->actionObjectId = args[1];
    npc->moveX = args[2];
    npc->moveZ = args[3];
    if (npc->actionStep == 0xFF && (oldX != npc->moveX || oldZ != npc->moveZ || npc->actionType == 2)) {
        npc->actionStep = 0;
    }
}

void aNPC_act_turn_init_proc(NpcActionView* npc, Game_Play* play) {
    u8 anim;
    npc->actionStep = 0;
    aNPC_set_dst_pos(npc, npc->moveX, npc->moveZ);
    if (npc->actionIndex == 3) {
        anim = 13;
    } else {
        anim = 14;
    }
    aNPC_setupAction(npc, anim);
}

void func_8099B000_jp(NpcActionView* npc, Game_Play* play, s32 index) {
    D_809A2C34_jp[index](npc, play);
}

void aNPC_talk_demo_proc(Actor* actor) {
    extern void func_80998B28_jp(Actor*);
    extern void func_80998740_jp(Actor*);
    extern void func_809988F0_jp(Actor*);

    func_80998B28_jp(actor);
    func_80998740_jp(actor);
    func_809988F0_jp(actor);
}

s32 aNPC_talk_end_check(Actor* actor, Game_Play* play) {
    s32 ret = FALSE;
    NpcActionView* npc = (NpcActionView*)actor;
    if (npc->forceCallFlag != 0) {
        if (!mDemo_Check(DEMO_TYPE_SPEAK, actor)) {
            ret = TRUE;
        }
    } else {
        if (common_data.clip.unk_06C->unk_08 != NULL &&
            ((s32 (*)(Actor*))common_data.clip.unk_06C->unk_08)(actor) == TRUE) {
            ret = TRUE;
        }
    }
    return ret;
}

void aNPC_act_talk_chg_step(NpcActionView* npc, u8 step) {
    extern u8 D_809A2C40_jp[2][3];
    s32 index = npc->actionIndex != 5;
    npc->actionStep = step;
    aNPC_setupAction(npc, D_809A2C40_jp[index][step]);
}

void aNPC_act_talk_turn(NpcActionView* npc, Game_Play* play) {
    if (!aNPC_act_turn(npc)) {
        aNPC_act_talk_chg_step(npc,1);
    }
}

void aNPC_act_talk_wait(NpcActionView* npc, Game_Play* play) {
    extern void func_8009D1A8_jp(Actor*);
    if (((npc->actor.fgName & 0xF000) >> 12) == 0xD) {
        if (npc->talkInitProc(&npc->actor, play) == TRUE) {
            func_8009D1A8_jp(&npc->actor);
            aNPC_act_talk_chg_step(npc, 2);
            if (npc->animal != NULL && npc->talkMemory == TRUE) {
                mNpc_SetAnimalLastTalk(npc->animal);
            }
        }
    } else if (npc->forceCallFlag != 0) {
        func_8009D1A8_jp(&npc->actor);
        mDemo_Set_ListenAble();
        aNPC_act_talk_chg_step(npc, 2);
    } else if (((s32 (*)(Actor*))common_data.clip.unk_06C->unk_04)(&npc->actor) == TRUE) {
        aNPC_act_talk_chg_step(npc, 2);
    }
}

void aNPC_act_talk(NpcActionView* npc, Game_Play* play) {
    if (npc->talkEndCheck(&npc->actor, play) == TRUE) {
        aNPC_setup_talk_end(npc);
        npc->actionStep = 0xFF;
    } else {
        aNPC_talk_demo_proc(&npc->actor);
    }
}

void aNPC_act_talk_main_proc(NpcActionView* npc, Game_Play* play) {
    D_809A2C48_jp[npc->actionStep](npc, play);
}

void aNPC_act_talk_init_proc(NpcActionView* npc, Game_Play* play UNUSED) {
    u8 step = 0;
    if (npc->actionIndex == 9) npc->demoFlags = 0x33F;
    else npc->demoFlags = 0;
    if (npc->talkCondition == 2) step = 2;
    else {
        if (npc->talkTurn != 0) step = 1;
        npc->talkCondition = 2;
    }
    aNPC_act_talk_chg_step(npc, step);
}

void aNPC_act_talk_proc(NpcActionView* npc, Game_Play* play, s32 index) {
    D_809A2C54_jp[index](npc, play);
}

void func_8099B388_jp(NpcActionView* npc, Game_Play* play UNUSED) {
    npc->actionStep = 0;
    aNPC_setupAction(npc, 0x11);
}

void func_8099B3B0_jp(NpcActionView* npc, Game_Play* play, s32 index) {
    D_809A2C60_jp[index](npc, play);
}

void func_8099B3E0_jp(NpcActionView* npc, Game_Play* play UNUSED) {
    if (!aNPC_act_anm_seq(npc) && common_data.clip.toolClip != NULL) {
        if (common_data.clip.toolClip->aTOL_chg_request_mode_proc(&npc->actor, npc->rightHandActor, 2) == TRUE) {
            npc->rightHandItemType = 0;
            npc->rightHandActor = NULL;
            npc->actionStep = 0xFF;
        }
    }
}

void func_8099B450_jp(NpcActionView* npc, Game_Play* play UNUSED) {
    npc->actionStep = 0;
    npc->unk_729 = 0;
    aNPC_setupAction(npc, 0x12);
}

void func_8099B47C_jp(NpcActionView* npc, Game_Play* play, s32 index) {
    D_809A2C6C_jp[index](npc, play);
}

extern void func_80998740_jp(Actor*);
void func_8099B4AC_jp(NpcActionView* npc, u8 step) {
    extern u8 D_809A2C78_jp[];
    u8 timer = 0;

    switch (step) {
        case 0:
            timer = 40;
            break;

        case 1:
        case 5:
            func_80997EA4_jp(&npc->actor, 0x69);
            break;
    }

    if (step == 1 || step == 3) {
        u16 item = npc->leftHandItem;

        if (((item & 0xF000) >> 12) == 2 &&
            ((item & 0x0F00) >> 8) == 3) {
            step++;
        }
    }

    npc->demoMoveTimer = timer;
    npc->actionStep = step;
    aNPC_setupAction(npc, D_809A2C78_jp[step]);
}


void aNPC_act_trans_set_arg_data(NpcActionView* npc) {
    u16* args = npc->requestArgs;
    npc->leftHandItem = args[0];
    npc->leftHandAfterMode = args[1];
    npc->leftHandPresent = args[2];
    npc->leftHandRequestType = 4;
}

void aNPC_act_trans_move(NpcActionView* npc, Game_Play* play) {
    if (npc->demoMoveTimer != 0) {
        npc->demoMoveTimer--;
    }
    if (!func_8099A788_jp(npc) || (npc->collisionFlags & 3) != 0 || npc->demoMoveTimer == 0) {
        aNPC_act_trans_set_arg_data(npc);
        func_8099B4AC_jp(npc, 1);
    }
}

void func_8099B614_jp(NpcActionView* npc, Game_Play* play UNUSED) {
    if (npc->animationState == 1 && &npc->actor == common_data.clip.handoverClip->master) {
        common_data.clip.handoverClip->change_mode(&npc->actor, 2);
        func_8099B4AC_jp(npc, 3);
    }
}

void aNPC_act_trans_wait(NpcActionView* npc, Game_Play* play) {
    extern void func_80998740_jp(Actor*);
    func_80998740_jp(&npc->actor);
    if (common_data.clip.handoverClip->master != &npc->actor) {
        aNPC_clear_left_hand_info(npc);
        aNPC_act_return_trans_item(npc);
    }
}

void func_8099B6C4_jp(NpcActionView* npc, Game_Play* play UNUSED) {
    if (npc->animationState == 1 && &npc->actor == common_data.clip.handoverClip->master) {
        common_data.clip.handoverClip->change_mode(&npc->actor, 2);
        aNPC_clear_left_hand_info(npc);
        func_8099B4AC_jp(npc, 6);
    }
}

void func_8099B72C_jp(NpcActionView* npc, Game_Play* play) {
    if (npc->talkEndCheck(&npc->actor, play) == TRUE) {
        aNPC_setup_talk_end(npc);
        npc->actionStep = 0xFF;
    } else {
        func_80998B28_jp(&npc->actor);
        D_809A2C80_jp[npc->actionStep](npc, play);
    }
}

typedef struct NpcActionFlagView {
    u8 unk_000[0x7C9];
    u8 unk_7C9;
} NpcActionFlagView;

void func_8099B7B4_jp(NpcActionFlagView* actor, struct Game_Play* play) {
    actor->unk_7C9 = 1;
}

void aNPC_act_trans_init_proc(NpcActionView* npc, Game_Play* play) {
    u8 step;
    npc->greetingDemoFlagsSave = npc->demoFlags;
    npc->demoFlags = 0x3EB;
    npc->arrivalRadiusSquared = 2500.0f;
    if (npc->requestArgs[0] == 0x2513) {
        aNPC_act_trans_set_arg_data(npc);
        step = 5;
    } else {
        step = 0;
    }
    func_8099B4AC_jp(npc, step);
}

void func_8099B82C_jp(NpcActionView* npc, Game_Play* play, s32 index) {
    D_809A2C9C_jp[index](npc, play);
}

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/actors/ovl_Npc2/ac_npc2/func_8099B85C_jp.s")

void aNPC_act_get_move(NpcActionView* npc, Game_Play* play) {
    if (npc->demoMoveTimer != 0) {
        npc->demoMoveTimer--;
    }
    if (!func_8099A788_jp(npc) || (npc->collisionFlags & 3) != 0 || npc->demoMoveTimer == 0) {
        func_8099B85C_jp(npc, 1);
    }
}

void func_8099B9D0_jp(NpcActionView* npc, Game_Play* play UNUSED) {
    if (npc->animationState == 1) {
        Actor* item = common_data.clip.handoverClip->change_master(&npc->actor);
        if (item != NULL) {
            common_data.clip.handoverClip->change_mode(&npc->actor, 4);
            npc->leftHandActor = item;
            npc->leftHandItem = common_data.clip.handoverClip->item;
            func_8099B85C_jp(npc, 2);
        }
    }
}

void func_8099BA60_jp(NpcActionView* npc, Game_Play* play UNUSED) {
    if (npc->animationState == 1) {
        common_data.clip.handoverClip->change_mode(&npc->actor, common_data.clip.handoverClip->after_mode);
        func_8099B85C_jp(npc, D_809A2CBB_jp[common_data.clip.handoverClip->after_mode]);
    }
}

void aNPC_act_get_pull_wait(NpcActionView* npc, Game_Play* play) {

    func_80998740_jp(&npc->actor);

    if (npc->animationState == 1 ||
        npc->animationState == 2) {
        s32 command = mDemo_Get_OrderValue(DEMO_ORDER_NPC0, 1);

        if (command != 0) {
            u8 step = npc->actionStep;
            s32 mode;

            switch (command) {
                case 10:
                    mode = 9;
                    step = 7;
                    break;
                case 11:
                    mode = 11;
                    step = 9;
                    break;
                case 12:
                    mode = 5;
                    step = 5;
                    break;
                case 14:
                    mode = 7;
                    step = 4;
                    break;
                case 1:
                    mode = 6;
                    step = 6;
                    break;
                default:
                    mode = 7;
                    break;
            }

            if (step != npc->actionStep) {
                common_data.clip.handoverClip->change_mode(
                    &npc->actor, mode);
                mDemo_Set_OrderValue(DEMO_ORDER_NPC0, 1, 0);
                func_8099B85C_jp(npc, step);
            }
        }
    }
}

void func_8099BBC8_jp(NpcActionView* npc, Game_Play* play UNUSED) {
    if (npc->animationState == 1) {
        aNPC_clear_left_hand_info(npc);
        aNPC_act_return_trans_item(npc);
    }
}

void aNPC_act_get_chg_cloth(NpcActionView* npc, Game_Play* play) {
    if (npc->clothChangeStep == 3) {
        func_8099BBC8_jp(npc, play);
    }
    if (cKF_FrameControl_passCheck_now(&((NpcPoseFrameView*)npc)->mainFrameControl, 26.0f) == TRUE) {
        npc->clothChangeStep = 1;
    }
    switch (npc->clothChangeStep) {
        case 1:
            func_809964AC_jp(&npc->actor);
            npc->clothChangeStep = 2;
            /* fall through */
        case 2:
            if (aNPC_change_cloth_data(npc) == TRUE) {
                u16 cloth = common_data.npcClothChangeItem;
                npc->cloth = cloth;
                npc->animal->cloth = cloth;
                npc->clothChangeStep = 3;
            }
            break;
    }
}

void func_8099BCB8_jp(NpcActionView* npc, Game_Play* play UNUSED) {
    if (npc->animationState == 1) {
        common_data.clip.handoverClip->change_mode(&npc->actor, 2);
        common_data.clip.handoverClip->after_mode = 7;
        func_8099B85C_jp(npc, 8);
    }
}

void func_8099BD1C_jp(NpcActionView* npc, Game_Play* play UNUSED) {
    if (npc->animationState == 1) {
        common_data.clip.handoverClip->change_mode(&npc->actor, 8);
        func_8099B85C_jp(npc, 3);
    }
}

void func_8099BD70_jp(NpcActionView* npc, Game_Play* play) {
    if (npc->talkEndCheck(&npc->actor, play) == TRUE) {
        aNPC_setup_talk_end(npc);
        npc->actionStep = 0xFF;
    } else {
        func_80998B28_jp(&npc->actor);
        D_809A2CC4_jp[npc->actionStep](npc, play);
    }
}

void func_8099BDF8_jp(NpcActionFlagView* actor, struct Game_Play* play) {
    actor->unk_7C9 = 1;
}

void aNPC_act_get_init_proc(NpcActionView* npc, Game_Play* play) {
    u8 step = 0;
    npc->greetingDemoFlagsSave = npc->demoFlags;
    npc->demoFlags = 0x3EB;
    if (npc->actionIndex == 11) {
        if (npc->actor.xzDistToPlayer < 50.0f || npc->requestArgs[0] != 0) {
            step = 1;
        } else {
            npc->arrivalRadiusSquared = 2500.0f;
        }
    } else {
        step = 6;
    }
    func_8099B85C_jp(npc, step);
}

void func_8099BE94_jp(NpcActionView* npc, Game_Play* play, s32 index) {
    D_809A2CEC_jp[index](npc, play);
}

void func_8099BEC4_jp(NpcActionView* npc, u8 step) {
    npc->actionStep = step;
    aNPC_setupAction(npc, D_809A2CF8_jp[step]);
}

s32 func_8099BEF8_jp(NpcActionView* npc) {
    s32 ret = FALSE;
    if (npc->talkCondition != 0) {
        if (aNPC_set_request_act(npc, 4, 5, 0, D_809A1320_jp) == TRUE) {
            npc->demoFlags = 0;
            npc->actionStep = 0xFF;
            ret = TRUE;
        }
    } else {
        npc->demoFlags = 0;
        npc->actionStep = 0xFF;
        ret = TRUE;
    }
    return ret;
}

void aNPC_act_get(NpcActionView* npc, Game_Play* play) {
    if (npc->animationState == 1) {
        Actor* actor = common_data.clip.handoverClip->change_master(&npc->actor);
        if (actor != NULL) {
            common_data.clip.handoverClip->change_mode(&npc->actor, 4);
            npc->leftHandActor = actor;
            npc->leftHandItem = common_data.clip.handoverClip->item;
            if (npc->actionIndex == 0xD) {
                common_data.clip.handoverClip->after_mode = 9;
            }
            func_8099BEC4_jp(npc, 1);
        }
    }
}

void func_8099C020_jp(NpcActionView* npc, Game_Play* play UNUSED) {
    if (npc->animationState == 1) {
        switch (common_data.clip.handoverClip->after_mode) {
            case 7:
                common_data.clip.handoverClip->change_mode(&npc->actor, 7);
                func_8099BEC4_jp(npc, 2);
                break;
            case 9:
                func_8099BEF8_jp(npc);
                break;
        }
    }
}

void func_8099C0A4_jp(NpcActionView* npc, Game_Play* play UNUSED) {
    if (npc->animationState == 1) {
        aNPC_clear_left_hand_info(npc);
        func_8099BEF8_jp(npc);
    }
}

void func_8099C0E0_jp(NpcActionView* npc, Game_Play* play) {
    if (npc->talkEndCheck(&npc->actor, play) == TRUE) {
        aNPC_setup_talk_end(npc);
        npc->actionStep = 0xFF;
    } else {
        D_809A2CFC_jp[npc->actionStep](npc, play);
    }
}

void func_8099C154_jp(NpcActionFlagView* actor, struct Game_Play* play) {
    actor->unk_7C9 = 1;
}

void func_8099C168_jp(NpcActionView* npc, Game_Play* play UNUSED) {
    npc->demoFlags = 0x3EB;
    func_8099BEC4_jp(npc, 0);
}

void func_8099C194_jp(NpcActionView* npc, Game_Play* play, s32 index) {
    D_809A2D08_jp[index](npc, play);
}

void func_8099C1C4_jp(NpcActionView* npc, u8 step) {
    npc->actionStep = step;
    aNPC_setupAction(npc, D_809A2D14_jp[step]);
}

void func_8099C1F8_jp(NpcActionView* npc, Game_Play* play UNUSED) {
    if (npc->animationFrame >= 18) {
        if (npc->leftHandActor != NULL) {
            aNPC_clear_left_hand_info(npc);
        } else if (npc->animationState == 1 && func_8099BEF8_jp(npc) == TRUE) {
            common_data.clip.handoverClip->change_mode(&npc->actor, 10);
            common_data.clip.handoverClip->after_mode = 7;
        }
    }
}

void func_8099C28C_jp(NpcActionView* npc, Game_Play* play) {
    if (npc->talkEndCheck(&npc->actor, play) == TRUE) {
        aNPC_setup_talk_end(npc);
        npc->actionStep = 0xFF;
    } else {
        D_809A2D18_jp[npc->actionStep](npc, play);
    }
}

void func_8099C300_jp(NpcActionFlagView* actor, struct Game_Play* play) {
    actor->unk_7C9 = 1;
}

void func_8099C314_jp(NpcActionView* npc, Game_Play* play UNUSED) {
    npc->demoFlags = 0x3EB;
    common_data.clip.handoverClip->change_mode(&npc->actor, 9);
    func_8099C1C4_jp(npc, 0);
}

void func_8099C360_jp(NpcActionView* npc, Game_Play* play, s32 index) {
    D_809A2D1C_jp[index](npc, play);
}

void func_8099C390_jp(NpcActionView* npc, Game_Play* play) {
    u8 step = 0;
    FrameControl* frame = &((NpcFrameView*)npc)->frame;
    if (cKF_FrameControl_passCheck_now(frame, frame->end - frame->start) == TRUE) {
        npc->demoFlags = 0x100;
        step = 0xFF;
    }
    npc->actionStep = step;
}

void func_8099C3F4_jp(NpcActionView* npc, Game_Play* play UNUSED) {
    npc->demoFlags = 0xFFFFFFFFU;
    npc->actionStep = 0;
    aNPC_setupAction(npc, 0x29);
}

void func_8099C424_jp(NpcActionView* npc, Game_Play* play, s32 index) {
    D_809A2D28_jp[index](npc, play);
}

typedef struct NpcCallback_7D0 {
    u8 unk_000[0x7D0];
    void (*run)(struct NpcCallback_7D0*, Game_Play*, s32);
} NpcCallback_7D0;

void aNPC_act_special_proc(NpcCallback_7D0* npc, Game_Play* play, s32 type) {
    npc->run(npc, play, type);
}

void aNPC_chk_request_act(NpcActionView* npc, Game_Play* play) {
    extern void (*D_809A2D34_jp[])(NpcActionView*, Game_Play*, s32);
    if (npc->requestPriority >= npc->actionPriority && npc->requestPriority != 0) {
        u8 prevIdx = npc->actionIndex;
        u8 prevObj = npc->actionObject;
        u16 prevObjId = npc->actionObjectId;
        npc->actionPriority = npc->requestPriority;
        npc->actionIndex = npc->requestAction;
        npc->actionType = npc->requestType;
        D_809A2D34_jp[npc->actionIndex](npc, play, 1);
        if (npc->actionObject != prevObj || npc->actionObjectId != prevObjId) {
            aNPC_set_act_obj(npc, play);
        }
        if (npc->requestAction != prevIdx) {
            D_809A2D34_jp[npc->actionIndex](npc, play, 0);
        }
    }
    npc->requestPriority = 0;
}

s32 aNPC_set_request_act(NpcActionView* npc, u8 priority, u8 action, u8 type, u8* args) {
    s32 result = FALSE;
    if (priority >= npc->requestPriority) {
        npc->requestPriority = priority;
        npc->requestAction = action;
        npc->requestType = type;
        if (args != NULL) mem_copy((u8*)npc->requestArgs, args, sizeof(npc->requestArgs));
        result = TRUE;
    }
    return result;
}

void aNPC_action_proc(Actor* actor, Game_Play* play) {
    extern void aNPC_chk_request_act(NpcActionView*, Game_Play*);
    extern void (*D_809A2D34_jp[])(NpcActionView*, Game_Play*, s32);
    NpcActionView* npc = (NpcActionView*)actor;
    aNPC_chk_request_act(npc, play);
    if (npc->actionStep != 0xFF && npc->actionIndex != 0xFF) {
        D_809A2D34_jp[npc->actionIndex](npc, play, 2);
    }
    if (npc->actionStep == 0xFF) {
        npc->actionPriority = 0;
    }
}

void func_8099C670_jp(u16 item) {
    u16* items = func_8008A410_jp(3, 8);
    items[0] = item;
    items[1] = item;
}

s32 aNPC_chk_talk_start(NpcActionView* npc) {
    s32 ret = FALSE;
    if (npc->palActor != NULL) {
        switch (npc->talkCondition) {
            case 1:
                aNPC_set_request_act(npc, 4, npc->talkDefaultAction, 0, D_809A1320_jp);
                ret = TRUE;
                break;
            case 2:
                if (aNPC_chk_right_hand(npc) == TRUE) {
                    aNPC_chk_left_hand(npc);
                }
                ret = TRUE;
                break;
        }
    }
    return ret;
}

s32 aNPC_check_fatigue(NpcActionView* npc) {
    s32 result = FALSE;
    if (((npc->actor.fgName & 0xF000) >> 12) == 0xE &&
        (npc->actionType == 0 || npc->actionType == 3) &&
        (npc->interruptFlags & 2) && npc->fatigue >= 800) {
        result = TRUE;
    }
    return result;
}

#define aNPC_think_turn_this_unit func_8099C794_jp
#define aNPC_decide_turn_this_unit func_8099C8F8_jp
#define aNPC_forward_search_turn_point func_8099C968_jp
#define aNPC_back_search_turn_point func_8099CC40_jp
#define aNPC_copy_route func_8099CE08_jp

#define aNPC2_UNIT_NUM 42
#define aNPC2_UNIT_X_NUM 6

typedef struct {
    Npc2RouteNode unit_info;
    int unit;
    int move_dir;
} aNPC_route_work_c;

typedef struct {
    aNPC_route_work_c work[aNPC2_UNIT_NUM];
    int n_work;
    u8 visited[aNPC2_UNIT_NUM];
    int* unit_info_p;
    u8 dst_ux;
    u8 dst_uz;
    s8 dx;
    s8 dz;
    u8 now_ux;
    u8 now_uz;
    u8 now_dir;
    u8 now_idx;
    int* now_unit_p;
    aNPC_route_work_c* now_work_p;
    u8 first;
    u8 initial_lookup;
    u8 player_ux;
    u8 player_uz;
    int calc_dx;
    int calc_dz;
} aNPC_route_search_table_c;

extern aNPC_route_search_table_c B_809A32D0_jp;
extern s32 D_809A2D88_jp[5];
extern s32 D_809A2D9C_jp[5];
extern s32 D_809A2DB0_jp[5];
extern s32 D_809A2DC4_jp[4];
extern s32 D_809A2DD4_jp[5];
extern s32 D_809A2DE8_jp[5];

typedef char Npc2SearchCountOffsetCheck[(offsetof(aNPC_route_search_table_c, n_work) == 0x348) ? 1 : -1];
typedef char Npc2SearchUnitOffsetCheck[(offsetof(aNPC_route_search_table_c, now_unit_p) == 0x384) ? 1 : -1];
typedef char Npc2SearchSizeCheck[(sizeof(aNPC_route_search_table_c) == 0x398) ? 1 : -1];

#define tbl B_809A32D0_jp
#define NPC2_ABS(x) (((x) >= 0) ? (x) : -(x))
#define aNPC_UNIT_UP 8
#define aNPC_UNIT_DOWN 4
#define aNPC_UNIT_LEFT 2
#define aNPC_UNIT_RIGHT 1
#define aNPC_UNIT_ALL 15
#define aNPC_SEARCH_ROUTE_CANCEL 2
#define aNPC_SEARCH_ROUTE_BACKWARD 1
#define aNPC_SEARCH_ROUTE_FORWARD 0
#define aNPC_back_drt_table D_809A2D88_jp
#define aNPC_left_drt_table D_809A2D9C_jp
#define aNPC_right_drt_table D_809A2DB0_jp
#define aNPC_pl_chk_drt_table D_809A2DC4_jp
#define aNPC_add_numX D_809A2DD4_jp
#define aNPC_add_numZ D_809A2DE8_jp

s32 aNPC_think_turn_this_unit(void) {
    int ret = FALSE;

    tbl.dx = tbl.dst_ux - tbl.now_ux;
    tbl.dz = tbl.dst_uz - tbl.now_uz;

    if (tbl.now_dir == aNPC_UNIT_UP || tbl.now_dir == aNPC_UNIT_DOWN) {
        if (tbl.dx != 0) {
            if (NPC2_ABS(tbl.dx) > NPC2_ABS(tbl.dz)) {
                if (tbl.dx < 0) {
                    if ((*tbl.now_unit_p) & aNPC_UNIT_LEFT) {
                        tbl.now_dir = aNPC_UNIT_LEFT;
                        ret = TRUE;
                    }
                } else {
                    if ((*tbl.now_unit_p) & aNPC_UNIT_RIGHT) {
                        tbl.now_dir = aNPC_UNIT_RIGHT;
                        ret = TRUE;
                    }
                }
            }
        }
    } else {
        if (tbl.dz != 0) {
            if (NPC2_ABS(tbl.dz) > NPC2_ABS(tbl.dx)) {
                if (tbl.dz < 0) {
                    if ((*tbl.now_unit_p) & aNPC_UNIT_UP) {
                        tbl.now_dir = aNPC_UNIT_UP;
                        ret = TRUE;
                    }
                } else {
                    if ((*tbl.now_unit_p) & aNPC_UNIT_DOWN) {
                        tbl.now_dir = aNPC_UNIT_DOWN;
                        ret = TRUE;
                    }
                }
            }
        }
    }

    return ret;
}

s32 aNPC_decide_turn_this_unit(void) {
    int ret = FALSE;

    if (((*tbl.now_unit_p) & aNPC_left_drt_table[tbl.now_dir >> 1]) != 0) {
        tbl.now_dir = aNPC_left_drt_table[tbl.now_dir >> 1];
    } else if (((*tbl.now_unit_p) & aNPC_right_drt_table[tbl.now_dir >> 1]) != 0) {
        tbl.now_dir = aNPC_right_drt_table[tbl.now_dir >> 1];
    } else {
        ret = TRUE;
    }

    return ret;
}

s32 aNPC_forward_search_turn_point(void) {
    if (tbl.n_work >= aNPC2_UNIT_NUM) {
        tbl.n_work = -1;
        return aNPC_SEARCH_ROUTE_CANCEL;
    }

    if (!tbl.first) {
        tbl.n_work++;
        tbl.now_work_p = tbl.work + tbl.n_work;
        tbl.now_work_p->unit_info.x = tbl.now_ux + aNPC_add_numX[tbl.now_dir >> 1];
        tbl.now_work_p->unit_info.z = tbl.now_uz + aNPC_add_numZ[tbl.now_dir >> 1];
        tbl.now_work_p->unit_info.direction = tbl.now_dir;
        tbl.now_work_p->move_dir = tbl.now_dir;
    } else {
        tbl.now_work_p = tbl.work + tbl.n_work;
        tbl.first = FALSE;
    }

    tbl.now_ux = tbl.now_work_p->unit_info.x;
    tbl.now_uz = tbl.now_work_p->unit_info.z;
    tbl.now_dir = tbl.now_work_p->unit_info.direction;
    tbl.now_idx = tbl.now_ux + tbl.now_uz * aNPC2_UNIT_X_NUM;
    tbl.now_unit_p = &tbl.now_work_p->unit;

    if (!tbl.initial_lookup) {
        *tbl.now_unit_p = tbl.unit_info_p[tbl.now_idx];
    }

    tbl.initial_lookup = FALSE;
    tbl.calc_dx = tbl.player_ux - tbl.now_ux;
    tbl.calc_dz = tbl.player_uz - tbl.now_uz;

    if (NPC2_ABS(tbl.calc_dx) + NPC2_ABS(tbl.calc_dz) == 1) {
        (*tbl.now_unit_p) &= aNPC_pl_chk_drt_table[((tbl.calc_dz + 1) >> 1) + NPC2_ABS(tbl.calc_dx) * 2 +
                                                   ((tbl.calc_dx + 1) >> 1)] ^
                             aNPC_UNIT_ALL;
    }

    if (*tbl.now_unit_p == 0) {
        tbl.n_work = -1;
        return aNPC_SEARCH_ROUTE_CANCEL;
    }

    if (tbl.now_ux == tbl.dst_ux && tbl.now_uz == tbl.dst_uz) {
        return aNPC_SEARCH_ROUTE_CANCEL;
    }

    if (tbl.visited[tbl.now_idx] == TRUE) {
        return aNPC_SEARCH_ROUTE_BACKWARD;
    }

    if (!aNPC_think_turn_this_unit() && ((*tbl.now_unit_p) & tbl.now_dir) == 0 &&
        aNPC_decide_turn_this_unit() == TRUE) {
        return aNPC_SEARCH_ROUTE_BACKWARD;
    }

    tbl.visited[tbl.now_idx] = TRUE;
    tbl.now_work_p->unit_info.direction = tbl.now_dir;
    (*tbl.now_unit_p) &= tbl.now_dir ^ aNPC_UNIT_ALL;
    return aNPC_SEARCH_ROUTE_FORWARD;
}

s32 aNPC_back_search_turn_point(void) {
    int unit;
    int back_dir;
    int i;

    tbl.initial_lookup = TRUE;
    if (tbl.n_work == 0) {
        if (((*tbl.now_unit_p) & aNPC_back_drt_table[tbl.now_dir >> 1]) == 0) {
            if (((*tbl.now_unit_p) & aNPC_left_drt_table[tbl.now_dir >> 1]) == 0) {
                if (((*tbl.now_unit_p) & aNPC_right_drt_table[tbl.now_dir >> 1]) == 0) {
                    tbl.n_work = -1;
                    return aNPC_SEARCH_ROUTE_CANCEL;
                } else {
                    tbl.now_work_p->unit_info.direction = aNPC_right_drt_table[tbl.now_dir >> 1];
                }
            } else {
                tbl.now_work_p->unit_info.direction = aNPC_left_drt_table[tbl.now_dir >> 1];
            }
        } else {
            tbl.now_work_p->unit_info.direction = aNPC_back_drt_table[tbl.now_dir >> 1];
        }

        tbl.first = TRUE;
        return aNPC_SEARCH_ROUTE_FORWARD;
    }

    tbl.n_work--;
    tbl.now_work_p = &tbl.work[tbl.n_work];
    tbl.now_ux = tbl.now_work_p->unit_info.x;
    tbl.now_uz = tbl.now_work_p->unit_info.z;
    tbl.now_dir = tbl.now_work_p->unit_info.direction;
    tbl.now_idx = tbl.now_ux + tbl.now_uz * aNPC2_UNIT_X_NUM;
    tbl.now_unit_p = &tbl.now_work_p->unit;

    (*tbl.now_unit_p) &= (tbl.now_dir ^ aNPC_UNIT_ALL);

    if ((*tbl.now_unit_p) == 0) {
        tbl.n_work = -1;
        return aNPC_SEARCH_ROUTE_CANCEL;
    }

    unit = *tbl.now_unit_p;
    back_dir = aNPC_back_drt_table[tbl.now_work_p->move_dir >> 1];
    for (i = 0; i < 4; i++) {
        if (unit & aNPC_UNIT_UP) {
            if (back_dir != aNPC_pl_chk_drt_table[i]) {
                break;
            }
        }

        unit <<= 1;
    }

    if (i == 4) {
        tbl.visited[tbl.now_idx] = FALSE;
        return aNPC_SEARCH_ROUTE_BACKWARD;
    }

    tbl.now_dir = aNPC_pl_chk_drt_table[i];
    tbl.now_work_p->unit_info.direction = tbl.now_dir;
    tbl.initial_lookup = FALSE;
    return aNPC_SEARCH_ROUTE_FORWARD;
}


void aNPC_copy_route(Npc2RouteView* ctrl, aNPC_route_search_table_c* search, int n) {
    Npc2RouteNode* route = ctrl->route;
    int dir;
    int dir_flag;
    int i;
    int node_count;

    route->x = search->work[1].unit_info.x;
    route->z = search->work[1].unit_info.z;
    dir = search->work[0].unit_info.direction;
    route->direction = dir;
    route++;

    dir_flag = FALSE;
    for (i = 1, node_count = 1; i <= n; i++) {
        if (dir != (i + search->work)->unit_info.direction) {
            if (dir_flag == TRUE) {
                route->x = (i + search->work)->unit_info.x;
                route->z = (i + search->work)->unit_info.z;
                route->direction = dir;
                route++;
                node_count++;
            }

            dir_flag = FALSE;
            route->x = (i + 1 + search->work)->unit_info.x;
            route->z = (i + 1 + search->work)->unit_info.z;
            route->direction = (i + search->work)->unit_info.direction;
            route++;
            node_count++;

            dir = (i + search->work)->unit_info.direction;
        } else {
            dir_flag = TRUE;
        }
    }

    route->x = (n + search->work)->unit_info.x;
    route->z = (n + search->work)->unit_info.z;
    route->direction = (n + search->work)->unit_info.direction;
    ctrl->routeNodeCount = node_count;
}

#undef tbl
#undef NPC2_ABS

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/actors/ovl_Npc2/ac_npc2/func_8099CFA4_jp.s")

void aNPC_turn_to_another_route(NpcActionView* nactorx, Game_Play* play) {
    extern s32 func_8099CFA4_jp(NpcActionView*, Game_Play*, s32, s32, s32);
    u16 arg_data[6];
    u8 act_idx = 0;

    bzero(arg_data, sizeof(arg_data));
    if (func_8099CFA4_jp(nactorx, play, nactorx->moveUnitX, nactorx->moveUnitZ, TRUE) ==
        2) {
        act_idx = 3;
        arg_data[2] = (u16)nactorx->avoidPosX;
        arg_data[3] = (u16)nactorx->avoidPosZ;
    }

    aNPC_set_request_act(nactorx, 1, act_idx, 0, (u8*)arg_data);
}

s32 aNPC_avoid_obstacle(NpcActionView* npc, Game_Play* play) {
    extern void aNPC_turn_to_another_route(NpcActionView*, Game_Play*);
    s32 ret = FALSE;
    if (npc->interruptFlags & 4) {
        if (npc->collider.base.prop.ocFlags1 & 2) {
            if (npc->collider.base.prop.ocFlags2 & 1) {
                s16 angle = npc->actor.yawTowardsPlayer - npc->actor.shape.rot.y;
                if ((angle >= 0 ? angle : -angle) < 0x2000) {
                    aNPC_turn_to_another_route(npc, play);
                } else {
                    aNPC_set_request_act(npc, 1, 0, 0, D_809A1320_jp);
                }
                ret = TRUE;
            }
        }
    }
    return ret;
}

extern s32 func_8099CFA4_jp(NpcActionView*, Game_Play*, s32, s32, s32);
extern s32 D_809A2D78_jp[];

s32 aNPC_hate_player(NpcActionView* npc, Game_Play* play) {
    Actor* player = (Actor*)get_player_actor_withoutCheck(play);
    u16 args[6];
    u8 action;

    bzero(args, sizeof(args));
    args[0] = 1;

    if (player == NULL) {
        action = 0;
    } else {
        s32 idx;
        Npc2RouteView* ctrl = (Npc2RouteView*)D_809A1350_jp;
        s32 safeX;
        s32 safeZ;
        s32 playerX;
        s32 playerZ;
        s32 isLeft;
        s32 isTop;

        mFI_Wpos2UtNum(&playerX, &playerZ, player->world.pos);
        playerX--;
        playerZ--;

        isLeft = playerX < 3;
        isTop = playerZ < 3;
        idx = isLeft * 2 + isTop;
        safeX = ctrl->safeX[idx];
        safeZ = ctrl->safeZ[idx];

        if (npc->moveUnitX == safeX && npc->moveUnitZ == safeZ) {
            if (npc->actionStep == 0xFF) {
                if (npc->actionIndex == 3) {
                    action = 1;
                    args[2] = (u16)npc->avoidPosX;
                    args[3] = (u16)npc->avoidPosZ;
                } else {
                    action = 0;
                }
            } else {
                action = npc->actionIndex;
            }
        } else {
            if (func_8099CFA4_jp(npc, play, safeX, safeZ, FALSE) == 2) {
                Npc2RouteNode* route = ctrl->route;
                s32 dir = D_809A2D78_jp[((npc->actor.world.rot.y + 0x2000) >> 14) & 3];
                if (dir != route[0].direction) {
                    action = 3;
                } else {
                    action = 1;
                }

                args[2] = (u16)npc->avoidPosX;
                args[3] = (u16)npc->avoidPosZ;
            } else {
                action = 0;
            }
        }
    }

    return aNPC_set_request_act(npc, 1, action, 1, (u8*)args);
}

s32 aNPC_love_player(NpcActionView* npc, Game_Play* play) {
    s32 ret = FALSE;

    if (common_data.privateInfo->gender !=
        mNpc_GetLooks2Sex(npc->animal->id.looks)) {
        Npc2RouteView* ctrl = (Npc2RouteView*)D_809A1350_jp;
        Actor* player = (Actor*)get_player_actor_withoutCheck(play);
        u16 args[6];
        u8 action = 0;

        bzero(args, sizeof(args));
        args[0] = 1;

        if (npc->forceCallFlag == 0 && npc->forceCallTimer == 0) {
            npc->forceCallFlag = 1;
        }

        if (player != NULL) {
            s32 playerX;
            s32 playerZ;

            mFI_Wpos2UtNum(&playerX, &playerZ, player->world.pos);
            playerX--;
            playerZ--;

            if (npc->moveUnitX == playerX && npc->moveUnitZ == playerZ) {
                if (npc->actionStep == 0xFF && npc->actionIndex == 3) {
                    action = 1;
                    args[2] = (u16)npc->avoidPosX;
                    args[3] = (u16)npc->avoidPosZ;
                }
            } else if (func_8099CFA4_jp(npc, play, playerX, playerZ,
                                         FALSE) == 2) {
                Npc2RouteNode* route = ctrl->route;
                s32 dir = D_809A2D78_jp[((npc->actor.world.rot.y + 0x2000) >> 14) & 3];
                if (dir != route[0].direction) {
                    action = 3;
                } else {
                    action = 1;
                }

                args[2] = (u16)npc->avoidPosX;
                args[3] = (u16)npc->avoidPosZ;
            }
        }

        ret = aNPC_set_request_act(npc, 1, action, 1, (u8*)args);
    }

    return ret;
}

/* An initially missing friendship pointer is populated but not evaluated until later. */
s32 aNPC_chk_friendship_sub(NpcActionView* npc, Game_Play* play) {
    extern void aNPC_setP_friendship(NpcActionView*);
    extern s32 aNPC_hate_player(NpcActionView*, Game_Play*);
    extern s32 aNPC_love_player(NpcActionView*, Game_Play*);
    s8* friendship = npc->friendship;
    s32 result = FALSE;
    if (friendship == NULL) {
        if (ACTOR_FGNAME_GET_F000(npc->actor.fgName) == 0xE) {
            aNPC_setP_friendship(npc);
        }
    } else {
        s32 total = *friendship + npc->overFriendship;
        if (total < 0) {
            result = aNPC_hate_player(npc, play);
        } else if (total >= 129) {
            result = aNPC_love_player(npc, play);
        }
    }
    return result;
}

s32 aNPC_chk_friendship(NpcActionView* npc, Game_Play* play) {
    extern s32 aNPC_chk_friendship_sub(NpcActionView*, Game_Play*);
    s32 ret = FALSE;
    if ((npc->interruptFlags & 1) && ACTOR_FGNAME_GET_F000(npc->actor.fgName) != 0xD) {
        if (npc->actionIndex == 0 || npc->actionIndex == 1 || npc->actionIndex == 2) {
            ret = aNPC_chk_friendship_sub(npc, play);
        } else if (npc->actionStep == 0xFF) {
            ret = aNPC_chk_friendship_sub(npc, play);
        }
    }
    return ret;
}

s32 aNPC_think_chk_interrupt_proc(NpcActionView* npc, Game_Play* play) {
    s32 ret = FALSE;

    if (aNPC_chk_talk_start(npc) == TRUE) {
        ret = TRUE;
    } else if (aNPC_chk_right_hand(npc) == FALSE) {
        ret = TRUE;
    } else if (aNPC_chk_left_hand(npc) == FALSE) {
        ret = TRUE;
    } else {
        if (!(fabsf(npc->actor.speed) < 0.008f)) {
            if (aNPC_check_fatigue(npc) == TRUE) {
                aNPC_set_request_act(npc, 1, 0, 0, D_809A1320_jp);
                ret = TRUE;
            } else {
                ret = aNPC_avoid_obstacle(npc, play);
            }
        }

        if (ret == FALSE) {
            ret = aNPC_chk_friendship(npc, play);
        }
    }

    return ret;
}

void func_8099DF30_jp(NpcActionView* npc, Game_Play* play UNUSED) {
    aNPC_set_request_act(npc, 1, 0, 0, D_809A1320_jp);
}

void func_8099DF68_jp(NpcActionView* npc, Game_Play* play, s32 index) {
    if (index == 0) func_8099DF30_jp(npc, play);
}

void func_8099DF90_jp(NpcActionView* npc, Game_Play* play) {
    Actor* player = (Actor*)get_player_actor_withoutCheck(play);
    if (player != NULL && player->world.pos.z < 270.0f && !mEvNM_CheckJointEvent(npc->actor.fgName)) {
        npc->thinkEnd = TRUE;
    }
}

void func_8099DFF0_jp(NpcActionView* npc, Game_Play* play, s32 index) {
    D_809A2E04_jp[index](npc, play);
}

void aNPC_think_wander_decide_next(NpcActionView* npc, Game_Play* play) {
    Npc2RouteView* ctrl = (Npc2RouteView*)D_809A1350_jp;
    u8 type;
    u8 action;
    u16 args[6];

    type = 0;
    bzero(args, sizeof(args));

    if (aNPC_check_fatigue(npc) == TRUE) {
        action = 0;
    } else if (npc->actionIndex == 3) {
        action = 1;
        args[2] = (u16)npc->avoidPosX;
        args[3] = (u16)npc->avoidPosZ;
    } else {
        s32 x;
        s32 z;

        if (fqrand() < 0.75f) {
            action = 0;
        } else {
            s32* unitInfo = (s32*)ctrl->unitInfo;
            while (TRUE) {
                x = (s32)(fqrand() * 6.0f);
                z = (s32)(fqrand() * 6.0f);
                if (*(unitInfo + x + z * 6) != 0) {
                    break;
                }
            }

            if (func_8099CFA4_jp(npc, play, x, z, FALSE) == 2) {
                Npc2RouteNode* route = ctrl->route;
                s32 dir = D_809A2D78_jp[((npc->actor.world.rot.y + 0x2000) >> 14) & 3];
                if (dir != route[0].direction) {
                    action = 3;
                } else {
                    action = 1;
                }

                args[2] = (u16)npc->avoidPosX;
                args[3] = (u16)npc->avoidPosZ;
            } else {
                action = 0;
            }
        }
    }

    if (action == npc->actionIndex) {
        npc->actionStep = 0;
    }

    aNPC_set_request_act(npc, 1, action, type, (u8*)args);
}

void func_8099E3E0_jp(NpcActionView* npc, Game_Play* play) {
    if (npc->actionStep == 0xFF) aNPC_think_wander_decide_next(npc, play);
}

void func_8099E410_jp(NpcActionView* npc, Game_Play* play) {
    if (!aNPC_think_chk_interrupt_proc(npc, play)) func_8099E3E0_jp(npc, play);
}

void func_8099E44C_jp(NpcActionView* npc, Game_Play* play UNUSED) {
    npc->demoFlags = 0;
    npc->forceCallFlag = 0;
    aNPC_set_request_act(npc, 1, 0, 0, D_809A1320_jp);
}

void func_8099E48C_jp(NpcActionView* npc, Game_Play* play, s32 index) {
    D_809A2E0C_jp[index](npc, play);
}

u8 aNPC_think_out_of_room_route_check(NpcActionView* npc, Game_Play* play) {
    extern s32 func_8099CFA4_jp(NpcActionView*, Game_Play*, s32, s32, s32);
    extern s32 D_809A2D78_jp[];
    u8 action = 0;
    s32 result;
    s32 i;
    npc->moveUnitX = -1;
    npc->moveUnitZ = -1;
    for (i = 2; i < 4; i++) {
        result = func_8099CFA4_jp(npc, play, i, 6, 0);
        if (result == 2) {
            Npc2RouteView* ctrl = (Npc2RouteView*)D_809A1350_jp;
            s32 facing = D_809A2D78_jp[((npc->actor.world.rot.y + 0x2000) >> 14) & 3];
            if (facing != ctrl->route[0].direction) {
                action = 3;
            } else {
                action = 1;
            }
            break;
        }
        if (result == 1) {
            npc->thinkEnd = TRUE;
            break;
        }
    }
    return action;
}

s32 aNPC_think_out_of_room_chk_interrupt(NpcActionView* npc, Game_Play* play) {
    s32 ret = FALSE;
    if (aNPC_chk_talk_start(npc) == TRUE) {
        ret = TRUE;
    } else if (!aNPC_chk_right_hand(npc)) {
        ret = TRUE;
    } else if (!aNPC_chk_left_hand(npc)) {
        ret = TRUE;
    } else if (!(fabsf(npc->actor.speed) < 0.008f)) {
        ret = aNPC_avoid_obstacle(npc, play);
    }
    return ret;
}

void aNPC_think_out_of_room_main_proc(NpcActionView* npc, Game_Play* play) {
    if (!aNPC_think_out_of_room_chk_interrupt(npc, play)) {
        if (npc->actor.world.pos.z >= 294.0f) {
            npc->thinkEnd = TRUE;
        } else if (npc->actionStep == 0xFF) {
            u8 action = aNPC_think_out_of_room_route_check(npc, play);
            if (action == npc->actionIndex) {
                npc->actionStep = 0;
            }
            aNPC_set_request_act(npc, 1, action, 0, D_809A1320_jp);
        }
    }
}

void aNPC_think_out_of_room_init_proc(NpcActionView* npc, Game_Play* play) {
    u8 action;
    npc->forceCallFlag = 0;
    action = aNPC_think_out_of_room_route_check(npc, play);
    aNPC_set_request_act(npc, 1, action, 0, D_809A1320_jp);
}

void aNPC_think_out_of_room_proc(NpcActionView* npc, Game_Play* play, s32 index) {
    D_809A2E14_jp[index](npc, play);
}

void aNPC_think_exit_wait_decide_next_act_idx(NpcActionView* npc) {
    u16 arg_data[6];
    u8 act_idx = 1;
    s16 angle = 0x2000;

    bzero(arg_data, sizeof(arg_data));
    npc->demoFlags = 0x13B7;
    if (npc->actionIndex == 1) {
        npc->actionStep = 0;
        angle = 0x1000;
    }

    if ((npc->actor.shape.rot.y >= 0 ? npc->actor.shape.rot.y : -npc->actor.shape.rot.y) > angle) {
        act_idx = 3;
    }

    arg_data[2] = (u16)npc->actor.world.pos.x;
    arg_data[3] = 360;
    aNPC_set_request_act(npc, 4, act_idx, 3, (u8*)arg_data);
}

void aNPC_think_exit_wait_setup_exit_info(NpcActionView* npc) {
    func_80997EA4_jp(&npc->actor, 0x40B);
    npc->actor.world.pos.x = 0.0f;
    npc->actor.world.pos.z = 0.0f;
    aNPC_set_hide_request(npc, 1);
    func_8099C670_jp(0x4080);
    npc->thinkEnd = TRUE;
    npc->actor.colStatus.mass = 50;
}

s32 aNPC_think_exit_wait_chk_interrupt(NpcActionView* npc, Game_Play* play) {
    s32 result = FALSE;
    if (aNPC_chk_talk_start(npc) == TRUE) result = TRUE;
    else if (!aNPC_chk_right_hand(npc)) result = TRUE;
    else if (!aNPC_chk_left_hand(npc)) result = TRUE;
    return result;
}

void aNPC_think_exit_wait_main_proc(NpcActionView* npc, Game_Play* play) {
    if (!aNPC_think_exit_wait_chk_interrupt(npc, play) && npc->actionStep == 0xFF && !mDemo_Check(7, &npc->actor)) {
        if (npc->actionIndex == 1 && npc->actor.world.pos.z >= 360.0f) {
            aNPC_think_exit_wait_setup_exit_info(npc);
        } else {
            aNPC_think_exit_wait_decide_next_act_idx(npc);
        }
    }
}

void aNPC_think_exit_wait_init_proc(NpcActionView* npc, Game_Play* play UNUSED) {
    npc->forceCallFlag = 0;
    npc->actor.colStatus.mass = 0xFE;
    aNPC_set_be_out_home(npc);
    func_8099C670_jp(0xFFFF);
    if (!mDemo_Check(7, &npc->actor)) aNPC_think_exit_wait_decide_next_act_idx(npc);
}

void aNPC_think_exit_wait_proc(NpcActionView* npc, Game_Play* play, s32 index) {
    D_809A2E1C_jp[index](npc, play);
}

void aNPC_think_into_room_main_proc(NpcActionView* npc, Game_Play* play UNUSED) {
    if (npc->actionStep == 0xFF) {
        func_8099C670_jp(0x4080);
        npc->actor.colStatus.mass = 50;
        npc->thinkEnd = TRUE;
    }
}

void func_8099EAF8_jp(NpcActionView* npc, Game_Play* play UNUSED) {
    u16 arg_data[6];

    bzero(arg_data, sizeof(arg_data));

    npc->forceCallFlag = 0;
    npc->actor.colStatus.mass = 0xFE;
    npc->actor.shape.rot.y = -0x8000;
    npc->actor.world.rot.y = -0x8000;

    npc->actor.world.pos.x = 160.0f;
    npc->actor.world.pos.y = 40.0f;
    npc->actor.world.pos.z = 360.0f;

    aNPC_set_hide_request(npc, 0);
    func_8099C670_jp(0xFFFF);

    npc->animal->isHome = TRUE;
    npc->demoFlags = 0x13B7;

    func_80997EA4_jp(&npc->actor, 0x40B);

    arg_data[2] = 160;
    arg_data[3] = 300;
    aNPC_set_request_act(npc, 4, 1, 3, (u8*)arg_data);
}

void aNPC_think_into_room_proc(NpcActionView* npc, Game_Play* play, s32 index) {
    D_809A2E24_jp[index](npc, play);
}

typedef struct NpcCallback_7A4 {
    u8 unk_000[0x7A4];
    void (*run)(struct NpcCallback_7A4*, Game_Play*, s32);
} NpcCallback_7A4;

void aNPC_think_special_proc(NpcCallback_7A4* npc, Game_Play* play, s32 type) {
    npc->run(npc, play, type);
}

void aNPC_think_init_proc(NpcActionView* npc, Game_Play* play, s32 index) {
    npc->interruptFlags = 7;
    npc->thinkIndex = index;
    D_809A2E2C_jp[index](npc, play, 0);
    npc->thinkEnd = FALSE;
}

void aNPC_think_main_proc(NpcActionView* npc, Game_Play* play) {
    s32 index = npc->thinkIndex;
    D_809A2E2C_jp[index](npc, play, 1);
}

s32 func_8099ECA0_jp(NpcActionView* npc, Game_Play* play, s32 index, s32 procType) {
    s32 result = FALSE;
    switch (procType) {
        case 0: aNPC_think_init_proc(npc, play, index); break;
        case 1: result = aNPC_think_chk_interrupt_proc(npc, play); break;
        case 2: aNPC_think_main_proc(npc, play); break;
    }
    return result;
}

void aNPC_set_hide_request(NpcActionView* npc, u8 hide) {
    npc->hideRequest = hide;
    if (npc->hidden != hide && hide != TRUE) {
        npc->fatigue = 0;
        npc->mainMorphCounter = 0.0f;
        npc->subMorphCounter = 0.0f;
        npc->blendMorphCounter = 0.0f;
    }
}

void func_8099ED4C_jp(NpcActionView* npc, u8 hide) {
    aNPC_set_hide_request(npc, hide);
    npc->actor.shape.drawShadow = hide ^ 1;
    npc->hidden = hide;
}

void aNPC_field_schedule_think_init(NpcActionView* npc, Game_Play* play) {
    aNPC_think_init_proc(npc, play, D_809A2E48_jp[npc->scheduleStep]);
}

void aNPC_field_schedule_main_proc(NpcActionView* npc, Game_Play* play) {
    aNPC_think_main_proc(npc, play);
    if (npc->thinkEnd == TRUE) {
        npc->scheduleStep++;
        if (npc->scheduleStep > 2) {
            npc->scheduleStep = 2;
        }
        aNPC_field_schedule_think_init(npc, play);
    } else if (npc->scheduleStep == 2) {
        if (npc->scheduleType != npc->schedule->currentType && npc->talkCondition == 0) {
            aNPC_set_schedule(npc, play);
        }
    }
}

void aNPC_field_schedule_init_proc(NpcActionView* npc, Game_Play* play) {
    u8 index = 0;
    u8 hide = 0;
    if (!npc->animal->isHome) {
        index = 2;
        hide = 1;
        npc->actor.world.pos.x = 0.0f;
        npc->actor.world.pos.z = 0.0f;
    }
    func_8099ED4C_jp(npc, hide);
    npc->scheduleStep = index;
    aNPC_field_schedule_think_init(npc, play);
}

void aNPC_field_schedule_proc(NpcActionView* npc, Game_Play* play, s32 index) {
    D_809A2E54_jp[index](npc, play);
}

void aNPC_in_house_schedule_think_init(NpcActionView* npc, Game_Play* play) {
    aNPC_think_init_proc(npc, play, D_809A2E5C_jp[npc->scheduleStep]);
}

void aNPC_in_house_schedule_main_proc(NpcActionView* npc, Game_Play* play) {
    aNPC_think_main_proc(npc, play);
    if (npc->thinkEnd == TRUE) {
        npc->scheduleStep++;
        aNPC_in_house_schedule_think_init(npc, play);
    } else {
        u8 type = npc->schedule->currentType;
        if (npc->scheduleType != type) {
            if (type != 2 && npc->talkCondition == 0) {
                aNPC_set_schedule(npc, play);
            }
        }
    }
}

void aNPC_in_house_schedule_init_proc(NpcActionView* npc, Game_Play* play) {
    u8 step = 2;
    u8 hide = 0;
    if (!npc->animal->isHome && ACTOR_FGNAME_GET_F000(npc->actor.fgName) == 0xE) {
        step = 0;
        hide = 1;
        npc->actor.world.pos.x = 0.0f;
        npc->actor.world.pos.z = 0.0f;
    }
    func_8099ED4C_jp(npc, hide);
    npc->scheduleStep = step;
    aNPC_in_house_schedule_think_init(npc, play);
}

void func_8099F034_jp(NpcActionView* npc, Game_Play* play, s32 index) {
    D_809A2E68_jp[index](npc, play);
}

void aNPC_sleep_schedule_main_proc(NpcActionView* npc, Game_Play* play) {
    if (npc->scheduleType != npc->schedule->currentType) {
        aNPC_set_schedule(npc, play);
    }
}

void func_8099F098_jp(NpcActionView* npc, Game_Play* play) {
    func_8099ED4C_jp(npc, 1);
    aNPC_think_init_proc(npc, play, 0);
}

void func_8099F0D4_jp(NpcActionView* npc, Game_Play* play, s32 index) {
    D_809A2E70_jp[index](npc, play);
}

void func_8099F104_jp(NpcActionView* npc, Game_Play* play) {
    if (!aNPC_think_chk_interrupt_proc(npc, play) && npc->actionStep == 0xFF) {
        if (npc->actionIndex == 0) aNPC_think_main_proc(npc, play);
        else aNPC_think_init_proc(npc, play, 0);
    }
}

void func_8099F168_jp(NpcActionView* npc, Game_Play* play) {
    func_8099ED4C_jp(npc, 0);
    aNPC_think_init_proc(npc, play, 0);
}

void func_8099F1A4_jp(NpcActionView* npc, Game_Play* play, s32 index) {
    D_809A2E78_jp[index](npc, play);
}

void func_8099F1D4_jp(NpcActionView* npc, Game_Play* play) {
    aNPC_think_main_proc(npc, play);
}

void func_8099F1F4_jp(NpcActionView* npc, Game_Play* play) {
    func_8099ED4C_jp(npc, 0);
    aNPC_think_init_proc(npc, play, 2);
}

void func_8099F230_jp(NpcActionView* npc, Game_Play* play, s32 index) {
    D_809A2E80_jp[index](npc, play);
}

typedef struct NpcCallback_7C0 {
    u8 unk_000[0x7C0];
    void (*run)(struct NpcCallback_7C0*, Game_Play*, s32);
} NpcCallback_7C0;

void aNPC_special_schedule_proc(NpcCallback_7C0* npc, Game_Play* play, s32 type) {
    npc->run(npc, play, type);
}

void func_8099F284_jp(NpcActionView* npc, Game_Play* play) {
    s32 type = npc->scheduleType;
    D_809A2E88_jp[type](npc, play, 0);
}

void func_8099F2BC_jp(NpcActionView* npc, Game_Play* play, u8 type) {
    npc->scheduleType = type;
    func_8099F284_jp(npc, play);
}

void aNPC_set_schedule(NpcActionView* npc, Game_Play* play) {
    NpsSchedule* schedule = npc->schedule;
    func_8099F2BC_jp(npc, play, schedule->currentType);
}

void func_8099F308_jp(Actor* actor, Game_Play* play) {
    NpcActionView* npc = (NpcActionView*)actor;
    if (npc->scheduleType != 0xFF) D_809A2E88_jp[npc->scheduleType](npc, play, 1);
}

void func_8099F348_jp(NpcActionView* npc) {
    NpsSchedule* schedule = mNPS_get_schedule_area(&npc->animal->id);
    if (schedule == NULL) {
        schedule = &npc->fallbackSchedule;
        npc->fallbackSchedule.currentType = NPS_SCHEDULE_WANDER;
        npc->scheduleType = NPS_SCHEDULE_WANDER;
    } else {
        npc->scheduleType = schedule->currentType;
    }
    npc->schedule = schedule;
}

void aNPC_actor_init_common_proc(NpcActionView* npc, Game_Play* play) {
    npc->actor.update = npc->moveProc;
    npc->actor.draw = npc->drawProc;
    if (npc->scheduleType != 0xFF) {
        aNPC_set_schedule(npc, play);
        aNPC_action_proc(&npc->actor, play);
    }
    npc->mainMorphCounter = 0.0f;
    npc->subMorphCounter = 0.0f;
    npc->blendMorphCounter = 0.0f;
    func_809974FC_jp((NpcAnimActorView*)&npc->actor, play);
}

void aNPC_actor_init_for_normal(NpcActionView* npc, Game_Play* play) {
    extern void aNPC_actor_init_common_proc(NpcActionView*, Game_Play*);
    Actor* control = D_809A1350_jp;
    Animal_c* animal = npc->animal;
    npc->clothBankIndex = func_809961CC_jp((NpcClothLoadEntry*)(control + 1), animal->cloth);
    aNPC_actor_init_common_proc(npc, play);
}

void aNPC_actor_init_for_special(NpcActionView* npc, Game_Play* play) {
    NpcEvent* event = mNpc_GetSameEventNpc(npc->actor.fgName);
    if (event != NULL) {
        u16 cloth = event->clothId;
        if (cloth == 0) {
            u16 texture = event->textureId;
            if (((texture & 0xF000) >> 12) == 0xE) {
                s32 index = mNpc_SearchAnimalinfo(common_data.save.animals, event->textureId, ANIMAL_NUM_MAX);
                cloth = common_data.save.animals[index].cloth;
            }
        }
        if (cloth != 0) {
            Actor* control = D_809A1350_jp;
            npc->clothBankIndex = func_809961CC_jp((NpcClothLoadEntry*)(control + 1), cloth);
        }
    }
    aNPC_set_request_act(npc, 1, 0, 0, D_809A1320_jp);
    aNPC_actor_init_common_proc(npc, play);
}

void func_8099F534_jp(NpcActionView* npc, Game_Play* play) {
    switch ((npc->actor.fgName & 0xF000) >> 12) {
        case 0xE: aNPC_actor_init_for_normal(npc, play); break;
        case 0xD: aNPC_actor_init_for_special(npc, play); break;
    }
}

/* As with NPC1, native setter returns void, unlike GC. */
void aNPC_setP_friendship(NpcActionView* npc) {
    Animal_c* animal = npc->animal;
    s32 index;
    s8* friendship = NULL;
    index = mNpc_GetAnimalMemoryIdx(&common_data.privateInfo->playerId, animal->memories, ANIMAL_MEMORY_NUM);
    if (index != -1) {
        friendship = &animal->memories[index].friendship;
    }
    npc->friendship = friendship;
}

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/actors/ovl_Npc2/ac_npc2/func_8099F5F4_jp.s")

void aNPC_set_start_pos(Actor* actor) {
    extern s32 func_8099F5F4_jp(Actor*, int);
    extern int D_809A2EA0_jp[3][2];
    extern f32* D_809A2F18_jp[8];
    extern s16 D_809A2F38_jp[4];
    f32 rnd;
    int uz;
    int j;
    int idx;
    int uz_tbl[3][2];
    f32* check_p;
    int i;
    s16 angle;

    i = 0;
    mem_copy((u8*)uz_tbl, (u8*)D_809A2EA0_jp, sizeof(uz_tbl));
    uz = 0;
    idx = 0;
    while (TRUE) {
        check_p = D_809A2F18_jp[i];
        rnd = fqrand();
        for (j = 0; j < 3; j++) {
            if (rnd >= check_p[j]) {
                idx = (int)(fqrand() * 2.0f);
                uz = uz_tbl[j][idx];
                break;
            }
        }
        if (func_8099F5F4_jp(actor, uz) != TRUE) {
            if (uz_tbl[j][0] == uz_tbl[j][1]) {
                i |= 1 << j;
            } else {
                uz_tbl[j][idx] = uz_tbl[j][idx ^ 1];
            }
        } else {
            break;
        }
    }
    angle = D_809A2F38_jp[(int)(fqrand() * 4.0f)];
    actor->shape.rot.y = angle;
    actor->world.rot.y = angle;
    ((NpcActionView*)actor)->movementAngle = angle;
}

void func_8099F8C0_jp(NpcActionView* npc, int type) {
    NpsSchedule* schedule = &npc->fallbackSchedule;
    switch (type) {
        case 1:
            func_8099F348_jp(npc);
            break;
        case 2:
            schedule->currentType = 3;
            npc->schedule = schedule;
            npc->scheduleType = 3;
            break;
        case 3:
            schedule->currentType = 1;
            npc->schedule = schedule;
            npc->scheduleType = 1;
            break;
        case 4:
            schedule->currentType = 5;
            npc->schedule = schedule;
            npc->scheduleType = 5;
            break;
        default:
            schedule->currentType = 3;
            npc->schedule = schedule;
            npc->scheduleType = 3;
            break;
    }
}

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/actors/ovl_Npc2/ac_npc2/func_8099F964_jp.s")

void aNPC_actor_dt(Actor* actor, Game_Play* play) {
    NpcAnimationBanksView* ctrl = (NpcAnimationBanksView*)D_809A1350_jp;
    NpcActionView* npc = (NpcActionView*)actor;
    Actor* palActor = npc->palActor;

    if (common_data.clip.unk_090 != NULL) {
        common_data.clip.unk_090->effect_kill_all_proc(actor->fgName);
    }
    if (npc->rightHandActor != NULL) {
        Actor_delete(&npc->rightHandActor->actor);
        npc->rightHandActor = NULL;
    }
    if (palActor != NULL && palActor->part == ACTOR_PART_NPC) {
        ((NpcActionView*)palActor)->palActor = NULL;
    }
    if (actor->ct == NULL) {
        func_809968C8_jp(ctrl, (NpcAnimationSlotsView*)actor);
        cKF_SkeletonInfo_R_dt(&((NpcShadowView*)actor)->skeleton);
        cKF_SkeletonInfo_R_dt(&((NpcShadowView*)actor)->subSkeleton0);
        cKF_SkeletonInfo_R_dt(&((NpcShadowView*)actor)->subSkeleton1);
        ClObjPipe_dt(play, &npc->collider);
    }
    if (npc->event != NULL) {
        mNpc_UnRegistEventNpc(actor->fgName);
    }
}

void aNPC_actor_save_for_normal(Actor* actor) {
    NpcActionView* npc = (NpcActionView*)actor;
    Animal_c* animal = npc->animal;
    func_809964AC_jp(actor);
    animal->cloth = npc->cloth;
    if (npc->feelTimer == 0) {
        animal->mood = 0;
        animal->moodTime = 0;
    } else {
        s32 time = 0;
        if (animal->mood == 4) {
            animal->mood = 0;
        } else {
            time = npc->feelTimer / 1800;
        }
        animal->moodTime = time;
    }
    if (npc->scheduleType == 0 && npc->thinkIndex == 4) {
        aNPC_set_be_out_home(npc);
    }
}

void aNPC_actor_save_for_special(NpcActionView* npc) {
    NpcEvent* event = npc->event;
    if (event != NULL && ((event->npcId & 0xF000) >> 12) != 0xE && event->clothId != 0) {
        func_809964AC_jp(&npc->actor);
    }
}

void aNPC_actor_save(Actor* actor, Game_Play* play) {
    extern void aNPC_actor_save_for_normal(Actor*);
    extern void aNPC_actor_save_for_special(NpcActionView*);
    if (mEv_CheckTitleDemo() <= 0) {
        if (((actor->fgName & 0xF000) >> 12) == 0xE) {
            aNPC_actor_save_for_normal(actor);
        } else {
            aNPC_actor_save_for_special((NpcActionView*)actor);
        }
        mNpc_RenewalSetNpc(actor);
    }
}

int aNPC_actor_birth_check(Actor* actor, Game* game) {
    Game_Play* play = (Game_Play*)game;
    ActorInfo* info = &play->actorInfo;
    ActorListEntry* list = &info->actorLists[actor->part];
    Actor* current = list->head;
    u16 name = actor->fgName;
    int n;
    int ret = TRUE;

    for (n = list->unk_0; n != 0; n--) {
        if (current != actor && current->fgName == name &&
            (current->update != NULL || current->draw != NULL)) {
            Actor_delete(actor);
            actor->save = NULL;
            actor->dt = NULL;
            mNpc_RenewalSetNpc(actor);
            ret = FALSE;
            break;
        }
        current = current->next;
    }
    if (ret == TRUE) {
        NpcEvent* event = common_data.npcEvent;
        int i;
        for (i = 0; i < 5; i++) {
            if (event->use == TRUE && event->npcId == name) {
                Actor_delete(actor);
                actor->save = NULL;
                actor->dt = NULL;
                mNpc_RenewalSetNpc(actor);
                ret = FALSE;
                break;
            }
            event++;
        }
    }
    return ret;
}

void func_809A004C_jp(void) {
    extern void func_80996C78_jp(void);
    func_809966EC_jp();
    func_80996C78_jp();
}

void aNPC_set_safe_ut(Npc2RouteView* ctrl) {
    extern s32 D_809A2F40_jp[4][9];
    extern s32 D_809A2FD0_jp[4][9];

    int* unit_info_p = (int*)ctrl->unitInfo;
    int* safe_ux_p = ctrl->safeX;
    int* safe_uz_p = ctrl->safeZ;
    int i;
    int j;

    for (i = 0; i < 4; i++) {
        for (j = 0; j < 9; j++) {
            if (*(unit_info_p + D_809A2FD0_jp[i][j] * 6 + D_809A2F40_jp[i][j]) != 0) {
                *safe_ux_p = D_809A2F40_jp[i][j];
                *safe_uz_p = D_809A2FD0_jp[i][j];
                break;
            }
        }

        safe_ux_p++;
        safe_uz_p++;
    }
}

s32 aNPC_make_unitInfo_sub(int ux, int uz, int* unit_info_p) {
    int ret = 0;

    if (*((unit_info_p + ux) + uz * 6) == 0) {
        if (uz != 0 && *((unit_info_p + ux) + (uz - 1) * 6) == 0) {
            ret |= aNPC_UNIT_UP;
        }

        if (uz != (7 - 1) && *((unit_info_p + ux) + (uz + 1) * 6) == 0) {
            ret |= aNPC_UNIT_DOWN;
        }

        if (ux != 0 && *((unit_info_p + (ux - 1)) + uz * 6) == 0) {
            ret |= aNPC_UNIT_LEFT;
        }

        if (ux != (6 - 1) && *((unit_info_p + (ux + 1)) + uz * 6) == 0) {
            ret |= aNPC_UNIT_RIGHT;
        }
    }

    return ret;
}

void aNPC_make_unitInfo(Npc2RouteView* ctrl) {
    int table[7 * 6];
    int x;
    int z;
    u16* fg_p = func_8008A410_jp(1, 1);

    for (z = 0; z < 7; z++) {
        for (x = 0; x < 6; x++) {
            *((table + x) + z * 6) = *fg_p++ != 0xFFFF;
        }

        fg_p += (16 - 6);
    }

    {
        int* unit_info_p = (int*)ctrl->unitInfo;

        for (z = 0; z < 7; z++) {
            for (x = 0; x < 6; x++) {
                *unit_info_p = aNPC_make_unitInfo_sub(x, z, table);
                unit_info_p++;
            }

            /* Native exit tiles are initialized after every row. */
            ctrl->unitInfo[6][2] = aNPC_UNIT_UP;
            ctrl->unitInfo[6][3] = aNPC_UNIT_UP;
        }
    }

    aNPC_set_safe_ut(ctrl);
}

void func_809A0300_jp(u8 type, Actor* target, xyz_t* pos) {
    NpcAttention* request = &common_data.clip.unk_040->attentionRequest;

    request->type = type;
    request->actor = target;
    if (pos != NULL) {
        xyz_t_move(&request->pos, pos);
    }
}

typedef struct NpcRecordView {
    s16 active;
    u8 unk_02[0xA];
    RomOffset vromStart;
    u32 length;
    u32 loaded;
    u8 unk_18[0x38];
    s16 users;
    u8 unk_52;
    u8 state;
} NpcRecordView;

NpcRecordView* func_809A0344_jp(NpcRecordView* record, s32 count) {
    NpcRecordView* freeRecord = NULL;
    while (count != 0) {
        count--;
        if (record->active == 0) {
            freeRecord = record;
            break;
        }
        record++;
    }
    return freeRecord;
}

void func_809A0378_jp(NpcRecordView* records, s32 count, s16 objectId, u32 limit) {
    NpcRecordView* record;

    if (objectId != 0) {
        record = func_809A0344_jp(records, count);
        if (record != NULL) {
            ObjectOverlay* object = &gObjectTable[objectId];
            u32 length = object->vromEnd - object->vromStart;

            record->active = -objectId;
            record->vromStart = object->vromStart;
            if (length > limit) {
                length = limit;
            }
            record->length = length;
            record->users = 0;
            record->state = 1;
            record->loaded = 0;
        }
    }
}

typedef struct NpcRecordBankView {
    u8 unk_000[0x878];
    s32 primaryStart;
    s32 primaryCount;
    s32 secondaryStart;
    s32 secondaryCount;
} NpcRecordBankView;

void func_809A0408_jp(NpcRecordView* records, s16 primaryObject, s16 secondaryObject) {
    NpcRecordBankView* bank = (NpcRecordBankView*)D_809A1350_jp;

    func_809A0378_jp((NpcRecordView*)((u8*)records + (u32)bank->primaryStart * sizeof(NpcRecordView)), bank->primaryCount, primaryObject, 0x2800);
    func_809A0378_jp((NpcRecordView*)((u8*)records + (u32)bank->secondaryStart * sizeof(NpcRecordView)), bank->secondaryCount, secondaryObject, 0x1620);
}

void func_809A049C_jp(NpcRecordView* records, s32 index, s16 objectId) {
    if (index != -1) {
        NpcRecordView* record = (NpcRecordView*)((u8*)records + (u32)index * sizeof(NpcRecordView));

        if (record->users > 0) {
            record->users--;
            if (record->users == 0) {
                record->active = 0;
                record->state = 3;
            }
        } else {
            record->active = 0;
            record->state = 3;
        }
    }
}

typedef struct NpcRecordOwner {
    u8 unk_000[0x26];
    s16 primaryIndex;
    u8 unk_028[0x6E0];
    s32 secondaryIndex;
    u8 unk_70C[0x2C];
    s16 primaryObject;
    s16 secondaryObject;
} NpcRecordOwner;

void func_809A049C_jp(NpcRecordView*, s32, s16);

void func_809A0500_jp(NpcRecordView* records, NpcRecordOwner* owner) {
    func_809A049C_jp(records, owner->primaryIndex, owner->primaryObject);
    owner->primaryIndex = -1;
    func_809A049C_jp(records, owner->secondaryIndex, owner->secondaryObject);
    owner->secondaryIndex = -1;
}

s32 func_809A0558_jp(NpcRecordView* records, NpcRecordOwner* owner) {
    s32 ready = TRUE;
    ready &= records[owner->primaryIndex].active > 0;
    ready &= records[owner->secondaryIndex].active > 0;
    return ready;
}

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/actors/ovl_Npc2/ac_npc2/func_809A059C_jp.s")

s32 aNPC_check_dma_cloth_data(s32 idx) {
    s32 ret = FALSE;
    if (idx >= 0 && idx < ANIMAL_NUM_MAX) {
        Animal_c* animal = &common_data.save.animals[idx];
        if (!func_80996590_jp(animal->cloth)) {
            func_809964EC_jp(animal->cloth);
        } else {
            ret = TRUE;
        }
    } else {
        ret = TRUE;
    }
    return ret;
}

s32 aNPC_setupNpc_check(s8 idx, u16 name) {
    s32 res;
    s32 ret = FALSE;
    if (((name & 0xF000) >> 12) == 0xD) {
        NpcEvent* event;
        res = FALSE;
        event = mNpc_GetSameEventNpc(name);
        if (event != NULL) {
            u16 cloth = event->clothId;
            if (cloth != 0) {
                if (!func_80996590_jp(cloth)) {
                    func_809964EC_jp(cloth);
                } else {
                    res = TRUE;
                }
            } else {
                res = event->textureId;
                if (((res & 0xF000) >> 12) == 0xE) {
                    res = aNPC_check_dma_cloth_data(mNpc_SearchAnimalinfo(common_data.save.animals, event->textureId, ANIMAL_NUM_MAX));
                } else {
                    res = TRUE;
                }
            }
        } else {
            res = TRUE;
        }
    } else {
        res = aNPC_check_dma_cloth_data(idx);
    }
    if (res == TRUE) {
        ret = TRUE;
    }
    return ret;
}

s32 aNPC_setupActor_sub(Game_Play* play, s8 idx, u16 name, s16 profile, xyz_t* pos, s16 mvlist_no, s16 arg) {
    s32 ret = FALSE;
    if (aNPC_setupNpc_check(idx, name) == TRUE) {
        if (Actor_info_make_actor(&play->actorInfo, play, profile, pos->x, pos->y, pos->z, 0, 0, 0,
                                  play->unk_00E4, play->unk_00E5, mvlist_no, name, arg, idx, -1) != NULL) {
            ret = TRUE;
        }
    }
    return ret;
}

s32 aNPC_setupActor_proc(Game_Play* play, u16 name, s8 idx, s32 mvlist_no, s16 arg, s32 bx, s32 bz,
                         s32 ux, s32 uz) {
    extern s16 D_809A3060_jp[];
    extern f32 D_FLT_809A313C_jp[];
    s16 profile;
    xyz_t pos;

    profile = 0x71;
    switch ((name & 0xF000) >> 12) {
        case 0xD:
            switch (name) {
                case 0xD003:
                    if (common_data.unk10A6B == 1) {
                        name = 0xD012;
                    }
                    break;
                case 0xD008:
                case 0xD009:
                case 0xD00A:
                case 0xD00B:
                    if (mEv_CheckFirstJob() == TRUE) {
                        name = name + 0x11;
                    } else if (common_data.shop_status == 3) {
                        switch (name) {
                            case 0xD009:
                                name = 0xD03A;
                                break;
                            case 0xD00A:
                                name = 0xD03B;
                                break;
                            case 0xD00B:
                                name = 0xD03C;
                                break;
                            default:
                                name = 0xD01E;
                                break;
                        }
                    }
                    break;
            }
            profile = D_809A3060_jp[name - 0xD000];
            break;
        case 0xE:
            break;
    }

    {
        f32 x;
        f32 z;
        mFI_BkNum2WposXZ(&x, &z, bx, bz);
        pos.x = x + D_FLT_809A313C_jp[ux];
        pos.z = z + D_FLT_809A313C_jp[uz];
        pos.y = mCoBG_GetBgY_OnlyCenter_FromWpos(pos, 0.0f);
    }
    return aNPC_setupActor_sub(play, idx, name, profile, &pos, mvlist_no, arg);
}

void func_809A0A98_jp(void* ptr) {
    zelda_free(ptr);
}

void aNPC_dma_draw_data_proc(u8* dst, u16 name) {
    extern s32 func_809A059C_jp(u16);
    extern u8 D_E05000[];
    s32 idx = func_809A059C_jp(name);
    u8 data[0x64];
    RomOffset offset = (RomOffset)D_E05000 + idx * 0x64 + 8;

    DmaMgr_RequestSyncDebug(data, offset,
                            sizeof(data), "../ac_npc_ctrl.c_inc", 1142);
    mem_copy(dst, data, sizeof(data));
}

s32 func_809A0B34_jp(ObjectExchangeBank* bank, s32 count, s32 size) {
    s32 i;
    for (i = 0; i < count; i++) {
        if (mSc_secure_exchange_keep_bank(bank, 0, size) == 0) {
            break;
        }
    }
    return i;
}

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/actors/ovl_Npc2/ac_npc2/func_80545034.s")

void func_805453b8(Actor* actor, Game_Play* play) {
    if (common_data.clip.unk_040 != NULL) {
        common_data.clip.unk_040 = NULL;
    }
}

/* Assign the nearest visible NPC in each native sex category. */
void func_809A0E50_jp(Game_Play* play) {
    ActorListEntry* list = &play->actorInfo.actorLists[ACTOR_PART_NPC];
    s32 count = list->unk_0;
    Npc* target = (Npc*)list->head;

    for (; count > 0; target = (Npc*)target->actor.next) {
        s32 remaining = list->unk_0 - 1;
        Actor* male = NULL;
        Actor* other = NULL;
        f32 maleDistance = 3840.0f;
        f32 otherDistance = 3840.0f;
        Npc* npc = (Npc*)list->head;

        while (remaining != 0) {
            if (npc != target && npc->hideFlag == FALSE) {
                f32 distance = search_position_distance(&target->actor.world.pos, &npc->actor.world.pos);

                if (mNpc_GetNpcSex(&npc->actor) == NPC_SEX_MALE) {
                    if (distance < maleDistance) {
                        maleDistance = distance;
                        male = &npc->actor;
                    }
                } else if (distance < otherDistance) {
                    otherDistance = distance;
                    other = &npc->actor;
                }
            }
            remaining--;
            npc = (Npc*)npc->actor.next;
        }
        target->nearestMale = male;
        target->nearestNonMale = other;
        if (maleDistance < otherDistance) {
            target->nearestNpc = male;
        } else {
            target->nearestNpc = other;
        }
        count--;
    }
}


s32 aNPC_check_cond_to_greeting(NpcActionView* npc) {
    int ret = TRUE;
    if (npc->actor.ct != NULL || npc->palActor != NULL || npc->palActorIgnoreTimer != 0 || npc->hidden == TRUE) {
        ret = FALSE;
    } else {
        switch (func_809967C4_jp((NpcMoodView*)npc)) {
            case 2:
            case 3:
            case 4:
                ret = FALSE;
                break;
        }
    }
    return ret;
}

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/actors/ovl_Npc2/ac_npc2/func_809A1020_jp.s")

void func_809A121C_jp(void) {
    NpcAttention* attention = &common_data.clip.unk_040->attention;
    NpcAttention* request = &common_data.clip.unk_040->attentionRequest;

    if (request->type != 0) {
        mem_copy((u8*)attention, (u8*)request, sizeof(NpcAttention));
    } else {
        bzero(attention, sizeof(NpcAttention));
    }
    request->type = 0;
}

extern void func_809A0E50_jp(Game_Play*);
extern void func_809A1020_jp(Game_Play*);

void func_80545604(Actor* thisx, Game_Play* game_play) {
    func_80995D68_jp(thisx);
    func_809A0E50_jp(game_play);

    if (mEv_CheckTitleDemo() <= 0) {
        func_809A1020_jp(game_play);
    }

    func_809A121C_jp();

    if (common_data.clip.unk_040->setupActor_proc == NULL &&
        (u8)common_data.unk_107E1 != 0) {
        Npc2RouteView* ctrl = (Npc2RouteView*)thisx;

        aNPC_make_unitInfo(ctrl);
        ctrl->routeNodeCount = 0;
        common_data.clip.unk_040->setupActor_proc =
            aNPC_setupActor_proc;
    }
}
