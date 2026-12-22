#include "ac_handOverItem.h"
#include "m_actor_dlftbls.h"
#include "m_object.h"
#include "overlays/gamestates/ovl_play/m_play.h"

void aHOI_actor_ct(Actor* thisx, Game_Play* game_play);
void aHOI_actor_dt(Actor* thisx, Game_Play* game_play);
void aHOI_actor_move(Actor* thisx, Game_Play* game_play);
void aHOI_actor_draw(Actor* thisx, Game_Play* game_play);

#include "m_common_data.h"
#include "m_demo.h"
#include "m_msg_main.h"
#include "m_lib.h"
#include "audio.h"

typedef struct HandoverClip {
    Actor* (*birth)(u16, s32, s32, Actor*);
    Actor* (*change_master)(Actor*);
    s32 (*change_mode)(Actor*, s32);
    u8 request_mode, after_mode;
    u16 item;
    Actor* master;
    Actor* target;
    u8 present, master_changed;
    HandOverItem* actor;
    void (*rebuild)(void*, HandOverItem*);
} HandoverClip;
extern HandoverClip B_809654F0_jp;
extern void func_8009E9E8_jp(MessageWindow*);
extern void func_80963E50_jp(void*, HandOverItem*);
extern void func_80963E08_jp(HandOverItem*, Game_Play*);

Actor* func_80963F00_jp(u16 item, s32 after_mode, s32 present, Actor* master);
Actor* func_8096400C_jp(Actor* master);
s32 func_8096407C_jp(Actor* master, s32 mode);
void func_809640A8_jp(HandOverItem* item, Game_Play* play);
void func_8096413C_jp(void);
void func_8096415C_jp(HandOverItem* item);


#if 0
ActorProfile HandOverItem_Profile = {
    /* */ ACTOR_HAND_OVER_ITEM,
    /* */ ACTOR_PART_4,
    /* */ ACTOR_FLAG_10 | ACTOR_FLAG_20 | ACTOR_FLAG_20000000,
    /* */ 0x0000,
    /* */ GAMEPLAY_KEEP,
    /* */ sizeof(HandOverItem),
    /* */ aHOI_actor_ct,
    /* */ aHOI_actor_dt,
    /* */ aHOI_actor_move,
    /* */ aHOI_actor_draw,
    /* */ NULL,
};
#endif

void aHOI_actor_ct(Actor* thisx, Game_Play* play) {
    func_809640A8_jp((HandOverItem*)thisx, play);
}

void aHOI_actor_dt(Actor* thisx, Game_Play* play) {
    func_8096413C_jp();
}

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/actors/ovl_HandOverItem/ac_handOverItem/func_80963E08_jp.s")

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/actors/ovl_HandOverItem/ac_handOverItem/func_80963E50_jp.s")

Actor* func_80963F00_jp(u16 item, s32 after_mode, s32 present, Actor* master) {
    Actor* speaker;
    Actor* listener;
    if (common_data.clip.handoverClip->master != NULL) {
        return NULL;
    }
    if (mDemo_Get_Talk_Actors(&speaker, &listener) == FALSE) {
        return NULL;
    }
    common_data.clip.handoverClip->master = master;
    if (speaker != master) {
        common_data.clip.handoverClip->target = speaker;
    } else {
        common_data.clip.handoverClip->target = listener;
    }
    common_data.clip.handoverClip->item = item;
    if (after_mode != 5 && after_mode != 6 && after_mode != 7 && after_mode != 8) {
        after_mode = 7;
    }
    common_data.clip.handoverClip->after_mode = after_mode;
    common_data.clip.handoverClip->present = present;
    common_data.clip.handoverClip->master_changed = FALSE;
    func_8009E9E8_jp(mMsg_Get_base_window_p());
    return (Actor*)common_data.clip.handoverClip->actor;
}

Actor* func_8096400C_jp(Actor* master) {
    Actor* result = NULL;
    if (master == common_data.clip.handoverClip->target) {
        switch (common_data.clip.handoverClip->request_mode) {
        case 2:
        case 10:
            common_data.clip.handoverClip->target = common_data.clip.handoverClip->master;
            common_data.clip.handoverClip->master = master;
            common_data.clip.handoverClip->request_mode = 3;
            common_data.clip.handoverClip->master_changed = TRUE;
            result = (Actor*)common_data.clip.handoverClip->actor;
            break;
        }
    }
    return result;
}

s32 func_8096407C_jp(Actor* master, s32 mode) {
    s32 result = FALSE;
    if (master == common_data.clip.handoverClip->master) {
        common_data.clip.handoverClip->request_mode = mode;
        result = TRUE;
    }
    return result;
}

void func_809640A8_jp(HandOverItem* item, Game_Play* play) {
    if (common_data.clip.handoverClip == NULL) {
        common_data.clip.handoverClip = &B_809654F0_jp;
        common_data.clip.handoverClip->birth = func_80963F00_jp;
        common_data.clip.handoverClip->change_master = func_8096400C_jp;
        common_data.clip.handoverClip->change_mode = func_8096407C_jp;
        common_data.clip.handoverClip->request_mode = 0;
        common_data.clip.handoverClip->item = 0;
        common_data.clip.handoverClip->master = NULL;
        common_data.clip.handoverClip->actor = item;
        common_data.clip.handoverClip->rebuild = func_80963E50_jp;
        func_80963E08_jp(item, play);
    }
}

void func_8096413C_jp(void) {
    if (common_data.clip.handoverClip != NULL) {
        common_data.clip.handoverClip = NULL;
    }
}

void func_8096415C_jp(HandOverItem* item) {
    if (item->mode == 1 && item->anm_cnt > 24.0f && item->se_set_flag) {
        xyz_t pos;
        xyz_t_move(&pos, &common_data.clip.handoverClip->master->world.pos);
        sAdo_OngenTrgStart(0x56, &pos);
        item->se_set_flag = FALSE;
    }
}

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/actors/ovl_HandOverItem/ac_handOverItem/func_809641DC_jp.s")

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/actors/ovl_HandOverItem/ac_handOverItem/func_80964308_jp.s")

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/actors/ovl_HandOverItem/ac_handOverItem/func_809643B8_jp.s")

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/actors/ovl_HandOverItem/ac_handOverItem/func_809644A4_jp.s")

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/actors/ovl_HandOverItem/ac_handOverItem/aHOI_actor_move.s")

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/actors/ovl_HandOverItem/ac_handOverItem/func_8096462C_jp.s")

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/actors/ovl_HandOverItem/ac_handOverItem/aHOI_actor_draw.s")
