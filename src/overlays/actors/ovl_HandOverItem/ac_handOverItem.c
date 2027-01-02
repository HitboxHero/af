#include "ac_handOverItem.h"
#include "m_actor_dlftbls.h"
#include "m_object.h"
#include "m_name_table.h"
#include "overlays/gamestates/ovl_play/m_play.h"

void aHOI_actor_ct(Actor* thisx, Game_Play* game_play);
void aHOI_actor_dt(Actor* thisx, Game_Play* game_play);
void aHOI_actor_move(Actor* thisx, Game_Play* game_play);
void aHOI_actor_draw(Actor* thisx, Game_Play* game_play);

#include "m_common_data.h"
#include "m_demo.h"
#include "m_msg_main.h"
#include "m_lib.h"
#include "sys_matrix.h"
#include "m_rcp.h"
#include "audio.h"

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

s32 func_809644A4_jp(HandOverItem* actor) {
    s32 item = actor->item;
    s32 result = 0;

    if (item == 0x2513 || common_data.save.sceneNo == 14) {
        result = 2;
    } else if (((item & 0xF000) >> 12) == 2 &&
               ((item & 0x0F00) >> 8) == 3) {
        result = 1;
    }

    return result;
}

#define mPlib_request_main_recieve_wait_type1 func_800B255C_jp
extern s32 mPlib_request_main_recieve_wait_type1(Game_Play*, u16, s32);
void func_809643B8_jp(HandOverItem* item);

void aHOI_actor_move(Actor* thisx, Game_Play* play) {
    HandOverItem* item = (HandOverItem*)thisx;
    s32 counterFlag = FALSE;

    if (item->mode != common_data.clip.handoverClip->request_mode) {
        switch (common_data.clip.handoverClip->request_mode) {
            case 1:
                item->item = common_data.clip.handoverClip->item;
                item->draw_type = mNT_get_itemTableNo(common_data.clip.handoverClip->item);
                item->item_type = func_809644A4_jp(item);
                item->unk_1B8 = FALSE;
                item->se_set_flag = TRUE;
                item->trans_flag = FALSE;
                break;
            case 2:
            case 10:
                if (common_data.clip.handoverClip->target->part == ACTOR_PART_PLAYER) {
                    u16 itemNo = item->item;
                    if (item->item_type == 2) {
                        counterFlag = TRUE;
                    }
                    mPlib_request_main_recieve_wait_type1(play, itemNo, counterFlag);
                }
                break;
            case 4:
                item->trans_flag = TRUE;
                break;
        }
        item->mode = common_data.clip.handoverClip->request_mode;
        item->anm_cnt = 0.0f;
    }
    func_8096415C_jp(item);
    func_809643B8_jp(item);
}

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/actors/ovl_HandOverItem/ac_handOverItem/func_8096462C_jp.s")

extern xyz_t D_809654B4_jp;
extern Gfx* D_80964E28_jp[];
extern Gfx* D_80964E94_jp[];
extern Gfx** D_80964D98_jp[];
extern uintptr_t SegmentBaseAddress[];
s32 func_8096462C_jp(HandOverItem*, xyz_t*);

void aHOI_actor_draw(Actor* thisx, Game_Play* play) {
    HandOverItem* item = (HandOverItem*)thisx;
    Game* game = &play->state;
    ObjectExchangeBank* bank = &play->objectExchangeBank;
    Actor* master = common_data.clip.handoverClip->master;
    GraphicsContext* gfxCtx = game->gfxCtx;
    f32 scale = item->scale * 0.01f;
    xyz_t offset;
    xyz_t pos;
    Gfx* setup = D_80964E28_jp[item->draw_type];
    Gfx* model = D_80964E94_jp[item->draw_type];

    if (item->draw_type == 0 || master == NULL ||
        item->unk_1B8 == FALSE) {
        item->fish_flag = FALSE;
        return;
    }

    Matrix_RotateY(master->shape.rot.y - 0x4000, 0);
    Matrix_translate(item->trans.x, item->trans.y,
                     item->trans.z, 1);
    Matrix_Position(&D_809654B4_jp, &offset);

    Matrix_put(&item->itemMatrix);
    Matrix_Position(&D_809654B4_jp, &pos);

    pos.x += offset.x;
    pos.y += offset.y;
    pos.z += offset.z;

    if (item->trans_flag == 0) {
        xyz_t_move(&thisx->world.pos, &pos);
    } else {
        func_8096462C_jp(item, &pos);
    }

    Matrix_translate(pos.x, pos.y, pos.z, 0);
    _texture_z_light_fog_prim(gfxCtx);

    if (item->item_type == 1) {
        if (item->fish_flag == FALSE) {
            item->fish_type = item->item & 0xFF;
            common_data.clip.handoverClip->rebuild(
                bank, item);
            item->fish_flag = TRUE;
        }

        Matrix_scale(scale, scale, scale, 1);

        SegmentBaseAddress[6] =
            (uintptr_t)item->model + 0x80000000;

        OPEN_POLY_OPA_DISP(gfxCtx);
        gSPSegment(__polyOpa++, 6, item->model);
        gSPMatrix(__polyOpa++, _Matrix_to_Mtx_new(gfxCtx),
                  G_MTX_MODELVIEW | G_MTX_LOAD | G_MTX_NOPUSH);
        gSPDisplayList(__polyOpa++, *D_80964D98_jp[item->fish_type]);
        CLOSE_POLY_OPA_DISP(gfxCtx);
    } else {
        Matrix_scale(scale, scale, scale, 1);

        OPEN_POLY_OPA_DISP(gfxCtx);
        gSPDisplayList(__polyOpa++, setup);
        gSPMatrix(__polyOpa++, _Matrix_to_Mtx_new(gfxCtx),
                  G_MTX_MODELVIEW | G_MTX_LOAD | G_MTX_NOPUSH);
        gSPDisplayList(__polyOpa++, model);
        CLOSE_POLY_OPA_DISP(gfxCtx);
    }
}
