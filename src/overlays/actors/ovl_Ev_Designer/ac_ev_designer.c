#include "ac_ev_designer.h"
#include "m_lib.h"
#include "m_actor_dlftbls.h"
#include "m_object.h"
#include "m_common_data.h"
#include "overlays/gamestates/ovl_play/m_play.h"

extern s32* D_809DC1F8_jp[];

void aEDSN_actor_ct(Actor* thisx, Game_Play* game_play);
void aEDSN_actor_dt(Actor* thisx, Game_Play* game_play);
void aEDSN_actor_init(Actor* thisx, Game_Play* game_play);
void aEDSN_actor_save(Actor* thisx, Game_Play* game_play);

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
extern struct_809AEFA4 D_809DC104_jp;
extern Ev_DesignerActionFunc D_809DC218_jp[], D_809DC2A0_jp[], D_809DC2A8_jp[];
extern s32 func_800B5678_jp(void);
extern void func_800B2244_jp(Actor*), func_800B2284_jp(void), func_800B55D0_jp(void);
extern void func_80081E48_jp(s32);
extern s32* func_800808E0_jp(s32,s32), *func_800807E0_jp(s32,s32);
extern void func_809DB860_jp(Actor*);
typedef struct DesignerThink { Ev_DesignerActionFunc action, init; ActorFunc talk; u8 talk_idx, next_think; } DesignerThink;
extern DesignerThink D_809DC250_jp[];
typedef struct DesignerTalk { s32 message; u8 unk[3]; u8 camera; Ev_DesignerActionFunc proc; } DesignerTalk;
extern DesignerTalk D_809DC230_jp[];
#define DESIGNER_RECORD_COUNT (*(s32*)&common_data.save.eventSaveInfo.unk00[0x3C])
void aEDSN_actor_ct(Actor* thisx, Game_Play* game_play);
void aEDSN_actor_dt(Actor* thisx, Game_Play* game_play);
s32 func_809DB014_jp(Ev_Designer* actor, u8 prio, u8 idx, u8 type, u16 obj, s16 move_x, s16 move_z);
void func_809DB0B0_jp(Ev_Designer* actor, Game_Play* game_play);
void func_809DB12C_jp(Actor* thisx, Game_Play* game_play);
void func_809DB174_jp(Ev_Designer* actor, u8 flag);
void func_809DB5AC_jp(Ev_Designer* actor, Game_Play* game_play);
void func_809DB76C_jp(Ev_Designer* actor, s32 idx);
void func_809DB788_jp(Actor* thisx);
void func_809DB82C_jp(Actor* thisx, Game_Play* game_play);
void func_809DB9F0_jp(Actor* thisx, Game_Play* game_play);
s32 func_809DBA24_jp(Ev_Designer* actor, Game_Play* game_play);
s32 func_809DBA54_jp(Ev_Designer* actor, Game_Play* game_play);
void func_809DBAD0_jp(Ev_Designer* actor, Game_Play* game_play);
void func_809DBD7C_jp(Ev_Designer* actor, Game_Play* game_play);
void func_809DBDA0_jp(Ev_Designer* actor, Game_Play* game_play);
void func_809DBE24_jp(Ev_Designer* actor, Game_Play* game_play);
void func_809DBE54_jp(Ev_Designer* actor, Game_Play* game_play);
void func_809DBE94_jp(Ev_Designer* actor, Game_Play* game_play);
void func_809DBEBC_jp(Ev_Designer* actor, Game_Play* game_play);
void func_809DBF10_jp(Ev_Designer* actor, Game_Play* game_play, u8 idx);
void func_809DBF70_jp(Actor* thisx, Game_Play* game_play, s32 idx);
void func_809DC078_jp(Actor* thisx, Game_Play* game_play, s32 idx);
void func_809DBFA0_jp(Ev_Designer* actor, Game_Play* game_play);
void func_809DC00C_jp(Ev_Designer* actor, Game_Play* game_play);
void func_809DC0A8_jp(Actor* thisx, Game_Play* game_play);

#include "m_controller.h"
#include "overlays/actors/ovl_HandOverItem/ac_handOverItem.h"
extern s32 func_800B5620_jp(f32);
extern s32 D_809DC200_jp[3], D_809DC20C_jp[3];
/* Native event-specific save view, beginning at EventSaveInfo + 0xC. */
typedef struct DesignerEventRecord {
    PersonalID_c pids[3];
    s32 used;
    u16 gifted_cloths[3];
} DesignerEventRecord;
#define DESIGNER_EVENT_RECORD ((DesignerEventRecord*)&common_data.save.eventSaveInfo.unk00[0xC])
/* Established GameCube roles; original native linker symbols. */
#define aEDSN_close_umb_end_wait_talk_proc func_809DB390_jp
#define aEDSN_inventory_check_talk_proc func_809DB284_jp
#define aEDSN_game_end_wait func_809DBC18_jp
#define aEDSN_check_result_talk_proc func_809DB448_jp
#define aEDSN_demo_end_wait_talk_proc func_809DB648_jp

#if 0
ActorProfile Ev_Designer_Profile = {
    /* */ ACTOR_EV_DESIGNER,
    /* */ ACTOR_PART_NPC,
    /* */ ACTOR_FLAG_10 | ACTOR_FLAG_20,
    /* */ 0xD002,
    /* */ GAMEPLAY_KEEP,
    /* */ sizeof(Ev_Designer),
    /* */ aEDSN_actor_ct,
    /* */ aEDSN_actor_dt,
    /* */ aEDSN_actor_init,
    /* */ (void*)none_proc1,
    /* */ aEDSN_actor_save,
};
#endif

void aEDSN_actor_ct(Actor* thisx, Game_Play* game_play) {
    Ev_Designer* actor = (Ev_Designer*)thisx;
    if (common_data.clip.unk_040->unk_BC(thisx, game_play) == 1) {
        actor->schedule_proc = func_809DC078_jp;
        common_data.clip.unk_040->unk_C0(thisx, game_play, &D_809DC104_jp);
        actor->melody_backup = actor->melody;
    }
}

void aEDSN_actor_save(Actor* thisx, Game_Play* game_play) {
    common_data.clip.unk_040->unk_C8(thisx, game_play);
}

void aEDSN_actor_dt(Actor* thisx, Game_Play* game_play) {
    Ev_Designer* actor = (Ev_Designer*)thisx;
    if (actor->camera_flag == 1) {
        mDemo_Set_camera(1);
        func_80060564_jp(game_play, 0);
        actor->camera_flag = 0;
    }
    common_data.clip.unk_040->unk_C4(thisx, game_play);
    func_8007D42C_jp();
    func_800814B8_jp(0x3F, thisx);
    if (DESIGNER_RECORD_COUNT >= 3) func_80081E48_jp(0x3F);
}

void aEDSN_actor_init(Actor* thisx, Game_Play* game_play) {
    common_data.clip.unk_040->unk_CC(thisx, game_play);
}

s32 func_809DB014_jp(Ev_Designer* actor, u8 prio, u8 idx, u8 type, u16 obj, s16 move_x, s16 move_z) {
    s32 res = 0;
    if (prio >= actor->act_priority) {
        u16 args[6];
        bzero(args, sizeof(args));
        args[0] = obj;
        args[2] = move_x;
        args[3] = move_z;
        actor->act_priority = prio;
        actor->act_idx = idx;
        actor->act_type = type;
        mem_copy((u8*)actor->act_args, (u8*)args, sizeof(args));
        res = 1;
    }
    return res;
}

void func_809DB0B0_jp(Ev_Designer* actor, Game_Play* game_play) {
    Actor* tent = actor->tent_actor;
    if (tent == NULL) actor->tent_actor = Actor_info_name_search(&game_play->actorInfo, 0x63, 0);
    else if (tent->name != 0x63 || (tent->update == NULL && tent->draw == NULL)) Actor_delete(&actor->actor);
}

void func_809DB12C_jp(Actor* thisx, Game_Play* game_play) {
    common_data.clip.unk_040->unk_D0(thisx, game_play);
    func_809DB0B0_jp((Ev_Designer*)thisx, game_play);
}

void func_809DB174_jp(Ev_Designer* actor, u8 flag) {
    if (actor->talk_lock != flag) {
        if (flag == 1) func_800B2244_jp(&actor->actor);
        else func_800B2284_jp();
        actor->talk_lock = flag;
    }
}

s32 func_809DB1D8_jp(void) {
    s32 i;
    PersonalID_c* id = (PersonalID_c*)&common_data.save.eventSaveInfo.unk00[0xC];
    for (i = 0; i < 3; i++, id++) {
        if (mPr_CheckCmpPersonalID(id, &common_data.privateInfo->playerId) == TRUE) {
            return i;
        }
    }
    return -1;
}

s32 func_809DB25C_jp(Ev_Designer* guest, s32 index) {
    return D_809DC1F8_jp[*(u8*)((char*)guest + 0x946)][index];
}

// aEDSN_inventory_check_talk_proc
void aEDSN_inventory_check_talk_proc(Ev_Designer* actor, Game_Play* play) {
    MessageWindow* window = mMsg_Get_base_window_p();
    s32 order = mDemo_Get_OrderValue(4, 9);
    if (func_8009E908_jp(window) == TRUE && order != 0) {
        s32 talkIndex = 5;
        if (mPr_GetPossessionItemIdx(common_data.privateInfo, 0) != -1) {
            s32 messageIndex = 19;
            if (func_800B5678_jp() && (mPlib_get_player_actor_main_index(play) == 0x40) != FALSE) {
                messageIndex = 26;
                talkIndex = 1;
            } else {
                mDemo_Set_talk_change_player(FALSE);
            }
            mDemo_Set_talk_return_demo_wait(TRUE);
            func_8009DBA4_jp(window, func_809DB25C_jp(actor, messageIndex));
            mDemo_KeepCamera(8);
        } else {
            actor->next_think = 0;
        }
        func_809DB76C_jp(actor, talkIndex);
        mDemo_Set_OrderValue(4, 9, 0);
    }
}

// aEDSN_close_umb_end_wait_talk_proc
void aEDSN_close_umb_end_wait_talk_proc(Ev_Designer* actor, Game_Play* play) {
    MessageWindow* window = mMsg_Get_base_window_p();
    Game_Play* game = play;
    if (func_8009E908_jp(window) == TRUE) {
        func_8009E9E8_jp(window);
        if ((mPlib_get_player_actor_main_index(game) == 0x40) != FALSE) {
            if (func_800B5678_jp()) {
                Actor* talkActor = mDemo_Get_talk_actor();
                mPlib_request_main_talk_type1(play, talkActor, mDemo_Get_talk_turn(), TRUE);
            } else {
                func_8009E9F8_jp(window);
                mDemo_Set_talk_change_player(FALSE);
                func_809DB76C_jp(actor, 5);
            }
        }
    }
}

void aEDSN_check_result_talk_proc(Ev_Designer* actor, Game_Play* game_play) {
    MessageWindow* window = mMsg_Get_base_window_p();

    chase_angle(&actor->actor.shape.rot.y,
                actor->actor.yawTowardsPlayer, 0x800);

    if (func_8009E908_jp(window) == TRUE) {
        DesignerEventRecord* record = DESIGNER_EVENT_RECORD;
        s32* event_area = actor->event_area;
        u16 present = 0;
        s32 result = event_area[1];

        switch (result) {
            case 0:
                mSP_SelectRandomItem_New(NULL, &present, 1,
                                        record->gifted_cloths,
                                        record->used, 2, 3);
                break;

            case 1:
                mSP_SelectRandomItem_New(NULL, &present, 1,
                                        record->gifted_cloths,
                                        record->used, 2, 0);
                break;

            case 2:
                mEv_set_status(0x3F, 0x40);
                mDemo_Set_talk_change_player(TRUE);
                break;
        }

        actor->item = present;
        func_8007D25C_jp(0xC0000000);
        actor->movementAngle = actor->actor.yawTowardsPlayer;

        func_8009DBA4_jp(
            window,
            func_809DB25C_jp(actor, D_809DC200_jp[result]));

        func_809DB76C_jp(actor, D_809DC20C_jp[result]);
    }
}

void func_809DB5AC_jp(Ev_Designer* actor, Game_Play* game_play) {
    if (mDemo_Get_OrderValue(4, 1) == 2) {
        mDemo_Set_OrderValue(5, 0, actor->item);
        mDemo_Set_OrderValue(5, 1, 7);
        mDemo_Set_OrderValue(5, 2, 1);
        mPr_SetFreePossessionItem(common_data.privateInfo, actor->item, 0);
        func_8009D4F0_jp(mMsg_Get_base_window_p());
        func_809DB76C_jp(actor, 4);
    }
}

void aEDSN_demo_end_wait_talk_proc(Ev_Designer* actor, Game_Play* game_play) {
    chase_angle(&actor->actor.shape.rot.y,
                actor->actor.yawTowardsPlayer, 0x800);

    if (func_809DB1D8_jp() == -1) {
        MessageWindow* window = mMsg_Get_base_window_p();

        if (func_8009D274_jp(window) == TRUE &&
            common_data.clip.handoverClip->master == NULL) {
            DesignerEventRecord* record = DESIGNER_EVENT_RECORD;
            s32 idx = record->used;

            mPr_CopyPersonalID(&record->pids[idx],
                               &common_data.privateInfo->playerId);

            record->gifted_cloths[idx] = actor->item;
            record->used++;

            func_8009D620_jp(mMsg_Get_base_window_p());
            mDemo_Set_talk_change_player(TRUE);
            func_809DB76C_jp(actor, 5);
        }
    }
}

void func_809DB73C_jp(Ev_Designer* guest, Game_Play* play) {
    chase_angle((s16*)((char*)guest + 0xDE), *(s16*)((char*)guest + 0xB6), 0x800);
}

void func_809DB76C_jp(Ev_Designer* actor, s32 idx) {
    actor->talk_proc = D_809DC218_jp[idx];
}

void func_809DB788_jp(Actor* thisx) {
    Ev_Designer* actor = (Ev_Designer*)thisx;
    s32 idx = actor->talk_idx;
    DesignerTalk* info;
    mDemo_Set_talk_change_player(0);
    info = &D_809DC230_jp[idx];
    mDemo_Set_msg_num(func_809DB25C_jp(actor, info->message));
    mDemo_Set_talk_turn(1);
    mDemo_Set_camera(info->camera);
    if (info == D_809DC230_jp) { mDemo_Set_talk_return_demo_wait(1); actor->camera_flag = 1; }
    actor->talk_proc = info->proc;
}

void func_809DB82C_jp(Actor* thisx, Game_Play* game_play) {
    mDemo_Request(8, thisx, func_809DB788_jp);
}

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/actors/ovl_Ev_Designer/ac_ev_designer/func_809DB860_jp.s")

void func_809DB9F0_jp(Actor* thisx, Game_Play* game_play) {
    mDemo_Request(7, thisx, func_809DB860_jp);
}

s32 func_809DBA24_jp(Ev_Designer* actor, Game_Play* game_play) {
    actor->talk_request = (ActorFunc)none_proc1;
    mDemo_Set_ListenAble();
    return 1;
}

s32 func_809DBA54_jp(Ev_Designer* actor, Game_Play* game) {
    Actor* actorx = &actor->actor;
    Game_Play* game_play = game;

    s32 ret = 0;
    actor->talk_proc(actor, game_play);
    if (!mDemo_Check(8, actorx) && !mDemo_Check(7, actorx)) {
        func_809DBF10_jp(actor, game_play, actor->next_think);
        ret = 1;
    }
    return ret;
}

void func_809DBAD0_jp(Ev_Designer* actor, Game_Play* game_play) {
    if (actor->act_step == 0xFF) {
        switch (actor->act_index) {
            case 5:
            case 6:
                func_809DB014_jp(
                    actor, 1, 3, 3, 0,
                    (s32)actor->actor.world.pos.x,
                    (s32)(actor->actor.world.pos.z + 40.0f));
                break;

            case 3:
                func_809DB014_jp(actor, 1, 0, 0, 0, 0, 0);
                break;
        }
    }
}


extern s32 func_800B28B0_jp(Game_Play*, const xyz_t*, const xyz_t*, s16, Actor*);
void func_809DBB84_jp(Ev_Designer* actor, Game_Play* play) {
    if ((mPlib_get_player_actor_main_index(play) == 0x52) == FALSE) {
        Actor* player = (Actor*)get_player_actor_withoutCheck(play);
        Actor* tent = Actor_info_fgName_search(&play->actorInfo, 0x5828, 0);
        if (tent != NULL) {
            func_800B28B0_jp(play, &tent->world.pos, &player->world.pos,
                             player->shape.rot.y, &actor->actor);
        }
    } else {
        func_809DBF10_jp(actor, play, 2);
    }
}

void aEDSN_game_end_wait(Ev_Designer* actor, Game_Play* game_play) {
    f32 speed = actor->wait_counter;
    s32* event_area = actor->event_area;

    if (chkTrigger(0x8000)) {
        event_area[0]++;
        speed += 0.4f;
        if (speed > 3.0f) {
            speed = 3.0f;
        }
    } else {
        speed -= 0.1f;
        if (speed < 0.0f) {
            speed = 0.0f;
        }
    }

    actor->wait_counter = speed;
    func_800B5620_jp(speed);

    actor->timer--;
    if (actor->timer <= 0) {
        event_area[1] = 2;
        func_809DBF10_jp(actor, game_play, 4);
    } else if (event_area[0] >= 100) {
        s32 result = actor->timer > 180 ? 0 : 1;
        event_area[1] = result;
        func_809DBF10_jp(actor, game_play, 4);
    }

    if (actor->act_step == 0xFF && actor->act_index == 3) {
        func_809DB014_jp(actor, 1, 0, 2, 1, 0, 0);
    }
}

void func_809DBD7C_jp(Ev_Designer* actor, Game_Play* game_play) {
    actor->think_action(actor, game_play);
}

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/actors/ovl_Ev_Designer/ac_ev_designer/func_809DBDA0_jp.s")

void func_809DBE24_jp(Ev_Designer* actor, Game_Play* game_play) {
    actor->palActorIgnoreTimer = 0;
    actor->melody = actor->melody_backup;
    func_809DB174_jp(actor, 0);
}

void func_809DBE54_jp(Ev_Designer* actor, Game_Play* game_play) {
    actor->melody = 0;
    func_809DB014_jp(actor, 4, 3, 2, 1, 0, 0);
}

void func_809DBE94_jp(Ev_Designer* actor, Game_Play* game_play) {
    s32* event = actor->event_area;
    actor->melody = 0;
    actor->timer = 540;
    actor->wait_counter = 0.0f;
    *event = 0;
}

void func_809DBEBC_jp(Ev_Designer* actor, Game_Play* game_play) {
    func_809DBE54_jp(actor, game_play);
    func_80060564_jp(game_play, 0);
    mDemo_Set_camera(1);
    actor->camera_flag = 0;
    func_800B55D0_jp();
    actor->ended = 1;
}

void func_809DBF10_jp(Ev_Designer* actor, Game_Play* game_play, u8 idx) {
    DesignerThink* info = &D_809DC250_jp[idx];
    actor->think_idx = idx;
    actor->think_action = info->action;
    actor->talk_request = info->talk;
    actor->talk_idx = info->talk_idx;
    actor->next_think = info->next_think;
    info->init(actor, game_play);
}

void func_809DBF70_jp(Actor* thisx, Game_Play* game_play, s32 idx) {
    D_809DC2A0_jp[idx]((Ev_Designer*)thisx, game_play);
}

void func_809DBFA0_jp(Ev_Designer* actor, Game_Play* game_play) {
    s32* area;
    actor->think_proc = func_809DBF70_jp;
    common_data.clip.unk_040->unk_110(&actor->actor, game_play, 8, 0);
    area = func_800808E0_jp(0x3F, 0);
    if (area == NULL) { area = func_800807E0_jp(0x3F, 0); area[1] = 2; }
    actor->event_area = area;
}

void func_809DC00C_jp(Ev_Designer* actor, Game_Play* game_play) {
    if (!common_data.clip.unk_040->unk_110(&actor->actor, game_play, -1, 1)) common_data.clip.unk_040->unk_110(&actor->actor, game_play, -1, 2);
}

void func_809DC078_jp(Actor* thisx, Game_Play* game_play, s32 idx) {
    D_809DC2A8_jp[idx]((Ev_Designer*)thisx, game_play);
}

void func_809DC0A8_jp(Actor* thisx, Game_Play* game_play) {
    common_data.clip.unk_040->unk_E4(thisx, game_play);
}
