#include "m_rcp.h"
/* Established GameCube names for matching native roles. */
#define aNPC_think_in_block_main_proc func_8097E254_jp
#define aNPC_think_leave_house_init_proc func_8097DFA8_jp
#define aNPC_think_in_block_init_proc func_8097E35C_jp
#define aNPC_think_pitfall_main_proc func_8097E464_jp
#define aNPC_think_pitfall_init_proc func_8097E520_jp
#define aNPC_think_sleep_main_proc func_8097E63C_jp
#define aNPC_field_schedule_main_proc func_8097E9B8_jp
#define aNPC_in_house_schedule_main_proc func_8097EB54_jp
#define aNPC_sleep_schedule_main_proc func_8097ED70_jp

#define aNPC_act_get_chg_cloth func_8097B854_jp
#define aNPC_act_get_pull_wait func_8097B718_jp
#define aNPC_think_wander_check_ones_way func_8097D460_jp

#define aNPC_keep_cloth_data_area func_80973FAC_jp

#define aNPC_setupActor_proc func_80980328_jp
#define aNPC_get_overlay_area_proc func_80980624_jp
#define aNPC_free_overlay_area_proc func_80980764_jp
#define aNPC_get_actor_area_proc func_80980830_jp
#define aNPC_keep_actor_class func_80980AE8_jp
#define aNPC_check_cond_to_greeting func_809811E8_jp
#define aNPC_set_talk_area_info func_80981738_jp

#include "alignment.h"
#define aNPC_actor_schedule func_8097F47C_jp
#define aNPC_check_dma_cloth_data func_809800CC_jp
#define aNPC_setupNpc_check func_80980168_jp
#define aNPC_setupActor_sub func_8098026C_jp
#define aNPC_get_overlay_area_proc_sub func_809805C0_jp
#define aNPC_free_actor_area_proc func_80980950_jp
#define aNPC_dma_draw_data_proc func_809809FC_jp
#define aNPC_keep_n_overlay_area func_80980C2C_jp
#define aNPC_keep_s_overlay_area func_80980C58_jp
#define aNPC_keep_k_overlay_area func_80980C84_jp
#define aNPC_keep_e_overlay_area func_80980CB0_jp

#include "libc/stddef.h"
#include "macros.h"
#include "game.h"
#include "audio.h"
#include "overlays/actors/ovl_HandOverItem/ac_handOverItem.h"
#include "overlays/actors/ovl_Tools/ac_tools.h"
#include "overlays/actors/ovl_House/ac_house.h"

#define aNPC_actor_dt func_8097F94C_jp
#define aNPC_actor_save_for_normal func_8097FA44_jp
#define aNPC_actor_save_for_special func_8097FB5C_jp
#define aNPC_actor_save func_8097FBAC_jp
#define aNPC_actor_birth_check func_8097FC44_jp
#define aNPC_reset_out_of_door_flg func_80981520_jp
#define aNPC_reset_umb_open_flg func_80981594_jp

#define aNPC_talk_end_check func_8097A43C_jp
#define aNPC_act_talk_wait func_8097A528_jp
#define aNPC_act_talk_init_proc func_8097A6A4_jp
#define aNPC_act_trans_init_proc func_8097B418_jp
#define aNPC_act_get_init_proc func_8097BA5C_jp
#define aNPC_talk_demo_proc func_8097A408_jp
#define aNPC_act_talk func_8097A61C_jp

/* Established GameCube names for matching native roles; retain N64 linker symbols. */
#define aNPC_act_into_house_approach func_8097A828_jp
#define aNPC_act_into_house_into func_8097A940_jp
#define aNPC_check_entrance_npc func_8097AB90_jp
#define aNPC_check_entrance_humanoid func_8097AC60_jp
#define aNPC_act_leave_house_wait func_8097AD14_jp
#define aNPC_act_umb_open_init_proc func_8097AF8C_jp
#define aNPC_act_pitfall_totter func_8097BBD4_jp
#define aNPC_act_revive_init_proc func_8097BDBC_jp
#define aNPC_act_walk_init_proc func_809791C8_jp
#define aNPC_act_run_init_proc func_8097937C_jp
#define aNPC_setup_greeting_end func_8097965C_jp
#define aNPC_make_aroundNpcInfoList func_809798A8_jp
#define aNPC_decide_AB_Actor func_80979AB4_jp
#define aNPC_copy_cloth func_80979C04_jp
#define aNPC_act_greeting_turn func_8097A140_jp
#define aNPC_request_house func_809786DC_jp
#define aNPC_check_arrive_destination func_8097875C_jp
#define aNPC_act_search_move func_809789A8_jp
#define aNPC_act_to_point_move func_80978D3C_jp
#define aNPC_act_return_trans_item func_80978F0C_jp
#define aNPC_setup_stay_my_house func_809786A0_jp
#define aNPC_set_feel_info func_80978800_jp
#define aNPC_check_live_target func_809788E8_jp
#define aNPC_act_wait func_80978918_jp
#define aNPC_actor_draw func_8097866C_jp
#define aNPC_blockRangeCheck func_80976C74_jp
#define aNPC_circleRangeCheck func_80976D9C_jp
#define aNPC_circleRangeRevice func_80976E90_jp
#define aNPC_moveRangeCheck2 func_80976F74_jp
#define aNPC_entranceCheck_sub func_809770B4_jp
#define aNPC_around_obj_check func_809776B4_jp
#define aNPC_moveRangeCheck func_8097703C_jp
#define aNPC_set_over_friendship func_809771DC_jp
#define aNPC_forward_check_sub func_80977274_jp
#define aNPC_forward_check func_8097736C_jp
#define aNPC_position_move func_80977588_jp
#define aNPC_set_condition_info func_809777B0_jp
#define aNPC_set_mv_angl func_8097742C_jp
#define aNPC_angle_calc func_8097760C_jp
#define aNPC_set_body_angle func_80977644_jp
#define aNPC_set_shadow_pos func_80977B0C_jp
#define aNPC_set_chn_base func_80977B8C_jp
#define aNPC_set_left_hand_item func_80977D80_jp
#define aNPC_setupAction func_8097782C_jp
#define aNPC_actor_draw_before func_80977C90_jp
#define aNPC_set_right_hand_item func_80977CDC_jp
#define aNPC_set_foot_eff func_80977E18_jp
#define aNPC_actor_move_hide func_809778D0_jp
#define aNPC_actor_move_show_after func_80977970_jp
#define aNPC_actor_move_show_before func_80977910_jp
#define aNPC_actor_move_show func_80977A00_jp
#define aNPC_actor_move func_80977AB0_jp
#define aNPC_actor_init_for_special func_8097F27C_jp
#define aNPC_actor_init_common_proc func_8097F1C0_jp
#define aNPC_actor_init_for_normal func_8097F230_jp
#define aNPC_set_start_pos func_8097F450_jp
#define aNPC_think_wander_main_proc func_8097DB2C_jp
#define aNPC_WalkSe func_809759B0_jp
#define aNPC_TumbleSe func_80975A08_jp
#define aNPC_takeout_right_item func_80975AEC_jp
#define aNPC_check_look_range func_80975DBC_jp
#define aNPC_look_target func_80975E20_jp
#define aNPC_putaway_right_item func_80975A60_jp
#define aNPC_clear_left_hand_info func_80975CBC_jp
#define aNPC_chk_left_hand func_80975CD8_jp
#define aNPC_setup_talk_start func_80976604_jp
#define aNPC_set_talk_info_force_call func_80976838_jp
#define aNPC_talk_request_event_npc func_80976714_jp
#define aNPC_normal_talk_request func_809767D4_jp
#define aNPC_talk_request_normal_npc func_809769A0_jp
#define aNPC_set_talk_info_talk_request_check func_809766B8_jp
#define aNPC_talk_request_check func_80976A64_jp
#define aNPC_force_talk_request func_80976870_jp
#define aNPC_chk_right_hand func_80975C38_jp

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

#include "m_demo.h"
#include "c_keyframe.h"
#include "sys_math_atan.h"
#include "sys_matrix.h"
#include "ac_npc.h"
typedef char Npc_native_size_check[sizeof(Npc) == 0x93C ? 1 : -1];
#include "m_lib.h"
#include "m_player_lib.h"
#include "m_common_data.h"
#include "sys_math.h"
#include "attributes.h"
#include "m_actor_dlftbls.h"
#include "m_object.h"
#include "m_std_dma.h"
#include "overlays/gamestates/ovl_play/m_play.h"

typedef struct NpcTalkArea {
    u32 frame;
    Actor* talkActor;
    f32 radiusSquared;
    xyz_t center;
} NpcTalkArea;

typedef struct NpcControl {
    /* 0x000 */ Actor actor;
    /* 0x174 */ u8 unk_174[0x79C];
    /* 0x910 */ NpcTalkArea talkArea;
    /* 0x928 */ Actor* doorExitActor;
    /* 0x92C */ s32 doorExitTimer;
    /* 0x930 */ Actor* umbrellaOpenActor;
    /* 0x934 */ s32 umbrellaOpenTimer;
    /* 0x938 */ u8 unk_938[4];
} NpcControl;

void func_8053a354(Actor* thisx, Game_Play* game_play);
void func_8053a6fc(Actor* thisx, Game_Play* game_play);
void func_8053aab0(Actor* thisx, Game_Play* game_play);

#if 0
ActorProfile Npc_Profile = {
    /* */ ACTOR_NPC,
    /* */ ACTOR_PART_7,
    /* */ ACTOR_FLAG_10 | ACTOR_FLAG_20,
    /* */ 0x0000,
    /* */ GAMEPLAY_KEEP,
    /* */ sizeof(Npc),
    /* */ func_8053a354,
    /* */ func_8053a6fc,
    /* */ func_8053aab0,
    /* */ (void*)none_proc1,
    /* */ NULL,
};
#endif

extern ClObjPipe_Init aNPC_CoInfoData;
extern CollisionCheck_Status_Init aNPC_StatusData;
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

const char RO_STR_809837C0_jp[24] = "../ac_npc_cloth.c_inc";
const char RO_STR_809837D8_jp[24] = "../ac_npc_cloth.c_inc";
const char RO_STR_809837F0_jp[24] = "../ac_npc_cloth.c_inc";
const char RO_STR_80983808_jp[24] = "../ac_npc_cloth.c_inc";

s32 func_809735B0_jp(NpcClothLoadEntry* entry, s32 index) {
    OSMesgQueue* queue;
    NpcClothBank* bank = &entry->texture;
    s32 done = 0;

    if (bank->request.vrom == 0) {
        queue = &bank->queue;

        osCreateMesgQueue(queue, &bank->message, 1);
        DmaMgr_RequestAsync(&bank->request, bank->dst, (RomOffset)D_B68000 + index * 512, 512, 0, queue,
                            NULL, RO_STR_809837C0_jp, 61);
    } else if (osRecvMesg(&bank->queue, NULL, OS_MESG_NOBLOCK) == 0) {
        done = 1;
    }
    return done;
}

s32 func_8097366C_jp(NpcClothLoadEntry* entry, s32 index) {
    OSMesgQueue* queue;
    NpcClothBank* bank = &entry->palette;
    s32 done = 0;

    if (bank->request.vrom == 0) {
        queue = &bank->queue;

        osCreateMesgQueue(queue, &bank->message, 1);
        DmaMgr_RequestAsync(&bank->request, bank->dst, (RomOffset)D_B88000 + index * 32, 32, 0, queue,
                            NULL, RO_STR_809837D8_jp, 98);
    } else if (osRecvMesg(&bank->queue, NULL, OS_MESG_NOBLOCK) == 0) {
        done = 1;
    }
    return done;
}

void func_80973728_jp(Actor* actor) {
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
            done = func_809735B0_jp(entry, index);
            if (!func_8097366C_jp(entry, index)) {
                done = 0;
            }
            if (done == 1) {
                entry->loading = 0;
            }
        }
    }
}

void func_8097381C_jp(NpcClothLoadEntry* entry, s32 index) {
    DmaMgr_RequestSyncDebug(entry->texture.dst, (RomOffset)D_B68000 + index * 512, 512, RO_STR_809837F0_jp, 182);
}

void func_80973870_jp(NpcClothLoadEntry* entry, s32 index) {
    DmaMgr_RequestSyncDebug(entry->palette.dst, (RomOffset)D_B88000 + index * 32, 32, RO_STR_80983808_jp, 217);
}

extern Actor* D_80981970_jp;

void func_809738C4_jp(void) {
    Actor* control = D_80981970_jp;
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
            func_8097381C_jp(entry, index);
            func_80973870_jp(entry, index);
            entry->loading = 0;
        }
    }
}

void func_809739A0_jp(void) {
    Actor* control = D_80981970_jp;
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

s32 func_80973AD8_jp(NpcClothLoadEntry* entry, u16 item) {
    s32 i;

    for (i = 0; i < 10; i++, entry++) {
        if (entry->item == item) {
            return i;
        }
    }
    return -1;
}

s32 func_80973B8C_jp(NpcClothLoadEntry* entry, u16 item) {
    s32 index = func_80973AD8_jp(entry, item);

    if (index != -1) {
        entry[index].initFlag = 0;
        entry[index].useCount++;
    }
    return index + 1;
}

s32 func_80973BF4_jp(NpcClothLoadEntry* entry) {
    s32 i;

    for (i = 0; i < 10; i++, entry++) {
        if (entry->bankId != 0xFF && entry->item == 0) {
            return i;
        }
    }
    return -1;
}

s32 func_80973CE8_jp(NpcClothLoadEntry* entry) {
    s32 i;

    for (i = 0; i < 10; i++, entry++) {
        if (entry->bankId != 0xFF && entry->loading == 0 && entry->initFlag == 0 && entry->useCount == 0) {
            return i;
        }
    }
    return -1;
}

void func_80973E6C_jp(Actor* actor) {
    s32 index = ((Npc*)actor)->clothBankIndex - 1;
    if (index >= 0) {
        Actor* control = D_80981970_jp;
        NpcClothLoadEntry* entry = (NpcClothLoadEntry*)(control + 1);
        entry[index].useCount--;
    }
}

void func_80973EAC_jp(u16 item) {
    Actor* control = D_80981970_jp;
    NpcClothLoadEntry* entry = (NpcClothLoadEntry*)(control + 1);
    s32 i = func_80973AD8_jp(entry, item);

    if (i == -1) {
        i = func_80973BF4_jp(entry);
        if (i == -1) {
            i = func_80973CE8_jp(entry);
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

s32 func_80973F50_jp(u16 item) {
    s32 i;
    Actor* control = D_80981970_jp;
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

void aNPC_keep_cloth_data_area(ObjectExchangeBank* exc) {
    Actor* control = D_80981970_jp;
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


void func_809740AC_jp(void) {
    func_809739A0_jp();
    func_809738C4_jp();
}

/* GameCube aNPC_change_cloth_data; shares the native request with NPC2. */
#define aNPC_change_cloth_data func_809740D4_jp
s32 aNPC_change_cloth_data(Npc* npc) {
    Actor* control = D_80981970_jp;
    u16 cloth = common_data.npcClothChangeItem;
    s32 ret = FALSE;
    func_80973EAC_jp(cloth);
    func_809738C4_jp();
    if (func_80973F50_jp(cloth) == TRUE) {
        if (((cloth & 0xF000) >> 12) != 2 || ((cloth & 0xF00) >> 8) != 4) {
            common_data.npcClothChangeItem = cloth = 0x2400;
        }
        npc->clothBankIndex = func_80973B8C_jp((NpcClothLoadEntry*)(control + 1), cloth);
        ret = TRUE;
    }
    return ret;
}

s32 func_80974184_jp(Npc* npc) {
    s32 mood = 0;

    if (!(npc->demoFlags & 0x1000)) {
        Animal_c* animal = npc->npcInfo.animal;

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
    NpcAnimationBank banks[20];
} NpcAnimationBanksView;

void func_809741B4_jp(ObjectExchangeBank* exc) {
    NpcAnimationBanksView* ctrl = (NpcAnimationBanksView*)D_80981970_jp;
    int bankId = exc->num;
    NpcAnimationBank* bank;
    int i;
    if (mSc_secure_exchange_keep_bank(exc, 0, 0xF000) != 0) {
        ctrl->objectBankIndex = bankId;
        ctrl->bankStorage = exc->status[bankId].segment;
    } else {
        ctrl->objectBankIndex = -1;
    }
    bank = ctrl->banks;
    for (i = 0; i < 20; i++) {
        bank->id = -1;
        bank->useCount = 0;
        bank++;
    }
    ctrl->allocatedCount = 0;
}



void func_80974270_jp(NpcAnimationBank* bank, s32 idx) {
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

void func_809742A0_jp(NpcAnimationBanksView* actor, NpcAnimationSlotsView* slots) {
    NpcAnimationBank* banks = actor->banks;

    func_80974270_jp(banks, slots->mainBank);
    func_80974270_jp(banks, slots->subBank0);
    func_80974270_jp(banks, slots->subBank1);
}

s32 func_809742F4_jp(NpcAnimationBanksView* actor, s32 id) {
    NpcAnimationBank* bank = actor->banks;
    s32 i;

    for (i = 0; i < 20; i++, bank++) {
        if (id == bank->id) {
            bank->useCount++;
            return i;
        }
    }
    return -1;
}

s32 func_809743A4_jp(NpcAnimationBanksView* actor) {
    int count = actor->allocatedCount;
    NpcAnimationBank* bank;
    int i;
    if (count < 20) {
        bank = actor->banks;
        for (i = 0; i < 20; i++) {
            if (bank->id < 0) {
                bank->useCount = 0;
                actor->allocatedCount++;
                return i;
            }
            bank++;
        }
    } else {
        bank = &actor->banks[19];
        for (i = 19; i >= 0; i--) {
            if (bank->useCount == 0) {
                return i;
            }
            bank--;
        }
    }
    return -1;
}

extern u8* D_809821CC_jp[];
extern u8 D_6000000[];

u8* func_809744A0_jp(NpcAnimationBanksView* actor, s32 slot, s32 part) {
    u32 bank = (u32)actor->bankStorage + (u32)slot * 0xC00;
    u32 off = ((u32)D_809821CC_jp[part] - (u32)D_6000000 + 8);
    return (u8*)(bank - off);
}

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/actors/ovl_Npc/ac_npc/func_809744E0_jp.s")

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/actors/ovl_Npc/ac_npc/func_80974610_jp.s")

typedef struct NpcAnimationBankRequest {
    NpcAnimDataView* animation;
    s32 id;
} NpcAnimationBankRequest;

s8 func_80974610_jp(NpcAnimationBanksView* actor, NpcAnimationBankRequest* request, u8** data);

void func_809746BC_jp(NpcAnimationBanksView* actor, NpcAnimationSlotsView* slots, NpcAnimationBankRequest* main,
                      NpcAnimationBankRequest* sub0, NpcAnimationBankRequest* sub1) {
    func_809742A0_jp(actor, slots);
    slots->mainBank = func_80974610_jp(actor, main, &slots->mainBankData);
    slots->subBank0 = func_80974610_jp(actor, sub0, &slots->subBank0Data);
    slots->subBank1 = func_80974610_jp(actor, sub1, &slots->subBank1Data);
}

extern u8* func_809744E0_jp(NpcAnimationBanksView*, s32, s32, s32);

void func_80974734_jp(void) {
    NpcAnimationBanksView* ctrl = (NpcAnimationBanksView*)D_80981970_jp;
    NpcAnimationBank* bank = ctrl->banks;
    int i;
    for (i = 0; i < 20; i++) {
        if (bank->useCount != 0) {
            func_809744E0_jp(ctrl, i, bank->id, 0);
        } else {
            bank->id = -1;
        }
        bank++;
    }
}

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/actors/ovl_Npc/ac_npc/func_809747BC_jp.s")

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/actors/ovl_Npc/ac_npc/func_80974884_jp.s")

extern NpcAnimationBankRequest D_80981974_jp[];
extern NpcAnimationBankRequest D_809820C4_jp;
extern s32 D_809821A4_jp[];

extern s32 func_809747BC_jp(Actor*, s32);
extern void func_80974884_jp(Actor*, NpcAnimDataView*);

void func_809749D0_jp(Actor* actor, s32 seqNo, s32 talkFlag) {
    NpcAnimActorView* npc = (NpcAnimActorView*)actor;
    NpcAnimationBanksView* ctrl =
        (NpcAnimationBanksView*)D_80981970_jp;
    NpcAnimationBankRequest* mainInfo;
    NpcAnimationBankRequest* subInfo0;
    NpcAnimationBankRequest* subInfo1;
    NpcAnimDataView* mainAnim;
    NpcAnimDataView* anim0;
    NpcAnimDataView* anim1;
    f32 current;

    seqNo = func_809747BC_jp(actor, seqNo);
    mainInfo = &D_80981974_jp[seqNo];

    if (npc->subAnimType == 0) {
        subInfo0 = mainInfo;
    } else {
        subInfo0 =
            &D_80981974_jp[D_809821A4_jp[npc->subAnimType]];
    }

    if (npc->talkType == 0) {
        subInfo1 = mainInfo;
    } else {
        subInfo1 = &D_809820C4_jp;
    }

    func_809746BC_jp(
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

    func_80974884_jp(actor, mainAnim);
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

s32 func_80974CFC_jp(Actor* actor, NpcSoundTiming* timing) {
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

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/actors/ovl_Npc/ac_npc/func_80974D88_jp.s")

void func_80974F08_jp(Actor* actor, NpcAnimationSound* sound) {
    extern s32 func_80974CFC_jp(Actor*, NpcSoundTiming*);
    extern void func_80975980_jp(Actor*, u16);

    if (func_80974CFC_jp(actor, &sound->timing) == TRUE) {
        func_80975980_jp(actor, sound->soundId);
    }
}

void func_80974F4C_jp(Actor* actor, Game_Play* play) {
    extern void func_80974D88_jp(Actor*, Game_Play*, xyz_t*, NpcSoundTiming*);
    extern void func_80974F08_jp(Actor*, NpcAnimationSound*);
    NpcPoseFrameView* npc = (NpcPoseFrameView*)actor;

    if (!(npc->demoFlags & 0x800)) {
        func_80974D88_jp(actor, play, &npc->feet[0], &npc->footstepTiming[0]);
        func_80974D88_jp(actor, play, &npc->feet[1], &npc->footstepTiming[1]);
    }
    {
        s32 count = npc->soundCount;
        NpcAnimationSound* sound = (NpcAnimationSound*)npc->soundData;

        while (count != 0) {
            func_80974F08_jp(actor, sound);
            sound++;
            count--;
        }
    }
}

extern s8* D_80982994_jp[2][2];

void func_80974FD8_jp(NpcAnimActorView* npc, Game_Play* play) {
    FrameControl* fc = &npc->main.frameControl;
    s32 lastCur = (s32)fc->currentFrame;
    s32 mainData = (s32)npc->mainData;
    s32 subData0 = (s32)npc->subData0;
    s32 subData1 = (s32)npc->subData1;
    s8* partTable =
        D_80982994_jp[npc->subAnimType != 0][npc->talkType == 1];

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

    func_80974F4C_jp(&npc->actor, play);
}


typedef struct NpcTalkAnimationView {
    Actor actor;
    u8 unk_174[0x800 - 0x174];
    u8 forceTalking;
} NpcTalkAnimationView;

s32 func_809750E0_jp(Actor* actor) {
    extern s32 func_8009E6D4_jp(void);
    NpcTalkAnimationView* npc = (NpcTalkAnimationView*)actor;
    s32 active = FALSE;

    if (((mDemo_Check(DEMO_TYPE_SPEAK, actor) == TRUE || mDemo_Check(DEMO_TYPE_TALK, actor) == TRUE) &&
         func_8009E6D4_jp() == TRUE) || npc->forceTalking != 0) {
        active = TRUE;
    }
    return active;
}

NpcFaceFrame* func_80975158_jp(s32 type, s32 pattern, s32 frame, s32 part) {
    extern NpcFaceFrame*** D_80982AC4_jp[];

    return &D_80982AC4_jp[part][pattern][type][frame];
}

u8 func_80975190_jp(s32 type, s32 pattern, s32 part) {
    extern u8** D_80982AF4_jp[];

    return D_80982AF4_jp[part][pattern][type];
}

void func_809751BC_jp(NpcFaceSequence* sequence, u8 type, s32 part, s32 wait, u8 loops) {
    extern f32 D_FLT_80982AFC_jp[];
    extern NpcFaceFrame* func_80975158_jp(s32, s32, s32, s32);
    extern u8 func_80975190_jp(s32, s32, s32);
    u8 pattern = (u8)(fqrand() * D_FLT_80982AFC_jp[part]);
    NpcFaceFrame* frame = func_80975158_jp(type, pattern, 0, part);

    sequence->type = type;
    sequence->pattern = pattern;
    sequence->framesLeft = func_80975190_jp(type, pattern, part);
    sequence->texture = frame->texture;
    if (wait == -1) {
        sequence->ticksLeft = frame->duration;
    } else {
        sequence->ticksLeft = wait;
    }
    sequence->loopsLeft = loops;
}

void func_80975300_jp(NpcFaceSequence* sequence) {
    sequence->texture = sequence->stoppedTexture;
    sequence->ticksLeft = 0;
    sequence->framesLeft = 0;
    sequence->loopsLeft = 1;
}

void func_80975320_jp(NpcFaceSequence* sequence, s32 part) {
    extern NpcFaceFrame* func_80975158_jp(s32, s32, s32, s32);
    NpcFaceFrame* frame;

    sequence->framesLeft--;
    frame = func_80975158_jp(sequence->type, sequence->pattern, sequence->framesLeft, part);
    sequence->texture = frame->texture;
    sequence->ticksLeft = frame->duration;
}

void func_80975370_jp(NpcFaceSequence* sequence, s32 part) {
    extern void func_809751BC_jp(NpcFaceSequence*, u8, s32, s32, u8);
    extern void func_80975320_jp(NpcFaceSequence*, s32);

    if (sequence->previousType != sequence->type) {
        func_809751BC_jp(sequence, sequence->type, part, -1, 1.0f + RANDOM_F(3));
    } else if (sequence->ticksLeft == 0) {
        if (sequence->framesLeft == 0) {
            sequence->loopsLeft--;
            if (sequence->loopsLeft == 0) {
                func_809751BC_jp(sequence, sequence->type, part, 32 + RANDOM(16), 1.0f + RANDOM_F(3));
            } else {
                func_809751BC_jp(sequence, sequence->type, part, -1, sequence->loopsLeft);
            }
        } else {
            func_80975320_jp(sequence, part);
        }
    } else {
        sequence->ticksLeft--;
    }
}

void func_809755A0_jp(NpcFaceSequence* sequence, s32 part) {
    extern void func_809751BC_jp(NpcFaceSequence*, u8, s32, s32, u8);
    extern void func_80975320_jp(NpcFaceSequence*, s32);

    if (sequence->previousType != sequence->type) {
        func_809751BC_jp(sequence, sequence->type, part, 0, 1.0f + RANDOM_F(3));
    } else if (sequence->ticksLeft == 0) {
        if (sequence->framesLeft == 0) {
            sequence->loopsLeft--;
            if (sequence->loopsLeft == 0) {
                func_809751BC_jp(sequence, sequence->type, part, 0, 1.0f + RANDOM_F(3));
            } else {
                func_809751BC_jp(sequence, sequence->type, part, 0, sequence->loopsLeft);
            }
        } else {
            func_80975320_jp(sequence, part);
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

void func_809757B4_jp(NpcSampleDataView* actor, NpcSampleCursorView* cursor) {
    cursor->sample = (cursor->index + actor->samples)[-1];
}

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/actors/ovl_Npc/ac_npc/func_809757D0_jp.s")

typedef struct NpcRangeView {
    u8 unk_000[0x1A4];
    f32 unk_1A4;
    u8 unk_1A8[0x582];
    u8 unk_72A;
    u8 unk_72B[0x11];
    f32 unk_73C;
} NpcRangeView;

void func_80975954_jp(NpcRangeView* npc) {
    if (npc->unk_72A == 0) {
        npc->unk_73C = 1.0f;
    }
    npc->unk_1A4 = npc->unk_73C;
}

void func_80975980_jp(Actor* actor, u16 id) {
    sAdo_OngenTrgStart((u16)id, &actor->world.pos);
}

void aNPC_WalkSe(xyz_t* pos) {
    extern s32 func_80070D28_jp(xyz_t, s32);
    s32 label = sAdo_Get_WalkLabel(func_80070D28_jp(*pos, 0));
    sAdo_NpcWalkSe((u16)label, pos);
}

void aNPC_TumbleSe(xyz_t* pos) {
    extern s32 func_80070D28_jp(xyz_t, s32);
    sAdo_OngenTrgStart((u16)sAdo_Get_KokeruLabel(func_80070D28_jp(*pos, 0)), pos);
}

s32 aNPC_putaway_right_item(Npc* npc) {
    extern u8 D_80982B04_jp[];
    extern u16 D_80981940_jp[];
    extern s32 func_8097BF90_jp(Npc*, u8, u8, u8, u16*);
    s32 result = TRUE;
    if (common_data.clip.toolClip != NULL) {
        if (common_data.clip.toolClip->aTOL_chg_request_mode_proc(&npc->actor, (ToolActor*)npc->rightHandActor, 1) == TRUE) {
            s32 index = npc->rightHandItemType - 1;
            func_8097BF90_jp(npc, 4, D_80982B04_jp[index], 0, D_80981940_jp);
            result = FALSE;
        }
    }
    return result;
}

s32 func_80975AEC_jp(Npc* npc) {
    extern s32 D_80982B08_jp[];
    extern u8 D_80982B07_jp[];
    extern u16 D_80981940_jp[];
    extern s32 func_8097BF90_jp(Npc*, u8, u8, u8, u16*);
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
            kind = (u8)npc->unk_85F[0] /* native umbrella tool type */;
            if (npc->requestUmbFlag == TRUE) {
                mode = 3;
            }
        } else {
            kind = D_80982B08_jp[requested];
        }
        tool = common_data.clip.toolClip->aTOL_birth_proc(kind, mode, (ToolActor*)npc, (Game_Play*)gamePT, -1, &bank);
        if (tool == NULL) {
            if (bank != -1 && npc->requestUmbFlag == TRUE) {
                npc->requestUmbFlag = FALSE;
            }
        } else {
            npc->rightHandItemType = requested;
            npc->rightHandRequestType = 0;
            npc->rightHandActor = &tool->actor;
            if (mode == 3) {
                npc->subAnimType = 1;
            }
            func_8097BF90_jp(npc, 4, D_80982B07_jp[requested], 0, D_80981940_jp);
            xyz_t_move(&tool->actor.world.pos, &npc->actor.world.pos);
            result = FALSE;
        }
    }
    return result;
}

s32 aNPC_chk_right_hand(Npc* npc) {
    extern s32 func_80975AEC_jp(Npc*);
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
                result = func_80975AEC_jp(npc);
            } else {
                result = aNPC_putaway_right_item(npc);
            }
            break;
    }
    return result;
}

void aNPC_clear_left_hand_info(Npc* actor) {
    actor->leftHandType = 0;
    actor->leftHandItem = 0;
    actor->leftHandAfterMode = 0;
    actor->leftHandPresent = 0;
    actor->leftHandActor = NULL;
}

s32 aNPC_chk_left_hand(Npc* npc) {
    extern s32 func_80975C38_jp(Npc*);
    extern u16 D_80981940_jp[];
    extern s32 func_8097BF90_jp(Npc*, u8, u8, u8, u16*);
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
                func_8097BF90_jp(npc, 4, 0xD, 0, D_80981940_jp);
                result = FALSE;
            }
        } else {
            npc->rightHandRequestType = 3;
            func_80975C38_jp(npc);
        }
        result = FALSE;
    }
    return result;
}

s32 func_80975DBC_jp(Npc* npc, xyz_t* pos) {
    s16 angle;
    s32 result = FALSE;
    angle = search_position_angleY(&npc->actor.world.pos, pos);
    angle -= npc->actor.shape.rot.y;
    if ((angle >= 0 ? angle : -angle) < 0x3000) {
        result = TRUE;
    }
    return result;
}

void func_80975E20_jp(Npc* npc, Game_Play* play) {
    extern s32 func_809761C0_jp(Npc*, u8, u8, Actor*, xyz_t*);
    Actor* target = NULL;
    u8 priority = 1;
    if (npc->palActor != NULL) {
        switch (npc->actionIndex) {
            case 5:
            case 6:
                if (npc->talkTurn != 2) {
                    target = npc->palActor;
                    priority = 4;
                }
                break;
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
        func_809761C0_jp(npc, priority, 1, target, NULL);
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
            if (func_80975DBC_jp(npc, &pos) == TRUE) {
                func_809761C0_jp(npc, 2, attention->type, attention->actor, &attention->pos);
            }
        }
    }
}

#include "m_field_info.h"
#include "m_npc_walk.h"
#include "6E3240.h"

/* Native NPC actions and schedules, named using corresponding GameCube routines. */
#define aNPC_get_animal_friendship func_80979598_jp
#define aNPC_setup_greeting_end_sub func_80979608_jp
#define aNPC_set_feel func_80979BD8_jp
#define aNPC_set_cloth func_80979E5C_jp
#define aNPC_reset_end_words func_80979ECC_jp
#define aNPC_act_into_house_chg_into_step func_8097A7A4_jp
#define aNPC_act_into_house_umb_close func_8097A8D8_jp
#define aNPC_act_into_house_init_proc func_8097AA58_jp
#define aNPC_act_leave_house_turn func_8097ADFC_jp
#define aNPC_act_umb_open_main_proc func_8097AF10_jp
#define aNPC_check_obj_crs_player func_8097C148_jp
#define aNPC_think_go_home_check_entrance func_8097DD60_jp
#define aNPC_think_go_home_init_proc func_8097DEB0_jp
#define aNPC_think_in_block_check_humanoid func_8097E0B0_jp
#define aNPC_setP_friendship func_8097F3A8_jp
#define aNPC_check_entrance_pl func_8097AAF8_jp
#define aNPC_act_trans_set_arg_data func_8097B1D0_jp
#define aNPC_act_trans_move func_8097B1F8_jp
#define aNPC_act_get_move func_8097B5C0_jp
#define aNPC_act_trans func_8097B264_jp
#define aNPC_act_trans_wait func_8097B2C4_jp
#define aNPC_act_trans_send_mail func_8097B314_jp
#define aNPC_act_get func_8097B620_jp
#define aNPC_act_get_pull func_8097B6B0_jp
#define aNPC_act_get_putaway func_8097B818_jp
#define aNPC_act_get_return func_8097B908_jp
#define aNPC_think_in_block_chg_native_info func_8097E0F0_jp
#define aNPC_think_in_block_setup_end func_8097E158_jp
#define aNPC_think_sleep_init_proc func_8097E6C0_jp
#define aNPC_check_entrance func_80977194_jp
#define aNPC_set_act_obj func_80978874_jp
#define aNPC_act_move func_80978960_jp
#define aNPC_act_turn_init_proc func_809794EC_jp
#define aNPC_set_feel_sub func_80979B78_jp
#define aNPC_get_greeting_step func_8097A0D0_jp
#define aNPC_act_greeting_approach func_8097A1CC_jp
#define aNPC_act_greeting_wait func_8097A22C_jp
#define aNPC_set_request_act func_8097BF90_jp
#define aNPC_chk_request_act func_8097BE90_jp
#define aNPC_action_proc func_8097C00C_jp
#define aNPC_calc_fatigue func_8097776C_jp
#define aNPC_act_search_turn func_80978E04_jp
#define aNPC_act_to_point_turn func_80978E80_jp
#define aNPC_check_fatigue func_8097CBD0_jp
#define aNPC_setup_talk_end func_80976670_jp
#define aNPC_act_trans_main_proc func_8097B37C_jp
#define aNPC_act_get_main_proc func_8097B9C0_jp
#define aNPC_think_wander_next_act func_8097DAFC_jp
#define aNPC_think_go_home_main_proc func_8097DE54_jp
#define aNPC_think_proc func_8097E7F4_jp
#define aNPC_field_schedule_think_init func_8097E960_jp
#define aNPC_in_house_schedule_init_proc func_8097EC28_jp
#define aNPC_sleep_schedule_init_proc func_8097EE3C_jp
#define aNPC_stand_schedule_main_proc func_8097EEC0_jp
#define aNPC_first_set_schedule func_8097F148_jp
#define aNPC_set_hide_request func_8097E860_jp
#define aNPC_act_wait_main_proc func_80978F88_jp
#define aNPC_act_walk_main_proc func_809790C8_jp
#define aNPC_set_avoid_pos func_80977468_jp
#define aNPC_set_dst_pos func_809774A0_jp
#define aNPC_act_greeting_chg_step func_8097A0FC_jp
#define aNPC_act_greeting_chg_cloth func_8097A2F8_jp
#define aNPC_act_greeting_main_proc func_8097A334_jp
#define aNPC_act_leave_house_init_proc func_8097AEA0_jp
#define aNPC_act_umb_close_init_proc func_8097B0A0_jp
#define aNPC_act_ensou_init_proc func_8097BB40_jp
#define aNPC_act_pitfall_chg_step func_8097BBA0_jp
#define aNPC_act_pitfall_fall func_8097BC78_jp
#define aNPC_act_pitfall_init_proc func_8097BCF8_jp
#define aNPC_set_hide_flg func_8097E8A0_jp
#define aNPC_think_sleep_set_force_schedule func_8097E5F4_jp
#define aNPC_think_init_proc func_8097E770_jp
#define aNPC_think_main_proc func_8097E7BC_jp
#define aNPC_check_chg_schedule func_8097E8E8_jp
#define aNPC_schedule_init_proc func_8097F084_jp
#define aNPC_set_schedule func_8097F0E4_jp
#define aNPC_schedule_proc func_8097F108_jp
#define aNPC_in_house_schedule_think_init func_8097EB24_jp
#define aNPC_sleep_schedule_think_init func_8097ECF8_jp
#define aNPC_stand_schedule_init_proc func_8097EF38_jp
#define aNPC_wander_schedule_main_proc func_8097EFAC_jp
#define aNPC_wander_schedule_init_proc func_8097EFF4_jp
#define aNPC_act_greeting_init_proc func_8097A3A0_jp
#define aNPC_think_wait_init_proc func_8097D400_jp
#define aNPC_think_wait_proc func_8097D438_jp
#define aNPC_think_into_house_init_proc func_8097DF0C_jp
#define aNPC_think_wander_init_proc func_8097DB60_jp
#define aNPC_act_wait_proc func_80979098_jp
#define aNPC_act_walk_proc func_8097924C_jp
#define aNPC_act_run_proc func_80979404_jp
#define aNPC_act_turn_proc func_80979568_jp
#define aNPC_act_greeting_proc func_8097A3D8_jp
#define aNPC_act_talk_proc func_8097A740_jp
#define aNPC_act_into_house_proc func_8097AAC8_jp
#define aNPC_act_leave_house_proc func_8097AEE0_jp
#define aNPC_act_umb_open_proc func_8097B000_jp
#define aNPC_act_umb_close_proc func_8097B0CC_jp
#define aNPC_act_trans_proc func_8097B47C_jp
#define aNPC_act_get_proc func_8097BAE4_jp
#define aNPC_act_ensou_proc func_8097BB70_jp
#define aNPC_act_pitfall_proc func_8097BD54_jp
#define aNPC_act_revive_proc func_8097BE3C_jp
#define aNPC_think_wander_proc func_8097DBA0_jp
#define aNPC_think_go_home_proc func_8097DEDC_jp
#define aNPC_think_into_house_proc func_8097DF78_jp
#define aNPC_think_leave_house_proc func_8097E080_jp
#define aNPC_think_in_block_proc func_8097E434_jp
#define aNPC_think_pitfall_proc func_8097E5C4_jp
#define aNPC_think_sleep_proc func_8097E71C_jp
#define aNPC_field_schedule_proc func_8097EAF4_jp
#define aNPC_in_house_schedule_proc func_8097ECC8_jp
#define aNPC_sleep_schedule_proc func_8097EE90_jp
#define aNPC_stand_schedule_proc func_8097EF7C_jp
#define aNPC_wander_schedule_proc func_8097F030_jp
#define aNPC_act_talk_main_proc func_8097A670_jp
#define aNPC_act_leave_house_main_proc func_8097AE6C_jp
#define aNPC_act_pitfall_main_proc func_8097BCC4_jp
#define aNPC_act_into_house_main_proc func_8097AA1C_jp
#define aNPC_act_walk_chg_data_proc func_8097915C_jp
#define aNPC_act_run_chg_data_proc func_80979310_jp
#define aNPC_act_turn_chg_data_proc func_80979480_jp
#define aNPC_act_wait_chg_data_proc func_80979004_jp
#define aNPC_act_wait_init_proc func_80979050_jp
#define aNPC_act_run_main_proc func_8097927C_jp
#define aNPC_act_turn_main_proc func_80979434_jp
#define aNPC_act_talk_chg_step func_8097A4BC_jp
#define aNPC_act_into_house_chg_step func_8097A770_jp
#define aNPC_act_leave_house_chg_step func_8097ACE0_jp
#define aNPC_act_turn func_80978DE0_jp

#define aNPC_act_umb_close_main_proc func_8097B030_jp
#define aNPC_act_anm_seq func_80978EE8_jp
#define aNPC_act_talk_turn func_8097A4F0_jp
#define aNPC_act_into_house_turn func_8097A7F0_jp
#define aNPC_act_leave_house_out_of_door func_8097ADC4_jp
#define aNPC_act_revive_main_proc func_8097BD84_jp
#define aNPC_act_ensou_main_proc func_8097BB14_jp
#define aNPC_think_demo_allways func_8097CC34_jp
#define aNPC_check_home_block func_8097E928_jp

extern void func_80976284_jp(Actor*);
extern void func_80974734_jp(void);
extern void func_8097B0FC_jp(Npc*, u8);
extern void func_8097B4AC_jp(Npc*, u8);
extern void aNPC_act_return_trans_item(Npc*);
extern u8 D_80983463_jp[];
void aNPC_act_trans_set_arg_data(Npc* npc);
void aNPC_act_trans_move(Npc* npc, Game_Play* play);
void aNPC_act_get_move(Npc* npc, Game_Play* play);
void aNPC_act_trans(Npc* npc, Game_Play* play);
void aNPC_act_trans_wait(Npc* npc, Game_Play* play);
void aNPC_act_trans_send_mail(Npc* npc, Game_Play* play);
void aNPC_act_get(Npc* npc, Game_Play* play);
void aNPC_act_get_pull(Npc* npc, Game_Play* play);
void aNPC_act_get_putaway(Npc* npc, Game_Play* play);
void aNPC_act_get_return(Npc* npc, Game_Play* play);
void func_8097B96C_jp(Npc* npc, Game_Play* play);
void aNPC_think_in_block_chg_native_info(Actor* actor, f32 x, f32 z);
void aNPC_think_in_block_setup_end(Npc* npc);
void func_8097E1E4_jp(Npc* npc);
void aNPC_think_sleep_init_proc(Npc* npc, Game_Play* play);
void func_8097F418_jp(Npc* npc);
void aNPC_set_start_pos(Npc* npc);
void func_8097FD50_jp(void);
void func_80980CDC_jp(NpcOverlaySlot* slot, s32 count);
extern u8 aNPC_entranceCheck_sub(xyz_t*);
extern s32 aNPC_check_arrive_destination(Npc*);
extern s32 D_8098332C_jp[];
extern s32 D_80983338_jp[];
extern u8 D_8098336C_jp[];
extern s32 aNPC_act_search_move(Npc*);
void aNPC_setup_talk_start(Npc* npc, Game_Play* play);
void aNPC_check_entrance(Actor* actor);
void aNPC_set_body_angle(Actor* actor);
void aNPC_set_condition_info(Npc* npc);
void aNPC_setup_stay_my_house(Npc* npc);
void aNPC_set_act_obj(Npc* npc, Game_Play* play);
s32 aNPC_act_move(Npc* npc);
void aNPC_act_turn_init_proc(Npc* npc, Game_Play* play);
void aNPC_set_feel_sub(Npc* npc);
u8 aNPC_get_greeting_step(Actor* actor);
void aNPC_act_greeting_approach(Npc* npc, Game_Play* play);
void aNPC_act_greeting_wait(Npc* npc, Game_Play* play);
extern void (*D_809834D8_jp[])(Npc*, Game_Play*, s32);
extern void func_80978874_jp(Npc*, Game_Play*);
extern void (*D_80983428_jp[])(Npc*, Game_Play*);
extern void (*D_8098346C_jp[])(Npc*, Game_Play*);
extern void func_8097D8C8_jp(Npc*);
extern s32 func_8097D110_jp(Npc*, Game_Play*);
extern s16 D_809835B8_jp[];
extern f32 D_FLT_809835C0_jp[], D_FLT_809835D0_jp[];
extern s32 func_8097CA48_jp(Npc*);
extern void func_8097DDBC_jp(Npc*, Game_Play*);
extern s32 D_8098361C_jp[];
extern u8 D_8098362C_jp[];
extern void func_80974FD8_jp(NpcAnimActorView*, Game_Play*);
s32 aNPC_set_request_act(Npc* npc, u8 priority, u8 idx, u8 type, u16* args);
void aNPC_chk_request_act(Npc* npc, Game_Play* play);
void aNPC_action_proc(Actor* actor, Game_Play* play);
void aNPC_setup_talk_end(Npc* npc);
void aNPC_act_trans_main_proc(Npc* npc, Game_Play* play);
void aNPC_act_get_main_proc(Npc* npc, Game_Play* play);
void aNPC_think_wander_next_act(Npc* npc);
void aNPC_think_go_home_main_proc(Npc* npc, Game_Play* play);
s32 aNPC_think_proc(Npc* npc, Game_Play* play, s32 idx, s32 type);
void aNPC_field_schedule_think_init(Npc* npc, Game_Play* play, u8 step);
void aNPC_in_house_schedule_init_proc(Npc* npc, Game_Play* play);
void aNPC_sleep_schedule_init_proc(Npc* npc, Game_Play* play);
void aNPC_stand_schedule_main_proc(Npc* npc, Game_Play* play);
void aNPC_think_main_proc(Npc* npc, Game_Play* play);
void aNPC_schedule_init_proc(Npc* npc, Game_Play* play);
void aNPC_set_schedule(Npc* npc, Game_Play* play);
void aNPC_first_set_schedule(Npc* npc);
void aNPC_set_hide_request(Npc* npc, u8 hide);
void aNPC_actor_init_common_proc(Npc* npc, Game_Play* play);
extern s32 (*D_809832D0_jp[])(Npc*);
extern u8 D_80983374_jp[];
extern void aNPC_act_get_chg_cloth(Npc*, Game_Play*);
extern void aNPC_setup_greeting_end(Npc*);
extern void (*D_80983380_jp[])(Npc*, Game_Play*);
extern u8 D_809834AC_jp[];
extern void func_8097E860_jp(Npc*, u8);
void aNPC_act_wait_main_proc(Npc* npc, Game_Play* play);
void aNPC_act_walk_main_proc(Npc* npc, Game_Play* play);
void aNPC_set_avoid_pos(Npc* npc, f32 x, f32 z, u8 direction);
void aNPC_set_dst_pos(Npc* npc, f32 x, f32 z);
void aNPC_act_greeting_chg_step(Npc* npc, u8 step);
void aNPC_act_greeting_chg_cloth(Npc* npc, Game_Play* play);
void aNPC_act_greeting_main_proc(Npc* npc, Game_Play* play);
void aNPC_act_leave_house_init_proc(Npc* npc, Game_Play* play);
void aNPC_act_umb_close_init_proc(Npc* npc, Game_Play* play);
void aNPC_act_ensou_init_proc(Npc* npc, Game_Play* play);
void aNPC_act_pitfall_chg_step(Npc* npc, u8 step);
void aNPC_act_pitfall_fall(Npc* npc, Game_Play* play);
void aNPC_act_pitfall_init_proc(Npc* npc, Game_Play* play);
void aNPC_set_hide_flg(Npc* npc, u8 hide);
void aNPC_think_sleep_set_force_schedule(Npc* npc);
extern void (*D_809835F8_jp[])(Npc*, Game_Play*, s32);
extern void (*D_80983678_jp[])(Npc*, Game_Play*, s32);
extern s32 D_80983638_jp[];
extern s32 D_80983650_jp[];
extern void func_8097E8A0_jp(Npc*, u8);
extern void func_80979F00_jp(Npc*, Game_Play*);
extern void func_8097A0FC_jp(Npc*, u8);
extern u16 D_80981940_jp[];
extern s32 func_8097BF90_jp(Npc*, u8, u8, u8, u16*);
extern void func_809774A0_jp(Npc*, f32, f32);
extern void func_8097DBD0_jp(Npc*);
void aNPC_think_init_proc(Npc* npc, Game_Play* play, s32 idx);
s32 aNPC_check_chg_schedule(Npc* npc, s32 step);
void func_8097F0BC_jp(Npc* npc, Game_Play* play, u8 type);
void aNPC_schedule_proc(Actor* actor, Game_Play* play);
void aNPC_in_house_schedule_think_init(Npc* npc, Game_Play* play);
void aNPC_sleep_schedule_think_init(Npc* npc, Game_Play* play, u8 step);
void aNPC_stand_schedule_init_proc(Npc* npc, Game_Play* play);
void aNPC_wander_schedule_main_proc(Npc* npc, Game_Play* play);
void aNPC_wander_schedule_init_proc(Npc* npc, Game_Play* play);
void func_8097ED30_jp(Npc* npc, Game_Play* play);
s32 aNPC_act_turn(Npc* npc);
s32 aNPC_check_home_block(Npc* npc);
void aNPC_calc_fatigue(Npc* npc);
void aNPC_act_greeting_init_proc(Npc* npc, Game_Play* play);
void aNPC_think_wait_init_proc(Npc* npc, Game_Play* play);
void aNPC_think_wait_proc(Npc* npc, Game_Play* play, s32 type);
void aNPC_think_into_house_init_proc(Npc* npc, Game_Play* play);
void aNPC_think_wander_init_proc(Npc* npc, Game_Play* play);
extern void (*D_809832BC_jp[])(Npc*, Game_Play*);
extern void (*D_809832E0_jp[])(Npc*, Game_Play*);
extern void (*D_80983304_jp[])(Npc*, Game_Play*);
extern void (*D_80983320_jp[])(Npc*, Game_Play*);
extern void (*D_809833A4_jp[])(Npc*, Game_Play*);
extern void (*D_809833C0_jp[])(Npc*, Game_Play*);
extern void (*D_809833E0_jp[])(Npc*, Game_Play*);
extern void (*D_809833FC_jp[])(Npc*, Game_Play*);
extern void (*D_80983408_jp[])(Npc*, Game_Play*);
extern void (*D_80983414_jp[])(Npc*, Game_Play*);
extern void (*D_80983444_jp[])(Npc*, Game_Play*);
extern void (*D_80983494_jp[])(Npc*, Game_Play*);
extern void (*D_809834A0_jp[])(Npc*, Game_Play*);
extern void (*D_809834C0_jp[])(Npc*, Game_Play*);
extern void (*D_809834CC_jp[])(Npc*, Game_Play*);
extern void (*D_80983598_jp[])(Npc*, Game_Play*);
extern void (*D_809835A0_jp[])(Npc*, Game_Play*);
extern void (*D_809835A8_jp[])(Npc*, Game_Play*);
extern void (*D_809835B0_jp[])(Npc*, Game_Play*);
extern void (*D_809835E0_jp[])(Npc*, Game_Play*);
extern void (*D_809835E8_jp[])(Npc*, Game_Play*);
extern void (*D_809835F0_jp[])(Npc*, Game_Play*);
extern void (*D_80983630_jp[])(Npc*, Game_Play*);
extern void (*D_80983648_jp[])(Npc*, Game_Play*);
extern void (*D_80983660_jp[])(Npc*, Game_Play*);
extern void (*D_80983668_jp[])(Npc*, Game_Play*);
extern void (*D_80983670_jp[])(Npc*, Game_Play*);
extern void (*D_809833B4_jp[])(Npc*, Game_Play*);
extern void (*D_809833F0_jp[])(Npc*, Game_Play*);
extern void (*D_809834B0_jp[])(Npc*, Game_Play*);
extern void (*D_809833D0_jp[])(Npc*, Game_Play*);
extern u8 D_809832AC_jp[];
extern u8 D_809832C8_jp[];
extern u8 D_809832EC_jp[];
extern void aNPC_setupAction(Npc*, u8);
extern s32 (*D_809832F4_jp[])(Npc*);
extern s32 (*D_80983310_jp[])(Npc*);
extern u8 D_809833B0_jp[];
extern u8 D_809833CC_jp[];
extern u8 D_809833EC_jp[];
extern s32 D_80982F18_jp[];
void aNPC_act_wait_proc(Npc* npc, Game_Play* play, s32 type);
void aNPC_act_walk_proc(Npc* npc, Game_Play* play, s32 type);
void aNPC_act_run_proc(Npc* npc, Game_Play* play, s32 type);
void aNPC_act_turn_proc(Npc* npc, Game_Play* play, s32 type);
void aNPC_act_greeting_proc(Npc* npc, Game_Play* play, s32 type);
void aNPC_act_talk_proc(Npc* npc, Game_Play* play, s32 type);
void aNPC_act_into_house_proc(Npc* npc, Game_Play* play, s32 type);
void aNPC_act_leave_house_proc(Npc* npc, Game_Play* play, s32 type);
void aNPC_act_umb_open_proc(Npc* npc, Game_Play* play, s32 type);
void aNPC_act_umb_close_proc(Npc* npc, Game_Play* play, s32 type);
void aNPC_act_trans_proc(Npc* npc, Game_Play* play, s32 type);
void aNPC_act_get_proc(Npc* npc, Game_Play* play, s32 type);
void aNPC_act_ensou_proc(Npc* npc, Game_Play* play, s32 type);
void aNPC_act_pitfall_proc(Npc* npc, Game_Play* play, s32 type);
void aNPC_act_revive_proc(Npc* npc, Game_Play* play, s32 type);
void aNPC_think_wander_proc(Npc* npc, Game_Play* play, s32 type);
void aNPC_think_go_home_proc(Npc* npc, Game_Play* play, s32 type);
void aNPC_think_into_house_proc(Npc* npc, Game_Play* play, s32 type);
void aNPC_think_leave_house_proc(Npc* npc, Game_Play* play, s32 type);
void aNPC_think_in_block_proc(Npc* npc, Game_Play* play, s32 type);
void aNPC_think_pitfall_proc(Npc* npc, Game_Play* play, s32 type);
void aNPC_think_sleep_proc(Npc* npc, Game_Play* play, s32 type);
void aNPC_field_schedule_proc(Npc* npc, Game_Play* play, s32 type);
void aNPC_in_house_schedule_proc(Npc* npc, Game_Play* play, s32 type);
void aNPC_sleep_schedule_proc(Npc* npc, Game_Play* play, s32 type);
void aNPC_stand_schedule_proc(Npc* npc, Game_Play* play, s32 type);
void aNPC_wander_schedule_proc(Npc* npc, Game_Play* play, s32 type);
void aNPC_act_talk_main_proc(Npc* npc, Game_Play* play);
void aNPC_act_leave_house_main_proc(Npc* npc, Game_Play* play);
void aNPC_act_pitfall_main_proc(Npc* npc, Game_Play* play);
void aNPC_act_into_house_main_proc(Npc* npc, Game_Play* play);
s32 func_80975F90_jp(Npc* npc);
void aNPC_act_walk_chg_data_proc(Npc* npc, Game_Play* play);
void aNPC_act_run_chg_data_proc(Npc* npc, Game_Play* play);
void aNPC_act_turn_chg_data_proc(Npc* npc, Game_Play* play);
void aNPC_act_wait_chg_data_proc(Npc* npc, Game_Play* play);
void aNPC_act_wait_init_proc(Npc* npc, Game_Play* play);
void aNPC_act_run_main_proc(Npc* npc, Game_Play* play);
void aNPC_act_turn_main_proc(Npc* npc, Game_Play* play);
void aNPC_act_talk_chg_step(Npc* npc, u8 step);
void aNPC_act_into_house_chg_step(Npc* npc, u8 step);
void aNPC_act_leave_house_chg_step(Npc* npc, u8 step);
s32 aNPC_act_anm_seq(Npc* npc);
void aNPC_act_talk_turn(Npc* npc, Game_Play* play);
void aNPC_act_into_house_turn(Npc* npc, Game_Play* play);
void aNPC_act_leave_house_out_of_door(Npc* npc, Game_Play* play);
void aNPC_act_revive_main_proc(Npc* npc, Game_Play* play);
void aNPC_act_ensou_main_proc(Npc* npc, Game_Play* play);
void aNPC_think_demo_allways(Npc* npc, Game_Play* play);
s32 func_80975F90_jp(Npc* npc) {
    return func_80974184_jp(npc) != 4;
}

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/actors/ovl_Npc/ac_npc/func_80975FB8_jp.s")

void func_80976158_jp(Npc* npc, u8 type, u8 priority, u32 data, xyz_t* pos) {
    npc->requestEventType = type;
    npc->requestEventPriority = priority;
    npc->requestEventData = data;
    if (pos != NULL) {
        xyz_t_move(&npc->requestEventPos, pos);
    } else {
        bzero(&npc->requestEventPos, sizeof(xyz_t));
    }
}

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/actors/ovl_Npc/ac_npc/func_809761C0_jp.s")

typedef struct NpcDemoRequestView {
    u8 unk_000[0x79D];
    u8 pending;
    u8 unk_79E[2];
    s32 message;
} NpcDemoRequestView;

s32 func_80976258_jp(NpcDemoRequestView* npc, s32 message) {
    s32 accepted = 0;

    if (npc->pending == 0) {
        npc->pending = 1;
        npc->message = message;
        accepted = 1;
    }
    return accepted;
}

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/actors/ovl_Npc/ac_npc/func_80976284_jp.s")

void func_809763DC_jp(void) {
    mDemo_Set_OrderValue(4, 1, 0);
    mDemo_Set_OrderValue(5, 0, 0);
    mDemo_Set_OrderValue(5, 1, 0);
    mDemo_Set_OrderValue(5, 2, 0);
}

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/actors/ovl_Npc/ac_npc/func_80976434_jp.s")

void func_80976588_jp(Actor* actor) {
    extern void aNPC_set_feel_info(Npc*, s32, s32);
    s32 cmd = mDemo_Get_OrderValue(DEMO_ORDER_NPC0, 2);

    if (cmd != 0) {
        s32 ticks = mDemo_Get_OrderValue(DEMO_ORDER_NPC0, 8);

        if (cmd == 5) {
            cmd = 0;
        }
        aNPC_set_feel_info((Npc*)actor, cmd, ticks);
        mDemo_Set_OrderValue(DEMO_ORDER_NPC0, 2, 0);
        mDemo_Set_OrderValue(DEMO_ORDER_NPC0, 8, 0);
    }
}

void aNPC_setup_talk_start(Npc* npc, Game_Play* play) {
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

void aNPC_setup_talk_end(Npc* npc) {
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
    npc->demoFlags = npc->talkDemoFlagsSave;
}

void aNPC_set_talk_info_talk_request_check(Actor* actor) {
    Npc* npc = (Npc*)actor;
    s32 msg = (s32)(fqrand() * 2.9f) + npc->npcInfo.animal->id.looks * 3 + 0x75F;
    mDemo_Set_msg_num(msg);
}

void aNPC_talk_request_event_npc(Actor* actor, Game_Play* play) {
    Npc* npc = (Npc*)actor;
    if ((mDemo_Check(DEMO_TYPE_SPEAK, actor) == TRUE || mDemo_Check(DEMO_TYPE_TALK, actor) == TRUE) && !mDemo_Check_ListenAble()) {
        aNPC_setup_talk_start(npc, play);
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

s32 aNPC_normal_talk_request(Actor* actor, Game_Play* play) {
    Npc* npc = (Npc*)actor;
    s32 result = FALSE;
    /* The quest clip currently exposes an untyped 32-bit argument. This slot takes an Actor*. */
    s32 (*request)(Actor*) = (s32 (*)(Actor*))common_data.clip.unk_06C->unk_00;
    if (request != NULL && request(actor) == TRUE) {
        npc->forceCallFlag = 0;
        aNPC_setup_talk_start(npc, play);
        result = TRUE;
    }
    return result;
}

void aNPC_set_talk_info_force_call(Actor* actor) {
    Npc* npc = (Npc*)actor;
    mDemo_Set_msg_num(npc->forceCallMessage);
    mDemo_Set_camera(1);
    npc->forceCallMessage = -1;
}

s32 aNPC_force_talk_request(Actor* actor) {
    Npc* npc = (Npc*)actor;
    s8* friendship = npc->friendship;
    s32 result = FALSE;
    if (friendship != NULL) {
        s32 total = *friendship + npc->overFriendship;
        if (npc->forceCallMessage != -1) {
            mDemo_Request(DEMO_TYPE_SPEAK, actor, aNPC_set_talk_info_force_call);
            npc->forceCallFlag = 2;
            result = TRUE;
        } else if (total > 0x80 && func_80974184_jp(npc) == 0 &&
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
    extern s32 func_809767D4_jp(Actor*, Game_Play*);
    extern s32 func_80976870_jp(Actor*);
    Npc* npc = (Npc*)actor;
    switch (npc->forceCallFlag) {
        case 0:
            func_809767D4_jp(actor, play);
            break;
        case 1:
            if (!func_80976870_jp(actor) && func_809767D4_jp(actor, play) == TRUE) {
                npc->forceCallFlag = 0;
            }
            break;
        case 2:
            if (mDemo_Check(DEMO_TYPE_SPEAK, actor) == TRUE) {
                aNPC_setup_talk_start(npc, play);
                npc->forceCallFlag = 3;
            }
            break;
    }
}

void aNPC_talk_request_check(Actor* actor, Game_Play* play) {
    extern void func_80976714_jp(Actor*, Game_Play*);
    extern void func_809769A0_jp(Actor*, Game_Play*);
    Npc* npc = (Npc*)actor;
    if (!(npc->demoFlags & 0x80) && npc->talkCondition == 0 && npc->hideFlag == 0) {
        if (mEv_CheckTitleDemo() == 0 || mEv_CheckTitleDemo() == -9) {
            if (npc->actionIndex != 6) {
                if (((actor->fgName & 0xF000) >> 12) == 0xD &&
                    (npc->npcInfo.animal == NULL || npc->npcInfo.animal->mood != 5)) {
                    func_80976714_jp(actor, play);
                } else {
                    func_809769A0_jp(actor, play);
                }
            }
        }
    }
}

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/actors/ovl_Npc/ac_npc/func_80976B28_jp.s")

s32 aNPC_blockRangeCheck(Npc* npc, xyz_t pos) {
    s32 bx;
    s32 bz;
    s32 ret = TRUE;
    if (mFI_Wpos2BlockNum(&bx, &bz, pos) == TRUE) {
        if (bx != npc->actor.blockX || bz != npc->actor.blockZ) {
            ret = FALSE;
        } else {
            f32 dx = pos.x - bx * 640.0f;
            f32 dz = pos.z - bz * 640.0f;
            f32 min = npc->bgCheckRadius;
            f32 max = 640.0f - min;
            if (dx <= min || dx >= max || dz <= min || dz >= max) {
                ret = FALSE;
            }
        }
    } else {
        ret = FALSE;
    }
    return ret;
}

s32 aNPC_circleRangeCheck(Npc* npc, xyz_t* revised, xyz_t pos) {
    f32 distanceSq;
    f32 dx = pos.x - npc->rangeCenterX;
    f32 dz = pos.z - npc->rangeCenterZ;
    xyz_t tmp;
    f32 radius = npc->rangeRadius;
    f32 radiusSq = radius * radius;
    s32 ret = TRUE;

    distanceSq = dx * dx + dz * dz;
    if (distanceSq > radiusSq) {
        s16 angle = atans_table(dz, dx);
        tmp.x = radius * sin_s(angle) - dx;
        tmp.z = radius * cos_s(angle) - dz;
        ret = FALSE;
    } else {
        tmp.x = 0.0f;
        tmp.z = 0.0f;
    }
    /* The native circle correction assigns only X and Z. */
    if (revised != NULL) {
        xyz_t_move(revised, &tmp);
    }
    return ret;
}

void aNPC_circleRangeRevice(Npc* npc) {
    if (!(npc->demoFlags & 2) && !(npc->demoFlags & 0x2000) && npc->collisionCheckKind == 3) {
        xyz_t revised;
        s32 res = aNPC_circleRangeCheck(npc, &revised, npc->actor.world.pos);
        if (npc->rangeType == 1) {
            if (npc->actionType != 2 || (npc->movementTarget != NULL && npc->movementTarget->part != ACTOR_PART_PLAYER)) {
                npc->actor.world.pos.x += revised.x;
                npc->actor.world.pos.z += revised.z;
            }
        } else if (res == TRUE && npc->entranceFlag == 0) {
            npc->rangeType = 1;
        }
    }
}

s32 aNPC_moveRangeCheck2(Npc* npc, xyz_t* revised, xyz_t pos, u8 rangeType) {
    s32 ret = TRUE;
    if (revised != NULL) {
        bzero(revised, sizeof(xyz_t));
    }
    switch (rangeType) {
        case 0:
            ret = aNPC_blockRangeCheck(npc, pos);
            break;
        case 1:
            ret = aNPC_circleRangeCheck(npc, revised, pos);
            break;
    }
    return ret;
}

extern s32 aNPC_moveRangeCheck2(Npc*, xyz_t*, xyz_t, u8);

s32 aNPC_moveRangeCheck(Npc* npc, xyz_t* revised, xyz_t pos, u8 rangeType) {
    s32 ret = TRUE;
    if (!(npc->demoFlags & 1) && npc->collisionCheckKind == 3) {
        ret = aNPC_moveRangeCheck2(npc, revised, pos, rangeType);
    }
    return ret;
}

u8 aNPC_entranceCheck_sub(xyz_t* posPtr) {
    extern u8 D_80982F04_jp[];
    u16* fg;
    xyz_t pos;
    s32 i;

    xyz_t_move(&pos, posPtr);
    for (i = 0; i < 2; i++) {
        pos.z -= 40.0f;
        fg = mFI_GetUnitFG(pos);
        if (fg != NULL && ((*fg >= 0xF005 && *fg < 0xF0DF) || (*fg >= 0x5000 && *fg < 0x50DA))) {
            break;
        }
    }
    return D_80982F04_jp[i];
}

void aNPC_check_entrance(Actor* actor) {
    Npc* npc = (Npc*)actor;
    u8 entrance = 0;
    if (!(npc->demoFlags & 0x200)) {
        entrance = aNPC_entranceCheck_sub(&npc->actor.world.pos);
    }
    npc->entranceFlag = entrance;
}

void aNPC_set_over_friendship(Actor* actor) {
    s32 overFriendship;
    Npc* npc = (Npc*)actor;
    if (((actor->fgName & 0xF000) >> 12) != 0xD) {
        overFriendship = 0;
        switch (common_data.privateInfo->destiny.type) {
            case 2:
                overFriendship = -0x100;
                break;
            case 1:
                if (mNpc_GetLooks2Sex(npc->npcInfo.animal->id.looks) != common_data.privateInfo->gender) {
                    overFriendship = 0x100;
                }
                break;
        }
        npc->overFriendship = overFriendship;
    }
}

/* Native ground-height helper (mCoBG_Wpos2GroundCheckOnly). */
extern f32 func_800734BC_jp(const xyz_t*, f32);

f32 aNPC_forward_check_sub(Npc* npc, s32 type) {
    extern f32 D_FLT_80982F08_jp[];
    f32 chkX = D_FLT_80982F08_jp[type];
    s16 angle = npc->actor.world.rot.y;
    f32 sin = sin_s(angle);
    f32 cos = cos_s(angle);
    xyz_t pos;
    xyz_t revised;
    f32 ret;

    pos.x = npc->actor.world.pos.x + chkX * cos;
    pos.y = npc->actor.world.pos.y;
    pos.z = npc->actor.world.pos.z - chkX * sin;
    if (aNPC_moveRangeCheck(npc, &revised, pos, npc->rangeType) == TRUE) {
        ret = func_800734BC_jp(&pos, 0.0f);
    } else if (npc->collisionCheckKind == 3) {
        ret = 20.0f;
    } else {
        ret = 0.0f;
    }
    return ret;
}

void aNPC_forward_check(Actor* actor) {
    extern s32 D_80982F10_jp[];
    Npc* npc = (Npc*)actor;
    s32 flags = npc->collisionFlags;
    f32 res;
    s32 i;
    for (i = 0; i < 2; i++) {
        res = aNPC_forward_check_sub(npc, i);
        if ((res >= 0.0f ? res : -res) >= 20.0f) {
            flags |= D_80982F10_jp[i];
        }
    }
    npc->collisionFlags = flags;
}

void aNPC_set_mv_angl(Npc* npc) {
    npc->movementAngle = atans_table(npc->avoidPosZ - npc->actor.world.pos.z, npc->avoidPosX - npc->actor.world.pos.x);
}

void aNPC_set_avoid_pos(Npc* npc, f32 x, f32 z, u8 direction) {
    npc->avoidPosX = x;
    npc->avoidPosZ = z;
    npc->avoidDirection = direction;
    aNPC_set_mv_angl(npc);
}

void aNPC_set_dst_pos(Npc* npc, f32 x, f32 z) {
    npc->dstPosX = x;
    npc->dstPosZ = z;
    npc->moveTimer = 0;
    aNPC_set_avoid_pos(npc, x, z, 0);
}

void func_809774DC_jp(Npc* npc) {
    Animal_c* target = npc->npcInfo.animal;
    if (target != NULL) {
        if (!(npc->demoFlags & 0x1000) && npc->feelTimer > 0) {
            npc->feelTimer--;
        }
        if (npc->feelTimer == 0) {
            target->mood = 0;
        }
    }
}

typedef struct NpcElapsedTimerView {
    Actor actor;
    u8 unk_174[0x8CC - 0x174];
    s16 elapsed;
} NpcElapsedTimerView;

void func_80977520_jp(Actor* actor) {
    NpcElapsedTimerView* npc = (NpcElapsedTimerView*)actor;
    s32 elapsed = npc->elapsed + 1;

    if (elapsed > 9000) {
        elapsed = 9000;
    }
    npc->elapsed = elapsed;
}

typedef struct NpcFrameTimerView {
    Actor actor;
    u8 unk_174[0x79E - 0x174];
    u16 countdown;
} NpcFrameTimerView;

void func_80977544_jp(Actor* actor) {
    NpcFrameTimerView* npc = (NpcFrameTimerView*)actor;

    if (npc->countdown != 0) {
        npc->countdown--;
    }
}

void func_8097755C_jp(Actor* actor) {
    extern void func_80977520_jp(Actor*);
    extern void func_80977544_jp(Actor*);

    func_80977520_jp(actor);
    func_80977544_jp(actor);
}

typedef struct NpcMoveSpeedView {
    Actor actor;
    u8 unk_174[0x80C - 0x174];
    u32 demoFlags;
    u8 unk_810[0x8B0 - 0x810];
    f32 maxSpeed;
    f32 acceleration;
    f32 deceleration;
} NpcMoveSpeedView;

void aNPC_position_move(Actor* actor) {
    NpcMoveSpeedView* npc = (NpcMoveSpeedView*)actor;
    f32 accel;
    if (actor->speed < npc->maxSpeed) {
        accel = npc->acceleration;
    } else {
        accel = npc->deceleration;
    }
    chase_f(&actor->speed, npc->maxSpeed, accel);
    Actor_position_speed_set(actor);
    if (npc->demoFlags & 4) {
        actor->velocity.y = 0.0f;
    }
    Actor_position_move(actor);
}

void aNPC_angle_calc(Npc* npc) {
    chase_angle(&npc->actor.shape.rot.y, npc->movementAngle, npc->movementAngleAdd);
    npc->actor.world.rot.y = npc->actor.shape.rot.y;
}

void aNPC_set_body_angle(Actor* actor) {
    Npc* npc = (Npc*)actor;
    s16 angle;
    if (npc->overrideBodyAngle == 1) {
        angle = npc->bodyAngle;
    } else {
        angle = (s16)(npc->actor.speed * 3640.0f / 3.0f);
    }
    chase_angle(&npc->actor.shape.rot.x, angle, 0xE0);
}

void aNPC_around_obj_check(Npc* npc, Actor* actor) {
    if (npc->collider.base.prop.ocFlags1 & OC1_2) {
        Actor* other = npc->collider.base.oc;
        s16 angle = search_position_angleY(&actor->world.pos, &other->world.pos);
        angle -= actor->shape.rot.y;
        if ((angle >= 0 ? angle : -angle) < 0x4000) {
            s32 flags = npc->collisionFlags;
            if ((angle >= 0 ? angle : -angle) < 0x1000) {
                flags |= 3;
            } else if (angle < 0) {
                flags |= 2;
            } else {
                flags |= 1;
            }
            npc->collisionFlags = flags;
        }
    }
}

void aNPC_calc_fatigue(Npc* npc) {
    extern s32 D_80982F18_jp[];
    s32 fatigue = npc->fatigue;
    fatigue += D_80982F18_jp[npc->conditionAction];
    if (fatigue < 0) {
        fatigue = 0;
    } else if (fatigue > 800) {
        fatigue = 800;
    }
    npc->fatigue = fatigue;
}

void aNPC_set_condition_info(Npc* npc) {
    npc->underFg = mFI_GetUnitFG(npc->actor.world.pos);
    mFI_Wpos2UtNum(&npc->utX, &npc->utZ, npc->actor.world.pos);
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

extern void func_809749D0_jp(Actor*, s32, s32);

void aNPC_setupAction(Npc* npc, u8 action) {
    extern NpcSetupData D_80982FF0_jp[];
    extern NpcSpeedData D_FLT_809829A4_jp[];
    extern s32 D_809820CC_jp[];
    NpcSetupData* data = &D_80982FF0_jp[action];
    NpcSpeedData* speed = &D_FLT_809829A4_jp[data->speedType];

    npc->conditionAction = action;
    npc->movementAngleAdd = data->angleStep;
    npc->maxSpeed = speed->maxSpeed;
    npc->acceleration = speed->acceleration;
    npc->deceleration = speed->deceleration;
    if (data->speedType == 0) {
        npc->actor.speed = 0.0f;
    }
    npc->demoCode = 0;
    func_809749D0_jp(&npc->actor, D_809820CC_jp[action], data->talkFlag);
}

void aNPC_actor_move_hide(Actor* actor, Game_Play* play) {
    extern void func_8097F108_jp(Actor*, Game_Play*);
    extern void func_8097C00C_jp(Actor*, Game_Play*);

    func_8097F108_jp(actor, play);
    func_8097C00C_jp(actor, play);
    func_809774DC_jp((Npc*)actor);
}

void aNPC_actor_move_show_before(Actor* actor, Game_Play* play) {
    extern void func_80974FD8_jp(NpcAnimActorView*, Game_Play*);
    extern void func_809757D0_jp(Actor*);
    extern void aNPC_position_move(Actor*);
    extern void func_80976B28_jp(Actor*, Actor*);
    extern void func_80977194_jp(Actor*);
    extern void aNPC_circleRangeRevice(Npc*);
    extern void aNPC_set_condition_info(Npc*);

    func_80974FD8_jp((NpcAnimActorView*)actor, play);
    func_809757D0_jp(actor);
    aNPC_position_move(actor);
    func_80976B28_jp(actor, actor);
    func_80977194_jp(actor);
    aNPC_circleRangeRevice((Npc*)actor);
    aNPC_set_condition_info((Npc*)actor);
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

extern void func_80975FB8_jp(Actor*, Game_Play*);
void aNPC_actor_move_show_after(Actor* actor, Game* game) {
    NpcFrameCollisionView* npc = (NpcFrameCollisionView*)actor;
    Game_Play* play = (Game_Play*)game;
    func_80975954_jp((NpcRangeView*)npc);
    aNPC_set_body_angle(&npc->actor);
    func_809774DC_jp((Npc*)npc);
    func_8097755C_jp(&npc->actor);
    Actor_world_to_eye(&npc->actor, npc->eyeOffset);
    func_80975FB8_jp(&npc->actor, play);
    if (!(npc->flags & 8)) {
        CollisionCheck_Uty_ActorWorldPosSetPipeC(&npc->actor, &npc->collider);
        CollisionCheck_setOC(play, &play->unk_2138, (ClObj*)&npc->collider);
    }
}

void aNPC_actor_move_show(Actor* actor, Game_Play* play) {
    extern void aNPC_set_over_friendship(Actor*);
    extern void aNPC_forward_check(Actor*);
    extern void aNPC_around_obj_check(Npc*, Actor*);
    extern void func_80981838_jp(Actor*, Game_Play*);
    Npc* npc = (Npc*)actor;

    aNPC_set_over_friendship(actor);
    aNPC_actor_move_show_before(actor, play);
    if (!(npc->demoFlags & 0x20)) {
        aNPC_forward_check(actor);
        aNPC_around_obj_check((Npc*)actor, actor);
        func_80981838_jp(actor, play);
    }
    aNPC_schedule_proc(actor, play);
    aNPC_action_proc(actor, play);
    aNPC_talk_request_check(actor, play);
    aNPC_angle_calc(npc);
    aNPC_calc_fatigue(npc);
    aNPC_actor_move_show_after(actor, &play->state);
}

void aNPC_actor_move(Actor* actor, Game_Play* play) {
    extern void aNPC_actor_move_show(Actor*, Game_Play*);
    Npc* npc = (Npc*)actor;
    if (npc->hideFlag != npc->hideRequest) {
        u8 hidden = npc->hideRequest;
        npc->hideFlag = hidden;
        actor->shape.drawShadow = hidden ^ 1;
    }
    if (npc->hideFlag == TRUE) {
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
typedef char NpcSubSkeleton0OffsetCheck[(offsetof(NpcShadowView, subSkeleton0) == 0x354) ? 1 : -1];
typedef char NpcSubSkeleton1OffsetCheck[(offsetof(NpcShadowView, subSkeleton1) == 0x510) ? 1 : -1];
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

void func_80977C4C_jp(void* arg0, NpcMatrixRotationView* npc, void* arg2) {
    Matrix_RotateX(npc->x, 1);
    Matrix_RotateY(npc->y, 1);
}

s32 aNPC_actor_draw_before(Game_Play* play, SkeletonInfoR* skeleton, s32 joint, Gfx** shape, u8* flags, void* arg, s_xyz* rotation, xyz_t* position) {
    extern void (*D_809831AC_jp[])(Game_Play*, void*, xyz_t*);

    D_809831AC_jp[joint](play, arg, position);
    return TRUE;
}

void aNPC_set_right_hand_item(Game_Play* play, NpcDrawJointView* npc, s32 joint) {
    extern xyz_t D_809831A0_jp;
    ToolActor* tool;

    Matrix_Position(&D_809831A0_jp, &npc->rightHandPosition);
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
    extern xyz_t D_809831A0_jp;
    ToolActor* tool;
    Matrix_Position(&D_809831A0_jp, &npc->leftHandPosition);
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
    extern xyz_t D_809831A0_jp;

    Matrix_Position(&D_809831A0_jp, &npc->feet[joint == 9]);
}

#include "m_npc_frame.h"


void func_80977E60_jp(Game_Play* play, NpcFrameView* npc, s32 effect, s16 arg3, s16 arg4) {
    extern xyz_t D_809831A0_jp;
    Actor* actor = &npc->actor;
    xyz_t pos;
    Matrix_Position(&D_809831A0_jp, &pos);
    common_data.clip.unk_090->unk_00(effect, pos, 1, actor->shape.rot.y, &play->state, actor->fgName, arg3, arg4);
}

void func_80977F04_jp(Game_Play* play, NpcFrameView* npc) {
    typedef struct NpcEffectEntry {
        s32 id;
        s16 arg1;
        s16 arg2;
    } NpcEffectEntry;
    typedef struct NpcEffectTable {
        NpcEffectEntry entries[6];
    } NpcEffectTable;
    extern NpcEffectTable D_80983214_jp;
    NpcEffectTable table = D_80983214_jp;
    NpcEffectTiming* timing = npc->effectTiming;
    u32 frame = npc->effectTimer;
    NpcEffectEntry* effect = &table.entries[timing->effectIndex];
    s32 count = timing->count;
    u32* trigger = timing->triggerFrames;
    frame++;
    while (count != 0) {
        if (frame == *trigger) {
            func_80977E60_jp(play, npc, effect->id, effect->arg1, effect->arg2);
        }
        count--;
        trigger++;
    }
    if (frame > timing->endFrame) {
        frame = 0;
    }
    npc->effectTimer = frame;
}

void func_80978000_jp(Game_Play* play, NpcFrameView* npc) {
    if (cKF_FrameControl_passCheck_now(&npc->frame, npc->effectFrame) == TRUE) {
        func_80977E60_jp(play, npc, npc->effectId, 0, 0);
    }
}

void func_80978064_jp(Game_Play* play, NpcFrameView* npc, s32 joint UNUSED) {
    if (npc->effectTiming != NULL) {
        func_80977F04_jp(play, npc);
    } else {
        func_80978000_jp(play, npc);
    }
}

/* GameCube aNPC_actor_draw_after */
s32 func_809780A4_jp(Game_Play* play, SkeletonInfoR* skel, s32 joint, Gfx** shape, u8* flags, void* npc,
                          s_xyz* rotation, xyz_t* position) {
    extern void (*D_80983244_jp[])(Game_Play*, void*, s32);
    D_80983244_jp[joint](play, npc, joint);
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
void func_809780E4_jp(Npc* npc, Game_Play* play) {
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
            Actor* control = D_80981970_jp;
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
                          func_80977C90_jp,
                          func_809780A4_jp, npc);
    }
}

extern void func_809780E4_jp(Npc*, Game_Play*);
extern void aNPC_set_shadow_pos(NpcShadowView*);
void aNPC_actor_draw(Npc* npc, Game_Play* play) {
    if (!npc->hideFlag) {
        func_809780E4_jp(npc, play);
        aNPC_set_shadow_pos((NpcShadowView*)npc);
    }
}

void aNPC_setup_stay_my_house(Npc* npc) {
    NpsSchedule* schedule = npc->schedule;
    npc->npcInfo.animal->isHome = TRUE;
    if (schedule->savedType == 2 && schedule->currentType != 2) {
        schedule->forcedTimer = 0;
        schedule->currentType = schedule->savedType;
    }
}

s32 aNPC_request_house(Npc* npc, Game_Play* play, s32 request) {
    House* house;
    u16 item;
    s32 ret = FALSE;

    item = npc->npcInfo.animal->id.npcId - 0x9000;
    house = (House*)Actor_info_fgName_search(&play->actorInfo, item, ACTOR_PART_0);
    if (house != NULL && house->request_type == 0) {
        house->request_type = request;
        house->actor.flags |= 0x10;
        ret = TRUE;
    }
    return ret;
}

s32 aNPC_check_arrive_destination(Npc* npc) {
    f32 range = npc->arrivalAreaRadius;
    f32 dist;
    f32 dx = npc->avoidPosX - npc->actor.world.pos.x;
    f32 dz = npc->avoidPosZ - npc->actor.world.pos.z;
    s32 ret = FALSE;

    dist = dx * dx + dz * dz;
    if (dist < range) {
        if (npc->dstPosX == npc->avoidPosX && npc->dstPosZ == npc->avoidPosZ) {
            ret = TRUE;
        } else {
            aNPC_set_avoid_pos(npc, npc->dstPosX, npc->dstPosZ, 0);
        }
    }
    return ret;
}

void aNPC_set_feel_info(Npc* npc, s32 state, s32 duration) {
    Animal_c* target = npc->npcInfo.animal;

    if (target != NULL) {
        s32 timer = npc->feelTimer;

        if (state != target->mood) {
            target->mood = state;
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
        npc->feelTimer = timer;
    }
}

void aNPC_set_act_obj(Npc* npc, Game_Play* play) {
    switch (npc->actionObject) {
    case 1:
        npc->movementTarget = (Actor*)get_player_actor_withoutCheck(play);
        break;
    case 3:
        npc->movementTarget = Actor_info_fgName_search(&play->actorInfo, npc->actionObjectId, 3);
        break;
    default:
        npc->movementTarget = NULL;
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

s32 aNPC_act_wait(Npc* npc) {
    s32 ready = 1;

    if (npc->mainAnimationState == 2) {
        if (npc->unk_72B == 0) {
            if (npc->fatigue < 100) {
                ready = 0;
            }
        } else {
            npc->unk_72B--;
        }
    }
    return ready;
}

s32 aNPC_act_move(Npc* npc) {
    s32 ret = TRUE;
    aNPC_set_mv_angl(npc);
    if (aNPC_check_arrive_destination(npc) == TRUE) {
        ret = FALSE;
    }
    return ret;
}

s32 aNPC_act_search_move(Npc* npc) {
    Actor* target = npc->movementTarget;
    s32 ret = TRUE;
    if (!aNPC_check_live_target(target)) {
        ret = FALSE;
    } else {
        xyz_t pos;
        xyz_t_move(&pos, &target->world.pos);
        if (!aNPC_moveRangeCheck(npc, NULL, pos, npc->rangeType)) {
            ret = FALSE;
        } else {
            Actor* actor = &npc->actor;
            Actor* speaker;
            Actor* listener;
            if (npc->dstPosX == npc->avoidPosX && npc->dstPosZ == npc->avoidPosZ) {
                aNPC_set_dst_pos(npc, pos.x, pos.z);
            } else {
                npc->dstPosX = pos.x;
                npc->dstPosZ = pos.z;
            }
            aNPC_set_mv_angl(npc);
            mDemo_Get_Talk_Actors(&speaker, &listener);
            if ((target == speaker || target == listener) && actor != speaker && actor != listener) {
                ret = FALSE;
            } else if (aNPC_check_arrive_destination(npc) == TRUE) {
                ret = FALSE;
            }
        }
    }
    return ret;
}

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/actors/ovl_Npc/ac_npc/func_80978AFC_jp.s")

s32 aNPC_act_to_point_move(Npc* npc) {
    if (npc->dstPosX == npc->avoidPosX && npc->dstPosZ == npc->avoidPosZ) {
        aNPC_set_dst_pos(npc, npc->actionMoveX, npc->actionMoveZ);
    } else {
        npc->dstPosX = npc->actionMoveX;
        npc->dstPosZ = npc->actionMoveZ;
    }
    return aNPC_act_move(npc);
}

s32 aNPC_act_turn(Npc* npc) {
    s32 ret = TRUE;
    if (npc->actor.shape.rot.y == npc->movementAngle) {
        ret = FALSE;
    }
    return ret;
}

extern s32 aNPC_check_live_target(Actor*);
s32 aNPC_act_search_turn(Npc* npc) {
    Actor* target = npc->movementTarget;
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

s32 aNPC_act_to_point_turn(Npc* npc) {
    s32 result = TRUE;
    aNPC_set_dst_pos(npc, npc->actionMoveX, npc->actionMoveZ);
    if (npc->actor.shape.rot.y == npc->movementAngle) {
        result = FALSE;
    }
    return result;
}

s32 aNPC_act_anm_seq(Npc* npc) {
    s32 ret = TRUE;
    if (npc->mainAnimationState == 1) {
        ret = FALSE;
    }
    return ret;
}

void aNPC_act_return_trans_item(Npc* npc) {
    if (npc->talkCondition != 0) {
        if (aNPC_set_request_act(npc, 4, 6, 0, D_80981940_jp) == TRUE) {
            npc->demoFlags = npc->greetingDemoFlagsSave;
            npc->actionStep = 0xFF;
        }
    } else {
        if (npc->actionIndex != 5) {
            npc->demoFlags = 0;
        }
        npc->actionStep = 0xFF;
    }
}

void aNPC_act_wait_main_proc(Npc* npc, Game_Play* play) {
    if (npc->mainAnimationState == 2) {
        u8 feel = func_80974184_jp(npc);
        if (npc->actionFeel != feel) {
            npc->actionFeel = feel;
            aNPC_setupAction(npc, D_809832AC_jp[feel]);
        }
    }
    if (!aNPC_act_wait(npc)) {
        npc->actionStep = 0xFF;
    }
}

void aNPC_act_wait_chg_data_proc(Npc* npc, Game_Play* play) {
    npc->actionObject = npc->requestActArgs[0];
    npc->actionObjectId = npc->requestActArgs[1];
    if (npc->actionFeel != (u8)func_80974184_jp(npc)) {
        npc->actionStep = 0;
    }
}

void aNPC_act_wait_init_proc(Npc* npc, Game_Play* play) {
    npc->actionStep = 0;
    npc->actionFeel = func_80974184_jp(npc);
    aNPC_setupAction(npc, D_809832AC_jp[func_80974184_jp(npc)]);
}

void aNPC_act_wait_proc(Npc* npc, Game_Play* play, s32 type) {
    D_809832BC_jp[type](npc, play);
}

void aNPC_act_walk_main_proc(Npc* npc, Game_Play* play) {
    if (npc->mainAnimationState == 2) {
        u8 feel = func_80974184_jp(npc);
        if (npc->actionFeel != feel) {
            npc->actionFeel = feel;
            aNPC_setupAction(npc, D_809832C8_jp[feel]);
        }
    }
    if (!D_809832D0_jp[npc->actionType](npc)) {
        npc->actionStep = 0xFF;
    }
}

void aNPC_act_walk_chg_data_proc(Npc* npc, Game_Play* play) {
    u16* args = npc->requestActArgs;
    s16 prevX = npc->actionMoveX;
    s16 prevZ = npc->actionMoveZ;
    npc->actionObject = args[0];
    npc->actionObjectId = args[1];
    npc->actionMoveX = args[2];
    npc->actionMoveZ = args[3];
    if (npc->actionStep == 0xFF &&
        (npc->actionMoveX != prevX || npc->actionMoveZ != prevZ || npc->actionType == 2)) {
        npc->actionStep = 0;
    }
}

void aNPC_act_walk_init_proc(Npc* npc, Game_Play* play) {
    u16* args = npc->requestActArgs;
    f32 range;
    u8 feel;
    npc->actionStep = 0;
    if (args[5] == 0) {
        range = 72.0f;
    } else {
        range = (f32)args[5];
    }
    npc->arrivalAreaRadius = range;
    feel = func_80974184_jp(npc);
    npc->actionFeel = feel;
    aNPC_setupAction(npc, D_809832C8_jp[feel]);
}

void aNPC_act_walk_proc(Npc* npc, Game_Play* play, s32 type) {
    D_809832E0_jp[type](npc, play);
}

void aNPC_act_run_main_proc(Npc* npc, Game_Play* play) {
    if (npc->mainAnimationState == 2) {
        u8 feel = func_80974184_jp(npc);
        if (npc->actionFeel != feel) {
            npc->actionFeel = feel;
            aNPC_setupAction(npc, D_809832EC_jp[feel]);
        }
    }
    if (!D_809832F4_jp[npc->actionType](npc)) {
        npc->actionStep = 0xFF;
    }
}

void aNPC_act_run_chg_data_proc(Npc* npc, Game_Play* play) {
    u16* args = npc->requestActArgs;
    s16 prevX = npc->actionMoveX;
    s16 prevZ = npc->actionMoveZ;
    npc->actionObject = args[0];
    npc->actionObjectId = args[1];
    npc->actionMoveX = args[2];
    npc->actionMoveZ = args[3];
    if (npc->actionStep == 0xFF &&
        (npc->actionMoveX != prevX || npc->actionMoveZ != prevZ || npc->actionType == 2)) {
        npc->actionStep = 0;
    }
}

void aNPC_act_run_init_proc(Npc* npc, Game_Play* play) {
    u16* args = npc->requestActArgs;
    f32 range;
    npc->actionStep = 0;
    if (args[5] == 0) {
        range = 72.0f;
    } else {
        range = (f32)args[5];
    }
    npc->arrivalAreaRadius = range;
    npc->actionFeel = func_80974184_jp(npc);
    aNPC_setupAction(npc, D_809832EC_jp[func_80974184_jp(npc)]);
}

void aNPC_act_run_proc(Npc* npc, Game_Play* play, s32 type) {
    D_80983304_jp[type](npc, play);
}

void aNPC_act_turn_main_proc(Npc* npc, Game_Play* play) {
    if (!D_80983310_jp[npc->actionType](npc)) {
        npc->actionStep = 0xFF;
    }
}

void aNPC_act_turn_chg_data_proc(Npc* npc, Game_Play* play) {
    u16* args = npc->requestActArgs;
    s16 prevX = npc->actionMoveX;
    s16 prevZ = npc->actionMoveZ;
    npc->actionObject = args[0];
    npc->actionObjectId = args[1];
    npc->actionMoveX = args[2];
    npc->actionMoveZ = args[3];
    if (npc->actionStep == 0xFF &&
        (npc->actionMoveX != prevX || npc->actionMoveZ != prevZ || npc->actionType == 2)) {
        npc->actionStep = 0;
    }
}

void aNPC_act_turn_init_proc(Npc* npc, Game_Play* play) {
    u8 anim;
    npc->actionStep = 0;
    aNPC_set_dst_pos(npc, npc->actionMoveX, npc->actionMoveZ);
    npc->avoidDirection = 3;
    if (npc->actionIndex == 3) {
        anim = 13;
    } else {
        anim = 14;
    }
    aNPC_setupAction(npc, anim);
}

void aNPC_act_turn_proc(Npc* npc, Game_Play* play, s32 type) {
    D_80983320_jp[type](npc, play);
}

s8 aNPC_get_animal_friendship(Npc* npc) {
    s32 index;
    s8 friendship;
    friendship = 0;
    index = mNpc_GetAnimalMemoryIdx(&common_data.privateInfo->playerId, npc->npcInfo.animal->memories, ANIMAL_MEMORY_NUM);
    if (index != -1) {
        friendship = npc->npcInfo.animal->memories[index].friendship;
    }
    return friendship;
}

void aNPC_setup_greeting_end_sub(Npc* npc) {
    npc->palActor = NULL;
    npc->palActorIgnoreTimer = 300;
    npc->greetingFlag = 0;
    if (ACTOR_FGNAME_GET_F000(npc->actor.fgName) == 0xE) {
        npc->umbrellaDisabled = FALSE;
    }
    npc->demoFlags = npc->greetingDemoFlagsSave;
    npc->actor.flags = npc->actorStateSave;
    if (npc->actor.colStatus.mass < 0xFE) {
        npc->actor.colStatus.mass = 50;
    }
}

void aNPC_setup_greeting_end(Npc* npc) {
    Actor* palActor = npc->palActor;
    if (palActor != NULL) {
        Npc* pal = (Npc*)palActor;
        if (pal->greetingFlag != 3) {
            aNPC_setup_greeting_end_sub(pal);
            pal->actionStep = 0xFF;
            aNPC_setup_greeting_end_sub(npc);
            npc->actionStep = 0xFF;
        } else {
            aNPC_act_greeting_chg_step(npc, 8);
        }
    } else {
        aNPC_setup_greeting_end_sub(npc);
        npc->actionStep = 0xFF;
    }
}

typedef struct NpcNearbyEntry {
    u16 name;
    s32 bx;
    s32 bz;
    s8 friendship;
    u16* cloth;
    char* catchphrase;
} NpcNearbyEntry;

typedef struct NpcNearbyList {
    s32 count;
    NpcNearbyEntry entries[ANIMAL_NUM_MAX];
} NpcNearbyList;

extern NpcNearbyList B_80983910_jp;

extern void func_809796EC_jp(NpcNearbyList*);
#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/actors/ovl_Npc/ac_npc/func_809796EC_jp.s")

void aNPC_make_aroundNpcInfoList(Npc* npc, Npc* other) {
    NpcNearbyList* list = &B_80983910_jp;
    u16 name0 = npc->actor.fgName;
    u16 name1 = other->actor.fgName;
    NpcList* npclist = common_data.npclist;
    Animal_c* animal = common_data.save.animals;
    NpcNearbyEntry* entry;
    s32 index;
    s32 bx;
    s32 bz;
    s32 npc_bx;
    s32 npc_bz;
    s32 dx;
    s32 dz;
    s32 i;

    bzero(list, sizeof(B_80983910_jp));
    mFI_Wpos2BlockNum(&bx, &bz, npc->actor.world.pos);
    for (i = 0; i < ANIMAL_NUM_MAX; i++) {
        if (npclist->name != 0 && npclist->name != name0 && npclist->name != name1) {
            mFI_Wpos2BlockNum(&npc_bx, &npc_bz, npclist->position);
            dx = ABS(npc_bx - bx);
            dz = ABS(npc_bz - bz);
            if (dx + dz == 1) {
                index = mNpc_GetAnimalMemoryIdx(&common_data.privateInfo->playerId, animal->memories, ANIMAL_MEMORY_NUM);
                if (index != -1) {
                    entry = &list->entries[list->count];
                    list->count++;
                    entry->name = npclist->name;
                    entry->bx = npc_bx;
                    entry->bz = npc_bz;
                    entry->friendship = animal->memories[index].friendship;
                    entry->cloth = &animal->cloth;
                    entry->catchphrase = animal->catchphrase;
                }
            }
        }
        npclist++;
        animal++;
    }
    func_809796EC_jp(list);
}

void aNPC_decide_AB_Actor(Npc** a, Npc** b, Npc* npc, Npc* pal) {
    s8 friendship0 = aNPC_get_animal_friendship(npc);
    s8 friendship1 = aNPC_get_animal_friendship(pal);
    if (friendship0 == friendship1) {
        if (fqrand() < 0.5f) {
            *a = npc;
            *b = pal;
        } else {
            *a = pal;
            *b = npc;
        }
    } else if (friendship0 < friendship1) {
        *a = pal;
        *b = npc;
    } else {
        *a = npc;
        *b = pal;
    }
}

void aNPC_set_feel_sub(Npc* npc) {
    s32 idx = RANDOM_F(3);
    aNPC_set_feel_info(npc, D_8098332C_jp[idx], D_80983338_jp[idx]);
}

void aNPC_set_feel(Npc* npc, Npc* other) {
    aNPC_set_feel_sub(npc);
    aNPC_set_feel_sub(other);
}

void aNPC_copy_cloth(Npc* npc, Npc* other, Game_Play* play) {
    u16 cloth = npc->npcInfo.animal->cloth;
    if (other->npcInfo.animal->cloth != cloth) {
        other->requestedCloth = cloth;
    } else {
        s32 i;

        aNPC_make_aroundNpcInfoList(npc, other);
        for (i = 0; i < B_80983910_jp.count; i++) {
            if (*B_80983910_jp.entries[i].cloth != cloth) {
                Actor* actor = Actor_info_fgName_search(&play->actorInfo, B_80983910_jp.entries[i].name, ACTOR_PART_NPC);
                if (actor == NULL) {
                    *B_80983910_jp.entries[i].cloth = cloth;
                    break;
                }
            }
        }
    }
    aNPC_set_feel_info(npc, 1, 1);
    aNPC_set_feel_info(other, 1, 1);
}

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/actors/ovl_Npc/ac_npc/func_80979D08_jp.s")

/* Native seven-argument item selector; no later GameCube relationship update. */
void aNPC_set_cloth(Npc* npc, Npc* other) {
    u16 cloth = npc->npcInfo.animal->cloth;
    mSP_SelectRandomItem_New(NULL, &npc->npcInfo.animal->cloth, 1, &cloth, 1, 2, 8);
    aNPC_set_feel_info(npc, 3, 1);
}

/* Native action resets the partner catchphrase and sets the current NPC feeling. */
void aNPC_reset_end_words(Npc* npc, Actor* other) {
    mNpc_ResetWordEnding(other);
    aNPC_set_feel_info(npc, 2, 1);
}

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/actors/ovl_Npc/ac_npc/func_80979F00_jp.s")

u8 aNPC_get_greeting_step(Actor* actor) {
    return D_8098336C_jp[mNpc_GetNpcLooks(actor)];
}

void aNPC_act_greeting_chg_step(Npc* npc, u8 step) {
    if (step == 1) {
        npc->demoMoveTimer = 40;
    }
    npc->actionStep = step;
    aNPC_setupAction(npc, D_80983374_jp[step]);
}

void aNPC_act_greeting_turn(Npc* npc, Game_Play* play) {
    if (!aNPC_act_turn(npc)) {
        Actor* pal = npc->palActor;
        u8 step = 1;
        if (search_position_distance(&pal->world.pos, &npc->actor.world.pos) < 50.0f ||
            npc->actor.colStatus.mass >= 0xFE) {
            step = 2;
        }
        aNPC_act_greeting_chg_step(npc, step);
    }
}

void aNPC_act_greeting_approach(Npc* npc, Game_Play* play) {
    if (npc->demoMoveTimer != 0) {
        npc->demoMoveTimer--;
    }
    if (!aNPC_act_search_move(npc) || (npc->collisionFlags & 3) != 0 || npc->demoMoveTimer == 0) {
        aNPC_act_greeting_chg_step(npc, 2);
    }
}

void aNPC_act_greeting_wait(Npc* npc, Game_Play* play) {
    Npc* pal = (Npc*)npc->palActor;
    if (pal->actionStep == 2) {
        aNPC_act_greeting_chg_step(pal, aNPC_get_greeting_step(&pal->actor));
        aNPC_act_greeting_chg_step(npc, aNPC_get_greeting_step(&npc->actor));
    }
}

/* GameCube aNPC_act_greeting. */
void func_8097A290_jp(Npc* npc, Game_Play* play) {
    if (npc->mainAnimationState == 1) {
        if (npc->greetingFlag == 3) {
            func_80975980_jp(&npc->actor, 0x11C);
            npc->clothChangeStep = 0;
            aNPC_act_greeting_chg_step(npc, 7);
        } else {
            aNPC_setup_greeting_end(npc);
        }
    }
}


void aNPC_act_greeting_chg_cloth(Npc* npc, Game_Play* play) {
    func_8097B854_jp(npc, play);
    if (npc->actionStep == 0xFF) {
        aNPC_setup_greeting_end(npc);
    }
}

void aNPC_act_greeting_main_proc(Npc* npc, Game_Play* play) {
    Npc* pal = (Npc*)npc->palActor;
    if (pal == NULL) {
        aNPC_setup_greeting_end(npc);
    } else if (pal->palActor != &npc->actor) {
        npc->palActor = NULL;
        aNPC_setup_greeting_end(npc);
    } else {
        D_80983380_jp[npc->actionStep](npc, play);
    }
}

void aNPC_act_greeting_init_proc(Npc* npc, Game_Play* play) {
    npc->umbrellaDisabled = TRUE;
    npc->requestUmbFlag = 0;
    func_80979F00_jp(npc, play);
    func_8097A0FC_jp(npc, 0);
}

void aNPC_act_greeting_proc(Npc* npc, Game_Play* play, s32 type) {
    D_809833A4_jp[type](npc, play);
}

void aNPC_talk_demo_proc(Actor* actor) {
    extern void func_80976588_jp(Actor*);
    extern void func_80976284_jp(Actor*);
    extern void func_80976434_jp(Actor*);

    func_80976588_jp(actor);
    func_80976284_jp(actor);
    func_80976434_jp(actor);
}

s32 aNPC_talk_end_check(Actor* actor, Game_Play* play) {
    s32 ret = FALSE;
    Npc* npc = (Npc*)actor;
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

void aNPC_act_talk_chg_step(Npc* npc, u8 step) {
    npc->actionStep = step;
    aNPC_setupAction(npc, D_809833B0_jp[step]);
}

void aNPC_act_talk_turn(Npc* npc, Game_Play* play) {
    if (!aNPC_act_turn(npc)) {
        aNPC_act_talk_chg_step(npc, 1);
    }
}

void aNPC_act_talk_wait(Npc* npc, Game_Play* play) {
    extern void func_8009D1A8_jp(Actor*);
    if (((npc->actor.fgName & 0xF000) >> 12) == 0xD) {
        if (npc->talkInitProc(&npc->actor, play) == TRUE) {
            func_8009D1A8_jp(&npc->actor);
            aNPC_act_talk_chg_step(npc, 2);
            if (npc->npcInfo.animal != NULL && npc->talkMemory == TRUE) {
                mNpc_SetAnimalLastTalk(npc->npcInfo.animal);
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

extern void aNPC_talk_demo_proc(Actor*);
void aNPC_act_talk(Npc* npc, Game_Play* play) {
    if (npc->talkEndCheckProc(&npc->actor, play) == TRUE) {
        aNPC_setup_talk_end(npc);
        npc->actionStep = 0xFF;
    } else {
        aNPC_talk_demo_proc(&npc->actor);
    }
}

void aNPC_act_talk_main_proc(Npc* npc, Game_Play* play) {
    D_809833B4_jp[npc->actionStep](npc, play);
}

void aNPC_act_talk_init_proc(Npc* npc, Game_Play* play) {
    u8 step = 0;
    if (npc->talkCondition == 2) {
        step = 2;
    } else {
        if (npc->talkTurn != 0) {
            step = 1;
        }
        npc->talkCondition = 2;
    }
    if (((npc->actor.fgName & 0xF000) >> 12) == 0xE) {
        if (npc->npcInfo.animal->mood != 5) {
            npc->demoFlags &= 0x2003;
        }
    } else {
        npc->demoFlags &= 0x201F;
    }
    aNPC_act_talk_chg_step(npc, step);
}

void aNPC_act_talk_proc(Npc* npc, Game_Play* play, s32 type) {
    D_809833C0_jp[type](npc, play);
}

void aNPC_act_into_house_chg_step(Npc* npc, u8 step) {
    npc->actionStep = step;
    aNPC_setupAction(npc, D_809833CC_jp[step]);
}

s32 aNPC_act_into_house_chg_into_step(Npc* npc, Game_Play* play) {
    extern s32 aNPC_request_house(Npc*, Game_Play*, s32);
    s32 ret = FALSE;
    if (aNPC_request_house(npc, play, 1) == TRUE) {
        aNPC_act_into_house_chg_step(npc, 3);
        ret = TRUE;
    }
    return ret;
}

void aNPC_act_into_house_turn(Npc* npc, Game_Play* play) {
    if (!aNPC_act_turn(npc)) {
        aNPC_act_into_house_chg_step(npc, 1);
    }
}

void aNPC_act_into_house_approach(Npc* npc, Game_Play* play) {
    chase_f(&npc->actor.world.pos.x, npc->dstPosX, 0.5f);
    if (!aNPC_act_move(npc) && chase_angle(&npc->actor.shape.rot.y, -0x8000, 0x600)) {
        if (npc->rightHandItemType == 1) {
            if (common_data.clip.toolClip->aTOL_chg_request_mode_proc(&npc->actor, (ToolActor*)npc->rightHandActor, 1) == TRUE) {
                aNPC_act_into_house_chg_step(npc, 2);
            }
        } else {
            aNPC_act_into_house_chg_into_step(npc, play);
        }
    }
}

void aNPC_act_into_house_umb_close(Npc* npc, Game_Play* play) {
    extern void aNPC_act_umb_close_main_proc(Npc*, Game_Play*);
    extern s32 aNPC_act_into_house_chg_into_step(Npc*, Game_Play*);
    if (npc->rightHandItemType == 1) {
        aNPC_act_umb_close_main_proc(npc, play);
    }
    if (npc->actionStep == 0xFF) {
        if (!aNPC_act_into_house_chg_into_step(npc, play)) {
            npc->actionStep = 2;
        }
    }
}

void aNPC_act_into_house_into(Npc* npc, Game_Play* play) {
    if (!aNPC_act_anm_seq(npc)) {
        npc->actor.world.pos.x = npc->npcInfo.list->homePosition.x + 20.0f;
        npc->actor.world.pos.z = npc->npcInfo.list->homePosition.z + 20.0f;
        if (npc->rightHandActor != NULL) {
            Actor_delete(npc->rightHandActor);
            npc->rightHandActor = NULL;
        }
        npc->actor.colStatus.mass = 50;
        npc->palActorIgnoreTimer = 0;
        aNPC_set_hide_request(npc, TRUE);
        aNPC_setup_stay_my_house(npc);
        npc->actionStep = 0xFF;
    }
    chase_f(&npc->actor.world.pos.x, npc->dstPosX, 1.0f);
    chase_f(&npc->actor.world.pos.z, npc->dstPosZ - 4.0f, 1.0f);
    chase_angle(&npc->actor.shape.rot.y, -0x8000, 0x600);
}

void aNPC_act_into_house_main_proc(Npc* npc, Game_Play* play) {
    if (npc->actionStep < 4) {
        D_809833D0_jp[npc->actionStep](npc, play);
    }
}

void aNPC_act_into_house_init_proc(Npc* npc, Game_Play* play) {
    u8 step = 0;
    s16 yaw = npc->actor.world.rot.y;
    npc->actor.colStatus.mass = 0xFE;
    npc->demoFlags = 0x3E7;
    npc->palActorIgnoreTimer = -1;
    npc->arrivalAreaRadius = 72.0f;
    if ((yaw >= 0 ? yaw : -yaw) > 0x7000) {
        step = 1;
    }
    aNPC_act_into_house_chg_step(npc, step);
}

void aNPC_act_into_house_proc(Npc* npc, Game_Play* play, s32 type) {
    D_809833E0_jp[type](npc, play);
}

s32 aNPC_check_entrance_pl(Game_Play* play, s32 homeX, s32 homeZ) {
    Actor* player = (Actor*)get_player_actor_withoutCheck(play);
    s32 ret = FALSE;
    if (player == NULL) {
        ret = TRUE;
    } else {
        s32 ux;
        s32 uz;
        mFI_Wpos2UtNum(&ux, &uz, player->world.pos);
        if (ux == homeX && (uz == homeZ || uz == homeZ + 1)) {
            ret = TRUE;
        }
    }
    return ret;
}

s32 aNPC_check_entrance_npc(Game_Play* play, Npc* npc, s32 homeX, s32 homeZ) {
    Actor* owner = &npc->actor;
    s32 count = play->actorInfo.actorLists[ACTOR_PART_NPC].unk_0;
    Actor* actor = play->actorInfo.actorLists[ACTOR_PART_NPC].head;
    s32 ux;
    s32 uz;
    s32 ret = FALSE;
    while (count != 0) {
        if (actor != owner) {
            mFI_Wpos2UtNum(&ux, &uz, actor->world.pos);
            if (ux == homeX && uz == homeZ) {
                ret = TRUE;
                break;
            }
        }
        actor = actor->next;
        count--;
    }
    return ret;
}

s32 aNPC_check_entrance_humanoid(Npc* npc, Game_Play* play) {
    s32 ret;
    Anmhome_c* home = &npc->npcInfo.animal->homeInfo;
    s32 ux = home->utX + home->blockX * 16;
    s32 uz = home->utZ + home->blockZ * 16;
    ret = aNPC_check_entrance_pl(play, ux, uz);
    if (!ret) {
        ret = aNPC_check_entrance_npc(play, npc, ux, uz);
    }
    return ret;
}

void aNPC_act_leave_house_chg_step(Npc* npc, u8 step) {
    npc->actionStep = step;
    aNPC_setupAction(npc, D_809833EC_jp[step]);
}

void aNPC_act_leave_house_wait(Npc* npc, Game_Play* play) {
    NpcControl* ctrl = (NpcControl*)D_80981970_jp;
    if (ctrl->doorExitActor == NULL && ctrl->doorExitTimer == 0) {
        if (!aNPC_check_entrance_humanoid(npc, play)) {
            if (play->unk_1EE3 == 0 && play->unk_1EE0 == 0) {
                if (aNPC_request_house(npc, play, 2) == TRUE) {
                    aNPC_act_leave_house_chg_step(npc, 1);
                    npc->npcInfo.animal->isHome = FALSE;
                    aNPC_set_hide_request(npc, FALSE);
                    ctrl->doorExitActor = &npc->actor;
                }
            }
        }
    }
}

void aNPC_act_leave_house_out_of_door(Npc* npc, Game_Play* play) {
    if (!aNPC_act_anm_seq(npc)) {
        aNPC_act_leave_house_chg_step(npc, 2);
    }
}

void aNPC_act_leave_house_turn(Npc* npc, Game_Play* play) {
    extern void aNPC_reset_out_of_door_flg(NpcControl*, Actor*);
    if (!aNPC_act_turn(npc)) {
        aNPC_reset_out_of_door_flg((NpcControl*)D_80981970_jp, &npc->actor);
        if (ACTOR_FGNAME_GET_F000(npc->actor.fgName) == 0xE) {
            npc->palActorIgnoreTimer = 0;
        }
        npc->actionStep = 0xFF;
    }
}

void aNPC_act_leave_house_main_proc(Npc* npc, Game_Play* play) {
    D_809833F0_jp[npc->actionStep](npc, play);
}

void aNPC_act_leave_house_init_proc(Npc* npc, Game_Play* play) {
    npc->palActorIgnoreTimer = -1;
    npc->demoFlags = 0x3E7;
    npc->arrivalAreaRadius = 72.0f;
    aNPC_act_leave_house_chg_step(npc, 0);
}

void aNPC_act_leave_house_proc(Npc* npc, Game_Play* play, s32 type) {
    D_809833FC_jp[type](npc, play);
}

void aNPC_act_umb_open_main_proc(Npc* npc, Game_Play* play) {
    extern void aNPC_reset_umb_open_flg(NpcControl*, Actor*);
    extern s32 aNPC_act_anm_seq(Npc*);
    if (!aNPC_act_anm_seq(npc)) {
        if (npc->requestUmbFlag == TRUE) {
            npc->requestUmbFlag = FALSE;
        } else {
            aNPC_reset_umb_open_flg((NpcControl*)D_80981970_jp, &npc->actor);
        }
        npc->palActorIgnoreTimer = 0;
        npc->subAnimType = 1;
        npc->demoFlags = 0;
        npc->actionStep = 0xFF;
    }
}

void aNPC_act_umb_open_init_proc(Npc* npc, Game_Play* play) {
    npc->actionStep = 0;
    npc->palActorIgnoreTimer = -1;
    npc->demoFlags = 0x3E7;
    if (npc->requestUmbFlag == TRUE) {
        aNPC_setupAction(npc, D_809832AC_jp[func_80974184_jp(npc)]);
        ((NpcPoseFrameView*)npc)->mainFrameControl.mode = ANIMATION_STOP;
        npc->mainMorphCounter = 0.0f;
    } else {
        aNPC_setupAction(npc, 0x1E);
    }
}

void aNPC_act_umb_open_proc(Npc* npc, Game_Play* play, s32 type) {
    D_80983408_jp[type](npc, play);
}

void aNPC_act_umb_close_main_proc(Npc* npc, Game_Play* play UNUSED) {
    if (!aNPC_act_anm_seq(npc) && common_data.clip.toolClip != NULL) {
        if (common_data.clip.toolClip->aTOL_chg_request_mode_proc(&npc->actor, (ToolActor*)npc->rightHandActor, 2) == TRUE) {
            npc->rightHandItemType = 0;
            npc->rightHandActor = NULL;
            npc->actionStep = 0xFF;
        }
    }
}

void aNPC_act_umb_close_init_proc(Npc* npc, Game_Play* play) {
    npc->actionStep = 0;
    npc->subAnimType = 0;
    aNPC_setupAction(npc, 0x1F);
}

void aNPC_act_umb_close_proc(Npc* npc, Game_Play* play, s32 type) {
    D_80983414_jp[type](npc, play);
}

void func_8097B0FC_jp(Npc* npc, u8 step) {
    extern u8 D_80983420_jp[];
    u8 timer = 0;

    switch (step) {
        case 0:
            timer = 40;
            break;

        case 1:
        case 5:
            func_80975980_jp(&npc->actor, 0x69);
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
    aNPC_setupAction(npc, D_80983420_jp[step]);
}


void aNPC_act_trans_set_arg_data(Npc* npc) {
    u16* args = npc->requestActArgs;
    npc->leftHandItem = args[0];
    npc->leftHandAfterMode = args[1];
    npc->leftHandPresent = args[2];
    npc->leftHandRequestType = 4;
}

void aNPC_act_trans_move(Npc* npc, Game_Play* play) {
    if (npc->demoMoveTimer != 0) {
        npc->demoMoveTimer--;
    }
    if (!aNPC_act_search_move(npc) || (npc->collisionFlags & 3) != 0 || npc->demoMoveTimer == 0) {
        aNPC_act_trans_set_arg_data(npc);
        func_8097B0FC_jp(npc, 1);
    }
}

void aNPC_act_trans(Npc* npc, Game_Play* play) {
    if (npc->mainAnimationState == 1 && common_data.clip.handoverClip->master == &npc->actor) {
        common_data.clip.handoverClip->change_mode(&npc->actor, 2);
        func_8097B0FC_jp(npc, 3);
    }
}

void aNPC_act_trans_wait(Npc* npc, Game_Play* play) {
    func_80976284_jp(&npc->actor);
    if (common_data.clip.handoverClip->master != &npc->actor) {
        aNPC_clear_left_hand_info(npc);
        aNPC_act_return_trans_item(npc);
    }
}

void aNPC_act_trans_send_mail(Npc* npc, Game_Play* play) {
    if (npc->mainAnimationState == 1 && common_data.clip.handoverClip->master == &npc->actor) {
        common_data.clip.handoverClip->change_mode(&npc->actor, 2);
        aNPC_clear_left_hand_info(npc);
        func_8097B0FC_jp(npc, 6);
    }
}

void aNPC_act_trans_main_proc(Npc* npc, Game_Play* play) {
    if (npc->talkEndCheckProc(&npc->actor, play) == TRUE) {
        aNPC_setup_talk_end(npc);
        npc->actionStep = 0xFF;
    } else {
        func_80976588_jp(&npc->actor);
        D_80983428_jp[npc->actionStep](npc, play);
    }
}

void func_8097B404_jp(Npc* actor, struct Game_Play* play) {
    actor->actionObject = 1;
}

void aNPC_act_trans_init_proc(Npc* npc, Game_Play* play) {
    u8 step;
    npc->greetingDemoFlagsSave = npc->demoFlags;
    npc->demoFlags = 0x3EB;
    npc->arrivalAreaRadius = 2500.0f;
    if (npc->requestActArgs[0] == 0x2513) {
        aNPC_act_trans_set_arg_data(npc);
        step = 5;
    } else {
        step = 0;
    }
    func_8097B0FC_jp(npc, step);
}

void aNPC_act_trans_proc(Npc* npc, Game_Play* play, s32 type) {
    D_80983444_jp[type](npc, play);
}

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/actors/ovl_Npc/ac_npc/func_8097B4AC_jp.s")

void aNPC_act_get_move(Npc* npc, Game_Play* play) {
    if (npc->demoMoveTimer != 0) {
        npc->demoMoveTimer--;
    }
    if (!aNPC_act_search_move(npc) || (npc->collisionFlags & 3) != 0 || npc->demoMoveTimer == 0) {
        func_8097B4AC_jp(npc, 1);
    }
}

void aNPC_act_get(Npc* npc, Game_Play* play) {
    if (npc->mainAnimationState == 1) {
        Actor* actor = common_data.clip.handoverClip->change_master(&npc->actor);
        if (actor != NULL) {
            common_data.clip.handoverClip->change_mode(&npc->actor, 4);
            npc->leftHandActor = actor;
            npc->leftHandItem = common_data.clip.handoverClip->item;
            func_8097B4AC_jp(npc, 2);
        }
    }
}

void aNPC_act_get_pull(Npc* npc, Game_Play* play) {
    if (npc->mainAnimationState == 1) {
        common_data.clip.handoverClip->change_mode(&npc->actor, common_data.clip.handoverClip->after_mode);
        func_8097B4AC_jp(npc, D_80983463_jp[common_data.clip.handoverClip->after_mode]);
    }
}

void aNPC_act_get_pull_wait(Npc* npc, Game_Play* play) {

    func_80976284_jp(&npc->actor);

    if (npc->mainAnimationState == 1 ||
        npc->mainAnimationState == 2) {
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
                func_8097B4AC_jp(npc, step);
            }
        }
    }
}

void aNPC_act_get_putaway(Npc* npc, Game_Play* play) {
    if (npc->mainAnimationState == 1) {
        aNPC_clear_left_hand_info(npc);
        aNPC_act_return_trans_item(npc);
    }
}

void aNPC_act_get_chg_cloth(Npc* npc, Game_Play* play) {
    if (npc->clothChangeStep == 3) {
        aNPC_act_get_putaway(npc, play);
    }
    if (cKF_FrameControl_passCheck_now(&((NpcPoseFrameView*)npc)->mainFrameControl, 26.0f) == TRUE) {
        npc->clothChangeStep = 1;
    }
    switch (npc->clothChangeStep) {
        case 1:
            func_80973E6C_jp(&npc->actor);
            npc->clothChangeStep = 2;
            /* fall through */
        case 2:
            if (aNPC_change_cloth_data(npc) == TRUE) {
                u16 cloth = common_data.npcClothChangeItem;
                npc->requestedCloth = cloth;
                npc->npcInfo.animal->cloth = cloth;
                npc->clothChangeStep = 3;
            }
            break;
    }
}

void aNPC_act_get_return(Npc* npc, Game_Play* play) {
    if (npc->mainAnimationState == 1) {
        common_data.clip.handoverClip->change_mode(&npc->actor, 2);
        common_data.clip.handoverClip->after_mode = 7;
        func_8097B4AC_jp(npc, 8);
    }
}

void func_8097B96C_jp(Npc* npc, Game_Play* play) {
    if (npc->mainAnimationState == 1) {
        common_data.clip.handoverClip->change_mode(&npc->actor, 8);
        func_8097B4AC_jp(npc, 3);
    }
}

void aNPC_act_get_main_proc(Npc* npc, Game_Play* play) {
    if (npc->talkEndCheckProc(&npc->actor, play) == TRUE) {
        aNPC_setup_talk_end(npc);
        npc->actionStep = 0xFF;
    } else {
        func_80976588_jp(&npc->actor);
        D_8098346C_jp[npc->actionStep](npc, play);
    }
}

void func_8097BA48_jp(Npc* actor, struct Game_Play* play) {
    actor->actionObject = 1;
}

void aNPC_act_get_init_proc(Npc* npc, Game_Play* play) {
    u8 step = 0;
    npc->greetingDemoFlagsSave = npc->demoFlags;
    npc->demoFlags = 0x3EB;
    if (npc->actionIndex == 14) {
        if (npc->actor.xzDistToPlayer < 50.0f || npc->requestActArgs[0] != 0) {
            step = 1;
        } else {
            npc->arrivalAreaRadius = 2500.0f;
        }
    } else {
        step = 6;
    }
    func_8097B4AC_jp(npc, step);
}

void aNPC_act_get_proc(Npc* npc, Game_Play* play, s32 type) {
    D_80983494_jp[type](npc, play);
}

void aNPC_act_ensou_main_proc(Npc* npc, Game_Play* play) {
    u8 step = 0;
    if (npc->mainAnimationState == 2) {
        npc->demoFlags = 0x100;
        step = 0xFF;
    }
    npc->actionStep = step;
}

void aNPC_act_ensou_init_proc(Npc* npc, Game_Play* play) {
    npc->demoFlags = 0x333;
    npc->actionStep = 0;
    aNPC_setupAction(npc, 0x34);
}

void aNPC_act_ensou_proc(Npc* npc, Game_Play* play, s32 type) {
    D_809834A0_jp[type](npc, play);
}

void aNPC_act_pitfall_chg_step(Npc* npc, u8 step) {
    npc->actionStep = step;
    aNPC_setupAction(npc, D_809834AC_jp[step]);
}

void aNPC_act_pitfall_totter(Npc* npc, Game_Play* play) {
    s32 moveFlag = FALSE;
    if (npc->actor.shape.rot.y == npc->movementAngle) {
        moveFlag = TRUE;
    }
    moveFlag &= chase_f(&npc->actor.world.pos.x, npc->dstPosX, 3.0f);
    moveFlag &= chase_f(&npc->actor.world.pos.z, npc->dstPosZ, 3.0f);
    if (!aNPC_act_anm_seq(npc) && moveFlag == TRUE) {
        u8 step;
        if (npc->subAnimType == 0) {
            step = 1;
        } else {
            npc->subAnimType = 0;
            step = 2;
        }
        aNPC_act_pitfall_chg_step(npc, step);
    }
}

void aNPC_act_pitfall_fall(Npc* npc, Game_Play* play) {
    if (!aNPC_act_anm_seq(npc)) {
        npc->talkTurn = 2;
        npc->talkDefaultAnimation = 0x11;
        npc->demoFlags = 0x377;
        aNPC_act_pitfall_chg_step(npc, 3);
    }
}

void aNPC_act_pitfall_main_proc(Npc* npc, Game_Play* play) {
    D_809834B0_jp[npc->actionStep](npc, play);
}

void aNPC_act_pitfall_init_proc(Npc* npc, Game_Play* play) {
    u8 step = 0;
    u32 flags;
    if (npc->talkDefaultAnimation == 0x11) {
        step = 3;
        flags = 0x377;
    } else {
        flags = 0x3F7;
    }
    npc->movementAngle = 0;
    npc->movementAngleAdd = 0x1000;
    aNPC_act_pitfall_chg_step(npc, step);
    npc->demoFlags = flags;
}

void aNPC_act_pitfall_proc(Npc* npc, Game_Play* play, s32 type) {
    D_809834C0_jp[type](npc, play);
}

void aNPC_act_revive_main_proc(Npc* npc, Game_Play* play) {
    if (!aNPC_act_anm_seq(npc)) {
        npc->actionStep = 0xFF;
    }
}

void aNPC_act_revive_init_proc(Npc* npc, Game_Play* play) {
    u8 act = 0x18;
    if (npc->rightHandItemType == 1) {
        act = 0x19;
    }
    common_data.clip.unk_074->pitExitProc(*npc->underFg, npc->utX, npc->utZ, npc->actor.fgName);
    npc->actionStep = 0;
    npc->demoFlags = 0x3F7;
    aNPC_setupAction(npc, act);
}

void aNPC_act_revive_proc(Npc* npc, Game_Play* play, s32 type) {
    D_809834CC_jp[type](npc, play);
}

#define aNPC_act_special_proc func_8097BE6C_jp
void aNPC_act_special_proc(Npc* npc, Game_Play* play, s32 type) {
    npc->specialActionProc(npc, play, type);
}

void aNPC_chk_request_act(Npc* npc, Game_Play* play) {
    if (npc->requestActPriority >= npc->actionPriority && npc->requestActPriority != 0) {
        u8 prevIdx = npc->actionIndex;
        u8 prevObj = npc->actionObject;
        u16 prevObjId = npc->actionObjectId;
        npc->actionPriority = npc->requestActPriority;
        npc->actionIndex = npc->requestActIndex;
        npc->actionType = npc->requestActType;
        D_809834D8_jp[npc->actionIndex](npc, play, 1);
        if (npc->actionObject != prevObj || npc->actionObjectId != prevObjId) {
            aNPC_set_act_obj(npc, play);
        }
        if (npc->requestActIndex != prevIdx) {
            D_809834D8_jp[npc->actionIndex](npc, play, 0);
        }
    }
    npc->requestActPriority = 0;
}

s32 aNPC_set_request_act(Npc* npc, u8 priority, u8 idx, u8 type, u16* args) {
    s32 ret = FALSE;
    if (priority >= npc->requestActPriority) {
        npc->requestActPriority = priority;
        npc->requestActIndex = idx;
        npc->requestActType = type;
        if (args != NULL) {
            mem_copy((u8*)npc->requestActArgs, (u8*)args, sizeof(npc->requestActArgs));
        }
        ret = TRUE;
    }
    return ret;
}

void aNPC_action_proc(Actor* actor, Game_Play* play) {
    Npc* npc = (Npc*)actor;
    aNPC_chk_request_act(npc, play);
    if (npc->actionStep != 0xFF && npc->actionIndex != 0xFF) {
        D_809834D8_jp[npc->actionIndex](npc, play, 2);
    }
    if (npc->actionStep == 0xFF) {
        npc->actionPriority = 0;
    }
}

/* Native NPC umbrella request and weather handling. */
void func_8097C088_jp(Npc* npc) {
    if (npc->talkCondition == 0 &&
        !(npc->demoFlags & 0x40)) {
        NpcControl* ctrl = (NpcControl*)D_80981970_jp;

        if (common_data.weather == 1) {
            if (npc->rightHandItemType != 1 &&
                !npc->forceCallFlag &&
                !npc->umbrellaDisabled) {
                if (npc->requestUmbFlag == 1) {
                    npc->rightHandRequestType = 1;
                } else if (ctrl->umbrellaOpenActor == NULL &&
                           ctrl->umbrellaOpenTimer == 0) {
                    npc->rightHandRequestType = 1;
                    ctrl->umbrellaOpenActor = &npc->actor;
                    npc->requestUmbFlag = FALSE;
                }
            }
        } else {
            if (npc->rightHandItemType == 1) {
                npc->rightHandRequestType = 3;
            }
            npc->requestUmbFlag = FALSE;
        }
    }
}

s32 aNPC_check_obj_crs_player(Npc* npc) {
    s32 ret = FALSE;
    if (npc->collider.base.prop.ocFlags1 & OC1_2) {
        Actor* other = npc->collider.base.oc;
        if (other->part == ACTOR_PART_PLAYER) {
            ret = TRUE;
        }
    }
    return ret;
}

s32 func_8097C180_jp(Npc* npc, Game_Play* play) {
    Anmhome_c* home = &npc->npcInfo.animal->homeInfo;
    int ux = home->utX + home->blockX * 16;
    int uz = home->utZ + home->blockZ * 16;
    int ret = TRUE;
    if (!aNPC_check_entrance_pl(play, ux, uz)) {
        ret = FALSE;
    }
    return ret;
}

s32 func_8097C1E8_jp(Npc* npc) {
    s32 result = FALSE;

    if ((npc->thinkInterruptFlags & 8) &&
        npc->entranceFlag == 2) {
        if (!aNPC_check_obj_crs_player(npc)) {
            u16 args[6];
            u8 index = 1;
            xyz_t pos;

            bzero(args, sizeof(args));
            mFI_UtNum2CenterWpos(
                &pos, npc->utX, npc->utZ + 1);

            args[2] = pos.x;
            args[3] = pos.z;

            if (ABS(npc->actor.shape.rot.y) >= 0x1000) {
                index = 3;
            }

            aNPC_set_request_act(npc, 2, index, 3, args);
            npc->rangeType = 0;
        } else {
            aNPC_set_request_act(
                npc, 2, 0, 0, D_80981940_jp);
        }

        result = TRUE;
    }

    return result;
}

void func_8097C3EC_jp(Npc* npc, s32 angleAdd) {
    if (npc->actionIndex != 3 ||
        npc->actionStep == 0xFF) {
        u16 args[6];
        Actor* actor = &npc->actor;
        s16 angle = actor->world.rot.y;
        xyz_t pos;
        u8 priority = 1;

        bzero(args, sizeof(args));

        angle += angleAdd;

        pos.x = (s32)(sin_s(angle) * 40.0f +
                      actor->world.pos.x);
        pos.z = (s32)(cos_s(angle) * 40.0f +
                      actor->world.pos.z);

        args[2] = pos.x;
        args[3] = pos.z;

        if (npc->actionPriority > 0) {
            priority = npc->actionPriority;
        }

        aNPC_set_request_act(npc, priority, 3, 0, args);
    }
}

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/actors/ovl_Npc/ac_npc/func_8097C61C_jp.s")

extern s32 D_80983540_jp[2];
#define aNPC_turn_to_backward func_8097C3EC_jp
#define aNPC_avoid_wall func_8097C61C_jp
extern void aNPC_turn_to_backward(Npc*, s32);
extern s32 aNPC_avoid_wall(Npc*, s32, s32);

/* GameCube role: aNPC_avoid_obstacle. */
s32 func_8097C930_jp(Npc* npc) {
    s32 result = FALSE;

    if (npc->thinkInterruptFlags & 4) {
        switch (npc->collisionFlags) {
            case 3:
                switch (npc->avoidDirection) {
                    case 0:
                        aNPC_turn_to_backward(
                            npc,
                            D_80983540_jp[(s32)(fqrand() * 2.0f)]);
                        result = TRUE;
                        break;

                    case 1:
                        result = aNPC_avoid_wall(npc, 0, 0);
                        break;

                    case 2:
                        result = aNPC_avoid_wall(npc, 1, 0);
                        break;
                }
                break;

            case 1:
                if (npc->avoidDirection != 3) {
                    result = aNPC_avoid_wall(npc, 1, 0);
                }
                break;

            case 2:
                if (npc->avoidDirection != 3) {
                    result = aNPC_avoid_wall(npc, 0, 0);
                }
                break;
        }
    }

    return result;
}

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/actors/ovl_Npc/ac_npc/func_8097CA48_jp.s")

s32 aNPC_check_fatigue(Npc* npc) {
    s32 result = FALSE;
    if (((npc->actor.fgName & 0xF000) >> 12) == 0xE && (npc->actionType == 0 || npc->actionType == 3) &&
        (npc->thinkInterruptFlags & 2) && npc->fatigue >= 800) {
        result = TRUE;
    }
    return result;
}

void aNPC_think_demo_allways(Npc* npc, Game_Play* play) {
    if (npc->actionStep == 0xFF) {
        npc->demoFlags = 0;
        npc->thinkEnd = TRUE;
    }
}

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/actors/ovl_Npc/ac_npc/func_8097CC5C_jp.s")

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/actors/ovl_Npc/ac_npc/func_8097CD50_jp.s")

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/actors/ovl_Npc/ac_npc/func_8097CDE8_jp.s")

/* GameCube friendship check family; native null-pointer initialization and thresholds. */
extern s32 func_8097CD50_jp(Npc*);
extern s32 func_8097CDE8_jp(Npc*, Game_Play*);
extern void func_8097F3A8_jp(Npc*);

s32 func_8097CFB0_jp(Npc* npc, Game_Play* play) {
    s8* friendship = npc->friendship;
    s32 result = FALSE;

    npc->demoFlags &= ~0x2000;

    if (friendship == NULL) {
        if (((npc->actor.fgName & 0xF000) >> 12) == 14) {
            func_8097F3A8_jp(npc);
        }
    } else {
        s32 level = *friendship + npc->overFriendship;

        if (level < 0) {
            result = func_8097CD50_jp(npc);
        } else if (level > 128) {
            result = func_8097CDE8_jp(npc, play);
        }
    }

    return result;
}

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/actors/ovl_Npc/ac_npc/func_8097D048_jp.s")

#include "libc/math.h"
typedef char NpcCollisionTurnFlagOffsetCheck[(offsetof(Npc, collisionTurnFlag) == 0x912) ? 1 : -1];
typedef char NpcCollisionTurnAngleOffsetCheck[(offsetof(Npc, collisionTurnAngle) == 0x916) ? 1 : -1];
/* Native NPC interrupt dispatcher; GameCube aNPC_think_chk_interrupt_proc. */
#define aNPC_think_chk_interrupt_proc func_8097D110_jp
extern s32 func_8097CC5C_jp(Npc*);
extern s32 func_8097D048_jp(Npc*, Game_Play*);

s32 aNPC_think_chk_interrupt_proc(Npc* npc, Game_Play* play) {
    s32 ret = FALSE;

    if (func_8097CA48_jp(npc) == TRUE) {
        ret = TRUE;
    } else {
        func_8097C088_jp(npc);
        if (func_8097CC5C_jp(npc) == TRUE) {
            ret = TRUE;
        } else if (aNPC_chk_right_hand(npc) == FALSE) {
            ret = TRUE;
        } else if (aNPC_chk_left_hand(npc) == FALSE) {
            ret = TRUE;
        } else {
            if (func_8097C1E8_jp(npc) == TRUE) {
                ret = TRUE;
            } else if (!(fabsf(npc->actor.speed) < 0.008f)) {
                if (aNPC_check_fatigue(npc) == TRUE) {
                    func_8097BF90_jp(npc, 1, 0, 0, D_80981940_jp);
                    ret = TRUE;
                } else if (npc->collisionTurnFlag == TRUE) {
                    s16 angle = npc->collisionTurnAngle;
                    u16 args[6];
                    f32 x;
                    f32 z;
                    bzero(args, sizeof(args));
                    x = sin_s(angle) * 40.0f + npc->actor.world.pos.x;
                    z = cos_s(angle) * 40.0f + npc->actor.world.pos.z;
                    args[2] = (u16)x;
                    args[3] = (u16)z;
                    aNPC_set_dst_pos(npc, x, z);
                    func_8097BF90_jp(npc, 1, 3, 3, args);
                    ret = TRUE;
                } else {
                    ret = func_8097C930_jp(npc);
                }
            }
            if (ret == FALSE) {
                ret = func_8097D048_jp(npc, play);
            }
        }
    }
    return ret;
}

void aNPC_think_wait_init_proc(Npc* npc, Game_Play* play) {
    func_8097BF90_jp(npc, 1, 0, 0, D_80981940_jp);
}

void aNPC_think_wait_proc(Npc* npc, Game_Play* play, s32 type) {
    if (type == 0) {
        aNPC_think_wait_init_proc(npc, play);
    }
}

s32 aNPC_think_wander_check_ones_way(Npc* npc, u16* argData) {
    s16 angle;
    s16 dangle;
    xyz_t dest;
    int ret = FALSE;

    dest.x = argData[2];
    dest.y = 0.0f;
    dest.z = argData[3];
    angle = search_position_angleY(&npc->actor.world.pos, &dest);
    dangle = angle - npc->actor.shape.rot.y;
    if ((dangle >= 0 ? dangle : -dangle) > 0x4000) {
        ret = TRUE;
    }
    return ret;
}

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/actors/ovl_Npc/ac_npc/func_8097D520_jp.s")

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/actors/ovl_Npc/ac_npc/func_8097D8C8_jp.s")

void aNPC_think_wander_next_act(Npc* npc) {
    if (npc->actionStep == 0xFF) {
        func_8097D8C8_jp(npc);
    }
}

void aNPC_think_wander_main_proc(Npc* npc, Game_Play* play) {
    if (!func_8097D110_jp(npc, play)) {
        aNPC_think_wander_next_act(npc);
    }
}

void aNPC_think_wander_init_proc(Npc* npc, Game_Play* play) {
    npc->demoFlags = 0;
    npc->forceCallFlag = 0;
    func_8097BF90_jp(npc, 1, 0, 0, D_80981940_jp);
}

void aNPC_think_wander_proc(Npc* npc, Game_Play* play, s32 type) {
    D_80983598_jp[type](npc, play);
}

/* GameCube aNPC_set_request_go_home_act; native unsigned coordinates. */
#define aNPC_set_request_go_home_act func_8097DBD0_jp
void aNPC_set_request_go_home_act(Npc* npc) {
    u16 argData[6];
    f32 x;
    f32 z;

    bzero(argData, sizeof(argData));
    x = npc->npcInfo.list->homePosition.x + 20.0f;
    z = npc->npcInfo.list->homePosition.z + 60.0f;
    aNPC_set_dst_pos(npc, x, z);
    argData[2] = (u16)x;
    argData[3] = (u16)z;
    func_8097BF90_jp(npc, 1, 1, 0, argData);
}

s32 aNPC_think_go_home_check_entrance(Npc* npc, Game_Play* play) {
    extern s32 func_8097C180_jp(Npc*, Game_Play*);
    s32 ret = FALSE;
    if (func_8097C180_jp(npc, play) == TRUE) {
        aNPC_set_request_act(npc, 1, 0, 0, D_80981940_jp);
        ret = TRUE;
    }
    return ret;
}

/* GameCube aNPC_think_go_home_next_act. */
void func_8097DDBC_jp(Npc* npc, Game_Play* play) {
    if (npc->entranceFlag) {
        if (npc->actionStep == 0xFF &&
            aNPC_think_go_home_check_entrance(
                npc, play) == FALSE) {
            if (npc->actionIndex == 1) {
                npc->thinkEnd = TRUE;
            } else {
                func_8097DBD0_jp(npc);
            }
        }
    } else if (npc->actionStep == 0xFF &&
               npc->actionIndex != 1) {
        func_8097DBD0_jp(npc);
    }
}

void aNPC_think_go_home_main_proc(Npc* npc, Game_Play* play) {
    if (!func_8097D110_jp(npc, play) && !mDemo_Check(8, &npc->actor) && !mDemo_Check(7, &npc->actor)) {
        func_8097DDBC_jp(npc, play);
    }
}

void aNPC_think_go_home_init_proc(Npc* npc, Game_Play* play) {
    npc->rangeType = 0;
    npc->thinkInterruptFlags = 4;
    func_8097DBD0_jp(npc);
}

void aNPC_think_go_home_proc(Npc* npc, Game_Play* play, s32 type) {
    D_809835A0_jp[type](npc, play);
}

void aNPC_think_into_house_init_proc(Npc* npc, Game_Play* play) {
    func_809774A0_jp(npc, npc->npcInfo.list->homePosition.x + 20.0f, npc->npcInfo.list->homePosition.z + 20.0f);
    func_8097BF90_jp(npc, 4, 7, 0, D_80981940_jp);
}

void aNPC_think_into_house_proc(Npc* npc, Game_Play* play, s32 type) {
    D_809835A8_jp[type](npc, play);
}

void aNPC_think_leave_house_init_proc(Npc* n, Game_Play* play) {
    f32 x = n->npcInfo.list->homePosition.x + 20.0f;
    f32 z = n->npcInfo.list->homePosition.z + 40.0f;

    n->actor.shape.rot.y = 0;
    n->actor.world.rot.y = 0;
    n->actor.world.pos.x = x;
    n->actor.world.pos.z = z;
    n->actor.world.pos.y =
        mCoBG_GetBgY_OnlyCenter_FromWpos(n->actor.world.pos, 0.0f);

    aNPC_set_dst_pos(n, x, z + 40.0f);
    n->rangeType = 0;
    aNPC_set_request_act(n, 4, 8, 0, D_80981940_jp);
}

void aNPC_think_leave_house_proc(Npc* npc, Game_Play* play, s32 type) {
    D_809835B0_jp[type](npc, play);
}

s32 aNPC_think_in_block_check_humanoid(Npc* npc) {
    s32 ret = FALSE;
    if (npc->collider.base.prop.ocFlags1 & OC1_2) {
        Actor* other = npc->collider.base.oc;
        if (other->part == ACTOR_PART_PLAYER || other->part == ACTOR_PART_NPC) {
            ret = TRUE;
        }
    }
    return ret;
}

void aNPC_think_in_block_chg_native_info(Actor* actor, f32 x, f32 z) {
    s32 bx, bz;
    actor->home.pos.x = x;
    actor->home.pos.z = z;
    mFI_Wpos2BlockNum(&bx, &bz, actor->home.pos);
    actor->blockX = bx;
    actor->blockZ = bz;
}

/* Native NPC block setup completion; shared block-center calculation. */
void aNPC_think_in_block_setup_end(Npc* npc) {
    npc->demoFlags = 0;
    npc->thinkEnd = TRUE;
    npc->collisionCheckKind = 3;
    npc->palActorIgnoreTimer = 0;
    npc->actionStep = 0xFF;

    aNPC_think_in_block_chg_native_info(
        &npc->actor, npc->actor.world.pos.x,
        npc->actor.world.pos.z);

    {
        f32 half = 0.5f;
        f32 size = 640.0f;
        npc->rangeCenterX = (npc->actor.blockX + half) * size;
        npc->rangeCenterZ = (npc->actor.blockZ + half) * size;
    }
}

void func_8097E1E4_jp(Npc* npc) {
    if (npc->actionStep == 0xFF) {
        if (aNPC_check_arrive_destination(npc) == TRUE) {
            aNPC_think_in_block_setup_end(npc);
        } else {
            npc->demoFlags = 0x263;
            aNPC_set_request_act(npc, 4, 1, 0, D_80981940_jp);
        }
    }
}

void aNPC_think_in_block_main_proc(Npc* n, Game_Play* play) {
    if (!n->talkCondition && n->rightHandItemType != 1 &&
        n->requestUmbFlag == 1) {
        n->rightHandRequestType = 1;
    }

    if (!func_8097D110_jp(n, play)) {
        if (aNPC_think_in_block_check_humanoid(n) == 1) {
            aNPC_think_in_block_setup_end(n);
        } else if (n->collisionFlags) {
            s32 bx, bz;

            mFI_Wpos2BlockNum(&bx, &bz, n->actor.world.pos);

            if (bx == n->actor.blockX &&
                bz == n->actor.blockZ &&
                !(n->collider.base.prop.ocFlags1 & OC1_2)) {
                aNPC_think_in_block_setup_end(n);
            }
        } else {
            func_8097E1E4_jp(n);
        }
    }
}

void aNPC_think_in_block_init_proc(Npc* n, Game_Play* play) {
    Actor* actor = &n->actor;
    s32 i = n->appearRotation;
    f32 x, z;

    n->demoFlags = 0x263;
    n->thinkInterruptFlags = 8;
    n->actor.shape.rot.y = D_809835B8_jp[i];
    n->palActorIgnoreTimer = -1;

    x = D_FLT_809835C0_jp[i] + actor->home.pos.x;
    z = D_FLT_809835D0_jp[i] + actor->home.pos.z;

    aNPC_set_dst_pos(n, x, z);
    aNPC_think_in_block_chg_native_info(actor, x, z);

    n->rangeType = 0;
    n->collisionCheckKind = 2;
    aNPC_set_request_act(n, 4, 1, 0, D_80981940_jp);
}

void aNPC_think_in_block_proc(Npc* npc, Game_Play* play, s32 type) {
    D_809835E0_jp[type](npc, play);
}

void aNPC_think_pitfall_main_proc(Npc* n, Game_Play* play) {
    if (!func_8097CA48_jp(n) && n->actionStep == 0xFF) {
        if (n->actionIndex == 6) {
            aNPC_set_request_act(n, 4, 0x11, 0, D_80981940_jp);
        } else {
            n->actor.colStatus.mass = 50;
            n->palActorIgnoreTimer = 0;

            aNPC_set_feel_info(n, 0, 0);

            n->talkTurn = 0;
            n->talkDefaultAnimation = -1;
            n->demoFlags = 0;

            if (n->rightHandItemType == 1) {
                n->subAnimType = 1;
            }

            n->pitfallFlag = 0;
            n->thinkEnd = 1;
        }
    }
}

void aNPC_think_pitfall_init_proc(Npc* n, Game_Play* play) {
    Actor* pal = n->palActor;
    xyz_t pos;

    if (pal != NULL && pal->part == ACTOR_PART_NPC) {
        ((Npc*)pal)->palActor = NULL;
    }

    n->actor.colStatus.mass = 0xFF;
    n->palActorIgnoreTimer = -1;

    aNPC_set_feel_info(n, 5, -1);

    mFI_UtNum2CenterWpos(&pos, n->utX, n->utZ);
    aNPC_set_dst_pos(n, pos.x, pos.z);
    aNPC_set_request_act(n, 4, 0x10, 0, D_80981940_jp);
}

void aNPC_think_pitfall_proc(Npc* npc, Game_Play* play, s32 type) {
    D_809835E8_jp[type](npc, play);
}

void aNPC_think_sleep_set_force_schedule(Npc* npc) {
    NpsSchedule* schedule = npc->schedule;
    u8 type = 0;
    if (aNPC_check_home_block(npc) == TRUE) {
        type = 1;
    }
    schedule->forcedType = type;
    schedule->forcedTimer = 3600;
}

void aNPC_think_sleep_main_proc(Npc* npc, Game_Play* play) {
    if (!func_8097D110_jp(npc, play) && npc->actionStep == 0xFF) {
        if (npc->actionIndex == 6) {
            aNPC_think_sleep_set_force_schedule(npc);
        } else {
            aNPC_set_feel_info(npc, 4, -1);
            aNPC_set_request_act(npc, 4, 0, 0, D_80981940_jp);
        }
    }
}

void aNPC_think_sleep_init_proc(Npc* npc, Game_Play* play) {
    aNPC_set_feel_info(npc, 4, -1);
    npc->thinkInterruptFlags = 0xE;
    npc->demoFlags = 0x320;
    aNPC_set_request_act(npc, 4, 0, 0, D_80981940_jp);
}

void aNPC_think_sleep_proc(Npc* npc, Game_Play* play, s32 type) {
    D_809835F0_jp[type](npc, play);
}

#define aNPC_think_special_proc func_8097E74C_jp
void aNPC_think_special_proc(Npc* npc, Game_Play* play, s32 type) {
    npc->specialThinkProc(npc, play, type);
}

void aNPC_think_init_proc(Npc* npc, Game_Play* play, s32 idx) {
    npc->thinkInterruptFlags = 0xF;
    npc->thinkIndex = idx;
    D_809835F8_jp[idx](npc, play, 0);
    npc->thinkEnd = FALSE;
}

void aNPC_think_main_proc(Npc* npc, Game_Play* play) {
    s32 idx = npc->thinkIndex;
    D_809835F8_jp[idx](npc, play, 1);
}

s32 aNPC_think_proc(Npc* npc, Game_Play* play, s32 idx, s32 type) {
    s32 ret = FALSE;
    switch (type) {
    case 0:
        aNPC_think_init_proc(npc, play, idx);
        break;
    case 1:
        ret = func_8097D110_jp(npc, play);
        break;
    case 2:
        aNPC_think_main_proc(npc, play);
        break;
    }
    return ret;
}

void aNPC_set_hide_request(Npc* npc, u8 hide) {
    npc->hideRequest = hide;
    if (npc->hideFlag != hide && hide != TRUE) {
        npc->fatigue = 0;
        npc->mainMorphCounter = 0.0f;
        npc->subMorphCounter = 0.0f;
        npc->blendMorphCounter = 0.0f;
    }
}

void aNPC_set_hide_flg(Npc* npc, u8 hide) {
    u8 inverse = hide ^ 1;
    npc->hideFlag = inverse;
    func_8097E860_jp(npc, hide);
    npc->actor.shape.drawShadow = inverse;
    npc->hideFlag = hide;
}

s32 aNPC_check_chg_schedule(Npc* npc, s32 step) {
    s32 ret = FALSE;
    if (npc->scheduleStep == step && npc->scheduleType != npc->schedule->currentType && npc->talkCondition == 0) {
        ret = TRUE;
    }
    return ret;
}

s32 aNPC_check_home_block(Npc* npc) {
    s32 ret = FALSE;
    if (npc->actor.blockX == npc->npcInfo.animal->homeInfo.blockX &&
        npc->actor.blockZ == npc->npcInfo.animal->homeInfo.blockZ) {
        ret = TRUE;
    }
    return ret;
}

void aNPC_field_schedule_think_init(Npc* npc, Game_Play* play, u8 step) {
    npc->scheduleStep = step;
    aNPC_think_init_proc(npc, play, D_8098361C_jp[step]);
    aNPC_set_hide_flg(npc, D_8098362C_jp[step]);
}

void aNPC_field_schedule_main_proc(Npc* npc, Game_Play* play) {
    aNPC_think_main_proc(npc, play);
    if (npc->thinkEnd == TRUE) {
        u8 step;
        if (npc->scheduleStep == 1) {
            step = 3;
        } else {
            step = 1;
        }
        aNPC_field_schedule_think_init(npc, play, step);
    } else {
        switch (npc->schedule->currentType) {
            case 1:
                if (aNPC_check_home_block(npc) == TRUE && aNPC_check_chg_schedule(npc, 1) == TRUE) {
                    aNPC_set_schedule(npc, play);
                }
                break;
            default:
                if (aNPC_check_chg_schedule(npc, 1) == TRUE) {
                    aNPC_set_schedule(npc, play);
                }
                break;
        }
    }
}

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/actors/ovl_Npc/ac_npc/func_8097EA90_jp.s")

void aNPC_field_schedule_proc(Npc* npc, Game_Play* play, s32 type) {
    D_80983630_jp[type](npc, play);
}

void aNPC_in_house_schedule_think_init(Npc* npc, Game_Play* play) {
    aNPC_think_init_proc(npc, play, D_80983638_jp[npc->scheduleStep]);
}

void aNPC_in_house_schedule_main_proc(Npc* npc, Game_Play* play) {
    aNPC_think_main_proc(npc, play);
    if (npc->thinkEnd == TRUE) {
        u8 step;
        switch (npc->scheduleStep) {
            case 0:
                if (npc->pitfallFlag == TRUE) {
                    step = 1;
                } else {
                    step = 2;
                }
                break;
            case 1:
                step = 0;
                break;
            default:
                step = npc->scheduleStep + 1;
                break;
        }
        npc->scheduleStep = step;
        aNPC_in_house_schedule_think_init(npc, play);
    } else if (npc->scheduleType != npc->schedule->currentType && npc->talkCondition == 0) {
        switch (npc->scheduleStep) {
            case 0:
            case 3:
                aNPC_set_schedule(npc, play);
                break;
        }
    }
}

void aNPC_in_house_schedule_init_proc(Npc* npc, Game_Play* play) {
    u8 hide = FALSE;
    u8 step = 0;
    if (npc->npcInfo.animal->isHome == TRUE) {
        step = 3;
        hide = TRUE;
        npc->actor.world.pos.x = npc->npcInfo.list->homePosition.x + 20.0f;
        npc->actor.world.pos.z = npc->npcInfo.list->homePosition.z + 20.0f;
    } else if (npc->entranceFlag == 2) {
        step = 2;
    }
    aNPC_set_hide_flg(npc, hide);
    npc->scheduleStep = step;
    aNPC_in_house_schedule_think_init(npc, play);
}

void aNPC_in_house_schedule_proc(Npc* npc, Game_Play* play, s32 type) {
    D_80983648_jp[type](npc, play);
}

void aNPC_sleep_schedule_think_init(Npc* npc, Game_Play* play, u8 step) {
    npc->scheduleStep = step;
    aNPC_think_init_proc(npc, play, D_80983650_jp[step]);
}

void func_8097ED30_jp(Npc* npc, Game_Play* play) {
    aNPC_set_feel_info(npc, 0, 0);
    npc->demoFlags = 0;
    npc->umbrellaDisabled = FALSE;
    aNPC_set_schedule(npc, play);
}

void aNPC_sleep_schedule_main_proc(Npc* npc, Game_Play* play) {
    aNPC_think_main_proc(npc, play);
    if (npc->thinkEnd == TRUE) {
        u8 step;
        switch (npc->scheduleStep) {
            case 0:
                step = 1;
                break;
            default:
                step = 0;
                aNPC_think_sleep_set_force_schedule(npc);
                break;
        }
        aNPC_sleep_schedule_think_init(npc, play, step);
    } else {
        switch (npc->schedule->currentType) {
            case 0:
                func_8097ED30_jp(npc, play);
                break;
            case 1:
                if (aNPC_check_home_block(npc) == TRUE) {
                    func_8097ED30_jp(npc, play);
                }
                break;
        }
    }
}

void aNPC_sleep_schedule_init_proc(Npc* npc, Game_Play* play) {
    aNPC_set_hide_flg(npc, npc->npcInfo.animal->isHome);
    npc->umbrellaDisabled = npc->npcInfo.animal->isHome;
    npc->palActorIgnoreTimer = -1;
    npc->scheduleStep = 0;
    aNPC_sleep_schedule_think_init(npc, play, 0);
}

void aNPC_sleep_schedule_proc(Npc* npc, Game_Play* play, s32 type) {
    D_80983660_jp[type](npc, play);
}

void aNPC_stand_schedule_main_proc(Npc* npc, Game_Play* play) {
    if (!func_8097D110_jp(npc, play) && npc->actionStep == 0xFF) {
        if (npc->actionIndex == 0) {
            aNPC_think_main_proc(npc, play);
        } else {
            aNPC_think_init_proc(npc, play, 0);
        }
        npc->demoFlags = 0x37;
    }
}

void aNPC_stand_schedule_init_proc(Npc* npc, Game_Play* play) {
    func_8097E8A0_jp(npc, FALSE);
    aNPC_think_init_proc(npc, play, 0);
    npc->demoFlags = 0x37;
}

void aNPC_stand_schedule_proc(Npc* npc, Game_Play* play, s32 type) {
    D_80983668_jp[type](npc, play);
}

void aNPC_wander_schedule_main_proc(Npc* npc, Game_Play* play) {
    aNPC_think_main_proc(npc, play);
    if (npc->thinkEnd == TRUE) {
        aNPC_think_init_proc(npc, play, 6);
    }
}

void aNPC_wander_schedule_init_proc(Npc* npc, Game_Play* play) {
    func_8097E8A0_jp(npc, FALSE);
    aNPC_think_init_proc(npc, play, 1);
}

void aNPC_wander_schedule_proc(Npc* npc, Game_Play* play, s32 type) {
    D_80983670_jp[type](npc, play);
}

#define aNPC_special_schedule_proc func_8097F060_jp
void aNPC_special_schedule_proc(Npc* npc, Game_Play* play, s32 type) {
    npc->specialScheduleProc(npc, play, type);
}

void aNPC_schedule_init_proc(Npc* npc, Game_Play* play) {
    u8 idx = npc->scheduleType;
    D_80983678_jp[idx](npc, play, 0);
}

void func_8097F0BC_jp(Npc* npc, Game_Play* play, u8 type) {
    npc->scheduleType = type;
    aNPC_schedule_init_proc(npc, play);
}

void aNPC_set_schedule(Npc* npc, Game_Play* play) {
    NpsSchedule* schedule = npc->schedule;
    func_8097F0BC_jp(npc, play, schedule->currentType);
}

void aNPC_schedule_proc(Actor* actor, Game_Play* play) {
    Npc* npc = (Npc*)actor;
    if (npc->scheduleType != 0xFF) {
        D_80983678_jp[npc->scheduleType](npc, play, 1);
    }
}

void aNPC_first_set_schedule(Npc* npc) {
    NpsSchedule* schedule = mNPS_get_schedule_area(&npc->npcInfo.animal->id);
    if (schedule == NULL || (common_data.unk_10001 == 0 && common_data.save.sceneNo != 7)) {
        schedule = &npc->localSchedule;
        schedule->currentType = 4;
        npc->scheduleType = 4;
    } else {
        npc->scheduleType = schedule->currentType;
    }
    npc->schedule = schedule;
}

void aNPC_actor_init_common_proc(Npc* npc, Game_Play* play) {
    npc->actor.update = npc->moveProc;
    npc->actor.draw = npc->drawProc;
    if (npc->scheduleType != 0xFF) {
        aNPC_set_schedule(npc, play);
        aNPC_action_proc(&npc->actor, play);
    }
    npc->mainMorphCounter = 0.0f;
    npc->subMorphCounter = 0.0f;
    npc->blendMorphCounter = 0.0f;
    func_80974FD8_jp((NpcAnimActorView*)&npc->actor, play);
}

void aNPC_actor_init_for_normal(Npc* npc, Game_Play* play) {
    Actor* control = D_80981970_jp;
    Animal_c* animal = npc->npcInfo.animal;
    npc->clothBankIndex = func_80973B8C_jp((NpcClothLoadEntry*)(control + 1), animal->cloth);
    aNPC_actor_init_common_proc(npc, play);
}

void aNPC_actor_init_for_special(Npc* npc, Game_Play* play) {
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
            Actor* control = D_80981970_jp;
            npc->clothBankIndex = func_80973B8C_jp((NpcClothLoadEntry*)(control + 1), cloth);
        }
    }
    aNPC_set_request_act(npc, 1, 0, 0, D_80981940_jp);
    aNPC_actor_init_common_proc(npc, play);
}

extern void aNPC_actor_init_for_normal(Npc*, Game_Play*);
extern void aNPC_actor_init_for_special(Npc*, Game_Play*);
void func_8097F358_jp(Npc* npc, Game_Play* play) {
    switch ((npc->actor.fgName & 0xF000) >> 12) {
        case 0xE:
            aNPC_actor_init_for_normal(npc, play);
            break;
        case 0xD:
            aNPC_actor_init_for_special(npc, play);
            break;
    }
}

/* Native version stores the pointer but does not return the GC success flag. */
void aNPC_setP_friendship(Npc* npc) {
    Animal_c* animal = npc->npcInfo.animal;
    s32 index;
    s8* friendship = NULL;
    index = mNpc_GetAnimalMemoryIdx(&common_data.privateInfo->playerId, animal->memories, ANIMAL_MEMORY_NUM);
    if (index != -1) {
        friendship = &animal->memories[index].friendship;
    }
    npc->friendship = friendship;
}

void func_8097F418_jp(Npc* npc) {
    u8 flag = FALSE;
    if (npc->npcInfo.animal->isHome == FALSE && common_data.weather == 1) {
        flag = TRUE;
    }
    npc->requestUmbFlag = flag;
}

void aNPC_set_start_pos(Npc* npc) {
    Animal_c* animal = npc->npcInfo.animal;
    mNpcW_GetAppearStatusWay(&npc->appearFlag, &npc->appearRotation, animal);
}

void aNPC_actor_schedule(Npc* npc, int type) {
    NpsSchedule* schedule = &npc->localSchedule;
    switch (type) {
        case 1:
            aNPC_first_set_schedule(npc);
            break;
        case 2:
            schedule->currentType = 3;
            npc->schedule = schedule;
            npc->scheduleType = 3;
            break;
        case 3:
            schedule->currentType = 4;
            npc->schedule = schedule;
            npc->scheduleType = 4;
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

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/actors/ovl_Npc/ac_npc/func_8097F520_jp.s")

typedef struct NpcEventView {
    Actor actor;
    NpcActorInfo npcInfo;
    NpsSchedule* schedule;
    NpcEvent* event;
} NpcEventView;

typedef char NpcEventOffsetCheck[(offsetof(NpcEventView, event) == 0x180) ? 1 : -1];

void aNPC_actor_dt(Actor* actor, Game_Play* play) {
    NpcControl* ctrl = (NpcControl*)D_80981970_jp;
    Npc* npc = (Npc*)actor;
    Actor* palActor = npc->palActor;
    extern void aNPC_reset_out_of_door_flg(NpcControl*, Actor*);
    extern void aNPC_reset_umb_open_flg(NpcControl*, Actor*);

    aNPC_reset_out_of_door_flg(ctrl, actor);
    aNPC_reset_umb_open_flg(ctrl, actor);
    if (common_data.clip.unk_090 != NULL) {
        common_data.clip.unk_090->effect_kill_all_proc(actor->fgName);
    }
    if (npc->rightHandActor != NULL) {
        Actor_delete(npc->rightHandActor);
        npc->rightHandActor = NULL;
    }
    if (palActor != NULL && palActor->part == ACTOR_PART_NPC) {
        ((Npc*)palActor)->palActor = NULL;
    }
    if (actor->ct == NULL) {
        func_809742A0_jp((NpcAnimationBanksView*)ctrl, (NpcAnimationSlotsView*)actor);
        cKF_SkeletonInfo_R_dt(&((NpcShadowView*)actor)->skeleton);
        cKF_SkeletonInfo_R_dt(&((NpcShadowView*)actor)->subSkeleton0);
        cKF_SkeletonInfo_R_dt(&((NpcShadowView*)actor)->subSkeleton1);
        ClObjPipe_dt(play, &npc->collider);
    }
    if (((NpcEventView*)actor)->event != NULL) {
        mNpc_UnRegistEventNpc(actor->fgName);
    }
}

void aNPC_actor_save_for_normal(Actor* actor) {
    Npc* npc = (Npc*)actor;
    Animal_c* animal = npc->npcInfo.animal;

    if (npc->actionIndex == 7) {
        int home_ux = animal->homeInfo.blockX * 16 + animal->homeInfo.utX;
        int home_uz = animal->homeInfo.blockZ * 16 + animal->homeInfo.utZ;
        if (npc->utX == home_ux && npc->utZ == home_uz) {
            aNPC_setup_stay_my_house(npc);
        }
    }
    func_80973E6C_jp(actor);
    animal->cloth = npc->requestedCloth;
    if (npc->feelTimer == 0) {
        animal->mood = 0;
        animal->moodTime = 0;
    } else {
        int feel_time;
        if (animal->mood == 4) {
            goto reset_mood;
        }
        if (animal->mood == 5) {
            mFI_SetFG_common(0, actor->world.pos, TRUE);
        reset_mood:
            animal->mood = 0;
            feel_time = 0;
        } else {
            feel_time = npc->feelTimer / 1800;
        }
        animal->moodTime = feel_time;
    }
}



void aNPC_actor_save_for_special(NpcEventView* npc) {
    NpcEvent* event = npc->event;
    if (event != NULL && ((event->npcId & 0xF000) >> 12) != 0xE && event->clothId != 0) {
        func_80973E6C_jp(&npc->actor);
    }
}

void aNPC_actor_save(Actor* actor, Game_Play* play) {
    Npc* npc = (Npc*)actor;
    if (mEv_CheckTitleDemo() <= 0) {
        if (((actor->fgName & 0xF000) >> 12) == 0xE) {
            aNPC_actor_save_for_normal(actor);
        } else {
            aNPC_actor_save_for_special((NpcEventView*)actor);
        }
        if (npc->moveTimer >= 9000 && npc->npcInfo.list != NULL) {
            xyz_t_move(&actor->world.pos, &npc->npcInfo.list->position);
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

void func_8097FD50_jp(void) {
    func_809740AC_jp();
    func_80974734_jp();
}

void func_8097FD78_jp(u8 type, Actor* target, xyz_t* pos) {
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

NpcRecordView* func_8097FDBC_jp(NpcRecordView* record, s32 count) {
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

void func_8097FDF0_jp(NpcRecordView* records, s32 count, s16 objectId, u32 limit) {
    NpcRecordView* record;

    if (objectId != 0) {
        record = func_8097FDBC_jp(records, count);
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
    u8 unk_000[0x900];
    s32 primaryStart;
    s32 primaryCount;
    s32 secondaryStart;
    s32 secondaryCount;
} NpcRecordBankView;

void func_8097FE80_jp(NpcRecordView* records, s16 primaryObject, s16 secondaryObject) {
    NpcRecordBankView* bank = (NpcRecordBankView*)D_80981970_jp;

    func_8097FDF0_jp((NpcRecordView*)((u8*)records + (u32)bank->primaryStart * sizeof(NpcRecordView)), bank->primaryCount, primaryObject, 0x2800);
    func_8097FDF0_jp((NpcRecordView*)((u8*)records + (u32)bank->secondaryStart * sizeof(NpcRecordView)), bank->secondaryCount, secondaryObject, 0x1620);
}

void func_8097FF14_jp(NpcRecordView* records, s32 index, s16 objectId) {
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

void func_8097FF14_jp(NpcRecordView*, s32, s16);

void func_8097FF78_jp(NpcRecordView* records, NpcRecordOwner* owner) {
    func_8097FF14_jp(records, owner->primaryIndex, owner->primaryObject);
    owner->primaryIndex = -1;
    func_8097FF14_jp(records, owner->secondaryIndex, owner->secondaryObject);
    owner->secondaryIndex = -1;
}

s32 func_8097FFD0_jp(NpcRecordView* records, NpcRecordOwner* owner) {
    s32 ret = TRUE;
    ret &= records[owner->primaryIndex].active > 0;
    ret &= records[owner->secondaryIndex].active > 0;
    return ret;
}

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/actors/ovl_Npc/ac_npc/func_80980014_jp.s")

s32 aNPC_check_dma_cloth_data(int idx) {
    int ret = FALSE;
    if (idx >= 0 && idx < ANIMAL_NUM_MAX) {
        Animal_c* animal = &common_data.save.animals[idx];
        if (!func_80973F50_jp(animal->cloth)) {
            func_80973EAC_jp(animal->cloth);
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
                if (!func_80973F50_jp(cloth)) {
                    func_80973EAC_jp(cloth);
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

s32 aNPC_setupActor_proc(Game_Play* play, u16 name, s8 idx, int mvlist_no, s16 arg, int bx, int bz,
                         int ux, int uz) {
    extern s16 D_80983690_jp[];
    extern f32 D_FLT_8098376C_jp[];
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
            profile = D_80983690_jp[name - 0xD000];
            break;
        case 0xE:
            break;
    }

    {
        f32 x;
        f32 z;
        mFI_BkNum2WposXZ(&x, &z, bx, bz);
        pos.x = x + D_FLT_8098376C_jp[ux];
        pos.z = z + D_FLT_8098376C_jp[uz];
        pos.y = mCoBG_GetBgY_OnlyCenter_FromWpos(pos, 0.0f);
    }
    return aNPC_setupActor_sub(play, idx, name, profile, &pos, mvlist_no, arg);
}

s32 func_80980510_jp(NpcOverlaySlot* slot, s32 max) {
    s32 i;

    for (i = 0; i < max; i++) {
        if (!slot->used) {
            return i;
        }
        slot++;
    }
    return -1;
}

void aNPC_get_overlay_area_proc_sub(ActorOverlay* overlay, size_t size, size_t maxSize, NpcOverlaySlot* slot, int count, u16 name) {
    int idx = func_80980510_jp(slot, count);
    if (idx != -1) {
        overlay->loadedRamAddr = slot[idx].buffer;
        slot[idx].used = TRUE;
    } else {
        overlay->loadedRamAddr = NULL;
    }
}

void aNPC_get_overlay_area_proc(ActorOverlay* overlay, const u8* name_p, size_t size, u16 name) {
    switch ((name & 0xF000) >> 12) {
        case 0xE:
            aNPC_get_overlay_area_proc_sub(overlay, size, 0x800, common_data.clip.unk_040->keepNOverlay, 1, name);
            break;
        case 0xD: {
            NpcEvent* event = mNpc_GetSameEventNpc(name);
            if (event != NULL) {
                aNPC_get_overlay_area_proc_sub(overlay, size, 0x2000, common_data.clip.unk_040->keepEOverlay, 2, name);
            } else {
                switch (name) {
                    case 0xD007:
                    case 0xD00D:
                    case 0xD00E:
                    case 0xD011:
                    case 0xD064:
                    case 0xD067:
                    case 0xD06B:
                        aNPC_get_overlay_area_proc_sub(overlay, size, 0x2800, common_data.clip.unk_040->keepKOverlay, 2, name);
                        break;
                    default:
                        aNPC_get_overlay_area_proc_sub(overlay, size, 0x2000, common_data.clip.unk_040->keepSOverlay, 1, name);
                        break;
                }
            }
        } break;
    }
}

void aNPC_free_overlay_area_proc(ActorOverlay* overlay) {
    NpcOverlaySlot* slot = common_data.clip.unk_040->keepNOverlay;
    int i;
    for (i = 0; i < 1; i++) {
        if (slot->buffer == overlay->loadedRamAddr) {
            slot->used = FALSE;
            overlay->loadedRamAddr = NULL;
            return;
        }
        slot++;
    }
    slot = common_data.clip.unk_040->keepSOverlay;
    for (i = 0; i < 1; i++) {
        if (slot->buffer == overlay->loadedRamAddr) {
            slot->used = FALSE;
            overlay->loadedRamAddr = NULL;
            return;
        }
        slot++;
    }
    slot = common_data.clip.unk_040->keepKOverlay;
    for (i = 0; i < 2; i++) {
        if (slot->buffer == overlay->loadedRamAddr) {
            slot->used = FALSE;
            overlay->loadedRamAddr = NULL;
            return;
        }
        slot++;
    }
    slot = common_data.clip.unk_040->keepEOverlay;
    for (i = 0; i < 2; i++) {
        if (slot->buffer == overlay->loadedRamAddr) {
            slot->used = FALSE;
            overlay->loadedRamAddr = NULL;
            return;
        }
        slot++;
    }
}

Actor* aNPC_get_actor_area_proc(size_t size, const u8* name, int line) {
    Npc** actor = common_data.clip.unk_040->keepActors;
    int* used = common_data.clip.unk_040->keepActorUsed;
    int i;
    if (size > 0x960) {
        return NULL;
    }
    for (i = 0; i < 9; i++) {
        if (*actor != NULL && *used == FALSE) {
            *used = TRUE;
            return (Actor*)*actor;
        }
        actor++;
        used++;
    }
    return NULL;
}

void aNPC_free_actor_area_proc(Actor* actor) {
    Npc** keep = common_data.clip.unk_040->keepActors;
    int* used = common_data.clip.unk_040->keepActorUsed;
    int i;
    for (i = 0; i < 9; i++) {
        if (*keep == (Npc*)actor) {
            *used = FALSE;
            return;
        }
        keep++;
        used++;
    }
}

void aNPC_dma_draw_data_proc(u8* dst, u16 name) {
    extern s32 func_80980014_jp(u16);
    extern u8 D_E05000[];
    s32 idx = func_80980014_jp(name);
    u8 data[0x64];
    RomOffset offset = (RomOffset)D_E05000 + idx * 0x64 + 8;

    DmaMgr_RequestSyncDebug(data, offset,
                            sizeof(data), "../ac_npc_ctrl.c_inc", 1142);
    mem_copy(dst, data, sizeof(data));
}

s32 func_80980A78_jp(ObjectExchangeBank* bank, s32 count, s32 size) {
    s32 i;
    for (i = 0; i < count; i++) {
        if (mSc_secure_exchange_keep_bank(bank, 0, size) == 0) {
            break;
        }
    }
    return i;
}

void aNPC_keep_actor_class(void) {
    extern u8 B_80983BA8_jp[9][0x968];
    Npc** actor = common_data.clip.unk_040->keepActors;
    int* used = common_data.clip.unk_040->keepActorUsed;
    int i;
    for (i = 0; i < 9; i++) {
        *actor = (Npc*)ALIGN16((u32)B_80983BA8_jp[i]);
        *used = FALSE;
        actor++;
        used++;
    }
}

void func_80980BA4_jp(void) {
    Npc** actor = common_data.clip.unk_040->keepActors;
    s32 i;

    for (i = 0; i < 9; i++) {
        if (*actor != NULL) {
            *actor = NULL;
        }
        actor++;
    }
}

extern u8 B_80989050_jp[1][0x808];

void aNPC_keep_n_overlay_area(NpcOverlaySlot* slot) {
    int i;
    for (i = 0; i < 1; i++) {
        slot->buffer = B_80989050_jp[i];
        slot->used = FALSE;
        slot++;
    }
}

extern u8 B_80989858_jp[1][0x2008];

void aNPC_keep_s_overlay_area(NpcOverlaySlot* slot) {
    int i;
    for (i = 0; i < 1; i++) {
        slot->buffer = B_80989858_jp[i];
        slot->used = FALSE;
        slot++;
    }
}

extern u8 B_8098B860_jp[2][0x2808];

void aNPC_keep_k_overlay_area(NpcOverlaySlot* slot) {
    int i;
    for (i = 0; i < 2; i++) {
        slot->buffer = B_8098B860_jp[i];
        slot->used = FALSE;
        slot++;
    }
}

extern u8 B_80990870_jp[2][0x2008];

void aNPC_keep_e_overlay_area(NpcOverlaySlot* slot) {
    int i;
    for (i = 0; i < 2; i++) {
        slot->buffer = B_80990870_jp[i];
        slot->used = FALSE;
        slot++;
    }
}

void func_80980CDC_jp(NpcOverlaySlot* slot, s32 count);

void func_80980CDC_jp(NpcOverlaySlot* slot, s32 count) {
    while (count != 0) {
        if (slot->buffer != NULL) {
            slot->buffer = NULL;
        }
        slot++;
        count--;
    }
}

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/actors/ovl_Npc/ac_npc/func_8053a354.s")

void func_8053a6fc(UNUSED Actor* thisx, UNUSED Game_Play* game_play) {
    if (common_data.clip.unk_040 != NULL) {
        func_80980BA4_jp();
        func_80980CDC_jp(common_data.clip.unk_040->keepNOverlay, 1);
        func_80980CDC_jp(common_data.clip.unk_040->keepSOverlay, 1);
        func_80980CDC_jp(common_data.clip.unk_040->keepKOverlay, 2);
        func_80980CDC_jp(common_data.clip.unk_040->keepEOverlay, 2);
        common_data.clip.unk_040 = NULL;
    }
}

/* Assign the nearest visible NPC in each native sex category. */
void func_809810A0_jp(Game_Play* play) {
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


s32 aNPC_check_cond_to_greeting(Npc* npc) {
    int ret = TRUE;
    if (npc->actor.ct != NULL || npc->palActor != NULL || npc->palActorIgnoreTimer != 0 || npc->hideFlag == TRUE) {
        ret = FALSE;
    } else {
        switch (func_80974184_jp(npc)) {
            case 2:
            case 3:
            case 4:
                ret = FALSE;
                break;
        }
    }
    return ret;
}

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/actors/ovl_Npc/ac_npc/func_80981270_jp.s")

void func_8098146C_jp(void) {
    NpcAttention* attention = &common_data.clip.unk_040->attention;
    NpcAttention* request = &common_data.clip.unk_040->attentionRequest;

    if (request->type != 0) {
        mem_copy((u8*)attention, (u8*)request, sizeof(NpcAttention));
    } else {
        bzero(attention, sizeof(NpcAttention));
    }
    request->type = 0;
}

void func_809814CC_jp(NpcControl* ctrl) {
    ctrl->doorExitActor = NULL;
    ctrl->doorExitTimer = 30 + RANDOM(3) * 30;
}

void aNPC_reset_out_of_door_flg(NpcControl* ctrl, Actor* actor) {
    if (ctrl->doorExitActor == actor) {
        func_809814CC_jp(ctrl);
    }
}

void func_8098154C_jp(NpcControl* ctrl) {
    ctrl->umbrellaOpenActor = NULL;
    ctrl->umbrellaOpenTimer = 15 + RANDOM(15);
}

void aNPC_reset_umb_open_flg(NpcControl* ctrl, Actor* actor) {
    if (ctrl->umbrellaOpenActor == actor) {
        func_8098154C_jp(ctrl);
    }
}

/* GameCube aNPC_actor_move_c; native reset-count spawn branch retained. */
#define aNPC_actor_move_c func_8053aab0
void aNPC_actor_move_c(Actor* thisx, Game_Play* game_play) {
    extern void func_80981270_jp(Game_Play*);
    extern void func_800B21D0_jp(s32);
    extern s32 func_8008B318_jp(void);
    extern u16 D_809837AA_jp[];
    NpcControl* ctrl = (NpcControl*)thisx;

    func_80973728_jp(thisx);
    func_809810A0_jp(game_play);

    if (mEv_CheckTitleDemo() <= 0) {
        func_80981270_jp(game_play);
    }

    func_8098146C_jp();

    if (common_data.unk_10A68 == 1) {
        if (ctrl->unk_938[0] == 0) {
            PrivateInfo* priv = common_data.privateInfo;
            s32 count = priv->resetCount;

            if (count > 0) {
                if (count >= 5) {
                    count = ((count - 5) & 1) + 3;
                    priv->resetCount = count;
                }

                {
                    u16 name = D_809837AA_jp[count];
                    if (aNPC_setupActor_proc(
                            game_play, name, -1, -1, -1, 3, 2, 0, 0) == TRUE) {
                        func_800B21D0_jp(1);
                        ctrl->unk_938[0] = TRUE;
                    }
                }
            }
        }
    } else {
        ctrl->unk_938[0] = FALSE;
    }

    if ((func_8008B318_jp() == TRUE) != FALSE) {
        func_809814CC_jp(ctrl);
        func_8098154C_jp(ctrl);
    }

    if (ctrl->doorExitTimer > 0 &&
        ctrl->doorExitTimer < 90) {
        ctrl->doorExitTimer--;
    } else {
        func_809814CC_jp(ctrl);
    }

    if (ctrl->umbrellaOpenTimer > 0 &&
        ctrl->umbrellaOpenTimer < 30) {
        ctrl->umbrellaOpenTimer--;
    } else {
        func_8098154C_jp(ctrl);
    }
}


void aNPC_set_talk_area_info(Game_Play* play) {
    NpcControl* ctrl = (NpcControl*)D_80981970_jp;
    Actor* player = (Actor*)get_player_actor_withoutCheck(play);
    if (ctrl != NULL && player != NULL) {
        NpcTalkArea* area = &ctrl->talkArea;
        if (area->frame != play->unk_1EA0) {
            Actor* talkActor = mDemo_Get_talk_actor();
            if (talkActor != NULL && talkActor->part == ACTOR_PART_NPC) {
                f32 dx;
                f32 dz;
                area->frame = play->unk_1EA0;
                area->talkActor = talkActor;
                dx = talkActor->world.pos.x - player->world.pos.x;
                dz = talkActor->world.pos.z - player->world.pos.z;
                area->radiusSquared = (dx * dx + dz * dz) * 0.25f + 3600.0f;
                area->center.x = (player->world.pos.x + talkActor->world.pos.x) * 0.5f;
                area->center.z = (player->world.pos.z + talkActor->world.pos.z) * 0.5f;
            }
        }
    }
}

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/actors/ovl_Npc/ac_npc/func_80981838_jp.s")
