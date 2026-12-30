#include "global.h"
#include "m_lib.h"
#include "src/overlays/actors/ovl_My_Room/ac_my_room.h"
#include "m_common_data.h"
#include "src/overlays/gamestates/ovl_play/m_play.h"

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/other_ovl/ovl__009391E0/ovl__009391E0/func_80A78F40_jp.s")

void func_80A78F50_jp(FurnitureActor* furniture, Actor* room, Game_Play* play, u8* data UNUSED) {
    MyRoomClip* clip = common_data.clip.myRoomClip;
    if (clip != NULL) {
        clip->emuInteraction(furniture, (My_Room*)room, play, 2);
    }
}

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/other_ovl/ovl__009391E0/ovl__009391E0/func_80A78F8C_jp.s")

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/other_ovl/ovl__009391E0/ovl__009391E0/func_80A78FA4_jp.s")
