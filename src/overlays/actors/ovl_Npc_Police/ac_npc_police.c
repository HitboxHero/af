#include "ac_npc_police.h"
#include "m_lib.h"
#include "m_actor_dlftbls.h"
#include "m_object.h"
#include "overlays/gamestates/ovl_play/m_play.h"
#include "m_field_info.h"
#include "m_name_table.h"

/* Preserve original linker symbols while using confirmed GameCube roles. */
#define aPOL_set_event_day_str func_809C19AC_jp
#define aPOL_talk_request func_809C1798_jp
#define aPOL_set_request_act func_809C1358_jp
#define aPOL_think_init_proc func_809C1550_jp
#define aPOL_think_proc func_809C1580_jp
#define aPOL_schedule_init_proc func_809C15B0_jp
#define aPOL_schedule_main_proc func_809C15F0_jp
#define aPOL_schedule_proc func_809C165C_jp
#define aPOL_check_player func_809C168C_jp
#define aPOL_set_force_talk_info_talk_request func_809C16D8_jp
#define aPOL_set_norm_talk_info_talk_request func_809C1704_jp
#define aPOL_talk_init func_809C181C_jp
#define aPOL_talk_end_chk func_809C18B4_jp
#define aPOL_set_npc_block_no_str func_809C190C_jp
#define aPOL_set_select_after_msg func_809C1B4C_jp
#define aPOL_check_select func_809C1C00_jp
#define aPOL_check_select2 func_809C1C6C_jp
#define aPOL_setupAction func_809C1D28_jp
#define aPOL_actor_move func_809C1D48_jp
#define aPOL_actor_draw func_809C1D74_jp

void aPOL_actor_ct(Actor* thisx, Game_Play* game_play);
void aPOL_actor_dt(Actor* thisx, Game_Play* game_play);
void aPOL_actor_init(Actor* thisx, Game_Play* game_play);
void aPOL_actor_save(Actor* thisx, Game_Play* game_play);

#include "m_common_data.h"
#include "m_demo.h"
#include "m_event.h"
#include "m_msg_main.h"
#include "m_choice_main.h"
#include "m_player_lib.h"
#include "m_collision_bg.h"
#include "m_land.h"
#include "m_field_info.h"
#include "m_item_name.h"
#include "6B3DC0.h"
#include "m_police_box.h"
#include "unknown_structs.h"
#include "libc64/qrand.h"

extern struct_809AEFA4 D_809C1DC4_jp;
extern Npc_PoliceActionFunc D_809C1DE0_jp[], D_809C1DE8_jp[], D_809C1E68_jp[];
extern s32 D_809C1DF0_jp[], D_809C1E10_jp[];
extern DemoRequestFunc D_809C1E18_jp[];
extern s32 func_8007ED08_jp(s32,s32*,s32*);
extern u32 func_8007ECA0_jp(void);
extern s32 func_809C1A48_jp(void);
void aPOL_actor_ct(Actor* thisx, Game_Play* game_play);
void aPOL_actor_dt(Actor* thisx, Game_Play* game_play);
void aPOL_actor_init(Actor* thisx, Game_Play* game_play);
void aPOL_actor_move(Actor* thisx, Game_Play* game_play);
void aPOL_actor_draw(Actor* thisx, Game_Play* game_play);
void aPOL_set_request_act(Npc_Police* actor, u8 idx);
void func_809C14D0_jp(Npc* nactor, Game_Play* game_play);
void aPOL_think_init_proc(Npc_Police* actor, Game_Play* game_play);
void aPOL_think_proc(Actor* thisx, Game_Play* game_play, s32 idx);
void aPOL_schedule_proc(Actor* thisx, Game_Play* game_play, s32 idx);
void aPOL_schedule_init_proc(Npc_Police* actor, Game_Play* game_play);
void aPOL_schedule_main_proc(Actor* thisx, Game_Play* game_play);
s32 aPOL_check_player(void);
void aPOL_set_force_talk_info_talk_request(Actor* thisx);
void aPOL_set_norm_talk_info_talk_request(Actor* thisx);
void func_809C1798_jp(Actor* thisx, Game_Play* game_play);
s32 aPOL_talk_init(Npc_Police* actor, Game_Play* game_play);
s32 aPOL_talk_end_chk(Npc_Police* actor, Game_Play* game_play);
s32 aPOL_set_npc_block_no_str(s32 event);
void func_809C19AC_jp(void);
void aPOL_set_select_after_msg(s32 choice);
void aPOL_check_select(Npc_Police* actor, Game_Play* game_play);
void aPOL_check_select2(Npc_Police* actor, Game_Play* game_play);
void aPOL_setupAction(Npc_Police* actor, Game_Play* game_play, s32 idx);



#if 0
ActorProfile Npc_Police_Profile = {
    /* */ ACTOR_NPC_POLICE,
    /* */ ACTOR_PART_NPC,
    /* */ 0,
    /* */ 0xD00D,
    /* */ GAMEPLAY_KEEP,
    /* */ sizeof(Npc_Police),
    /* */ aPOL_actor_ct,
    /* */ aPOL_actor_dt,
    /* */ aPOL_actor_init,
    /* */ (void*)none_proc1,
    /* */ aPOL_actor_save,
};
#endif

void aPOL_actor_ct(Actor* thisx, Game_Play* play) {
    extern void mNpc_RenewalSetNpc(Actor* actor);
    if (mEv_check_status(0x10, 1) == TRUE || mEv_check_status(8, 1) == TRUE) {
        Actor_delete(thisx);
        thisx->save = NULL;
        thisx->dt = NULL;
        mNpc_RenewalSetNpc(thisx);
    } else if (common_data.clip.unk_040->unk_BC(thisx, play) == TRUE) {
        xyz_t* home;

        ((Npc_Police*)thisx)->schedule_proc = aPOL_schedule_proc;
        common_data.clip.unk_040->unk_C0(thisx, play, &D_809C1DC4_jp);
        thisx->colStatus.mass = MASS_HEAVY;
        ((Npc_Police*)thisx)->setup_talk = aPOL_setupAction;
        ((Npc_Police*)thisx)->first_talk_done = FALSE;
        home = &thisx->home.pos;
        mPB_keep_item(*mFI_GetUnitFG(*home));
        mFI_SetFG_common(0xFFFF, *home, TRUE);
    }
}

void aPOL_actor_save(Actor* thisx, Game_Play* game_play) {
    u16* fg;

    common_data.clip.unk_040->unk_C8(thisx, game_play);
    fg = mFI_GetUnitFG(thisx->home.pos);
    if (fg != NULL && *fg == 0xFFFF) {
        *fg = EMPTY_NO;
    }
}

void aPOL_actor_dt(Actor* thisx, Game_Play* game_play) {
    common_data.clip.unk_040->unk_C4(thisx, game_play);
}

void aPOL_actor_init(Actor* thisx, Game_Play* game_play) {
    common_data.clip.unk_040->unk_CC(thisx, game_play);
}

void aPOL_set_request_act(Npc_Police* actor, u8 idx) {
    u16 args[6];
    bzero(args, sizeof(args));
    args[2] = (u16)actor->actor.world.pos.x;
    args[3] = (u16)(actor->actor.world.pos.z + 40.0f);
    actor->act_priority = 1;
    actor->act_idx = idx;
    actor->act_type = 0;
    mem_copy((u8*)actor->act_args, (u8*)args, sizeof(args));
}

void func_809C14D0_jp(Npc* nactor, Game_Play* play) {
    Npc_Police* actor = (Npc_Police*)nactor;
    if (actor->act_step == 0xFF) {
        u8 idx = 0;
        actor->move_angle = 0;
        if (actor->actor.shape.rot.y != 0) {
            idx = 3;
        }
        chase_f(&actor->actor.world.pos.x, actor->actor.home.pos.x, 0.1f);
        chase_f(&actor->actor.world.pos.z, actor->actor.home.pos.z, 0.1f);
        aPOL_set_request_act(actor, idx);
    }
}

void aPOL_think_init_proc(Npc_Police* actor, Game_Play* game_play) {
    aPOL_set_request_act(actor, 0);
    actor->hide_request = 0;
}

void aPOL_think_proc(Actor* thisx, Game_Play* game_play, s32 idx) {
    D_809C1DE0_jp[idx]((Npc_Police*)thisx, game_play);
}

void aPOL_schedule_init_proc(Npc_Police* actor, Game_Play* game_play) {
    actor->think_proc = aPOL_think_proc;
    common_data.clip.unk_040->unk_110(&actor->actor, game_play, 8, 0);
}

void aPOL_schedule_main_proc(Actor* thisx, Game_Play* game_play) {
    if (!common_data.clip.unk_040->unk_110(thisx, game_play, -1, 1)) common_data.clip.unk_040->unk_110(thisx, game_play, -1, 2);
}

void aPOL_schedule_proc(Actor* thisx, Game_Play* game_play, s32 idx) {
    D_809C1DE8_jp[idx]((Npc_Police*)thisx, game_play);
}

s32 aPOL_check_player(void) {
    s32 ret = 0;
    if (mLd_PlayerManKindCheckNo(common_data.playerNumber) == 1 && common_data.mapFlag == 0) ret = 1;
    return ret;
}

void aPOL_set_force_talk_info_talk_request(Actor* thisx) {
    mDemo_Set_msg_num(0x771);
    mDemo_Set_talk_turn(0);
}

void aPOL_set_norm_talk_info_talk_request(Actor* thisx) {
    s32 sec = common_data.time.nowSec;
    s32 idx;
    if (sec < 0x4650) idx = 3;
    else if (sec < 0x8CA0) idx = 0;
    else if (sec < 0xEF10) idx = 1;
    else idx = 2;
    if (aPOL_check_player() == 1) idx += 4;
    mDemo_Set_msg_num(D_809C1DF0_jp[idx]);
}

void aPOL_talk_request(Actor* thisx, Game_Play* play) {
    Npc_Police* actor = (Npc_Police*)thisx;
    s32 idx;
    if (!actor->first_talk_done && common_data.lastFieldId == 0x3004 && common_data.unk_104AC == 1) {
        actor->first_talk = TRUE;
        idx = 0;
    } else {
        idx = 1;
    }
    mDemo_Request(D_809C1E10_jp[idx], thisx, D_809C1E18_jp[idx]);
}

s32 aPOL_talk_init(Npc_Police* actor, Game_Play* game_play) {
    s32 idx = 0;
    if (!actor->first_talk_done && common_data.unk_10004 == 0x11 && common_data.unk_104AC == 1) actor->first_talk_done = 1;
    else if (aPOL_check_player() == 1) idx = 2;
    else idx = 1;
    actor->setup_talk(actor, game_play, idx);
    mDemo_Set_ListenAble();
    return 1;
}

s32 aPOL_talk_end_chk(Npc_Police* actor, Game_Play* game) {
    Actor* actorx = &actor->actor;
    Game_Play* game_play = game;

    s32 ret = 0;
    actor->talk_proc(actor, game_play);
    if (!mDemo_Check(8, actorx) && !mDemo_Check(7, actorx)) ret = 1;
    return ret;
}

s32 aPOL_set_npc_block_no_str(s32 event) {
    s32 a,b;
    s32 ret = 0;
    if (func_8007ED08_jp(event, &a, &b) == 1) {
        MessageWindow* window = mMsg_Get_base_window_p();
        char str[8];
        mFont_UnintToString(str, b, 5, 1, 0);
        mMsg_Set_free_str(window, 2, str, 5);
        mFont_UnintToString(str, a, 5, 1, 0);
        mMsg_Set_free_str(window, 3, str, 5);
        ret = 1;
    }
    return ret;
}

void aPOL_set_event_day_str(void) {
    u32 day = func_8007ECA0_jp();
    if (day != 0) {
        MessageWindow* window = mMsg_Get_base_window_p();
        char str[8];
        s32 i;
        for (i = 4; i < 6; i++) {
            mFont_UnintToString(str, day & 0xFF, 5, TRUE, FALSE);
            mMsg_Set_free_str(window, i, str, 5);
            day >>= 8;
        }
    }
}

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/actors/ovl_Npc_Police/ac_npc_police/func_809C1A48_jp.s")

void aPOL_set_select_after_msg(s32 choice) {
    MessageWindow* window = mMsg_Get_base_window_p();
    s32 msg = 0x776;
    switch (choice) {
        case 0:
            msg = func_809C1A48_jp();
            break;
        case 1: {
            s32 sum = mPB_get_keep_item_sum();
            if (sum != 0) {
                char str[8];
                mFont_UnintToString(str, sum, 5, TRUE, FALSE);
                mMsg_Set_free_str(window, 0, str, 5);
                msg = 0x782;
            } else {
                msg = 0x783;
            }
            break;
        }
        case 2:
            msg = 0x777;
            break;
    }
    func_8009DBA4_jp(window, msg);
}

void aPOL_check_select(Npc_Police* actor, Game_Play* game_play) {
    if (func_8009E908_jp(mMsg_Get_base_window_p()) == 1) {
        aPOL_set_select_after_msg(mChoice_Get_ChoseNum(mChoice_Get_base_window_p()));
        actor->setup_talk(actor, game_play, 0);
    }
}

void aPOL_check_select2(Npc_Police* actor, Game_Play* play) {
    MessageWindow* window = mMsg_Get_base_window_p();
    if (func_8009E908_jp(window) == TRUE) {
        s32 choice = mChoice_Get_ChoseNum(mChoice_Get_base_window_p());
        if (choice == 0) {
            common_data.mapFlag = TRUE;
            mPr_SetNewMap(common_data.privateInfo->maps, 8);
            func_8009DBA4_jp(window, 0x18CA);
        } else {
            if (choice < 3) {
                choice--;
            }
            aPOL_set_select_after_msg(choice);
        }
        actor->setup_talk(actor, play, 0);
    }
}

void aPOL_setupAction(Npc_Police* actor, Game_Play* game_play, s32 idx) {
    actor->talk_proc = D_809C1E68_jp[idx];
}

void aPOL_actor_move(Actor* thisx, Game_Play* game_play) {
    common_data.clip.unk_040->unk_D0(thisx, game_play);
}

void aPOL_actor_draw(Actor* thisx, Game_Play* game_play) {
    common_data.clip.unk_040->unk_E4(thisx, game_play);
}
