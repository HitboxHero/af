#include "m_actor_shadow.h"
#include "libc64/qrand.h"
#include "ac_snowman.h"
#include "audio.h"
#include "m_actor_dlftbls.h"
#include "m_object.h"
#include "m_common_data.h"
#include "m_handbill.h"
#include "m_snowman.h"
#include "m_malloc.h"
#include "m_land.h"
#include "m_event.h"
#include "6DA460.h"
#include "m_field_info.h"
#include "m_player_lib.h"
#include "m_roll_lib.h"
#include "m_item_name.h"
#include "sys_math.h"
#include "sys_matrix.h"
#include "m_rcp.h"
#include "libc/math.h"
#include "overlays/gamestates/ovl_play/m_play.h"

#include "global.h"

typedef char Snowman_reverse_offset[(offsetof(Snowman, reversePos) == 0x1A4) ? 1 : -1];
typedef char Snowman_collision_actor_check[(offsetof(Snowman, collisionActor) == 0x194) ? 1 : -1];
typedef char Snowman_move_distance_check[(offsetof(Snowman, moveDistance) == 0x1D8) ? 1 : -1];
typedef char Snowman_part_check[(offsetof(Snowman, snowmanPart) == 0x1E8) ? 1 : -1];
typedef char Snowman_size_check[(sizeof(Snowman) == 0x1FC) ? 1 : -1];

// Preserve the original linker symbols while using established source names.
#define aSNOWMAN_Set_PSnowman_info func_8096DDAC_jp
#define aSMAN_set_speed_relations_norm func_8096FAAC_jp
#define aSMAN_process_combine_body_init func_80971894_jp
#define aSMAN_process_player_push_scroll func_80970968_jp
#define aSMAN_player_push_scroll_request func_8096EE74_jp
#define aSMAN_calc_objChkRange func_8096FF24_jp
#define aSMAN_GetSnowmanPresentMail func_8096E1A4_jp
#define aSMAN_SendPresentMail func_8096E274_jp
#define aSNOWMAN_player_block_check func_8096E2EC_jp
#define aSMAN_House_Tree_Rev_Check func_8096E638_jp
#define aSMAN_player_push_free func_8096ED34_jp
#define aSMAN_get_norm_push_angle_distance func_8096EE0C_jp
#define aSMAN_get_collision_actor func_8096F0BC_jp
#define aSMAN_MakeBreakEffect func_8096F0EC_jp
#define aSMAN_player_push_HitWallCheck func_8096ED6C_jp
#define aSMAN_status_check_in_move func_8096F1E4_jp
#define aSMAN_position_move func_8096F298_jp
#define aSMAN_calc_axis func_8096FD08_jp
#define aSMAN_process_normal_init func_80970318_jp
#define aSMAN_process_normal func_8097033C_jp
#define aSMAN_process_player_push_init func_809703C4_jp
#define aSMAN_process_player_push_scroll_init func_80970954_jp
#define aSMAN_process_swim_init func_80970A68_jp
#define aSMAN_process_hole_init func_8097100C_jp
#define aSMAN_process_hole func_80971040_jp
#define aSMAN_decide_scale_result func_80971054_jp
#define aSMAN_get_snowman_indx func_809710F0_jp
#define aSMAN_set_talk_info_combine_head_init func_8097158C_jp
#define aSMAN_set_talk_info_normal_init func_80971608_jp
#define aSMAN_process_combine_body func_80971954_jp

void aSMAN_actor_ct(Actor* thisx, Game_Play* game_play);
void aSMAN_actor_dt(Actor* thisx, Game_Play* game_play);
void aSMAN_actor_move(Actor* thisx, Game_Play* game_play);
void aSMAN_actor_draw(Actor* thisx, Game_Play* game_play);

extern s32 func_8096EA18_jp(Snowman*, xyz_t*, xyz_t*);
extern s16 atans_table(f32, f32);
extern s32 func_800B579C_jp(void*);
extern s32 func_800B5830_jp(xyz_t*);
extern void func_800B5910_jp(s32);
extern s32 aSMAN_process_combine_body(Snowman*, Game_Play*);
extern xyz_t func_80074208_jp(Actor*, f32, f32);
extern s32 func_800B5880_jp(const xyz_t*, s16);
extern s32 func_800B57D8_jp(s32, const xyz_t*);
extern void aSMAN_process_normal_init(Snowman*);
extern void aSMAN_player_push_free(Game_Play*);

#if 0
ActorProfile Snowman_Profile = {
    /* */ ACTOR_SNOWMAN,
    /* */ ACTOR_PART_4,
    /* */ ACTOR_FLAG_10,
    /* */ 0x800D,
    /* */ OBJECT_25,
    /* */ sizeof(Snowman),
    /* */ aSMAN_actor_ct,
    /* */ aSMAN_actor_dt,
    /* */ aSMAN_actor_move,
    /* */ aSMAN_actor_draw,
    /* */ NULL,
};
#endif

extern ClObjPipe_Init aSMAN_CoInfoData;
extern CollisionCheck_Status_Init aSMAN_StatusData;
#if 0
ClObjPipe_Init aSMAN_CoInfoData = { { OC1_1 | OC1_TYPE_8 | OC1_TYPE_10 | OC1_TYPE_20, OC2_TYPE_20, COLSHAPE_PIPE }, { ELEM_FLAG_1 }, { { 5, 5, 0, { 0, 0, 0 } } } };
CollisionCheck_Status_Init aSMAN_StatusData = { 0, 5, 5, 0, 196 };
#endif

extern void* func_800808E0_jp(s32, s32);
extern void* func_800807E0_jp(s32, s32);
extern s32 D_80971C80_jp[2];

void aSMAN_actor_ct(Actor* thisx, Game_Play* play) {
    Snowman* snowman = (Snowman*)thisx;

    if (thisx->fgName == 0x800D) {
        f32* moveDistance = func_800808E0_jp(0x11, 0);

        if (moveDistance != NULL) {
            snowman->moveDistance = *moveDistance;
        } else {
            func_800807E0_jp(0x11, 0);
            snowman->moveDistance = 0.0f;
        }
    } else {
        f32* moveDistance = func_800808E0_jp(0x11, 1);

        if (moveDistance != NULL) {
            snowman->moveDistance = *moveDistance;
        } else {
            func_800807E0_jp(0x11, 1);
            snowman->moveDistance = 0.0f;
        }
    }

    Shape_Info_init(thisx, 0.0f, mAc_ActorShadowEllipse,
                    10.0f, 10.0f);

    ClObjPipe_ct(play, &snowman->collider);
    ClObjPipe_set5(play, &snowman->collider, thisx,
                   &aSMAN_CoInfoData);
    CollisionCheck_Status_set3(&thisx->colStatus,
                               &aSMAN_StatusData);

    snowman->collisionActor = NULL;
    snowman->timer = 0;
    snowman->snowmanPart =
        D_80971C80_jp[thisx->fgName != 0x800D];

    thisx->terminalVelocity = -30.0f;
    thisx->gravity = 0.8f;
    thisx->speed = 0.0f;

    snowman->baseSpeed = 0.0f;
    snowman->accel = 0.1f;
    snowman->rollSpeed = 0.0f;

    aSMAN_process_normal_init(snowman);

    thisx->scale.x = 0.01f;
    thisx->scale.y = 0.01f;
    thisx->scale.z = 0.01f;
}

void aSNOWMAN_Set_PSnowman_info(Snowman* snowman) {
    SnowmanInfo info;
    xyz_t_move(&info.position, &snowman->fgPos);
    info.data.exists = TRUE;
    info.data.headSize = snowman->normalizedScale * 255.0f;
    info.data.bodySize = snowman->bodyScale * 255.0f;
    info.data.unk3 = snowman->result;
    mCoBG_SetPlussOffset(snowman->actor.world.pos, 0, 100);
    if ((snowman->stateFlags & 0x80) == 0) {
        mSN_regist_snowman_society(&info);
    }
}

extern s32 func_80080F0C_jp(s32, u8);
extern s32 func_80080A50_jp(s32, u8);
void aSMAN_actor_dt(Actor* thisx, Game_Play* play) {
    Snowman* snowman = (Snowman*)thisx;

    ClObjPipe_dt(play, &snowman->collider);
    if (snowman->snowmanPart == 0) {

        if (snowman->stateFlags & 0x20) {
            if (snowman->stateFlags & 1) {
                if (snowman->fgPos.x != 0.0f || snowman->fgPos.z != 0.0f) {
                    aSNOWMAN_Set_PSnowman_info(snowman);
                } else {
                    mCoBG_SetPlussOffset(thisx->world.pos, 0, 100);
                }
            }
            func_80080F0C_jp(0x11, 100);
            func_80080A50_jp(0x11, 0);
        } else {
            if ((snowman->stateFlags & 8) || (snowman->stateFlags & 4) ||
                !mRlib_Set_Position_Check(thisx)) {
                func_80080F0C_jp(0x11, 100);
                func_80080A50_jp(0x11, 0);
            } else {
                f32* moveDistance = func_800808E0_jp(0x11, 0);
                if (moveDistance != NULL) {
                    *moveDistance = snowman->moveDistance;
                }
            }
        }
    } else {

        if (snowman->stateFlags & 0x20) {
            if (snowman->stateFlags & 1) {
                if (snowman->fgPos.x != 0.0f || snowman->fgPos.z != 0.0f) {
                    aSNOWMAN_Set_PSnowman_info(snowman);
                } else {
                    mCoBG_SetPlussOffset(thisx->world.pos, 0, 100);
                }
            }
            func_80080F0C_jp(0x11, 101);
            func_80080A50_jp(0x11, 1);
        } else {
            if ((snowman->stateFlags & 8) || (snowman->stateFlags & 4) ||
                !mRlib_Set_Position_Check(thisx)) {
                func_80080F0C_jp(0x11, 101);
                func_80080A50_jp(0x11, 1);
            } else {
                f32* moveDistance = func_800808E0_jp(0x11, 1);
                if (moveDistance != NULL) {
                    *moveDistance = snowman->moveDistance;
                }
            }
        }
    }
    func_800814B8_jp(0x11, thisx);
}

extern u16 D_80971C88_jp[];
void func_800B2BE0_jp(Game_Play* play);

void aSMAN_GetSnowmanPresentMail(Mail_c* mail) {
    PersonalID_c* id = &common_data.privateInfo->playerId;
    s32 letter = 0x202;
    s32 index = RANDOM(12);
    u16 item;
    char itemName[10];
    s32 headerBackStart;

    letter += index;
    item = D_80971C88_jp[index];
    mIN_copy_name_str(itemName, item);
    mHandbill_Set_free_str(0, itemName, sizeof(itemName));
    mHandbill_Load_HandbillFromRom(mail->content.header, &headerBackStart, mail->content.footer,
                                   mail->content.body, letter);
    mail->content.headerBackStart = headerBackStart;
    mail->content.font = 0;
    mail->content.mailType = 8;
    mail->present = item;
    mail->content.paperType = 12;
    mPr_CopyPersonalID(&mail->header.recipient.personalID, id);
    mail->header.recipient.type = MAIL_NAME_TYPE_PLAYER;
}

void aSMAN_SendPresentMail(void) {
    Mail_c* mail = zelda_malloc(sizeof(Mail_c));

    if (!mLd_PlayerManKindCheck() && mail != NULL && mPO_get_keep_mail_sum() < 5) {
        mMl_clear_mail(mail);
        aSMAN_GetSnowmanPresentMail(mail);
        mPO_receipt_proc(mail, 0);
    }
    zelda_free(mail);
}

s32 aSNOWMAN_player_block_check(Actor* actor, Game_Play* play) {
    Actor* player = (Actor*)get_player_actor_withoutCheck(play);
    s32 playerX;
    s32 playerZ;
    s32 actorX;
    s32 actorZ;

    mFI_Wpos2BlockNum(&playerX, &playerZ, player->world.pos);
    mFI_Wpos2BlockNum(&actorX, &actorZ, actor->world.pos);
    if (playerX == actorX && playerZ == actorZ) {
        return TRUE;
    }
    return FALSE;
}

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/actors/ovl_Snowman/ac_snowman/func_8096E388_jp.s")

void aSMAN_House_Tree_Rev_Check(Snowman* snowman) {
    if (mRlib_HeightGapCheck_And_ReversePos(&snowman->actor) != TRUE) {
        snowman->stateFlags |= 4;
        Actor_delete(&snowman->actor);
    }
}

/* Corresponding GameCube source name, original N64 linker symbol retained. */
#define aSMAN_Make_Effect_Ground func_8096E674_jp
void aSMAN_Make_Effect_Ground(Snowman* snowman, Game_Play* play) {
    Actor* actor = &snowman->actor;

    if (snowman->normalizedScale < 0.2f) {
        return;
    }

    if ((play->state.frameCounter & 0xF) == 0 &&
        actor->colCheck.colResult.unk5 == 9 &&
        actor->speed > 1.0f) {
        xyz_t pos = actor->world.pos;
        s16 arg;
        s16 angle;

        angle = (s16)((fqrand() * 45.0f + 45.0f) *
                      182.0444489f);

        if (play->state.frameCounter & 0x10) {
            angle = -angle;
        }

        arg = actor->speed > 4.0f ? 1 : 0;

        pos.x += (snowman->normalizedScale * 20.0f + 10.0f) *
                 sin_s(angle);
        pos.z += (snowman->normalizedScale * 20.0f + 10.0f) *
                 cos_s(angle);
        pos.y -= snowman->normalizedScale * 20.0f + 10.0f;

        common_data.clip.unk_090->unk_00(
            0x33, pos, 1, actor->world.rot.y,
            (Game*)play, actor->fgName, 0, arg);

        common_data.clip.unk_090->unk_00(
            0x34, pos, 1, actor->world.rot.y,
            (Game*)play, actor->fgName, 0, 0);
    }
}

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/actors/ovl_Snowman/ac_snowman/func_8096E8DC_jp.s")

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/actors/ovl_Snowman/ac_snowman/func_8096EA18_jp.s")

void aSMAN_player_push_free(Game_Play* play) {
    Actor* player = (Actor*)get_player_actor_withoutCheck(play);

    player->speed = 0.0f;
    func_800B2BE0_jp(play);
}

s32 aSMAN_player_push_HitWallCheck(Snowman* self, Game_Play* play) {
    Actor* player = (Actor*)get_player_actor_withoutCheck(play);
    u32 hitWall = player->colCheck.colResult.hitWall;
    u32 hitAttributeWall = player->colCheck.colResult.unk1;
    s16 wallAngle;
    s16 delta;

    if ((hitWall & 1) || (hitAttributeWall & 1)) {
        wallAngle = mRlib_Get_HitWallAngleY(&self->actor);
        delta = wallAngle - player->world.rot.y + 0x8000;
        if ((delta >= 0 ? delta : -delta) > 0x2000) {
            return TRUE;
        }
    }
    return FALSE;
}

s16 aSMAN_get_norm_push_angle_distance(Snowman* snowman, xyz_t* norm, s16 angle) {
    extern s16 atans_table(f32, f32);

    mCoBG_GetBgNorm_FromWpos(norm, snowman->actor.world.pos);
    return (s16)(atans_table(norm->z, norm->x) - angle);
}

void aSMAN_player_push_scroll_request(Snowman* snowman, Game_Play* play) {
    Actor* player = (Actor*)get_player_actor_withoutCheck(play);
    s32 dir;
    xyz_t offset;
    xyz_t rev;
    rev = func_80074208_jp(player, 18.0f, 0.0f);
    dir = func_800B5880_jp(&player->world.pos, player->world.rot.y);
    if (dir != 0) {
        xyz_t_sub(&snowman->actor.world.pos, &player->world.pos, &offset);
        func_800B57D8_jp(dir, &offset);
    } else if (!(fabsf(rev.x) < 0.008f) || !(fabsf(rev.z) < 0.008f)) {
        aSMAN_player_push_free(play);
        aSMAN_process_normal_init(snowman);
    }
}

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/actors/ovl_Snowman/ac_snowman/func_8096EF44_jp.s")

Actor* aSMAN_get_collision_actor(Snowman* self) {
    if (self->collider.base.prop.ocFlags1 & OC1_2) {
        Actor* contact = self->collider.base.oc;
        if (contact != NULL) {
            return contact;
        }
    }
    return NULL;
}


void aSMAN_MakeBreakEffect(Snowman* self, Game_Play* play) {
    xyz_t pos = self->actor.world.pos;
    s16 arg = (s16)(self->normalizedScale * 100.0f);

    pos.y -= self->normalizedScale * 20.0f + 10.0f;
    common_data.clip.unk_090->unk_00(0x64, pos, 1, 0, (Game*)play, self->actor.fgName, arg, 0);
    sAdo_OngenTrgStart(0x143, &self->actor.world.pos);
}

s32 aSMAN_status_check_in_move(Snowman* snowman, Game_Play* play) {
    extern void aSMAN_MakeBreakEffect(Snowman*, Game_Play*);
    extern void aSMAN_player_push_free(Game_Play*);
    extern s32 func_80970468_jp(Snowman*, Game_Play*);
    extern s32 func_80970968_jp(Snowman*, Game_Play*);
    s32 result = FALSE;

    if ((snowman->stateFlags & 2) && !(snowman->stateFlags & 0x20)) {
        snowman->stateFlags |= 4;
        aSMAN_MakeBreakEffect(snowman, play);
        Actor_delete(&snowman->actor);
        result = TRUE;
    }
    if (snowman->stateFlags & 0x20) {
        result = TRUE;
    }
    if (snowman->stateFlags & 8) {
        result = TRUE;
    }
    if ((result == TRUE) && (snowman->action == func_80970468_jp || snowman->action == func_80970968_jp)) {
        aSMAN_player_push_free(play);
    }
    return result;
}

void aSMAN_position_move(Snowman* snowman) {
    extern s32 chase_f(f32*, f32, f32);
    extern s32 func_80970968_jp(Snowman*, Game_Play*);
    extern s32 aSMAN_process_combine_body(Snowman*, Game_Play*);

    s_xyz* groundAngle = &snowman->groundAngle;

    mCoBG_GetBgY_AngleS_FromWpos(groundAngle, snowman->actor.world.pos, 0.0f);
    chase_f(&snowman->actor.speed, snowman->baseSpeed, snowman->accel);
    if ((snowman->stateFlags & 0x20) || (snowman->stateFlags & 8) ||
        snowman->action == aSMAN_process_combine_body || snowman->action == func_80970968_jp) {
        return;
    }
    Actor_position_speed_set(&snowman->actor);
    mRlib_position_move_for_sloop(&snowman->actor, groundAngle);
}

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/actors/ovl_Snowman/ac_snowman/func_8096F348_jp.s")

extern u32 func_80070D28_jp(xyz_t, s8*);
extern s32 func_80073680_jp(xyz_t*, s32);
extern s32 mFI_Wpos2UtNum_inBlock(s32*, s32*, xyz_t);
extern s32 func_80970468_jp(Snowman*, Game_Play*);
extern void func_8097112C_jp(Snowman*, Game_Play*);
extern void aSMAN_process_combine_body_init(Snowman*);
#define aSMAN_snowman_hit_check func_8096F654_jp
s32 aSMAN_snowman_hit_check(Snowman* snowman, Game_Play* play, Actor* otherActor) {
    s32 utX;
    s32 utZ;

    snowman->collisionActor = otherActor;
    if (otherActor->name == 0x1B) {
        Snowman* other = (Snowman*)otherActor;
        u32 attr;
        xyz_t center;

        if (snowman->actor.speed >= otherActor->speed) {
            mFI_Wpos2UtCenterWpos(&center, otherActor->world.pos);
        } else {
            mFI_Wpos2UtCenterWpos(&center, snowman->actor.world.pos);
        }
        attr = func_80070D28_jp(center, NULL);
        mFI_Wpos2UtNum_inBlock(&utX, &utZ, center);
        if (attr == 7 || attr == 0x17 || func_80073680_jp(&center, FALSE) ||
            utX == 0 || utX == 15 || utZ == 0 || utZ == 15 ||
            (other->stateFlags & 8) != 0 || other->groundAngle.x != 0 ||
            other->groundAngle.z != 0 || !aSNOWMAN_player_block_check(&snowman->actor, play)) {
            return FALSE;
        }

        if (snowman->snowmanPart != other->snowmanPart &&
            snowman->normalizedScale > 0.2f && other->normalizedScale > 0.2f) {
            snowman->actor.colStatus.mass = 0xFE;
            otherActor->colStatus.mass = 0xFE;
            if (other->action == func_80970468_jp || snowman->action == func_80970468_jp) {
                aSMAN_player_push_free(play);
            }
            if (snowman->actor.speed >= otherActor->speed) {
                other->collisionActor = &snowman->actor;
                func_8097112C_jp(snowman, play);
                aSMAN_process_combine_body_init(other);
            } else {
                other->collisionActor = &snowman->actor;
                aSMAN_process_combine_body_init(snowman);
                func_8097112C_jp(other, play);
            }
            return TRUE;
        }
        return FALSE;
    }
    return FALSE;
}

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/actors/ovl_Snowman/ac_snowman/func_8096F8C4_jp.s")

void aSMAN_set_speed_relations_norm(Snowman* snowman) {
    xyz_t* pos = &snowman->actor.world.pos;
    xyz_t norm;
    if (func_8096EA18_jp(snowman, &norm, pos) &&
        (!(fabsf(norm.x) < 0.008f) || !(fabsf(norm.z) < 0.008f))) {
        f32 vel = snowman->normalizedScale * 0.099999994f + 0.3f;
        snowman->actor.velocity.x += norm.x * vel;
        snowman->actor.velocity.z += norm.z * vel;
        snowman->actor.world.rot.y = atans_table(snowman->actor.velocity.z, snowman->actor.velocity.x);
        snowman->baseSpeed = sqrtf(snowman->actor.velocity.z * snowman->actor.velocity.z +
                                  snowman->actor.velocity.x * snowman->actor.velocity.x);
        snowman->accel = 0.0f;
    } else {
        snowman->baseSpeed = 0.0f;
        snowman->accel = 0.1f - snowman->normalizedScale * 0.05f;
    }
    snowman->actor.terminalVelocity = -30.0f;
    snowman->actor.gravity = 0.8f;
    snowman->rollSpeed = snowman->actor.speed;
}

#include "m_collision_bg.h"
#include "m_lib.h"

extern s16 D_80971CF4_jp[];

/* GameCube aSMAN_set_speed_relations_swim; native frame timing. */
void func_8096FBDC_jp(Actor* actor) {
    Snowman* snowman = (Snowman*)actor;
    xyz_t flow;
    s16 flowAngle;
    f32 waterHeight;

    waterHeight = mCoBG_GetWaterHeight_File(
        actor->world.pos, "../ac_snowman.c", 1315);

    mCoBG_GetWaterFlow(
        &flow, actor->colCheck.colResult.unk5);

    flowAngle = atans_table(flow.z, flow.x);

    chase_angle(
        &actor->world.rot.y, flowAngle,
        D_80971CF4_jp[
            ABS((s16)(actor->world.rot.y - flowAngle)) > 0x4000]);

    if (actor->world.pos.y < waterHeight) {
        actor->terminalVelocity = 1.0f;
    } else {
        actor->terminalVelocity = -1.0f;
    }

    actor->gravity = 0.2f;
    snowman->baseSpeed = 1.0f;
    snowman->accel = 0.2f;
    add_calc0(&snowman->rollSpeed, 0.5f, 0.5f);
}

void aSMAN_calc_axis(Snowman* snowman) {
    extern s32 func_80970968_jp(Snowman*, Game_Play*);
    extern s32 func_80970A90_jp(Snowman*, Game_Play*);

    if (!(fabsf(snowman->rollSpeed) < 0.008f) && snowman->action != func_80970968_jp) {
        s16 angle = (s16)(snowman->rollSpeed * (65536.0f /
            (((snowman->normalizedScale * 20.0f + 10.0f) * 2.0f) * 3.14f)));

        if (snowman->action == func_80970A90_jp) {
            f32 rate = (-1.0f - snowman->actor.velocity.y) / -2.0f;
            angle *= rate;
        }
        mRlib_Roll_Matrix_to_s_xyz(&snowman->actor, &snowman->headRot, angle);
    }
}

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/actors/ovl_Snowman/ac_snowman/func_8096FDF0_jp.s")

void aSMAN_calc_objChkRange(Snowman* snowman) {
    snowman->collider.attribute.dim.height = (snowman->normalizedScale * 15.0f + 5.0f) * 2.5f;
    snowman->collider.attribute.dim.yShift = -(snowman->normalizedScale * 15.0f + 5.0f);
    if (snowman->stateFlags & 8) {
        snowman->collider.attribute.dim.radius = 20;
        snowman->actor.colStatus.mass = 254;
    } else if (snowman->action == aSMAN_process_combine_body && !(snowman->stateFlags & 0x20)) {
        snowman->collider.attribute.dim.radius = 20;
    } else {
        snowman->collider.attribute.dim.radius = snowman->normalizedScale * 15.0f + 5.0f;
        snowman->actor.colStatus.mass = MIN(snowman->normalizedScale * 375.0f, 250.0f);
    }
}

extern s32 func_800B5760_jp(void*);
extern s32 func_800B2BA0_jp(Game_Play*, void*);
extern void aSMAN_process_player_push_init(Snowman*, Game_Play*);
extern void aSMAN_process_hole_init(Snowman*);
extern void func_80970CAC_jp(Snowman*);
#define aSMAN_Player_push_Request func_809700F4_jp
s32 aSMAN_Player_push_Request(Snowman* snowman, Game_Play* play) {
    Actor* actor = &snowman->actor;
    Actor* player = (Actor*)get_player_actor_withoutCheck(play);
    f32 dist = actor->xzDistToPlayer;
    f32 y = actor->world.pos.y - player->world.pos.y - (snowman->normalizedScale * 20.0f + 10.0f);
    f32 movePercent = gamePT->controller.moveR;
    s16 playerAngle = search_position_angleY(&player->world.pos, &actor->world.pos);
    s16 moveAngle = gamePT->controller.moveAngle + 0x4000;
    s16 diffAngle = moveAngle - playerAngle;

    if (func_800B5760_jp(actor)) {
        aSMAN_process_player_push_init(snowman, play);
        return TRUE;
    }

    if (snowman->stateFlags & 8) {
        aSMAN_process_hole_init(snowman);
        return FALSE;
    }
    if (!actor->colCheck.colResult.onGround) {
        func_80970CAC_jp(snowman);
        return FALSE;
    }
    if (snowman->normalizedScale > 0.2f && dist < (snowman->normalizedScale * 20.0f + 10.0f) + 15.0f) {
        s32 timer;
        timer = snowman->timer;
        if (snowman->timer >= 16) {
            timer = 16;
        } else {
            snowman->timer++;
        }
        if (timer == 16 && y > -10.0f && y < 25.0f && movePercent > 0.0f && actor->speed < 3.0f) {
            if ((diffAngle >= 0 ? diffAngle : -diffAngle) < 0x271C) {
                func_800B2BA0_jp(play, actor);
            }
        }
    }
    return FALSE;
}

void aSMAN_process_normal_init(Snowman* snowman) {
    extern s32 aSMAN_process_normal(Snowman*, Game_Play*);

    snowman->timer = 0;
    snowman->accel = 0.1f;
    snowman->action = aSMAN_process_normal;
}

s32 aSMAN_process_normal(Snowman* snowman, Game_Play* play) {
    extern s32 func_809700F4_jp(Snowman*, Game_Play*);
    extern void func_8096FAAC_jp(Snowman*);
    extern void func_8096E674_jp(Snowman*, Game_Play*);
    extern void func_8096F8C4_jp(Snowman*, Game_Play*);
    extern void aSMAN_House_Tree_Rev_Check(Snowman*);
    extern void func_8096FDF0_jp(Snowman*);

    if (func_809700F4_jp(snowman, play)) {
        return FALSE;
    }
    func_8096FAAC_jp(snowman);
    func_8096E674_jp(snowman, play);
    func_8096F8C4_jp(snowman, play);
    aSMAN_House_Tree_Rev_Check(snowman);
    mRlib_spdXZ_to_spdF_Angle(&snowman->actor.velocity, &snowman->actor.speed, &snowman->actor.world.rot.y);
    func_8096FDF0_jp(snowman);
    return TRUE;
}

void aSMAN_process_player_push_init(Snowman* snowman, Game_Play* play) {
    extern s32 func_80970968_jp(Snowman*, Game_Play*);
    extern s32 func_80970468_jp(Snowman*, Game_Play*);
    Actor* player = (Actor*)get_player_actor_withoutCheck(play);
    f32 speed = player->speed / 7.5f;
    f32 rate = 3.0f - snowman->normalizedScale * 1.5f;

    if (snowman->action != func_80970968_jp) {
        snowman->actor.speed = (rate * speed) * (1.0f - snowman->normalizedScale) * 1.15f;
        snowman->accel = 0.0f;
    }
    snowman->timer = 0;
    snowman->action = func_80970468_jp;
}

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/actors/ovl_Snowman/ac_snowman/func_80970468_jp.s")

void aSMAN_process_player_push_scroll_init(Snowman* snowman) {
    extern s32 func_80970968_jp(Snowman*, Game_Play*);
    snowman->action = func_80970968_jp;
}

s32 aSMAN_process_player_push_scroll(Snowman* snowman, Game_Play* play) {
    Actor* actor = &snowman->actor;
    if (!func_800B579C_jp(actor)) {
        aSMAN_process_player_push_init(snowman, play);
    } else {
        xyz_t pos;
        f32 revX = snowman->reversePos.x;
        f32 revZ = snowman->reversePos.z;
        f32 revXZ = sqrtf(revX * revX + revZ * revZ);
        func_800B5830_jp(&pos);
        actor->world.pos = pos;
        if ((snowman->stateFlags & 2) || revXZ > (snowman->normalizedScale * 20.0f + 10.0f) * 0.5f) {
            snowman->stateFlags |= 4;
            snowman->stateFlags |= 2;
            func_800B5910_jp(TRUE);
            return FALSE;
        }
    }
    return TRUE;
}

void aSMAN_process_swim_init(Snowman* snowman) {
    extern s32 func_80970A90_jp(Snowman*, Game_Play*);

    snowman->actor.shape.drawShadow = FALSE;
    snowman->timer = 0;
    snowman->stateFlags |= 4;
    snowman->action = func_80970A90_jp;
}

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/actors/ovl_Snowman/ac_snowman/func_80970A90_jp.s")

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/actors/ovl_Snowman/ac_snowman/func_80970CAC_jp.s")

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/actors/ovl_Snowman/ac_snowman/func_80970DA4_jp.s")

void aSMAN_process_hole_init(Snowman* snowman) {
    extern s32 aSMAN_process_hole(Snowman*, Game_Play*);

    snowman->actor.gravity = 0.0f;
    snowman->actor.speed = 0.0f;
    snowman->rollSpeed = 0.0f;
    snowman->accel = 0.1f;
    snowman->baseSpeed = 0.0f;
    snowman->action = aSMAN_process_hole;
}

s32 aSMAN_process_hole(Snowman* snowman UNUSED, Game_Play* play UNUSED) {
    return TRUE;
}

s32 aSMAN_decide_scale_result(f32 headScale, f32 bodyScale) {
    f32 ratio = headScale / bodyScale;
    f32 delta = ratio >= 0.85f ? ratio - 0.85f : -(ratio - 0.85f);
    s32 result;

    if (delta <= 0.05f) {
        result = 0;
    } else if (delta <= 0.15f) {
        result = 1;
    } else if (delta <= 0.25f) {
        result = 2;
    } else {
        result = 3;
    }
    return result;
}

s32 aSMAN_get_snowman_indx(void) {
    SnowmanData* record = common_data.save.snowmanData;
    s32 i;

    for (i = 0; i < SNOWMAN_SAVE_COUNT; i++, record++) {
        if (!record->exists) {
            return i;
        }
    }
    return -1;
}

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/actors/ovl_Snowman/ac_snowman/func_8097112C_jp.s")

extern s32 func_800B3588_jp(Game_Play*, void*);
extern void func_800B2244_jp(Actor*);
extern void func_8096E388_jp(Snowman*);
extern void func_80971644_jp(Snowman*);

/* GameCube aSMAN_process_combine_head_jump; native frame timing and flags retained. */
#define aSMAN_process_combine_head_jump func_80971354_jp
s32 aSMAN_process_combine_head_jump(Snowman* snowman, Game_Play* play) {
    Actor* actor = &snowman->actor;

    if (snowman->timer == 0 &&
        func_800B3588_jp(play, actor)) {
        func_800B2244_jp(actor);
    }

    if (snowman->timer == 30) {
        s32 i;
        s16 angle = -0x4000;
        xyz_t pos = actor->world.pos;

        pos.y -=
            (snowman->normalizedScale * 20.0f + 10.0f) *
            0.7f;

        for (i = 0; i < 5; i++) {
            common_data.clip.unk_090->unk_00(
                1, pos, 1, angle, (Game*)play,
                actor->fgName, 0, 9);
            angle += 0x2000;
        }

        snowman->stateFlags |= 1;
        actor->shape.unk_08 = 0.0f;
        func_8096E388_jp(snowman);
        func_80971644_jp(snowman);
        return FALSE;
    } else {
        xyz_t_sub(&actor->world.pos,
                  &snowman->motionOffset,
                  &actor->world.pos);

        actor->shape.unk_08 =
            (snowman->timer * -0.53333336f * snowman->timer +
             16.0f * snowman->timer) * 25.0f;

        add_calc_short_angle2(
            &snowman->headRot.x, 0, 0.5f, 0x2000, 182);
        add_calc_short_angle2(
            &snowman->headRot.y, 0, 0.5f, 0x2000, 182);
        add_calc_short_angle2(
            &snowman->headRot.z, 0, 0.5f, 0x2000, 182);

        snowman->timer++;
        return TRUE;
    }
}


void aSMAN_set_talk_info_combine_head_init(Snowman* snowman) {
    extern s_xyz D_8010F4AC_jp;
    extern s32 D_80971CF8_jp[];
    extern void mDemo_Set_msg_num(s32);
    extern void mDemo_Set_talk_turn(u8);

    snowman->headRot = D_8010F4AC_jp;
    mDemo_Set_msg_num(D_80971CF8_jp[snowman->result] + RANDOM(3));
    mDemo_Set_talk_turn(TRUE);
}

void aSMAN_set_talk_info_normal_init(Snowman* snowman) {
    extern void mDemo_Set_msg_num(s32);
    extern void mDemo_Set_ListenAble(void);
    extern void mDemo_Set_camera(u8);

    mDemo_Set_msg_num(snowman->message);
    mDemo_Set_ListenAble();
    mDemo_Set_camera(1);
    mPlib_Set_able_hand_all_item_in_demo(FALSE);
}

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/actors/ovl_Snowman/ac_snowman/func_80971644_jp.s")

s32 func_80971780_jp(Snowman* self, Game_Play* play) {
    extern void func_800BC830_jp(xyz_t);
    Actor* actor = &self->actor;

    if ((self->stateFlags & 0x40) == 0) {
        if (mDemo_Check(8, actor) == TRUE) {
            if (!mDemo_Check_ListenAble()) {
                mDemo_Set_ListenAble();
                mDemo_Set_camera(1);
                mPlib_Set_able_hand_all_item_in_demo(FALSE);
            }
        } else {
            self->stateFlags |= 0x40;
        }
    } else if (!mRlib_PSnowman_NormalTalk(
                   actor, play, &self->impactSpeed,
                   aSMAN_set_talk_info_normal_init)) {
        Snowman* parent = (Snowman*)actor->parent;

        self->stateFlags |= 4;
        self->stateFlags |= 0x80;
        parent->stateFlags |= 0x80;
        aSMAN_MakeBreakEffect(self, play);
        func_800BC830_jp(actor->world.pos);
        Actor_delete(actor);
        return FALSE;
    }

    return TRUE;
}


void aSMAN_process_combine_body_init(Snowman* snowman) {
    Actor* actor = &snowman->actor;
    xyz_t pos;
    f32 speedX;
    f32 speedZ;
    mFI_Wpos2UtCenterWpos(&pos, actor->world.pos);
    xyz_t_sub(&actor->world.pos, &pos, &snowman->motionOffset);
    xyz_t_mult_v(&snowman->motionOffset, 1.0f / 30.0f);
    speedX = snowman->motionOffset.x;
    speedZ = snowman->motionOffset.z;
    snowman->rollSpeed = sqrtf(speedX * speedX + speedZ * speedZ);
    actor->world.rot.y = atans_table(-speedZ, -speedX);
    snowman->timer = 0;
    actor->speed = 0.0f;
    snowman->accel = 0.0f;
    snowman->baseSpeed = 0.0f;
    snowman->action = aSMAN_process_combine_body;
}

s32 aSMAN_process_combine_body(Snowman* snowman, Game_Play* play) {
    extern void aSMAN_MakeBreakEffect(Snowman*, Game_Play*);
    extern void xyz_t_sub(xyz_t*, xyz_t*, xyz_t*);

    if (!(snowman->stateFlags & 0x20)) {
        if (snowman->timer >= 30) {
            snowman->stateFlags |= 0x20;
            snowman->rollSpeed = 0.0f;
        } else {
            xyz_t_sub(&snowman->actor.world.pos, &snowman->motionOffset, &snowman->actor.world.pos);
            snowman->timer++;
        }
    }
    if (snowman->stateFlags & 0x80) {
        snowman->stateFlags |= 4;
        aSMAN_MakeBreakEffect(snowman, play);
        Actor_delete(&snowman->actor);
    }
    return TRUE;
}

void aSMAN_actor_move(Actor* actor, Game_Play* play) {
    extern s32 func_80971780_jp(Snowman*, Game_Play*);
    extern void func_8096F348_jp(Snowman*, Game_Play*);
    extern void func_8096FF24_jp(Snowman*);
    extern void aSMAN_calc_axis(Snowman*);
    Snowman* snowman = (Snowman*)actor;
    ClObjPipe* pipe;

    if (!(actor->flags & 0x40)) {
        if ((snowman->stateFlags & 0x20) && (snowman->stateFlags & 1) &&
            !aSNOWMAN_player_block_check(actor, play) && (snowman->stateFlags & 0x40)) {
            Actor_delete(actor);
            Actor_delete(actor->parent);
            return;
        } else if (actor->speed == 0.0f && snowman->action != func_80971780_jp) {
            snowman->collider.base.prop.ocFlags1 &= ~2;
            snowman->collider.base.oc = NULL;
            return;
        }
    }

    aSMAN_status_check_in_move(snowman, play);
    aSMAN_position_move(snowman);
    func_8096F348_jp(snowman, play);
    snowman->action(snowman, play);
    func_8096FF24_jp(snowman);
    aSMAN_calc_axis(snowman);

    pipe = &snowman->collider;
    if (!(snowman->stateFlags & 0x20)) {
        CollisionCheck_Uty_ActorWorldPosSetPipeC(actor, pipe);
        CollisionCheck_setOC(play, &play->unk_2138, &pipe->base);
    }
}

void aSMAN_actor_draw(Actor* actor, Game_Play* play) {
    extern Gfx* D_80971D08_jp[];
    Snowman* snowman = (Snowman*)actor;
    GraphicsContext* gfx = ((Game*)play)->gfxCtx;
    s32 model;

    if (!(snowman->stateFlags & 1)) {
        Matrix_translate(0.0f, snowman->drawOffsetY, 0.0f, 1);
        Matrix_rotateXYZ(snowman->headRot.x, snowman->headRot.y, snowman->headRot.z, 1);
        model = 1;
    } else {
        model = 0;
        mRlib_PSnowmanBreakNeckSwing(snowman->impactSpeed, snowman->normalizedScale, &snowman->headRot.y);
    }

    _texture_z_light_fog_prim(gfx);
    OPEN_POLY_OPA_DISP(gfx);
    gDPPipeSync(__polyOpa++);
    gSPMatrix(__polyOpa++, _Matrix_to_Mtx_new(gfx), G_MTX_NOPUSH | G_MTX_LOAD | G_MTX_MODELVIEW);
    gSPDisplayList(__polyOpa++, D_80971D08_jp[model]);
    CLOSE_POLY_OPA_DISP(gfx);
}
