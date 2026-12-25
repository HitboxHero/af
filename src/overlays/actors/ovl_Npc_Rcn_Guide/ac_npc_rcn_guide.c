#include "libc/stddef.h"
#include "ac_npc_rcn_guide.h"

typedef char Npc_Rcn_GuideRequestOffsetCheck[(offsetof(Npc_Rcn_Guide, requestArgs) == 0x7D8) ? 1 : -1];
typedef char Npc_Rcn_GuideRequestPriorityCheck[(offsetof(Npc_Rcn_Guide, requestPriority) == 0x7D4) ? 1 : -1];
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

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/actors/ovl_Npc_Rcn_Guide/ac_npc_rcn_guide/aNRG_actor_ct.s")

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

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/actors/ovl_Npc_Rcn_Guide/ac_npc_rcn_guide/func_809C6DAC_jp.s")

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

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/actors/ovl_Npc_Rcn_Guide/ac_npc_rcn_guide/func_809C6FAC_jp.s")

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

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/actors/ovl_Npc_Rcn_Guide/ac_npc_rcn_guide/func_809C7110_jp.s")

void func_809C71B4_jp(Actor* thisx, Game_Play* game_play UNUSED) {
    extern void func_809C7110_jp(Actor*);
    mDemo_Request(8, thisx, func_809C7110_jp);
}

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/actors/ovl_Npc_Rcn_Guide/ac_npc_rcn_guide/func_809C71E8_jp.s")

void func_809C7274_jp(Actor* thisx, Game_Play* game_play UNUSED) {
    extern void func_809C71E8_jp(Actor*);
    mDemo_Request(7, thisx, func_809C71E8_jp);
}

s32 func_809C72A8_jp(Npc_Rcn_Guide* guide, Game_Play* game_play UNUSED) {
    guide->listenProc = none_proc1;
    mDemo_Set_ListenAble();
    return TRUE;
}

s32 func_809C72D8_jp(Npc_Rcn_Guide* guide, Game_Play* game_play) {
    extern void func_809C7A54_jp(Npc_Rcn_Guide*, Game_Play*, s32);
    s32 pad[2];
    s32 result = 0;
    guide->talkProc(guide, game_play);
    if (!mDemo_Check(8, &guide->actor) && !mDemo_Check(7, &guide->actor)) {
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

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/actors/ovl_Npc_Rcn_Guide/ac_npc_rcn_guide/func_809C73D4_jp.s")

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/actors/ovl_Npc_Rcn_Guide/ac_npc_rcn_guide/func_809C746C_jp.s")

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

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/actors/ovl_Npc_Rcn_Guide/ac_npc_rcn_guide/func_809C7570_jp.s")

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/actors/ovl_Npc_Rcn_Guide/ac_npc_rcn_guide/func_809C76BC_jp.s")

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

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/actors/ovl_Npc_Rcn_Guide/ac_npc_rcn_guide/func_809C77C8_jp.s")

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
    extern void func_809C6DAC_jp(void*);
    u8* actor = *(u8**)(*(u8**)((u8*)&common_data + 0x100AC));
    func_809C6DAC_jp(*(void**)(actor + 0x194));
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
