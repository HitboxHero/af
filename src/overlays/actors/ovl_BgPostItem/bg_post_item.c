#include "bg_post_item.h"
#include "m_common_data.h"
#include "m_time.h"

#include "m_lib.h"
#include "m_actor_dlftbls.h"
#include "m_object.h"
#include "overlays/gamestates/ovl_play/m_play.h"

void bPTI_actor_ct(Actor* thisx, Game_Play* game_play);
void bPTI_actor_draw(Actor* thisx, Game_Play* game_play);

#if 0
ActorProfile BgPostItem_Profile = {
    /* */ ACTOR_BG_POST_ITEM,
    /* */ ACTOR_PART_0,
    /* */ ACTOR_FLAG_10 | ACTOR_FLAG_20,
    /* */ 0x0000,
    /* */ GAMEPLAY_KEEP,
    /* */ sizeof(BgPostItem),
    /* */ bPTI_actor_ct,
    /* */ (void*)none_proc1,
    /* */ (void*)none_proc1,
    /* */ bPTI_actor_draw,
    /* */ NULL,
};
#endif

void bPTI_actor_ct(Actor* thisx, Game_Play* game_play) {
    BgPostItem* this = (BgPostItem*)thisx;
    s32 type;

    if (common_data.time.nowSec >= mTM_TIME_TO_SEC(19, 0, 0) ||
        common_data.time.nowSec < mTM_TIME_TO_SEC(7, 0, 0)) {
        type = 1;
    } else {
        type = 0;
    }

    common_data.unk10A6B = type;
    this->unk_174[1] = TRUE;
}

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/actors/ovl_BgPostItem/bg_post_item/bPTI_actor_draw.s")
