#include "ac_psnowman.h"
#include "m_collision_bg.h"
#include "m_roll_lib.h"
#include "m_snowman.h"
#include "m_field_info.h"
extern void func_80972564_jp(Psnowman*, struct Game_Play*);
extern void func_800BC830_jp(xyz_t);
#include "m_demo.h"
#include "m_player_lib.h"

#define aPSM_set_talk_info func_80972528_jp
#include "m_actor_dlftbls.h"
#include "m_object.h"
#include "overlays/gamestates/ovl_play/m_play.h"

void aPSM_actor_ct(Actor* thisx, Game_Play* game_play);
void aPSM_actor_dt(Actor* thisx, Game_Play* game_play);
void aPSM_actor_move(Actor* thisx, Game_Play* game_play);
void aPSM_actor_draw(Actor* thisx, Game_Play* game_play);

#if 0
ActorProfile Psnowman_Profile = {
    /* */ ACTOR_PSNOWMAN,
    /* */ ACTOR_PART_4,
    /* */ 0,
    /* */ 0xA008,
    /* */ OBJECT_25,
    /* */ sizeof(Psnowman),
    /* */ aPSM_actor_ct,
    /* */ aPSM_actor_dt,
    /* */ aPSM_actor_move,
    /* */ aPSM_actor_draw,
    /* */ NULL,
};
#endif

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/actors/ovl_Psnowman/ac_psnowman/aPSM_actor_ct.s")

void aPSM_actor_dt(Actor* thisx, Game_Play* play) {
    mCoBG_SetPlussOffset(thisx->home.pos, 0, 100);
}

void aPSM_set_talk_info(Psnowman* snowman) {
    mDemo_Set_msg_num(snowman->messageNum);
    mDemo_Set_ListenAble();
    mDemo_Set_camera(1);
    mPlib_Set_able_hand_all_item_in_demo(TRUE);
}

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/actors/ovl_Psnowman/ac_psnowman/func_80972564_jp.s")

void aPSM_actor_move(Actor* thisx, Game_Play* play) {
    Psnowman* snowman = (Psnowman*)thisx;
    Game_Play* game_play = play;

    if (mRlib_PSnowman_NormalTalk(thisx, game_play, &snowman->speed,
                                 aPSM_set_talk_info) == FALSE) {
        if (mFI_GetUnitFG(thisx->world.pos) != NULL) {
            mSN_ClearSnowman(&thisx->fgName);
        }

        func_80972564_jp(snowman, play);
        func_800BC830_jp(thisx->world.pos);
        Actor_delete(thisx);
    }
}

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/actors/ovl_Psnowman/ac_psnowman/aPSM_actor_draw.s")
