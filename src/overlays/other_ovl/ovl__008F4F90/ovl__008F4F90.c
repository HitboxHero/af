#include "global.h"
#include "ef_effect_overlay.h"
#include "m_lib.h"

/* GameCube visual-effect counterpart: ef_ase_ch. Native values retained. */
void func_80A2D4F0_jp(xyz_t* velocity) {
    EC->random_first_speed_proc(velocity, 5.4f, 180.0f, 0.0f);
}

/* GameCube visual-effect counterpart: ef_ase_ch. Native values retained. */
void func_80A2D52C_jp(xyz_t* acceleration) {
    acceleration->x = 0.0f;
    acceleration->y = -0.2299999893f;
    acceleration->z = 0.0f;
}

/* GameCube visual-effect counterpart: ef_ase_ch. Native values retained. */
void func_80A2D54C_jp(xyz_t pos, s32 prio, s16 angle,
                      Game_Play* play, u16 item_name,
                      s16 arg0, s16 arg1) {
    EC->make(0x09, pos, NULL, play, NULL,
             item_name, prio, 0, 0);
}

extern void func_80A2D4F0_jp(xyz_t*);
extern void func_80A2D52C_jp(xyz_t*);
/* GameCube visual-effect counterpart: ef_ase_ch. Native values retained. */
void func_80A2D5D4_jp(EffectInstance* e, Game_Play* play,
                      void* ct_arg) {
    e->timer = 10;

    func_80A2D4F0_jp(&e->velocity);
    func_80A2D52C_jp(&e->acceleration);

    e->scale.x = 0.0027f;
    e->scale.y = 0.0027f;
    e->scale.z = 0.0027f;
}

/* GameCube visual-effect counterpart: ef_ase_ch. Native values retained. */
void func_80A2D630_jp(EffectInstance* e, Game_Play* play) {
    xyz_t_add(&e->velocity, &e->acceleration, &e->velocity);
    xyz_t_add(&e->position, &e->velocity, &e->position);
}

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/other_ovl/ovl__008F4F90/ovl__008F4F90/func_80A2D680_jp.s")
