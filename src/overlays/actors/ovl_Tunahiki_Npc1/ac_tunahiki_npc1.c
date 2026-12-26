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
extern void func_80A931A4_jp(Tunahiki_Npc1*,Game_Play*,u8),func_80A930A4_jp(Tunahiki_Npc1*,Game_Play*,s32),func_80A92F00_jp(Tunahiki_Npc1*,Game_Play*);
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

#include "c_keyframe.h"
#include "m_collision_bg.h"
#include "unknown_structs.h"
#include "overlays/actors/ovl_Tunahiki_Control/ac_tunahiki_control.h"

extern struct_809AEFA4 D_80A933D4_jp;
extern s32 D_80A933F0_jp[];

typedef struct TNN1ThinkData {
    u8 proc;
    u8 init;
    u8 request;
    u8 talk;
    u8 next;
} TNN1ThinkData;

extern TNN1ThinkData D_80A93420_jp[];
extern Tunahiki_Npc1ActionFunc D_80A93434_jp[];
extern Tunahiki_Npc1ActionFunc D_80A93440_jp[];
extern ActorFunc D_80A93454_jp[];

void func_80A931A4_jp(Tunahiki_Npc1*, Game_Play*, u8);
// Established sibling names retain native linker symbols.
#define aTNN1_actor_move func_80A9270C_jp
#define aTNN1_talk_init func_80A92884_jp
#define aTNN1_make_ase func_80A929FC_jp
#define aTNN1_common_init func_80A930A4_jp
#define aTNN1_setup_think_proc func_80A931A4_jp
#define aTNN1_talk_end_chk func_80A92924_jp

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

void aTNN1_actor_ct(Actor* thisx, Game_Play* play) {
    Tunahiki_Npc1* actor = (Tunahiki_Npc1*)thisx;

    if (common_data.clip.unk_040->unk_BC(thisx, play) == TRUE) {
        actor->scheduleProc = func_80A93338_jp;

        common_data.clip.unk_040->unk_C0(
            thisx, play, &D_80A933D4_jp
        );

        actor->ignoreTimer = -1;
        actor->talkPending = FALSE;
        actor->headLock = TRUE;
        actor->talkTurn = 2;

        {
            s32 looks = mNpc_GetNpcLooks(thisx);
            actor->baseMsg = D_80A933F0_jp[looks];
        }

        actor->checkKind = 0;
        thisx->world.pos.y =
            mCoBG_GetBgY_OnlyCenter_FromWpos2(
                thisx->world.pos, 0.0f
            );

        thisx->velocity.y = 0.0f;
        thisx->gravity = 0.0f;
        thisx->terminalVelocity = 0.0f;
    }
}

void aTNN1_actor_save(Actor* thisx, Game_Play* game_play UNUSED) {
    mNpc_RenewalSetNpc(thisx);
}

void aTNN1_actor_dt(Actor* thisx, Game_Play* play) {
    TunahikiControlSave* event =
        (TunahikiControlSave*)mEv_get_save_area(9, 9);

    common_data.clip.unk_040->unk_C4(thisx, play);

    event->flags |= 1U << (thisx->fgName - 0xD05F);
}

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

void aTNN1_actor_move(Actor* thisx, Game_Play* play) {
    TunahikiControlSave* event =
        (TunahikiControlSave*)mEv_get_save_area(9, 9);

    common_data.clip.unk_040->unk_D0(thisx, play);

    if (event != NULL) {
        if (event->npcState == 2 &&
            !(event->flags &
              (1U << (thisx->fgName - 0xD05F)))) {
            Actor_delete(thisx);
        }
    }
}

void func_80A927A0_jp(Actor* thisx) {
    Tunahiki_Npc1* actor=(Tunahiki_Npc1*)thisx;
    TNN1Talk* text=&D_80A93408_jp[actor->talkIdx];
    mDemo_Set_msg_num((s32)(fqrand()*3.0f)+actor->baseMsg+text->msg);mDemo_Set_talk_turn(text->turn);mDemo_Set_camera(text->camera);actor->talkProc=(Tunahiki_Npc1ActionFunc)none_proc1;
}

void func_80A92838_jp(Actor* thisx, Game_Play* play) {
    if(!((Tunahiki_Npc1*)thisx)->talkPending)mDemo_Request(7,thisx,func_80A927A0_jp);else ((Tunahiki_Npc1*)thisx)->talkPending=0;
}

s32 aTNN1_talk_init(Actor* thisx, Game_Play* play) {
    Tunahiki_Npc1* actor = (Tunahiki_Npc1*)thisx;
    TunahikiControlSave* event =
        (TunahikiControlSave*)mEv_get_save_area(9, 9);

    actor->talkRequest = (ActorFunc)none_proc1;

    mDemo_Set_ListenAble();
    mDemo_Start(thisx);

    event->flags |= 0x20U << (thisx->fgName - 0xD05F);

    if (actor->timer != 0) {
        common_data.clip.unk_090->effect_kill_proc(
            0x1E, thisx->fgName
        );
        actor->timer = 0;
    }

    return TRUE;
}

s32 aTNN1_talk_end_chk(Actor* thisx, Game_Play* play) {
    Tunahiki_Npc1* actor = (Tunahiki_Npc1*)thisx;
    Game_Play* gamePlay = play;
    s32 result = FALSE;
    TunahikiControlSave* event =
        (TunahikiControlSave*)mEv_get_save_area(9, 9);

    actor->talkProc(actor, gamePlay);

    if (!mDemo_Check(8, thisx) &&
        !mDemo_Check(7, thisx)) {
        func_80A931A4_jp(actor, gamePlay, actor->nextThink);
        result = TRUE;

        event->flags &=
            ~(0x20U << (thisx->fgName - 0xD05F));
    }

    actor->frame.currentFrame = event->counter;

    return result;
}

void aTNN1_make_ase(Tunahiki_Npc1* actor, Game_Play* play) {
    xyz_t pos;
    Actor* thisx = &actor->actor;

    pos.x =
        (thisx->world.pos.x + actor->rightHandPos.x) * 0.5f;

    pos.y =
        actor->rightHandPos.y * 3.0f -
        thisx->world.pos.y * 2.0f;

    pos.z = thisx->world.pos.z;

    common_data.clip.unk_090->unk_00(
        0x1E, pos, 1, 0,
        (Game*)play, thisx->fgName, 0, 0
    );
}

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

void aTNN1_common_init(
    Tunahiki_Npc1* actor,
    Game_Play* play,
    s32 animation
) {
    TunahikiControlSave* event =
        (TunahikiControlSave*)mEv_get_save_area(9, 9);

    actor->actionIndex = 0;

    func_80A9306C_jp(actor, play);

    common_data.clip.unk_040->animation_init_proc(
        &actor->actor, animation, FALSE
    );

    actor->frame.mode = ANIMATION_STOP;
    actor->talkAnimation = animation;
    actor->frame.currentFrame = event->counter;
}

void func_80A93144_jp(Tunahiki_Npc1* actor, Game_Play* play) {
    func_80A930A4_jp(actor,play,109);
}

void func_80A93164_jp(Tunahiki_Npc1* actor, Game_Play* play) {
    func_80A930A4_jp(actor,play,110);
}

void func_80A93184_jp(Tunahiki_Npc1* actor, Game_Play* play) {
    func_80A930A4_jp(actor,play,111);
}

void aTNN1_setup_think_proc(
    Tunahiki_Npc1* actor,
    Game_Play* play,
    u8 index
) {
    TNN1ThinkData* data = &D_80A93420_jp[index];

    actor->thinkIndex = index;
    actor->actionProc = D_80A93434_jp[data->proc];
    actor->talkRequest = D_80A93454_jp[data->request];
    actor->talkIdx = data->talk;
    actor->nextThink = data->next;

    D_80A93440_jp[data->init](actor, play);

    actor->talkPending = TRUE;
}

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
