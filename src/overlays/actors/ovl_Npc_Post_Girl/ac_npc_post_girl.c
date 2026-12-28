#include "ac_npc_post_girl.h"
#include "libc/stddef.h"
#include "../ovl_HandOverItem/ac_handOverItem.h"
#include "m_lib.h"
#include "6B3DC0.h"
#include "m_actor_dlftbls.h"
#include "m_object.h"
#include "m_common_data.h"
#include "m_demo.h"
#include "m_msg_main.h"
#include "m_mail.h"
#include "m_cpak.h"
#include "s_cpak.h"
#include "padmgr.h"
#include "6DA460.h"
#include "m_event.h"
#include "unknown_structs.h"
#include "overlays/gamestates/ovl_play/m_play.h"
void func_8009E9E8_jp(MessageWindow*);
Choice* mChoice_Get_base_window_p(void);

/* Established GameCube roles, retaining original N64 linker symbols. */
#define aPG_Set_continue_msg_num func_809C3580_jp
#define aPG_ChangeMsgData func_809C35C0_jp
#define aPG_set_mail_address func_809C360C_jp
#define aPG_set_post_status func_809C3708_jp
#define aPG_office_space_check func_809C3770_jp
#define aPG_refuse_msg_end_wait func_809C3EC0_jp
#define aPG_msg_win_close_wait func_809C3FEC_jp
#define aPG_repay_after func_809C419C_jp
#define aPG_refuse_demo_after func_809C3F0C_jp
#define aPG_refuse_after_msg_end_wait func_809C3F94_jp
#define aPG_repay_before func_809C403C_jp
#define aPG_card_err_otherland func_809C42D4_jp
#define aPG_loop_check func_809C4914_jp

/* Native target ABI checks. These fields are shared by the conversation states. */
typedef char PostGirlSizeCheck[(sizeof(Npc_Post_Girl) == 0x958) ? 1 : -1];
typedef char PostGirlDestinationCheck[(offsetof(Npc_Post_Girl, destinationResult) == 0x949) ? 1 : -1];
typedef char PostGirlMessageCheck[(offsetof(Npc_Post_Girl, msgNo) == 0x954) ? 1 : -1];
typedef char PostGirlHandoverClipCheck[(offsetof(HandoverClip, master) == 0x10) ? 1 : -1];
void aPG_actor_ct(Actor* thisx, Game_Play* game_play);
void aPG_actor_dt(Actor* thisx, Game_Play* game_play);
void aPG_actor_init(Actor* thisx, Game_Play* game_play);
void aPG_actor_save(Actor* thisx, Game_Play* game_play);

#if 0
ActorProfile Npc_Post_Girl_Profile = {
    /* */ ACTOR_NPC_POST_GIRL,
    /* */ ACTOR_PART_NPC,
    /* */ 0,
    /* */ 0xD003,
    /* */ GAMEPLAY_KEEP,
    /* */ sizeof(Npc_Post_Girl),
    /* */ aPG_actor_ct,
    /* */ aPG_actor_dt,
    /* */ aPG_actor_init,
    /* */ (void*)none_proc1,
    /* */ aPG_actor_save,
};
#endif

extern struct_809AEFA4 D_809C5024_jp;
void func_809C4E74_jp(Npc_Post_Girl*, Game_Play*, s32);
void aPG_actor_ct(Actor* thisx, Game_Play* game) {
    Npc_Post_Girl* post = (Npc_Post_Girl*)thisx;
    Game_Play* play = game;
    if (common_data.clip.unk_040->unk_BC(thisx, game) == TRUE) {
        s32 offset;
        common_data.clip.unk_040->unk_C0(thisx, game, &D_809C5024_jp);
        thisx->unk_144 = 85.0f;
        offset = thisx->fgName;
        offset = offset != 0xD003;
        post->messageOffset = offset;
        thisx->world.pos.x -= 20.0f;
        post->setupAction = func_809C4E74_jp;
        post->unk_950 = Actor_info_name_search(&play->actorInfo, 0x52, 0);
    }
}

void aPG_actor_save(Actor* thisx, Game_Play* game_play) {
    common_data.clip.unk_040->unk_C8(thisx, game_play);
}

void aPG_actor_dt(Actor* thisx, Game_Play* game_play) {
    Npc_Post_Girl* post = (Npc_Post_Girl*)thisx;
    if (post->isDeskFull == TRUE) {
        *(u8*)((u8*)&common_data + 0x10A6A) = TRUE;
    }
    common_data.clip.unk_040->unk_C4(thisx, game_play);
}

void aPG_actor_init(Actor* thisx, Game_Play* game_play) {
    common_data.clip.unk_040->unk_CC(thisx, game_play);
}

void aPG_Set_continue_msg_num(Npc_Post_Girl* post, s32 msg) {
    func_8009DBA4_jp(mMsg_Get_base_window_p(), post->messageOffset + msg);
}

void aPG_ChangeMsgData(Npc_Post_Girl* post, s32 msg) {
    extern void func_8009E658_jp(MessageWindow*, s32);
    extern void func_8009E9C0_jp(MessageWindow*);
    MessageWindow* window = mMsg_Get_base_window_p();
    func_8009E658_jp(window, post->messageOffset + msg);
    func_8009E9C0_jp(window);
}

void aPG_set_mail_address(u8* name) {
    mMsg_Set_free_str(mMsg_Get_base_window_p(), 0, name, 6);
}

/* GameCube aPG_set_loan_balance, native N64 decimal formatting. */
void func_809C3644_jp(void) {
    char str[6];
    u32 loan;
    s32 length;
    mFont_UnintToString(str, common_data.privateInfo->inventory.loan % 999999, 10, 1, 0);
    mMsg_Set_free_str(mMsg_Get_base_window_p(), 2, (u8*)str, 6);
    loan = common_data.privateInfo->inventory.loan / 1000000;
    if (loan != 0) {
        mFont_UnintToString(str, loan, 10, 1, 0);
        length = 6;
    } else {
        length = 0;
    }
    mMsg_Set_free_str(mMsg_Get_base_window_p(), 1, (u8*)str, length);
}

void aPG_set_post_status(Npc_Post_Girl* post) {
    extern void func_809C3644_jp(void);
    s32 status = 0;
    if (mPO_get_keep_mail_sum() >= 5) {
        status = 1;
    }
    if (!mEv_CheckFirstJob() && *(s32*)((u8*)common_data.privateInfo + 0x3C) != 0) {
        status |= 2;
        func_809C3644_jp();
    }
    post->status = status;
}

void aPG_office_space_check(Npc_Post_Girl* post, Game_Play* game_play) {
    extern void aPG_set_post_status(Npc_Post_Girl*);
    extern s32 D_809C5040_jp[];
    extern s32 D_809C5048_jp[];
    s32 result = 0;
    aPG_set_post_status(post);
    if (post->status & 1) {
        post->isDeskFull = TRUE;
        result = 1;
    }
    aPG_Set_continue_msg_num(post, D_809C5040_jp[result]);
    post->setupAction(post, game_play, D_809C5048_jp[result]);
}

/* GameCube aPG_check_destination_mailbox. */
s32 func_809C37F8_jp(s32 idx) {
    Mail_c* mailbox = common_data.save.homes[idx].mailbox;
    s32 res = FALSE;
    if (mMl_chk_mail_free_space(mailbox, HOME_MAILBOX_SIZE) != -1) {
        res = TRUE;
    }
    return res;
}

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/actors/ovl_Npc_Post_Girl/ac_npc_post_girl/func_809C3868_jp.s")

s32 func_809C3938_jp(s32 status) {
    s32 msg = 0x8E9;

    switch (status) {
        case 0:
            if (!func_8007A080_jp()) {
                msg = 0x1BDB;
            } else {
                msg = 0x8E7;
            }
            break;

        case 1:
            msg = 0x1BD3;
            break;

        case 2:
            msg = 0x8EB;
            break;

        case 3:
        case 4:
        case 5:
            break;
        case 6:
            msg = 0x1BD9;
            break;
    }

    return msg;
}

s32 func_809C39AC_jp(Npc_Post_Girl* post) {
    s32 nextAction = 18;
    s32 status;
    s32 msg;

    status = func_80079D00_jp();
    msg = func_809C3938_jp(status);

    aPG_Set_continue_msg_num(post, msg);
    post->msgNo = msg;

    switch (status) {
        case 0:
            if (!func_8007A080_jp()) {
                nextAction = 25;
            }
            break;

        case 2:
            nextAction = 22;
            break;

        case 3:
        case 4:
            nextAction = 20;
            break;

        case 6:
            nextAction = 22;
            break;
    }

    return nextAction;
}

/* Route original Controller Pak status to both message and action state. */
void func_809C3A54_jp(s32* nextAction, s32* action, Npc_Post_Girl* post) {
    extern s32 func_80079D00_jp(void);
    extern s32 func_8007A080_jp(void);
    extern s32 func_809C3938_jp(s32);
    extern void func_8009E9F8_jp(MessageWindow*);
    extern void func_8009E9C0_jp(MessageWindow*);
    extern void func_8009E9E8_jp(MessageWindow*);
    MessageWindow* window = mMsg_Get_base_window_p();
    s32 status = func_80079D00_jp();
    s32 msg;
    *nextAction = 18;
    *action = 2;
    func_8009E9F8_jp(window);
    func_8009E9C0_jp(window);
    msg = func_809C3938_jp(status);
    aPG_ChangeMsgData(post, msg);
    post->msgNo = msg;
    switch (status) {
        case 0:
            if (!func_8007A080_jp()) {
                *nextAction = 25;
            } else {
                *nextAction = 18;
            }
            break;
        case 1: *nextAction = 18; break;
        case 2: *nextAction = 22; break;
        case 3:
        case 4:
            *action = 21;
            func_8009E9E8_jp(window);
            break;
        case 6: *nextAction = 22; break;
    }
}

s32 func_809C3B60_jp(Npc_Post_Girl* post) {
    extern void func_8009E9F8_jp(MessageWindow*);
    extern void func_8009E9C0_jp(MessageWindow*);
    extern s32 func_809C39AC_jp(Npc_Post_Girl*);
    MessageWindow* msg = mMsg_Get_base_window_p();
    func_8009E9F8_jp(msg);
    func_8009E9C0_jp(msg);
    return func_809C39AC_jp(post);
}

s32 func_809C3BA0_jp(void) {
    PakInfo* pak = mCPk_get_pkinfo();
    OSMesgQueue* queue = padmgr_LockSerialMesgQ();
    s32 result = sCPk_RepairID(&pak->pfsInfo);
    padmgr_UnlockSerialMesgQ(queue);
    return result;
}

/* GameCube aPG_ask_for_business, original N64 action indices. */
void func_809C3BE8_jp(Npc_Post_Girl* post, Game_Play* play) {
    extern s32 func_8009E908_jp(MessageWindow*);
    s32 ready = mDemo_Get_OrderValue(4, 9);
    if (ready != 0 && func_8009E908_jp(mMsg_Get_base_window_p()) == TRUE) {
        s32 choice = mChoice_Get_ChoseNum(mChoice_Get_base_window_p());
        s32 action = -1;
        if (!(post->status & 2) && choice > 0) {
            choice++;
        }
        switch (choice) {
            case 0:
                if (post->status & 1) {
                    post->isDeskFull = TRUE;
                    action = 1;
                } else {
                    action = 29;
                }
                break;
            case 1: action = 11; break;
            case 2: action = 16; break;
            case 3: action = 1; break;
        }
        if (action >= 0) {
            mDemo_Set_OrderValue(4, 9, 0);
            post->setupAction(post, play, action);
        }
    }
}

void func_809C3CF8_jp(Npc_Post_Girl* post, Game_Play* game_play) {
    extern void func_8009E9F8_jp(MessageWindow*);
    MessageWindow* msg = mMsg_Get_base_window_p();
    if (mMsg_Check_not_series_main_wait(msg) == 1) {
        func_8009E9F8_jp(msg);
        post->setupAction(post, game_play, post->nextAction);
    }
}

void func_809C3D58_jp(Npc_Post_Girl* post, Game_Play* game_play) {
    if ((*(u8**)((u8*)&common_data + 0x10094))[0xC] == 2) {
        mDemo_Set_OrderValue(4, 1, 8);
        post->setupAction(post, game_play, 4);
    }
}

void func_809C3DBC_jp(Npc_Post_Girl* post, Game_Play* game_play) {
    if (post->unk_7C5 == 5) {
        *(u8*)((u8*)post->unk_950 + 0x175) = 1;
        post->setupAction(post, game_play, 2);
    }
}

void func_809C3E00_jp(Npc_Post_Girl* post, Game_Play* game_play) {
    extern s32 func_8009E908_jp(MessageWindow*);
    extern void aPG_office_space_check(Npc_Post_Girl*, Game_Play*);
    if (func_8009E908_jp(mMsg_Get_base_window_p()) == 1) {
        aPG_office_space_check(post, game_play);
    }
}

void func_809C3E44_jp(Npc_Post_Girl* post, Game_Play* game_play) {
    if ((*(u8**)((u8*)&common_data + 0x10094))[0xC] == 2) {
        post->setupAction(post, game_play, 7);
    }
}

void func_809C3E84_jp(Npc_Post_Girl* post, Game_Play* game_play) {
    if (post->unk_7C5 != 13) {
        post->nextAction = 8;
        post->setupAction(post, game_play, 2);
    }
}

void aPG_refuse_msg_end_wait(Npc_Post_Girl* post, Game_Play* game_play) {
    if (mDemo_Get_OrderValue(4, 1) == 13) {
        post->setupAction(post, game_play, 9);
    }
}

void aPG_refuse_demo_after(Npc_Post_Girl* post, Game_Play* play) {
    extern void func_8009E9F8_jp(MessageWindow*);
    s32 msg;
    if (common_data.clip.handoverClip->master == NULL) {
        switch (post->destinationResult) {
            case 2: msg = 0x2DDA; break;
            case 3: msg = 0x2DDE; break;
            default: msg = 0x2DDC; break;
        }
        aPG_ChangeMsgData(post, msg);
        post->setupAction(post, play, 10);
        func_8009E9F8_jp(mMsg_Get_base_window_p());
    }
}

void aPG_refuse_after_msg_end_wait(Npc_Post_Girl* post, Game_Play* play) {
    extern s32 func_8009E908_jp(MessageWindow*);
    if (mDemo_Get_OrderValue(4, 9) && func_8009E908_jp(mMsg_Get_base_window_p()) == TRUE) {
        aPG_office_space_check(post, play);
    }
}

extern s32 func_8009D274_jp(MessageWindow*);
void aPG_msg_win_close_wait(Npc_Post_Girl* actor, Game_Play* play) {
    if (func_8009D274_jp(mMsg_Get_base_window_p()) == 1) {
        actor->setupAction(actor, play, actor->action + 1);
    }
}

void aPG_repay_before(Npc_Post_Girl* post, Game_Play* play) {
    extern s32 func_8009DBB0_jp(MessageWindow*);
    extern s32 func_8009E908_jp(MessageWindow*);
    MessageWindow* msg = mMsg_Get_base_window_p();
    s32 no = 0x8D3 + post->messageOffset;
    if (func_8009DBB0_jp(msg) == no && func_8009E908_jp(msg) == TRUE) {
        post->setupAction(post, play, 12);
    }
}

/* GameCube aPG_repay_menu_close_wait. */
void func_809C40B4_jp(Npc_Post_Girl* post, Game_Play* play) {
    extern s32 D_809C5050_jp[];
    extern s32 D_809C505C_jp[];
    extern void func_8009E9C0_jp(MessageWindow*);
    Submenu* submenu = &play->submenu;
    if (submenu->unk_DC == 0) {
        s32 nextMsg = 0;
        s32 nextAction = 0;
        aPG_set_post_status(post);
        if (post->unk_94C == common_data.privateInfo->inventory.loan) {
            nextMsg = 1;
            nextAction = 1;
        } else if (post->status & 2) {
            nextMsg = 2;
        } else {
            common_data.paymentType = 2;
        }
        aPG_ChangeMsgData(post, D_809C5050_jp[nextMsg]);
        func_8009E9C0_jp(mMsg_Get_base_window_p());
        post->nextAction = 15;
        post->setupAction(post, play, D_809C505C_jp[nextAction]);
    }
}

void aPG_repay_after(Npc_Post_Girl* post, Game_Play* game_play) {
    extern s32 func_8009E908_jp(MessageWindow*);
    if (func_8009E908_jp(mMsg_Get_base_window_p()) == 1) {
        post->setupAction(post, game_play, 0);
    }
}

/* Native card operation: unlock message continuation, then route the result. */
void func_809C41EC_jp(Npc_Post_Girl* post, Game_Play* play) {
    extern void func_8009E9E8_jp(MessageWindow*);
    extern s32 func_8009DBB0_jp(MessageWindow*);
    extern s32 func_809C39AC_jp(Npc_Post_Girl*);
    MessageWindow* msg = mMsg_Get_base_window_p();
    s32 ready = mDemo_Get_OrderValue(4, 9);
    s32 no = post->messageOffset + 0x1BE7;
    if (func_8009DBB0_jp(msg) == no) {
        func_8009E9E8_jp(msg);
    }
    if (ready) {
        post->nextAction = func_809C39AC_jp(post);
        post->setupAction(post, play, 17);
    }
}

void func_809C4284_jp(Npc_Post_Girl* post, Game_Play* game_play) {
    if (mDemo_Get_OrderValue(4, 9) == 2) {
        post->setupAction(post, game_play, post->nextAction);
    }
}

void aPG_card_err_otherland(Npc_Post_Girl* post, Game_Play* play) {
    extern s32 func_8009DBB0_jp(MessageWindow*);
    s32 no = post->msgNo + post->messageOffset;
    if (func_8009DBB0_jp(mMsg_Get_base_window_p()) == no) {
        post->setupAction(post, play, 19);
    }
}

/* Native counterpart of aPG_card_save_menu_close_wait. */
void func_809C4338_jp(Npc_Post_Girl* post, Game_Play* play) {
    extern void func_8009E9C0_jp(MessageWindow*);
    Submenu* submenu = &play->submenu;
    if (submenu->unk_DC == 0) {
        s32 msg;
        if (submenu->unk_DF == 0) {
            msg = 0x1BD5;
        } else {
            msg = 0x8E9;
        }
        aPG_ChangeMsgData(post, msg);
        func_8009E9C0_jp(mMsg_Get_base_window_p());
        post->msgNo = msg;
        post->nextAction = 18;
        post->setupAction(post, play, 2);
    }
}

/* Original Controller Pak choice routes and refusal message. */
void func_809C43CC_jp(Npc_Post_Girl* post, Game_Play* play) {
    extern s32 func_8009DBB0_jp(MessageWindow*);
    extern s32 func_8009E908_jp(MessageWindow*);
    MessageWindow* msg = mMsg_Get_base_window_p();
    s32 no1 = post->messageOffset + 0x8EB;
    s32 no2 = post->messageOffset + 0x1BD9;
    s32 no = func_8009DBB0_jp(msg);
    if (no == no1 || no == no2) {
        if (func_8009E908_jp(msg) == TRUE) {
            s32 action = -1;
            switch (mChoice_Get_ChoseNum(mChoice_Get_base_window_p())) {
                case 0: action = 23; break;
                case 1: post->msgNo = 0x8ED; action = 18; break;
            }
            if (action != -1) {
                post->setupAction(post, play, action);
            }
        }
    }
}

void func_809C44A0_jp(Actor* actor, Game_Play* play) {
    Npc_Post_Girl* post = (Npc_Post_Girl*)actor;
    s32 nextAction;
    s32 action;
    Submenu* submenu = &play->submenu;
    if (submenu->unk_DC == 0) {
        func_809C3A54_jp(&nextAction, &action, post);
        post->nextAction = nextAction;
        post->setupAction(post, play, action);
    }
}

/* Original Controller Pak retry/cancel branch. */
void func_809C4500_jp(Npc_Post_Girl* post, Game_Play* play) {
    extern s32 func_8009DBB0_jp(MessageWindow*);
    extern s32 func_8009E908_jp(MessageWindow*);
    MessageWindow* msg = mMsg_Get_base_window_p();
    s32 no = post->msgNo + post->messageOffset;
    if (func_8009DBB0_jp(msg) == no) {
        if (func_8009E908_jp(msg) == TRUE) {
            s32 action = -1;
            switch (mChoice_Get_ChoseNum(mChoice_Get_base_window_p())) {
                case 0: action = 26; break;
                case 1: post->msgNo = 0x1BDF; action = 18; break;
            }
            if (action != -1) {
                post->setupAction(post, play, action);
            }
        }
    }
}

void func_809C45C8_jp(Npc_Post_Girl* post, Game_Play* game_play) {
    if (mDemo_Get_OrderValue(4, 9)) {
        post->setupAction(post, game_play, 0x1B);
    }
}

/* Original Pak repair result: no changes to the actual repair routine. */
void func_809C4610_jp(Npc_Post_Girl* post, Game_Play* play) {
    extern s32 func_80079D00_jp(void);
    extern s32 func_8007A080_jp(void);
    extern void func_8009E9F8_jp(MessageWindow*);
    s32 msg = 0x1BE1;
    s32 action = 28;
    if (func_809C3BA0_jp() == FALSE) {
        if (func_80079D00_jp() == 0 && func_8007A080_jp() == TRUE) {
            msg = 0x1BE5;
            action = 18;
        } else {
            msg = 0x1BE3;
            action = 25;
        }
    }
    aPG_Set_continue_msg_num(post, msg);
    post->msgNo = msg;
    func_8009E9F8_jp(mMsg_Get_base_window_p());
    post->setupAction(post, play, action);
}

void func_809C46C8_jp(Npc_Post_Girl* post, Game_Play* game_play) {
    if (mDemo_Get_OrderValue(4, 9)) {
        post->setupAction(post, game_play, func_809C3B60_jp(post));
    }
}

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/actors/ovl_Npc_Post_Girl/ac_npc_post_girl/func_809C471C_jp.s")

extern s32 func_8009E908_jp(MessageWindow*);
void func_809C4884_jp(Npc_Post_Girl* actor, Game_Play* play) {
    if (func_8009E908_jp(mMsg_Get_base_window_p()) == 1) {
        s32 action = -1;
        switch (mChoice_Get_ChoseNum(mChoice_Get_base_window_p())) {
            case 0: action = 0x1D; break;
            case 1: action = 1; break;
        }
        if (action != -1) {
            actor->setupAction(actor, play, action);
        }
    }
}

void aPG_loop_check(Npc_Post_Girl* post, Game_Play* play) {
    extern s32 func_8009E908_jp(MessageWindow*);
    s32 ready = mDemo_Get_OrderValue(4, 9);
    if (ready && func_8009E908_jp(mMsg_Get_base_window_p()) == TRUE) {
        s32 action = -1;
        switch (mChoice_Get_ChoseNum(mChoice_Get_base_window_p())) {
            case 0: action = 29; break;
            case 1: func_809C3580_jp(post, 0x8B3); action = 1; break;
        }
        if (action != -1) {
            mDemo_Set_OrderValue(4, 9, 0);
            post->setupAction(post, play, action);
        }
    }
}

void func_809C49D8_jp(Npc_Post_Girl* post UNUSED, Game_Play* game_play UNUSED) {
    mDemo_Set_OrderValue(4, 9, 0);
}

void func_809C4A08_jp(Npc_Post_Girl* post UNUSED, Game_Play* game_play UNUSED) {
    extern void func_8009D5CC_jp(MessageWindow*, s32);
    func_8009D5CC_jp(mMsg_Get_base_window_p(), 1);
}

void func_809C4A3C_jp(Npc_Post_Girl* post, Game_Play* game_play UNUSED) {
    post->timer = 0x2C;
    mDemo_Set_OrderValue(4, 1, 9);
}

void func_809C4A74_jp(Npc_Post_Girl* post, Game_Play* game_play UNUSED) {
    extern s32 D_809C5088_jp[];
    extern void func_8009E9C0_jp(MessageWindow*);
    extern void func_8009E9F8_jp(MessageWindow*);
    MessageWindow* msg = mMsg_Get_base_window_p();
    aPG_ChangeMsgData(post, D_809C5088_jp[post->destinationResult]);
    func_8009E9C0_jp(msg);
    func_8009E9F8_jp(msg);
    post->timer = -1;
}

void func_809C4AD4_jp(Npc_Post_Girl* post UNUSED, Game_Play* game_play UNUSED) {
    extern void func_8009E9E8_jp(MessageWindow*);
    func_8009E9E8_jp(mMsg_Get_base_window_p());
}

void func_809C4B04_jp(Npc_Post_Girl* post UNUSED, Game_Play* game_play UNUSED) {
    mDemo_Set_OrderValue(4, 9, 0);
}

void func_809C4B34_jp(Npc_Post_Girl* post UNUSED, Game_Play* game_play UNUSED) {
    extern void func_8009D510_jp(MessageWindow*);
    func_8009D510_jp(mMsg_Get_base_window_p());
}

/* GameCube aPG_repay_menu_close_wait_init, native pocket scan. */
void func_809C4B64_jp(Npc_Post_Girl* post, Game_Play* play) {
    s32 i;
    for (i = 0; i < mPr_POCKETS_SLOT_COUNT; i++) {
        if (common_data.privateInfo->inventory.pockets[i] != 0) {
            break;
        }
    }
    mSM_open_submenu(&play->submenu, SUBMENU_PROGRAM_7, 0, 0);
    post->unk_94C = common_data.privateInfo->inventory.loan;
}

void func_809C4BD4_jp(Npc_Post_Girl* post, Game_Play* game_play) {
    post->nextAction = 15;
    func_809C4A08_jp(post, game_play);
}

void func_809C4BF8_jp(Npc_Post_Girl* post, Game_Play* game_play UNUSED) {
    extern s32 D_809C5098_jp[];
    aPG_Set_continue_msg_num(post, D_809C5098_jp[post->status]);
}

void func_809C4C2C_jp(Npc_Post_Girl* post UNUSED, Game_Play* game_play UNUSED) {
    mDemo_Set_OrderValue(4, 9, 0);
}

void func_809C4C5C_jp(Npc_Post_Girl* post UNUSED, Game_Play* game_play UNUSED) {
    extern void func_8009E9F8_jp(MessageWindow*);
    func_8009E9F8_jp(mMsg_Get_base_window_p());
}

void func_809C4C8C_jp(Npc_Post_Girl* post UNUSED, Game_Play* game_play) {
    Submenu* submenu = &game_play->submenu;
    mSM_open_submenu(submenu, 1, 14, 0);
    mMl_clear_mail(&submenu->mail);
}

void func_809C4CD4_jp(Npc_Post_Girl* post, Game_Play* play) {
    Submenu* submenu = &play->submenu;

    mSM_open_submenu(submenu, SUBMENU_PROGRAM_19, 1, 0);
    mMl_clear_mail(&submenu->mail);
    func_8009E9E8_jp(mMsg_Get_base_window_p());
}

void func_809C4D2C_jp(Npc_Post_Girl* post UNUSED, Game_Play* game_play UNUSED) {
    mDemo_Set_OrderValue(4, 9, 0);
}

void func_809C4D5C_jp(Npc_Post_Girl* post UNUSED, Game_Play* game_play UNUSED) {
    extern void func_8009E9E8_jp(MessageWindow*);
    func_8009E9E8_jp(mMsg_Get_base_window_p());
}

void func_809C4D8C_jp(Npc_Post_Girl* post UNUSED, Game_Play* game_play UNUSED) {
    mDemo_Set_OrderValue(4, 9, 0);
}

void func_809C4DBC_jp(Npc_Post_Girl* post UNUSED, Game_Play* game_play) {
    Submenu* submenu = &game_play->submenu;
    mSM_open_submenu(submenu, 1, 7, 0);
    mMl_clear_mail(&submenu->mail);
}

void func_809C4E04_jp(Npc_Post_Girl* post UNUSED, Game_Play* game_play UNUSED) {
    mDemo_Set_OrderValue(4, 1, 0);
    mDemo_Set_OrderValue(4, 9, 0);
}

void func_809C4E44_jp(Npc_Post_Girl* post, Game_Play* game_play, s32 action) {
    extern Npc_Post_GirlActionFunc D_809C50A8_jp[];
    D_809C50A8_jp[action](post, game_play);
}

void func_809C4E74_jp(Npc_Post_Girl* post, Game_Play* game_play, s32 action) {
    extern Npc_Post_GirlActionFunc D_809C512C_jp[];
    post->action = action;
    post->actionProc = D_809C512C_jp[action];
    func_809C4E44_jp(post, game_play, action);
}

void func_809C4EA8_jp(Actor* thisx) {
    extern void aPG_set_post_status(Npc_Post_Girl*);
    extern s32 D_809C51B0_jp[];
    Npc_Post_Girl* post = (Npc_Post_Girl*)thisx;
    aPG_set_post_status(post);
    mDemo_Set_msg_num(D_809C51B0_jp[post->status] + post->messageOffset);
}

void func_809C4EF4_jp(Actor* thisx, Game_Play* game_play UNUSED) {
    extern void func_809C4EA8_jp(Actor*);
    mDemo_Request(7, thisx, func_809C4EA8_jp);
}

s32 func_809C4F28_jp(Npc_Post_Girl* post, Game_Play* game_play) {
    post->setupAction(post, game_play, 0);
    mDemo_Set_ListenAble();
    return TRUE;
}

/* GameCube aPG_talk_end_chk. */
s32 func_809C4F5C_jp(Actor* actor, Game_Play* play) {
    Npc_Post_Girl* post = (Npc_Post_Girl*)actor;
    Game_Play* gamePlay = play;
    s32 res = FALSE;
    post->actionProc(post, gamePlay);
    if (mDemo_Get_talk_actor() != actor) {
        res = TRUE;
    }
    return res;
}

void func_809C4FA8_jp(Actor* thisx, Game_Play* game_play) {
    common_data.clip.unk_040->unk_D0(thisx, game_play);
}

void func_809C4FD4_jp(Actor* thisx, Game_Play* game_play) {
    common_data.clip.unk_040->unk_E4(thisx, game_play);
}
