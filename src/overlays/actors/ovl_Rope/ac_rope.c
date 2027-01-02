#include "ac_rope.h"
#include "m_lib.h"
#include "m_actor_dlftbls.h"
#include "m_object.h"
#include "m_event.h"
#include "m_rcp.h"
#include "overlays/gamestates/ovl_play/m_play.h"

void aRP_actor_ct(Actor* thisx, Game_Play* game_play);
void aRP_actor_dt(Actor* thisx, Game_Play* game_play);
void aRP_actor_draw(Actor* thisx, Game_Play* game_play);

#if 0
ActorProfile Rope_Profile = {
    /* */ ACTOR_ROPE,
    /* */ ACTOR_PART_4,
    /* */ ACTOR_FLAG_10 | ACTOR_FLAG_20,
    /* */ 0x0000,
    /* */ OBJECT_394,
    /* */ sizeof(Rope),
    /* */ aRP_actor_ct,
    /* */ aRP_actor_dt,
    /* */ (void*)none_proc1,
    /* */ aRP_actor_draw,
    /* */ NULL,
};
#endif

void aRP_actor_ct(Actor* thisx, Game_Play* game_play UNUSED) {
    xyz_t world;
    s32 i;

    mFI_Wpos2UtCenterWpos(&world, thisx->world.pos);
    world.x -= 40.0f;
    for (i = 0; i < 3; i++) {
        mCoBG_SetPlussOffset(world, 2, 100);
        world.x += 40.0f;
    }
}

void aRP_actor_dt(Actor* thisx, Game_Play* game_play UNUSED) {
    xyz_t world;
    s32 i;

    mFI_Wpos2UtCenterWpos(&world, thisx->world.pos);
    world.x -= 40.0f;
    for (i = 0; i < 3; i++) {
        mCoBG_SetPlussOffset(world, 0, 100);
        world.x += 40.0f;
    }
}

extern Vtx D_6000000[];

extern u8 D_8096DBC4_jp[60];

void func_8096D920_jp(Vtx* dst) {
    Vtx* src;
    u8* flag;
    s32 i;
    s32 displacement;

    flag = D_8096DBC4_jp;

    displacement =
        *(f32*)mEv_get_save_area(9, 9) * 100.0f;

    src = Lib_SegmentedToVirtual(D_6000000);

    for (i = 0; i < 60; i++) {
        *dst = *src;

        if (*flag == 1) {
            dst->v.ob[0] = src->v.ob[0] + displacement;
        } else {
            dst->v.ob[0] = src->v.ob[0];
        }

        src++;
        dst++;
        flag++;
    }
}

extern Gfx kasa_umb15_model[];
extern Gfx D_6000900[];

void aRP_actor_draw(Actor* thisx UNUSED, Game_Play* game_play) {
    GraphicsContext* gfx = game_play->state.gfxCtx;
    Vtx* vertices;

    _texture_z_light_fog_prim_npc(gfx);
    vertices = GRAPH_ALLOC(gfx, 60 * sizeof(Vtx));
    if (vertices != NULL) {
        func_8096D920_jp(vertices);
    } else {
        vertices = Lib_SegmentedToVirtual(D_6000000);
    }

    OPEN_POLY_OPA_DISP(gfx);
    gSPMatrix(__polyOpa++, _Matrix_to_Mtx_new(gfx), G_MTX_NOPUSH | G_MTX_LOAD | G_MTX_MODELVIEW);
    gSPSegment(__polyOpa++, 8, vertices);
    gSPDisplayList(__polyOpa++, kasa_umb15_model);
    CLOSE_POLY_OPA_DISP(gfx);

    _texture_z_light_fog_prim_shadow(gfx);
    OPEN_SHADOW_DISP(gfx);
    gSPMatrix(__shadow_gfx++, _Matrix_to_Mtx_new(gfx), G_MTX_NOPUSH | G_MTX_LOAD | G_MTX_MODELVIEW);
    gSPDisplayList(__shadow_gfx++, D_6000900);
    CLOSE_SHADOW_DISP(gfx);
}
