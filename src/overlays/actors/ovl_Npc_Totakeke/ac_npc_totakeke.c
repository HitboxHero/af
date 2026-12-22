#include "ac_npc_totakeke.h"
#include "m_lib.h"
#include "m_actor_dlftbls.h"
#include "m_object.h"
#include "overlays/gamestates/ovl_play/m_play.h"

void aNTT_actor_ct(Actor* thisx, Game_Play* game_play);
void aNTT_actor_dt(Actor* thisx, Game_Play* game_play);
void aNTT_actor_init(Actor* thisx, Game_Play* game_play);
void aNTT_actor_save(Actor* thisx, Game_Play* game_play);

#include "m_common_data.h"
#include "m_event.h"
#include "m_demo.h"
#include "m_collision_bg.h"

extern u16* func_800808E0_jp(s32,s32);
extern Npc_TotakekeActionFunc D_80A8B040_jp[], D_80A8B064_jp[];
extern u8 D_80A8B05C_jp[], D_80A8B060_jp[];
extern void func_80A89E3C_jp(Npc_Totakeke*, Game_Play*);
extern void func_80A8AD94_jp(Npc_Totakeke*, Game_Play*, u8);
void aNTT_actor_dt(Actor* thisx, Game_Play* game_play);
void aNTT_actor_init(Actor* thisx, Game_Play* game_play);
void func_80A89C54_jp(Actor* thisx, Game_Play* game_play);
u16 func_80A89CA0_jp(u16 flags, u16 mask);
s32 func_80A89D14_jp(u16 flags, u16 mask);
void func_80A89D70_jp(Npc_Totakeke* actor);
void func_80A8A370_jp(Npc_Totakeke* actor, Game_Play* game_play);
s32 func_80A8A3EC_jp(Npc_Totakeke* actor, s32 idx);
void func_80A8A444_jp(Actor* thisx);
void func_80A8A518_jp(Actor* thisx);
void func_80A8A4CC_jp(Actor* thisx, Game_Play* game_play);
void func_80A8A58C_jp(Actor* thisx, Game_Play* game_play);
s32 func_80A8A5D8_jp(Actor* thisx, Game_Play* game_play);
s32 func_80A8A644_jp(Npc_Totakeke* actor, Game_Play* game_play);
void func_80A8A6DC_jp(Npc_Totakeke* actor, Game_Play* game_play);
void func_80A8AD34_jp(Npc_Totakeke* actor, Game_Play* game_play);
void func_80A8AD68_jp(Npc_Totakeke* actor, Game_Play* game_play);
void func_80A8AE2C_jp(Actor* thisx, Game_Play* game_play, s32 idx);
void func_80A8AF20_jp(Actor* thisx, Game_Play* game_play, s32 idx);
void func_80A8AE74_jp(Actor* thisx, Game_Play* game_play);
void func_80A8AEB4_jp(Actor* thisx, Game_Play* game_play);

#include "m_msg_main.h"
#include "m_choice_main.h"
#include "m_private.h"
#include "m_kankyo.h"
#include "m_bgm.h"
#include "libc64/qrand.h"

typedef struct TotakekeEventSave {
    u16 unk_0;
    u16 flags;
    u8 song_name[11];
    u8 fade;
} TotakekeEventSave;

typedef struct TotakekePerformanceClip {
    u8 unk_0[4];
    void (*draw)(Game_Play*, s16, u8);
    void (*setup)(Npc_Totakeke*, Game_Play*, u8);
    void (*update)(Npc_Totakeke*, Game_Play*, s32);
    s32 (*check)(s32);
    u8 (*get_bgm)(Npc_Totakeke*);
    void (*animate)(Npc_Totakeke*, Game_Play*);
    void (*stop)(Npc_Totakeke*);
    void (*set_song)(s32, u8);
    void (*song_name_done)(void);
    u8 (*random_song)(void);
    void (*check_song)(u8);
} TotakekePerformanceClip;

extern s32 func_8009D274_jp(MessageWindow*);
extern void func_8009D620_jp(MessageWindow*);
extern void func_8009D4F0_jp(MessageWindow*);
extern void func_8009DBA4_jp(MessageWindow*, s32);
extern void func_8009E9C0_jp(MessageWindow*);
extern u8 D_80A8B080_jp[][5];
extern void (*D_80A8B0BC_jp[])(Actor*, Game_Play*);

void func_80A89D8C_jp(Npc_Totakeke* actor);
void func_80A89E3C_jp(Npc_Totakeke* actor, Game_Play* game_play);
void func_80A89F60_jp(Npc_Totakeke* actor, Game_Play* game_play);
void func_80A8A1A4_jp(Npc_Totakeke* actor, Game_Play* game_play);
void func_80A8A228_jp(Npc_Totakeke* actor, Game_Play* game_play);
void func_80A8A7B0_jp(Npc_Totakeke* actor, Game_Play* game_play);
void func_80A8A834_jp(Npc_Totakeke* actor, Game_Play* game_play);
void func_80A8AD94_jp(Npc_Totakeke* actor, Game_Play* game_play, u8 idx);
void func_80A8AF68_jp(Actor* thisx, Game_Play* game_play);

#if 0
ActorProfile Npc_Totakeke_Profile = {
    /* */ ACTOR_NPC_TOTAKEKE,
    /* */ ACTOR_PART_NPC,
    /* */ 0,
    /* */ 0xD05D,
    /* */ GAMEPLAY_KEEP,
    /* */ sizeof(Npc_Totakeke),
    /* */ aNTT_actor_ct,
    /* */ aNTT_actor_dt,
    /* */ aNTT_actor_init,
    /* */ (void*)none_proc1,
    /* */ aNTT_actor_save,
};
#endif

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/actors/ovl_Npc_Totakeke/ac_npc_totakeke/aNTT_actor_ct.s")

void aNTT_actor_save(Actor* thisx, Game_Play* game_play UNUSED) {
    mNpc_RenewalSetNpc(thisx);
}

void aNTT_actor_dt(Actor* thisx, Game_Play* game_play) {
    func_800814B8_jp(0x21, thisx);
    common_data.clip.unk_040->unk_C4(thisx, game_play);
    mCoBG_SetPlussOffset(thisx->world.pos, 0, 100);
}

void aNTT_actor_init(Actor* thisx, Game_Play* game_play) {
    common_data.clip.unk_040->unk_CC(thisx, game_play);
}

void func_80A89C54_jp(Actor* thisx, Game_Play* game_play) {
    Npc_Totakeke* actor = (Npc_Totakeke*)thisx;
    common_data.clip.unk_040->unk_D0(thisx, game_play);
    if (actor->animation_id == 0x41) actor->animation_mode = 1;
}

u16 func_80A89CA0_jp(u16 flags, u16 mask) {
    u8 player = common_data.playerNumber;
    u16* area = func_800808E0_jp(0x21, 0x10);
    if (player == 4) *area |= mask;
    else flags |= mask << player;
    return flags;
}

s32 func_80A89D14_jp(u16 flags, u16 mask) {
    u8 player = common_data.playerNumber;
    u16* area = func_800808E0_jp(0x21, 0x10);
    if (player == 4) return *area & mask;
    return flags & (mask << player);
}

void func_80A89D70_jp(Npc_Totakeke* actor) {
    actor->act_priority = 4;
    actor->act_idx = 11;
    actor->act_type = 0;
}

void func_80A89D8C_jp(Npc_Totakeke* actor) {
    TotakekeEventSave* save = (TotakekeEventSave*)mEv_get_save_area(0x21, 0xA);
    if (mPr_GetPossessionItemSumWithCond(common_data.privateInfo, 0, 0) == 0) actor->gift_think = 10;
    else {
        actor->gift_think = 9;
        mPr_SetFreePossessionItem(common_data.privateInfo, actor->song + 0x2A00, 0);
        save->flags = func_80A89CA0_jp(save->flags, 0x10);
        common_data.clip.totakekePerformance->check_song(actor->song);
    }
}

void func_80A89E3C_jp(Npc_Totakeke* actor, Game_Play* game_play) {
    s32 value = mDemo_Get_OrderValue(4, 9);
    TotakekeEventSave* save = (TotakekeEventSave*)mEv_get_save_area(0x21, 0xA);
    if (value == 1 && func_8009E908_jp(mMsg_Get_base_window_p()) == 1) {
        mDemo_Set_OrderValue(4, 9, 0);
        save->flags = func_80A89CA0_jp(save->flags, 1);
        switch(mChoice_Get_ChoseNum(mChoice_Get_base_window_p())) {
        case 0:
            if (func_80A89D14_jp(save->flags, 0x10)) {func_8009DBA4_jp(mMsg_Get_base_window_p(), 0x1B97); func_80A8A3EC_jp(actor, 0);}
            else {func_8009DBA4_jp(mMsg_Get_base_window_p(), 0x1B98); func_80A8A3EC_jp(actor, 2);}
            break;
        case 1: func_80A8A3EC_jp(actor, 0); break;
        }
    }
}

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/actors/ovl_Npc_Totakeke/ac_npc_totakeke/func_80A89F60_jp.s")

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/actors/ovl_Npc_Totakeke/ac_npc_totakeke/func_80A8A0D4_jp.s")

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/actors/ovl_Npc_Totakeke/ac_npc_totakeke/func_80A8A1A4_jp.s")

void func_80A8A228_jp(Npc_Totakeke* actor, Game_Play* game_play) {
    if (game_play->submenu.unk_DC == 0 && mMsg_Check_not_series_main_wait(mMsg_Get_base_window_p()) == 1) {
        common_data.clip.totakekePerformance->song_name_done();
        func_8009E9C0_jp(mMsg_Get_base_window_p());
        if (game_play->submenu.unk_E0 == 0x2A37) {
            func_8009DBA4_jp(mMsg_Get_base_window_p(),0x1B99);
            actor->gift_think=11;
            actor->song=(s32)(fqrand()*3.0f)+0x37;
        } else {
            actor->song = game_play->submenu.unk_E0 - 0x2A00;
            if (actor->song >= 0x34) func_8009DBA4_jp(mMsg_Get_base_window_p(),0x1B9B);
            else func_8009DBA4_jp(mMsg_Get_base_window_p(),0x1B9C);
            common_data.clip.totakekePerformance->set_song(2,actor->song);
            func_80A89D8C_jp(actor);
        }
        func_80A8A3EC_jp(actor,3);
        actor->next_think=3;
    }
}

void func_80A8A370_jp(Npc_Totakeke* actor, Game_Play* game_play) {
    s32 value = mDemo_Get_OrderValue(4, 1);
    if (value == 2) {
        mDemo_Set_OrderValue(5, 0, (u16)(actor->song + 0x2A00));
        mDemo_Set_OrderValue(5, 1, 7);
        mDemo_Set_OrderValue(5, 2, 0);
        func_80A8A3EC_jp(actor, 0);
    }
}

s32 func_80A8A3EC_jp(Npc_Totakeke* actor, s32 idx) {
    actor->talk_proc = D_80A8B040_jp[idx];
    if (idx == 3) { mEv_SetTitleDemo(-9); mDemo_Set_talk_return_demo_wait(1); actor->demo_pending = 0; }
    return 1;
}

void func_80A8A444_jp(Actor* thisx) {
    Npc_Totakeke* actor = (Npc_Totakeke*)thisx;
    mDemo_Set_msg_num(0x1B93 + D_80A8B05C_jp[actor->talk]);
    mDemo_Set_talk_turn(1);
    mDemo_Set_camera(1);
    if (actor->talk == 0) actor->talk_proc = func_80A8A370_jp;
    else actor->talk_proc = (Npc_TotakekeActionFunc)none_proc1;
    if (actor->melody != 0) actor->melody_inst = actor->melody;
    actor->melody = 0;
}

void func_80A8A4CC_jp(Actor* thisx, Game_Play* game_play) {
    Npc_Totakeke* actor = (Npc_Totakeke*)thisx;
    if (!actor->talk_pending) mDemo_Request(8, thisx, func_80A8A444_jp);
    else actor->talk_pending = 0;
}

void func_80A8A518_jp(Actor* thisx) {
    Npc_Totakeke* actor = (Npc_Totakeke*)thisx;
    mDemo_Set_msg_num(0x1B93 + D_80A8B060_jp[actor->talk]);
    mDemo_Set_talk_turn(1);
    mDemo_Set_camera(1);
    if (actor->talk == 0) actor->talk_proc = (Npc_TotakekeActionFunc)none_proc1;
    else actor->talk_proc = func_80A89E3C_jp;
}

void func_80A8A58C_jp(Actor* thisx, Game_Play* game_play) {
    Npc_Totakeke* actor = (Npc_Totakeke*)thisx;
    if (!actor->talk_pending) mDemo_Request(7, thisx, func_80A8A518_jp);
    else actor->talk_pending = 0;
}

s32 func_80A8A5D8_jp(Actor* thisx, Game_Play* game_play) {
    Npc_Totakeke* actor = (Npc_Totakeke*)thisx;
    actor->talk_request = (void (*)(Actor*, Game_Play*))none_proc1;
    mDemo_Set_ListenAble();
    mDemo_Start(thisx);
    switch (actor->think) {
    case 9: case 10: case 11: mEv_SetTitleDemo(0); break;
    }
    return 1;
}

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/actors/ovl_Npc_Totakeke/ac_npc_totakeke/func_80A8A644_jp.s")

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/actors/ovl_Npc_Totakeke/ac_npc_totakeke/func_80A8A6DC_jp.s")

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/actors/ovl_Npc_Totakeke/ac_npc_totakeke/func_80A8A7B0_jp.s")

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/actors/ovl_Npc_Totakeke/ac_npc_totakeke/func_80A8A834_jp.s")

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/actors/ovl_Npc_Totakeke/ac_npc_totakeke/func_80A8A900_jp.s")

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/actors/ovl_Npc_Totakeke/ac_npc_totakeke/func_80A8AB48_jp.s")

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/actors/ovl_Npc_Totakeke/ac_npc_totakeke/func_80A8ACA4_jp.s")

void func_80A8AD34_jp(Npc_Totakeke* actor, Game_Play* game_play) {
    D_80A8B064_jp[actor->think_proc_idx](actor, game_play);
}

void func_80A8AD68_jp(Npc_Totakeke* actor, Game_Play* game_play) {
    ((u8*)actor)[0xD6] = 255;
    actor->hide_request = 0;
    func_80A8AD94_jp(actor, game_play, 0);
}

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/actors/ovl_Npc_Totakeke/ac_npc_totakeke/func_80A8AD94_jp.s")

void func_80A8AE2C_jp(Actor* thisx, Game_Play* game_play, s32 idx) {
    switch (idx) {
    case 0: func_80A8AD68_jp((Npc_Totakeke*)thisx, game_play); break;
    case 1: func_80A8AD34_jp((Npc_Totakeke*)thisx, game_play); break;
    }
}

void func_80A8AE74_jp(Actor* thisx, Game_Play* game_play) {
    ((Npc_Totakeke*)thisx)->think_proc = func_80A8AE2C_jp;
    common_data.clip.unk_040->unk_110(thisx, game_play, 8, 0);
}

void func_80A8AEB4_jp(Actor* thisx, Game_Play* game_play) {
    if (!common_data.clip.unk_040->unk_110(thisx, game_play, -1, 1)) common_data.clip.unk_040->unk_110(thisx, game_play, -1, 2);
}

void func_80A8AF20_jp(Actor* thisx, Game_Play* game_play, s32 idx) {
    switch (idx) {
    case 0: func_80A8AE74_jp(thisx, game_play); break;
    case 1: func_80A8AEB4_jp(thisx, game_play); break;
    }
}

void func_80A8AF68_jp(Actor* thisx, Game_Play* game_play) {
    Npc_Totakeke* actor = (Npc_Totakeke*)thisx;
    TotakekeEventSave* save = (TotakekeEventSave*)mEv_get_save_area(0x21, 0xA);
    common_data.clip.unk_040->unk_E4(thisx, game_play);
    if(save != NULL && (save->flags & 0x4000) && common_data.clip.totakekePerformance != NULL) common_data.clip.totakekePerformance->draw(game_play,actor->timer,actor->performance_part);
}
