#include "global.h"
#include "m_lib.h"
#include "src/overlays/actors/ovl_My_Room/ac_my_room.h"
#include "m_common_data.h"
#include "src/overlays/gamestates/ovl_play/m_play.h"

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/other_ovl/ovl__0096B230/ovl__0096B230/func_80AAB0C0_jp.s")

void func_80AAB0D0_jp(FurnitureActor* furniture, Actor* room, Game_Play* play, u8* data UNUSED) {
    MyRoomClip* clip = common_data.clip.myRoomClip;
    if (clip != NULL) {
        clip->emuInteraction(furniture, (My_Room*)room, play, 7);
    }
}

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/other_ovl/ovl__0096B230/ovl__0096B230/func_80AAB10C_jp.s")

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/other_ovl/ovl__0096B230/ovl__0096B230/func_80AAB124_jp.s")
