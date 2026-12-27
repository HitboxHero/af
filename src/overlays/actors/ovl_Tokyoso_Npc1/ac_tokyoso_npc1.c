#include "ac_tokyoso_npc1.h"
#include "m_lib.h"
#include "m_actor_dlftbls.h"
#include "m_object.h"
#include "audio.h"
#include "overlays/actors/ovl_Tokyoso_Control/ac_tokyoso_control.h"
#include "m_event.h"
#include "overlays/gamestates/ovl_play/m_play.h"

void aTKN1_actor_ct(Actor* thisx, Game_Play* game_play);
void aTKN1_actor_dt(Actor* thisx, Game_Play* game_play);
void aTKN1_actor_init(Actor* thisx, Game_Play* game_play);
void aTKN1_actor_save(Actor* thisx, Game_Play* game_play);

extern void func_80A75CDC_jp(Tokyoso_Npc1* actor, Game_Play* play, u8 index);

#include "m_common_data.h"
#include "m_demo.h"
#include "m_npc.h"
#include "unknown_structs.h"
#include "libc64/qrand.h"

extern struct_809AEFA4 D_80A75F64_jp;
extern s32 D_80A75F80_jp[];

void func_80A75EC4_jp(Tokyoso_Npc1*, Game_Play*, s32);
void func_80A74EEC_jp(Tokyoso_Npc1*, Game_Play*, s16);
s32 func_80A74F84_jp(Tokyoso_Npc1*, Game_Play*);

typedef struct TokyosoNpcEvent {
    u16 state;
    u16 flags;
} TokyosoNpcEvent;
// Established sibling names retain native linker symbols.
#define aTKN1_kokeru func_80A75494_jp
#define aTKN1_think_main_proc func_80A75AF0_jp
#define aTKN1_actor_move func_80A74C78_jp
#define aTKN1_run func_80A75300_jp
#define aTKN1_move func_80A758C4_jp
#define aTKN1_move_wm func_80A7594C_jp

#if 0
ActorProfile Tokyoso_Npc1_Profile = {
    /* */ ACTOR_TOKYOSO_NPC1,
    /* */ ACTOR_PART_NPC,
    /* */ 0,
    /* */ 0xD02E,
    /* */ GAMEPLAY_KEEP,
    /* */ sizeof(Tokyoso_Npc1),
    /* */ aTKN1_actor_ct,
    /* */ aTKN1_actor_dt,
    /* */ aTKN1_actor_init,
    /* */ (void*)none_proc1,
    /* */ aTKN1_actor_save,
};
#endif

void aTKN1_actor_ct(Actor* thisx, Game_Play* play) {
    Tokyoso_Npc1* actor = (Tokyoso_Npc1*)thisx;

    if (common_data.clip.unk_040->unk_BC(thisx, play) == TRUE) {
        actor->scheduleProc = func_80A75EC4_jp;
        common_data.clip.unk_040->unk_C0(
            thisx, play, &D_80A75F64_jp
        );

        actor->ignoreTimer = -1;
        {
            s32 looks = mNpc_GetNpcLooks(thisx);
            actor->baseMsg = D_80A75F80_jp[looks];
        }
        actor->changeFlag = FALSE;
        actor->raceFlags = 0;
        actor->headLock = TRUE;
    }
}

void aTKN1_actor_save(Actor* thisx, Game_Play* game_play UNUSED) {
    mNpc_RenewalSetNpc(thisx);
}

void aTKN1_actor_dt(Actor* thisx, Game_Play* game_play) {
    common_data.clip.unk_040->unk_C4(thisx, game_play);
}

void aTKN1_actor_init(Actor* thisx, Game_Play* game_play) {
    common_data.clip.unk_040->unk_CC(thisx, game_play);
}

s32 func_80A74BDC_jp(Tokyoso_Npc1* actor, u8 prio, u8 action, u8 type, u16 obj, s16 x, s16 z) {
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

void aTKN1_actor_move(Actor* thisx, Game_Play* play) {
    TokyosoNpcEvent* event =
        (TokyosoNpcEvent*)mEv_get_save_area(0xA, 8);

    common_data.clip.unk_040->unk_D0(thisx, play);

    if (event != NULL && event->state == 3) {
        u16 flags = event->flags;
        u32 flag = 1U << (thisx->fgName - 0xD02D);

        if (!(flags & flag)) {
            event->flags = flags | flag;
            Actor_delete(thisx);
        }
    }
}

void func_80A74D0C_jp(Actor* thisx) {
    Tokyoso_Npc1* actor = (Tokyoso_Npc1*)thisx;
    common_data.clip.tokyosoClip->talkRequest(thisx);
    actor->talkProc = (Tokyoso_Npc1ActionFunc)none_proc1;
}

void func_80A74D50_jp(Actor* thisx, Game_Play* game_play) {
    extern void func_80A74D0C_jp(Actor*);
    Tokyoso_Npc1* actor = (Tokyoso_Npc1*)thisx;
    if (!actor->changeFlag) {
        mDemo_Request(7, thisx, func_80A74D0C_jp);
    } else {
        actor->changeFlag = FALSE;
    }
}

s32 func_80A74D9C_jp(Actor* thisx, Game_Play* game_play) {
    Tokyoso_Npc1* actor = (Tokyoso_Npc1*)thisx;
    actor->talkRequest = (ActorFunc)none_proc1;
    mDemo_Set_ListenAble();
    mDemo_Start(thisx);
    return TRUE;
}

s32 func_80A74DDC_jp(Actor* thisx, Game_Play* game_play) {
    Tokyoso_Npc1* actor = (Tokyoso_Npc1*)thisx;
    Game_Play* play = game_play;
    s32 ret = FALSE;
    actor->talkProc(actor, play);
    if (!mDemo_Check(8, thisx) && !mDemo_Check(7, thisx)) {
        func_80A75CDC_jp(actor, play, actor->nextThink);
        ret = TRUE;
    }
    if (cKF_FrameControl_stop_proc(&actor->frame) == TRUE && actor->animationIndex == actor->talkAnimation) {
        s32 anim;
        AnimationMode mode = ANIMATION_STOP;
        switch (actor->talkAnimation) {
            default: anim = 0xEB; break;
            case 0x68:
                anim = 0x66;
                mode = ANIMATION_REPEAT;
                actor->turnStep = 0x800;
                actor->turnTarget = thisx->yawTowardsPlayer;
                break;
            case 0x67: anim = 0x68; break;
        }
        if (anim != 0xEB) {
            actor->talkAnimation = anim;
            common_data.clip.unk_040->animation_init_proc(thisx, anim, 1);
            actor->frame.mode = mode;
        }
    }
    return ret;
}

void func_80A74EEC_jp(Tokyoso_Npc1* actor, Game_Play* play, s16 step) {
    Actor* thisx = &actor->actor;
    u16* event = (u16*)mEv_get_save_area(0xA, 8);
    thisx->speed = 0.0f;
    func_80A75CDC_jp(actor, play, step + 0xD);
    actor->raceFlags &= ~1;
    event[1] |= 0x2000 << ((thisx->fgName - 0xD02D) & 1);
}

s32 func_80A74F84_jp(Tokyoso_Npc1* actor, Game_Play* play) {
    u16* event = (u16*)mEv_get_save_area(0xA, 8);
    if (event[1] & (0x80 << ((actor->actor.fgName - 0xD02D) & 1))) {
        actor->nextAction = 8;
        common_data.clip.tokyosoClip->nextPos(&actor->actor, ((actor->actor.fgName - 0xD02D) & 1));
        func_80A75CDC_jp(actor, play, 1);
        event[1] &= ~(0x80 << ((actor->actor.fgName - 0xD02D) & 1));
        return TRUE;
    }
    return FALSE;
}

void func_80A75050_jp(Tokyoso_Npc1* actor, Game_Play* play) {
    u16* event = (u16*)mEv_get_save_area(0xA, 8);
    if (event != NULL && event[0] == 2) {
        actor->actor.flags |= 0x10;
        if (((actor->actor.fgName - 0xD02E) & 2) == 0) {
            func_80A75CDC_jp(actor, play, 6);
        } else {
            func_80A75CDC_jp(actor, play, 18);
        }
    }
}

void func_80A750E0_jp(Tokyoso_Npc1* actor, Game_Play* play) {
    extern f32 fqrand(void);
    if (!func_80A74F84_jp(actor, play)) {
        if (actor->timer > 0) {
            actor->timer--;
        } else {
            actor->nextAction = 7;
            actor->timer = fqrand() * 30.0f + 30.0f;
            common_data.clip.tokyosoClip->nextWarmup(&actor->actor);
            func_80A75CDC_jp(actor, play, 3);
        }
    }
}

void func_80A75184_jp(Tokyoso_Npc1* actor, Game_Play* play) {
    extern f32 fqrand(void);
    if (!func_80A74F84_jp(actor, play)) {
        if (actor->timer > 0) {
            actor->timer--;
        } else {
            actor->nextAction = 5;
            common_data.clip.tokyosoClip->nextWarmup(&actor->actor);
            func_80A75CDC_jp(actor, play, 3);
        }
    }
}

void func_80A751F8_jp(Tokyoso_Npc1* actor, Game_Play* play) {
    if (actor->actionIndex == 3) {
        func_80A75CDC_jp(actor, play, ++actor->thinkIndex);
    }
}

void func_80A75234_jp(Tokyoso_Npc1* actor, Game_Play* play) {
    u16* event = (u16*)mEv_get_save_area(0xA, 8);
    if ((event[1] & (0x80 << ((actor->actor.fgName - 0xD02D) & 1))) && !(event[1] & 0x200)) {
        common_data.clip.tokyosoClip->nextRun(&actor->actor);
        func_80A75CDC_jp(actor, play, 11);
        event[1] &= ~(0x80 << ((actor->actor.fgName - 0xD02D) & 1));
        actor->raceFlags |= 1;
    }
}

void aTKN1_run(Tokyoso_Npc1* actor, Game_Play* play) {
    s16 goal;
    Actor* thisx = &actor->actor;

    if ((actor->actionIndex == 2 &&
         actor->actionStep == 0xFF) ||
        common_data.clip.tokyosoClip->runCheck(thisx)) {

        goal = common_data.clip.tokyosoClip->goalCheck(thisx);

        if (goal == 0) {
            common_data.clip.tokyosoClip->nextRun(thisx);

            if (common_data.clip.tokyosoClip->topCheck(thisx) &&
                fqrand() < 0.1f) {
                func_80A75CDC_jp(actor, play, 12);
            } else {
                func_80A75CDC_jp(actor, play, 11);
            }
        } else {
            func_80A74EEC_jp(actor, play, goal);
        }
    } else if (actor->targetX != (s16)actor->moveTargetX ||
               actor->targetZ != (s16)actor->moveTargetZ) {
        common_data.clip.tokyosoClip->nextRun(thisx);
        func_80A75CDC_jp(actor, play, 11);
    }
}

void aTKN1_kokeru(Tokyoso_Npc1* actor, Game_Play* play) {
    Actor* thisx = &actor->actor;

    if (cKF_FrameControl_passCheck_now(&actor->frame, 8.0f)) {
        common_data.clip.unk_090->unk_00(
            0x35,
            thisx->world.pos,
            1,
            thisx->world.rot.y,
            (Game*)play,
            thisx->fgName,
            thisx->colCheck.colResult.unk5,
            1
        );
    }

    if (cKF_FrameControl_stop_proc(&actor->frame) == TRUE &&
        thisx->speed == 0.0f) {
        func_80A75CDC_jp(actor, play, 13);
    }
}

void func_80A75580_jp(Tokyoso_Npc1* actor, Game_Play* play) {
    if (cKF_FrameControl_stop_proc(&actor->frame) == TRUE) {
        s16 goal = common_data.clip.tokyosoClip->goalCheck(&actor->actor);
        if (goal == 0) {
            func_80A75CDC_jp(actor, play, 10);
        } else {
            func_80A74EEC_jp(actor, play, goal);
        }
    }
}

void func_80A755FC_jp(Tokyoso_Npc1* actor, Game_Play* play) {
    u16* event = (u16*)mEv_get_save_area(0xA, 8);
    if (event[1] & 0x400) {
        func_80A75CDC_jp(actor, play, 0x14);
    }
}

void func_80A75648_jp(Tokyoso_Npc1* actor, Game_Play* play) {
    s32 index = ((actor->actor.fgName - 0xD02D) & 1);
    u8* event = mEv_get_save_area(0xA, 8);
    actor->demoFlags |= 0x800;
    if (event[0x1C] || event[0x1D]) {
        func_80A75CDC_jp(actor, play, 21);
        actor->demoFlags &= ~0x800;
    } else {
        s16* pos = (s16*)(event+0xA);
        func_80A74BDC_jp(actor, 4, 4, 3, 0, pos[index*2], pos[index*2+1]);
    }
}

void func_80A75714_jp(Tokyoso_Npc1* actor, Game_Play* play) {
    if (actor->actionIndex == 3) {
        func_80A75CDC_jp(actor, play, 0x11);
    }
}

void func_80A75744_jp(Tokyoso_Npc1* actor, Game_Play* play) {
    u16* event = (u16*)mEv_get_save_area(0xA, 8);
    if (event[1] & (0x20 << ((actor->actor.fgName - 0xD02D) & 1))) {
        actor->nextAction = 5;
        common_data.clip.tokyosoClip->nextPos(&actor->actor, ((actor->actor.fgName - 0xD02D) & 1));
        func_80A75CDC_jp(actor, play, 1);
    } else if (event[1] & 0x60) {
        func_80A75CDC_jp(actor, play, 22);
    }
    if (((actor->actor.fgName - 0xD02D) & 1)) {
        sAdo_OngenPos((u32)actor, 0x2F, &actor->actor.world.pos);
    } else {
        sAdo_OngenPos((u32)actor, 0x31, &actor->actor.world.pos);
    }
}

void func_80A75840_jp(Tokyoso_Npc1* actor, Game_Play* play) {
    u16* event = (u16*)mEv_get_save_area(0xA, 8);
    if (event[1] & (0x20 << ((actor->actor.fgName - 0xD02D) & 1))) {
        actor->nextAction = 5;
        common_data.clip.tokyosoClip->nextPos(&actor->actor, ((actor->actor.fgName - 0xD02D) & 1));
        func_80A75CDC_jp(actor, play, 1);
    }
}

void aTKN1_move(Tokyoso_Npc1* actor, Game_Play* play) {
    if (actor->actionIndex == 1) {
        func_80A75CDC_jp(actor, play, actor->nextAction);
    } else if (actor->targetX != (s16)actor->moveTargetX ||
               actor->targetZ != (s16)actor->moveTargetZ) {
        func_80A75CDC_jp(actor, play, 1);
    }
}

void aTKN1_move_wm(Tokyoso_Npc1* actor, Game_Play* play) {
    if (!func_80A74F84_jp(actor, play)) {
        if (actor->actionIndex == 1) {
            func_80A75CDC_jp(actor, play, actor->nextAction);
        } else if (actor->targetX != (s16)actor->moveTargetX ||
                   actor->targetZ != (s16)actor->moveTargetZ) {
            func_80A75CDC_jp(actor, play, actor->nextAction);
        }
    }
}

void func_80A759EC_jp(Tokyoso_Npc1* actor, Game_Play* play) {
    u16* event = (u16*)mEv_get_save_area(0xA, 8);
    s32 index = ((actor->actor.fgName - 0xD02D) & 1);
    if (event[1] & (0x800 << index)) {
        actor->nextAction = 18;
        common_data.clip.tokyosoClip->nextPos(&actor->actor, index + 2);
        func_80A75CDC_jp(actor, play, 1);
    }
    if (actor->thinkIndex == 16 && cKF_FrameControl_passCheck_now(&actor->frame, 9.0f)) {
        switch (mNpc_GetNpcSoundSpec(&actor->actor)) {
            case 3: sAdo_OngenTrgStart(0x159, &actor->actor.world.pos); break;
            case 4: sAdo_OngenTrgStart(0x15A, &actor->actor.world.pos); break;
            default: sAdo_OngenTrgStart(0x158, &actor->actor.world.pos); break;
        }
    }
}

void aTKN1_think_main_proc(Tokyoso_Npc1* actor, Game_Play* play) {
    Actor* thisx = &actor->actor;

    if (mDemo_Check(7, thisx) == TRUE) {
        return;
    }

    if (actor->actionStep == 0xFF) {
        actor->demoFlags |= 3;
    }

    if (actor->thinkIndex == 11) {
        actor->maxSpeed = actor->runSpeed;
        actor->actionProc(actor, play);
    } else if (actor->actionStep == 0xFF) {
        actor->actionProc(actor, play);
    } else if (actor->thinkIndex == 12 ||
               actor->thinkIndex == 13) {
        actor->actionProc(actor, play);
    }

    if (actor->thinkIndex == 11) {
        if (fqrand() < 0.1f) {
            common_data.clip.unk_090->unk_00(
                0x1F,
                thisx->world.pos,
                1,
                thisx->shape.rot.y,
                (Game*)play,
                thisx->fgName,
                thisx->colCheck.colResult.unk5,
                0
            );
        }
    }

    if ((actor->raceFlags & 1) &&
        common_data.clip.tokyosoClip != NULL) {
        common_data.clip.tokyosoClip->runProc(thisx);
    }
}

void func_80A75C94_jp(Tokyoso_Npc1* actor, Game_Play* play) {
    actor->actor.colStatus.mass = 0xFE;
    actor->hideRequest = FALSE;
    func_80A75CDC_jp(actor, play, 0);
    actor->thinkState = 0;
    actor->demoFlags = 3;
    actor->turnStep = 0x800;
}

void func_80A75CDC_jp(Tokyoso_Npc1* actor, Game_Play* play, u8 index) {
    typedef struct { u8 proc, init, request, talk, next; } ThinkData;
    extern ThinkData D_80A75F98_jp[];
    extern Tokyoso_Npc1ActionFunc D_80A7600C_jp[];
    extern ActorFunc D_80A76050_jp[];
    ThinkData* data = &D_80A75F98_jp[index];
    actor->thinkIndex = index;
    actor->actionProc = D_80A7600C_jp[data->proc];
    actor->talkRequest = D_80A76050_jp[data->request];
    actor->talkIndex = data->talk;
    actor->nextThink = data->next;
    if (common_data.clip.tokyosoClip != NULL) {
        common_data.clip.tokyosoClip->thinkInit(&actor->actor, play, data->init);
    }
    actor->changeFlag = TRUE;
}

void func_80A75D84_jp(Tokyoso_Npc1* actor, Game_Play* play, s32 type) {
    extern void func_80A75C94_jp(Tokyoso_Npc1* actor, Game_Play* play);
    extern void func_80A75AF0_jp(Tokyoso_Npc1* actor, Game_Play* play);
    switch (type) {
        case 0:
            func_80A75C94_jp(actor, play);
            break;
        case 1:
            func_80A75AF0_jp(actor, play);
            break;
    }
}

void func_80A75DCC_jp(Tokyoso_Npc1* actor, Game_Play* play) {
    actor->thinkProc = func_80A75D84_jp;
    common_data.clip.unk_040->unk_110(&actor->actor, play, 8, 0);
}

void func_80A75E0C_jp(Tokyoso_Npc1* actor, Game_Play* play) {
    if (common_data.clip.unk_040->unk_110(&actor->actor, play, -1, 1) == 0) {
        common_data.clip.unk_040->unk_110(&actor->actor, play, -1, 2);
    } else if (actor->talkState == 1 && actor->thinkIndex == 11) {
        common_data.clip.tokyosoClip->nextRun(&actor->actor);
        func_80A75CDC_jp(actor, play, 11);
    }
}

void func_80A75EC4_jp(Tokyoso_Npc1* actor, Game_Play* play, s32 type) {
    extern void func_80A75DCC_jp(Tokyoso_Npc1* actor, Game_Play* play);
    extern void func_80A75E0C_jp(Tokyoso_Npc1* actor, Game_Play* play);
    switch (type) {
        case 0:
            func_80A75DCC_jp(actor, play);
            break;
        case 1:
            func_80A75E0C_jp(actor, play);
            break;
    }
}

void func_80A75F0C_jp(Actor* thisx, Game_Play* game_play) {
    common_data.clip.unk_040->unk_E4(thisx, game_play);
}
