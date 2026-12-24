#include "ac_kamakura_indoor.h"
#include "m_actor_dlftbls.h"
#include "m_object.h"
#include "m_collision_bg.h"
#include "libc/stddef.h"

#ifndef CC_CHECK
typedef char igloo_collision_offset[(offsetof(Kamakura_Indoor, mochiCollisionId) == 0x194) ? 1 : -1];
typedef char igloo_registration_offset[(offsetof(Kamakura_Indoor, mochiCollisionState) == 0x198) ? 1 : -1];
typedef char igloo_position_offset[(offsetof(Kamakura_Indoor, mochiPosition) == 0x1C0) ? 1 : -1];
typedef char igloo_old_position_offset[(offsetof(Kamakura_Indoor, mochiPreviousPosition) == 0x1CC) ? 1 : -1];
typedef char igloo_yaw_offset[(offsetof(Kamakura_Indoor, mochiYaw) == 0x1D8) ? 1 : -1];
typedef char igloo_actor_size[(sizeof(Kamakura_Indoor) == 0x200) ? 1 : -1];
#endif
/* GC aKI_mochi_collision_info and mochi_pos use the same dimensions and position. */
extern f32 D_80A81234_jp[4];
extern xyz_t D_80A81244_jp;

#include "overlays/gamestates/ovl_play/m_play.h"

void Kamakura_Indoor_Actor_ct(Actor* thisx, Game_Play* game_play);
void Kamakura_Indoor_Actor_dt(Actor* thisx, Game_Play* game_play);
void Kamakura_Indoor_Actor_move(Actor* thisx, Game_Play* game_play);
void Kamakura_Indoor_Actor_draw(Actor* thisx, Game_Play* game_play);

extern void func_80A80440_jp(Actor*, Game_Play*), func_80A801C8_jp(Actor*, Game_Play*), func_80A806B8_jp(Actor*, Game_Play*);
Gfx* func_80A80370_jp(u8 r, u8 g, u8 b, u8 a, u8 f, u8 er, u8 eg, u8 eb, u8 ea, Game_Play* play);

#if 0
ActorProfile Kamakura_Indoor_Profile = {
    /* */ ACTOR_KAMAKURA_INDOOR,
    /* */ ACTOR_PART_5,
    /* */ ACTOR_FLAG_10 | ACTOR_FLAG_20,
    /* */ 0x0000,
    /* */ OBJECT_22,
    /* */ sizeof(Kamakura_Indoor),
    /* */ Kamakura_Indoor_Actor_ct,
    /* */ Kamakura_Indoor_Actor_dt,
    /* */ Kamakura_Indoor_Actor_move,
    /* */ Kamakura_Indoor_Actor_draw,
    /* */ NULL,
};
#endif

// clang-format off
void Kamakura_Indoor_Actor_ct(Actor* thisx, Game_Play* game_play UNUSED) {
    Kamakura_Indoor* this = (Kamakura_Indoor*)thisx;

    this->mochiPosition = D_80A81244_jp;
    this->mochiPreviousPosition = D_80A81244_jp;
    this->mochiYaw = 0;
    this->mochiCollisionId = mCoBG_RegistMoveBg(this->mochiCollisionState, &this->mochiPosition,
        &this->mochiPreviousPosition, &this->mochiYaw, 35.0f, D_80A81234_jp,
        0, 0, 0, 6, 7, 100.0f);
}

void Kamakura_Indoor_Actor_dt(Actor* thisx, Game_Play* game_play UNUSED) {
    Kamakura_Indoor* this = (Kamakura_Indoor*)thisx;
    mCoBG_CrossOffMoveBg(this->mochiCollisionId, thisx);
}
// clang-format on

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/actors/ovl_Kamakura_Indoor/ac_kamakura_indoor/func_80A801C8_jp.s")

Gfx* func_80A80370_jp(u8 r, u8 g, u8 b, u8 a, u8 f, u8 er, u8 eg, u8 eb, u8 ea, Game_Play* play) {
    Gfx* gfx = GRAPH_ALLOC(play->state.gfxCtx, sizeof(Gfx) * 4);
    if (gfx != NULL) {
        gDPPipeSync(&gfx[0]);
        gDPSetPrimColor(&gfx[1], 0, f, r, g, b, a);
        gDPSetEnvColor(&gfx[2], er, eg, eb, ea);
        gSPEndDisplayList(&gfx[3]);
        return gfx;
    }
    return NULL;
}

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/actors/ovl_Kamakura_Indoor/ac_kamakura_indoor/func_80A80440_jp.s")

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/actors/ovl_Kamakura_Indoor/ac_kamakura_indoor/func_80A806B8_jp.s")

// clang-format off
void Kamakura_Indoor_Actor_draw(Actor* thisx, Game_Play* play) {
    func_80A80440_jp(thisx, play);
    func_80A801C8_jp(thisx, play);
    func_80A806B8_jp(thisx, play);
}
// clang-format on

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/actors/ovl_Kamakura_Indoor/ac_kamakura_indoor/func_80A80804_jp.s")

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/actors/ovl_Kamakura_Indoor/ac_kamakura_indoor/func_80A80A9C_jp.s")

// clang-format off
#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/actors/ovl_Kamakura_Indoor/ac_kamakura_indoor/Kamakura_Indoor_Actor_move.s")
// clang-format on
