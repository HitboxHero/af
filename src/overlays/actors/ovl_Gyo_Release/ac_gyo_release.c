#include "ac_gyo_release.h"

/* Established GameCube role names, original native linker symbols. */
#define aGYR_empty_area func_80A7A708_jp
#include "m_actor_dlftbls.h"
#include "m_object.h"
#include "overlays/gamestates/ovl_play/m_play.h"

void aGYR_actor_ct(Actor* thisx, Game_Play* game_play);
void aGYR_actor_dt(Actor* thisx, Game_Play* game_play);
void aGYR_actor_move(Actor* thisx, Game_Play* game_play);
void aGYR_actor_draw(Actor* thisx, Game_Play* game_play);

#include "m_common_data.h"

#include "m_lib.h"
#include "sys_math_atan.h"
extern s32 D_80A7B7C8_jp[], D_80A7B798_jp[], D_80A7B7A8_jp[];
extern f32 D_FLT_80A7B858_jp[], D_FLT_80A7B870_jp[], D_FLT_80A7B888_jp[];
extern void func_80A7AD14_jp(Actor*, Game_Play*);
s32 func_80A7A680_jp(Gyo_Release* fish);
s16 func_80A7A7F0_jp(Actor* thisx);
void func_80A7A82C_jp(Actor* thisx, Game_Play* play, s16 arg);
void func_80A7AB0C_jp(Actor* thisx);
void func_80A7AB50_jp(Actor* thisx, Game_Play* play);
void func_80A7AB90_jp(Actor* thisx);
void func_80A7ACAC_jp(Actor* thisx);


#if 0
ActorProfile Gyo_Release_Profile = {
    /* */ ACTOR_GTO_RELEASE,
    /* */ ACTOR_PART_4,
    /* */ ACTOR_FLAG_10 | ACTOR_FLAG_20,
    /* */ 0x0000,
    /* */ GAMEPLAY_KEEP,
    /* */ sizeof(Gyo_Release),
    /* */ aGYR_actor_ct,
    /* */ aGYR_actor_dt,
    /* */ aGYR_actor_move,
    /* */ aGYR_actor_draw,
    /* */ NULL,
};
#endif

s32 func_80A7A680_jp(Gyo_Release* fish) {
    s32 frame = fish->animeFrame;
    s32 nextFrame;
    frame++;
    if (D_80A7B7C8_jp[fish->fishType] == 1) {
        if (frame >= 4) {
            frame = 0;
        }
        nextFrame = D_80A7B798_jp[frame];
    } else if (D_80A7B7C8_jp[fish->fishType] == 2) {
        if (frame >= 8) {
            frame = 0;
        }
        nextFrame = D_80A7B7A8_jp[frame];
    } else {
        nextFrame = 0;
        frame = 0;
    }
    fish->animeFrame = frame;
    return nextFrame;
}

s32 aGYR_empty_area(Actor* actor) {
    Gyoei* gyoei = (Gyoei*)actor;
    s32 i;
    s32 result = 0;

    for (i = 2; i < 4; i++) {
        if (gyoei->segment_type[i] == -1) {
            result = i;
            break;
        }
    }
    return result;
}

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/actors/ovl_Gyo_Release/ac_gyo_release/func_80A7A748_jp.s")

s16 func_80A7A7F0_jp(Actor* thisx) {
    xyz_t flow;
    mCoBG_GetWaterFlow(&flow, thisx->colCheck.colResult.unk5);
    return atans_table(flow.z, flow.x);
}

void func_80A7A82C_jp(Actor* thisx, Game_Play* play, s16 arg) {
    xyz_t pos = thisx->world.pos;
    f32 waterHeight = mCoBG_GetWaterHeight_File(thisx->world.pos, "../ac_gyo_release.c", 0x11A);
    s16 angle = func_80A7A7F0_jp(thisx);
    pos.y = waterHeight;
    common_data.clip.unk_090->unk_00(0x45, pos, 1, angle, (Game*)play, 0, arg, 0);
}

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/actors/ovl_Gyo_Release/ac_gyo_release/aGYR_actor_ct.s")

void aGYR_actor_dt(Actor* thisx, Game_Play* play) {
    Gyo_Release* fish = (Gyo_Release*)thisx;
    fish->exists = 0;
    fish->gyoei->segment_type[fish->segmentIndex] = -1;
    ClObjPipe_dt(play, &fish->collider);
}

void func_80A7AB0C_jp(Actor* thisx) {
    mCoBG_BgCheckControll(NULL, thisx, 10.0f, -12.0f, 1, 1, 1);
}

void func_80A7AB50_jp(Actor* thisx, Game_Play* play) {
    if (thisx->blockX != play->unk_00E4 || thisx->blockZ != play->unk_00E5) {
        Actor_delete(thisx);
    }
}

void func_80A7AB90_jp(Actor* thisx) {
    Gyo_Release* fish = (Gyo_Release*)thisx;
    f32 ground = mCoBG_GetBgY_AngleS_FromWpos(NULL, thisx->world.pos, 0.0f);
    f32 height = thisx->world.pos.y - ground;
    f32 offset = 10.0f + (50.0f - height) * 0.2f;
    f32 correctionX, correctionZ;
    if (height < 0.0f) {
        offset = 0.0f;
    }
    if (fish->fishType == 0x1A) {
        correctionX = 9.0f;
        correctionZ = 3.5f;
    } else {
        correctionX = D_FLT_80A7B870_jp[fish->sizeType];
        correctionZ = D_FLT_80A7B888_jp[fish->sizeType];
    }
    thisx->shape.shadowSizeX = D_FLT_80A7B858_jp[fish->sizeType] * offset * fish->shadowScale + correctionX;
    thisx->shape.shadowSizeZ = D_FLT_80A7B858_jp[fish->sizeType] * offset * fish->shadowScale - correctionZ;
}

void func_80A7ACAC_jp(Actor* thisx) {
    xyz_t_move(&thisx->prevPos, &thisx->world.pos);
    thisx->velocity.x = sin_s(thisx->world.rot.y) * thisx->speed;
    thisx->velocity.y = thisx->terminalVelocity;
    thisx->velocity.z = cos_s(thisx->world.rot.y) * thisx->speed;
    Actor_position_move(thisx);
}

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/actors/ovl_Gyo_Release/ac_gyo_release/func_80A7AD14_jp.s")

void aGYR_actor_move(Actor* thisx, Game_Play* play) {
    Gyo_Release* fish = (Gyo_Release*)thisx;
    if (fish->gyoei != NULL && fish->gyoei->exist[fish->segmentIndex] != 0) {
        fish->segment = fish->gyoei->segment[fish->segmentIndex];
        fish->gyoei->exist[fish->segmentIndex] = 0;
    }
    thisx->flags &= ~0x1000000;
    if (thisx->flags & 0x10) {
        func_80A7ACAC_jp(thisx);
        func_80A7AB0C_jp(thisx);
        func_80A7AD14_jp(thisx, play);
        func_80A7AB50_jp(thisx, play);
    }
}

/* GameCube aGYR_actor_draw; original N64 behavior. */
#include "gfx.h"
#include "m_rcp.h"
#include "sys_matrix.h"
#include "m_actor_shadow.h"
#include "code_variables.h"

extern Gfx** D_80A7B708_jp[];
extern xyz_t D_80A7B8A0_jp;

void aGYR_actor_draw(Actor* thisx, Game_Play* play) {
    Gyo_Release* fish = (Gyo_Release*)thisx;
    GraphicsContext* gfx = play->state.gfxCtx;
    s32 frame;

    Matrix_push();

    _texture_z_light_fog_prim(gfx);

    Matrix_translate(
        thisx->world.pos.x, thisx->world.pos.y,
        thisx->world.pos.z, 0);

    Matrix_RotateX(-fish->angleXZ, 1);
    Matrix_RotateY(fish->angleY, 1);
    Matrix_RotateZ(fish->angleXZ, 1);

    Matrix_scale(
        thisx->scale.x, thisx->scale.y,
        thisx->scale.z, 1);

    SegmentBaseAddress[6] =
        (uintptr_t)fish->segment - K0BASE;

    OPEN_DISPS(gfx);

    gSPSegment(POLY_OPA_DISP++, 6, fish->segment);

    gSPMatrix(POLY_OPA_DISP++, _Matrix_to_Mtx_new(gfx),
              G_MTX_NOPUSH | G_MTX_LOAD | G_MTX_MODELVIEW);

    if (thisx->colCheck.colResult.onGround) {
        frame = 0;
    } else {
        frame = func_80A7A680_jp(fish);
    }

    gSPDisplayList(
        POLY_OPA_DISP++, D_80A7B708_jp[fish->fishType][frame]);

    CLOSE_DISPS(gfx);

    thisx->shape.shadowAlphaRate = 0.5f;
    mAc_UnagiActorShadow(thisx, play, D_80A7B8A0_jp);

    Matrix_pull();
}
