#include "6B3DC0.h"
#include "gfx.h"
#include "m_rcp.h"
#include "sys_matrix.h"
#include "code_variables.h"
#include "unknown_structs.h"
#include "overlays/actors/ovl_Structure/ac_structure.h"
#include "ac_mikanbox.h"
#include "libc/stddef.h"
#include "m_actor_dlftbls.h"
#include "m_object.h"
#include "overlays/gamestates/ovl_play/m_play.h"

void func_80AA3BA0_jp(Actor* thisx, Game_Play* game_play);
void func_80AA3C78_jp(Actor* thisx, Game_Play* game_play);
void func_805b3e58(Actor* thisx, Game_Play* game_play);
void func_805b4054(Actor* thisx, Game_Play* game_play);
void aMIK_actor_save(Actor* thisx, Game_Play* game_play);

#include "m_common_data.h"
#include "m_event.h"
#include "m_kankyo.h"
#include "m_bgm.h"
#include "m_lib.h"
#include "libc64/qrand.h"
#include "m_player_lib.h"
#include "../ovl_Weather/ac_weather.h"
#include "m_msg_main.h"
#include "m_item_name.h"
#include "m_field_info.h"
#include "../ovl_Npc_Totakeke/ac_npc_totakeke.h"


#define aMKBC_count_merody func_80AA482C_jp
#define aMKBC_clip_head_up func_80AA4408_jp
#define aMKBC_clip_check_merody func_80AA4998_jp
#define aNTT_roll_init func_80AA411C_jp
#define aNTT_roll1_init func_80AA41C8_jp
#define aMKBC_anime_stop func_80AA43B8_jp
#define aNTT_roll_end_init func_80AA429C_jp
#define aMKBC_clip_search_merody func_80AA48A8_jp
#define aNTT_draw_chk_proc func_80AA406C_jp
#define aNTT_set_string func_80AA40D0_jp
#define aNTT_roll2_init func_80AA424C_jp
#define aNTT_roll3_init func_80AA4278_jp
#define aNTT_call_init func_80AA434C_jp
#define aMKBC_clip_think_init func_80AA4388_jp
#define aMKBC_clip_section_chk func_80AA4610_jp
#define aMKBC_clip_bgm_no func_80AA4634_jp
#define aMKBC_clip_set_itemstr func_80AA4794_jp
#define aMKBC_clip_set_itemstr3 func_80AA47E8_jp

typedef char TotakekeActorSizeCheck[(sizeof(Npc_Totakeke) == 0x950) ? 1 : -1];
typedef char TotakekeFrameCheck[(offsetof(Npc_Totakeke, currentFrame) == 0x1A8) ? 1 : -1];
typedef char TotakekeDemoFlagsCheck[(offsetof(Npc_Totakeke, demoFlags) == 0x80C) ? 1 : -1];
typedef char TotakekeShowTimerCheck[(offsetof(Npc_Totakeke, showTimer) == 0x940) ? 1 : -1];
typedef char TotakekeFrozenFrameCheck[(offsetof(Npc_Totakeke, freezeFrame) == 0x944) ? 1 : -1];
typedef char TotakekeSaveSizeCheck[(sizeof(TotakekeEventSave) == 0x10) ? 1 : -1];
typedef char TotakekeRollFlagCheck[(offsetof(TotakekeEventSave, roll_flag) == 0xE) ? 1 : -1];
typedef char TotakekeBgmClipCheck[(offsetof(TotakekePerformanceClip, get_bgm) == 0x14) ? 1 : -1];
typedef char TotakekeHeadClipCheck[(offsetof(Clip_unk_040, set_head_request_act_proc) == 0xFC) ? 1 : -1];
typedef char TotakekeCollectionCheck[(offsetof(PrivateInfo, aircheckCollectBits) == 0xAC4) ? 1 : -1];

extern Npc_TotakekeActionFunc D_80AA4D7C_jp[];
extern MikanboxActionFunc D_80AA4D98_jp[];
extern s16 B_80AA4EB8_jp;
extern void func_80AA3D08_jp(u8);
s32 aNTT_draw_chk_proc(Actor* thisx, Game_Play* play);
void aNTT_set_string(Npc_Totakeke* thisx);
void aNTT_roll2_init(Npc_Totakeke* thisx, Game_Play* play);
void aNTT_roll3_init(Npc_Totakeke* thisx, Game_Play* play);
void aNTT_call_init(Actor* thisx, Game_Play* play);
void aMKBC_clip_think_init(Npc_Totakeke* actor, Game_Play* play, s32 idx);
void func_80AA43B8_jp(Npc_Totakeke* kk);
s32 aMKBC_clip_section_chk(s32 value);
u8 aMKBC_clip_bgm_no(Npc_Totakeke* thisx);
void aMKBC_clip_set_itemstr(s32 idx,u8 song);
void aMKBC_clip_set_itemstr3(void);
void func_80AA4998_jp(u32 song);
void func_80AA49EC_jp(Actor* thisx, Game_Play* play);
void func_80AA49FC_jp(Actor* thisx, Game_Play* play);
void func_80AA4A0C_jp(Mikanbox* actor,s32 idx);
void func_80AA4A2C_jp(Actor* thisx, Game_Play* play);
void func_805b3e58(Actor* thisx, Game_Play* play);



#if 0
ActorProfile Mikanbox_Profile = {
    /* */ ACTOR_MIKANBOX,
    /* */ ACTOR_PART_0,
    /* */ 0,
    /* */ 0x5841,
    /* */ GAMEPLAY_KEEP,
    /* */ sizeof(Mikanbox),
    /* */ func_80AA3BA0_jp,
    /* */ func_80AA3C78_jp,
    /* */ func_805b3e58,
    /* */ func_805b4054,
    /* */ aMIK_actor_save,
};
#endif

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/actors/ovl_Mikanbox/ac_mikanbox/func_80AA3BA0_jp.s")

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/actors/ovl_Mikanbox/ac_mikanbox/func_80AA3C78_jp.s")

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/actors/ovl_Mikanbox/ac_mikanbox/func_80AA3D08_jp.s")

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/actors/ovl_Mikanbox/ac_mikanbox/func_80AA3D94_jp.s")

s32 aNTT_draw_chk_proc(Actor* thisx, Game_Play* play) {
    s16 id = thisx->name;
    u16 fg = thisx->fgName;
    if (id == 0 || id == 0x37 || id == 0x21 || fg == 0xD05D || fg == 0x5841 || fg == 0xD06B) {
        return 0;
    }
    thisx->flags &= ~0x40;
    return 1;
}

void aNTT_set_string(Npc_Totakeke* thisx) {
    TotakekeEventSave* save = (TotakekeEventSave*)mEv_get_save_area(0x21, 0xA);
    func_80AA3D08_jp(thisx->performance_part);
    thisx->timer = 0;
    save->flags |= 0x4000;
}

void aNTT_roll_init(Npc_Totakeke* kk, Game_Play* play) {
    TotakekeEventSave* save = (TotakekeEventSave*)mEv_get_save_area(0x21, 0xA);
    save->roll_flag = TRUE;
    mBGMPsComp_make_ps_quiet(0x168);
    staffroll_light_init(play);
    kk->timer = 90;
    if (common_data.clip.weatherClip != NULL) {
        common_data.clip.weatherClip->changeWeather((Actor*)common_data.clip.weatherClip->actor, 0, 0);
    }
    save->flags &= ~0x8000;
    kk->freezeFrame = 255;
    kk->showTimer = 0;
    save->unk_0 = 120;
    kk->stop_requested = 0;
}

void aNTT_roll1_init(Npc_Totakeke* kk, Game_Play* play) {
    extern void func_800645EC_jp(Game_Play*, Actor*, Actor*, s32);
    u8 bgm = common_data.clip.totakekePerformance->get_bgm(kk);
    mBGMPsComp_make_ps_demo(bgm, 0x168);
    mBGMPsComp_delete_ps_quiet();
    kk->demoFlags = 0x400;
    func_800645EC_jp(play, (Actor*)get_player_actor_withoutCheck(play), &kk->actor, 5);
    play->unk_2208 = aNTT_draw_chk_proc;
}

void aNTT_roll2_init(Npc_Totakeke* thisx, Game_Play* play) {
    thisx->performance_part=0;
    aNTT_set_string(thisx);
    thisx->performance_timer=0;
}

void aNTT_roll3_init(Npc_Totakeke* thisx, Game_Play* play) {
    aNTT_set_string(thisx);
}

void aNTT_roll_end_init(Npc_Totakeke* kk, Game_Play* play) {
    u8 bgm = common_data.clip.totakekePerformance->get_bgm(kk);
    mBGMPsComp_delete_ps_demo(bgm, 0x168);
    play->unk_2208 = none_proc1;
    if (common_data.clip.weatherClip != NULL) {
        common_data.clip.weatherClip->changeWeatherInstance(common_data.clip.weatherClip->actor,
            (common_data.save.saveWeather & 0xF0) >> 4, common_data.save.saveWeather & 0xF);
    }
    mBGMPsComp_scene_mode(1);
    if (common_data.clip.weatherClip != NULL) {
        common_data.clip.weatherClip->startSound();
    }
}

void aNTT_call_init(Actor* thisx, Game_Play* play) {
    TotakekeEventSave* save = (TotakekeEventSave*)mEv_get_save_area(0x21, 0xA);
    staffroll_light_dt(play);
    save->roll_flag = FALSE;
}

void aMKBC_clip_think_init(Npc_Totakeke* actor, Game_Play* play, s32 idx) {
    D_80AA4D7C_jp[idx](actor,play);
}

void aMKBC_anime_stop(Npc_Totakeke* kk) {
    if (kk->freezeFrame == 0xFF) {
        kk->freezeFrame = (s32)kk->currentFrame;
    }
    kk->currentFrame = (f32)(u32)kk->freezeFrame;
}

void aMKBC_clip_head_up(Actor* thisx) {
    xyz_t pos;
    pos.x = thisx->world.pos.x;
    pos.y = thisx->world.pos.y + 50.0f;
    pos.z = thisx->world.pos.z + 40.0f;
    common_data.clip.unk_040->set_head_request_act_proc(thisx, 3, 2, NULL, &pos);
}

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/actors/ovl_Mikanbox/ac_mikanbox/func_80AA4478_jp.s")

s32 aMKBC_clip_section_chk(s32 value) {
    if (value == B_80AA4EB8_jp) return 1;
    return 0;
}

u8 aMKBC_clip_bgm_no(Npc_Totakeke* thisx) {
    return thisx->song+0xC0;
}

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/actors/ovl_Mikanbox/ac_mikanbox/func_80AA4648_jp.s")

void aMKBC_clip_set_itemstr(s32 idx, u8 song) {
    char name[10];
    MessageWindow* msg = mMsg_Get_base_window_p();
    mIN_copy_name_str(name, 0x2A00 + song);
    mMsg_Set_item_str(msg, idx, name, 10);
}

void aMKBC_clip_set_itemstr3(void) {
    TotakekeEventSave* save = (TotakekeEventSave*)mEv_get_save_area(0x21, 0xA);
    mMsg_Set_item_str(mMsg_Get_base_window_p(), 0, (char*)save->song_name, 10);
}

s32 aMKBC_count_merody(void) {
    u32* collectBits = common_data.privateInfo->aircheckCollectBits;
    s32 item = 0x2A00;
    s32 count = 0;
    s32 i;
    s32 k;
    u32 bit;
    for (i = 0; i < 2; i++) {
        bit = 1;
        for (k = 0; item < 0x2A34 && k < 32; item++, k++) {
            if (!(collectBits[i] & bit)) {
                count++;
            }
            bit <<= 1;
        }
    }
    return count;
}

u8 aMKBC_clip_search_merody(void) {
    s32 count;
    s32 item;
    s32 k;
    s32 i;
    u32 bit;
    u32* collectBits;

    count = aMKBC_count_merody();
    collectBits = common_data.privateInfo->aircheckCollectBits;
    if (count == 0) {
        count = 0x34;
        common_data.privateInfo->aircheckCollectBits[0] = 0;
        common_data.privateInfo->aircheckCollectBits[1] = 0;
    }
    count = (s32)(fqrand() * count);
    item = 0x2A00;
    for (i = 0; i < 2; i++) {
        bit = 1;
        for (k = 0; item < 0x2A34 && k < 32; item++, k++) {
            if (!(bit & collectBits[i])) {
                if (count > 0) {
                    count--;
                } else {
                    return i * 32 + k;
                }
            }
            bit <<= 1;
        }
    }
    return 0;
}

void aMKBC_clip_check_merody(u32 song) {
    if (song < 0x34) {
        u32* collectBits = common_data.privateInfo->aircheckCollectBits;
        if (song < 32) {
            collectBits[0] |= 1U << song;
        } else {
            song -= 32;
            collectBits[1] |= 1U << song;
        }
    }
}

void func_80AA49EC_jp(Actor* thisx, Game_Play* play) {
}

void func_80AA49FC_jp(Actor* thisx, Game_Play* play) {
}

void func_80AA4A0C_jp(Mikanbox* actor,s32 idx) {
    actor->action_proc = D_80AA4D98_jp[idx];
    actor->action = idx;
}

void func_80AA4A2C_jp(Actor* thisx, Game_Play* play) {
    ((Mikanbox*)thisx)->action_proc((Mikanbox*)thisx,play);
}

void func_805b3e58(Actor* thisx, Game_Play* play) {
    mFI_SetFG_common(0xF108,thisx->home.pos,0);
    func_80AA4A2C_jp(thisx,play);
    thisx->update=func_80AA4A2C_jp;
}

/* Native copyright geometry renderer; original N64 behavior. */
extern Gfx obj_e_mikanbox_copyrightT_model2[];
extern Vtx D_80AA4DA0_jp[];

void func_80AA4AB8_jp(Game* game) {
    GraphicsContext* graph = game->gfxCtx;
    u8* eventData = mEv_get_save_area(0x21, 10);
    s32 object;

    if (eventData == NULL || eventData[0xF] == 0) {
        return;
    }

    object = common_data.clip.structureClip->getObjectSegment(0x2B);

    mFont_SetMatrix(graph, 1);

    gSPSegment(graph->font.p++, 6, object);
    gDPPipeSync(graph->font.p++);

    gDPSetPrimColor(graph->font.p++, 0, 128,
                    255, 255, 255, eventData[0xF]);

    gSPDisplayList(graph->font.p++,
                   obj_e_mikanbox_copyrightT_model2);

    gSPVertex(graph->font.p++, D_80AA4DA0_jp, 4, 0);

    gSP2Triangles(graph->font.p++,
                  0, 1, 2, 0,
                  0, 2, 3, 0);

    mFont_UnSetMatrix(graph, 1);
}

/* Native Mikanbox renderer; original N64 behavior. */
extern Gfx obj_e_mikanbox_model[];

void func_80AA4AB8_jp(Game*);

void func_805b4054(Actor* thisx, Game_Play* play) {
    GraphicsContext* gfx = play->state.gfxCtx;
    s32 object =
        common_data.clip.structureClip->getObjectSegment(0x2B);
    u16* palette =
        common_data.clip.structureClip->getPalSegment(0x58);
    Mtx* matrix = _Matrix_to_Mtx_new(gfx);

    if (matrix != NULL) {
        _texture_z_light_fog_prim_npc(gfx);

        OPEN_POLY_OPA_DISP(gfx);

        gSPMatrix(__polyOpa++, matrix,
                  G_MTX_NOPUSH | G_MTX_LOAD | G_MTX_MODELVIEW);

        gSPSegment(__polyOpa++, 8, palette);

        SegmentBaseAddress[6] = (uintptr_t)object - K0BASE;
        gSPSegment(__polyOpa++, 6, object);

        gSPDisplayList(__polyOpa++, obj_e_mikanbox_model);

        CLOSE_POLY_OPA_DISP(gfx);
    }

    func_80AA4AB8_jp(&play->state);
}

void aMIK_actor_save(Actor* thisx UNUSED, Game_Play* game_play UNUSED) {
}
