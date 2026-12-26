#include "ac_animal_logo.h"
#include "m_actor_dlftbls.h"
#include "m_object.h"
#include "overlays/gamestates/ovl_play/m_play.h"

#include "m_common_data.h"
#include "m_flashrom.h"
#include "sFRm_flashrom.h"
#include "m_private.h"
#include "m_malloc.h"
#include "m_event.h"
#include "m_cpak.h"
#include "m_time.h"
#include "m_bgm.h"
#include "libc64/qrand.h"

void aAL_actor_ct(Actor* thisx, Game_Play* game_play);
void aAL_actor_dt(Actor* thisx, Game_Play* game_play);
void aAL_actor_move(Actor* thisx, Game_Play* game_play);
void aAL_actor_draw(Actor* thisx, Game_Play* game_play);

extern void func_8008F968_jp(void);
extern void func_800C9088_jp(void);
extern s32 func_80AA0070_jp(void);
void func_80A9FF60_jp(Game* game);

#if 0
ActorProfile Animal_Logo_Profile = {
    /* */ ACTOR_ANIMAL_LOGO,
    /* */ ACTOR_PART_4,
    /* */ ACTOR_FLAG_10 | ACTOR_FLAG_20,
    /* */ 0x0000,
    /* */ GAMEPLAY_KEEP,
    /* */ sizeof(Animal_Logo),
    /* */ aAL_actor_ct,
    /* */ aAL_actor_dt,
    /* */ aAL_actor_move,
    /* */ aAL_actor_draw,
    /* */ NULL,
};
#endif

#include "overlays/gamestates/ovl_select/m_select.h"
extern void func_80A9FD6C_jp(void);
extern void func_80A9FE38_jp(void);
#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/actors/ovl_Animal_Logo/ac_animal_logo/func_80A9FC70_jp.s")

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/actors/ovl_Animal_Logo/ac_animal_logo/func_80A9FCD0_jp.s")

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/actors/ovl_Animal_Logo/ac_animal_logo/func_80A9FD6C_jp.s")

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/actors/ovl_Animal_Logo/ac_animal_logo/func_80A9FE38_jp.s")

void func_80A9FF24_jp(void) {
    sFRm_EraseAll();
    bzero(&common_data.save, sizeof(Save));
    mFRm_ClearSaveCheckData(&common_data);
}

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/actors/ovl_Animal_Logo/ac_animal_logo/func_80A9FF60_jp.s")

void func_80A9FFF8_jp(void) {
    PrivateInfo* info;
    s32 i;
    bzero(&common_data.save, sizeof(Save));
    mFRm_ClearSaveCheckData(&common_data);
    info = &common_data.save.saveFilePrivateInfo[0];
    for (i = 0; i < PLAYER_NUM; i++) {
        mPr_ClearPrivateInfo(info);
        info++;
    }
    common_data.save.landInfo.exists = true;
}

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/actors/ovl_Animal_Logo/ac_animal_logo/func_80AA0070_jp.s")

void func_80AA01A4_jp(Game_Play* play) {
    func_8008F968_jp();
    mCPk_InitPak(0);
    common_data.privateInfo = &common_data.save.saveFilePrivateInfo[0];
    common_data.playerNumber = 0;
    func_800C9088_jp();
    mTM_clear_renew_is();
    mNpc_ClearAnimalInfo(mNpc_GetInAnimalP());
    play->unk_1E18 = func_80AA0070_jp();
    mEv_ClearEventInfo();
    common_data.sceneFromTitleDemo = -1;
    common_data.doorData.nextSceneId = 0;
    common_data.unk_104AD = 1;
}

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/actors/ovl_Animal_Logo/ac_animal_logo/func_80AA0234_jp.s")

void func_80AA0264_jp(Actor* actor, Game* game) {
    func_80A9FD6C_jp();
    STOP_GAMESTATE(game);
    SET_NEXT_GAMESTATE(game, select_init, sizeof(Game_Select));
}

void func_80AA02A4_jp(Actor* actor, Game* game) {
    func_80A9FE38_jp();
    STOP_GAMESTATE(game);
    SET_NEXT_GAMESTATE(game, select_init, sizeof(Game_Select));
}

void func_80AA02E4_jp(Animal_Logo* logo, Game_Play* play) {
    play->unk_1EE0 = 8;
    play->unk_1EE1 = 3;
    common_data.unk_1014B = 3;
    mBGMPsComp_make_ps_wipe(0x1C2);
}

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/actors/ovl_Animal_Logo/ac_animal_logo/func_80AA0320_jp.s")

void func_80AA0360_jp(Animal_Logo* logo, Game_Play* play) {
    func_80A9FF24_jp();
    logo->menu_flags &= ~8U;
}

void func_80AA0398_jp(Animal_Logo* logo, Game_Play* play) {
    func_80A9FF60_jp(&play->state);
}

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/actors/ovl_Animal_Logo/ac_animal_logo/func_80AA03BC_jp.s")

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/actors/ovl_Animal_Logo/ac_animal_logo/func_80AA0478_jp.s")

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/actors/ovl_Animal_Logo/ac_animal_logo/func_80AA0668_jp.s")

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/actors/ovl_Animal_Logo/ac_animal_logo/func_80AA07F4_jp.s")

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/actors/ovl_Animal_Logo/ac_animal_logo/func_80AA08E4_jp.s")

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/actors/ovl_Animal_Logo/ac_animal_logo/func_80AA0A6C_jp.s")

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/actors/ovl_Animal_Logo/ac_animal_logo/func_80AA0C98_jp.s")

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/actors/ovl_Animal_Logo/ac_animal_logo/func_80AA0FA8_jp.s")

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/actors/ovl_Animal_Logo/ac_animal_logo/func_80AA12A0_jp.s")

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/actors/ovl_Animal_Logo/ac_animal_logo/func_80AA1458_jp.s")

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/actors/ovl_Animal_Logo/ac_animal_logo/func_80AA19CC_jp.s")

void func_80AA1B78_jp(void) {
    s32 selected;
    u16 npc;
    s32 idx;
    while (true) {
        selected = (s32)(fqrand() * (f32)ANIMAL_NUM_MAX);
        if (mNpc_CheckFreeAnimalPersonalID(&common_data.save.animals[selected].id) == false) {
            npc = common_data.save.animals[selected].id.npcId;
            break;
        }
    }
    idx = mNpc_SearchAnimalinfo(common_data.save.animals, npc, ANIMAL_NUM_MAX);
    mNpc_RegistEventNpc(0xD01F, npc, npc, common_data.save.animals[idx].cloth);
}

void func_80AA1C50_jp(Animal_Logo* logo) {
    // The original constructor calls this empty hook.
}

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/actors/ovl_Animal_Logo/ac_animal_logo/aAL_actor_ct.s")

void aAL_actor_dt(Actor* thisx, Game_Play* play) {
    if (common_data.clip.unk_0D8 != NULL) {
        zelda_free(common_data.clip.unk_0D8);
        common_data.clip.unk_0D8 = NULL;
    }
    if (mEv_CheckTitleDemo() != -1) {
        mEv_SetTitleDemo(0);
    }
    if (mFRm_CheckSaveData() == true) {
        func_80AA1B78_jp();
    }
}

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/actors/ovl_Animal_Logo/ac_animal_logo/aAL_actor_move.s")

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/actors/ovl_Animal_Logo/ac_animal_logo/aAL_actor_draw.s")
