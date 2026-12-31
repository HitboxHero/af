#define aUKI_wait func_80A66048_jp
#include "sys_matrix.h"
#include "m_actor_shadow.h"
#include "code_variables.h"
#include "m_lib.h"
#define aUKI_color func_80A65BA8_jp
#include "libc/stddef.h"
#include "ac_uki.h"
#include "libc/stddef.h"
extern u32 func_80070D28_jp(xyz_t, s8*);

typedef char Uki_touch_timer_check[(offsetof(Uki, touchTimer) == 0x266) ? 1 : -1];
typedef char UkiRangeOffset[(offsetof(Uki, range) == 0x20C) ? 1 : -1];
typedef char UkiCoastAngleOffset[(offsetof(Uki, unk_2B0) == 0x2B0) ? 1 : -1];
#include "m_actor_dlftbls.h"
#include "m_object.h"
#include "audio.h"
#include "sys_math_atan.h"
#include "overlays/gamestates/ovl_play/m_play.h"

void aUKI_actor_ct(Actor* thisx, Game_Play* game_play);
void aUKI_actor_dt(Actor* thisx, Game_Play* game_play);
void aUKI_actor_move(Actor* thisx, Game_Play* game_play);
void func_80A66978_jp(Actor* thisx, Game_Play* game_play);

#if 0
ActorProfile Uki_Profile = {
    /* */ ACTOR_UKI,
    /* */ ACTOR_PART_4,
    /* */ ACTOR_FLAG_10,
    /* */ 0x8012,
    /* */ OBJECT_48,
    /* */ sizeof(Uki),
    /* */ aUKI_actor_ct,
    /* */ aUKI_actor_dt,
    /* */ aUKI_actor_move,
    /* */ func_80A66978_jp,
    /* */ NULL,
};
#endif

extern ClObjPipe_Init aUKI_CoInfoData;
extern CollisionCheck_Status_Init aUKI_StatusData;
#if 0
ClObjPipe_Init aUKI_CoInfoData = { { OC1_1 | OC1_4 | OC1_TYPE_8 | OC1_TYPE_10 | OC1_TYPE_20, OC2_TYPE_20, COLSHAPE_JNTSPH }, { ELEM_FLAG_1 }, { { 8, 8, 0, { 0, 0, 0 } } }, };
CollisionCheck_Status_Init aUKI_StatusData = { 0, 8, 8, 0, 50, };
#endif

#define aUKI_parabola_init func_80A65464_jp
typedef char UkiVecOffset[(offsetof(Uki, parabolaVec) == 0x1DC) ? 1 : -1];
typedef char UkiAccOffset[(offsetof(Uki, parabolaAcc) == 0x1F4) ? 1 : -1];
typedef char UkiAngleOffset[(offsetof(Uki, angleX) == 0x280) ? 1 : -1];
typedef char UkiPhaseOffset[(offsetof(Uki, oscillationPhase) == 0x286) ? 1 : -1];
typedef char UkiSizeCheck[(sizeof(Uki) == 0x2B8) ? 1 : -1];

void func_80A64B68_jp(Uki*, const xyz_t*, const xyz_t*, s32, s32);
u16 func_80A64BAC_jp(Uki*);

typedef char UkiMatrixOffset[(offsetof(Uki, mtxf) == 0x198) ? 1 : -1];
typedef char UkiSetterOffset[(offsetof(Uki, setValue) == 0x210) ? 1 : -1];
typedef char UkiGetterOffset[(offsetof(Uki, getFishType) == 0x214) ? 1 : -1];
typedef char UkiCoastOffset[(offsetof(Uki, coastFlag) == 0x2B4) ? 1 : -1];

void aUKI_actor_ct(Actor* actor, Game_Play* play) {
    Uki* uki = (Uki*)actor;

    Shape_Info_init(actor, 0.0f, mAc_ActorShadowEllipse,
                    4.5f, 8.5f);
    actor->shape.drawShadow = FALSE;

    ClObjPipe_ct(play, &uki->collider);
    ClObjPipe_set5(play, &uki->collider, actor, &aUKI_CoInfoData);
    CollisionCheck_Status_set3(&actor->colStatus,
                               &aUKI_StatusData);

    actor->terminalVelocity = -20.0f;
    actor->gravity = 1.2f;
    actor->speed = 0.0f;
    uki->unk194 = 0.0f;

    Matrix_copy_MtxF(&uki->mtxf, &MtxF_clear);

    actor->scale.x = 0.01f;
    actor->scale.y = 0.01f;
    actor->scale.z = 0.01f;
    actor->world.pos = uki->rightHandPos;

    actor->draw = NULL;
    uki->setValue = func_80A64B68_jp;
    uki->getFishType = func_80A64BAC_jp;
    uki->child = NULL;

    uki->frameTimer = 2;
    uki->castTimer = 0;
    uki->touchTimer = 0;
    uki->unk_260 = FALSE;
    uki->splashFlag = FALSE;
    uki->fishType = -1;

    uki->color[0] = 255;
    uki->color[1] = 255;
    uki->color[2] = 255;

    uki->fishCommand = 0;
    uki->fishStatus = 0;
    uki->status = 1;
    uki->action = 0;
    uki->coastFlag = FALSE;
    uki->unk2B5 = 0;
}

void aUKI_actor_dt(Actor* thisx, Game_Play* game_play) {
    Uki* uki = (Uki*)thisx;

    ClObjPipe_dt(game_play, &uki->collider);
}

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/actors/ovl_Uki/ac_uki/func_80A64B20_jp.s")

void func_80A64B68_jp(Uki* uki, const xyz_t* pos, const xyz_t* speed, s32 yawSpeed, s32 command) {
    uki->rightHandPos = *pos;
    uki->handSpeed = *speed;
    uki->handYawSpeed = yawSpeed;
    uki->command = command;
}

u16 func_80A64BAC_jp(Uki* uki) {
    extern u16 D_80A66E00_jp[];
    s32 fishType = uki->fishType;

    if (fishType >= 0 && fishType < 36) {
        return D_80A66E00_jp[fishType];
    }
    return 0;
}

/* Preserve the N64 signed color step and clamp logic. */
void func_80A64BDC_jp(s32* value, s32 goal, s32 step) {
    if (*value != goal) {
        if (step > 0) {
            if (step < *value - goal) {
                *value += step;
            } else {
                *value = goal;
            }
        } else {
            if (*value - goal < step) {
                step = -step;
                *value -= step;
            } else {
                *value = goal;
            }
        }
    }
}

#define aUKI_BGcheck func_80A64C34_jp

void aUKI_BGcheck(Actor* actor) {
    Uki* uki = (Uki*)actor;
    xyz_t* pos = &actor->world.pos;
    f32 groundY;
    f32 y;

    if (func_80070D28_jp(*pos, NULL) == 0x18 ||
        func_80070D28_jp(*pos, NULL) == 0x0B ||
        func_80070D28_jp(*pos, NULL) == 0x16) {
        f32 depth;

        groundY = mCoBG_GetBgY_AngleS_FromWpos(
            NULL, *pos, 0.0f);
        depth = mCoBG_GetWaterHeight_File(
            *pos, "../ac_uki_move.c", 215) - groundY;

        uki->range = 0.0f;

        if (depth < 10.0f) {
            y = 0.0f;
        } else {
            y = -12.0f;
        }

        if (uki->action == 6 &&
            depth < 20.0f) {
            actor->world.rot.y += 0x8000;
        }
    } else {
        if (uki->action == 4) {
            if (uki->castTimer != 0) {
                uki->range = 12.0f;
                y = 0.0f;
            } else {
                chase_f(&uki->range, 40.0f, 0.1f);
                y = -12.0f;
            }
        } else {
            uki->range = 12.0f;
            y = -12.0f;
        }
    }

    if (uki->action == 0 || uki->action == 3 || uki->action == 5) {
        mCoBG_BgCheckControll(NULL, actor, uki->range, y, TRUE, TRUE, 1);
    } else {
        mCoBG_BgCheckControll(NULL, actor, uki->range, y, TRUE, FALSE, 1);
    }
}

s16 func_80A64EB4_jp(Actor* thisx) {
    Uki* uki = (Uki*)thisx;
    xyz_t flow;

    mCoBG_GetWaterFlow(&flow, uki->actor.colCheck.colResult.unk5);
    return atans_table(flow.z, flow.x);
}

void func_80A64EF0_jp(Uki* uki, Game_Play* play, s16 arg) {
    xyz_t pos = uki->actor.world.pos;
    s16 angle;

    pos.y = mCoBG_GetWaterHeight_File(
        uki->actor.world.pos, "../ac_uki_move.c", 306);

    angle = func_80A64EB4_jp(&uki->actor);

    common_data.clip.unk_090->unk_00(
        0x46, pos, 1, angle, &play->state, 0, arg, 0);
}

void func_80A64FD0_jp(Uki* uki, Game_Play* play, s16 arg) {
    xyz_t pos = uki->actor.world.pos;
    s16 angle;

    pos.y = mCoBG_GetWaterHeight_File(
        uki->actor.world.pos, "../ac_uki_move.c", 334);

    angle = func_80A64EB4_jp(&uki->actor);

    common_data.clip.unk_090->unk_00(
        0x45, pos, 1, angle, &play->state, 0, arg, 0);
}

/* Corresponding GameCube source name, original N64 linker symbol retained. */
#define aUKI_movement func_80A650B0_jp
void aUKI_movement(Actor* thisx, Game* game) {
    Uki* uki = (Uki*)thisx;
    Game_Play* play = (Game_Play*)game;
    s16 flowAngle;

    flowAngle = func_80A64EB4_jp(thisx);

    if (thisx->xzDistToPlayer < 130.0f ||
        thisx->colCheck.colResult.unk5 == 13) {
        if (uki->fishCommand != 1) {
            if (uki->touchTimer != 5) {
                uki->touchTimer = 0;
            }

            chase_f(&thisx->speed, 0.45f, 0.2f);
        } else {
            chase_f(&thisx->speed, 0.225f, 0.2f);
        }

        thisx->velocity.x = sin_s(flowAngle) * thisx->speed;
        thisx->velocity.z = cos_s(flowAngle) * thisx->speed;
    } else {
        if (uki->fishCommand != 1) {
            if (uki->touchTimer != 5) {
                uki->touchTimer = 0;
            }
        }

        thisx->speed = 0.8f;
        thisx->velocity.x =
            sin_s(thisx->yawTowardsPlayer) * thisx->speed;
        thisx->velocity.z =
            cos_s(thisx->yawTowardsPlayer) * thisx->speed;
    }

    if (thisx->xzDistToPlayer > 127.0f &&
        play->unk_1EA0 % 10 == 0) {
        func_80A64FD0_jp(uki, play, 4);
    }
}

extern u32 func_800725C4_jp(xyz_t);

#define aUKI_coast_wave func_80A65234_jp

void aUKI_coast_wave(Actor* actor, Game* game) {
    Uki* uki = (Uki*)actor;

    if (func_80070D28_jp(actor->world.pos, NULL) == 0x0B) {
        if (actor->xzDistToPlayer < 130.0f) {
            switch (func_800725C4_jp(actor->world.pos)) {
                case 0x19:
                case 0x25:
                    uki->unk_2B0 = -135.0f;
                    break;

                case 0x1A:
                case 0x26:
                    uki->unk_2B0 = 135.0f;
                    break;

                default:
                    uki->unk_2B0 = 180.0f;
            }

            if (uki->coastFlag == FALSE) {
                uki->coastFlag = TRUE;
            }

            chase_f(&actor->speed, 0.45f, 0.2f);

            actor->velocity.x =
                sin_s((s16)(uki->unk_2B0 *
                            (65536.0f / 360.0f))) *
                actor->speed;

            actor->velocity.z =
                cos_s((s16)(uki->unk_2B0 *
                            (65536.0f / 360.0f))) *
                actor->speed;
        } else {
            actor->speed = 0.8f;

            actor->velocity.x =
                sin_s(actor->yawTowardsPlayer) *
                actor->speed;
            actor->velocity.z =
                cos_s(actor->yawTowardsPlayer) *
                actor->speed;
        }

        Actor_position_move(actor);
    } else if (func_80070D28_jp(
                   actor->world.pos, NULL) == 0x16) {
        actor->speed = 0.0f;
        actor->velocity.x = 0.0f;
        actor->velocity.z = 0.0f;

        if (uki->coastFlag == FALSE) {
            uki->coastFlag = TRUE;
        }
    } else {
        aUKI_movement(actor, game);
        Actor_position_move(actor);
    }
}

void aUKI_parabola_init(Uki* uki, xyz_t* start,
                      xyz_t* end, s16 timer, u8 type) {
    f32 yParam;
    f32 f = (f32)(s32)timer;
    f32 step = f * 0.5f;
    f32 dx = end->x - start->x;
    f32 dy = end->y - start->y;
    f32 dz = end->z - start->z;

    if (dy > 100.0f) {
        yParam = 24.0f;
    } else {
        yParam = 9.0f;
    }

    switch (type) {
        case 0:
            uki->parabolaVec[0].x = dx / f;
            uki->parabolaVec[0].y = dy / f;
            uki->parabolaVec[0].z = dz / f;
            break;

        case 1:
            uki->parabolaVec[1].y =
                (2.0f * (yParam * f - dy)) / (f * f);

            uki->parabolaVec[0].x = dx / step;
            uki->parabolaVec[0].y =
                yParam - uki->parabolaVec[1].y;
            uki->parabolaVec[0].z = dz / step;

            uki->parabolaVec[1].x =
                uki->parabolaVec[0].x / f;
            uki->parabolaVec[1].z =
                uki->parabolaVec[0].z / f;
            break;

        case 2:
            uki->parabolaAcc[1].y =
                (2.0f * (yParam * f - dy)) / (f * f);

            uki->parabolaAcc[0].x = dx / step;
            uki->parabolaAcc[0].y =
                yParam - uki->parabolaAcc[1].y;
            uki->parabolaAcc[0].z = dz / step;

            uki->parabolaAcc[1].x =
                uki->parabolaAcc[0].x / f;
            uki->parabolaAcc[1].z =
                uki->parabolaAcc[0].z / f;
            break;
    }
}

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/actors/ovl_Uki/ac_uki/func_80A655F8_jp.s")

void func_80A65714_jp(Actor* thisx, f32 height, f32 velocity, f32 gravity) {
    if (thisx->world.pos.y < height) {
        thisx->terminalVelocity = velocity;
    } else {
        thisx->terminalVelocity = -velocity;
    }
    thisx->gravity = gravity;
}

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/actors/ovl_Uki/ac_uki/func_80A65754_jp.s")

extern void func_80A64BDC_jp(s32* color, s32 target, s32 step);

typedef char UkiColorOffset[
    (offsetof(Uki, color) == 0x298) ? 1 : -1];

void aUKI_color(Actor* actor) {
    Uki* uki = (Uki*)actor;
    f32 waterHeight = mCoBG_GetWaterHeight_File(
        actor->world.pos, "../ac_uki_move.c", 728);

    if (actor->world.pos.y < waterHeight - 3.0f) {
        func_80A64BDC_jp(&uki->color[0], 100, -52);
        func_80A64BDC_jp(&uki->color[1], 100, -52);
        func_80A64BDC_jp(&uki->color[2], 128, -43);
    } else {
        func_80A64BDC_jp(&uki->color[0], 255, 52);
        func_80A64BDC_jp(&uki->color[1], 255, 52);
        func_80A64BDC_jp(&uki->color[2], 255, 43);
    }
}

s32 func_80A65C84_jp(Uki* uki, Game_Play* play) {
    xyz_t* pos;
    u8 changed = FALSE;

    if (uki->command == 8) {
        changed = TRUE;
        uki->action = 10;
    } else if (uki->command == 7) {
        changed = TRUE;
        pos = &uki->actor.world.pos;
        uki->frameTimer = 26;
        uki->actor.speed = 0.0f;
        uki->actor.velocity.x = 0.0f;
        uki->actor.velocity.z = 0.0f;
        aUKI_parabola_init(uki, pos, &uki->rightHandPos,
                           uki->frameTimer, 1);
        uki->status = 6;
        func_80A64EF0_jp(uki, play, 1);
        sAdo_OngenTrgStart(0x10C, pos);
        uki->action = 10;
    }

    return changed;
}

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/actors/ovl_Uki/ac_uki/func_80A65D48_jp.s")

/* Original cast and reel transition; native frame counts retained. */
extern void func_80A655F8_jp(Uki*, s32);

void func_80A65E78_jp(Uki* uki, UNUSED Game_Play* play) {
    if ((uki->frameTimer == 0 ? 0 : --uki->frameTimer) == 0) {
        if (uki->command == 3) {
            uki->frameTimer = 25;
            uki->castTimer = 20;
            aUKI_parabola_init(uki, &uki->actor.world.pos, &uki->castGoalPoint, uki->frameTimer, 1);
            uki->status = 3;
            uki->action = 3;
        } else if (uki->command == 4) {
            uki->frameTimer = 7;
            aUKI_parabola_init(uki, &uki->actor.world.pos, &uki->floatPos, uki->frameTimer, 0);
            uki->status = 1;
            uki->action = 2;
        }
    } else {
        func_80A655F8_jp(uki, 0);
    }
}

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/actors/ovl_Uki/ac_uki/func_80A65F4C_jp.s")

void func_80A65FC4_jp(Uki* uki, Game_Play* game_play) {
    extern void func_80A655F8_jp(Uki*, s32);
    extern void func_80A64EF0_jp(Uki*, Game_Play*, s16);

    func_80A655F8_jp(uki, 1);
    if (uki->actor.colCheck.colResult.inWater) {
        uki->frameTimer = 6;
        uki->splashFlag = 1;
        func_80A64EF0_jp(uki, game_play, 3);
        uki->status = 4;
        sAdo_OngenTrgStart(0x10B, &uki->actor.world.pos);
        uki->fishStatus = 1;
        uki->action = 4;
    }
}

extern void func_80A65234_jp(Actor*, Game*);
void aUKI_wait(Uki* uki, Game_Play* play) {
    xyz_t* pos = &uki->actor.world.pos;
    s32 timer;

    uki->splashFlag = FALSE;
    uki->floatPos = *pos;
    chase_f(&uki->actor.velocity.y, uki->actor.terminalVelocity, uki->actor.gravity);
    if (func_80A65C84_jp(uki, play) == FALSE) {
        if (uki->castTimer == 0) {
            timer = 0;
        } else {
            timer = --uki->castTimer;
        }
        if (timer == 0 && uki->fishCommand == 1) {
            uki->actor.speed = 0.0f;
            uki->actor.velocity.x = 0.0f;
            uki->actor.velocity.z = 0.0f;
            aUKI_movement(&uki->actor, &play->state);
            Actor_position_move(&uki->actor);
            uki->frameTimer = 6;
            uki->fishStatus = 2;
            uki->action = 6;
        } else if (uki->command == 6) {
            uki->actor.speed = 0.0f;
            uki->actor.velocity.x = 0.0f;
            uki->actor.velocity.z = 0.0f;
            if (uki->frameTimer == 0) {
                timer = 0;
            } else {
                timer = --uki->frameTimer;
            }
            if (timer == 0) {
                uki->frameTimer = 26;
                aUKI_parabola_init(uki, pos, &uki->rightHandPos, uki->frameTimer, 1);
                uki->status = 6;
                if (uki->coastFlag) {
                    uki->coastFlag = FALSE;
                } else {
                    func_80A64EF0_jp(uki, play, 1);
                }
                sAdo_OngenTrgStart(0x10C, pos);
                uki->action = 5;
            }
        } else {
            func_80A65234_jp(&uki->actor, &play->state);
        }
    }
}

void func_80A661D8_jp(Uki* uki, Game_Play* play UNUSED) {
    extern void func_80A655F8_jp(Uki*, s32);

    if ((uki->frameTimer == 0 ? 0 : --uki->frameTimer) == 0) {
        if (uki->fishStatus == 5) {
            uki->frameTimer = 10;
            uki->fishStatus = 6;
            uki->status = 7;
            uki->action = 8;
        } else {
            uki->frameTimer = 2;
            uki->fishCommand = 0;
            uki->fishStatus = 0;
            uki->status = 1;
            uki->action = 0;
            uki->actor.velocity.y = 0.0f;
        }
    } else {
        func_80A655F8_jp(uki, 1);
        func_80A655F8_jp(uki, 2);
    }
}

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/actors/ovl_Uki/ac_uki/func_80A66288_jp.s")

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/actors/ovl_Uki/ac_uki/func_80A66434_jp.s")

void func_80A66624_jp(Uki* uki, Game_Play* game_play UNUSED) {
    uki->actor.world.pos = uki->rightHandPos;
    uki->floatPos = uki->leftHandPos;

    if (uki->command == 1) {
        uki->fishCommand = 0;
        uki->fishStatus = 8;
        uki->status = 1;
        uki->action = 0;
        uki->frameTimer = 2;
        uki->actor.velocity.y = 0.0f;
    } else if (uki->command == 5) {
        uki->fishStatus = 7;
        uki->action = 9;
    }
}

void func_80A666AC_jp(Uki* uki, Game_Play* game_play UNUSED) {
    uki->actor.world.pos = uki->rightHandPos;
    uki->floatPos = uki->leftHandPos;

    if (uki->command == 1) {
        uki->fishCommand = 0;
        uki->fishStatus = 0;
        uki->status = 1;
        uki->action = 0;
        uki->frameTimer = 2;
        uki->actor.velocity.y = 0.0f;
    }
}

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/actors/ovl_Uki/ac_uki/func_80A66714_jp.s")

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/actors/ovl_Uki/ac_uki/aUKI_actor_move.s")

void func_80A668AC_jp(Uki* uki) {
    f32 x = uki->handSpeed.x * 30.0f / 6.0f;
    f32 z = uki->handSpeed.z * 30.0f / 6.0f;

    uki->angleX =
        (sin_s(uki->oscillationPhase) * x + 180.0f)
        * 182.0444489f;

    uki->angleZ =
        (sin_s(uki->oscillationPhase) * z + 180.0f)
        * 182.0444489f;

    uki->oscillationPhase += 0x400;
}

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/actors/ovl_Uki/ac_uki/func_80A66978_jp.s")
