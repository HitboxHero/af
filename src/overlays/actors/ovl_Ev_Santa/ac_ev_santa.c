#include "m_private.h"
#include "ac_ev_santa.h"
#include "m_lib.h"
#include "m_actor_dlftbls.h"
#include "m_object.h"
#include "m_common_data.h"
#include "m_msg_main.h"
#include "libc64/qrand.h"
#include "overlays/gamestates/ovl_play/m_play.h"

#include "m_demo.h"
#include "m_event.h"
#include "m_choice_main.h"

s32 func_809E78F8_jp(Ev_Santa* santa, PersonalID_c* playerId, void* eventCommon);
s32 func_809E79FC_jp(PersonalID_c* playerId);

void aESNT_actor_ct(Actor* thisx, Game_Play* game_play);
void aESNT_actor_dt(Actor* thisx, Game_Play* game_play);
void aESNT_actor_init(Actor* thisx, Game_Play* game_play);
void aESNT_actor_save(Actor* thisx, Game_Play* game_play);

typedef struct SantaEvent {
    PersonalID_c pid;
    u8 present_count;
    u8 unk_11;
    u16 cloth[10];
} SantaEvent;

typedef struct SantaEventCommon {
    u8 present;
    u8 talk_counter;
    s8 bx, bz;
    u16 last_talk_cloth;
} SantaEventCommon;

extern Ev_SantaActionFunc D_809E7CE0_jp[], D_809E7CFC_jp[];
extern SantaTalkData D_809E7D38_jp[];
extern s32 func_8009DBB0_jp(MessageWindow*);

s32 func_809E7628_jp(SantaEvent* event);
s32 func_809E7674_jp(Ev_Santa* santa, SantaEvent* event, SantaEventCommon* common, s32 type);

#if 0
ActorProfile Ev_Santa_Profile = {
    /* */ ACTOR_EV_SANTA,
    /* */ ACTOR_PART_NPC,
    /* */ 0,
    /* */ 0xD00F,
    /* */ GAMEPLAY_KEEP,
    /* */ sizeof(Ev_Santa),
    /* */ aESNT_actor_ct,
    /* */ aESNT_actor_dt,
    /* */ aESNT_actor_init,
    /* */ (void*)none_proc1,
    /* */ aESNT_actor_save,
};
#endif

extern struct struct_809AEFA4 D_809E7CC4_jp;
extern u8* func_800808E0_jp(s32, s32);
extern u8* func_800807E0_jp(s32, s32);
void func_809E75F4_jp(Ev_Santa*, Game_Play*, s32);

void aESNT_actor_ct(Actor* thisx, Game_Play* game_play) {
    Ev_Santa* santa = (Ev_Santa*)thisx;

    if (common_data.clip.unk_040->unk_BC(thisx, game_play) == TRUE) {
        SantaEvent* event;


        common_data.clip.unk_040->unk_C0(
            thisx, game_play, &D_809E7CC4_jp);

        santa->setup_talk_proc = func_809E75F4_jp;

        event = (SantaEvent*)mEv_get_save_area(5, 0);
        if (event == NULL) {
            event = (SantaEvent*)func_80080080_jp(5, 0);
            bzero(event, sizeof(SantaEvent));
            mPr_ClearPersonalID(&event->pid);
        }

        santa->event = event;
        {
            SantaEventCommon* eventCommon = (SantaEventCommon*)func_800808E0_jp(5, 0);
            if (eventCommon == NULL) {
                eventCommon = (SantaEventCommon*)func_800807E0_jp(5, 0);
            }
            santa->event_common = eventCommon;
        }
    }
}

void aESNT_actor_save(Actor* thisx, Game_Play* game_play) {
    common_data.clip.unk_040->unk_C8(thisx, game_play);
}

void aESNT_actor_dt(Actor* thisx, Game_Play* play) {
    common_data.clip.unk_040->unk_C4(thisx, play);
    func_800814B8_jp(5, thisx);
}

void aESNT_actor_init(Actor* thisx, Game_Play* game_play) {
    common_data.clip.unk_040->unk_CC(thisx, game_play);
}

void func_809E7304_jp(Ev_Santa* santa, Game_Play* play) {
    if (func_8009E908_jp(mMsg_Get_base_window_p()) == TRUE) {
        SantaEventCommon* common = santa->event_common;
        s32 present;
        switch (mChoice_Get_ChoseNum(mChoice_Get_base_window_p())) {
        case 0:
            present = 0;
            break;
        default:
            present = 1;
            break;
        }
        if (santa->talk_action != 1) {
            present <<= 1;
        }
        common->present |= present;
        santa->setup_talk_proc(santa, play, 0);
    }
}

void func_809E73A0_jp(Ev_Santa* santa, Game_Play* play) {
    if (func_8009E908_jp(mMsg_Get_base_window_p()) == TRUE) {
        SantaEventCommon* common = santa->event_common;
        s32 present = common->present;
        if (mChoice_Get_ChoseNum(mChoice_Get_base_window_p()) == 0) {
            present &= 1;
        } else {
            present &= 2;
            if (present == 0) {
                present = 3;
            }
        }
        common->present = present;
        santa->setup_talk_proc(santa, play, 0);
    }
}

void func_809E7438_jp(Ev_Santa* santa, Game_Play* play) {
    s32 order = mDemo_Get_OrderValue(4, 9);
    if (order != 0) {
        SantaEventCommon* common = santa->event_common;
        u8 present = 0;
        switch (func_8009DBB0_jp(mMsg_Get_base_window_p())) {
        case 0x2B54:
            present = 0;
            break;
        case 0x2B55:
            present = 2;
            break;
        case 0x2B56:
            present = 3;
            break;
        case 0x2B57:
            present = 1;
            break;
        }
        common->present = present;
        mDemo_Set_OrderValue(4, 9, 0);
        santa->setup_talk_proc(santa, play, 0);
    }
}

void func_809E74F8_jp(Ev_Santa* santa, Game_Play* play) {
    if (mDemo_Get_OrderValue(4, 1) == 2) {
        santa->setup_talk_proc(santa, play, 6);
    }
}

void func_809E7544_jp(Ev_Santa* santa, Game_Play* play) {
    mDemo_Set_OrderValue(4, 9, 0);
}

void func_809E7574_jp(Ev_Santa* santa, Game_Play* play) {
    mDemo_Set_OrderValue(5, 0, 0x251C);
    mDemo_Set_OrderValue(5, 1, 7);
    mDemo_Set_OrderValue(5, 2, 1);
}

void func_809E75C4_jp(Ev_Santa* santa, Game_Play* play, s32 action) {
    D_809E7CE0_jp[action](santa, play);
}

void func_809E75F4_jp(Ev_Santa* santa, Game_Play* play, s32 action) {
    santa->talk_action = action;
    santa->talk_proc = D_809E7CFC_jp[action];
    func_809E75C4_jp(santa, play, action);
}

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/actors/ovl_Ev_Santa/ac_ev_santa/func_809E7628_jp.s")

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/actors/ovl_Ev_Santa/ac_ev_santa/func_809E7674_jp.s")

s32 func_809E77A0_jp(SantaEventCommon* common) {
    s32 idx = 11;
    switch (common->talk_counter) {
    case 0:
        idx = 11;
        break;
    case 1:
        idx = 12;
        break;
    case 2:
        idx = 13;
        break;
    case 3:
        idx = 14 + common->present;
        break;
    }
    common->talk_counter++;
    return idx;
}

s32 func_809E7800_jp(Ev_Santa* santa, Game_Play* play, SantaEvent* event, SantaEventCommon* common) {
    s32 idx;
    if (play->unk_00E4 == common->bx && play->unk_00E5 == common->bz) {
        idx = (s32)(fqrand() * 3.0f) + 8;
    } else if (common->talk_counter >= 4) {
        idx = func_809E7674_jp(santa, event, common, 0);
    } else {
        idx = func_809E77A0_jp(common);
    }
    if (idx != 7) {
        common->bx = play->unk_00E4;
        common->bz = play->unk_00E5;
    }
    return idx;
}

s32 func_809E78D0_jp(SantaEventCommon* common) {
    common->last_talk_cloth = common_data.privateInfo->cloth.item;
    common->talk_counter++;
    return 18;
}

s32 func_809E78F8_jp(Ev_Santa* santa, PersonalID_c* playerId, void* eventCommon) {
    // The player ID is the first member of the original event-save record.
    SantaEvent* event = (SantaEvent*)playerId;
    SantaEventCommon* common = eventCommon;
    s32 idx;
    if (func_809E7628_jp(event) == TRUE) {
        if (event->present_count >= 10) {
            idx = (s32)(fqrand() * 3.0f) + 21;
        } else if (common->talk_counter == 0) {
            idx = func_809E78D0_jp(common);
        } else if (common->last_talk_cloth == common_data.privateInfo->cloth.item) {
            idx = func_809E7674_jp(santa, event, common, 1);
        } else {
            idx = func_809E78D0_jp(common);
            common->talk_counter = 1;
        }
    } else {
        common->talk_counter = 0;
        idx = (s32)(fqrand() * 3.0f);
    }
    return idx;
}

s32 func_809E79FC_jp(PersonalID_c* playerId) {
    mMsg_Set_free_str(mMsg_Get_base_window_p(), 0, playerId->playerName, PLAYER_NAME_LEN);
    return (s32)(fqrand() * 3.0f) + 3;
}

s32 func_809E7A54_jp(Ev_Santa* santa, PersonalID_c* playerId, void* eventCommon) {
    s32 result;
    if (mPr_CheckCmpPersonalID(playerId, &common_data.privateInfo->playerId) == TRUE) {
        result = func_809E78F8_jp(santa, playerId, eventCommon);
    } else {
        result = func_809E79FC_jp(playerId);
    }
    return result;
}

void func_809E7AC0_jp(Actor* thisx) {
    Ev_Santa* santa = (Ev_Santa*)thisx;
    Game_Play* play = (Game_Play*)gamePT;
    SantaEvent* event = santa->event;
    SantaEventCommon* common = santa->event_common;
    s32 idx;
    if (mPr_NullCheckPersonalID(&event->pid) == FALSE) {
        idx = func_809E7A54_jp(santa, &event->pid, common);
    } else {
        idx = func_809E7800_jp(santa, play, event, common);
    }
    santa->talk_data = &D_809E7D38_jp[idx];
}

void func_809E7B48_jp(Actor* thisx) {
    Ev_Santa* santa = (Ev_Santa*)thisx;
    func_809E7AC0_jp(thisx);
    mEv_set_status(5, 0x40);
    mDemo_Set_msg_num(santa->talk_data->msg_no);
}

void func_809E7B88_jp(Actor* thisx, Game_Play* play) {
    mDemo_Request(7, thisx, func_809E7B48_jp);
}

s32 func_809E7BBC_jp(Actor* thisx, Game_Play* play) {
    Ev_Santa* santa = (Ev_Santa*)thisx;
    santa->setup_talk_proc(santa, play, santa->talk_data->action);
    mDemo_Set_ListenAble();
    return TRUE;
}

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/actors/ovl_Ev_Santa/ac_ev_santa/func_809E7BF0_jp.s")

void func_809E7C40_jp(Actor* thisx, Game_Play* play) {
    common_data.clip.unk_040->unk_D0(thisx, play);
}

void func_809E7C6C_jp(Actor* thisx, Game_Play* play) {
    common_data.clip.unk_040->unk_E4(thisx, play);
}
