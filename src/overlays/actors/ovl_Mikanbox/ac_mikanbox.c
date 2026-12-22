#include "ac_mikanbox.h"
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
#include "m_msg_main.h"
#include "m_item_name.h"
#include "m_field_info.h"
#include "../ovl_Npc_Totakeke/ac_npc_totakeke.h"

extern Npc_TotakekeActionFunc D_80AA4D7C_jp[];
extern MikanboxActionFunc D_80AA4D98_jp[];
extern s16 B_80AA4EB8_jp;
extern void func_80AA3D08_jp(u8);
s32 func_80AA406C_jp(Actor* thisx, Game_Play* play);
void func_80AA40D0_jp(Npc_Totakeke* thisx);
void func_80AA424C_jp(Npc_Totakeke* thisx, Game_Play* play);
void func_80AA4278_jp(Npc_Totakeke* thisx, Game_Play* play);
void func_80AA434C_jp(Actor* thisx, Game_Play* play);
void func_80AA4388_jp(Npc_Totakeke* actor, Game_Play* play, s32 idx);
void func_80AA43B8_jp(Actor* thisx);
s32 func_80AA4610_jp(s32 value);
u8 func_80AA4634_jp(Npc_Totakeke* thisx);
void func_80AA4794_jp(s32 idx,u8 song);
void func_80AA47E8_jp(void);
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

s32 func_80AA406C_jp(Actor* thisx, Game_Play* play) {
    s16 id = thisx->name;
    u16 fg = thisx->fgName;
    if (id == 0 || id == 0x37 || id == 0x21 || fg == 0xD05D || fg == 0x5841 || fg == 0xD06B) {
        return 0;
    }
    thisx->flags &= ~0x40;
    return 1;
}

void func_80AA40D0_jp(Npc_Totakeke* thisx) {
    u8* save=mEv_get_save_area(0x21,0xA);
    func_80AA3D08_jp(thisx->performance_part);
    thisx->timer=0;
    *(u16*)(save+2)|=0x4000;
}

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/actors/ovl_Mikanbox/ac_mikanbox/func_80AA411C_jp.s")

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/actors/ovl_Mikanbox/ac_mikanbox/func_80AA41C8_jp.s")

void func_80AA424C_jp(Npc_Totakeke* thisx, Game_Play* play) {
    thisx->performance_part=0;
    func_80AA40D0_jp(thisx);
    thisx->performance_timer=0;
}

void func_80AA4278_jp(Npc_Totakeke* thisx, Game_Play* play) {
    func_80AA40D0_jp(thisx);
}

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/actors/ovl_Mikanbox/ac_mikanbox/func_80AA429C_jp.s")

void func_80AA434C_jp(Actor* thisx, Game_Play* play) {
    u8* save=mEv_get_save_area(0x21,0xA);
    staffroll_light_dt(play);
    save[0xE]=0;
}

void func_80AA4388_jp(Npc_Totakeke* actor, Game_Play* play, s32 idx) {
    D_80AA4D7C_jp[idx](actor,play);
}

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/actors/ovl_Mikanbox/ac_mikanbox/func_80AA43B8_jp.s")

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/actors/ovl_Mikanbox/ac_mikanbox/func_80AA4408_jp.s")

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/actors/ovl_Mikanbox/ac_mikanbox/func_80AA4478_jp.s")

s32 func_80AA4610_jp(s32 value) {
    if (value == B_80AA4EB8_jp) return 1;
    return 0;
}

u8 func_80AA4634_jp(Npc_Totakeke* thisx) {
    return thisx->song+0xC0;
}

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/actors/ovl_Mikanbox/ac_mikanbox/func_80AA4648_jp.s")

void func_80AA4794_jp(s32 idx, u8 song) {
    char name[10];
    MessageWindow* msg = mMsg_Get_base_window_p();
    mIN_copy_name_str(name, 0x2A00 + song);
    mMsg_Set_item_str(msg, idx, name, 10);
}

void func_80AA47E8_jp(void) {
    u8* save=mEv_get_save_area(0x21,0xA);
    mMsg_Set_item_str(mMsg_Get_base_window_p(),0,(char*)save+4,10);
}

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/actors/ovl_Mikanbox/ac_mikanbox/func_80AA482C_jp.s")

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/actors/ovl_Mikanbox/ac_mikanbox/func_80AA48A8_jp.s")

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/actors/ovl_Mikanbox/ac_mikanbox/func_80AA4998_jp.s")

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

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/actors/ovl_Mikanbox/ac_mikanbox/func_80AA4AB8_jp.s")

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/actors/ovl_Mikanbox/ac_mikanbox/func_805b4054.s")

void aMIK_actor_save(Actor* thisx UNUSED, Game_Play* game_play UNUSED) {
}
