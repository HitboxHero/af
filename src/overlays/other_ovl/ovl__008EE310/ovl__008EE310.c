#include "global.h"
#include "overlays/actors/player_actor/m_player.h"
#include "m_player_lib.h"
#include "m_lib.h"
#include "ef_effect_overlay.h"
#include "m_collision_bg.h"
#include "m_rcp.h"
#include "sys_matrix.h"


void func_80A26870_jp(xyz_t pos, s32 prio, s16 angle,
                      Game* game, u16 item_name,
                      s16 arg0, s16 arg1) {
    Game_Play* play = (Game_Play*)game;
    Player* player = get_player_actor_withoutCheck(play);

    pos.x += player->actor.world.pos.x + 30.0f * sin_s(angle);
    pos.z += player->actor.world.pos.z + 30.0f * cos_s(angle);
    pos.x *= 0.5f;
    pos.z *= 0.5f;

    EC->make(0x53, pos, NULL, play, &angle,
             item_name, prio, arg0, arg1);
}

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/other_ovl/ovl__008EE310/ovl__008EE310/func_80A26988_jp.s")

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/other_ovl/ovl__008EE310/ovl__008EE310/func_80A26D5C_jp.s")

extern Gfx D_6003490[];
extern Gfx D_6003608[];
extern Gfx D_60036F8[];

void func_80A26F1C_jp(EffectInstance* e, Game_Play* play) {
    OPEN_DISPS(play->state.gfxCtx);

    _texture_z_light_fog_prim_xlu(play->state.gfxCtx);
    Matrix_translate(e->position.x, e->position.y,
                     e->position.z, MTXMODE_NEW);
    Matrix_RotateY(e->specific[0], MTXMODE_APPLY);
    Matrix_RotateX(e->specific[1], MTXMODE_APPLY);
    Matrix_scale(e->scale.x, e->scale.y, e->scale.z,
                 MTXMODE_APPLY);

    gSPMatrix(POLY_XLU_DISP++,
              _Matrix_to_Mtx_new(play->state.gfxCtx),
              G_MTX_NOPUSH | G_MTX_LOAD | G_MTX_MODELVIEW);

    if (e->specific[4] == 0) {
        u8 alpha = (s32)EC->calc_adjust_proc(
            e->timer, 0, 5, 0.0f, 255.0f);
        gDPSetPrimColor(POLY_XLU_DISP++, 0, 255,
                        255, 255, 255, alpha);
    } else {
        gDPSetPrimColor(POLY_XLU_DISP++, 0, 255,
                        255, 255, 255, 255);
    }

    switch (*(u16*)&e->arg0) {
        case mCoBG_ATTRIBUTE_GRASS0:
        case mCoBG_ATTRIBUTE_GRASS1:
        case mCoBG_ATTRIBUTE_GRASS2:
            if (e->specific[4] == 0) {
                gSPDisplayList(POLY_XLU_DISP++, D_6003490);
            } else {
                gSPDisplayList(POLY_XLU_DISP++, D_6003608);
            }
            break;

        case mCoBG_ATTRIBUTE_WAVE:
        case mCoBG_ATTRIBUTE_SAND:
            gSPDisplayList(POLY_XLU_DISP++, D_60036F8);
            break;

        default:
            gSPDisplayList(POLY_XLU_DISP++, D_6003608);
            break;
    }

    CLOSE_DISPS(play->state.gfxCtx);
}
