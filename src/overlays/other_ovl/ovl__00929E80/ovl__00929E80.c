#include "global.h"
#include "m_lib.h"
#include "src/overlays/actors/ovl_My_Room/ac_my_room.h"
#include "m_common_data.h"
#include "src/overlays/gamestates/ovl_play/m_play.h"
#include "m_rcp.h"
#include "sys_matrix.h"

// Segment 6 denotes offsets within the current furniture object.
extern Gfx D_6000C50[];

void func_80A69BE0_jp(FurnitureActor* this UNUSED,
                      Actor* myRoomActor UNUSED,
                      Game_Play* game_play,
                      u8* data UNUSED) {
    OPEN_DISPS(game_play->state.gfxCtx);

    _texture_z_light_fog_prim(game_play->state.gfxCtx);
    gSPMatrix(POLY_OPA_DISP++,
              _Matrix_to_Mtx_new(game_play->state.gfxCtx),
              G_MTX_NOPUSH | G_MTX_LOAD | G_MTX_MODELVIEW);
    gSPDisplayList(POLY_OPA_DISP++, D_6000C50);

    CLOSE_DISPS(game_play->state.gfxCtx);
}
