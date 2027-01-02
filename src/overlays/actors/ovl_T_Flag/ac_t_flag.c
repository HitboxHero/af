#include "ac_t_flag.h"
#include "m_lib.h"
#include "libc/stddef.h"
#include "sys_math_atan.h"
#include "m_actor_dlftbls.h"
#include "m_object.h"
#include "overlays/gamestates/ovl_play/m_play.h"

#ifndef CC_CHECK
typedef char T_Flag_swayAngle_offset_check[(offsetof(T_Flag, swayAngle) == 0x1C8) ? 1 : -1];
typedef char T_Flag_swayVelocity_offset_check[(offsetof(T_Flag, swayVelocity) == 0x1CA) ? 1 : -1];
typedef char T_Flag_positionInitialized_offset_check[(offsetof(T_Flag, positionInitialized) == 0x1CC) ? 1 : -1];
typedef char T_Flag_previousPosition_offset_check[(offsetof(T_Flag, previousPosition) == 0x1D0) ? 1 : -1];
#endif


void aTFL_actor_draw(Actor* thisx, Game_Play* game_play);

#if 0
ActorProfile T_Flag_Profile = {
    /* */ ACTOR_T_FLAG,
    /* */ ACTOR_PART_4,
    /* */ ACTOR_FLAG_10 | ACTOR_FLAG_20,
    /* */ 0x0000,
    /* */ OBJECT_6,
    /* */ sizeof(T_Flag),
    /* */ (void*)none_proc1,
    /* */ (void*)none_proc1,
    /* */ (void*)none_proc1,
    /* */ aTFL_actor_draw,
    /* */ NULL,
};
#endif

void func_80A207B0_jp(s16* angle, s16 target, s16* velocity, s16 limit) {
    if (target < *angle) {
        *velocity -= 0x1E0;
        if (*velocity < -limit) {
            *velocity = -limit;
        }
    } else {
        *velocity += 0x1E0;
        if (*velocity > limit) {
            *velocity = limit;
        }
    }
    *angle += *velocity;
}

extern xyz_t D_80A20C04_jp;
extern Vtx D_6000000[];
void func_80A2083C_jp(Vtx* vertices, T_Flag* flag) {
    f32 cosine;
    s16 target = 0;
    xyz_t pos;
    f32 sine;
    s16 x;
    s16 y;

    if (flag->tool.initMatrix == 1) {
        Matrix_put(&flag->tool.matrixWork);
        Matrix_translate(0.0f, 0.0f, 48.1f, MTXMODE_APPLY);
        Matrix_Position(&D_80A20C04_jp, &pos);
        if (flag->positionInitialized == 0) {
            xyz_t_move(&flag->previousPosition, &pos);
            flag->positionInitialized = 1;
        } else {
            f32 dx = pos.x - flag->previousPosition.x;
            f32 dy = pos.y - flag->previousPosition.y;
            target = atans_table(dy, -dx);
            xyz_t_move(&flag->previousPosition, &pos);
        }
    }
    mem_copy((u8*)vertices, Lib_SegmentedToVirtual(D_6000000), 15 * sizeof(Vtx));
    func_80A207B0_jp(&flag->swayAngle, target, &flag->swayVelocity, 0x9C4);
    cosine = cos_s(flag->swayAngle);
    x = vertices[9].v.ob[0] * cosine;
    sine = sin_s(flag->swayAngle);
    y = vertices[9].v.ob[0] * sine;
    vertices[9].v.ob[0] = x;
    vertices[9].v.ob[1] = y;
    vertices[12].v.ob[0] = x;
    vertices[12].v.ob[1] = y;
    cosine = cos_s(flag->swayAngle);
    x = vertices[10].v.ob[0] * cosine;
    sine = sin_s(flag->swayAngle);
    y = vertices[10].v.ob[0] * sine;
    vertices[10].v.ob[0] = x;
    vertices[11].v.ob[0] = x;
    vertices[10].v.ob[1] = y;
    vertices[11].v.ob[1] = y;
}

#include "gfx.h"
#include "m_rcp.h"
#include "sys_matrix.h"
#include "evw_anime.h"

extern Gfx tol_hata_e_model[];
extern Gfx D_60001A0[];
extern EvwAnimeData tol_hata_01_evw_anime[];

void aTFL_actor_draw(Actor* thisx, Game_Play* play) {
    T_Flag* flag = (T_Flag*)thisx;
    Game* game = &play->state;
    GraphicsContext* gfx = game->gfxCtx;
    Vtx* vertices;

    vertices = GRAPH_ALLOC(gfx, 15 * sizeof(Vtx));
    if (vertices != NULL) {
        func_80A2083C_jp(vertices, flag);
    } else {
        vertices = Lib_SegmentedToVirtual(D_6000000);
    }

    if (flag->tool.initMatrix == 1) {
        Matrix_put(&flag->tool.matrixWork);
        Matrix_Position(&D_80A20C04_jp, &flag->tool.actor.world.pos);
        flag->tool.initMatrix = 0;
    } else {
        Matrix_translate(flag->tool.actor.world.pos.x, flag->tool.actor.world.pos.y,
                         flag->tool.actor.world.pos.z, MTXMODE_NEW);
        Matrix_scale(0.01f, 0.01f, 0.01f, MTXMODE_APPLY);
    }

    _texture_z_light_fog_prim_npc(gfx);
    OPEN_POLY_OPA_DISP(gfx);
    gSPMatrix(__polyOpa++, _Matrix_to_Mtx_new(gfx), G_MTX_NOPUSH | G_MTX_LOAD | G_MTX_MODELVIEW);
    gSPDisplayList(__polyOpa++, tol_hata_e_model);
    CLOSE_POLY_OPA_DISP(gfx);

    Evw_Anime_Set(game, Lib_SegmentedToVirtual(tol_hata_01_evw_anime));
    _texture_z_light_fog_prim_xlu(gfx);
    OPEN_POLY_XLU_DISP(gfx);
    gSPMatrix(__polyXlu++, _Matrix_to_Mtx_new(gfx), G_MTX_NOPUSH | G_MTX_LOAD | G_MTX_MODELVIEW);
    gSPSegment(__polyXlu++, 10, vertices);
    gSPDisplayList(__polyXlu++, D_60001A0);
    CLOSE_POLY_XLU_DISP(gfx);
}
