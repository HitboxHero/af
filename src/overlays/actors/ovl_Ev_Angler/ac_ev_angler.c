#include "m_item_name.h"
#include "ac_ev_angler.h"
#include "overlays/actors/ovl_Turi/ac_turi.h"
#include "m_lib.h"
#include "m_actor_dlftbls.h"
#include "m_object.h"
#include "m_common_data.h"
#include "m_event.h"
#include "overlays/gamestates/ovl_play/m_play.h"

typedef struct AnglerSaveRecord {
    s32 size;
    PersonalID_c playerId;
    s16 pos_x, pos_z;
    u8 talk_flags;
} AnglerSaveRecord;

AnglerSaveRecord* func_809D5978_jp(void);

void aEANG_actor_ct(Actor* thisx, Game_Play* game_play);
void aEANG_actor_dt(Actor* thisx, Game_Play* game_play);
void aEANG_actor_init(Actor* thisx, Game_Play* game_play);
void aEANG_actor_save(Actor* thisx, Game_Play* game_play);

#include "m_demo.h"
#include "m_event.h"
#include "m_msg_main.h"
#include "m_choice_main.h"
#include "m_submenu.h"
#include "m_player_lib.h"
#include "m_string.h"
#include "6E3240.h"
#include "unknown_structs.h"
#include "libc64/qrand.h"

extern void func_8007D42C_jp(void);
extern void func_800814B8_jp(s32, Actor*);
extern s32 func_8009D274_jp(MessageWindow*);
extern void func_8009D4F0_jp(MessageWindow*), func_8009D620_jp(MessageWindow*), func_8009E9E8_jp(MessageWindow*), func_8009E9F8_jp(MessageWindow*);
extern struct_809AEFA4 D_809D6A34_jp;
extern Ev_AnglerActionFunc D_809D6A50_jp[], D_809D6A78_jp[];
extern u8* func_800808E0_jp(s32,s32);
extern void func_809D5A58_jp(Actor*);
extern s32 func_8009DBB0_jp(MessageWindow*);
#define FISH_CLIP (common_data.clip.anglerFishClip)
void aEANG_actor_ct(Actor* thisx, Game_Play* game_play);
void aEANG_actor_dt(Actor* thisx, Game_Play* game_play);
s32 func_809D5928_jp(void);
u8* func_809D59E8_jp(void);
void func_809D5B80_jp(Actor* thisx);
s32 func_809D5C28_jp(void);
void func_809D5C7C_jp(void);
s32 func_809D5DB4_jp(u16 item);
u16 func_809D5E14_jp(void);
s32 func_809D5E9C_jp(u16 item);
s32 func_809D5F1C_jp(u16 item);
void func_809D60EC_jp(Ev_Angler* actor, Game_Play* game_play);
void func_809D616C_jp(Ev_Angler* actor, Game_Play* game_play);
typedef struct AnglerHandover {u8 pad[0x10]; Actor* master_actor;} AnglerHandover;
#define HANDOVER (*(AnglerHandover**)&common_data.clip.unk_084[4])
void func_809D6200_jp(Ev_Angler* actor, Game_Play* game_play);
void func_809D6298_jp(Ev_Angler* actor, Game_Play* game_play);
void func_809D6374_jp(Ev_Angler* actor, Game_Play* game_play);
void func_809D63C4_jp(Ev_Angler* actor, Game_Play* game_play);
void func_809D6588_jp(Ev_Angler* actor, Game_Play* game_play);
void func_809D65E4_jp(Ev_Angler* actor, Game_Play* game_play);
void func_809D6614_jp(Ev_Angler* actor, Game_Play* game_play);
void func_809D6658_jp(Ev_Angler* actor, Game_Play* game_play);
void func_809D6694_jp(Ev_Angler* actor, Game_Play* game_play);
void func_809D6760_jp(Ev_Angler* actor, Game_Play* game_play, s32 idx);
void func_809D6790_jp(Ev_Angler* actor, Game_Play* game_play, s32 idx);
void func_809D67C0_jp(Actor* thisx);
void func_809D6814_jp(Actor* thisx, Game_Play* game_play);
s32 func_809D6848_jp(Ev_Angler* actor, Game_Play* game_play);
void func_809D69B8_jp(Actor* thisx, Game_Play* game_play);
void func_809D69E4_jp(Actor* thisx, Game_Play* game_play);

#if 0
ActorProfile Ev_Angler_Profile = {
    /* */ ACTOR_EV_ANGLER,
    /* */ ACTOR_PART_NPC,
    /* */ 0,
    /* */ 0xD01D,
    /* */ GAMEPLAY_KEEP,
    /* */ sizeof(Ev_Angler),
    /* */ aEANG_actor_ct,
    /* */ aEANG_actor_dt,
    /* */ aEANG_actor_init,
    /* */ (void*)none_proc1,
    /* */ aEANG_actor_save,
};
#endif

void aEANG_actor_ct(Actor* thisx, Game_Play* game_play) {
    Ev_Angler* actor = (Ev_Angler*)thisx;
    if (common_data.clip.unk_040->unk_BC(thisx, game_play) == 1) {
        common_data.clip.unk_040->unk_C0(thisx, game_play, &D_809D6A34_jp);
        actor->setup_action = func_809D6790_jp;
        func_809D5A58_jp(thisx);
        common_data.clip.unk_040->unk_10C(thisx, thisx->world.pos.x, thisx->world.pos.z + 10.0f);
        thisx->colStatus.mass = 254;
    }
}

void aEANG_actor_save(Actor* thisx, Game_Play* game_play) {
    common_data.clip.unk_040->unk_C8(thisx, game_play);
}

void aEANG_actor_dt(Actor* thisx, Game_Play* game_play) {
    common_data.clip.unk_040->unk_C4(thisx, game_play);
    func_8007D42C_jp();
    func_809D5B80_jp(thisx);
}

void aEANG_actor_init(Actor* thisx, Game_Play* game_play) {
    common_data.clip.unk_040->unk_CC(thisx, game_play);
}

s32 func_809D5928_jp(void) {
    lbRTC_time_c now = common_data.time.rtcTime;
    if (now.hour < 6 || now.hour >= 18) return 1;
    return 0;
}

AnglerSaveRecord* func_809D5978_jp(void) {
    lbRTC_time_c now = common_data.time.rtcTime;
    AnglerSaveRecord* record;

    if (now.month == lbRTC_JUNE) {
        record = (AnglerSaveRecord*)mEv_get_save_area(20, 0);
    } else {
        record = (AnglerSaveRecord*)mEv_get_save_area(2, 0);
    }
    return record;
}

u8* func_809D59E8_jp(void) {
    lbRTC_time_c now = common_data.time.rtcTime;
    u8* record;
    if (now.month == lbRTC_JUNE) record = func_800808E0_jp(20, 13);
    else record = func_800808E0_jp(2, 13);
    return record;
}

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/actors/ovl_Ev_Angler/ac_ev_angler/func_809D5A58_jp.s")

void func_809D5B80_jp(Actor* thisx) {
    lbRTC_time_c now = common_data.time.rtcTime;
    AnglerSaveRecord* record = func_809D5978_jp();
    if (now.month == lbRTC_JUNE) func_800814B8_jp(20, thisx);
    else func_800814B8_jp(2, thisx);
    record->pos_x = (s16)thisx->world.pos.x;
    record->pos_z = (s16)thisx->world.pos.z;
}

s32 func_809D5C28_jp(void) {
    AnglerSaveRecord* record = func_809D5978_jp();
    u8* flag = func_809D59E8_jp();
    u8 player = common_data.playerNumber;

    if (player == 4) {
        return *flag;
    }

    return (u8)(1 << player) & record->talk_flags;
}

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/actors/ovl_Ev_Angler/ac_ev_angler/func_809D5C7C_jp.s")

PersonalID_c* func_809D5CD8_jp(void) {
    return &func_809D5978_jp()->playerId;
}

void func_809D5CFC_jp(PersonalID_c playerId) {
    AnglerSaveRecord* record = func_809D5978_jp();

    mPr_CopyPersonalID(&record->playerId, &playerId);
}

s32 func_809D5D38_jp(void) {
    return func_809D5978_jp()->size;
}

void func_809D5D5C_jp(s32 size) {
    func_809D5978_jp()->size = size;
}

s32 func_809D5D84_jp(void) {
    return mPr_CheckCmpPersonalID(&common_data.privateInfo->playerId, func_809D5CD8_jp());
}

s32 func_809D5DB4_jp(u16 item) {
    s32 cat = (item & 0xF00) >> 8;
    if (cat == 3) {
        switch (item) { case 0x2305: case 0x2306: case 0x2307: return 0; default: return 1; }
    } else if (cat == 2) return 3;
    return 2;
}

u16 func_809D5E14_jp(void) {
    u16 item;
    if (fqrand() > 0.5f) mSP_SelectRandomItem_New(NULL, &item, 1, NULL, 0, 2, 8);
    else mSP_SelectRandomItem_New(NULL, &item, 1, NULL, 0, 0, 8);
    return item;
}

s32 func_809D5E9C_jp(u16 item) {
    if (func_809D5D84_jp()) {
        switch (item) { case 0x2305: return 0x111F; case 0x2306: return 0x1120; case 0x2307: return 0x1121; }
    }
    return FISH_CLIP->getMessage(item) + 1;
}

s32 func_809D5F1C_jp(u16 item) {
    if (func_809D5D84_jp()) return 0x1122;
    return FISH_CLIP->getMessage(item) + 2;
}

/* Native fishing contest handover and record update. */
void func_809D5F68_jp(Ev_Angler* actor, Game_Play* game_play) {
    s32 order = mDemo_Get_OrderValue(4, 9);
    char itemName[10];
    if (order == 4) {
        MessageWindow* msg = mMsg_Get_base_window_p();
        mDemo_Set_OrderValue(4, 9, 0);
        FISH_CLIP->setTopName();
        if (func_809D5D38_jp() < actor->measured_size) {
            func_8009DBA4_jp(msg, func_809D5F1C_jp(actor->fish));
            func_809D5D5C_jp(actor->measured_size);
            func_809D5CFC_jp(common_data.privateInfo->playerId);
            actor->setup_action(actor, game_play, 7);
            actor->fish = func_809D5E14_jp();
            mPr_SetFreePossessionItem(common_data.privateInfo, actor->fish, 0);
            mIN_copy_name_str(itemName, actor->fish);
            mMsg_Set_item_str(msg, 0, itemName, 10);
        } else {
            func_8009DBA4_jp(msg, func_809D5E9C_jp(actor->fish));
            actor->setup_action(actor, game_play, 0);
        }
    }
}

void func_809D60EC_jp(Ev_Angler* actor, Game_Play* game_play) {
    if (mDemo_Get_OrderValue(4, 1) == 2) {
        mDemo_Set_OrderValue(5, 0, actor->fish);
        mDemo_Set_OrderValue(5, 1, 7);
        mDemo_Set_OrderValue(5, 2, 0);
        actor->setup_action(actor, game_play, 0);
    }
}

void func_809D616C_jp(Ev_Angler* actor, Game_Play* game_play) {
    MessageWindow* window = mMsg_Get_base_window_p();
    s32 msg = func_8009DBB0_jp(window);
    if (msg == 0x10F4 || msg == 0x1110) {
        if (HANDOVER->master_actor == NULL) {
            func_8009E9F8_jp(mMsg_Get_base_window_p());
            actor->setup_action(actor, game_play, 0);
        } else func_8009E9E8_jp(window);
    }
}

void func_809D6200_jp(Ev_Angler* actor, Game_Play* game_play) {
    s32 order = mDemo_Get_OrderValue(4, 9);

    if (order == 3) {
        s32 next_action = 0;

        mDemo_Set_OrderValue(4, 9, 0);
        switch (mChoice_Get_ChoseNum(mChoice_Get_base_window_p())) {
            case 0:
                mPr_SetPossessionItem(common_data.privateInfo,
                                      actor->pocket_idx, actor->fish, 0);
                next_action = 6;
                break;
        }

        actor->setup_action(actor, game_play, next_action);
    }
}


#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/actors/ovl_Ev_Angler/ac_ev_angler/func_809D6298_jp.s")

void func_809D6374_jp(Ev_Angler* actor, Game_Play* game_play) {
    if (func_8009D274_jp(mMsg_Get_base_window_p()) == 1) actor->setup_action(actor, game_play, 2);
}

void func_809D63C4_jp(Ev_Angler* actor, Game_Play* game_play) {
    if (!game_play->submenu.unk_DC) actor->setup_action(actor, game_play, 3);
}

extern void func_8009E9C0_jp(MessageWindow*);

/* GameCube role: aEANG_msg_win_open_wait. Native submenu stores one item and slot. */
void func_809D63F8_jp(Ev_Angler* actor, Game_Play* play) {
    MessageWindow* msg = mMsg_Get_base_window_p();
    if (mMsg_Check_not_series_main_wait(msg) == TRUE) {
        Submenu* submenu = &play->submenu;
        u16 item = submenu->unk_E0;
        s32 msgNo;
        s32 nextAction;
        actor->fish = item;
        actor->pocket_idx = submenu->unk_DF;
        func_8009E9C0_jp(msg);
        if (item != 0) {
            mDemo_Set_OrderValue(4, 1, 3);
            switch (func_809D5DB4_jp(item)) {
                case 0:
                    msgNo = FISH_CLIP->getMessage(item);
                    nextAction = 9;
                    break;
                case 1:
                    msgNo = FISH_CLIP->getMessage(item);
                    nextAction = 5;
                    break;
                case 3:
                    msgNo = 0x17E5;
                    nextAction = 6;
                    mPr_SetPossessionItem(common_data.privateInfo, actor->pocket_idx, actor->fish, 0);
                    break;
                default:
                    msgNo = 0x10F2;
                    nextAction = 5;
                    break;
            }
        } else {
            if (func_809D5D84_jp()) {
                msgNo = 0x111E;
            } else {
                msgNo = 0x10F0;
            }
            nextAction = 0;
            FISH_CLIP->setTopName();
        }
        func_8009DBA4_jp(msg, msgNo);
        actor->setup_action(actor, play, nextAction);
    }
}

void func_809D6588_jp(Ev_Angler* actor, Game_Play* game_play) {
    if (mDemo_Get_OrderValue(4, 9) == 2) {
        actor->setup_action(actor, game_play, 1);
        mDemo_Set_OrderValue(4, 9, 0);
    }
}

void func_809D65E4_jp(Ev_Angler* actor, Game_Play* game_play) {
    func_8009D4F0_jp(mMsg_Get_base_window_p());
}

void func_809D6614_jp(Ev_Angler* actor, Game_Play* game_play) {
    mSM_open_submenu_new2(&game_play->submenu, 1, 8, 0, 0, 2);
}

void func_809D6658_jp(Ev_Angler* actor, Game_Play* game_play) {
    MessageWindow* window = mMsg_Get_base_window_p();
    func_8009D620_jp(window);
    func_8009E9F8_jp(window);
}

#define aEANG_demo_measure_init func_809D6694_jp
void aEANG_demo_measure_init(Ev_Angler* actor, Game_Play* game_play) {
    s32 size;
    char str[10];
    s32 len;

    switch (actor->fish) {
        case 0x2307:
            size = FISH_CLIP->fishRandomSize(2);
            break;

        case 0x2306:
            size = FISH_CLIP->fishRandomSize(1);
            break;

        default:
            size = FISH_CLIP->fishRandomSize(0);
            break;
    }

    len = mString_Load_NumberStringAddUnitFromRom(str, size, 0x29E);
    mMsg_Set_free_str(mMsg_Get_base_window_p(), 2, str, len);
    actor->measured_size = size;
}

void func_809D6760_jp(Ev_Angler* actor, Game_Play* game_play, s32 idx) {
    D_809D6A50_jp[idx](actor, game_play);
}

void func_809D6790_jp(Ev_Angler* actor, Game_Play* game_play, s32 idx) {
    actor->action_proc = D_809D6A78_jp[idx];
    func_809D6760_jp(actor, game_play, idx);
}

void func_809D67C0_jp(Actor* thisx) {
    s32 msg;
    if (func_809D5928_jp()) msg = 0x10EE;
    else if (func_809D5C28_jp()) msg = 0x10EF;
    else msg = 0x10E8;
    mDemo_Set_msg_num(msg);
}

void func_809D6814_jp(Actor* thisx, Game_Play* game_play) {
    mDemo_Request(7, thisx, func_809D67C0_jp);
}

s32 func_809D6848_jp(Ev_Angler* self, Game_Play* game) {
    Ev_Angler* actor = self;
    Game_Play* game_play = game;

    s32 action;
    if (func_809D5928_jp()) action = 0;
    else if (func_809D5C28_jp()) action = 4;
    else { action = 0; func_809D5C7C_jp(); }
    actor->setup_action(actor, game_play, action);
    mDemo_Set_ListenAble();
    return 1;
}

#define aEANG_talk_end_chk func_809D68C4_jp
s32 aEANG_talk_end_chk(Actor* thisx, Game* game) {
    Ev_Angler* actor = (Ev_Angler*)thisx;
    Game_Play* game_play = (Game_Play*)game;
    s32 ret = FALSE;

    actor->action_proc(actor, game_play);

    if (!mDemo_Check(7, thisx)) {
        ret = TRUE;
        common_data.clip.unk_040->unk_10C(
            thisx,
            thisx->world.pos.x,
            thisx->world.pos.z + 10.0f);
    } else {
        u16 item = actor->hand_item;
        s16 animation = 5;

        if (item != 0 && HANDOVER->master_actor == thisx) {
            if (((item & 0xF000) >> 12) == 2 &&
                ((item & 0x0F00) >> 8) == 3) {
                if (actor->animation_id != 0x20) {
                    animation = 0x27;
                }
            } else {
                animation = 0x1E;
            }
        }

        actor->animation_request = animation;
    }

    return ret;
}

void func_809D69B8_jp(Actor* thisx, Game_Play* game_play) {
    common_data.clip.unk_040->unk_D0(thisx, game_play);
}

void func_809D69E4_jp(Actor* thisx, Game_Play* game_play) {
    common_data.clip.unk_040->unk_E4(thisx, game_play);
}
