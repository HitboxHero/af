#include "ac_npc_majin4.h"
#include "gfx.h"
#include "m_rcp.h"
#include "m_lib.h"
#include "m_actor_dlftbls.h"
#include "m_object.h"
#include "m_common_data.h"
#include "m_demo.h"
#include "m_bgm.h"
#include "m_player_lib.h"
#include "overlays/actors/player_actor/m_player.h"
#include "overlays/actors/ovl_Weather/ac_weather.h"

/* Native Majin roles. */
#define aMJN4_set_force_talk_info func_809B5B48_jp
#define aMJN4_talk_init func_809B5C24_jp
#define aMJN4_color_filter_end_wait_init func_809B61CC_jp
#define aMJN4_color_filter_end_wait func_809B5F60_jp
extern u8 B_809B6810_jp;
extern void func_809B6394_jp(Actor*, Game_Play*);
#define aMJN4_start_wait_st func_809B5E00_jp
#define aMJN4_start_wait func_809B5D60_jp
#define aMJN4_call_init func_809B6140_jp
extern void func_809B6210_jp(Npc_Majin4*, Game_Play*, s32);
extern s32 func_800B5FD0_jp(Game_Play*);

#include "overlays/gamestates/ovl_play/m_play.h"

void aMJN4_actor_ct(Actor* thisx, Game_Play* game_play);
void aMJN4_actor_dt(Actor* thisx, Game_Play* game_play);
void aMJN4_actor_init(Actor* thisx, Game_Play* game_play);
void aMJN4_actor_save(Actor* thisx, Game_Play* game_play);

#if 0
ActorProfile Npc_Majin4_Profile = {
    /* */ ACTOR_NPC_MAJIN4,
    /* */ ACTOR_PART_NPC,
    /* */ ACTOR_FLAG_10 | ACTOR_FLAG_20,
    /* */ 0xD069,
    /* */ GAMEPLAY_KEEP,
    /* */ sizeof(Npc_Majin4),
    /* */ aMJN4_actor_ct,
    /* */ aMJN4_actor_dt,
    /* */ aMJN4_actor_init,
    /* */ (void*)none_proc1,
    /* */ aMJN4_actor_save,
};
#endif

void aMJN4_actor_ct(Actor* thisx, Game_Play* game_play) {
    extern struct struct_809AEFA4 D_809B6704_jp;
    extern void func_809B6364_jp(Npc_Majin4* actor, Game_Play* game_play, s32);
    Npc_Majin4* actor = (Npc_Majin4*)thisx;
    if (common_data.clip.unk_040->unk_BC(thisx, game_play) == TRUE) {
        actor->scheduleProc = func_809B6364_jp;
        common_data.clip.unk_040->unk_C0(thisx, game_play, &D_809B6704_jp);
    }
}

void aMJN4_actor_save(Actor* thisx, Game_Play* game_play) {
    common_data.clip.unk_040->unk_C8(thisx, game_play);
}

void aMJN4_actor_dt(Actor* thisx, Game_Play* game_play) {
    extern void func_800B21D0_jp(s32);
    common_data.clip.unk_040->unk_C4(thisx, game_play);
    common_data.unk_10A68 = 0;
    common_data.clip.unk_090->effect_kill_proc(0x5E, 0xFFFF);
    *((u8*)game_play + 0x1D9E) = 0;
    func_800B21D0_jp(0);
}

void aMJN4_actor_init(Actor* thisx, Game_Play* game_play) {
    common_data.clip.unk_040->unk_CC(thisx, game_play);
}

void func_809B5AD0_jp(Actor* thisx, Game_Play* game_play) {
    common_data.clip.unk_040->unk_D0(thisx, game_play);
    thisx->shape.drawShadow = 0;
}

void func_809B5B08_jp(Npc_Majin4* actor, s32 index) {
    extern s16 D_809B6720_jp[];
    common_data.clip.unk_040->animation_init_proc(&actor->actor, D_809B6720_jp[index], 0);
}

void aMJN4_set_force_talk_info(Actor* thisx) {
    typedef struct {
        s32 message;
        Npc_Majin4ActionFunc proc;
    } TalkData;
    extern TalkData D_809B6730_jp[];
    Npc_Majin4* actor = (Npc_Majin4*)thisx;
    TalkData* data = &D_809B6730_jp[actor->talkIndex];
    mDemo_Set_msg_num(data->message);
    mDemo_Set_talk_turn(TRUE);
    actor->talkProc = data->proc;
    mPlib_Set_able_hand_all_item_in_demo(TRUE);
    if (actor->talkIndex == 0) {
        mBGMPsComp_make_ps_quiet(0);
    }
}

void func_809B5BC0_jp(Actor* thisx, Game_Play* game_play UNUSED) {
    extern void func_809B5B48_jp(Actor*);
    mDemo_Request(8, thisx, func_809B5B48_jp);
}

s32 func_809B5BF4_jp(Actor* thisx, Game_Play* game_play UNUSED) {
    Npc_Majin4* actor = (Npc_Majin4*)thisx;
    actor->talkRequest = (ActorFunc)none_proc1;
    mDemo_Set_ListenAble();
    return TRUE;
}

s32 aMJN4_talk_init(Actor* thisx, Game_Play* play) {
    Npc_Majin4* actor = (Npc_Majin4*)thisx;
    s32 result = FALSE;
    if (actor->animationIndex == 0x4F && actor->animationState == 1) {
        s16 animation = 0x4E;
        actor->animWait = animation;
        actor->animTalk = animation;
        actor->talkInit = func_809B5BF4_jp;
        func_809B5BF4_jp(thisx, play);
        result = TRUE;
    }
    return result;
}

/* GameCube aMJN4_talk_end_chk. */
s32 func_809B5C80_jp(Actor* thisx, Game_Play* game_play) {
    Npc_Majin4* actor = (Npc_Majin4*)thisx;
    Game_Play* play = game_play;
    s32 ret = FALSE;

    actor->talkProc(actor, play);
    if (!mDemo_Check(8, thisx) && !mDemo_Check(7, thisx)) {
        actor->melody = 0;
        func_809B6210_jp(actor, play, actor->nextThink);
        ret = TRUE;
    }
    return ret;
}


void func_809B5D00_jp(Npc_Majin4* actor) {
    actor->requestPriority = 1;
    actor->requestAction = 0x12;
    actor->requestType = 2;
}

void func_809B5D20_jp(Npc_Majin4* actor, Game_Play* game_play UNUSED) {
    actor->actionStep = 0;
}

void func_809B5D30_jp(Npc_Majin4* actor, Game_Play* game_play, s32 index) {
    extern void (*D_809B6740_jp[])(Npc_Majin4* actor, Game_Play* game_play, s32);
    D_809B6740_jp[index](actor, game_play, index);
}

void aMJN4_start_wait(Npc_Majin4* actor, Game_Play* play) {
    if (!func_800B5FD0_jp(play)) {
        common_data.clip.unk_090->unk_00(0x5E, actor->actor.world.pos, 3, actor->actor.shape.rot.y,
                                       (Game*)play, 0xFFFF, 0, 0);
        func_809B6210_jp(actor, play, 2);
    }
}

void aMJN4_start_wait_st(Npc_Majin4* actor, Game_Play* play) {
    Player* player = get_player_actor_withoutCheck(play);
    if (player != NULL && player->actor.world.pos.z > 970.0f) {
        common_data.clip.unk_090->unk_00(0x5E, actor->actor.world.pos, 3, actor->actor.shape.rot.y,
                                       (Game*)play, 0xFFFF, 0, 0);
        func_809B6210_jp(actor, play, 2);
    }
}

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/actors/ovl_Npc_Majin4/ac_npc_majin4/func_809B5EB8_jp.s")

void aMJN4_color_filter_end_wait(Npc_Majin4* actor, Game_Play* play) {
    s32 alpha = B_809B6810_jp;
    alpha -= 16;
    if (alpha < 0) {
        alpha = 0;
        func_809B6210_jp(actor, play, 5);
    }
    B_809B6810_jp = alpha;
}

void func_809B5FA4_jp(Npc_Majin4* actor, Game_Play* game_play UNUSED) {
    if (actor->animationState == 1) {
        Actor_delete(&actor->actor);
    }
}

void func_809B5FD8_jp(Npc_Majin4* actor, Game_Play* game_play) {
    if (actor->actionIndex == 0x12) {
        actor->actionProc(actor, game_play);
    } else if (actor->actionStep == 0xFF) {
        func_809B5D00_jp(actor);
    }
}

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/actors/ovl_Npc_Majin4/ac_npc_majin4/func_809B602C_jp.s")

void aMJN4_call_init(Npc_Majin4* actor, Game_Play* play UNUSED) {
    s16 animation = 0x4F;
    actor->hideRequest = FALSE;
    actor->animWait = animation;
    actor->animTalk = animation;
}

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/actors/ovl_Npc_Majin4/ac_npc_majin4/func_809B615C_jp.s")

void aMJN4_color_filter_end_wait_init(Npc_Majin4* actor UNUSED, Game_Play* play UNUSED) {
    mBGMPsComp_scene_mode(1);
    if (common_data.clip.weatherClip != NULL) {
        common_data.clip.weatherClip->startSound();
    }
}

void func_809B6210_jp(Npc_Majin4* actor, Game_Play* game_play, s32 index) {
    typedef struct {
        Npc_Majin4ActionFunc action;
        Npc_Majin4ActionFunc init;
        ActorFunc request;
        u8 talk; u8 next;
    } ThinkData;
    extern ThinkData D_809B6774_jp[];
    ThinkData* data = &D_809B6774_jp[index];
    actor->thinkIndex = index;
    actor->actionProc = data->action;
    actor->talkRequest = data->request;
    actor->talkIndex = data->talk;
    actor->nextThink = data->next;
    func_809B5B08_jp(actor, index);
    data->init(actor, game_play);
}

void func_809B6288_jp(Npc_Majin4* actor, Game_Play* game_play, s32 index) {
    extern void (*D_809B67E4_jp[])(Npc_Majin4* actor, Game_Play* game_play, s32);
    D_809B67E4_jp[index](actor, game_play, index);
}

void func_809B62B8_jp(Npc_Majin4* actor, Game_Play* game_play) {
    actor->thinkProc = func_809B6288_jp;
    common_data.clip.unk_040->unk_110(&actor->actor, game_play, 8, 0);
}

void func_809B62F8_jp(Npc_Majin4* actor, Game_Play* game_play) {
    if (common_data.clip.unk_040->unk_110(&actor->actor, game_play, -1, 1) == 0) {
        common_data.clip.unk_040->unk_110(&actor->actor, game_play, -1, 2);
    }
}

void func_809B6364_jp(Npc_Majin4* actor, Game_Play* game_play, s32 index) {
    extern void (*D_809B67EC_jp[])(Npc_Majin4* actor, Game_Play* game_play, s32);
    D_809B67EC_jp[index](actor, game_play, index);
}

extern OSTime B_809B6818_jp;

/* GameCube aMJN4_prenmi_draw; native reset-time visual effect. */
void func_809B6394_jp(Actor* thisx UNUSED, Game_Play* play) {
    GraphicsContext* graph = play->state.gfxCtx;

    OPEN_DISPS(graph);
    if (B_809B6810_jp > 0) {
        Gfx* gfx = OVERLAY_DISP;
        fade_black_draw(&gfx, B_809B6810_jp);
        OVERLAY_DISP = gfx;

        if (B_809B6818_jp != 0) {
            Gfx* gfx = OVERLAY_DISP;
            f32 time = OS_CYCLES_TO_USEC(osGetTime() - B_809B6818_jp);
            f32 line_y;

            if (time < 500000.0f) {
                u32 alpha;
                gDPPipeSync(gfx++);
                gDPSetOtherMode(gfx++, G_AD_DISABLE | G_CD_MAGICSQ | G_CK_NONE | G_TC_FILT | G_TF_POINT |
                    G_TT_NONE | G_TL_TILE | G_TD_CLAMP | G_TP_NONE | G_CYC_1CYCLE | G_PM_NPRIMITIVE,
                    G_AC_NONE | G_ZS_PRIM | G_RM_XLU_SURF | G_RM_XLU_SURF2);
                gDPSetCombineMode(gfx++, G_CC_PRIMITIVE, G_CC_PRIMITIVE);
                alpha = (s32)((time / 500000.0f) * -200.0f + 250.0f);
                line_y = (time / 500000.0f) * -15.0f + 127.0f;
                gDPSetPrimColor(gfx++, 0, 0, 255, 255, 255, alpha);
                gfx = gfx_gSPTextureRectangle1(gfx, 0, (u32)(line_y * 4.0f), 320 << G_TEXTURE_IMAGE_FRAC,
                    (u32)((line_y + 1.0f) * 4.0f), G_TX_RENDERTILE, 0, 0, 0, 0);
                gDPPipeSync(gfx++);
            }
            OVERLAY_DISP = gfx;
        }
    }
    CLOSE_DISPS(graph);
}

void func_809B6690_jp(Actor* thisx, Game_Play* play) {
    common_data.clip.unk_040->unk_E4(thisx, play);
    func_809B6394_jp(thisx, play);
}
