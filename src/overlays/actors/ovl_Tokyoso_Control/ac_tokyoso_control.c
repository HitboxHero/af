#include "ac_tokyoso_control.h"
#include "m_lib.h"
#include "m_actor_dlftbls.h"
#include "m_object.h"
#include "m_event.h"
#include "m_field_info.h"
#include "sys_math_atan.h"
#include "overlays/actors/ovl_Tokyoso_Npc1/ac_tokyoso_npc1.h"
#include "overlays/gamestates/ovl_play/m_play.h"

void aTKC_actor_ct(Actor* thisx, Game_Play* game_play);
void aTKC_actor_dt(Actor* thisx, Game_Play* game_play);
void aTKC_actor_move(Actor* thisx, Game_Play* game_play);

extern void func_80A77C70_jp(Tokyoso_Control*, s32);
extern void func_80A783AC_jp(Actor*);
extern void func_80A78698_jp(Actor*);
extern s16 func_80A78630_jp(Actor*);
extern s16 func_80A78730_jp(Actor*);
extern s16 func_80A78804_jp(Actor*);
extern s16 func_80A788B4_jp(Actor*);
extern void func_80A78374_jp(Actor*, Game_Play*, u8);
extern void func_80A7892C_jp(Actor*, s32);
extern void func_80A78990_jp(Actor*);
extern void func_80A78A68_jp(Actor*);

typedef struct {
    u16 state;
    u16 flags;
    s16 center[2];
    u8 unk_08[2];
    s16 pos[2][2];
    s16 angle[2];
    s16 nextAngle[2];
    u8 lap[2];
    u8 goal[2];
} RaceEvent;

extern s16 D_80A78B8C_jp[], D_80A78B94_jp[];


// Established sibling names retain native linker symbols.
#define aTKC_clip_next_run func_80A783AC_jp
#define aTKC_clip_get_angle func_80A78630_jp
#define aTKC_clip_run_check func_80A78730_jp
#define aTKC_clip_top_check func_80A78804_jp

#if 0
ActorProfile Tokyoso_Control_Profile = {
    /* */ ACTOR_TOKYOSO_CONTROL,
    /* */ ACTOR_PART_7,
    /* */ ACTOR_FLAG_10,
    /* */ 0x0000,
    /* */ GAMEPLAY_KEEP,
    /* */ sizeof(Tokyoso_Control),
    /* */ aTKC_actor_ct,
    /* */ aTKC_actor_dt,
    /* */ aTKC_actor_move,
    /* */ (void*)none_proc1,
    /* */ NULL,
};
#endif

void aTKC_actor_ct(Actor* thisx, Game_Play* game_play) {
    Tokyoso_Control* actor = (Tokyoso_Control*)thisx;
    RaceEvent* event = (RaceEvent*)mEv_get_save_area(0xA, 8);
    if (event == NULL) {
        func_80080080_jp(0xA, 8);
        event = (RaceEvent*)mEv_get_save_area(0xA, 8);
        event->state = 0;
        event->flags = 0;
    }
    actor->clip.nextRun = func_80A783AC_jp;
    actor->clip.getAngle = func_80A78630_jp;
    actor->clip.runProc = func_80A78698_jp;
    actor->clip.runCheck = func_80A78730_jp;
    actor->clip.topCheck = func_80A78804_jp;
    actor->clip.goalCheck = func_80A788B4_jp;
    actor->clip.thinkInit = func_80A78374_jp;
    actor->clip.nextPos = func_80A7892C_jp;
    actor->clip.nextWarmup = func_80A78990_jp;
    actor->clip.talkRequest = func_80A78A68_jp;
    common_data.clip.tokyosoClip = &actor->clip;
    func_80A77C70_jp(actor, 0);
}

void aTKC_actor_dt(Actor* thisx, Game_Play* game_play) {
    common_data.clip.tokyosoClip = NULL;
    func_800814B8_jp(0xA, thisx);
}

void aTKC_actor_move(Actor* thisx, Game_Play* game_play) {
    Tokyoso_Control* actor = (Tokyoso_Control*)thisx;
    RaceEvent* event = (RaceEvent*)mEv_get_save_area(0xA, 8);
    if (event->state == 3 && actor->action != 1) {
        func_80A77C70_jp(actor, 1);
    } else {
        actor->actionProc(actor, game_play);
    }
}

void func_80A777C0_jp(Tokyoso_Control* actor, Game_Play* play) {
    RaceEvent* event = (RaceEvent*)mEv_get_save_area(0xA, 8);
    if (!(event->flags & 0x800)) {
        func_80A77C70_jp(actor, 2);
        actor->timer = 300;
    }
}

void func_80A77814_jp(Tokyoso_Control* actor, Game_Play* play) {
    RaceEvent* event = (RaceEvent*)mEv_get_save_area(0xA, 8);
    if (!(event->flags & 0x1000)) {
        func_80A77C70_jp(actor, 8);
        event->flags |= 0x20;
        event->flags |= 0x800;
    }
}

void func_80A77878_jp(Tokyoso_Control* actor, Game_Play* play) {
    RaceEvent* event = (RaceEvent*)mEv_get_save_area(0xA, 8);
    if ((event->flags & 0x6000) == 0x6000) {
        if (actor->timer > 0) {
            actor->timer--;
        } else {
            func_80A77C70_jp(actor, 7);
            event->flags |= 0x40;
            event->flags |= 0x1000;
            event->flags &= ~0x400;
            event->flags &= ~0x6000;
        }
    }
}

/* Corresponding GameCube source name, original N64 linker symbol retained. */
#define aTKC_go func_80A7790C_jp
void aTKC_go(Tokyoso_Control* actor, Game_Play* play) {
    s32 i;
    RaceEvent* event = (RaceEvent*)mEv_get_save_area(0xA, 8);

    for (i = 0; i < 2; i++) {
        if (event->lap[i] & 1) {
            if (event->angle[i] < -4000) {
                event->lap[i]++;
            }
        } else {
            if (event->angle[i] > 4000) {
                event->lap[i]++;
            }
        }

        if (event->lap[i] > 8 && event->goal[i] == 0) {
            if (event->goal[(i + 1) & 1] == 0) {
                event->goal[i] = 1;
            } else {
                func_80A77C70_jp(actor, 6);
                event->goal[i] = 2;
                actor->timer = 300;
            }
        }
    }
}

void func_80A77A40_jp(Tokyoso_Control* actor, Game_Play* play) {
    RaceEvent* event = (RaceEvent*)mEv_get_save_area(0xA, 8);
    if (!(event->flags & 0x380)) {
        func_80A77C70_jp(actor, 5);
        event->flags |= 0x400;
        event->lap[0] = event->lap[1] = 0;
        event->goal[0] = event->goal[1] = 0;
        func_80A77C70_jp(actor, 5);
    }
}

void func_80A77AB8_jp(Tokyoso_Control* actor, Game_Play* play) {
    RaceEvent* event = (RaceEvent*)mEv_get_save_area(0xA, 8);
    if (!(event->flags & 0x380)) {
        if (actor->timer > 0) {
            actor->timer--;
        } else {
            func_80A77C70_jp(actor, 4);
            event->flags |= 0x380;
        }
    }
}

void func_80A77B34_jp(Tokyoso_Control* actor, Game_Play* play) {
    RaceEvent* event = (RaceEvent*)mEv_get_save_area(0xA, 8);
    if (!(event->flags & 0x60)) {
        if (actor->timer > 0) {
            actor->timer--;
        } else {
            actor->timer = 60;
            func_80A77C70_jp(actor, 3);
            event->flags |= 0x380;
        }
    }
}

void func_80A77BB8_jp(Tokyoso_Control* actor, Game_Play* play) {
    RaceEvent* event = (RaceEvent*)mEv_get_save_area(0xA, 8);
    if (event->state == 0) {
        event->state = 1;
        func_80A77C70_jp(actor, 2);
        actor->timer = 300;
    }
}

void func_80A77C10_jp(Tokyoso_Control* actor, Game_Play* play) {
    RaceEvent* event = (RaceEvent*)mEv_get_save_area(0xA, 8);
    if (func_8008E8E0_jp(event->center)) {
        event->state = 1;
        func_80A77C70_jp(actor, 2);
        actor->timer = 300;
    }
}

void func_80A77C70_jp(Tokyoso_Control* actor, s32 action) {
    extern Tokyoso_ControlActionFunc D_80A78B14_jp[];
    actor->action = action;
    actor->actionProc = D_80A78B14_jp[action];
}

s32 func_80A77C90_jp(Tokyoso_Npc1* actor, u8 prio, u8 action, u8 type, u16 obj, s16 x, s16 z) {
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

void func_80A77D2C_jp(Tokyoso_Npc1* actor, Game_Play* play) {
    func_80A77C90_jp(actor, 4, 0, 0, 0, 0, 0);
}

void func_80A77D64_jp(Tokyoso_Npc1* actor, Game_Play* play) {
    actor->actionIndex = 0;
    func_80A77D2C_jp(actor, play);
}

void func_80A77D84_jp(Tokyoso_Npc1* actor, Game_Play* play) {
    func_80A77C90_jp(actor, 4, 2, 3, 0, actor->targetX, actor->targetZ);
    actor->actor.colStatus.mass = 0xFA;
    actor->talkAnimation = 0x66;
    actor->talkAnimMode = 0;
}

void func_80A77DE0_jp(Tokyoso_Npc1* actor, Game_Play* play) {
    func_80A77C90_jp(actor, 4, 3, 3, 0, (s32)actor->actor.world.pos.x, (s32)(actor->actor.world.pos.z - 10.0f));
}

void func_80A77E40_jp(Tokyoso_Npc1* actor, Game_Play* play) {
    func_80A77C90_jp(actor, 4, 3, 3, 0, (s32)actor->actor.world.pos.x, (s32)(actor->actor.world.pos.z + 10.0f));
}

void func_80A77EA0_jp(Tokyoso_Npc1* actor, Game_Play* play) {
    func_80A77C90_jp(actor, 4, 3, 3, 0, (s32)(actor->actor.world.pos.x - 10.0f), (s32)actor->actor.world.pos.z);
}

void func_80A77F00_jp(Tokyoso_Npc1* actor, Game_Play* play) {
    func_80A77C90_jp(actor, 4, 3, 3, 0, actor->targetX, actor->targetZ);
    actor->demoFlags &= ~0x14;
}

void func_80A77F54_jp(Tokyoso_Npc1* actor, Game_Play* play) {
    func_80A783AC_jp(&actor->actor);
    func_80A77F00_jp(actor, play);
    actor->talkAnimation = 0x66;
    actor->talkAnimMode = 0;
}

void func_80A77F94_jp(Tokyoso_Npc1* actor, Game_Play* play) {
    RaceEvent* event = (RaceEvent*)mEv_get_save_area(0xA, 8);
    common_data.clip.unk_040->animation_init_proc(&actor->actor, 0x64, 0);
    event->flags &= ~(0x20 << ((actor->actor.fgName - 0xD02D) & 1));
    actor->timer = 110;
}

void func_80A78020_jp(Tokyoso_Npc1* actor, Game_Play* play) {
    func_80A77D64_jp(actor, play);
    common_data.clip.unk_040->animation_init_proc(&actor->actor, 0x65, 0);
    actor->talkAnimation = 0x65;
    actor->talkAnimMode = 2;
}

void func_80A78078_jp(Tokyoso_Npc1* actor, Game_Play* play) {
    common_data.clip.unk_040->animation_init_proc(&actor->actor, 0x67, 0);
    actor->frame.mode = 0;
    actor->maxSpeed = 0.0f;
    actor->deceleration = 0.2f;
    actor->turnStep = 0;
    actor->talkAnimation = 0x67;
    actor->talkAnimMode = 2;
}

void func_80A780E4_jp(Tokyoso_Npc1* actor, Game_Play* play) {
    common_data.clip.unk_040->animation_init_proc(&actor->actor, 0x68, 0);
    actor->frame.mode = 0;
    actor->deceleration = 0.6f;
    actor->talkAnimation = 0x68;
    actor->talkAnimMode = 2;
}

void func_80A78144_jp(Tokyoso_Npc1* actor, Game_Play* play) {
    actor->actor.colStatus.mass = 0xFE;
    func_80A77E40_jp(actor, play);
    actor->talkAnimation = 5;
    actor->talkAnimMode = 0;
}

void func_80A78178_jp(Tokyoso_Npc1* actor, Game_Play* play) {
    func_80A77D64_jp(actor, play);
    common_data.clip.unk_040->animation_init_proc(&actor->actor, 0x42, 0);
    actor->frame.mode = 1;
}

void func_80A781C4_jp(Tokyoso_Npc1* actor, Game_Play* play) {
    func_80A77D64_jp(actor, play);
    common_data.clip.unk_040->animation_init_proc(&actor->actor, 0x69, 0);
    actor->frame.mode = 1;
}

void func_80A78210_jp(Tokyoso_Npc1* actor, Game_Play* play) {
    func_80A77D2C_jp(actor, play);
    actor->demoFlags |= 0x14;
}

void func_80A7823C_jp(Tokyoso_Npc1* actor, Game_Play* play) {
    func_80A77D64_jp(actor, play);
    common_data.clip.unk_040->animation_init_proc(&actor->actor, 0x43, 0);
    actor->frame.mode = 1;
    actor->demoFlags |= 0x14;
}

void func_80A78290_jp(Tokyoso_Npc1* actor, Game_Play* play) {
    actor->actionIndex = 2;
    func_80A77D2C_jp(actor, play);
    actor->demoFlags |= 0x14;
}

void func_80A782C4_jp(Tokyoso_Npc1* actor, Game_Play* play) {
    func_80A77C90_jp(actor, 4, 1, 3, 0, actor->targetX, actor->targetZ);
}

void func_80A78304_jp(Actor* thisx, Game_Play* play) {
    Tokyoso_Npc1* actor = (Tokyoso_Npc1*)thisx;
    RaceEvent* event = (RaceEvent*)mEv_get_save_area(0xA, 8);

    func_80A77EA0_jp(actor, play);
    event->flags &= ~(0x800 << ((thisx->fgName - 0xD02D) & 1));
}

void func_80A78374_jp(Actor* thisx, Game_Play* play, u8 type) {
    extern void (*D_80A78B38_jp[])(Actor*, Game_Play*, u8);
    D_80A78B38_jp[type](thisx, play, type);
}

void aTKC_clip_next_run(Actor* thisx) {
    Tokyoso_Npc1* actor = (Tokyoso_Npc1*)thisx;
    s16 angle = aTKC_clip_get_angle(thisx);
    f32 radius;
    s32 idx = (thisx->fgName - 0xD02D) & 1;
    RaceEvent* event = (RaceEvent*)mEv_get_save_area(0xA, 8);
    extern f32 fqrand(void);

    angle += (s16)(fqrand() * 4000.0f + 4000.0f);
    radius = (160.0f + fqrand() * 20.0f) - idx * 35.0f;
    actor->runSpeed = (4.0f + radius * (1.0f / 90.0f)) - idx * 0.5f;
    if (aTKC_clip_top_check(thisx)) {
        actor->runSpeed -= 1.0f;
    }
    actor->targetX = event->center[0] + radius * cos_s(angle);
    actor->targetZ = event->center[1] - radius * sin_s(angle);
    event->nextAngle[idx] = angle;
    actor->deceleration = 0.6f;
    if (event->lap[idx] == 8 && event->nextAngle[idx] > 0) {
        actor->targetX = (event->center[0] + 220.0f) - idx * 60.0f + (fqrand() * 10.0f - 5.0f);
        actor->targetZ = (event->center[1] - 130.0f) + idx * 60.0f + (fqrand() * 10.0f - 5.0f);
    }
    actor->runTimer = 150;
}

s16 aTKC_clip_get_angle(Actor* thisx) {
    f32 dx;
    f32 dz;
    s16 angle;
    RaceEvent* event = (RaceEvent*)mEv_get_save_area(0xA, 8);

    dx = (event->center[0] + 20) - thisx->world.pos.x;
    dz = event->center[1] - thisx->world.pos.z;
    angle = atans_table(dz, dx);

    return 0x4000 + angle;
}

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/actors/ovl_Tokyoso_Control/ac_tokyoso_control/func_80A78698_jp.s")

s16 aTKC_clip_run_check(Actor* thisx) {
    s32 idx = (thisx->fgName - 0xD02D) & 1;
    s16 angle;
    RaceEvent* event = (RaceEvent*)mEv_get_save_area(0xA, 8);
    Tokyoso_Npc1* actor = (Tokyoso_Npc1*)thisx;

    if (actor->runTimer > 0) {
        actor->runTimer--;
        if (actor->runTimer == 0) {
            return TRUE;
        }
    }

    if (event->lap[idx] == 8 && event->nextAngle[idx] > 0) {
        return FALSE;
    }

    angle = event->angle[idx] - event->nextAngle[idx];

    if (angle > -1000 && angle < 0x1000) {
        return TRUE;
    }

    return FALSE;
}

s16 aTKC_clip_top_check(Actor* thisx) {
    s32 idx = (thisx->fgName - 0xD02D) & 1;
    RaceEvent* event = (RaceEvent*)mEv_get_save_area(0xA, 8);
    s32 other;
    s16 angle;

    if (!(event->flags & 0x400)) {
        return FALSE;
    }

    other = (idx + 1) & 1;
    angle = event->angle[idx] - event->angle[other];

    if (event->lap[idx] > event->lap[other] ||
        (event->lap[idx] == event->lap[other] && angle > 0)) {
        return TRUE;
    }

    return FALSE;
}

s16 func_80A788B4_jp(Actor* thisx) {
    s32 index = (thisx->fgName - 0xD02D) & 1;
    RaceEvent* event = (RaceEvent*)mEv_get_save_area(0xA, 8);
    if (!(event->flags & 0x400)) {
        return FALSE;
    }
    if (event->goal[index] == 0) {
        return FALSE;
    }
    return event->goal[index];
}

void func_80A7892C_jp(Actor* thisx, s32 idx) {
    Tokyoso_Npc1* actor = (Tokyoso_Npc1*)thisx;
    RaceEvent* event = (RaceEvent*)mEv_get_save_area(0xA, 8);

    actor->targetX = D_80A78B8C_jp[idx] + event->center[0];
    actor->targetZ = D_80A78B94_jp[idx] + event->center[1];
}

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/actors/ovl_Tokyoso_Control/ac_tokyoso_control/func_80A78990_jp.s")

void func_80A78A68_jp(Actor* thisx) {
    typedef struct { s32 message; u8 turn, camera; } TalkData;
    extern TalkData D_80A78BA8_jp[];
    extern f32 fqrand(void);
    Tokyoso_Npc1* actor = (Tokyoso_Npc1*)thisx;
    TalkData* data = &D_80A78BA8_jp[actor->talkIndex];
    mDemo_Set_msg_num(actor->baseMsg + (s32)(fqrand() * 2.0f) + data->message);
    mDemo_Set_talk_turn(data->turn);
    mDemo_Set_camera(data->camera);
}
