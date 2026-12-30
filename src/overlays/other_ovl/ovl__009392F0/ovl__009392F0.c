#include "global.h"
#include "m_lib.h"
#include "src/overlays/actors/ovl_My_Room/ac_my_room.h"
#include "m_common_data.h"
#include "src/overlays/gamestates/ovl_play/m_play.h"

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/other_ovl/ovl__009392F0/ovl__009392F0/func_80A79050_jp.s")

void func_80A79060_jp(FurnitureActor* furniture, Actor* room, Game_Play* play, u8* data UNUSED) {
    MyRoomClip* clip = common_data.clip.myRoomClip;
    if (clip != NULL) {
        clip->emuInteraction(furniture, (My_Room*)room, play, 3);
    }
}

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/other_ovl/ovl__009392F0/ovl__009392F0/func_80A7909C_jp.s")

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/other_ovl/ovl__009392F0/ovl__009392F0/func_80A790B4_jp.s")
