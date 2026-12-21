#include "ac_ev_artist.h"
#include "m_lib.h"
#include "m_actor_dlftbls.h"
#include "m_object.h"
#include "m_common_data.h"
#include "m_msg_main.h"
#include "m_demo.h"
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

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/actors/ovl_Ev_Artist/ac_ev_artist/aEART_actor_ct.s")

void aEART_actor_save(Actor* thisx, Game_Play* game_play) {
    common_data.clip.unk_040->unk_C8(thisx, game_play);
}

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/actors/ovl_Ev_Artist/ac_ev_artist/aEART_actor_dt.s")

void aEART_actor_init(Actor* thisx, Game_Play* game_play) {
    common_data.clip.unk_040->unk_CC(thisx, game_play);
}

enum { ARTIST_GIFT_RECORD_COUNT = 2 };

/* Artist records occupy the shared special-event save area. */
typedef struct ArtistGiftRecords {
    PersonalID_c players[ARTIST_GIFT_RECORD_COUNT];
    s32 used;
    u16 wallpapers[ARTIST_GIFT_RECORD_COUNT];
} ArtistGiftRecords;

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

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/actors/ovl_Ev_Artist/ac_ev_artist/func_809D6D90_jp.s")

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/actors/ovl_Ev_Artist/ac_ev_artist/func_809D6DF8_jp.s")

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

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/actors/ovl_Ev_Artist/ac_ev_artist/func_809D6F24_jp.s")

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

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/actors/ovl_Ev_Artist/ac_ev_artist/func_809D7234_jp.s")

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

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/actors/ovl_Ev_Artist/ac_ev_artist/func_809D74D8_jp.s")
