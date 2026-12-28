#include "ac_ev_artist.h"
#include "m_lib.h"
#include "m_actor_dlftbls.h"
#include "m_object.h"
#include "m_common_data.h"
#include "m_msg_main.h"
#include "m_demo.h"
#include "m_event.h"
#include "m_choice_main.h"
#include "unknown_structs.h"
#include "overlays/gamestates/ovl_play/m_play.h"

s32 func_809D6CF4_jp(void);
void func_809D7384_jp(Actor* actor);
s32 func_8009D274_jp(MessageWindow* window);
void func_8009D4F0_jp(MessageWindow* window);
void func_8009D620_jp(MessageWindow* window);
void func_8009E9F8_jp(MessageWindow* window);
extern void (*D_809D7578_jp[])(Ev_Artist*, Game_Play*, s32);
extern Ev_ArtistActionFunc D_809D7598_jp[];

void aEART_actor_ct(Actor* thisx, Game_Play* game_play);
void aEART_actor_dt(Actor* thisx, Game_Play* game_play);
void aEART_actor_init(Actor* thisx, Game_Play* game_play);
void aEART_actor_save(Actor* thisx, Game_Play* game_play);

extern struct_809AEFA4 D_809D7534_jp;
extern void func_80081E48_jp(s32);
void func_809D7354_jp(Ev_Artist*, Game_Play*, s32);
s32 func_809D6D90_jp(u16 item);
void func_809D6DF8_jp(Ev_Artist* artist, Game_Play* play);
void func_809D74D8_jp(Actor* thisx, Game_Play* play);

#include "m_event_artist.h"
#include "6E3240.h"

#if 0
ActorProfile Ev_Artist_Profile = {
    /* */ ACTOR_EV_ARTIST,
    /* */ ACTOR_PART_NPC,
    /* */ 0,
    /* */ 0xD000,
    /* */ GAMEPLAY_KEEP,
    /* */ sizeof(Ev_Artist),
    /* */ aEART_actor_ct,
    /* */ aEART_actor_dt,
    /* */ aEART_actor_init,
    /* */ (void*)none_proc1,
    /* */ aEART_actor_save,
};
#endif

void aEART_actor_ct(Actor* thisx, Game_Play* play) {
    Ev_Artist* artist = (Ev_Artist*)thisx;
    if (common_data.clip.unk_040->unk_BC(thisx, play) == TRUE) {
        common_data.clip.unk_040->unk_C0(thisx, play, &D_809D7534_jp);
        artist->setupAction = func_809D7354_jp;
    }
}

void aEART_actor_save(Actor* thisx, Game_Play* game_play) {
    common_data.clip.unk_040->unk_C8(thisx, game_play);
}

void aEART_actor_dt(Actor* thisx, Game_Play* play) {
    common_data.clip.unk_040->unk_C4(thisx, play);
    func_8007D42C_jp();
    func_800814B8_jp(0x3D, thisx);
    if (((ArtistGiftRecords*)&common_data.save.eventSaveInfo.unk00[0xC])->used > ARTIST_GIFT_RECORD_COUNT) {
        func_80081E48_jp(0x3D);
    }
}

void aEART_actor_init(Actor* thisx, Game_Play* game_play) {
    common_data.clip.unk_040->unk_CC(thisx, game_play);
}

s32 func_809D6CF4_jp(void) {
    ArtistGiftRecords* records = (ArtistGiftRecords*)&common_data.save.eventSaveInfo.unk00[0xC];
    s32 result = FALSE;

    if (records->used > ARTIST_GIFT_RECORD_COUNT) {
        result = TRUE;
    } else {
        PersonalID_c* id = records->players;
        s32 remaining = records->used;

        for (; remaining != 0; remaining--) {
            if (mPr_CheckCmpPersonalID(id, &common_data.privateInfo->playerId) == TRUE) {
                return TRUE;
            }
            id++;
        }
    }
    return result;
}

s32 func_809D6D90_jp(u16 item) {
    s32 result = 3;
    if (((item & 0xF000) >> 12) == 2) {
        switch (((item - 0x2000) & 0xF00) >> 8) {
            case 3:
                result = 0;
                break;
            case 8:
                result = 1;
                break;
            case 2:
                result = 2;
                break;
        }
    }
    return result;
}

void func_809D6DF8_jp(Ev_Artist* artist, Game_Play* play) {
    MessageWindow* window = mMsg_Get_base_window_p();
    if (func_8009E908_jp(window) == TRUE) {
        switch (mChoice_Get_ChoseNum(mChoice_Get_base_window_p())) {
            case 0:
                artist->setupAction(artist, play, 2);
                break;
            case 1:
                func_8009DBA4_jp(window, 0x2F6);
                artist->setupAction(artist, play, 1);
                break;
        }
    }
}

void func_809D6EA0_jp(Ev_Artist* artist, Game_Play* play) {
    if (func_8009D274_jp(mMsg_Get_base_window_p()) == TRUE) {
        artist->setupAction(artist, play, 3);
    }
}

void func_809D6EF0_jp(Ev_Artist* artist, Game_Play* play) {
    if (play->submenu.unk_DC == FALSE) {
        artist->setupAction(artist, play, 4);
    }
}

#define aEART_msg_win_open_wait func_809D6F24_jp
extern s32 D_809D7550_jp[5];
extern s32 D_809D7564_jp[5];

void aEART_msg_win_open_wait(Ev_Artist* artist, Game_Play* play) {
    MessageWindow* window = mMsg_Get_base_window_p();

    if (mMsg_Check_not_series_main_wait(window) == TRUE) {
        Submenu* submenu = &play->submenu;
        u16 item = submenu->unk_E0;
        s32 idx = 0;

        if (item != 0) {
            mPr_SetPossessionItem(common_data.privateInfo,
                                  submenu->unk_DF, 0, 0);

            switch (func_809D6D90_jp(item)) {
                case 0:
                    idx = 1;
                    break;
                case 1:
                    idx = 2;
                    break;
                case 2:
                    idx = 3;
                    break;
                case 3:
                    idx = 4;
                    break;
            }
        }

        artist->receivedItem = item;
        func_8009DBA4_jp(window, D_809D7550_jp[idx]);
        artist->setupAction(artist, play, D_809D7564_jp[idx]);
    }
}

void func_809D7028_jp(Ev_Artist* artist, Game_Play* play) {
    if (mDemo_Get_OrderValue(4, 1) == 2) {
        mDemo_Set_OrderValue(5, 0, artist->present);
        mDemo_Set_OrderValue(5, 1, 7);
        mDemo_Set_OrderValue(5, 2, TRUE);
        func_8009DBA4_jp(mMsg_Get_base_window_p(), 0x2FA);
        artist->setupAction(artist, play, 1);
    }
}

void func_809D70BC_jp(Ev_Artist* artist, Game_Play* play) {
    if (mDemo_Get_OrderValue(4, 1) == 2) {
        mDemo_Set_OrderValue(5, 0, artist->receivedItem);
        mDemo_Set_OrderValue(5, 1, 7);
        mDemo_Set_OrderValue(5, 2, FALSE);
        mPr_SetFreePossessionItem(common_data.privateInfo, artist->receivedItem, 0);
        artist->setupAction(artist, play, 7);
    }
}

void func_809D7154_jp(Ev_Artist* artist, Game_Play* play) {
    if ((*(u32**)((u8*)&common_data + 0x10094))[4] == 0) {
        artist->setupAction(artist, play, 1);
    }
}

void func_809D7190_jp(Ev_Artist* guest, Game_Play* play) {
    func_8009D4F0_jp(mMsg_Get_base_window_p());
}

void func_809D71C0_jp(Ev_Artist* guest, Game_Play* play) {
    mSM_open_submenu(&play->submenu, 1, 6, 0);
}

void func_809D71F8_jp(Ev_Artist* guest, Game_Play* play) {
    MessageWindow* window = mMsg_Get_base_window_p();
    func_8009D620_jp(window);
    func_8009E9F8_jp(window);
}

#define aEART_demo_start_wait_init func_809D7234_jp
void aEART_demo_start_wait_init(Ev_Artist* artist, Game_Play* play) {
    Submenu* submenu = &play->submenu;
    ArtistGiftRecords* records = (ArtistGiftRecords*)&common_data.save.eventSaveInfo.unk00[0xC];
    u16 present;

    mSP_SelectRandomItem_New(NULL, &present, 1, records->wallpapers, records->used, 4, 3);
    artist->present = present;
    mPr_SetPossessionItem(common_data.privateInfo, submenu->unk_DF, present, 0);
    if (records->used == ARTIST_GIFT_RECORD_COUNT) {
        records->used++;
    } else {
        mPr_CopyPersonalID(&records->players[records->used], &common_data.privateInfo->playerId);
        records->wallpapers[records->used] = present;
        records->used++;
    }
}

void func_809D7324_jp(Ev_Artist* guest, Game_Play* play, s32 action) {
    D_809D7578_jp[action](guest, play, action);
}

void func_809D7354_jp(Ev_Artist* guest, Game_Play* play, s32 action) {
    guest->action = D_809D7598_jp[action];
    func_809D7324_jp(guest, play, action);
}

void func_809D7384_jp(Actor* actor) {
    s32 message;
    if (func_809D6CF4_jp() == TRUE) {
        message = 0x2FB;
    } else {
        message = 0x2F5;
    }
    mDemo_Set_msg_num(message);
}

void func_809D73C4_jp(Actor* actor, Game_Play* play) {
    mDemo_Request(7, actor, func_809D7384_jp);
}

s32 func_809D73F8_jp(Ev_Artist* artist, Game_Play* play) {
    s32 action;
    if (func_809D6CF4_jp() == TRUE) {
        action = 1;
    } else {
        action = 0;
    }
    artist->setupAction(artist, play, action);
    mDemo_Set_ListenAble();
    return TRUE;
}

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/actors/ovl_Ev_Artist/ac_ev_artist/func_809D7454_jp.s")

void func_809D74AC_jp(Actor* actor, Game_Play* play) {
    common_data.clip.unk_040->unk_D0(actor, play);
}

void func_809D74D8_jp(Actor* thisx, Game_Play* play) {
    common_data.clip.unk_040->unk_E4(thisx, play);
}
