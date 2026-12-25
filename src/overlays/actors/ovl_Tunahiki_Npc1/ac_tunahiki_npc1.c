#include "libc/stddef.h"
#include "ac_tunahiki_npc1.h"

typedef char Tunahiki_Npc1RequestOffsetCheck[(offsetof(Tunahiki_Npc1, requestArgs) == 0x7D8) ? 1 : -1];
typedef char Tunahiki_Npc1RequestPriorityCheck[(offsetof(Tunahiki_Npc1, requestPriority) == 0x7D4) ? 1 : -1];
typedef char Tunahiki_Npc1SizeCheck[(sizeof(Tunahiki_Npc1) == 0x94C) ? 1 : -1];
#include "m_lib.h"
#include "m_actor_dlftbls.h"
#include "m_object.h"
#include "overlays/gamestates/ovl_play/m_play.h"

void aTNN1_actor_ct(Actor* thisx, Game_Play* game_play);
void aTNN1_actor_dt(Actor* thisx, Game_Play* game_play);
void aTNN1_actor_init(Actor* thisx, Game_Play* game_play);
void aTNN1_actor_save(Actor* thisx, Game_Play* game_play);

#include "m_common_data.h"
#include "m_demo.h"
#include "m_event.h"
#include "m_npc.h"
#include "libc64/qrand.h"

typedef struct TNN1Save {
    u8 unk[0xC];
    f32 progress;
    s16 state;
    u16 removed;
} TNN1Save;
typedef struct TNN1Talk {
    s32 msg;
    u8 turn;
    u8 camera;
    u8 pad[2];
} TNN1Talk;
extern TNN1Talk D_80A93408_jp[];
extern s32 func_80A92670_jp(Tunahiki_Npc1*,u8,u8,u8,u16,s16,s16);
extern void func_80A931A4_jp(Tunahiki_Npc1*,Game_Play*,s32),func_80A930A4_jp(Tunahiki_Npc1*,Game_Play*,s32),func_80A92F00_jp(Tunahiki_Npc1*,Game_Play*);
void aTNN1_actor_dt(Actor* thisx, Game_Play* play);
void aTNN1_actor_init(Actor* thisx, Game_Play* play);
void func_80A9270C_jp(Actor* thisx, Game_Play* play);
void func_80A927A0_jp(Actor* thisx);
void func_80A92838_jp(Actor* thisx, Game_Play* play);
void func_80A92E20_jp(Tunahiki_Npc1* actor, Game_Play* play);
void func_80A92E98_jp(Tunahiki_Npc1* actor, Game_Play* play);
void func_80A9306C_jp(Tunahiki_Npc1* actor, Game_Play* play);
void func_80A93144_jp(Tunahiki_Npc1* actor, Game_Play* play);
void func_80A93164_jp(Tunahiki_Npc1* actor, Game_Play* play);
void func_80A93184_jp(Tunahiki_Npc1* actor, Game_Play* play);
void func_80A93244_jp(Tunahiki_Npc1* actor, Game_Play* play,s32 idx);
void func_80A9328C_jp(Tunahiki_Npc1* actor, Game_Play* play);
void func_80A932CC_jp(Actor* thisx, Game_Play* play);
void func_80A93338_jp(Tunahiki_Npc1* actor, Game_Play* play,s32 idx);
void func_80A93380_jp(Actor* thisx, Game_Play* play);

#if 0
ActorProfile Tunahiki_Npc1_Profile = {
    /* */ ACTOR_TUNAHIKI_NPC1,
    /* */ ACTOR_PART_NPC,
    /* */ 0,
    /* */ 0xD060,
    /* */ GAMEPLAY_KEEP,
    /* */ sizeof(Tunahiki_Npc1),
    /* */ aTNN1_actor_ct,
    /* */ aTNN1_actor_dt,
    /* */ aTNN1_actor_init,
    /* */ (void*)none_proc1,
    /* */ aTNN1_actor_save,
};
#endif

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/actors/ovl_Tunahiki_Npc1/ac_tunahiki_npc1/aTNN1_actor_ct.s")

void aTNN1_actor_save(Actor* thisx, Game_Play* game_play UNUSED) {
    mNpc_RenewalSetNpc(thisx);
}

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/actors/ovl_Tunahiki_Npc1/ac_tunahiki_npc1/aTNN1_actor_dt.s")

void aTNN1_actor_init(Actor* thisx, Game_Play* play) {
    common_data.clip.unk_040->unk_CC(thisx,play);
}

s32 func_80A92670_jp(Tunahiki_Npc1* actor, u8 prio, u8 action, u8 type, u16 obj, s16 x, s16 z) {
    s32 result = FALSE;
    if (prio >= actor->requestPriority) {
        u16 args[6];
        bzero(args, sizeof(args));
        args[0] = obj;
        args[2] = x;
        args[3] = z;
        actor->requestPriority = prio;
        actor->requestAction = action;
        actor->requestType = type;
        mem_copy(actor->requestArgs, (u8*)args, sizeof(args));
        result = TRUE;
    }
    return result;
}

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/actors/ovl_Tunahiki_Npc1/ac_tunahiki_npc1/func_80A9270C_jp.s")

void func_80A927A0_jp(Actor* thisx) {
    Tunahiki_Npc1* actor=(Tunahiki_Npc1*)thisx;
    TNN1Talk* text=&D_80A93408_jp[actor->talkIdx];
    mDemo_Set_msg_num((s32)(fqrand()*3.0f)+actor->baseMsg+text->msg);mDemo_Set_talk_turn(text->turn);mDemo_Set_camera(text->camera);actor->talkProc=(Tunahiki_Npc1ActionFunc)none_proc1;
}

void func_80A92838_jp(Actor* thisx, Game_Play* play) {
    if(!((Tunahiki_Npc1*)thisx)->talkPending)mDemo_Request(7,thisx,func_80A927A0_jp);else ((Tunahiki_Npc1*)thisx)->talkPending=0;
}

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/actors/ovl_Tunahiki_Npc1/ac_tunahiki_npc1/func_80A92884_jp.s")

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/actors/ovl_Tunahiki_Npc1/ac_tunahiki_npc1/func_80A92924_jp.s")

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/actors/ovl_Tunahiki_Npc1/ac_tunahiki_npc1/func_80A929FC_jp.s")

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/actors/ovl_Tunahiki_Npc1/ac_tunahiki_npc1/func_80A92AC4_jp.s")

void func_80A92E20_jp(Tunahiki_Npc1* actor, Game_Play* play) {
    TNN1Save* save=(TNN1Save*)mEv_get_save_area(9,9);
    if(save!=NULL&&save->state==1){actor->actor.flags|=0x10;func_80A931A4_jp(actor,play,1);save->progress=0.0f;}
}

void func_80A92E98_jp(Tunahiki_Npc1* actor, Game_Play* play) {
    if(mDemo_Check(7,&actor->actor)!=1){if(actor->actionStep==0xFF)actor->demoFlags=0x14;actor->actionProc(actor,play);}
}

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/actors/ovl_Tunahiki_Npc1/ac_tunahiki_npc1/func_80A92F00_jp.s")

void func_80A9306C_jp(Tunahiki_Npc1* actor, Game_Play* play) {
    func_80A92670_jp(actor,4,0,0,0,0,0);
}

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/actors/ovl_Tunahiki_Npc1/ac_tunahiki_npc1/func_80A930A4_jp.s")

void func_80A93144_jp(Tunahiki_Npc1* actor, Game_Play* play) {
    func_80A930A4_jp(actor,play,109);
}

void func_80A93164_jp(Tunahiki_Npc1* actor, Game_Play* play) {
    func_80A930A4_jp(actor,play,110);
}

void func_80A93184_jp(Tunahiki_Npc1* actor, Game_Play* play) {
    func_80A930A4_jp(actor,play,111);
}

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/actors/ovl_Tunahiki_Npc1/ac_tunahiki_npc1/func_80A931A4_jp.s")

void func_80A93244_jp(Tunahiki_Npc1* actor, Game_Play* play,s32 idx) {
    switch(idx){case 0:func_80A92F00_jp(actor,play);break;case 1:func_80A92E98_jp(actor,play);break;}
}

void func_80A9328C_jp(Tunahiki_Npc1* actor, Game_Play* play) {
    actor->thinkProc=func_80A93244_jp;
    common_data.clip.unk_040->unk_110(&actor->actor,play,8,0);
}

void func_80A932CC_jp(Actor* thisx, Game_Play* play) {
    if(!common_data.clip.unk_040->unk_110(thisx,play,-1,1))common_data.clip.unk_040->unk_110(thisx,play,-1,2);
}

void func_80A93338_jp(Tunahiki_Npc1* actor, Game_Play* play,s32 idx) {
    switch(idx){case 0:func_80A9328C_jp(actor,play);break;case 1:func_80A932CC_jp(&actor->actor,play);break;}
}

void func_80A93380_jp(Actor* thisx, Game_Play* play) {
    common_data.clip.unk_040->unk_E4(thisx,play);
}
