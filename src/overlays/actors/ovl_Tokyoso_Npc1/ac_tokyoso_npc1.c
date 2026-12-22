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

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/actors/ovl_Tokyoso_Npc1/ac_tokyoso_npc1/aTKN1_actor_ct.s")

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

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/actors/ovl_Tokyoso_Npc1/ac_tokyoso_npc1/func_80A74C78_jp.s")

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

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/actors/ovl_Tokyoso_Npc1/ac_tokyoso_npc1/func_80A74DDC_jp.s")

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/actors/ovl_Tokyoso_Npc1/ac_tokyoso_npc1/func_80A74EEC_jp.s")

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

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/actors/ovl_Tokyoso_Npc1/ac_tokyoso_npc1/func_80A75300_jp.s")

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/actors/ovl_Tokyoso_Npc1/ac_tokyoso_npc1/func_80A75494_jp.s")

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

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/actors/ovl_Tokyoso_Npc1/ac_tokyoso_npc1/func_80A758C4_jp.s")

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/actors/ovl_Tokyoso_Npc1/ac_tokyoso_npc1/func_80A7594C_jp.s")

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

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/actors/ovl_Tokyoso_Npc1/ac_tokyoso_npc1/func_80A75AF0_jp.s")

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
