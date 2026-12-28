#include "ac_tokyoso_npc0.h"
#include "m_lib.h"
#include "m_actor_dlftbls.h"
#include "m_object.h"
#include "audio.h"
#include "m_event.h"
#include "unknown_structs.h"
#include "m_collision_bg.h"
#include "overlays/gamestates/ovl_play/m_play.h"

void aTKN0_actor_ct(Actor* thisx, Game_Play* game_play);
void aTKN0_actor_dt(Actor* thisx, Game_Play* game_play);
void aTKN0_actor_init(Actor* thisx, Game_Play* game_play);
void aTKN0_actor_save(Actor* thisx, Game_Play* game_play);

extern void func_80A746B0_jp(Tokyoso_Npc0* actor, Game_Play* play, s16 index);

#if 0
ActorProfile Tokyoso_Npc0_Profile = {
    /* */ ACTOR_TOKYOSO_NPC0,
    /* */ ACTOR_PART_NPC,
    /* */ 0,
    /* */ 0xD02D,
    /* */ GAMEPLAY_KEEP,
    /* */ sizeof(Tokyoso_Npc0),
    /* */ aTKN0_actor_ct,
    /* */ aTKN0_actor_dt,
    /* */ aTKN0_actor_init,
    /* */ (void*)none_proc1,
    /* */ aTKN0_actor_save,
};
#endif

extern struct_809AEFA4 D_80A748E4_jp;
extern s32 D_80A74900_jp[];
void func_80A74848_jp(Tokyoso_Npc0*, Game_Play*, s32);

void aTKN0_actor_ct(Actor* thisx, Game_Play* game_play) {
    Tokyoso_Npc0* actor = (Tokyoso_Npc0*)thisx;
    if (common_data.clip.unk_040->unk_BC(thisx, game_play) == TRUE) {
        actor->scheduleProc = func_80A74848_jp;
        common_data.clip.unk_040->unk_C0(thisx, game_play, &D_80A748E4_jp);
        actor->ignoreTimer = -1;
        {
            s32 looks = mNpc_GetNpcLooks(thisx);
            actor->baseMsg = D_80A74900_jp[looks];
        }
        actor->changeFlag = FALSE;
        thisx->unk_140 = 800.0f;
        {
            u16* event = (u16*)mEv_get_save_area(0xA, 8);
            if (event != NULL && event[0] == 3) {
                event[0] = 0;
                event[1] = 0;
            }
        }
        actor->headLock = TRUE;
        actor->collisionCheckKind = 0;
        thisx->world.pos.y = mCoBG_GetBgY_OnlyCenter_FromWpos2(thisx->world.pos, 0.0f);
        thisx->velocity.y = 0.0f;
        thisx->gravity = 0.0f;
        thisx->terminalVelocity = 0.0f;
    }
}

void aTKN0_actor_save(Actor* thisx, Game_Play* game_play UNUSED) {
    mNpc_RenewalSetNpc(thisx);
}

void aTKN0_actor_dt(Actor* thisx, Game_Play* game_play) {
    u16* event = (u16*)mEv_get_save_area(0xA, 8);
    if (event != NULL) {
        event[1] = 1;
        event[0] = 3;
    }
    common_data.clip.unk_040->unk_C4(thisx, game_play);
}

void aTKN0_actor_init(Actor* thisx, Game_Play* game_play) {
    common_data.clip.unk_040->unk_CC(thisx, game_play);
}

s32 func_80A73E2C_jp(Tokyoso_Npc0* actor, u8 prio, u8 action, u8 type, u16 obj, s16 x, s16 z) {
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

void func_80A73EC8_jp(Actor* thisx, Game_Play* game_play) {
    Tokyoso_Npc0* actor = (Tokyoso_Npc0*)thisx;
    if (actor->rightHandItem == NULL) {
        ToolActor* tool = common_data.clip.toolClip->aTOL_birth_proc(0x24, 3, (ToolActor*)thisx, game_play, -1, NULL);
        if (tool != NULL) {
            actor->rightHandItem = tool;
        }
    }
}

void func_80A73F2C_jp(Actor* thisx, Game_Play* game_play) {
    func_80A73EC8_jp(thisx, game_play);
    common_data.clip.unk_040->unk_D0(thisx, game_play);
}

void func_80A73F74_jp(Actor* thisx) {
    typedef struct { s32 msg; u8 turn; u8 camera; Tokyoso_Npc0ActionFunc proc; } TalkData;
    extern TalkData D_80A74918_jp[];
    extern f32 fqrand(void);
    Tokyoso_Npc0* actor = (Tokyoso_Npc0*)thisx;
    TalkData* data = &D_80A74918_jp[actor->talkIndex];
    mDemo_Set_msg_num(actor->baseMsg + (s32)(fqrand() * 2.0f) + data->msg);
    mDemo_Set_talk_turn(data->turn);
    mDemo_Set_camera(data->camera);
    actor->talkProc = data->proc;
}

void func_80A73FFC_jp(Actor* thisx, Game_Play* game_play) {
    extern void func_80A73F74_jp(Actor*);
    Tokyoso_Npc0* actor = (Tokyoso_Npc0*)thisx;
    if (!actor->changeFlag) {
        mDemo_Request(7, thisx, func_80A73F74_jp);
    } else {
        actor->changeFlag = FALSE;
    }
}

s32 func_80A74048_jp(Actor* thisx, Game_Play* game_play) {
    Tokyoso_Npc0* actor = (Tokyoso_Npc0*)thisx;
    actor->talkRequest = (ActorFunc)none_proc1;
    mDemo_Set_ListenAble();
    mDemo_Start(thisx);
    return TRUE;
}


s32 func_80A74088_jp(Actor* thisx, Game_Play* game_play) {
    Tokyoso_Npc0* actor = (Tokyoso_Npc0*)thisx;
    Game_Play* play = game_play;
    s32 ret = 0;
    actor->talkProc(actor, play);
    if (!mDemo_Check(8, thisx) && !mDemo_Check(7, thisx)) {
        func_80A746B0_jp(actor, play, actor->nextThink);
        ret = 1;
    }
    return ret;
}

void func_80A74104_jp(Tokyoso_Npc0* actor, Game_Play* play) {
    if (actor->actionIndex == 3) {
        func_80A746B0_jp(actor, play, ++actor->thinkIndex);
    }
}

void func_80A74140_jp(Tokyoso_Npc0* actor, Game_Play* play) {
    u16* event = (u16*)mEv_get_save_area(0xA, 8);
    if (event != NULL && event[0] == 1) {
        event[0] = 2;
        func_80A746B0_jp(actor, play, 2);
    }
}

void func_80A74198_jp(Tokyoso_Npc0* actor, Game_Play* play) {
    u16* event = (u16*)mEv_get_save_area(0xA, 8);
    if (event[1] & 0x200) {
        func_80A746B0_jp(actor, play, ++actor->thinkIndex);
    }
}

void func_80A741F8_jp(Tokyoso_Npc0* actor, Game_Play* play) {
    if (cKF_FrameControl_stop_proc(&actor->frame) == TRUE) {
        func_80A746B0_jp(actor, play, ++actor->thinkIndex);
    }
}

void func_80A7424C_jp(Tokyoso_Npc0* actor, Game_Play* play) {
    if (actor->timer > 0) {
        actor->timer--;
    } else {
        func_80A746B0_jp(actor, play, ++actor->thinkIndex);
    }
}

void func_80A7428C_jp(Tokyoso_Npc0* actor, Game_Play* play) {
    s16* event = (s16*)mEv_get_save_area(10, 8);

    actor->demoFlags |= 0x800;

    if (((u16*)event)[1] & 0x6000) {
        func_80A746B0_jp(actor, play, 2);
        actor->demoFlags &= ~0x800;
    } else {
        func_80A73E2C_jp(actor, 4, 4, 3, 0,
                         (s16)event[5], (s16)event[6]);
    }
}


void func_80A7432C_jp(Tokyoso_Npc0* actor, Game_Play* play) {
    if (mDemo_Check(7, &actor->actor) == TRUE) {
        return;
    }
    if (actor->actionStep == 0xFF) {
        actor->demoFlags = 0x14;
    }
    if (actor->actionStep == 0xFF || actor->actionIndex == 0) {
        actor->actionProc(actor, play);
    }
}

void func_80A743AC_jp(Tokyoso_Npc0* actor, Game_Play* play) {
    actor->actor.colStatus.mass = 0xFE;
    actor->hideRequest = FALSE;
    func_80A746B0_jp(actor, play, 0);
    actor->demoFlags = 0x14;
}

void func_80A743E4_jp(Tokyoso_Npc0* actor, Game_Play* play) {
    extern s32 func_80A73E2C_jp(Tokyoso_Npc0*, u8, u8, u8, u16, s16, s16);
    func_80A73E2C_jp(actor, 4, 0, 0, 0, 0, 0);
}

void func_80A7441C_jp(Tokyoso_Npc0* actor, Game_Play* play) {
    extern s32 func_80A73E2C_jp(Tokyoso_Npc0*, u8, u8, u8, u16, s16, s16);
    func_80A73E2C_jp(actor, 4, 3, 3, 0, (s32)actor->actor.world.pos.x, (s32)(actor->actor.world.pos.z + 10.0f));
}

void func_80A7447C_jp(Tokyoso_Npc0* actor, Game_Play* play) {
    u16* event = (u16*)mEv_get_save_area(0xA, 8);
    event[1] &= ~0x200;
}

void func_80A744B0_jp(Tokyoso_Npc0* actor, Game_Play* play) {
    common_data.clip.unk_040->animation_init_proc(&actor->actor, 0x6A, 0);
    actor->frame.mode = 0;
}

void func_80A744F4_jp(Tokyoso_Npc0* actor, Game_Play* play) {
    switch (mNpc_GetNpcSoundSpec(&actor->actor)) {
        case 3: sAdo_OngenTrgStart(0x15D, &actor->actor.world.pos); break;
        case 4: sAdo_OngenTrgStart(0x15E, &actor->actor.world.pos); break;
        default: sAdo_OngenTrgStart(0x116, &actor->actor.world.pos); break;
    }
    actor->timer = 40;
    common_data.clip.unk_040->animation_init_proc(&actor->actor, 0x6B, 0);
}

/* GameCube aTKN0_start_init; native event and effect arguments. */
void func_80A74594_jp(Tokyoso_Npc0* actor, Game_Play* play) {
    Actor* actorx = &actor->actor;
    xyz_t pos;
    u16* event = (u16*)mEv_get_save_area(0xA, 8);

    event[1] &= ~0x200;

    common_data.clip.unk_040->animation_init_proc(
        actorx, 0x6C, 0);

    actor->frame.mode = 0;

    pos.x = actor->rightHandPos.x;
    pos.y = actor->rightHandPos.y + 10.0f;
    pos.z = actor->rightHandPos.z;

    common_data.clip.unk_090->unk_00(
        1, pos, 1, actorx->shape.rot.y,
        &play->state, actorx->fgName, 0, 3);

    sAdo_OngenTrgStart(0x1053, &actorx->world.pos);
}

void func_80A7468C_jp(Tokyoso_Npc0* actor, Game_Play* play) {
    actor->actionIndex = 2;
    func_80A743E4_jp(actor, play);
}

void func_80A746B0_jp(Tokyoso_Npc0* actor, Game_Play* play, s16 index) {
    typedef struct { u8 proc, init, request, talk, next; } ThinkData;
    extern ThinkData D_80A74930_jp[];
    extern Tokyoso_Npc0ActionFunc D_80A74958_jp[], D_80A74974_jp[];
    extern ActorFunc D_80A74994_jp[];
    ThinkData* data = &D_80A74930_jp[index];
    actor->thinkIndex = index;
    actor->actionProc = D_80A74958_jp[data->proc];
    actor->talkRequest = D_80A74994_jp[data->request];
    actor->talkIndex = data->talk;
    actor->nextThink = data->next;
    D_80A74974_jp[data->init](actor, play);
    actor->changeFlag = TRUE;
}

void func_80A74754_jp(Tokyoso_Npc0* actor, Game_Play* play, s32 type) {
    extern void func_80A743AC_jp(Tokyoso_Npc0* actor, Game_Play* play);
    extern void func_80A7432C_jp(Tokyoso_Npc0* actor, Game_Play* play);
    switch (type) {
        case 0:
            func_80A743AC_jp(actor, play);
            break;
        case 1:
            func_80A7432C_jp(actor, play);
            break;
    }
}

void func_80A7479C_jp(Tokyoso_Npc0* actor, Game_Play* play) {
    actor->thinkProc = func_80A74754_jp;
    common_data.clip.unk_040->unk_110(&actor->actor, play, 8, 0);
}

void func_80A747DC_jp(Tokyoso_Npc0* actor, Game_Play* play) {
    if (common_data.clip.unk_040->unk_110(&actor->actor, play, -1, 1) == 0) {
        common_data.clip.unk_040->unk_110(&actor->actor, play, -1, 2);
    }
}

void func_80A74848_jp(Tokyoso_Npc0* actor, Game_Play* play, s32 type) {
    extern void func_80A7479C_jp(Tokyoso_Npc0* actor, Game_Play* play);
    extern void func_80A747DC_jp(Tokyoso_Npc0* actor, Game_Play* play);
    switch (type) {
        case 0:
            func_80A7479C_jp(actor, play);
            break;
        case 1:
            func_80A747DC_jp(actor, play);
            break;
    }
}

void func_80A74890_jp(Actor* thisx, Game_Play* game_play) {
    common_data.clip.unk_040->unk_E4(thisx, game_play);
}
