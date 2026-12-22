#include "ac_npc_shop_mastersp.h"
#include "m_lib.h"
#include "m_actor_dlftbls.h"
#include "m_object.h"
#include "overlays/gamestates/ovl_play/m_play.h"

void aSHM_actor_ct(Actor* thisx, Game_Play* game_play);
void aSHM_actor_dt(Actor* thisx, Game_Play* game_play);
void aSHM_actor_init(Actor* thisx, Game_Play* game_play);
void aSHM_actor_save(Actor* thisx, Game_Play* game_play);

#include "m_common_data.h"
#include "unknown_structs.h"
#include "m_demo.h"
#include "m_msg_main.h"
#include "m_choice_main.h"
#include "m_player_lib.h"
#include "overlays/actors/player_actor/m_player.h"
#include "m_field_info.h"
#include "m_room_type.h"
#include "m_private.h"
#include "m_event.h"
#include "m_item_name.h"
#include "libc64/qrand.h"
typedef struct ShopTalkData { s32 msg; s32 proc; u8 turn; u8 camera; u8 pad[2]; } ShopTalkData;
typedef struct ShopThinkData { Npc_Shop_MasterspActionFunc main,init,talk; u8 talk_idx,next; u8 pad[2]; } ShopThinkData;
extern ShopThinkData D_80A6E51C_jp[];
typedef struct ShopItemClip { void* unk_0; u16 (*get_item)(s32,s32); } ShopItemClip;
typedef struct LotteryClip { void* unk_0; void (*start)(s16); void (*stop)(void); } LotteryClip;
#define SHOP_CLIP (*(ShopItemClip**)((u8*)&common_data+0x10060))
#define LOTTERY_CLIP (*(LotteryClip**)((u8*)&common_data+0x100C8))
#define LOTTERY_PRIZES ((u16*)((u8*)&common_data+0xED62))

extern struct_809AEFA4 D_80A6E3C4_jp;
extern u8* D_80A6E414_jp[];
extern s16 D_80A6E43C_jp[];
extern Npc_Shop_MasterspActionFunc D_80A6E450_jp[], D_80A6E46C_jp[], D_80A6E6AC_jp[], D_80A6E6B4_jp[];
extern void func_80A6C724_jp(Actor*, Game_Play*);
extern void func_800B2C3C_jp(Game_Play*,s32,s32);
extern void func_800B2908_jp(Game_Play*,xyz_t*,s32);
extern s32 func_800B5598_jp(void);
extern s32 func_8009EA18_jp(MessageWindow*);
extern void func_8009EA04_jp(MessageWindow*),func_8009D4F0_jp(MessageWindow*);
extern void func_8007D2B8_jp(u32);
extern void func_8008A81C_jp(u16,s32,s32,s32);
void aSHM_actor_ct(Actor* thisx, Game_Play* game_play);
void aSHM_actor_dt(Actor* thisx, Game_Play* game_play);
void aSHM_actor_init(Actor* thisx, Game_Play* game_play);
void func_80A6CA90_jp(Actor* thisx, Game_Play* game_play);
void func_80A6E374_jp(Actor* thisx, Game_Play* game_play);
s32 func_80A6C6B8_jp(u16 item);
s32 func_80A6C6EC_jp(u16 item);
void func_80A6C93C_jp(Npc_Shop_Mastersp* actor);
void func_80A6C968_jp(Npc_Shop_Mastersp* actor, s16 route);
s32 func_80A6C998_jp(Npc_Shop_Mastersp* actor);
s32 func_80A6C9F4_jp(Npc_Shop_Mastersp* actor, u8 priority, u8 idx, u8 type, u16 arg, s16 x, s16 z);
s32 func_80A6CABC_jp(Game_Play* game_play);
s32 func_80A6CB0C_jp(Npc_Shop_Mastersp* actor, Game_Play* game_play);
s32 func_80A6CBDC_jp(void);
s32 func_80A6CC24_jp(s32 slot,s32 month);
s32 func_80A6CC98_jp(s32 month);
void func_80A6CD00_jp(s32 slot,s32 count,s32 month);
void func_80A6CD68_jp(s32 month);
s32 func_80A6D008_jp(Npc_Shop_Mastersp* actor);
void func_80A6D0DC_jp(Npc_Shop_Mastersp* actor);
void func_80A6D1A8_jp(Npc_Shop_Mastersp* actor, Game_Play* game_play);
void func_80A6D280_jp(Npc_Shop_Mastersp* actor, Game_Play* game_play);
void func_80A6D320_jp(Npc_Shop_Mastersp* actor, Game_Play* game_play);
void func_80A6D3D4_jp(Npc_Shop_Mastersp* actor, Game_Play* game_play);
void func_80A6D450_jp(Npc_Shop_Mastersp* actor, Game_Play* game_play);
void func_80A6D534_jp(Npc_Shop_Mastersp* actor, Game_Play* game_play);
void func_80A6D590_jp(Npc_Shop_Mastersp* actor, Game_Play* game_play);
s32 func_80A6D658_jp(Npc_Shop_Mastersp* actor,s32 idx);
extern ShopTalkData D_80A6E474_jp[];
void func_80A6D6C4_jp(Actor* thisx);
extern ShopTalkData D_80A6E4F8_jp[];
void func_80A6D78C_jp(Actor* thisx);
void func_80A6D758_jp(Actor* thisx, Game_Play* game_play);
void func_80A6D7F4_jp(Actor* thisx, Game_Play* game_play);
s32 func_80A6D828_jp(Actor* thisx, Game_Play* game_play);
s32 func_80A6D868_jp(Npc_Shop_Mastersp* actor, Game_Play* game_play);
void func_80A6D8F4_jp(Npc_Shop_Mastersp* actor, Game_Play* game_play);
void func_80A6D9B4_jp(Npc_Shop_Mastersp* actor, Game_Play* game_play);
void func_80A6DA18_jp(Npc_Shop_Mastersp* actor, Game_Play* game_play);
void func_80A6DADC_jp(Npc_Shop_Mastersp* actor, Game_Play* game_play);
void func_80A6DA80_jp(Npc_Shop_Mastersp* actor, Game_Play* game_play);
void func_80A6DB44_jp(Npc_Shop_Mastersp* actor, Game_Play* game_play);
void func_80A6DB74_jp(Npc_Shop_Mastersp* actor, Game_Play* game_play);
void func_80A6DBD4_jp(Npc_Shop_Mastersp* actor, Game_Play* game_play);
void func_80A6DC04_jp(Npc_Shop_Mastersp* actor, Game_Play* game_play);
void func_80A6DC8C_jp(Npc_Shop_Mastersp* actor, Game_Play* game_play);
void func_80A6DCD0_jp(Npc_Shop_Mastersp* actor, Game_Play* game_play);
void func_80A6DD64_jp(Npc_Shop_Mastersp* actor, Game_Play* game_play);
void func_80A6DDC0_jp(Npc_Shop_Mastersp* actor, Game_Play* game_play);
void func_80A6DE00_jp(Npc_Shop_Mastersp* actor, Game_Play* game_play);
void func_80A6DEAC_jp(Npc_Shop_Mastersp* actor, Game_Play* game_play);
void func_80A6DF00_jp(Npc_Shop_Mastersp* actor, Game_Play* game_play);
void func_80A6DFF8_jp(Npc_Shop_Mastersp* actor, Game_Play* game_play);
void func_80A6E034_jp(Npc_Shop_Mastersp* actor, Game_Play* game_play);
void func_80A6E094_jp(Npc_Shop_Mastersp* actor, Game_Play* game_play);
void func_80A6E0E0_jp(Npc_Shop_Mastersp* actor, Game_Play* game_play);
void func_80A6E12C_jp(Npc_Shop_Mastersp* actor, Game_Play* game_play);
void func_80A6E13C_jp(Npc_Shop_Mastersp* actor, Game_Play* game_play);
void func_80A6E198_jp(Npc_Shop_Mastersp* actor, Game_Play* game_play);
void func_80A6E1C4_jp(Npc_Shop_Mastersp* actor, Game_Play* game_play);
void func_80A6E210_jp(Npc_Shop_Mastersp* actor, Game_Play* game_play,s32 idx);
void func_80A6E268_jp(Actor* thisx, Game_Play* game_play,s32 idx);
void func_80A6E344_jp(Actor* thisx, Game_Play* game_play,s32 idx);
void func_80A6E298_jp(Actor* thisx, Game_Play* game_play);
void func_80A6E2D8_jp(Actor* thisx, Game_Play* game_play);
extern void func_80A6CF7C_jp(Npc_Shop_Mastersp*,u16);

#if 0
ActorProfile Npc_Shop_Mastersp_Profile = {
    /* */ ACTOR_NPC_SHOP_MASTERSP,
    /* */ ACTOR_PART_NPC,
    /* */ 0,
    /* */ 0xD01E,
    /* */ GAMEPLAY_KEEP,
    /* */ sizeof(Npc_Shop_Mastersp),
    /* */ aSHM_actor_ct,
    /* */ aSHM_actor_dt,
    /* */ aSHM_actor_init,
    /* */ (void*)none_proc1,
    /* */ aSHM_actor_save,
};
#endif

void aSHM_actor_ct(Actor* thisx, Game_Play* game_play) {
    Npc_Shop_Mastersp* actor = (Npc_Shop_Mastersp*)thisx;
    if(common_data.clip.unk_040->unk_BC(thisx,game_play)==1) {
        actor->schedule_proc=func_80A6E344_jp;
        common_data.clip.unk_040->unk_C0(thisx,game_play,&D_80A6E3C4_jp);
        func_80A6C724_jp(thisx,game_play);
        actor->melody_saved=0;
    }
}

void aSHM_actor_save(Actor* thisx, Game_Play* game_play UNUSED) {
    mNpc_RenewalSetNpc(thisx);
}

void aSHM_actor_dt(Actor* thisx, Game_Play* game_play) {
    common_data.clip.unk_040->unk_C4(thisx,game_play);
}

void aSHM_actor_init(Actor* thisx, Game_Play* game_play) {
    common_data.clip.unk_040->unk_CC(thisx,game_play);
}

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/actors/ovl_Npc_Shop_Mastersp/ac_npc_shop_mastersp/func_80A6C6B8_jp.s")

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/actors/ovl_Npc_Shop_Mastersp/ac_npc_shop_mastersp/func_80A6C6EC_jp.s")

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/actors/ovl_Npc_Shop_Mastersp/ac_npc_shop_mastersp/func_80A6C724_jp.s")

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/actors/ovl_Npc_Shop_Mastersp/ac_npc_shop_mastersp/func_80A6C93C_jp.s")

void func_80A6C968_jp(Npc_Shop_Mastersp* actor, s16 route) {
    actor->route=route;
    actor->route_step=0;
    func_80A6C93C_jp(actor);
}

s32 func_80A6C998_jp(Npc_Shop_Mastersp* actor) {
    actor->route_step++;
    if(actor->route_step < D_80A6E43C_jp[actor->route]) {func_80A6C93C_jp(actor);return 0;}
    return 1;
}

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/actors/ovl_Npc_Shop_Mastersp/ac_npc_shop_mastersp/func_80A6C9F4_jp.s")

void func_80A6CA90_jp(Actor* thisx, Game_Play* game_play) {
    common_data.clip.unk_040->unk_D0(thisx,game_play);
}

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/actors/ovl_Npc_Shop_Mastersp/ac_npc_shop_mastersp/func_80A6CABC_jp.s")

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/actors/ovl_Npc_Shop_Mastersp/ac_npc_shop_mastersp/func_80A6CB0C_jp.s")

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/actors/ovl_Npc_Shop_Mastersp/ac_npc_shop_mastersp/func_80A6CBDC_jp.s")

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/actors/ovl_Npc_Shop_Mastersp/ac_npc_shop_mastersp/func_80A6CC24_jp.s")

s32 func_80A6CC98_jp(s32 month) {
    s32 count=0,i=0;
    do {count+=func_80A6CC24_jp(i,month);i++;} while(i<15 && count<5);
    return count>=5;
}

void func_80A6CD00_jp(s32 slot,s32 count,s32 month) {
    u16 item=common_data.privateInfo->inventory.pockets[slot];
    mPr_SetPossessionItem(common_data.privateInfo,slot, ((month-1)<<3)|0x2C00|((item&7)-count),0);
}

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/actors/ovl_Npc_Shop_Mastersp/ac_npc_shop_mastersp/func_80A6CD68_jp.s")

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/actors/ovl_Npc_Shop_Mastersp/ac_npc_shop_mastersp/func_80A6CE1C_jp.s")

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/actors/ovl_Npc_Shop_Mastersp/ac_npc_shop_mastersp/func_80A6CF7C_jp.s")

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/actors/ovl_Npc_Shop_Mastersp/ac_npc_shop_mastersp/func_80A6D008_jp.s")

void func_80A6D0DC_jp(Npc_Shop_Mastersp* actor) {
    s32 value=(s32)(fqrand()*100.0f);
    func_80A6CD68_jp(actor->month);
    func_80A6D658_jp(actor,3);
    actor->next_think=0x10;
    if(value<5)actor->prize_idx=0;else if(value<15)actor->prize_idx=1;else if(value<35)actor->prize_idx=2;else actor->prize_idx=3;
    if(actor->prize_idx!=3 && !func_80A6D008_jp(actor))actor->prize_idx=3;
}

void func_80A6D1A8_jp(Npc_Shop_Mastersp* actor, Game_Play* game_play) {
    if(func_8009E908_jp(mMsg_Get_base_window_p())) {actor->prize_idx=mChoice_Get_ChoseNum(mChoice_Get_base_window_p());
        switch(actor->prize_idx) {case 0: if(func_80A6CC98_jp(actor->month)){func_8009DBA4_jp(mMsg_Get_base_window_p(),0x10D4);func_80A6D0DC_jp(actor);}else{func_8009DBA4_jp(mMsg_Get_base_window_p(),0x10D3);func_80A6D658_jp(actor,6);}break;case 1:func_80A6D658_jp(actor,6);break;}
    }
}

void func_80A6D280_jp(Npc_Shop_Mastersp* actor, Game_Play* game_play) {
    if(mDemo_Get_OrderValue(4,9)==3){mDemo_Set_OrderValue(4,9,0);if(func_80A6CC98_jp(actor->month)){func_8009DBA4_jp(mMsg_Get_base_window_p(),0x10D7);func_80A6D658_jp(actor,2);}else{func_8009DBA4_jp(mMsg_Get_base_window_p(),0x10D6);func_80A6D658_jp(actor,5);}}
}

void func_80A6D320_jp(Npc_Shop_Mastersp* actor, Game_Play* game_play) {
    if(mDemo_Get_OrderValue(4,9)==2){if(LOTTERY_CLIP!=NULL) LOTTERY_CLIP->stop();actor->prize_idx=mChoice_Get_ChoseNum(mChoice_Get_base_window_p());mDemo_Set_OrderValue(4,9,0);switch(actor->prize_idx){case 0:func_80A6D0DC_jp(actor);break;case 1:func_80A6D658_jp(actor,6);break;}}
}

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/actors/ovl_Npc_Shop_Mastersp/ac_npc_shop_mastersp/func_80A6D3D4_jp.s")

void func_80A6D450_jp(Npc_Shop_Mastersp* actor, Game_Play* game_play) {
    mDemo_Set_OrderValue(4,1,2);
    mDemo_Set_OrderValue(5,0,LOTTERY_PRIZES[actor->prize_idx]);
    mDemo_Set_OrderValue(5,1,7);
    mDemo_Set_OrderValue(5,2,0);
    LOTTERY_PRIZES[actor->prize_idx]=0x1F36;
    func_80A6D658_jp(actor,3);
    func_80A6C968_jp(actor,actor->route+1);
    if(func_80A6CBDC_jp() || !func_80A6CC98_jp(actor->month)) actor->next_state=11;else actor->next_state=12;
}

void func_80A6D534_jp(Npc_Shop_Mastersp* actor, Game_Play* game_play) {
    if(!mDemo_Check(8,&actor->actor)&&!mDemo_Check(7,&actor->actor)&&LOTTERY_CLIP!=NULL) LOTTERY_CLIP->stop();
}

void func_80A6D590_jp(Npc_Shop_Mastersp* actor, Game_Play* game_play) {
    MessageWindow* window=mMsg_Get_base_window_p();
    if(func_8009EA18_jp(window)==1){func_8009D4F0_jp(window);func_80A6D658_jp(actor,8);}
}

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/actors/ovl_Npc_Shop_Mastersp/ac_npc_shop_mastersp/func_80A6D5E4_jp.s")

s32 func_80A6D658_jp(Npc_Shop_Mastersp* actor,s32 idx) {
    Npc_Shop_MasterspActionFunc* proc=&D_80A6E450_jp[idx];
    actor->talk_proc=*proc;
    if(idx==3)mDemo_Set_talk_return_demo_wait(1);
    if(proc==D_80A6E46C_jp)func_8009EA04_jp(mMsg_Get_base_window_p());
    return 1;
}

void func_80A6D6C4_jp(Actor* thisx) {
    Npc_Shop_Mastersp* actor=(Npc_Shop_Mastersp*)thisx;
    ShopTalkData* data=&D_80A6E474_jp[actor->talk_idx];
    mDemo_Set_msg_num(data->msg);
    mDemo_Set_talk_turn(data->turn);
    mDemo_Set_camera(data->camera);
    func_80A6D658_jp(actor,data->proc);
    if(actor->talk_idx!=0 && actor->talk_idx!=1){if(actor->melody!=0)actor->melody_saved=actor->melody;actor->melody=0;}
}

void func_80A6D758_jp(Actor* thisx, Game_Play* game_play) {
    mDemo_Request(8,thisx,func_80A6D6C4_jp);
}

void func_80A6D78C_jp(Actor* thisx) {
    Npc_Shop_Mastersp* actor=(Npc_Shop_Mastersp*)thisx;
    ShopTalkData* data=&D_80A6E4F8_jp[actor->talk_idx];
    mDemo_Set_msg_num(data->msg);
    mDemo_Set_talk_turn(data->turn);
    mDemo_Set_camera(data->camera);
    func_80A6D658_jp(actor,data->proc);
}

void func_80A6D7F4_jp(Actor* thisx, Game_Play* game_play) {
    mDemo_Request(7,thisx,func_80A6D78C_jp);
}

s32 func_80A6D828_jp(Actor* thisx, Game_Play* game_play) {
    Npc_Shop_Mastersp* actor=(Npc_Shop_Mastersp*)thisx;
    actor->talk_request=(Npc_Shop_MasterspActionFunc)none_proc1;
    mDemo_Set_ListenAble();
    mDemo_Start(thisx);
    return 1;
}

s32 func_80A6D868_jp(Npc_Shop_Mastersp* actor, Game_Play* game_play) {
    s32 unused[2];
    s32 ret=0;
    actor->talk_proc(actor,game_play);
    if(!mDemo_Check(8,&actor->actor)&&!mDemo_Check(7,&actor->actor)){func_80A6E210_jp(actor,game_play,actor->next_think);ret=1;if(actor->melody_saved)actor->melody=actor->melody_saved;}
    return ret;
}

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/actors/ovl_Npc_Shop_Mastersp/ac_npc_shop_mastersp/func_80A6D8F4_jp.s")

void func_80A6D9B4_jp(Npc_Shop_Mastersp* actor, Game_Play* game_play) {
    if(func_80A6CABC_jp(game_play))func_80A6E210_jp(actor,game_play,4);
    else if(func_80A6CB0C_jp(actor,game_play))func_80A6E210_jp(actor,game_play,5);
}

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/actors/ovl_Npc_Shop_Mastersp/ac_npc_shop_mastersp/func_80A6DA18_jp.s")

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/actors/ovl_Npc_Shop_Mastersp/ac_npc_shop_mastersp/func_80A6DA80_jp.s")

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/actors/ovl_Npc_Shop_Mastersp/ac_npc_shop_mastersp/func_80A6DADC_jp.s")

void func_80A6DB44_jp(Npc_Shop_Mastersp* actor, Game_Play* game_play) {
    if(actor->action_status==3)func_80A6D8F4_jp(actor,game_play);
}

void func_80A6DB74_jp(Npc_Shop_Mastersp* actor, Game_Play* game_play) {
    if(actor->action_status==2 || actor->action_status==0){if(func_80A6C998_jp(actor))func_80A6E210_jp(actor,game_play,actor->next_state);else func_80A6E210_jp(actor,game_play,13);}
}

void func_80A6DBD4_jp(Npc_Shop_Mastersp* actor, Game_Play* game_play) {
    if(actor->action_status==3)func_80A6E210_jp(actor,game_play,13);
}

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/actors/ovl_Npc_Shop_Mastersp/ac_npc_shop_mastersp/func_80A6DC04_jp.s")

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/actors/ovl_Npc_Shop_Mastersp/ac_npc_shop_mastersp/func_80A6DC8C_jp.s")

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/actors/ovl_Npc_Shop_Mastersp/ac_npc_shop_mastersp/func_80A6DCD0_jp.s")

void func_80A6DD64_jp(Npc_Shop_Mastersp* actor, Game_Play* game_play) {
    if(func_800B5598_jp()){func_80A6E210_jp(actor,game_play,20);if(LOTTERY_CLIP!=NULL)LOTTERY_CLIP->start(actor->prize_idx);}
}

void func_80A6DDC0_jp(Npc_Shop_Mastersp* actor, Game_Play* game_play) {
    if(!func_800B5598_jp())func_80A6E210_jp(actor,game_play,actor->prize_idx+6);
}

void func_80A6DE00_jp(Npc_Shop_Mastersp* actor, Game_Play* game_play) {
    if(actor->timer==10)func_80A6CF7C_jp(actor,LOTTERY_PRIZES[actor->prize_idx]);
    if(actor->timer>0)actor->timer--;else{func_8008A81C_jp(0x1F36,actor->item_x,actor->item_z,0);func_80A6C968_jp(actor,actor->route+1);actor->next_state=10;func_80A6E210_jp(actor,game_play,14);}
}

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/actors/ovl_Npc_Shop_Mastersp/ac_npc_shop_mastersp/func_80A6DEAC_jp.s")

void func_80A6DF00_jp(Npc_Shop_Mastersp* actor, Game_Play* game_play) {
    if(actor->think==24)actor->think_main(actor,game_play);else if(actor->think==0||actor->think==1||actor->think==2)actor->think_main(actor,game_play);else if(actor->action_step==255)actor->think_main(actor,game_play);else if(actor->action_status==2)actor->turn_angle=0x1000;
}

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/actors/ovl_Npc_Shop_Mastersp/ac_npc_shop_mastersp/func_80A6DFA0_jp.s")

void func_80A6DFF8_jp(Npc_Shop_Mastersp* actor, Game_Play* game_play) {
    func_80A6C9F4_jp(actor,4,0,2,1,0,0);
}

void func_80A6E034_jp(Npc_Shop_Mastersp* actor, Game_Play* game_play) {
    func_80A6C9F4_jp(actor,4,3,3,0,(s32)actor->actor.world.pos.x,(s32)(actor->actor.world.pos.z+10.0f));
}

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/actors/ovl_Npc_Shop_Mastersp/ac_npc_shop_mastersp/func_80A6E094_jp.s")

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/actors/ovl_Npc_Shop_Mastersp/ac_npc_shop_mastersp/func_80A6E0E0_jp.s")

void func_80A6E12C_jp(Npc_Shop_Mastersp* actor, Game_Play* game_play) {

}

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/actors/ovl_Npc_Shop_Mastersp/ac_npc_shop_mastersp/func_80A6E13C_jp.s")

void func_80A6E198_jp(Npc_Shop_Mastersp* actor, Game_Play* game_play) {
    actor->next_state=23;
    func_80A6C968_jp(actor,9);
}

void func_80A6E1C4_jp(Npc_Shop_Mastersp* actor, Game_Play* game_play) {
    func_8007D2B8_jp(common_data.playerNumber+0x2000000E);
    actor->next_state=24;
    func_80A6C968_jp(actor,5);
}

void func_80A6E210_jp(Npc_Shop_Mastersp* actor, Game_Play* game_play,s32 idx) {
    ShopThinkData* data=&D_80A6E51C_jp[idx];
    actor->think=idx;
    actor->think_main=data->main;
    actor->talk_request=data->talk;
    actor->talk_idx=data->talk_idx;
    actor->next_think=data->next;
    data->init(actor,game_play);
}

void func_80A6E268_jp(Actor* thisx, Game_Play* game_play,s32 idx) {
    D_80A6E6AC_jp[idx]((Npc_Shop_Mastersp*)thisx,game_play);
}

void func_80A6E298_jp(Actor* thisx, Game_Play* game_play) {
    ((Npc_Shop_Mastersp*)thisx)->think_proc=func_80A6E268_jp;
    common_data.clip.unk_040->unk_110(thisx,game_play,6,0);
}

void func_80A6E2D8_jp(Actor* thisx, Game_Play* game_play) {
    if(!common_data.clip.unk_040->unk_110(thisx,game_play,-1,1))common_data.clip.unk_040->unk_110(thisx,game_play,-1,2);
}

void func_80A6E344_jp(Actor* thisx, Game_Play* game_play,s32 idx) {
    D_80A6E6B4_jp[idx]((Npc_Shop_Mastersp*)thisx,game_play);
}

void func_80A6E374_jp(Actor* thisx, Game_Play* game_play) {
    common_data.clip.unk_040->unk_E4(thisx,game_play);
}
