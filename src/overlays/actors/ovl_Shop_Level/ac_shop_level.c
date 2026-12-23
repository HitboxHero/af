#include "ac_shop_level.h"
#include "m_actor_dlftbls.h"
#include "m_object.h"
#include "overlays/gamestates/ovl_play/m_play.h"

void Shop_Level_Actor_ct(Actor* thisx, Game_Play* game_play);
void Shop_Level_Actor_dt(Actor* thisx, Game_Play* game_play);
void Shop_Level_Actor_move(Actor* thisx, Game_Play* game_play);
void Shop_Level_Actor_draw(Actor* thisx, Game_Play* game_play);

#include "m_common_data.h"
#include "m_player_lib.h"

extern s32 func_800C2578_jp(void);
extern void func_8007D25C_jp(u32);
extern void func_8007D2B8_jp(u32);
extern void func_80958B38_jp(Actor*, Game_Play*);
extern void func_80958EA4_jp(Actor*, Game_Play*, u8);
void func_80958F70_jp(void);

#if 0
ActorProfile Shop_Level_Profile = {
    /* */ ACTOR_SHOP_LEVEL,
    /* */ ACTOR_PART_7,
    /* */ ACTOR_FLAG_10 | ACTOR_FLAG_20 | ACTOR_FLAG_20000000,
    /* */ 0x0000,
    /* */ GAMEPLAY_KEEP,
    /* */ sizeof(Shop_Level),
    /* */ Shop_Level_Actor_ct,
    /* */ Shop_Level_Actor_dt,
    /* */ Shop_Level_Actor_move,
    /* */ Shop_Level_Actor_draw,
    /* */ NULL,
};
#endif

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/actors/ovl_Shop_Level/ac_shop_level/func_809583B0_jp.s")

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/actors/ovl_Shop_Level/ac_shop_level/func_809585F4_jp.s")

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/actors/ovl_Shop_Level/ac_shop_level/func_809586FC_jp.s")

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/actors/ovl_Shop_Level/ac_shop_level/func_80958824_jp.s")

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/actors/ovl_Shop_Level/ac_shop_level/func_809588D4_jp.s")

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/actors/ovl_Shop_Level/ac_shop_level/Shop_Level_Actor_ct.s")

void Shop_Level_Actor_dt(Actor* thisx UNUSED, Game_Play* game_play UNUSED) {
}

void Shop_Level_Actor_draw(Actor* thisx UNUSED, Game_Play* game_play UNUSED) {
}

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/actors/ovl_Shop_Level/ac_shop_level/func_80958B38_jp.s")

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/actors/ovl_Shop_Level/ac_shop_level/func_80958EA4_jp.s")

/* Report the native shop-open state to the event system. */
void func_80958F70_jp(void) {
    if (func_800C2578_jp() == 2) {
        func_8007D25C_jp(0xA0000003);
    } else {
        func_8007D2B8_jp(0xA0000003);
    }
}

void Shop_Level_Actor_move(Actor* thisx, Game_Play* play) {
    Actor* player = (Actor*)get_player_actor_withoutCheck(play);
    xyz_t* pos;
    if (player != NULL) {
        pos = &player->world.pos;
    } else {
        pos = &thisx->world.pos;
    }
    thisx->world.pos = *pos;
    func_80958B38_jp(thisx, play);
    func_80958EA4_jp(thisx, play, 6);
    func_80958F70_jp();
}
