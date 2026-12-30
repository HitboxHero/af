#include "ac_npc_police2.h"
#include "m_lib.h"
#include "m_common_data.h"
#include "m_choice_main.h"
#include "m_msg_main.h"
#include "audio.h"
#include "m_name_table.h"
#include "sys_math_atan.h"
#include "libc/stddef.h"
#include "overlays/actors/player_actor/m_player.h"
#include "m_actor_dlftbls.h"
#include "m_object.h"
#include "overlays/gamestates/ovl_play/m_play.h"

/* Preserve original linker symbols while using confirmed GameCube roles. */
#define aPOL2_set_force_talk_info_message_ctrl func_809C289C_jp
#define aPOL2_set_force_talk_info_message_ctrl2 func_809C28F8_jp
#define aPOL2_get_next_zone_sub0 func_809C22D8_jp
#define aPOL2_search_player2 func_809C2720_jp
#define aPOL2_turn func_809C2DC0_jp
#define aPOL2_player_getout_check func_809C2A74_jp
#define aPOL2_BGcheck func_809C2080_jp
#define aPOL2_set_animation func_809C20BC_jp
#define aPOL2_set_stop_spd func_809C20FC_jp
#define aPOL2_set_walk_spd func_809C211C_jp
#define aPOL2_set_run_spd func_809C2148_jp
#define aPOL2_get_zone func_809C2174_jp
#define aPOL2_get_next_zone func_809C24FC_jp
#define aPOL2_decide_next_move_act func_809C2568_jp
#define aPOL2_search_player func_809C2690_jp
#define aPOL2_set_zone_data func_809C2810_jp
#define aPOL2_set_player_angl func_809C288C_jp
#define aPOL2_set_norm_talk_info_message_ctrl func_809C2940_jp
#define aPOL2_wait func_809C2AD8_jp
#define aPOL2_walk_pl_same_zone func_809C2C30_jp
#define aPOL2_walk_pl_other_zone func_809C2C94_jp
#define aPOL2_run_pl_same_zone func_809C2CF8_jp
#define aPOL2_run_pl_other_zone func_809C2D5C_jp
#define aPOL2_check_answer func_809C2E54_jp
#define mPlib_Get_space_putin_item_forTICKET func_800B37AC_jp
#define mPlib_Get_space_putin_item func_800B3780_jp
#define aPOL2_talk_end_wait func_809C2FD4_jp
#define aPOL2_init_proc func_809C3020_jp
#define aPOL2_setupAction func_809C3050_jp

enum {
    aPOL2_ACT_GREET,
    aPOL2_ACT_WAIT,
    aPOL2_ACT_WALK_PL_SAME_ZONE,
    aPOL2_ACT_WALK_PL_OTHER_ZONE,
    aPOL2_ACT_RUN_PL_SAME_ZONE,
    aPOL2_ACT_RUN_PL_OTHER_ZONE,
    aPOL2_ACT_TURN,
    aPOL2_ACT_CHECK_ANSWER,
    aPOL2_ACT_TALK_END_WAIT,
    aPOL2_ACT_NUM
};

/* Original native actor and saved lost-property layout. */
typedef char Police2SizeCheck[(sizeof(Npc_Police2) == 0x948) ? 1 : -1];
typedef char Police2ActionCheck[(offsetof(Npc_Police2, action) == 0x938) ? 1 : -1];
typedef char Police2ActionProcCheck[(offsetof(Npc_Police2, action_proc) == 0x93C) ? 1 : -1];
typedef char Police2ZoneCheck[(offsetof(Npc_Police2, cur_zone) == 0x941) ? 1 : -1];
typedef char Police2AngleCheck[(offsetof(Npc_Police2, player_angle) == 0x944) ? 1 : -1];
typedef char Police2LostItemCheck[(offsetof(Npc_Police2, item_idx) == 0x946) ? 1 : -1];
typedef char Police2PlayerItemCheck[(offsetof(Player, itemInFront) == 0x12C0) ? 1 : -1];
#ifndef CC_CHECK
typedef char Police2PoliceBoxCheck[(offsetof(Save, policeKeepItems) == 0xF3F4) ? 1 : -1];
typedef char Police2ExitDoorCheck[(offsetof(CommonData, structureExitDoorData) == 0x10768) ? 1 : -1];
#endif

extern xyz_t D_809C31F8_jp;
extern s32 mPlib_Get_space_putin_item_forTICKET(u16* item);
extern s32 mPlib_Get_space_putin_item(void);
extern s32 func_8009E908_jp(MessageWindow*);

void aPOL2_actor_ct(Actor* thisx, Game_Play* game_play);
void aPOL2_actor_dt(Actor* thisx, Game_Play* game_play);
void aPOL2_actor_init(Actor* thisx, Game_Play* game_play);
void aPOL2_actor_save(Actor* thisx, Game_Play* game_play);

#include "m_demo.h"
#include "m_event.h"
#include "m_choice_main.h"
#include "m_player_lib.h"
#include "m_collision_bg.h"
#include "m_land.h"
#include "m_field_info.h"
#include "m_item_name.h"
#include "6B3DC0.h"
#include "m_police_box.h"
#include "unknown_structs.h"
#include "libc64/qrand.h"

extern struct_809AEFA4 D_809C3194_jp;
extern s32 D_809C31B0_jp[];
extern f32 D_FLT_809C31D4_jp[], D_FLT_809C31E4_jp[];
extern void (*D_809C3204_jp[])(Npc_Police2*);
extern Npc_Police2ActionFunc D_809C3228_jp[];
extern s32 aPOL2_decide_next_move_act(Npc_Police2*, Game_Play*);
extern void func_809C2994_jp(Npc_Police2*, Game_Play*);
void aPOL2_actor_ct(Actor* thisx, Game_Play* game_play);
void aPOL2_actor_dt(Actor* thisx, Game_Play* game_play);
void aPOL2_actor_init(Actor* thisx, Game_Play* game_play);
void aPOL2_actor_save(Actor* thisx, Game_Play* game_play);
void func_809C3144_jp(Actor* thisx, Game_Play* game_play);
void aPOL2_BGcheck(Actor* thisx);
void aPOL2_set_animation(Npc_Police2* actor, s32 action);
void aPOL2_set_stop_spd(Npc_Police2* actor);
void aPOL2_set_walk_spd(Npc_Police2* actor);
void aPOL2_set_run_spd(Npc_Police2* actor);
u8 aPOL2_get_zone(xyz_t pos);
u8 func_809C2230_jp(s32 dx, s32 dz, s32 sx, s32 sz);
u8 func_809C22D8_jp(u8 dst, u8 src);
u8 func_809C23E4_jp(u8 dst, u8 src);
u8 aPOL2_get_next_zone(u8 dst, u8 src);
void aPOL2_search_player(Npc_Police2* actor, Game_Play* game_play);
void func_809C2720_jp(Npc_Police2* actor, Game_Play* game_play);
void aPOL2_set_zone_data(Npc_Police2* actor, Actor* player);
void aPOL2_set_player_angl(Npc_Police2* actor);
void func_809C289C_jp(Actor* thisx);
void func_809C28F8_jp(Actor* thisx);
void aPOL2_set_norm_talk_info_message_ctrl(Actor* thisx);
void aPOL2_walk_pl_same_zone(Npc_Police2* actor, Game_Play* game_play);
void aPOL2_walk_pl_other_zone(Npc_Police2* actor, Game_Play* game_play);
void aPOL2_run_pl_same_zone(Npc_Police2* actor, Game_Play* game_play);
void aPOL2_run_pl_other_zone(Npc_Police2* actor, Game_Play* game_play);
void func_809C2DC0_jp(Npc_Police2* actor, Game_Play* game_play);
void aPOL2_talk_end_wait(Npc_Police2* actor, Game_Play* game_play);
void aPOL2_init_proc(Npc_Police2* actor, s32 action);
void aPOL2_setupAction(Npc_Police2* actor, s32 action);
extern void func_809C2A74_jp(Game_Play*, Actor*);
void func_809C3098_jp(Actor* actorx, Game_Play* game_play);

#include "m_bgm.h"
extern void func_8009D1A8_jp(Actor*);

#if 0
ActorProfile Npc_Police2_Profile = {
    /* */ ACTOR_NPC_POLICE2,
    /* */ ACTOR_PART_NPC,
    /* */ 0,
    /* */ 0xD010,
    /* */ GAMEPLAY_KEEP,
    /* */ sizeof(Npc_Police2),
    /* */ aPOL2_actor_ct,
    /* */ aPOL2_actor_dt,
    /* */ aPOL2_actor_init,
    /* */ (void*)none_proc1,
    /* */ aPOL2_actor_save,
};
#endif

void aPOL2_actor_ct(Actor* thisx, Game_Play* game_play) {
    Npc_Police2* actor = (Npc_Police2*)thisx;
    s32 action;
    common_data.clip.unk_040->unk_C0(thisx, game_play, &D_809C3194_jp);
    actor->hide_flag = 0;
    actor->item_idx = -1;
    thisx->shape.drawShadow = 1;
    thisx->colStatus.mass = 50;
    actor->morph_counter = 0.0f;
    if (common_data.doorData.fgName == 0xFFFF) {
        actor->melody=0;
        action = aPOL2_ACT_WAIT;
    } else action = aPOL2_ACT_GREET;
    aPOL2_setupAction(actor, action);
}

void aPOL2_actor_save(Actor* thisx, Game_Play* game_play) {
    common_data.clip.unk_040->unk_C8(thisx, game_play);
}

void aPOL2_actor_dt(Actor* thisx, Game_Play* game_play) {
    common_data.clip.unk_040->unk_C4(thisx, game_play);
}

void aPOL2_actor_init(Actor* thisx, Game_Play* game_play) {
    common_data.clip.unk_040->unk_CC(thisx, game_play);
}

void aPOL2_BGcheck(Actor* thisx) {
    mCoBG_BgCheckControll(NULL, thisx, 8.0f, 0.0f, 1, 0, 0);
}

void aPOL2_set_animation(Npc_Police2* actor, s32 action) {
    common_data.clip.unk_040->animation_init_proc(&actor->actor, D_809C31B0_jp[action], 0);
}

void aPOL2_set_stop_spd(Npc_Police2* actor) {
    f32 zero = 0.0f;
    actor->actor.speed = zero;
    actor->max_speed = zero;
    actor->accel = zero;
    actor->decel = zero;
}

void aPOL2_set_walk_spd(Npc_Police2* actor) {
    actor->max_speed = 1.0f;
    actor->accel = 0.1f;
    actor->decel = 0.2f;
}

void aPOL2_set_run_spd(Npc_Police2* actor) {
    actor->max_speed = 4.0f;
    actor->accel = 0.4f;
    actor->decel = 0.8f;
}

u8 aPOL2_get_zone(xyz_t pos) {
    s32 ux,uz,zone;
    mFI_Wpos2UtNum(&ux, &uz, pos);
    if (uz < 2) uz = 2; else if (uz > 6) uz = 6;
    zone = uz * 4 - 8;
    if (ux >= 8) zone += 3; else if (ux >= 5) zone += 2; else if (ux >= 2) zone += 1;
    return zone;
}

u8 func_809C2230_jp(s32 dx, s32 dz, s32 sx, s32 sz) {
    u8 ret;
    s32 zone;

    if (sx == 0 || sx == 3) {
        if (sz < dz) {
            ret = sx + (sz + 1) * 4;
        } else {
            ret = sx + (sz - 1) * 4;
        }
    } else if (sx == dx) {
        if (sx == 1) {
            zone = sx;
            zone += sz * 4;
            ret = zone - 1;
        } else {
            zone = sx;
            zone += sz * 4;
            ret = zone + 1;
        }
    } else {
        if (sx < dx) {
            zone = sx;
            zone += sz * 4;
            ret = zone + 1;
        } else {
            zone = sx;
            zone += sz * 4;
            ret = zone - 1;
        }
    }

    return ret;
}

u8 aPOL2_get_next_zone_sub0(u8 dst, u8 src) {
    u8 ret;
    s32 sx;
    s32 sz;
    s32 dx;
    s32 dz;

    sx = src % 4;
    sz = src / 4;
    dx = dst % 4;
    dz = dst / 4;

    if (sz != dz) {
        ret = func_809C2230_jp(dx, dz, sx, sz);
    } else if (sx == dx) {
        ret = dst;
    } else {
        ret = sx + (sz + (s32)(fqrand() * 2.0f)) * 4;
    }

    return ret;
}

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/actors/ovl_Npc_Police2/ac_npc_police2/func_809C23E4_jp.s")

u8 aPOL2_get_next_zone(u8 dst, u8 src) {
    u8 ret;
    s32 z = src/4;
    if (z == 1 || z == 3) ret = func_809C22D8_jp(dst, src);
    else ret = func_809C23E4_jp(dst, src);
    return ret;
}

s32 aPOL2_decide_next_move_act(Npc_Police2* actor, Game_Play* play) {
    Actor* player;
    f32 dx, dz, dist;
    u8 target, current;

    if (actor->collider.base.prop.ocFlags1 & OC1_2) {
        return aPOL2_ACT_WAIT;
    } else {
        player = (Actor*)get_player_actor_withoutCheck(play);

        if (player == NULL) {
            return actor->action;
        } else {
            dx = player->world.pos.x - actor->actor.world.pos.x;
            dz = player->world.pos.z - actor->actor.world.pos.z;
            dist = dx * dx + dz * dz;

            if (dist < 2450.0f) {
                return aPOL2_ACT_WAIT;
            }
            target = actor->player_zone;
            current = actor->cur_zone;
            if (target != current) {
                if (actor->action != aPOL2_ACT_WALK_PL_OTHER_ZONE && actor->action != aPOL2_ACT_RUN_PL_OTHER_ZONE) {
                    actor->next_zone = aPOL2_get_next_zone(target, current);
                }
                if (dist < 5000.0f) {
                    return aPOL2_ACT_WALK_PL_OTHER_ZONE;
                } else {
                    return aPOL2_ACT_RUN_PL_OTHER_ZONE;
                }
            } else {
                actor->next_zone = current;
                if (dist < 5000.0f) {
                    return aPOL2_ACT_WALK_PL_SAME_ZONE;
                } else {
                    return aPOL2_ACT_RUN_PL_SAME_ZONE;
                }
            }
        }
    }
}


void aPOL2_search_player(Npc_Police2* actor, Game_Play* play) {
    if (get_player_actor_withoutCheck(play) != NULL) {
        s16 angle = (s16)(actor->actor.shape.rot.y - actor->player_angle);
        if ((angle >= 0 ? angle : -angle) > 0x4000) {
            aPOL2_setupAction(actor, aPOL2_ACT_TURN);
        } else {
            chase_angle(&actor->actor.shape.rot.y, actor->player_angle, 0x800);
            actor->actor.world.rot.y = actor->actor.shape.rot.y;
        }
    }
}

void aPOL2_search_player2(Npc_Police2* actor, Game_Play* game_play) {
    Actor* player = (Actor*)get_player_actor_withoutCheck(game_play);

    if (player != NULL) {
        s32 zone = actor->next_zone;
        s32 zoneX = zone % 4;
        s32 zoneZ = zone / 4;
        f32 dx = D_FLT_809C31D4_jp[zoneX] -
                 actor->actor.world.pos.x;
        f32 dz = D_FLT_809C31E4_jp[zoneZ] -
                 actor->actor.world.pos.z;
        s16 angle = atans_table(dz, dx);

        chase_angle(&actor->actor.shape.rot.y, angle, 0x800);
        actor->actor.world.rot.y = actor->actor.shape.rot.y;

        if (dx * dx + dz * dz < 200.0f) {
            actor->next_zone = aPOL2_get_next_zone(
                actor->player_zone, actor->cur_zone);
        }
    }
}

void aPOL2_set_zone_data(Npc_Police2* actor, Actor* player) {
    actor->cur_zone = aPOL2_get_zone(actor->actor.world.pos);
    if (player != NULL) actor->player_zone = aPOL2_get_zone(player->world.pos);
}

void aPOL2_set_player_angl(Npc_Police2* actor) {
    actor->player_angle = actor->actor.yawTowardsPlayer;
}

void aPOL2_set_force_talk_info_message_ctrl(Actor* thisx) {
    Npc_Police2* actor = (Npc_Police2*)thisx;
    u16 item = common_data.save.policeKeepItems[actor->item_idx];
    char str[10];
    mIN_copy_name_str(str, item);
    mMsg_Set_item_str(mMsg_Get_base_window_p(), 0, str, sizeof(str));
    mDemo_Set_msg_num(0x77E);
}

void aPOL2_set_force_talk_info_message_ctrl2(Actor* thisx) {
    Npc_Police2* actor = (Npc_Police2*)thisx;
    s32 msg;
    if (mPB_get_keep_item_sum() == 0) {
        msg = 0x784;
    } else {
        msg = 0x785;
        actor->greeted = TRUE;
    }
    mDemo_Set_msg_num(msg);
}

void aPOL2_set_norm_talk_info_message_ctrl(Actor* thisx) {
    s32 msg;
    if (!mPB_get_keep_item_sum()) { if (!((Npc_Police2*)thisx)->greeted) msg=0x786; else msg=0x787; }
    else msg=0x77D;
    mDemo_Set_msg_num(msg);
}

/* GameCube aPOL2_message_ctrl, retaining the original N64 talk flow. */
void func_809C2994_jp(Npc_Police2* actor, Game_Play* play) {
    Actor* playerx = (Actor*)get_player_actor_withoutCheck(play);
    if (playerx != NULL) {
        Actor* actorx = &actor->actor;
        if (actor->action == 0) {
            mDemo_Request(8, actorx, func_809C28F8_jp);
        } else {
            Player* player = (Player*)playerx;
            u16 rsvItem = player->itemInFront;
            if (player->pressedAButton == 1 && rsvItem >= 0xF10A && rsvItem < 0xF12A) {
                s32 idx = rsvItem - 0xF10A;
                u16 item = common_data.save.policeKeepItems[idx];
                if (item != 0) {
                    mDemo_Request(8, actorx, func_809C289C_jp);
                    actor->item_idx = idx;
                    return;
                }
            }
            mDemo_Request(7, actorx, aPOL2_set_norm_talk_info_message_ctrl);
        }
    }
}

void aPOL2_player_getout_check(Game_Play* play, Actor* playerx) {
    if (playerx != NULL) {
        Player* player = (Player*)playerx;
        u16 item = player->itemInFront;
        if (item == EXIT_DOOR1) {
            mBGMPsComp_scene_mode(14);
            mBGMPsComp_make_ps_wipe(0x428A);
            mPB_copy_itemBuf(common_data.save.policeKeepItems);
            goto_other_scene(play, &common_data.structureExitDoorData, TRUE);
        }
    }
}

void aPOL2_wait(Npc_Police2* actor, Game_Play* game_play) {
    func_809C2994_jp(actor, game_play);
    if (mDemo_Check(8, &actor->actor) == 1) {
        if (!mDemo_Check_ListenAble()) {
            if (chase_angle(&actor->actor.shape.rot.y, actor->player_angle, 0x800) == 1) {
                func_8009D1A8_jp(&actor->actor);
                actor->melody = 0;
                mDemo_Set_ListenAble();
                aPOL2_setupAction(actor, actor->action == aPOL2_ACT_GREET ? aPOL2_ACT_TALK_END_WAIT : aPOL2_ACT_CHECK_ANSWER);
            }
            actor->actor.world.rot.y = actor->actor.shape.rot.y;
        }
    } else if (mDemo_Check(7, &actor->actor) == 1) {
        if (!mDemo_Check_ListenAble()) {
            if (chase_angle(&actor->actor.shape.rot.y, actor->player_angle, 0x800) == 1) {
                func_8009D1A8_jp(&actor->actor);
                mDemo_Set_ListenAble();
                aPOL2_setupAction(actor, aPOL2_ACT_TALK_END_WAIT);
            }
            actor->actor.world.rot.y = actor->actor.shape.rot.y;
        }
    } else if (actor->action != aPOL2_ACT_GREET) {
        s32 action = aPOL2_decide_next_move_act(actor, game_play);
        if (action != actor->action) aPOL2_setupAction(actor, action);
        else aPOL2_search_player(actor, game_play);
    }
}

void aPOL2_walk_pl_same_zone(Npc_Police2* actor, Game_Play* game_play) {
    s32 action = aPOL2_decide_next_move_act(actor, game_play);
    func_809C2994_jp(actor, game_play);
    if (action != actor->action) aPOL2_setupAction(actor, action);
    else aPOL2_search_player(actor, game_play);
}

void aPOL2_walk_pl_other_zone(Npc_Police2* actor, Game_Play* game_play) {
    s32 action = aPOL2_decide_next_move_act(actor, game_play);
    func_809C2994_jp(actor, game_play);
    if (action != actor->action) aPOL2_setupAction(actor, action);
    else func_809C2720_jp(actor, game_play);
}

void aPOL2_run_pl_same_zone(Npc_Police2* actor, Game_Play* game_play) {
    s32 action = aPOL2_decide_next_move_act(actor, game_play);
    func_809C2994_jp(actor, game_play);
    if (action != actor->action) aPOL2_setupAction(actor, action);
    else aPOL2_search_player(actor, game_play);
}

void aPOL2_run_pl_other_zone(Npc_Police2* actor, Game_Play* game_play) {
    s32 action = aPOL2_decide_next_move_act(actor, game_play);
    func_809C2994_jp(actor, game_play);
    if (action != actor->action) aPOL2_setupAction(actor, action);
    else func_809C2720_jp(actor, game_play);
}

void aPOL2_turn(Npc_Police2* actor, Game_Play* play) {
    Actor* player = (Actor*)get_player_actor_withoutCheck(play);
    func_809C2994_jp(actor, play);
    if (player != NULL) {
        s16 angle = actor->player_angle;
        s32 diff;
        chase_angle(&actor->actor.shape.rot.y, angle, 0x800);
        actor->actor.world.rot.y = actor->actor.shape.rot.y;
        diff = angle - actor->actor.shape.rot.y;
        if ((diff >= 0 ? diff : -diff) <= 0x4000) {
            aPOL2_setupAction(actor, aPOL2_ACT_WAIT);
        }
    }
}

void aPOL2_check_answer(Npc_Police2* actor, Game_Play* play) {
    MessageWindow* window = mMsg_Get_base_window_p();

    if (func_8009E908_jp(window) == TRUE) {
        switch (mChoice_Get_ChoseNum(mChoice_Get_base_window_p())) {
            case 0: {
                u16* item =
                    &common_data.save.policeKeepItems[actor->item_idx];
                s32 slot;

                if (((*item & 0xF000) >> 12) == 2 &&
                    ((*item & 0x0F00) >> 8) == 0xC) {
                    slot = mPlib_Get_space_putin_item_forTICKET(item);
                } else {
                    slot = mPlib_Get_space_putin_item();
                }

                if (slot == -1) {
                    func_8009DBA4_jp(window, 0x781);
                } else {
                    Actor* player =
                        (Actor*)get_player_actor_withoutCheck(play);

                    mFI_SetFG_common(0xFFFF, D_809C31F8_jp, TRUE);
                    mPr_SetPossessionItem(
                        common_data.privateInfo, slot, *item, 0);
                    common_data.save.policeKeepItems[
                        actor->item_idx] = 0;
                    sAdo_OngenTrgStart(0x40, &player->world.pos);
                }
            }

            /* Fall through after processing the selected lost item. */
            case 1:
            default:
                actor->item_idx = -1;
                aPOL2_setupAction(actor, aPOL2_ACT_TALK_END_WAIT);
                break;
        }
    }
}

void aPOL2_talk_end_wait(Npc_Police2* actor, Game_Play* game_play) {
    if (!mDemo_Check(8,&actor->actor) && !mDemo_Check(7,&actor->actor)) aPOL2_setupAction(actor, aPOL2_ACT_WAIT);
}

void aPOL2_init_proc(Npc_Police2* actor, s32 action) {
    D_809C3204_jp[action](actor);
}

void aPOL2_setupAction(Npc_Police2* actor, s32 action) {
    actor->action = action;
    actor->action_proc = D_809C3228_jp[action];
    aPOL2_init_proc(actor, action);
    aPOL2_set_animation(actor, action);
}

/* GameCube aPOL2_actor_move. */
void func_809C3098_jp(Actor* actorx, Game_Play* game_play) {
    Npc_Police2* actor = (Npc_Police2*)actorx;
    Game_Play* play = game_play;
    Actor* player = (Actor*)get_player_actor_withoutCheck(play);
    common_data.clip.unk_040->unk_D4(actorx, game_play);
    aPOL2_BGcheck(actorx);
    aPOL2_set_zone_data(actor, player);
    aPOL2_set_player_angl(actor);
    actor->action_proc(actor, play);
    aPOL2_player_getout_check(play, player);
    common_data.clip.unk_040->unk_D8(actorx, game_play);
}

void func_809C3144_jp(Actor* thisx, Game_Play* game_play) {
    common_data.clip.unk_040->unk_E4(thisx, game_play);
}
