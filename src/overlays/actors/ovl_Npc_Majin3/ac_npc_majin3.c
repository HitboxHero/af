#include "ac_npc_majin3.h"

/* Established GameCube role names, original native linker symbols. */
#define aMJN3_talk_end_chk func_809B5084_jp
#include "m_lib.h"
#include "m_actor_dlftbls.h"
#include "m_object.h"
#include "m_common_data.h"
#include "m_demo.h"
#include "m_bgm.h"
#include "m_player_lib.h"
#include "m_msg_main.h"
#include "m_string.h"
#include "overlays/actors/player_actor/m_player.h"

/* Native Majin roles. */
#define aMJN3_call_init func_809B549C_jp
#define aMJN3_start_wait_st2 func_809B5214_jp
#define aMJN3_start_wait func_809B5150_jp
#define aMJN3_msg_win_open_wait_talk_proc func_809B4E84_jp
#define aMJN3_menu_close_wait_talk_proc func_809B4E34_jp
#define aMJN3_menu_open_wait_talk_proc func_809B4DB8_jp
#define aMJN3_msg_win_close_wait_talk_proc func_809B4D68_jp
#define aMJN3_check_word func_809B4D08_jp
#define aMJN3_check_ng_word func_809B4C18_jp
extern s32 func_809B4C18_jp(Npc_Majin3*);
extern void func_809B4F0C_jp(Npc_Majin3*, s32);
extern s32 D_809B572C_jp[];
extern s32 D_809B5744_jp[], D_809B5750_jp[];
#define aMJN3_check_good_word func_809B4BB8_jp
#define aMJN3_start_wait_st func_809B51BC_jp
extern void func_809B5530_jp(Npc_Majin3*, Game_Play*, s32);
extern s32 func_8009D274_jp(MessageWindow*);
extern s32 func_8009D4F0_jp(MessageWindow*);
extern s32 func_8009D620_jp(MessageWindow*);
extern s32 func_8009E658_jp(MessageWindow*, s32);
extern void func_8009E9C0_jp(MessageWindow*);

#include "overlays/gamestates/ovl_play/m_play.h"

void aMJN3_actor_ct(Actor* thisx, Game_Play* game_play);
void aMJN3_actor_dt(Actor* thisx, Game_Play* game_play);
void aMJN3_actor_init(Actor* thisx, Game_Play* game_play);
void aMJN3_actor_save(Actor* thisx, Game_Play* game_play);

#if 0
ActorProfile Npc_Majin3_Profile = {
    /* */ ACTOR_NPC_MAJIN3,
    /* */ ACTOR_PART_NPC,
    /* */ ACTOR_FLAG_10 | ACTOR_FLAG_20,
    /* */ 0xD068,
    /* */ GAMEPLAY_KEEP,
    /* */ sizeof(Npc_Majin3),
    /* */ aMJN3_actor_ct,
    /* */ aMJN3_actor_dt,
    /* */ aMJN3_actor_init,
    /* */ (void*)none_proc1,
    /* */ aMJN3_actor_save,
};
#endif

void aMJN3_actor_ct(Actor* thisx, Game_Play* game_play) {
    extern struct struct_809AEFA4 D_809B5704_jp;
    extern void func_809B5684_jp(Npc_Majin3* actor, Game_Play* game_play, s32);
    Npc_Majin3* actor = (Npc_Majin3*)thisx;
    if (common_data.clip.unk_040->unk_BC(thisx, game_play) == TRUE) {
        actor->scheduleProc = func_809B5684_jp;
        common_data.clip.unk_040->unk_C0(thisx, game_play, &D_809B5704_jp);
    }
}

void aMJN3_actor_save(Actor* thisx, Game_Play* game_play) {
    common_data.clip.unk_040->unk_C8(thisx, game_play);
}

void aMJN3_actor_dt(Actor* thisx, Game_Play* game_play) {
    extern void func_800B21D0_jp(s32);
    common_data.clip.unk_040->unk_C4(thisx, game_play);
    common_data.unk_10A68 = 0;
    common_data.clip.unk_090->effect_kill_proc(0x5E, 0xFFFF);
    *((u8*)game_play + 0x1D9E) = 0;
    func_800B21D0_jp(0);
}

void aMJN3_actor_init(Actor* thisx, Game_Play* game_play) {
    common_data.clip.unk_040->unk_CC(thisx, game_play);
}

void func_809B4B40_jp(Actor* thisx, Game_Play* game_play) {
    common_data.clip.unk_040->unk_D0(thisx, game_play);
    thisx->shape.drawShadow = 0;
}

void func_809B4B78_jp(Npc_Majin3* actor, s32 index) {
    extern s16 D_809B5720_jp[];
    common_data.clip.unk_040->animation_init_proc(&actor->actor, D_809B5720_jp[index], 0);
}

s32 aMJN3_check_good_word(Npc_Majin3* actor) {
    u8 word[10];
    s32 result = FALSE;
    mString_Load_StringFromRom((char*)word, sizeof(word), actor->replyIndex + 0x484);
    if (mem_cmp(actor->reply, word, sizeof(word)) == TRUE) {
        result = TRUE;
    }
    return result;
}

s32 aMJN3_check_ng_word(Npc_Majin3* actor) {
    u8 word[10];
    s32* changeLength = D_809B572C_jp;
    u32 len = 2;
    u8* reply;
    s32 i, j;
    s32 wordId = 0x4C0;
    for (i = 0; i < 32; i++) {
        if (i == *changeLength) {
            len++;
            changeLength++;
        }
        mString_Load_StringFromRom((char*)word, sizeof(word), wordId);
        reply = actor->reply;
        j = 11 - len;
        if (j != 0) {
            do {
                if (mem_cmp(reply, word, len) == TRUE) {
                    return TRUE;
                }
                reply++;
                j--;
            } while (j != 0);
        }
        wordId++;
    }
    return FALSE;
}

s32 aMJN3_check_word(Npc_Majin3* actor) {
    /* Native result table: accepted, disallowed substring, other response. */
    s32 result = 2;
    if (aMJN3_check_good_word(actor) == TRUE) {
        result = 0;
    } else if (aMJN3_check_ng_word(actor) == TRUE) {
        result = 1;
    }
    return result;
}

void aMJN3_msg_win_close_wait_talk_proc(Npc_Majin3* actor, Game_Play* play UNUSED) {
    if (mDemo_Get_OrderValue(4, 9) != 0) {
        func_8009D4F0_jp(mMsg_Get_base_window_p());
        func_809B4F0C_jp(actor, 1);
    }
}

void aMJN3_menu_open_wait_talk_proc(Npc_Majin3* actor, Game_Play* play) {
    if (func_8009D274_jp(mMsg_Get_base_window_p()) == TRUE) {
        Submenu* submenu = &play->submenu;
        submenu->unk_E2 = FALSE;
        mSM_open_submenu_new(submenu, 4, 3, 0, (s32)actor->reply);
        mDemo_Set_OrderValue(4, 9, 0);
        func_809B4F0C_jp(actor, 2);
    }
}

void aMJN3_menu_close_wait_talk_proc(Npc_Majin3* actor, Game_Play* play) {
    if (!play->submenu.unk_DC) {
        MessageWindow* window = mMsg_Get_base_window_p();
        play->submenu.unk_E2 = TRUE;
        func_8009D620_jp(window);
        func_809B4F0C_jp(actor, 3);
    }
}

void aMJN3_msg_win_open_wait_talk_proc(Npc_Majin3* actor, Game_Play* play UNUSED) {
    MessageWindow* window = mMsg_Get_base_window_p();
    if (mMsg_Check_not_series_main_wait(window) == TRUE) {
        s32 result = aMJN3_check_word(actor);
        func_8009E658_jp(window, D_809B5744_jp[result]);
        func_8009E9C0_jp(window);
        func_809B4F0C_jp(actor, D_809B5750_jp[result]);
    }
}

void func_809B4F0C_jp(Npc_Majin3* actor, s32 index) {
    extern Npc_Majin3ActionFunc D_809B575C_jp[];
    actor->talkProc = D_809B575C_jp[index];
}

void func_809B4F28_jp(Actor* thisx) {
    typedef struct {
        s32 message;
        Npc_Majin3ActionFunc proc;
    } TalkData;
    extern TalkData D_809B5770_jp[];
    Npc_Majin3* actor = (Npc_Majin3*)thisx;
    TalkData* data = &D_809B5770_jp[actor->talkIndex];
    mDemo_Set_msg_num(data->message);
    mDemo_Set_talk_turn(TRUE);
    actor->talkProc = data->proc;
    mPlib_Set_able_hand_all_item_in_demo(TRUE);
    mBGMPsComp_make_ps_quiet(0);
}

void func_809B4F90_jp(Actor* thisx, Game_Play* game_play UNUSED) {
    extern void func_809B4F28_jp(Actor*);
    mDemo_Request(8, thisx, func_809B4F28_jp);
}

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/actors/ovl_Npc_Majin3/ac_npc_majin3/func_809B4FC4_jp.s")

s32 aMJN3_talk_end_chk(Actor* thisx, Game_Play* play) {
    Npc_Majin3* actor = (Npc_Majin3*)thisx;
    Game_Play* game_play = play;
    s32 result = FALSE;

    actor->talkProc(actor, game_play);

    if (!mDemo_Check(8, thisx)) {
        func_809B5530_jp(actor, game_play, actor->nextThink);
        result = TRUE;
    }

    return result;
}

void func_809B50F0_jp(Npc_Majin3* actor) {
    actor->requestPriority = 1;
    actor->requestAction = 0x12;
    actor->requestType = 2;
}

void func_809B5110_jp(Npc_Majin3* actor, Game_Play* game_play UNUSED) {
    actor->actionStep = 0;
}

void func_809B5120_jp(Npc_Majin3* actor, Game_Play* game_play, s32 index) {
    extern void (*D_809B5778_jp[])(Npc_Majin3* actor, Game_Play* game_play, s32);
    D_809B5778_jp[index](actor, game_play, index);
}

void aMJN3_start_wait(Npc_Majin3* actor, Game_Play* play) {
    s32 resetType = (u8)common_data.unk_10A69[0];
    if (resetType == 0) {
        if (actor->actor.xzDistToPlayer >= 120.0f) {
            resetType = 2;
        }
    }
    if (resetType != 0) {
        actor->actor.shape.rot.y = actor->actor.yawTowardsPlayer;
        func_809B5530_jp(actor, play, 3);
        common_data.unk_10A69[0] = 0;
    }
}

void aMJN3_start_wait_st(Npc_Majin3* actor, Game_Play* play) {
    Player* player = get_player_actor_withoutCheck(play);
    if (player != NULL && player->actor.world.pos.z > 970.0f) {
        func_809B5530_jp(actor, play, 2);
    }
}

void aMJN3_start_wait_st2(Npc_Majin3* actor, Game_Play* play) {
    s32 resetType = (u8)common_data.unk_10A69[0];
    if (resetType == 0) {
        Player* player = get_player_actor_withoutCheck(play);
        if (actor->actor.xzDistToPlayer > 120.0f) {
            resetType = 2;
        }
        if (player != NULL) {
            if (player->actor.world.pos.x >= 2280.0f && player->actor.world.pos.x < 2360.0f &&
                player->actor.world.pos.z <= 970.0f) {
                resetType = 2;
            }
        }
    }
    if (resetType != 0) {
        actor->actor.shape.rot.y = actor->actor.yawTowardsPlayer;
        func_809B5530_jp(actor, play, 3);
        common_data.unk_10A69[0] = 0;
    }
}

void func_809B5300_jp(Npc_Majin3* actor, Game_Play* game_play UNUSED) {
    if (actor->animationState == 1) {
        Actor_delete(&actor->actor);
    }
}

void func_809B5334_jp(Npc_Majin3* actor, Game_Play* game_play) {
    if (actor->actionIndex == 0x12) {
        actor->actionProc(actor, game_play);
    } else if (actor->actionStep == 0xFF) {
        func_809B50F0_jp(actor);
    }
}

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/actors/ovl_Npc_Majin3/ac_npc_majin3/func_809B5388_jp.s")

void aMJN3_call_init(Npc_Majin3* actor, Game_Play* play) {
    s16 animation = 0x4f;
    actor->hideRequest = FALSE;
    actor->animWait = animation;
    actor->animTalk = animation;
    common_data.clip.unk_090->unk_00(0x5E, actor->actor.world.pos, 3, actor->actor.shape.rot.y,
                                   (Game*)play, 0xFFFF, 0, 0);
}

void func_809B5530_jp(Npc_Majin3* actor, Game_Play* game_play, s32 index) {
    typedef struct {
        Npc_Majin3ActionFunc action;
        Npc_Majin3ActionFunc init;
        ActorFunc request;
        u8 talk; u8 next;
    } ThinkData;
    extern ThinkData D_809B57AC_jp[];
    ThinkData* data = &D_809B57AC_jp[index];
    actor->thinkIndex = index;
    actor->actionProc = data->action;
    actor->talkRequest = data->request;
    actor->talkIndex = data->talk;
    actor->nextThink = data->next;
    func_809B4B78_jp(actor, index);
    data->init(actor, game_play);
}

void func_809B55A8_jp(Npc_Majin3* actor, Game_Play* game_play, s32 index) {
    extern void (*D_809B57FC_jp[])(Npc_Majin3* actor, Game_Play* game_play, s32);
    D_809B57FC_jp[index](actor, game_play, index);
}

void func_809B55D8_jp(Npc_Majin3* actor, Game_Play* game_play) {
    actor->thinkProc = func_809B55A8_jp;
    common_data.clip.unk_040->unk_110(&actor->actor, game_play, 8, 0);
}

void func_809B5618_jp(Npc_Majin3* actor, Game_Play* game_play) {
    if (common_data.clip.unk_040->unk_110(&actor->actor, game_play, -1, 1) == 0) {
        common_data.clip.unk_040->unk_110(&actor->actor, game_play, -1, 2);
    }
}

void func_809B5684_jp(Npc_Majin3* actor, Game_Play* game_play, s32 index) {
    extern void (*D_809B5804_jp[])(Npc_Majin3* actor, Game_Play* game_play, s32);
    D_809B5804_jp[index](actor, game_play, index);
}

void func_809B56B4_jp(Actor* thisx, Game_Play* game_play) {
    common_data.clip.unk_040->unk_E4(thisx, game_play);
}
