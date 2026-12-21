#include "ac_snowman.h"
#include "m_actor_dlftbls.h"
#include "m_object.h"
#include "m_common_data.h"
#include "m_handbill.h"
#include "m_malloc.h"
#include "m_land.h"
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

void aSMAN_actor_ct(Actor* thisx, Game_Play* game_play);
void aSMAN_actor_dt(Actor* thisx, Game_Play* game_play);
void aSMAN_actor_move(Actor* thisx, Game_Play* game_play);
void aSMAN_actor_draw(Actor* thisx, Game_Play* game_play);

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

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/actors/ovl_Snowman/ac_snowman/aSMAN_actor_ct.s")

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/actors/ovl_Snowman/ac_snowman/func_8096DDAC_jp.s")

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/actors/ovl_Snowman/ac_snowman/aSMAN_actor_dt.s")

extern u16 D_80971C88_jp[];
void func_800B2BE0_jp(Game_Play* play);

void func_8096E1A4_jp(Mail_c* mail) {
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

void func_8096E274_jp(void) {
    Mail_c* mail = zelda_malloc(sizeof(Mail_c));

    if (!mLd_PlayerManKindCheck() && mail != NULL && mPO_get_keep_mail_sum() < 5) {
        mMl_clear_mail(mail);
        func_8096E1A4_jp(mail);
        mPO_receipt_proc(mail, 0);
    }
    zelda_free(mail);
}

s32 func_8096E2EC_jp(Actor* actor, Game_Play* play) {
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

void func_8096E638_jp(Snowman* snowman) {
    if (mRlib_HeightGapCheck_And_ReversePos(&snowman->actor) != TRUE) {
        *(s16*)((u8*)snowman + 0x1F8) |= 4;
        Actor_delete(&snowman->actor);
    }
}

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/actors/ovl_Snowman/ac_snowman/func_8096E674_jp.s")

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/actors/ovl_Snowman/ac_snowman/func_8096E8DC_jp.s")

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/actors/ovl_Snowman/ac_snowman/func_8096EA18_jp.s")

void func_8096ED34_jp(Game_Play* play) {
    Actor* player = (Actor*)get_player_actor_withoutCheck(play);

    player->speed = 0.0f;
    func_800B2BE0_jp(play);
}

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/actors/ovl_Snowman/ac_snowman/func_8096ED6C_jp.s")

s16 func_8096EE0C_jp(Snowman* snowman, xyz_t* norm, s16 angle) {
    extern s16 atans_table(f32, f32);

    mCoBG_GetBgNorm_FromWpos(norm, snowman->actor.world.pos);
    return (s16)(atans_table(norm->z, norm->x) - angle);
}

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/actors/ovl_Snowman/ac_snowman/func_8096EE74_jp.s")

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/actors/ovl_Snowman/ac_snowman/func_8096EF44_jp.s")

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/actors/ovl_Snowman/ac_snowman/func_8096F0BC_jp.s")

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/actors/ovl_Snowman/ac_snowman/func_8096F0EC_jp.s")

s32 func_8096F1E4_jp(Snowman* snowman, Game_Play* play) {
    extern void func_8096F0EC_jp(Snowman*, Game_Play*);
    extern void func_8096ED34_jp(Game_Play*);
    extern s32 func_80970468_jp(Snowman*, Game_Play*);
    extern s32 func_80970968_jp(Snowman*, Game_Play*);
    s32 result = FALSE;

    if ((snowman->stateFlags & 2) && !(snowman->stateFlags & 0x20)) {
        snowman->stateFlags |= 4;
        func_8096F0EC_jp(snowman, play);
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
        func_8096ED34_jp(play);
    }
    return result;
}

void func_8096F298_jp(Snowman* snowman) {
    extern s32 chase_f(f32*, f32, f32);
    extern s32 func_80970968_jp(Snowman*, Game_Play*);
    extern s32 func_80971954_jp(Snowman*, Game_Play*);

    s_xyz* groundAngle = &snowman->groundAngle;

    mCoBG_GetBgY_AngleS_FromWpos(groundAngle, snowman->actor.world.pos, 0.0f);
    chase_f(&snowman->actor.speed, snowman->baseSpeed, snowman->accel);
    if ((snowman->stateFlags & 0x20) || (snowman->stateFlags & 8) ||
        snowman->action == func_80971954_jp || snowman->action == func_80970968_jp) {
        return;
    }
    Actor_position_speed_set(&snowman->actor);
    mRlib_position_move_for_sloop(&snowman->actor, groundAngle);
}

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/actors/ovl_Snowman/ac_snowman/func_8096F348_jp.s")

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/actors/ovl_Snowman/ac_snowman/func_8096F654_jp.s")

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/actors/ovl_Snowman/ac_snowman/func_8096F8C4_jp.s")

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/actors/ovl_Snowman/ac_snowman/func_8096FAAC_jp.s")

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/actors/ovl_Snowman/ac_snowman/func_8096FBDC_jp.s")

void func_8096FD08_jp(Snowman* snowman) {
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

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/actors/ovl_Snowman/ac_snowman/func_8096FF24_jp.s")

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/actors/ovl_Snowman/ac_snowman/func_809700F4_jp.s")

void func_80970318_jp(Snowman* snowman) {
    extern s32 func_8097033C_jp(Snowman*, Game_Play*);

    snowman->timer = 0;
    snowman->accel = 0.1f;
    snowman->action = func_8097033C_jp;
}

s32 func_8097033C_jp(Snowman* snowman, Game_Play* play) {
    extern s32 func_809700F4_jp(Snowman*, Game_Play*);
    extern void func_8096FAAC_jp(Snowman*);
    extern void func_8096E674_jp(Snowman*, Game_Play*);
    extern void func_8096F8C4_jp(Snowman*, Game_Play*);
    extern void func_8096E638_jp(Snowman*);
    extern void func_8096FDF0_jp(Snowman*);

    if (func_809700F4_jp(snowman, play)) {
        return FALSE;
    }
    func_8096FAAC_jp(snowman);
    func_8096E674_jp(snowman, play);
    func_8096F8C4_jp(snowman, play);
    func_8096E638_jp(snowman);
    mRlib_spdXZ_to_spdF_Angle(&snowman->actor.velocity, &snowman->actor.speed, &snowman->actor.world.rot.y);
    func_8096FDF0_jp(snowman);
    return TRUE;
}

void func_809703C4_jp(Snowman* snowman, Game_Play* play) {
    extern s32 func_80970968_jp(Snowman*, Game_Play*);
    extern s32 func_80970468_jp(Snowman*, Game_Play*);
    Actor* player = get_player_actor_withoutCheck(play);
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

void func_80970954_jp(Snowman* snowman) {
    extern s32 func_80970968_jp(Snowman*, Game_Play*);
    snowman->action = func_80970968_jp;
}

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/actors/ovl_Snowman/ac_snowman/func_80970968_jp.s")

void func_80970A68_jp(Snowman* snowman) {
    extern s32 func_80970A90_jp(Snowman*, Game_Play*);

    snowman->actor.shape.drawShadow = FALSE;
    snowman->timer = 0;
    snowman->stateFlags |= 4;
    snowman->action = func_80970A90_jp;
}

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/actors/ovl_Snowman/ac_snowman/func_80970A90_jp.s")

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/actors/ovl_Snowman/ac_snowman/func_80970CAC_jp.s")

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/actors/ovl_Snowman/ac_snowman/func_80970DA4_jp.s")

void func_8097100C_jp(Snowman* snowman) {
    extern s32 func_80971040_jp(Snowman*, Game_Play*);

    snowman->actor.gravity = 0.0f;
    snowman->actor.speed = 0.0f;
    snowman->rollSpeed = 0.0f;
    snowman->accel = 0.1f;
    snowman->baseSpeed = 0.0f;
    snowman->action = func_80971040_jp;
}

s32 func_80971040_jp(Snowman* snowman UNUSED, Game_Play* play UNUSED) {
    return TRUE;
}

s32 func_80971054_jp(f32 headScale, f32 bodyScale) {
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

s32 func_809710F0_jp(void) {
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

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/actors/ovl_Snowman/ac_snowman/func_80971354_jp.s")

void func_8097158C_jp(Snowman* snowman) {
    extern s_xyz D_8010F4AC_jp;
    extern s32 D_80971CF8_jp[];
    extern void mDemo_Set_msg_num(s32);
    extern void mDemo_Set_talk_turn(u8);

    snowman->headRot = D_8010F4AC_jp;
    mDemo_Set_msg_num(D_80971CF8_jp[snowman->result] + RANDOM(3));
    mDemo_Set_talk_turn(TRUE);
}

void func_80971608_jp(Snowman* snowman) {
    extern void mDemo_Set_msg_num(s32);
    extern void mDemo_Set_ListenAble(void);
    extern void mDemo_Set_camera(u8);

    mDemo_Set_msg_num(snowman->message);
    mDemo_Set_ListenAble();
    mDemo_Set_camera(1);
    mPlib_Set_able_hand_all_item_in_demo(FALSE);
}

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/actors/ovl_Snowman/ac_snowman/func_80971644_jp.s")

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/actors/ovl_Snowman/ac_snowman/func_80971780_jp.s")

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/actors/ovl_Snowman/ac_snowman/func_80971894_jp.s")

s32 func_80971954_jp(Snowman* snowman, Game_Play* play) {
    extern void func_8096F0EC_jp(Snowman*, Game_Play*);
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
        func_8096F0EC_jp(snowman, play);
        Actor_delete(&snowman->actor);
    }
    return TRUE;
}

void aSMAN_actor_move(Actor* actor, Game_Play* play) {
    extern s32 func_80971780_jp(Snowman*, Game_Play*);
    extern void func_8096F348_jp(Snowman*, Game_Play*);
    extern void func_8096FF24_jp(Snowman*);
    extern void func_8096FD08_jp(Snowman*);
    Snowman* snowman = (Snowman*)actor;
    ClObjPipe* pipe;

    if (!(actor->flags & 0x40)) {
        if ((snowman->stateFlags & 0x20) && (snowman->stateFlags & 1) &&
            !func_8096E2EC_jp(actor, play) && (snowman->stateFlags & 0x40)) {
            Actor_delete(actor);
            Actor_delete(actor->parent);
            return;
        } else if (actor->speed == 0.0f && snowman->action != func_80971780_jp) {
            snowman->collider.base.prop.ocFlags1 &= ~2;
            snowman->collider.base.oc = NULL;
            return;
        }
    }

    func_8096F1E4_jp(snowman, play);
    func_8096F298_jp(snowman);
    func_8096F348_jp(snowman, play);
    snowman->action(snowman, play);
    func_8096FF24_jp(snowman);
    func_8096FD08_jp(snowman);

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
