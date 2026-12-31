#include "global.h"
#include "m_collision_bg.h"
#include "ef_effect_overlay.h"
#include "m_lib.h"
#include "sys_matrix.h"
#include "683030.h"

void func_80A55270_jp(xyz_t pos, s32 prio, s16 angle,
                      Game_Play* play, u16 item_name,
                      s16 arg0, s16 arg1) {
    EC->make(0x3C, pos, NULL, play, &angle,
             item_name, prio, arg0, arg1);
}

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/other_ovl/ovl__0091CD10/ovl__0091CD10/func_80A55304_jp.s")

extern u32 func_80070D28_jp(xyz_t pos, s8* cantDig);
extern s32 func_8007620C_jp(u32 attribute);

void func_80A55508_jp(EffectInstance* e, Game_Play* play) {
    if (e->specific[0] == 0) {
        e->offset.z = e->offset.y;
        e->offset.y = mCoBG_GetBgY_AngleS_FromWpos(NULL, e->position, 0.0f) + 3.0f;
        e->offset.x = e->position.y;
        xyz_t_add(&e->velocity, &e->acceleration, &e->velocity);
        xyz_t_add(&e->position, &e->velocity, &e->position);
    }

    if ((e->position.y <= e->offset.y && e->offset.x > e->offset.y) ||
        (e->offset.y > e->offset.x && e->offset.z <= e->offset.x)) {
        if (e->position.y - e->offset.y > e->velocity.y) {
            if (e->specific[0] == 0) {
                u32 attr = func_80070D28_jp(e->position, NULL);
                if (func_8007620C_jp(attr)) {
                    xyz_t pos = e->position;
                    pos.y = mCoBG_GetWaterHeight_File(e->position, "../ef_yukidama.c", 215);
                    pos.z += 14.0f;
                    EC->spawn(0x45, pos, e->prio, 0, &play->state, e->item_name, 2, 0);
                }
            }
            e->position.y = e->offset.y;
        }
        if (e->specific[1] == 1) {
            if (e->specific[0] < 3) {
                e->specific[0]++;
                e->specific[1] = 0;
            } else {
                e->timer = 0;
            }
        } else {
            e->specific[1] = 1;
        }
    }
}

extern void* D_80A558EC_jp[];
extern Gfx D_6016278[];
extern void _texture_z_light_fog_prim_xlu(GraphicsContext* gfxCtx);

void func_80A55770_jp(EffectInstance* e, Game_Play* play) {
    e->scale.y = e->scale.z = e->scale.x = EC->calc_adjust_proc(e->timer, 5, 15, 0.0035f, 0.007f);
    _texture_z_light_fog_prim_xlu(play->state.gfxCtx);
    OPEN_DISPS(play->state.gfxCtx);
    EC->auto_matrix_xlu_proc(&play->state, &e->position, &e->scale);
    gSPSegment(POLY_XLU_DISP++, 8, Lib_SegmentedToVirtual(D_80A558EC_jp[e->specific[0]]));
    gSPDisplayList(POLY_XLU_DISP++, D_6016278);
    CLOSE_DISPS(play->state.gfxCtx);
}
