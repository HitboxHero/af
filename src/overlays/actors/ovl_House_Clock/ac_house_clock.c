#include "ac_house_clock.h"
#include "m_actor_dlftbls.h"
#include "m_object.h"
#include "m_malloc.h"
#include "overlays/gamestates/ovl_play/m_play.h"

void House_Clock_Actor_ct(Actor* thisx, Game_Play* game_play);
void House_Clock_Actor_dt(Actor* thisx, Game_Play* game_play);
void House_Clock_Actor_move(Actor* thisx, Game_Play* game_play);
void House_Clock_Actor_draw(Actor* thisx, Game_Play* game_play);

#if 0
ActorProfile House_Clock_Profile = {
    /* */ ACTOR_HOUSE_CLOCK,
    /* */ ACTOR_PART_5,
    /* */ ACTOR_FLAG_10 | ACTOR_FLAG_20,
    /* */ 0x0000,
    /* */ GAMEPLAY_KEEP,
    /* */ sizeof(House_Clock),
    /* */ House_Clock_Actor_ct,
    /* */ House_Clock_Actor_dt,
    /* */ House_Clock_Actor_move,
    /* */ House_Clock_Actor_draw,
    /* */ NULL,
};
#endif

void func_80A90B70_jp(Actor* thisx UNUSED, Game_Play* game_play UNUSED) {
}

void func_80A90B80_jp(Actor* thisx UNUSED, Game_Play* game_play UNUSED) {
}

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/actors/ovl_House_Clock/ac_house_clock/func_80A90B90_jp.s")

s32 func_80A90CAC_jp(s16 index) {
    extern uintptr_t D_80A91550_jp[][2];

    return D_80A91550_jp[index][1] - D_80A91550_jp[index][0] - 8;
}

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/actors/ovl_House_Clock/ac_house_clock/func_80A90CE0_jp.s")

uintptr_t func_80A90D14_jp(s16 index) {
    extern uintptr_t func_80A90CE0_jp(s16);
    extern u8 D_13EC000[];

    return func_80A90CE0_jp(index) + (uintptr_t)D_13EC000;
}

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/actors/ovl_House_Clock/ac_house_clock/func_80A90D4C_jp.s")

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/actors/ovl_House_Clock/ac_house_clock/func_80A90DCC_jp.s")

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/actors/ovl_House_Clock/ac_house_clock/House_Clock_Actor_ct.s")

void House_Clock_Actor_dt(Actor* thisx, Game_Play* game_play UNUSED) {
    House_Clock* clock = (House_Clock*)thisx;

    if (clock->bank != NULL) {
        zelda_free(clock->bank);
    }
}

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/actors/ovl_House_Clock/ac_house_clock/func_80A90F80_jp.s")

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/actors/ovl_House_Clock/ac_house_clock/func_80A9101C_jp.s")

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/actors/ovl_House_Clock/ac_house_clock/func_80A9106C_jp.s")

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/actors/ovl_House_Clock/ac_house_clock/func_80A912A8_jp.s")

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/actors/ovl_House_Clock/ac_house_clock/House_Clock_Actor_draw.s")

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/actors/ovl_House_Clock/ac_house_clock/func_80A9140C_jp.s")

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/actors/ovl_House_Clock/ac_house_clock/House_Clock_Actor_move.s")
