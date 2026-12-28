#include "m_field_info.h"
#include "unknown_structs.h"
#include "libc/stddef.h"
#include "ac_npc_rcn_guide.h"

typedef char Npc_Rcn_GuideRequestOffsetCheck[(offsetof(Npc_Rcn_Guide, requestArgs) == 0x7D8) ? 1 : -1];
typedef char Npc_Rcn_GuideRequestPriorityCheck[(offsetof(Npc_Rcn_Guide, requestPriority) == 0x7D4) ? 1 : -1];
typedef char Npc_Rcn_GuideMorphCheck[(offsetof(Npc_Rcn_Guide, mainMorphCounter) == 0x1B8) ? 1 : -1];
typedef char Npc_Rcn_GuideSpecialScheduleCheck[(offsetof(Npc_Rcn_Guide, specialScheduleProc) == 0x7C0) ? 1 : -1];
typedef char Npc_Rcn_GuideCollisionKindCheck[(offsetof(Npc_Rcn_Guide, collisionCheckKind) == 0x911) ? 1 : -1];
typedef char Npc_Rcn_GuideMelodyCheck[(offsetof(Npc_Rcn_Guide, melodyInst) == 0x930) ? 1 : -1];
typedef char Npc_Rcn_GuideSizeCheck[(sizeof(Npc_Rcn_Guide) == 0x958) ? 1 : -1];
#include "m_lib.h"
#include "m_actor_dlftbls.h"
#include "m_object.h"
#include "m_common_data.h"
#include "m_demo.h"
#include "m_msg_main.h"
#include "m_bgm.h"
#include "6B3DC0.h"
#include "sys_math_atan.h"
#include "overlays/gamestates/ovl_play/m_play.h"

void aNRG_actor_ct(Actor* thisx, Game_Play* game_play);
void aNRG_actor_dt(Actor* thisx, Game_Play* game_play);
void aNRG_actor_init(Actor* thisx, Game_Play* game_play);
void aNRG_actor_save(Actor* thisx, Game_Play* game_play);

#include "m_player_lib.h"
#include "overlays/actors/player_actor/m_player.h"
#include "overlays/actors/ovl_Intro_Demo/ac_intro_demo.h"

extern s32 func_800B5FD0_jp(Game_Play*);
extern s32 func_800B2C3C_jp(Game_Play*, s32, void*);

extern s16 D_809C7CB4_jp[4];
extern s16 D_809C7CBC_jp[4];

void func_809C7A54_jp(Npc_Rcn_Guide*, Game_Play*, s32);
// Established sibling names retain native linker symbols.
#define aNRG_decide_house_wait func_809C746C_jp
#define aNRG_exit func_809C7570_jp
#define aNRG_restart_wait func_809C76BC_jp
#define aNRG_approach_init func_809C77C8_jp
#define aNRG_take_with func_809C73D4_jp

#if 0
ActorProfile Npc_Rcn_Guide_Profile = {
    /* */ ACTOR_NPC_RCN_GUIDE,
    /* */ ACTOR_PART_NPC,
    /* */ ACTOR_FLAG_10 | ACTOR_FLAG_20000000,
    /* */ 0xD014,
    /* */ GAMEPLAY_KEEP,
    /* */ sizeof(Npc_Rcn_Guide),
    /* */ aNRG_actor_ct,
    /* */ aNRG_actor_dt,
    /* */ aNRG_actor_init,
    /* */ (void*)none_proc1,
    /* */ aNRG_actor_save,
};
#endif

extern struct_809AEFA4 D_809C7C14_jp;
void func_809C7B88_jp(Npc_Rcn_Guide*, Game_Play*, s32);

void aNRG_actor_ct(Actor* thisx, Game_Play* game_play) {
    Npc_Rcn_Guide* guide = (Npc_Rcn_Guide*)thisx;
    Player* player;
    s16 angleY;

    if (common_data.clip.unk_040->unk_BC(thisx, game_play) == TRUE) {
        guide->specialScheduleProc = func_809C7B88_jp;
        common_data.clip.unk_040->unk_C0(
            thisx, game_play, &D_809C7C14_jp);

        guide->collisionCheckKind = 2;
        guide->unk_94E[0] = guide->melodyInst;

        mFI_BlockKind2BkNum(&guide->blockX, &guide->blockZ, 2);

        guide->mainMorphCounter = 0.0f;
        thisx->colStatus.mass = 255;

        player = get_player_actor_withoutCheck(game_play);
        if (player != NULL) {
            angleY = search_position_angleY(
                &thisx->world.pos, &((Actor*)player)->world.pos);
        } else {
            angleY = 0;
        }

        thisx->shape.rot.y = angleY;
        thisx->world.rot.y = angleY;
    }
}

void aNRG_actor_save(Actor* thisx, Game_Play* game_play) {
    common_data.clip.unk_040->unk_C8(thisx, game_play);
}

void aNRG_actor_dt(Actor* thisx, Game_Play* game_play) {
    Npc_Rcn_Guide* guide = (Npc_Rcn_Guide*)thisx;
    if (guide->thinkState == 16) {
        mBGMPsComp_delete_ps_demo(0x30, 0x168);
    }
    common_data.clip.unk_040->unk_C4(&guide->actor, game_play);
}

void aNRG_actor_init(Actor* thisx, Game_Play* game_play) {
    common_data.clip.unk_040->unk_CC(thisx, game_play);
}

s32 func_809C6D10_jp(Npc_Rcn_Guide* actor, u8 prio, u8 action, u8 type, u16 obj, s16 x, s16 z) {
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

extern s32 func_80094C10_jp(s32);
void func_809C6DAC_jp(s32 house) {
    s32 player;
    MessageWindow* msg = mMsg_Get_base_window_p();
    player = func_80094C10_jp(house);
    mMsg_Set_free_str(msg, 0, common_data.save.saveFilePrivateInfo[player].playerId.playerName, PLAYER_NAME_LEN);
}

void func_809C6E18_jp(Npc_Rcn_Guide* guide) {
    char str;
    mFont_UnintToString(&str, guide->blockZ, 1, 1, 0);
    mMsg_Set_free_str(mMsg_Get_base_window_p(), 1, &str, 1);
    mFont_UnintToString(&str, guide->blockX, 1, 1, 0);
    mMsg_Set_free_str(mMsg_Get_base_window_p(), 2, &str, 1);
}

void func_809C6EA4_jp(Actor* thisx, Game_Play* game_play) {
    common_data.clip.unk_040->unk_D0(thisx, game_play);
}

void func_809C6ED0_jp(Npc_Rcn_Guide* guide, Game_Play* game_play UNUSED) {
    extern void func_8009D4F0_jp(MessageWindow*);
    extern void func_809C70F4_jp(Npc_Rcn_Guide*, s32);
    if (mDemo_Get_OrderValue(4, 9)) {
        mDemo_Set_OrderValue(4, 9, 0);
        func_8009D4F0_jp(mMsg_Get_base_window_p());
        func_809C70F4_jp(guide, 1);
    }
}

void func_809C6F2C_jp(Npc_Rcn_Guide* guide, Game_Play* game_play) {
    extern s32 func_8009D274_jp(MessageWindow*);
    extern void func_8009E9E8_jp(MessageWindow*);
    extern void func_809C70F4_jp(Npc_Rcn_Guide*, s32);
    if (func_8009D274_jp(mMsg_Get_base_window_p()) == 1) {
        s32 index = mPr_GetPossessionItemIdxWithCond(common_data.privateInfo, 0x2100, 2);
        mSM_open_submenu(&game_play->submenu, 1, 4, index);
        func_8009E9E8_jp(mMsg_Get_base_window_p());
        func_809C70F4_jp(guide, 2);
    }
}

void func_809C6FAC_jp(Npc_Rcn_Guide* guide, Game_Play* play) {
    extern void func_8009D620_jp(MessageWindow*);
    extern void func_8009E658_jp(MessageWindow*, s32);
    extern void func_8009E9C0_jp(MessageWindow*);
    extern void func_8009E9F8_jp(MessageWindow*);
    extern void func_809C70F4_jp(Npc_Rcn_Guide*, s32);
    Submenu* submenu = &play->submenu;
    if (submenu->unk_DC == 0) {
        u16 item = submenu->unk_E0;
        if (item == 0) {
            MessageWindow* msg = mMsg_Get_base_window_p();
            func_8009D620_jp(msg);
            func_8009E658_jp(msg, 0x7EB);
            func_8009E9C0_jp(msg);
            func_8009E9F8_jp(msg);
            func_809C70F4_jp(guide, 0);
        } else {
            func_809C70F4_jp(guide, 3);
        }
    }
}

void func_809C7030_jp(Npc_Rcn_Guide* guide, Game_Play* game_play UNUSED) {
    extern void func_809C70F4_jp(Npc_Rcn_Guide*, s32);
    if ((*(u8**)((u8*)&common_data + 0x10094))[0xC] == 2) {
        mDemo_Set_OrderValue(4, 1, 3);
        func_809C70F4_jp(guide, 4);
    }
}

void func_809C7084_jp(Npc_Rcn_Guide* guide, Game_Play* game_play UNUSED) {
    extern void func_809C6E18_jp(Npc_Rcn_Guide*);
    extern void func_8009D620_jp(MessageWindow*);
    extern void func_8009E9C0_jp(MessageWindow*);
    extern void func_809C70F4_jp(Npc_Rcn_Guide*, s32);
    if ((*(s32**)((u8*)&common_data + 0x10094))[4] == 0) {
        MessageWindow* msg = mMsg_Get_base_window_p();
        func_809C6E18_jp(guide);
        guide->nextThinkState = 14;
        func_8009D620_jp(msg);
        func_8009E9C0_jp(msg);
        func_809C70F4_jp(guide, 5);
    }
}

void func_809C70F4_jp(Npc_Rcn_Guide* guide, s32 action) {
    extern Npc_Rcn_GuideActionFunc D_809C7C30_jp[];
    guide->talkProc = D_809C7C30_jp[action];
}

typedef struct GuideDemoConfig {
    s32 message;
    u8 talkTurn;
    u8 camera;
    u8 useState;
    u8 unk_07;
    Npc_Rcn_GuideActionFunc proc;
} GuideDemoConfig;
/* GameCube aNRG_set_force_talk_info; native demo table. */
void func_809C7110_jp(Actor* thisx) {
    extern GuideDemoConfig D_809C7C48_jp[];
    Npc_Rcn_Guide* guide = (Npc_Rcn_Guide*)thisx;
    s32 index = guide->demoState;
    GuideDemoConfig* config = &D_809C7C48_jp[index];
    mDemo_Set_msg_num(config->message);
    mDemo_Set_talk_turn(config->talkTurn);
    mDemo_Set_camera(config->camera);
    guide->unk_94C = 0;
    guide->talkProc = config->proc;
    if (config->useState == 1) {
        *(s32*)((u8*)guide + 0x930) = guide->unk_94E[0];
    } else {
        *(s32*)((u8*)guide + 0x930) = 0;
    }
    if (config == D_809C7C48_jp) {
        mBGMPsComp_make_ps_quiet(0);
    }
}

void func_809C71B4_jp(Actor* thisx, Game_Play* game_play UNUSED) {
    extern void func_809C7110_jp(Actor*);
    mDemo_Request(8, thisx, func_809C7110_jp);
}

extern GuideDemoConfig D_809C7CA8_jp[];

void func_809C71E8_jp(Actor* thisx) {
    Npc_Rcn_Guide* guide = (Npc_Rcn_Guide*)thisx;
    GuideDemoConfig* config = &D_809C7CA8_jp[guide->demoState];
    mDemo_Set_msg_num(config->message);
    mDemo_Set_talk_turn(config->talkTurn);
    mDemo_Set_camera(config->camera);
    guide->unk_94C = 0;
    guide->talkProc = config->proc;
    if (config->useState == 1) {
        *(s32*)((u8*)guide + 0x930) = guide->unk_94E[0];
    } else {
        *(s32*)((u8*)guide + 0x930) = 0;
    }
}

void func_809C7274_jp(Actor* thisx, Game_Play* game_play UNUSED) {
    extern void func_809C71E8_jp(Actor*);
    mDemo_Request(7, thisx, func_809C71E8_jp);
}

s32 func_809C72A8_jp(Npc_Rcn_Guide* guide, Game_Play* game_play UNUSED) {
    guide->listenProc = none_proc1;
    mDemo_Set_ListenAble();
    return TRUE;
}

s32 func_809C72D8_jp(Npc_Rcn_Guide* guide, Game_Play* game) {
    Actor* actorx = &guide->actor;
    Game_Play* game_play = game;
    extern void func_809C7A54_jp(Npc_Rcn_Guide*, Game_Play*, s32);

    s32 result = 0;
    guide->talkProc(guide, game_play);
    if (!mDemo_Check(8, actorx) && !mDemo_Check(7, actorx)) {
        func_809C7A54_jp(guide, game_play, guide->nextThinkState);
        result = 1;
    }
    return result;
}

void func_809C7354_jp(Npc_Rcn_Guide* guide, Game_Play* game_play) {
    extern void func_809C7A54_jp(Npc_Rcn_Guide*, Game_Play*, s32);
    if (guide->unk_7C6 == 0xFF && guide->unk_7C5 == 2) {
        func_809C7A54_jp(guide, game_play, 2);
    }
}

void func_809C7394_jp(Npc_Rcn_Guide* guide, Game_Play* game_play) {
    extern void func_809C7A54_jp(Npc_Rcn_Guide*, Game_Play*, s32);
    if (guide->unk_7C6 == 0xFF && guide->unk_7C5 == 3) {
        func_809C7A54_jp(guide, game_play, guide->nextThinkState);
    }
}

void aNRG_take_with(Npc_Rcn_Guide* guide, Game_Play* play) {
    if (guide->unk_7C6 == 0xFF && guide->unk_7C5 == 2) {
        s32 path = guide->path;

        if (path > 0) {
            func_809C7A54_jp(guide, play, 5);
        } else {
            func_809C6D10_jp(guide, 4, 2, 3, 0, 2240, 1500);
            path++;
        }
        guide->path = path;
    }
}

void aNRG_decide_house_wait(Npc_Rcn_Guide* guide, Game_Play* play) {
    s32 next = -1;

    if (get_player_actor_withoutCheck((Game_Play*)gamePT)->unk_11B0) {
        next = 7;
    } else if (common_data.clip.demo_clip != NULL &&
               common_data.clip.demo_clip->type == 1) {
        Intro_Demo* intro = common_data.clip.demo_clip->demoActor;

        if (intro != NULL) {
            switch (intro->player_intro_demo_state) {
                case 1:
                    next = 8;
                    break;

                case 2:
                    next = 9;
                    break;
            }
        }
    }

    if (next >= 0) {
        func_809C7A54_jp(guide, play, next);
    }
}

void func_809C7520_jp(Npc_Rcn_Guide* guide, Game_Play* game_play) {
    extern void func_809C7A54_jp(Npc_Rcn_Guide*, Game_Play*, s32);
    typedef struct GuideClip {
        u8* actor;
        s32 state;
    } GuideClip;
    GuideClip* clip = *(GuideClip**)((u8*)&common_data + 0x100AC);
    if (clip != NULL && clip->state == 1 && clip->actor != NULL) {
        *(s32*)(clip->actor + 0x18C) = 1;
        func_809C7A54_jp(guide, game_play, 16);
    }
}

void aNRG_exit(Npc_Rcn_Guide* guide, Game_Play* play) {
    if (guide->unk_7C6 == 0xFF) {
        f32 z = guide->actor.world.pos.z;
        s32 idx;

        if (z < 1540.0f) {
            if (z <= 1220.0f) {
                idx = -1;
            } else if (z <= 1300.0f) {
                idx = 3;
            } else {
                idx = 2;
            }
        } else {
            if (z >= 1980.0f) {
                idx = -1;
            } else if (z >= 1900.0f) {
                idx = 1;
            } else {
                idx = 0;
            }
        }

        if (idx == -1) {
            if (common_data.clip.demo_clip != NULL &&
                common_data.clip.demo_clip->type == 1) {
                Intro_Demo* intro = common_data.clip.demo_clip->demoActor;

                if (intro != NULL) {
                    intro->guide = NULL;
                    Actor_delete(&guide->actor);
                    play->submenu.unk_E2 = FALSE;
                }
            }
        } else {
            func_809C6D10_jp(guide, 4, 2, 3, 0,
                             D_809C7CB4_jp[idx],
                             D_809C7CBC_jp[idx]);
        }
    }
}

void aNRG_restart_wait(Npc_Rcn_Guide* guide, Game_Play* play) {
    s32 next;

    if (!func_800B5FD0_jp(play)) {
        switch (guide->actor.params) {
            case 1:
                next = 13;
                break;

            default:
                next = 12;
                break;
        }

        func_809C7A54_jp(guide, play, next);
    }
}

void func_809C7710_jp(Npc_Rcn_Guide* guide, Game_Play* game_play) {
    guide->thinkProc(guide, game_play);
}

void func_809C7734_jp(Npc_Rcn_Guide* guide, Game_Play* game_play) {
    extern void func_809C7A54_jp(Npc_Rcn_Guide*, Game_Play*, s32);
    s32 action;
    switch (guide->actor.params) {
        case 1:
        case 2:
            action = 11;
            break;
        default:
            action = 0;
            break;
    }
    func_809C7A54_jp(guide, game_play, action);
    guide->unk_7FD = 0;
}

void func_809C777C_jp(Actor* thisx, Game_Play* game_play UNUSED) {
    s16 angle = atans_table(980.0f - thisx->world.pos.z, 2320.0f - thisx->world.pos.x);
    thisx->shape.rot.y = angle;
    thisx->world.rot.y = angle;
}

void aNRG_approach_init(Npc_Rcn_Guide* guide, Game_Play* play) {
    Player* player = get_player_actor_withoutCheck(play);
    f32 x;
    f32 z;

    play->submenu.unk_E2 = TRUE;
    func_800B2C3C_jp(play, 0, NULL);

    if (player != NULL) {
        x = player->actor.world.pos.x;
        z = player->actor.world.pos.z + 70.0f;
    } else {
        x = 2320.0f;
        z = 1050.0f;
    }

    func_809C6D10_jp(guide, 4, 2, 3, 0, x, z);
}

void func_809C7874_jp(Npc_Rcn_Guide* guide, Game_Play* game_play UNUSED) {
    extern s32 func_809C6D10_jp(Npc_Rcn_Guide*, u8, u8, u8, u16, s16, s16);
    func_809C6D10_jp(guide, 4, 0, 0, 0, 0, 0);
}

void func_809C78AC_jp(Npc_Rcn_Guide* guide, Game_Play* game_play) {
    extern s32 func_800B2C3C_jp(Game_Play*, s32, void*);
    extern s32 func_809C6D10_jp(Npc_Rcn_Guide*, u8, u8, u8, u16, s16, s16);
    func_800B2C3C_jp(game_play, 0, 0);
    func_809C6D10_jp(guide, 4, 3, 3, 0, 0x8C0, 0x514);
}

void func_809C7904_jp(Npc_Rcn_Guide* guide, Game_Play* game_play UNUSED) {
    extern s32 func_809C6D10_jp(Npc_Rcn_Guide*, u8, u8, u8, u16, s16, s16);
    typedef struct GuideClip {
        u8* actor;
        s32 state;
    } GuideClip;
    GuideClip* clip = *(GuideClip**)((u8*)&common_data + 0x100AC);
    if (clip != NULL && clip->state == 1 && clip->actor != NULL) {
        *(s32*)(clip->actor + 0x198) = 1;
    }
    func_809C6D10_jp(guide, 4, 2, 3, 0, 0x8C0, 0x514);
}

void func_809C7970_jp(Npc_Rcn_Guide* guide UNUSED, Game_Play* game_play UNUSED) {
    extern void func_809C6DAC_jp(s32);
    u8* actor = *(u8**)(*(u8**)((u8*)&common_data + 0x100AC));
    func_809C6DAC_jp(*(s32*)(actor + 0x194));
}

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/actors/ovl_Npc_Rcn_Guide/ac_npc_rcn_guide/func_809C79A4_jp.s")

void func_809C7A54_jp(Npc_Rcn_Guide* guide, Game_Play* game_play, s32 action) {
    typedef struct GuideThinkData {
        Npc_Rcn_GuideActionFunc think;
        Npc_Rcn_GuideActionFunc init;
        s32 (*listen)(void);
        u8 demoState;
        u8 nextThink;
    } GuideThinkData;
    extern GuideThinkData D_809C7CCC_jp[];
    GuideThinkData* data = &D_809C7CCC_jp[action];
    guide->thinkState = action;
    guide->thinkProc = data->think;
    guide->listenProc = data->listen;
    guide->demoState = data->demoState;
    guide->nextThinkState = data->nextThink;
    data->init(guide, game_play);
}

void func_809C7AAC_jp(Npc_Rcn_Guide* guide, Game_Play* game_play, s32 action) {
    extern Npc_Rcn_GuideActionFunc D_809C7DDC_jp[];
    D_809C7DDC_jp[action](guide, game_play);
}

void func_809C7ADC_jp(Npc_Rcn_Guide* guide, Game_Play* game_play) {
    guide->scheduleProc = func_809C7AAC_jp;
    common_data.clip.unk_040->unk_110(&guide->actor, game_play, 8, 0);
}

void func_809C7B1C_jp(Actor* thisx, Game_Play* game_play) {
    if (!common_data.clip.unk_040->unk_110(thisx, game_play, -1, 1)) {
        common_data.clip.unk_040->unk_110(thisx, game_play, -1, 2);
    }
}

void func_809C7B88_jp(Npc_Rcn_Guide* guide, Game_Play* game_play, s32 action) {
    extern Npc_Rcn_GuideActionFunc D_809C7DE4_jp[];
    D_809C7DE4_jp[action](guide, game_play);
}

void func_809C7BB8_jp(Actor* thisx, Game_Play* game_play) {
    common_data.clip.unk_040->unk_E4(thisx, game_play);
}
