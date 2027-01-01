#include "global.h"
#include "m_rcp.h"
#include "sys_matrix.h"
#include "overlays/actors/ovl_My_Room/ac_my_room.h"
#include "overlays/gamestates/ovl_play/m_play.h"

extern Gfx D_6000C00[];
extern Gfx D_6000D50[];

/* Native opaque room-object renderer. */
void func_80AAB1D0_jp(FurnitureActor* furniture, Actor* room, Game_Play* play, u8* data) {
    OPEN_DISPS(play->state.gfxCtx);
    _texture_z_light_fog_prim(play->state.gfxCtx);
    gSPMatrix(POLY_OPA_DISP++, _Matrix_to_Mtx_new(play->state.gfxCtx),
              G_MTX_NOPUSH | G_MTX_LOAD | G_MTX_MODELVIEW);
    gSPDisplayList(POLY_OPA_DISP++, D_6000C00);
    gSPDisplayList(POLY_OPA_DISP++, D_6000D50);
    CLOSE_DISPS(play->state.gfxCtx);
}
