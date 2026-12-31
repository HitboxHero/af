#include "6B3DC0.h"
#include "gfx.h"
#include "m_rcp.h"
#include "sys_matrix.h"
#include "code_variables.h"
#include "m_lib.h"
#include "unknown_structs.h"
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

void func_80A9FCD0_jp(void) {
    common_data.time.rtcEnabled = TRUE;
    if (lbRTC_IsAbnormal()) {
        s32 invalid = mFRm_CheckSaveData() == FALSE;
        s32 failed = common_data.saveValidationFailed == TRUE;
        const lbRTC_time_c* source;
        common_data.time.rtcCrashed = TRUE;
        common_data.time.addSec = 2;
        if (invalid == TRUE || failed == TRUE) {
            source = &mTM_rtcTime_default_code;
        } else {
            source = &common_data.save.saveTime;
        }
        lbRTC_TimeCopy(&common_data.time.rtcTime, source);
    } else {
        lbRTC_GetTime(&common_data.time.rtcTime);
    }
}

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/actors/ovl_Animal_Logo/ac_animal_logo/func_80A9FD6C_jp.s")

void func_80A9FE38_jp(void) {
    PrivateInfo* info;
    PrivateInfo* first;
    s32 i;
    mCPk_InitPak(0);
    first = &common_data.save.saveFilePrivateInfo[0];
    common_data.privateInfo = first;
    common_data.playerNumber = 0;
    func_80A9FCD0_jp();
    mTM_set_season();
    if (mFRm_CheckSaveData() == FALSE) {
        bzero(&common_data.save, sizeof(Save));
        mFRm_ClearSaveCheckData(&common_data);
        info = first;
        for (i = 0; i < PLAYER_NUM; i++, info++) {
            mPr_ClearPrivateInfo(info);
        }
        common_data.save.landInfo.exists = TRUE;
        common_data.houseOwnerName = 0xFFFF;
        common_data.lastFieldId = 0xFFFF;
        mEv_ClearEventInfo();
    } else {
        mEv_ClearEventInfo();
    }
    common_data.sceneFromTitleDemo = -1;
    common_data.doorData.nextSceneId = 0;
    common_data.unk_104AD = TRUE;
    common_data.time.rtcEnabled = FALSE;
}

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

s32 func_80AA0070_jp(void) {
    s32 no_save = mFRm_CheckSaveData() == FALSE;
    s32 failed = common_data.saveValidationFailed == TRUE;
    s32 result;

    if (lbRTC_IsAbnormal()) {
        common_data.time.rtcCrashed = TRUE;
        common_data.time.addSec = 2;

        lbRTC_TimeCopy(
            &common_data.newlySetTime,
            (no_save == TRUE || failed == TRUE)
                ? &mTM_rtcTime_default_code
                : &common_data.save.saveTime);
    }

    if (failed == TRUE ||
        common_data.time.rtcCrashed == TRUE) {
        if (failed == TRUE) {
            func_80A9FFF8_jp();
        }

        common_data.houseOwnerName = 0xFFFF;
        common_data.lastFieldId = 0xFFFF;
        result = 0x1C;
    } else if (no_save == TRUE || !sFRm_IsInit()) {
        func_80A9FFF8_jp();
        common_data.houseOwnerName = 0xFFFF;
        common_data.lastFieldId = 0xFFFF;
        result = 0x13;
    } else {
        result = 0x1B;
    }

    return result;
}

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

/* Cycle through enabled title-menu options in the native direction. */
void func_80AA03BC_jp(s32* selected, s32 mask) {
    s32 index = *selected;
    if ((gamePT->input[0].press.button & U_JPAD) == U_JPAD) {
        index--;
        if (index < 0) {
            index = 4;
        }
        while (((mask >> index) & 1) == 0) {
            index--;
            if (index < 0) {
                index = 4;
            }
        }
    } else {
        index++;
        if (index >= 5) {
            index = 0;
        }
        while (((mask >> index) & 1) == 0) {
            index++;
            if (index >= 5) {
                index = 0;
            }
        }
    }
    *selected = index;
}

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/actors/ovl_Animal_Logo/ac_animal_logo/func_80AA0478_jp.s")

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/actors/ovl_Animal_Logo/ac_animal_logo/func_80AA0668_jp.s")

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/actors/ovl_Animal_Logo/ac_animal_logo/func_80AA07F4_jp.s")

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/actors/ovl_Animal_Logo/ac_animal_logo/func_80AA08E4_jp.s")

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/actors/ovl_Animal_Logo/ac_animal_logo/func_80AA0A6C_jp.s")

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/actors/ovl_Animal_Logo/ac_animal_logo/func_80AA0C98_jp.s")

/* Native title two-tile texture overlay; original N64 behavior. */
extern u8 D_6001D10[];
extern u8 D_6002110[];

extern s32 D_80AA226C_jp;
extern s32 D_80AA2270_jp;
extern s32 D_80AA2274_jp;
extern s32 D_80AA2278_jp;

void func_80AA0FA8_jp(Animal_Logo* self, Game* game) {
    GraphicsContext* graph = game->gfxCtx;
    Gfx* gfx;

    *(s32*)&self->unk_174[0x134] += 63;

    if (*(s32*)&self->unk_174[0x134] >= 255) {
        *(s32*)&self->unk_174[0x134] = 255;

        if (*(s32*)&self->unk_174[0x138] != 0) {
            (*(s32*)&self->unk_174[0x138])--;
        }
    }

    gfx = graph->font.p;

    gDPPipeSync(gfx++);

    gDPSetPrimColor(gfx++, 0, 255, 40, 40, 45,
                    *(s32*)&self->unk_174[0x134]);

    gDPSetEnvColor(gfx++, 210, 210, 215, 0);

    gDPSetOtherMode(gfx++, 0x00000CF0, 0x00504245);

    gSPLoadGeometryMode(gfx++, 0);

    gDPSetCombineLERP(
        gfx++,
        PRIMITIVE, ENVIRONMENT, TEXEL0, ENVIRONMENT,
        PRIMITIVE, 0, TEXEL0, 0,
        PRIMITIVE, ENVIRONMENT, TEXEL0, ENVIRONMENT,
        PRIMITIVE, 0, TEXEL0, 0);

    gDPLoadTextureTile(
        gfx++, D_6001D10,
        G_IM_FMT_IA, G_IM_SIZ_8b,
        64, 16, 0, 0, 64, 16, 0,
        G_TX_WRAP, G_TX_WRAP,
        G_TX_NOMASK, G_TX_NOMASK,
        G_TX_NOLOD, G_TX_NOLOD);

    gfx = gfx_gSPTextureRectangle1(
        gfx,
        D_80AA226C_jp << 2,
        D_80AA2274_jp << 2,
        (D_80AA226C_jp + 64) << 2,
        (D_80AA2274_jp + 16) << 2,
        0, 0, 0, 1024, 1024);

    gDPLoadTextureTile(
        gfx++, D_6002110,
        G_IM_FMT_IA, G_IM_SIZ_8b,
        64, 16, 0, 0, 64, 16, 0,
        G_TX_WRAP, G_TX_WRAP,
        G_TX_NOMASK, G_TX_NOMASK,
        G_TX_NOLOD, G_TX_NOLOD);

    gfx = gfx_gSPTextureRectangle1(
        gfx,
        D_80AA2270_jp << 2,
        D_80AA2278_jp << 2,
        (D_80AA2270_jp + 64) << 2,
        (D_80AA2278_jp + 16) << 2,
        0, 0, 0, 1024, 1024);

    graph->font.p = gfx;
}

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/actors/ovl_Animal_Logo/ac_animal_logo/func_80AA12A0_jp.s")

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/actors/ovl_Animal_Logo/ac_animal_logo/func_80AA1458_jp.s")

/* Native title draw fields, verified by original actor-relative loads. */
typedef struct AnimalLogoDrawView {
    Actor actor;
    u8 unk_174[0x2AC - 0x174];
    s32 unk_2AC;
    u8 unk_2B0[0x2FC - 0x2B0];
    void* segment;
    u8 unk_300[0x31C - 0x300];
    u8 unk_31C[6];
    u8 unk_322;
    u8 unk_323;
} AnimalLogoDrawView;

void func_80AA0C98_jp(Animal_Logo*, Game*, s32);
void func_80AA0FA8_jp(Animal_Logo*, Game*);
void func_80AA12A0_jp(Animal_Logo*, Game*);
void func_80AA0668_jp(Animal_Logo*, Game*);
void func_80AA08E4_jp(Game*);
void func_80AA1458_jp(Animal_Logo*, Game*);
s32 func_80AA0320_jp(Game_Play*);
void func_8009040C_jp(GraphicsContext*, s32);
s32 func_800C90BC_jp(void);

void func_80AA19CC_jp(Animal_Logo* logo, Game* game) {
    AnimalLogoDrawView* view = (AnimalLogoDrawView*)logo;
    GraphicsContext* graph = game->gfxCtx;
    Gfx* gfx;

    mFont_SetMatrix(graph, 1);

    gfx = graph->font.p;
    gSPSegment(gfx++, 6, view->segment);
    graph->font.p = gfx;

    func_80AA0C98_jp(logo, game, 0);
    func_80AA0C98_jp(logo, game, 1);
    func_80AA0C98_jp(logo, game, 2);
    func_80AA0C98_jp(logo, game, 3);
    func_80AA0C98_jp(logo, game, 4);
    func_80AA0C98_jp(logo, game, 5);

    if (view->unk_31C[0] && view->unk_31C[1] &&
        view->unk_31C[2] && view->unk_31C[3] &&
        view->unk_31C[4] && view->unk_31C[5]) {
        func_80AA0FA8_jp(logo, game);
        func_80AA12A0_jp(logo, game);
    }

    func_8009040C_jp(graph, 1);
    func_80AA0668_jp(logo, game);

    if (common_data.unk_10AB0 == 0) {
        func_80AA08E4_jp(game);
    } else if (view->unk_2AC == 0 &&
               func_80AA0320_jp((Game_Play*)game) == TRUE &&
               view->unk_323 == 0 &&
               func_800C90BC_jp()) {
        func_80AA1458_jp(logo, game);
    }

    mFont_UnSetMatrix(graph, 1);
}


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

extern void func_80AA0478_jp(Animal_Logo*, Game_Play*);
extern void func_80AA0A6C_jp(Animal_Logo*);

void aAL_actor_move(Actor* thisx, Game_Play* game_play) {
    Animal_Logo* self = (Animal_Logo*)thisx;

    lbRTC_Sampling();

    if (common_data.unk_10AB0 != 0) {
        func_80AA0478_jp(self, game_play);
    }

    if (self->unk_2FC[0x20] == 0 ||
        self->unk_2FC[0x21] == 0 ||
        self->unk_2FC[0x22] == 0 ||
        self->unk_2FC[0x23] == 0 ||
        self->unk_2FC[0x24] == 0 ||
        self->unk_2FC[0x25] == 0) {
        func_80AA0A6C_jp(self);
    }
}

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/actors/ovl_Animal_Logo/ac_animal_logo/aAL_actor_draw.s")
