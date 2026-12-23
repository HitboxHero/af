#include "ac_kamakura.h"
#include "m_actor_dlftbls.h"
#include "m_object.h"
#include "overlays/gamestates/ovl_play/m_play.h"

void aKKR_actor_ct(Actor* thisx, Game_Play* game_play);
void aKKR_actor_dt(Actor* thisx, Game_Play* game_play);
void aKKR_actor_init(Actor* thisx, Game_Play* game_play);
void aKKR_actor_draw(Actor* thisx, Game_Play* game_play);

#include "m_common_data.h"
#include "m_field_info.h"
#include "m_player_lib.h"

#include "overlays/actors/ovl_Structure/ac_structure.h"
#include "overlays/actors/player_actor/m_player.h"
extern void func_80A0510C_jp(Actor*, s32), func_80A052F4_jp(Actor*, s32);
extern ActorFunc D_80A05C30_jp[];
extern DoorData D_80A05BBC_jp;
void func_80A05760_jp(StructureActor* st, s32 action);
void func_80A054F4_jp(Actor* thisx, Game_Play* play);
s32 func_80A055EC_jp(Actor* thisx, Game_Play* play);
void func_80A05690_jp(Actor* thisx, Game_Play* play);
void func_80A05780_jp(Actor* thisx, Game_Play* play);

#if 0
ActorProfile Kamakura_Profile = {
    /* */ ACTOR_KAMAKURA,
    /* */ ACTOR_PART_0,
    /* */ 0,
    /* */ 0x5829,
    /* */ GAMEPLAY_KEEP,
    /* */ sizeof(Kamakura),
    /* */ aKKR_actor_ct,
    /* */ aKKR_actor_dt,
    /* */ aKKR_actor_init,
    /* */ aKKR_actor_draw,
    /* */ NULL,
};
#endif

void aKKR_actor_ct(Actor* thisx, Game_Play* play) {
    func_80A0510C_jp(thisx, 1);
    func_80A05760_jp((StructureActor*)thisx, 0);
    func_80A052F4_jp(thisx, 1);
}

void aKKR_actor_dt(Actor* thisx, Game_Play* play) {
    common_data.clip.structureClip->removeInstanceProc(common_data.clip.structureClip->objectSegmentTable, 8, 0x1A, thisx);
    common_data.clip.structureClip->removeInstanceProc(common_data.clip.structureClip->paletteSegmentTable, 9, 0x43, thisx);
    common_data.clip.structureClip->removeInstanceProc(common_data.clip.structureClip->shadowSegmentTable, 8, 0x1A, thisx);
    func_80A0510C_jp(thisx, 0);
}

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/actors/ovl_Kamakura/ac_kamakura/func_80A0510C_jp.s")

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/actors/ovl_Kamakura/ac_kamakura/func_80A052F4_jp.s")

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/actors/ovl_Kamakura/ac_kamakura/func_80A054F4_jp.s")

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/actors/ovl_Kamakura/ac_kamakura/func_80A055EC_jp.s")

void func_80A05690_jp(Actor* thisx, Game_Play* play) {
    xyz_t pos;
    if (get_player_actor_withoutCheck(gamePT)->unk_122C(gamePT) == thisx) {
        func_80A054F4_jp(thisx, play);
        goto_other_scene(play, &D_80A05BBC_jp, 1);
    } else if (func_80A055EC_jp(thisx, play)) {
        pos.x = thisx->world.pos.x;
        pos.y = get_player_actor_withoutCheck(play)->actor.world.pos.y;
        pos.z = thisx->world.pos.z + 68.0f;
        mPlib_request_main_door_type1(play, &pos, -0x8000, 1, thisx);
    }
}

void func_80A05760_jp(StructureActor* st, s32 action) {
    st->process = D_80A05C30_jp[action];
    st->unk_2B4 = action;
}

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/actors/ovl_Kamakura/ac_kamakura/func_80A05780_jp.s")

void aKKR_actor_init(Actor* thisx, Game_Play* play) {
    mFI_SetFG_common(0xF0F3, thisx->home.pos, 0);
    func_80A05780_jp(thisx, play);
    thisx->update = func_80A05780_jp;
}

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/actors/ovl_Kamakura/ac_kamakura/aKKR_actor_draw.s")
