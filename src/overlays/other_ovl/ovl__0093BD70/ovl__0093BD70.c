#include "global.h"
#include "gfx.h"
#include "m_std_dma.h"
#include "src/overlays/actors/ovl_My_Room/ac_my_room.h"
#include "src/overlays/gamestates/ovl_play/m_play.h"
#include "m_player_lib.h"

extern Gfx kasa_umb08_model[];
extern u8 D_13EB000[], D_13EBE00[];



/* GameCube aFmanekin_ct. The original constructor does no work. */
void func_80A7BAD0_jp(FurnitureActor* this, u8* data) {
}

/* GameCube aFmanekin_dw; native model and segment addresses. */
void func_80A7BAE0_jp(FurnitureActor* this, Actor* myRoomActor, Game_Play* play, u8* data) {
    GraphicsContext* gfxCtx = play->state.gfxCtx;

    OPEN_DISPS(gfxCtx);
    gSPSegment(POLY_OPA_DISP++, 6, data + 0x220);
    gSPSegment(POLY_OPA_DISP++, 8, data);
    gSPSegment(POLY_OPA_DISP++, 9, data + 0x200);
    gSPDisplayList(POLY_OPA_DISP++, kasa_umb08_model);
    CLOSE_DISPS(gfxCtx);
}

/* GameCube aFmanekin_mv. */
void func_80A7BB70_jp(FurnitureActor* this, Actor* myRoomActor, Game_Play* play, u8* data) {
}

/* GameCube aFmanekin_dt. */
void func_80A7BB88_jp(FurnitureActor* this, u8* data) {
}

/* GameCube aFmanekin_dma; native N64 clothing ID range and model DMA. */
void func_80A7BB98_jp(u16 name, u8* data) {
    mPlib_Load_PlayerTexAndPallet(data, data + 0x200,
                                 name >= 0x17AC && name < 0x1BA8 ? (name - 0x17AC) >> 2 : 0);
    DmaMgr_RequestSyncDebug(data + 0x220, (RomOffset)D_13EB000,
                            D_13EBE00 - D_13EB000, "../ac_fmanekin.c", 0x90);
}
