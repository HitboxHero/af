#include "ac_halloween_npc.h"

/* Established GameCube role names, original native linker symbols. */
#define aHWN_get_trick_type func_809A4954_jp
#include "overlays/actors/ovl_HandOverItem/ac_handOverItem.h"
#include "m_lib.h"
#include "m_actor_dlftbls.h"
#include "m_object.h"
#include "m_common_data.h"
#include "m_demo.h"
#include "m_npc.h"
#include "m_event.h"
#include "m_msg_main.h"
#include "m_choice_main.h"
#include "m_player_lib.h"
#include "unknown_structs.h"
#include "audio.h"
#include "libc64/qrand.h"
#include "overlays/gamestates/ovl_play/m_play.h"

void aHWN_actor_ct(Actor* thisx, Game_Play* game_play);
void aHWN_actor_dt(Actor* thisx, Game_Play* game_play);
void aHWN_actor_init(Actor* thisx, Game_Play* game_play);
void aHWN_actor_save(Actor* thisx, Game_Play* game_play);

typedef struct HalloweenTalkInfo {
    u8 unk_0[4];
    u16 npc_id;
} HalloweenTalkInfo;
extern struct_809AEFA4 D_809A5864_jp;
extern s32 func_8009D274_jp(MessageWindow*);
extern void func_8009D4F0_jp(MessageWindow*);
extern void func_8009D620_jp(MessageWindow*);
extern s32 func_8009E658_jp(MessageWindow*, s32);
extern void func_8009E9C0_jp(MessageWindow*);
extern void func_8009E9E8_jp(MessageWindow*);
extern void func_8009E9F8_jp(MessageWindow*);
extern s32 func_800B2B60_jp(Game_Play*, u16, s32);
extern void (*D_809A5888_jp[])(Halloween_Npc*, Game_Play*);
extern s32 D_809A58E4_jp[];
typedef struct HalloweenThinkInfo {
    void (*action)(Halloween_Npc*, Game_Play*);
    void (*init)(Halloween_Npc*, Game_Play*);
    ActorFunc talk;
    u8 range;
} HalloweenThinkInfo;
extern HalloweenThinkInfo D_809A58BC_jp[];
extern s32 func_809A4884_jp(Halloween_Npc* actor, u8 prio, u8 idx, u8 type, u16 obj, s16 x, s16 z);
extern s32 aHWN_get_trick_type(void);
void func_809A4928_jp(Actor* thisx, Game_Play* game_play);
void func_809A5810_jp(Actor* thisx, Game_Play* game_play);
void func_809A4AF0_jp(Halloween_Npc* actor, s32 msg);
void func_809A4B70_jp(Halloween_Npc* actor, Game_Play* game_play);
void func_809A4BD0_jp(Halloween_Npc* actor, Game_Play* game_play);
void func_809A4C64_jp(Halloween_Npc* actor, Game_Play* game_play);
void func_809A4E58_jp(Halloween_Npc* actor, Game_Play* game_play);
void func_809A4F3C_jp(Halloween_Npc* actor, Game_Play* game_play);
void func_809A4FE4_jp(Halloween_Npc* actor, Game_Play* game_play);
void func_809A503C_jp(Halloween_Npc* actor, Game_Play* game_play);
void func_809A5178_jp(Halloween_Npc* actor, s32 idx);
void func_809A5194_jp(Actor* thisx);
void func_809A52CC_jp(Actor* thisx);
void func_809A530C_jp(Actor* thisx, Game_Play* game_play);
s32 func_809A5340_jp(Actor* thisx, Game_Play* game_play);
s32 func_809A536C_jp(Halloween_Npc* actor, Game_Play* game_play);
void func_809A53F0_jp(Halloween_Npc* actor, Game_Play* game_play);
void func_809A5470_jp(Halloween_Npc* actor, Game_Play* game_play);
void func_809A54E8_jp(Halloween_Npc* actor, Game_Play* game_play);
void func_809A550C_jp(Halloween_Npc* actor, Game_Play* game_play);
void func_809A5548_jp(Halloween_Npc* actor, Game_Play* game_play);
void func_809A5584_jp(Halloween_Npc* actor, Game_Play* game_play);
void func_809A55C0_jp(Halloween_Npc* actor, Game_Play* game_play, s32 idx);
extern ActorFunc D_809A58DC_jp[];
void func_809A5610_jp(Actor* thisx, Game_Play* game_play, s32 idx);
extern ActorFunc D_809A58F0_jp[];
void func_809A57E0_jp(Actor* thisx, Game_Play* game_play, s32 idx);
void func_809A5640_jp(Halloween_Npc* actor, Game_Play* game_play);
void func_809A5680_jp(Halloween_Npc* actor, Game_Play* game_play);
void func_809A56C8_jp(Halloween_Npc* actor, Game_Play* game_play);

#include "6E3240.h"
#include "m_private.h"


// Established sibling names retain native linker symbols.
#define aHWN_set_request_act func_809A4884_jp
#define aHWN_menu_close_wait_talk_proc func_809A4CCC_jp

#if 0
ActorProfile Halloween_Npc_Profile = {
    /* */ ACTOR_HALLOWEEN_NPC,
    /* */ ACTOR_PART_NPC,
    /* */ 0,
    /* */ 0x0000,
    /* */ GAMEPLAY_KEEP,
    /* */ sizeof(Halloween_Npc),
    /* */ aHWN_actor_ct,
    /* */ aHWN_actor_dt,
    /* */ aHWN_actor_init,
    /* */ (void*)none_proc1,
    /* */ aHWN_actor_save,
};
#endif

void aHWN_actor_ct(Actor* thisx, Game_Play* game_play) {
    if (common_data.clip.unk_040->unk_BC(thisx, game_play) == 1) {
        Halloween_Npc* actor = (Halloween_Npc*)thisx;
        actor->schedule_proc = func_809A57E0_jp;
        common_data.clip.unk_040->unk_C0(thisx, game_play, &D_809A5864_jp);
        actor->palActorIgnoreTimer = -1;
    }
}

void aHWN_actor_dt(Actor* thisx, Game_Play* game_play) {
    common_data.clip.unk_040->unk_C4(thisx, game_play);
}

void aHWN_actor_save(Actor* thisx, Game_Play* game_play) {
    common_data.clip.unk_040->unk_C8(thisx, game_play);
}

void aHWN_actor_init(Actor* thisx, Game_Play* game_play) {
    common_data.clip.unk_040->unk_CC(thisx, game_play);
}

void func_809A5178_jp(Halloween_Npc*, s32);
s32 aHWN_set_request_act(Halloween_Npc* actor, u8 prio, u8 idx,
                     u8 type, u16 obj, s16 x, s16 z) {
    s32 result = FALSE;

    if (prio >= actor->act_priority) {
        u16 args[6];

        bzero(args, sizeof(args));
        args[0] = obj;
        args[2] = x;
        args[3] = z;
        args[5] = 70;

        actor->act_priority = prio;
        actor->act_idx = idx;
        actor->act_type = type;
        mem_copy(actor->request_args, (u8*)args, sizeof(args));
        result = TRUE;
    }

    return result;
}

void func_809A4928_jp(Actor* thisx, Game_Play* game_play) {
    common_data.clip.unk_040->unk_D0(thisx, game_play);
}

s32 aHWN_get_trick_type(void) {
    s32 count = 0;
    s32 indices[mPr_POCKETS_SLOT_COUNT];
    u16* pocket = common_data.privateInfo->inventory.pockets;
    s32 i;
    s32 result = 0;

    for (i = 0; i < mPr_POCKETS_SLOT_COUNT; i++) {
        switch ((*pocket & 0xF000) >> 12) {
            case 1:
                if ((mPr_GET_ITEM_COND(
                        common_data.privateInfo->inventory.item_conditions,
                        i) & 2) == 0) {
                    s32 furniture = (*pocket - 0x1000) >> 2;

                    if (furniture != 0x127 && furniture != 0x131) {
                        indices[count++] = i;
                    }
                }
                break;

            case 2:
                if (((*pocket & 0x0F00) >> 8) != 2 &&
                    (mPr_GET_ITEM_COND(
                        common_data.privateInfo->inventory.item_conditions,
                        i) & 2) == 0) {
                    indices[count++] = i;
                }
                break;
        }

        pocket++;
    }

    if (count > 0 && fqrand() < 0.5f) {
        u16 newItem;

        mSP_SelectRandomItem_New(NULL, &newItem, 1, NULL, 0, 0, 11);
        mPr_SetPossessionItem(
            common_data.privateInfo,
            indices[(s32)(fqrand() * count)],
            newItem, 0);
        mDemo_Set_OrderValue(0, 0, 0xFD);
        result = 1;
    }

    return result;
}

void func_809A4AF0_jp(Halloween_Npc* actor, s32 msg) {
    MessageWindow* window = mMsg_Get_base_window_p();
    s32 looks = mNpc_GetLooks(actor->talk_info->npc_id);
    func_8009D620_jp(window);
    func_8009E658_jp(window, looks * 6 + msg);
    func_8009E9C0_jp(window);
    func_8009E9F8_jp(window);
}

void func_809A4B70_jp(Halloween_Npc* actor, Game_Play* game_play) {
    s32 looks = mNpc_GetLooks(actor->talk_info->npc_id);
    s32 msg = 0x98B + looks * 6;

    func_8009DBA4_jp(mMsg_Get_base_window_p(), msg);
    func_809A5178_jp(actor, 1);
}

extern s32 func_8009E908_jp(MessageWindow*);
void func_809A4BD0_jp(Halloween_Npc* actor, Game_Play* play) {
    MessageWindow* window = mMsg_Get_base_window_p();
    if (mDemo_Get_OrderValue(4, 9) != 0 && func_8009E908_jp(window) == 1) {
        s32 next;
        if (mChoice_Get_ChoseNum(mChoice_Get_base_window_p()) == 0) {
            func_8009D4F0_jp(window);
            next = 2;
        } else {
            next = 7;
        }
        func_809A5178_jp(actor, next);
        mDemo_Set_OrderValue(4, 9, 0);
    }
}

void func_809A4C64_jp(Halloween_Npc* actor, Game_Play* game_play) {
    MessageWindow* window = mMsg_Get_base_window_p();
    if (func_8009D274_jp(window) == 1) {
        mSM_open_submenu(&game_play->submenu, 1, 6, 0);
        func_8009E9E8_jp(window);
        func_809A5178_jp(actor, 3);
    }
}

void aHWN_menu_close_wait_talk_proc(Halloween_Npc* actor, Game_Play* play) {
    Submenu* submenu = &play->submenu;
    u16 item;
    s32 next;
    s32 removeItem;

    if (submenu->unk_DC == FALSE) {
        removeItem = TRUE;
        item = submenu->unk_E0;
        actor->received_item = item;

        if (item == 0) {
            next = 7;
            func_809A4AF0_jp(actor, 0x98C);
            removeItem = FALSE;
        } else if (item != 0x2806) {
            if (((item & 0xF000) >> 12) == 2 &&
                ((item & 0x0F00) >> 8) == 2) {
                removeItem = FALSE;
            }

            next = 4;
            mDemo_Set_OrderValue(4, 1, 3);
        } else {
            next = 10;
            func_809A4AF0_jp(actor, 0x98F);
        }

        if (removeItem == TRUE) {
            mPr_SetPossessionItem(common_data.privateInfo,
                                  submenu->unk_DF, 0, 0);
        }

        func_809A5178_jp(actor, next);
    }
}

void func_809A4DC8_jp(Halloween_Npc* actor, Game_Play* game_play) {
    if (common_data.clip.handoverClip->master == NULL) {
        s32 next = 7;
        u16 item = actor->received_item;
        s32 msg = 0x98E;

        if (((item & 0xF000) >> 12) == 2 &&
            ((item & 0xF00) >> 8) == 2) {
            mDemo_Set_OrderValue(4, 1, 0);
            msg = 0x990;
            next = 5;
        }

        func_809A4AF0_jp(actor, msg);
        func_809A5178_jp(actor, next);
    }
}

void func_809A4E58_jp(Halloween_Npc* actor, Game_Play* game_play) {
    if (mDemo_Get_OrderValue(4, 1) == 2) {
        mDemo_Set_OrderValue(5, 0, actor->received_item);
        mDemo_Set_OrderValue(5, 1, 7);
        mDemo_Set_OrderValue(5, 2, 1);
        func_8009E9E8_jp(mMsg_Get_base_window_p());
        func_809A5178_jp(actor, 6);
    }
}

void func_809A4EDC_jp(Halloween_Npc* actor, Game_Play* play) {
    if (mDemo_Get_OrderValue(4, 1) == 0 && common_data.clip.handoverClip->master == NULL) {
        func_8009E9F8_jp(mMsg_Get_base_window_p());
        func_809A5178_jp(actor, 7);
    }
}

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/actors/ovl_Halloween_Npc/ac_halloween_npc/func_809A4F3C_jp.s")

void func_809A4FE4_jp(Halloween_Npc* actor, Game_Play* game_play) {
    if ((mPlib_get_player_actor_main_index(game_play) == 0x63) != FALSE) {
        func_809A5178_jp(actor, 9);
    } else {
        func_800B2B60_jp(game_play, 0x2411, 0);
    }
}

/* GameCube aHWN_trick_chg_cloth_end_wait_talk_proc; preserve native N64 constants and flow. */
void func_809A503C_jp(Halloween_Npc* actor, Game_Play* game_play) {
    MessageWindow* window;
    s32 looks;
    s32 mainIndex = mPlib_get_player_actor_main_index(game_play);

    if ((mainIndex == 0x63) == FALSE) {
        window = mMsg_Get_base_window_p();
        looks = mNpc_GetLooks(actor->talk_info->npc_id);

        func_8009E9F8_jp(window);
        func_8009E658_jp(window, looks * 6 + 0x98D);
        func_809A5178_jp(actor, 12);
    }
}

void func_809A50C4_jp(Halloween_Npc* actor, Game_Play* play) {
    if (mDemo_Get_OrderValue(4, 1) == 3 && common_data.clip.handoverClip->master != NULL) {
        func_8009E9E8_jp(mMsg_Get_base_window_p());
        func_809A5178_jp(actor, 11);
    }
}

void func_809A5128_jp(Halloween_Npc* actor, Game_Play* play) {
    if (common_data.clip.handoverClip->master == NULL) {
        func_8009E9F8_jp(mMsg_Get_base_window_p());
        func_809A5178_jp(actor, 12);
    }
}

void func_809A5178_jp(Halloween_Npc* actor, s32 idx) {
    actor->talk_proc = D_809A5888_jp[idx];
}

void func_809A5194_jp(Actor* thisx) {
    mDemo_Set_msg_num(0x98A);
    mDemo_Set_talk_turn(1);
    func_809A5178_jp((Halloween_Npc*)thisx, 0);
}

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/actors/ovl_Halloween_Npc/ac_halloween_npc/func_809A51CC_jp.s")

void func_809A52CC_jp(Actor* thisx) {
    Halloween_Npc* actor = (Halloween_Npc*)thisx;
    mDemo_Set_msg_num(mNpc_GetLooks(actor->talk_info->npc_id) + 0x9AF);
    func_809A5178_jp(actor, 12);
}

void func_809A530C_jp(Actor* thisx, Game_Play* game_play) {
    mDemo_Request(7, thisx, func_809A52CC_jp);
}

s32 func_809A5340_jp(Actor* thisx, Game_Play* game_play) {
    mDemo_Set_ListenAble();
    return 1;
}

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/actors/ovl_Halloween_Npc/ac_halloween_npc/func_809A536C_jp.s")

/* GameCube aHWN_approach; preserve native N64 constants and flow. */
void func_809A53F0_jp(Halloween_Npc* actor, Game_Play* game_play) {
    Actor* talk = mDemo_Get_talk_actor();

    if ((talk != NULL && talk != &actor->actor) ||
        (actor->actor.blockX != game_play->unk_00E4 ||
         actor->actor.blockZ != game_play->unk_00E5)) {
        func_809A55C0_jp(actor, game_play, 1);
    } else if (actor->step == 255) {
        func_809A55C0_jp(actor, game_play, 0);
    }
}

/* GameCube aHWN_approach_wait; preserve native N64 constants and flow. */
void func_809A5470_jp(Halloween_Npc* actor, Game_Play* game_play) {
    if (mDemo_Get_talk_actor() == NULL &&
        actor->actor.blockX == game_play->unk_00E4 &&
        actor->actor.blockZ == game_play->unk_00E5) {
        func_809A55C0_jp(actor, game_play, 0);
    } else if (actor->step == 255) {
        func_809A55C0_jp(actor, game_play, 1);
    }
}

void func_809A54E8_jp(Halloween_Npc* actor, Game_Play* game_play) {
    actor->action_proc(actor, game_play);
}

void func_809A550C_jp(Halloween_Npc* actor, Game_Play* game_play) {
    func_809A55C0_jp(actor, game_play, 0);
    actor->hide_request = 0;
    actor->interrupt_flags = 12;
    actor->demo_flg = 2;
}

void func_809A5548_jp(Halloween_Npc* actor, Game_Play* game_play) {
    func_809A4884_jp(actor, 4, 2, 2, 1, 0, 0);
}

void func_809A5584_jp(Halloween_Npc* actor, Game_Play* game_play) {
    func_809A4884_jp(actor, 4, 0, 2, 1, 0, 0);
}

void func_809A55C0_jp(Halloween_Npc* actor, Game_Play* game_play, s32 idx) {
    HalloweenThinkInfo* info;
    actor->action = idx;
    info = &D_809A58BC_jp[idx];
    actor->action_proc = info->action;
    actor->talk_request = info->talk;
    actor->talk_range = info->range;
    info->init(actor, game_play);
}

void func_809A5610_jp(Actor* thisx, Game_Play* game_play, s32 idx) {
    D_809A58DC_jp[idx](thisx, game_play);
}

void func_809A5640_jp(Halloween_Npc* actor, Game_Play* game_play) {
    common_data.clip.unk_040->unk_110(&actor->actor, game_play, D_809A58E4_jp[actor->think_index], 0);
}

void func_809A5680_jp(Halloween_Npc* actor, Game_Play* game_play) {
    s32 idx = 1;
    actor->think_proc = func_809A5610_jp;
    if (actor->animal->isHome == 1) idx = 0;
    actor->think_index = idx;
    func_809A5640_jp(actor, game_play);
}

/* GameCube aHWN_schedule_main_proc; preserve native N64 constants and flow. */
void func_809A56C8_jp(Halloween_Npc* actor, Game_Play* game_play) {
    if (actor->talk_done == 1) {
        if (actor->think_index != 2) {
            actor->think_index++;
        }

        func_809A5640_jp(actor, game_play);
    } else if (actor->waiting == 1) {
        if (common_data.clip.unk_040->unk_110(
                &actor->actor, game_play, -1, 1) == 0) {
            if (actor->step == 255) {
                actor->waiting = 0;
                func_809A5640_jp(actor, game_play);
            }
        } else {
            actor->act_priority = 4;
        }
    } else {
        if (common_data.clip.unk_040->unk_110(
                &actor->actor, game_play, -1, 1) == 0) {
            common_data.clip.unk_040->unk_110(
                &actor->actor, game_play, -1, 2);
        } else {
            actor->act_priority = 4;
            actor->waiting = 1;
        }
    }
}

void func_809A57E0_jp(Actor* thisx, Game_Play* game_play, s32 idx) {
    D_809A58F0_jp[idx](thisx, game_play);
}

void func_809A5810_jp(Actor* thisx, Game_Play* game_play) {
    common_data.clip.unk_040->unk_E4(thisx, game_play);
}
