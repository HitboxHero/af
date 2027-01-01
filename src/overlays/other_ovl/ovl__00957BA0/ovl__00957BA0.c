#include "global.h"
#include "gfx.h"
#include "m_std_dma.h"
#include "src/overlays/actors/ovl_My_Room/ac_my_room.h"
#include "src/overlays/gamestates/ovl_play/m_play.h"

typedef struct {
    RomOffset start;
    RomOffset end;
    Gfx* opaque;
    Gfx* trans;
} UmbrellaFurnitureData;

extern UmbrellaFurnitureData D_80A97AB0_jp[32];
extern u8 D_6000000[];
extern u8 D_13F3000[];



/* GameCube aFU_ct. No native constructor work is required. */
void func_80A97930_jp(FurnitureActor* this, u8* data) {
}

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/other_ovl/ovl__00957BA0/ovl__00957BA0/func_80A97940_jp.s")

/* GameCube aFU_mv. Umbrellas are static furniture. */
void func_80A97A04_jp(FurnitureActor* this, Actor* myRoomActor, Game_Play* play, u8* data) {
}

/* GameCube aFU_dt. */
void func_80A97A1C_jp(FurnitureActor* this, u8* data) {
}

/* GameCube aFU_dma counterpart; native N64 payload offsets. */
void func_80A97A2C_jp(u16 name, u8* data) {
    UmbrellaFurnitureData* entry = &D_80A97AB0_jp[((name - 0x1CA8) >> 2) & 0x1F];
    RomOffset offset = entry->start - (RomOffset)D_6000000 + 8;

    s32 size = entry->end - entry->start - 8;
    DmaMgr_RequestSyncDebug(data, offset + (RomOffset)D_13F3000,
                            size,
                            "../ac_fumbrella.c", 199);
}
