#include "ac_npc_station_master.h"
#include "m_lib.h"
#include "m_actor_dlftbls.h"
#include "m_object.h"
#include "m_common_data.h"
#include "m_demo.h"
#include "m_event.h"
#include "m_bgm.h"
#include "m_player_lib.h"
#include "overlays/gamestates/ovl_play/m_play.h"

void aSTM_actor_ct(Actor* thisx, Game_Play* game_play);
void aSTM_actor_dt(Actor* thisx, Game_Play* game_play);
void aSTM_actor_init(Actor* thisx, Game_Play* game_play);
void aSTM_actor_save(Actor* thisx, Game_Play* game_play);

#if 0
ActorProfile Npc_Station_Master_Profile = {
    /* */ ACTOR_NPC_STATION_MASTER,
    /* */ ACTOR_PART_NPC,
    /* */ 0,
    /* */ 0xD00E,
    /* */ GAMEPLAY_KEEP,
    /* */ sizeof(Npc_Station_Master),
    /* */ aSTM_actor_ct,
    /* */ aSTM_actor_dt,
    /* */ aSTM_actor_init,
    /* */ (void*)none_proc1,
    /* */ aSTM_actor_save,
};
#endif

void aSTM_actor_ct(Actor* thisx, Game_Play* game_play) {
    extern struct struct_809AEFA4 D_809D54A4_jp;
    extern void func_809D5418_jp(Npc_Station_Master*, Game_Play*, s32);
    Npc_Station_Master* actor = (Npc_Station_Master*)thisx;
    if (common_data.clip.unk_040->unk_BC(thisx, game_play) == TRUE) {
        actor->scheduleProc = func_809D5418_jp;
        common_data.clip.unk_040->unk_C0(thisx, game_play, &D_809D54A4_jp);
        actor->sound = 0;
        actor->happeningSound = 0;
        actor->melodySave = 0;
        actor->unk_8AC = -1;
    }
}

void aSTM_actor_save(Actor* thisx, Game_Play* game_play UNUSED) {
    mNpc_RenewalSetNpc(thisx);
}

extern void func_809D4738_jp(Npc_Station_Master*, Game_Play*);
extern void func_809D52B0_jp(Npc_Station_Master*, Game_Play*, u8);
#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/actors/ovl_Npc_Station_Master/ac_npc_station_master/aSTM_actor_dt.s")

void aSTM_actor_init(Actor* thisx, Game_Play* game_play) {
    common_data.clip.unk_040->unk_CC(thisx, game_play);
}

// clang-format off
s32 func_809D4320_jp(Npc_Station_Master* actor, u8 priority, u8 action, u8 type, u16 obj, s16 x, s16 z) {
    s32 result = FALSE;
    if (priority >= actor->requestPriority) {
        u16 args[6];
        bzero(args, sizeof(args));
        args[0] = obj;
        args[2] = x;
        args[3] = z;
        actor->requestPriority = priority;
        actor->requestAction = action;
        actor->requestType = type;
        mem_copy((u8*)actor->requestArgs, (u8*)args, sizeof(args));
        result = TRUE;
    }
    return result;
}

void func_809D43BC_jp(Actor* thisx, Game_Play* game_play) {
    common_data.clip.unk_040->unk_D0(thisx, game_play);
}

void func_809D43E8_jp(void) {
    u8* data = &common_data.unk_10000;
    data[0xA40] = 0;
    data[0xA41] = 0;
}

typedef struct StationTalkData {
    s32 message;
    u8 action;
    u8 camera;
    u8 unk_06[2];
} StationTalkData;

/* Same native clip layout as ac_station.c. */
typedef struct StationClip {
    s32 (*changeTalkProc)(Npc_Station_Master*, s32);
} StationClip;

void func_809D4400_jp(Actor* actorx) {
    extern StationTalkData D_809D54C0_jp[];
    Npc_Station_Master* actor = (Npc_Station_Master*)actorx;
    StationTalkData* data = &D_809D54C0_jp[actor->talkIndex];

    if (common_data.clip.stationClip != NULL) {
        common_data.clip.stationClip->changeTalkProc(actor, data->action);
    } else {
        /* Native table stores none_proc1; caller ignores its s32 return. */
        actor->talkProc = (Npc_Station_MasterActionFunc)none_proc1;
    }

    mDemo_Set_msg_num(data->message);
    mDemo_Set_talk_turn(TRUE);
    mDemo_Set_camera(data->camera);
    mDemo_Set_talk_return_demo_wait(TRUE);

    if (actor->talkIndex == 2) {
        if (actor->melody != 0) {
            actor->melodySave = actor->melody;
        }
        actor->melody = 0;
    }
}


void func_809D44BC_jp(Actor* thisx, Game_Play* game_play UNUSED) {
    extern void func_809D4400_jp(Actor*);
    mDemo_Request(8, thisx, func_809D4400_jp);
}

void func_809D44F0_jp(Actor* actorx) {
    extern StationTalkData D_809D54D8_jp[];
    Npc_Station_Master* actor = (Npc_Station_Master*)actorx;
    StationTalkData* data = &D_809D54D8_jp[actor->talkIndex];

    if (common_data.clip.stationClip != NULL) {
        common_data.clip.stationClip->changeTalkProc(actor, data->action);
    } else {
        /* Native table stores none_proc1; caller ignores its s32 return. */
        actor->talkProc = (Npc_Station_MasterActionFunc)none_proc1;
    }

    mDemo_Set_msg_num(data->message);
    mDemo_Set_talk_turn(TRUE);
    mDemo_Set_camera(data->camera);
}


void func_809D4570_jp(Actor* thisx, Game_Play* game_play UNUSED) {
    extern void func_809D44F0_jp(Actor*);
    mDemo_Request(7, thisx, func_809D44F0_jp);
}

s32 func_809D45A4_jp(Actor* thisx, Game_Play* game_play UNUSED) {
    Npc_Station_Master* actor = (Npc_Station_Master*)thisx;
    actor->talkRequest = (ActorFunc)none_proc1;
    mDemo_Set_ListenAble();
    mDemo_Start(thisx);
    if (actor->talkProcIndex == 1 && !mEv_CheckFirstJob()) {
        actor->happeningSound = mBGMPsComp_execute_bgm_num_get();
    }
    return TRUE;
}

/* GameCube aSTM_talk_end_chk. */
s32 func_809D4618_jp(Actor* thisx, Game_Play* game_play) {
    Npc_Station_Master* actor = (Npc_Station_Master*)thisx;
    Game_Play* play = game_play;
    s32 ret = FALSE;

    actor->talkProc(actor, play);
    if (!mDemo_Check(8, thisx) && !mDemo_Check(7, thisx)) {
        switch (actor->nextThink) {
            case 8:
            case 9:
                func_809D43E8_jp();
                break;
        }
        func_809D52B0_jp(actor, play, actor->nextThink);
        if (actor->melodySave != 0) {
            actor->melody = actor->melodySave;
            actor->melodySave = 0;
        }
        ret = TRUE;
    }
    return ret;
}


void func_809D46CC_jp(Npc_Station_Master* actor, u8 sound) {
    if (actor->sound != sound) {
        mBGMPsComp_make_ps_demo(sound, 0x168);
        if (actor->sound == 1) {
            mBGMPsComp_delete_ps_quiet();
        }
        actor->sound = sound;
    }
}

/* GameCube aSTM_look_player. */
void func_809D4738_jp(Npc_Station_Master* actor, Game_Play* play) {
    if (actor->actionStep == 0xFF) {
        s16 diff = actor->actor.yawTowardsPlayer -
                   actor->actor.shape.rot.y;
        u8 action = 4;

        if ((diff >= 0 ? diff : -diff) < 0x3000) {
            action = 0;
        } else {
            actor->demoFlags |= 0x800;
        }

        func_809D4320_jp(actor, 4, action, 2, 1, 0, 0);
    }
}


#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/actors/ovl_Npc_Station_Master/ac_npc_station_master/func_809D47C4_jp.s")

f32 func_809D4878_jp(Npc_Station_Master* actor) {
    if (actor->actor.yawTowardsPlayer < 0) {
        return 1.0f;
    }
    return -1.0f;
}

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/actors/ovl_Npc_Station_Master/ac_npc_station_master/func_809D48A8_jp.s")

void func_809D49D8_jp(Npc_Station_Master* actor, Game_Play* game_play) {
    extern void func_809D52B0_jp(Npc_Station_Master*, Game_Play*, u8);
    func_809D52B0_jp(actor, game_play, actor->nextThink);
}

void func_809D49F8_jp(Npc_Station_Master* actor, Game_Play* game_play) {
    extern void func_809D52B0_jp(Npc_Station_Master*, Game_Play*, u8);
    func_809D52B0_jp(actor, game_play, actor->thinkIndex + 1);
}

void func_809D4A20_jp(Npc_Station_Master* actor, Game_Play* game_play) {
    extern void func_809D52B0_jp(Npc_Station_Master*, Game_Play*, u8);
    u8 think = 9;
    mEv_UnSetGateway();
    if (mEv_CheckFirstIntro() == TRUE) {
        think = 4;
    } else if (common_data.playerNumber < 4) {
        think = 8;
    }
    actor->demoFlags = 0;
    *((u8*)game_play + 0x1D9E) = 0;
    func_809D52B0_jp(actor, game_play, think);
}

void func_809D4A94_jp(Npc_Station_Master* actor, Game_Play* game_play) {
    extern void func_809D52B0_jp(Npc_Station_Master*, Game_Play*, u8);
    Actor* train = Actor_info_fgName_search(&game_play->actorInfo, 0x580B, 0);
    if (actor->timer > 0) {
        actor->timer--;
    } else if (train == NULL || *(s32*)((u8*)train + 0x2B4) >= 6) {
        actor->train = NULL;
        func_809D52B0_jp(actor, game_play, 11);
    } else {
        actor->train = train;
        common_data.train_coming_flag = 2;
        func_809D52B0_jp(actor, game_play, 12);
        func_809D46CC_jp(actor, 0x3F);
    }
}

void func_809D4B44_jp(Npc_Station_Master* actor, Game_Play* game_play) {
    extern void func_809D52B0_jp(Npc_Station_Master*, Game_Play*, u8);
    Actor* train = Actor_info_fgName_search(&game_play->actorInfo, 0x580B, 0);
    if (train != NULL && *(s32*)((u8*)train + 0x2B4) < 6) {
        actor->train = train;
        func_809D52B0_jp(actor, game_play, 12);
    }
    if ((u8)common_data.unk_10A79[4] == 1) {
        func_809D46CC_jp(actor, 0x3F);
    }
}

void func_809D4BC4_jp(Npc_Station_Master* actor, Game_Play* game_play) {
    extern void func_809D52B0_jp(Npc_Station_Master*, Game_Play*, u8);
    extern void func_809D46CC_jp(Npc_Station_Master*, u8);
    if (actor->train != NULL && *(s32*)((u8*)actor->train + 0x2B4) == 5) {
        func_809D52B0_jp(actor, game_play, 14);
    }
    if ((u8)common_data.unk_10A79[4] == 1) {
        func_809D46CC_jp(actor, 0x3F);
    }
}

void func_809D4C24_jp(Npc_Station_Master* actor, Game_Play* game_play) {
    extern void func_809D52B0_jp(Npc_Station_Master*, Game_Play*, u8);
    func_809D52B0_jp(actor, game_play, 14);
}

/* GameCube aSTM_move; preserve native N64 constants and flow. */
void func_809D4C44_jp(Npc_Station_Master* actor, Game_Play* game_play) {
    if ((mPlib_get_player_actor_main_index(game_play) == 0x4A) == FALSE) {
        func_800B2C80_jp(
            game_play,
            actor->actor.home.pos.x + 40.0f,
            actor->train->world.pos.z + 80.0f,
            2.0f,
            0);
    } else {
        func_809D52B0_jp(actor, game_play, 16);
    }
}

/* GameCube aSTM_in_train; preserve native N64 constants and flow. */
void func_809D4CD4_jp(Npc_Station_Master* actor, Game_Play* game_play) {
    extern s32 func_800B2CD8_jp(Game_Play*, const xyz_t*);
    xyz_t pos;

    func_809D4738_jp(actor, game_play);

    if ((mPlib_get_player_actor_main_index(game_play) == 0x4B) == FALSE) {
        pos.x = actor->actor.home.pos.x + 40.0f;
        pos.y = actor->train->world.pos.y + 20.0f;
        pos.z = actor->train->world.pos.z + 80.0f;

        func_800B2CD8_jp(game_play, &pos);
    } else {
        func_809D52B0_jp(actor, game_play, 19);
    }
}

void func_809D4D84_jp(Npc_Station_Master* actor, Game_Play* game_play) {
    func_809D4738_jp(actor, game_play);

    if ((mPlib_get_player_actor_main_index(game_play) == 0x4B) == FALSE) {
        func_809D52B0_jp(actor, game_play, 20);
    }
}

void func_809D4DD4_jp(Npc_Station_Master* actor, Game_Play* game_play) {
    extern void func_809D52B0_jp(Npc_Station_Master*, Game_Play*, u8);
    extern void func_809D4738_jp(Npc_Station_Master*, Game_Play*);
    f32 distance = 315.5f - (actor->actor.world.pos.x - actor->actor.home.pos.x);
    func_809D4738_jp(actor, game_play);
    if (distance < actor->actor.xzDistToPlayer) {
        func_809D52B0_jp(actor, game_play, 21);
    }
}

void func_809D4E40_jp(Npc_Station_Master* actor, Game_Play* game_play) {
    extern Npc_Station_MasterActionFunc D_809D54F8_jp[];
    if (actor->actionStep == 0xFF || actor->thinkIndex == 20) {
        D_809D54F8_jp[actor->thinkProcIndex](actor, game_play);
    }
}

#define aSTM_think_init_proc func_809D4E94_jp
extern void func_809D52B0_jp(
    Npc_Station_Master*,
    Game_Play*,
    u8
);
void aSTM_think_init_proc(
    Npc_Station_Master* actor,
    Game_Play* play
) {
    u8 think;

    if (mEv_CheckFirstIntro() == TRUE ||
        Actor_info_name_search(
            &play->actorInfo, 0x17, 7
        ) != NULL) {
        actor->actor.shape.rot.y -= 0x4000;
        actor->actor.world.rot.y -= 0x4000;
        think = 0;
    } else if (mEv_CheckFirstJob() == TRUE) {
        think = 5;
    } else {
        if (mEv_CheckTitleDemo() <= 0) {
            actor->actor.world.pos.x += 40.0f;
        }

        if (common_data.playerNumber < 4) {
            think = 8;
        } else {
            think = 9;
        }
    }

    actor->actor.colStatus.mass = 0xFF;
    actor->unk_7E4[0x19] = 0;

    func_809D52B0_jp(actor, play, think);
}

void func_809D4F7C_jp(Npc_Station_Master* actor, Game_Play* game_play UNUSED) {
    extern s32 func_809D4320_jp(Npc_Station_Master*, u8, u8, u8, u16, s16, s16);
    actor->demoFlags |= 0x800;
    func_809D4320_jp(actor, 4, 4, 2, 1, 0, 0);
}

extern xyz_t D_809D5534_jp;

void func_809D4FC4_jp(Npc_Station_Master* actor, Game_Play* play) {
    func_809D4F7C_jp(actor, play);
    func_80073C38_jp(D_809D5534_jp, mCoBG_ATTRIBUTE_BRIDGE_N);
}

void func_809D5010_jp(Npc_Station_Master* actor, Game_Play* game_play UNUSED) {
    extern s32 func_809D4320_jp(Npc_Station_Master*, u8, u8, u8, u16, s16, s16);
    actor->demoFlags |= 0x800;
    func_809D4320_jp(actor, 4, 4, 3, 0, actor->actor.world.pos.x + 40.0f, actor->actor.world.pos.z);
}

void func_809D507C_jp(Npc_Station_Master* actor, Game_Play* game_play UNUSED) {
    extern s32 func_809D4320_jp(Npc_Station_Master*, u8, u8, u8, u16, s16, s16);
    actor->demoFlags = 0x28;
    func_809D4320_jp(actor, 4, 1, 3, 0, actor->actor.world.pos.x + 40.0f, actor->actor.world.pos.z);
    actor->demoFlags &= ~0x800;
}

void func_809D50F8_jp(Npc_Station_Master* actor, Game_Play* game_play) {
    actor->timer = 60;
    *((u8*)game_play + 0x1D9E) = 1;
}

void func_809D5110_jp(Npc_Station_Master* actor UNUSED, Game_Play* game_play) {
    *((u8*)game_play + 0x1D9E) = 1;
    common_data.train_coming_flag = 2;
}

/* GameCube aSTM_move_turn_init; preserve native N64 constants and flow. */
void func_809D5130_jp(Npc_Station_Master* actor, Game_Play* game_play) {
    game_play->submenu.unk_E2 = 1;

    actor->moveOffset = func_809D4878_jp(actor) * 40.0f;

    actor->avoidX =
        actor->actor.home.pos.x + 40.0f + actor->moveOffset;
    actor->avoidZ =
        actor->train->world.pos.z + 80.0f;

    func_809D4320_jp(actor, 4, 4, 3, 0,
                     actor->avoidX, actor->avoidZ);
}

void func_809D51C4_jp(Npc_Station_Master* actor, Game_Play* game_play UNUSED) {
    extern s32 func_809D4320_jp(Npc_Station_Master*, u8, u8, u8, u16, s16, s16);
    func_809D4320_jp(actor, 4, 1, 3, 0, actor->avoidX, actor->avoidZ);
    actor->demoFlags &= ~0x800;
}

void func_809D522C_jp(Npc_Station_Master* actor, Game_Play* game_play) {
    Actor* train = actor->train;
    *(s32*)((u8*)train + 0x2BC) = 1;
    common_data.unk_10A40[0] = 0;
    func_809D4F7C_jp(actor, game_play);
    actor->actor.flags |= 0x10;
}

void func_809D526C_jp(Npc_Station_Master* actor UNUSED, Game_Play* game_play) {
    mBGMPsComp_make_ps_wipe(0x328A);
    game_play->unk_1EE0 = 5;
    game_play->unk_1EE1 = 5;
    mPlib_request_main_invade_type1(game_play);
    mBGMPsComp_scene_mode(11);
}

void func_809D52B0_jp(Npc_Station_Master* actor, Game_Play* game_play, u8 index) {
    typedef struct {
        u8 thinkProc;
        u8 initProc;
        u8 talkProc;
        u8 talkIndex;
        u8 nextThink;
    } ThinkData;
    extern ThinkData D_809D5540_jp[];
    extern ActorFunc D_809D55E0_jp[];
    extern Npc_Station_MasterActionFunc D_809D55B0_jp[];
    ThinkData* data = &D_809D5540_jp[index];
    actor->thinkIndex = index;
    actor->thinkProcIndex = data->thinkProc;
    actor->talkProcIndex = data->talkProc;
    actor->talkRequest = D_809D55E0_jp[data->talkProc];
    actor->talkIndex = data->talkIndex;
    actor->nextThink = data->nextThink;
    D_809D55B0_jp[data->initProc](actor, game_play);
}

void func_809D533C_jp(Npc_Station_Master* actor, Game_Play* game_play, s32 type) {
    extern void (*D_809D55EC_jp[])(Npc_Station_Master*, Game_Play*, s32);
    D_809D55EC_jp[type](actor, game_play, type);
}

void func_809D536C_jp(Npc_Station_Master* actor, Game_Play* game_play) {
    extern void func_809D533C_jp(Npc_Station_Master*, Game_Play*, s32);
    actor->thinkProc = func_809D533C_jp;
    common_data.clip.unk_040->unk_110(&actor->actor, game_play, 8, 0);
}

void func_809D53AC_jp(Npc_Station_Master* actor, Game_Play* game_play) {
    if (!common_data.clip.unk_040->unk_110(&actor->actor, game_play, -1, 1)) {
        common_data.clip.unk_040->unk_110(&actor->actor, game_play, -1, 2);
    }
}

void func_809D5418_jp(Npc_Station_Master* actor, Game_Play* game_play, s32 type) {
    extern void (*D_809D55F4_jp[])(Npc_Station_Master*, Game_Play*, s32);
    D_809D55F4_jp[type](actor, game_play, type);
}

void func_809D5448_jp(Actor* thisx, Game_Play* game_play) {
    common_data.clip.unk_040->unk_E4(thisx, game_play);
}
// clang-format on
