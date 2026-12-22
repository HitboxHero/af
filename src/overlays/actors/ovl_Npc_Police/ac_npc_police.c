#include "ac_npc_police.h"
#include "m_lib.h"
#include "m_actor_dlftbls.h"
#include "m_object.h"
#include "overlays/gamestates/ovl_play/m_play.h"
#include "m_field_info.h"
#include "m_name_table.h"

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

extern s32 func_800B6170_jp(void);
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
void func_809C1D48_jp(Actor* thisx, Game_Play* game_play);
void func_809C1D74_jp(Actor* thisx, Game_Play* game_play);
void func_809C1358_jp(Npc_Police* actor, u8 idx);
void func_809C14D0_jp(Npc_Police* actor, Game_Play* game_play);
void func_809C1550_jp(Npc_Police* actor, Game_Play* game_play);
void func_809C1580_jp(Actor* thisx, Game_Play* game_play, s32 idx);
void func_809C165C_jp(Actor* thisx, Game_Play* game_play, s32 idx);
void func_809C15B0_jp(Npc_Police* actor, Game_Play* game_play);
void func_809C15F0_jp(Actor* thisx, Game_Play* game_play);
s32 func_809C168C_jp(void);
void func_809C16D8_jp(Actor* thisx);
void func_809C1704_jp(Actor* thisx);
void func_809C1798_jp(Actor* thisx, Game_Play* game_play);
s32 func_809C181C_jp(Npc_Police* actor, Game_Play* game_play);
s32 func_809C18B4_jp(Npc_Police* actor, Game_Play* game_play);
s32 func_809C190C_jp(s32 event);
void func_809C19AC_jp(void);
void func_809C1B4C_jp(s32 choice);
void func_809C1C00_jp(Npc_Police* actor, Game_Play* game_play);
void func_809C1C6C_jp(Npc_Police* actor, Game_Play* game_play);
void func_809C1D28_jp(Npc_Police* actor, Game_Play* game_play, s32 idx);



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

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/actors/ovl_Npc_Police/ac_npc_police/aPOL_actor_ct.s")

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

void func_809C1358_jp(Npc_Police* actor, u8 idx) {
    u16 args[6];
    bzero(args, sizeof(args));
    args[2] = (u16)actor->actor.world.pos.x;
    args[3] = (u16)(actor->actor.world.pos.z + 40.0f);
    actor->act_priority = 1;
    actor->act_idx = idx;
    actor->act_type = 0;
    mem_copy((u8*)actor->act_args, (u8*)args, sizeof(args));
}

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/actors/ovl_Npc_Police/ac_npc_police/func_809C14D0_jp.s")

void func_809C1550_jp(Npc_Police* actor, Game_Play* game_play) {
    func_809C1358_jp(actor, 0);
    actor->hide_request = 0;
}

void func_809C1580_jp(Actor* thisx, Game_Play* game_play, s32 idx) {
    D_809C1DE0_jp[idx]((Npc_Police*)thisx, game_play);
}

void func_809C15B0_jp(Npc_Police* actor, Game_Play* game_play) {
    actor->think_proc = func_809C1580_jp;
    common_data.clip.unk_040->unk_110(&actor->actor, game_play, 8, 0);
}

void func_809C15F0_jp(Actor* thisx, Game_Play* game_play) {
    if (!common_data.clip.unk_040->unk_110(thisx, game_play, -1, 1)) common_data.clip.unk_040->unk_110(thisx, game_play, -1, 2);
}

void func_809C165C_jp(Actor* thisx, Game_Play* game_play, s32 idx) {
    D_809C1DE8_jp[idx]((Npc_Police*)thisx, game_play);
}

s32 func_809C168C_jp(void) {
    s32 ret = 0;
    if (mLd_PlayerManKindCheckNo(common_data.playerNumber) == 1 && common_data.unk_10140 == 0) ret = 1;
    return ret;
}

void func_809C16D8_jp(Actor* thisx) {
    mDemo_Set_msg_num(0x771);
    mDemo_Set_talk_turn(0);
}

void func_809C1704_jp(Actor* thisx) {
    s32 sec = common_data.time.nowSec;
    s32 idx;
    if (sec < 0x4650) idx = 3;
    else if (sec < 0x8CA0) idx = 0;
    else if (sec < 0xEF10) idx = 1;
    else idx = 2;
    if (func_809C168C_jp() == 1) idx += 4;
    mDemo_Set_msg_num(D_809C1DF0_jp[idx]);
}

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/actors/ovl_Npc_Police/ac_npc_police/func_809C1798_jp.s")

s32 func_809C181C_jp(Npc_Police* actor, Game_Play* game_play) {
    s32 idx = 0;
    if (!actor->first_talk_done && common_data.unk_10004 == 0x11 && common_data.unk_104AC == 1) actor->first_talk_done = 1;
    else if (func_809C168C_jp() == 1) idx = 2;
    else idx = 1;
    actor->setup_talk(actor, game_play, idx);
    mDemo_Set_ListenAble();
    return 1;
}

s32 func_809C18B4_jp(Npc_Police* actor, Game_Play* game_play) {
    s32 unused[2];
    s32 ret = 0;
    actor->talk_proc(actor, game_play);
    if (!mDemo_Check(8, &actor->actor) && !mDemo_Check(7, &actor->actor)) ret = 1;
    return ret;
}

s32 func_809C190C_jp(s32 event) {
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

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/actors/ovl_Npc_Police/ac_npc_police/func_809C19AC_jp.s")

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/actors/ovl_Npc_Police/ac_npc_police/func_809C1A48_jp.s")

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/actors/ovl_Npc_Police/ac_npc_police/func_809C1B4C_jp.s")

void func_809C1C00_jp(Npc_Police* actor, Game_Play* game_play) {
    if (func_8009E908_jp(mMsg_Get_base_window_p()) == 1) {
        func_809C1B4C_jp(mChoice_Get_ChoseNum(mChoice_Get_base_window_p()));
        actor->setup_talk(actor, game_play, 0);
    }
}

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/actors/ovl_Npc_Police/ac_npc_police/func_809C1C6C_jp.s")

void func_809C1D28_jp(Npc_Police* actor, Game_Play* game_play, s32 idx) {
    actor->talk_proc = D_809C1E68_jp[idx];
}

void func_809C1D48_jp(Actor* thisx, Game_Play* game_play) {
    common_data.clip.unk_040->unk_D0(thisx, game_play);
}

void func_809C1D74_jp(Actor* thisx, Game_Play* game_play) {
    common_data.clip.unk_040->unk_E4(thisx, game_play);
}
