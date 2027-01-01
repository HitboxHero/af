#include "global.h"
#include "gfx.h"
#include "src/overlays/actors/ovl_My_Room/ac_my_room.h"
#include "src/overlays/gamestates/ovl_play/m_play.h"
#include "m_actor.h"

extern Gfx D_6000D00[];



/* GameCube aKobMasterSword_mv; static furniture requires no movement. */
void func_80A44640_jp(FurnitureActor* furniture, Actor* room, Game_Play* play, u8* data) {
}

/* GameCube aKobMasterSword01_dw. Native position and lighting fields. */
void func_80A44658_jp(FurnitureActor* furniture, Actor* room, Game* game, u8* data) {
    Game_Play* play = (Game_Play*)game;
    xyz_t lightDir;
    /* The room dispatcher uses this field as the furniture world position. */
    xyz_t pos = furniture->soundPosition;

    lightDir.x = play->kankyo.sunLight.lights.diffuse.x;
    lightDir.y = play->kankyo.sunLight.lights.diffuse.y;
    lightDir.z = play->kankyo.sunLight.lights.diffuse.z;

    pos.y += 300.0f;

    OPEN_DISPS(game->gfxCtx);
    gDPPipeSync(POLY_OPA_DISP++);
    HiliteReflect_init(&pos, &play->view.eye, &lightDir, game->gfxCtx);
    gSPDisplayList(POLY_OPA_DISP++, D_6000D00);
    CLOSE_DISPS(game->gfxCtx);
}
