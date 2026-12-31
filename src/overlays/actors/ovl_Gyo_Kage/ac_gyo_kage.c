#include "m_std_dma.h"
#include "evw_anime.h"
#include "gfx.h"
#include "m_rcp.h"
#include "sys_matrix.h"
#include "code_variables.h"
#include "unknown_structs.h"
#include "ac_gyo_kage.h"
#include "m_actor_dlftbls.h"
#include "m_object.h"
#include "overlays/gamestates/ovl_play/m_play.h"
#include "sys_math_atan.h"
#include "m_common_data.h"
#include "m_lib.h"
void aGYO_KAGE_actor_ct(Actor* thisx, Game_Play* game_play);
void aGYO_KAGE_actor_dt(Actor* thisx, Game_Play* game_play);
void aGYO_KAGE_actor_move(Actor* thisx, Game_Play* game_play);
void aGYO_KAGE_actor_draw(Actor* thisx, Game_Play* game_play);


extern s16 func_80A81AD0_jp(Actor*);
void func_80A81F90_jp(Actor* thisx);
void func_80A81B0C_jp(Actor* thisx, Game_Play* play, s16 arg);
void func_80A8200C_jp(Actor* thisx);

void func_80A819E0_jp(u8*, Gyo_Kage*);

#if 0
ActorProfile Gyo_Kage_Profile = {
    /* */ ACTOR_GYO_KAGE,
    /* */ ACTOR_PART_4,
    /* */ ACTOR_FLAG_10 | ACTOR_FLAG_20,
    /* */ 0x0000,
    /* */ GAMEPLAY_KEEP,
    /* */ sizeof(Gyo_Kage),
    /* */ aGYO_KAGE_actor_ct,
    /* */ aGYO_KAGE_actor_dt,
    /* */ aGYO_KAGE_actor_move,
    /* */ aGYO_KAGE_actor_draw,
    /* */ NULL,
};
#endif

s32 func_80A81950_jp(Actor* actor, Game_Play* play) {
    Gyo_Kage* fish = (Gyo_Kage*)actor;
    Gyoei* manager = fish->gyoei;

    if (manager != NULL && manager->keep_bank != -1) {
        fish->bankIndex = manager->keep_bank;
        fish->segment = manager->segment[0];
        return 0;
    }

    if (fish->bankIndex == -1) {
        s32 bank = play->objectExchangeBank.num;

        if (mSc_secure_exchange_keep_bank(
                &play->objectExchangeBank, 0, 0xA00)) {
            fish->bankIndex = bank;
        }
    }

    return 0;
}

extern u8 D_60061B0[], D_60066B8[], D_6000000[], D_1871000[];
const char RO_STR_80A824C0_jp[] = "../ac_gyo_kage.c";

void func_80A819E0_jp(u8* dst, Gyo_Kage* fish) {
    uintptr_t start = (uintptr_t)D_60061B0;
    uintptr_t offset = start - (uintptr_t)D_6000000;
    size_t size = ((uintptr_t)D_60066B8 - start + 7) & ~0xF;
    DmaMgr_RequestSyncDebug(dst, (RomOffset)D_1871000 + offset + 8, size,
                            RO_STR_80A824C0_jp, 159);
    fish->segment = (u8*)((uintptr_t)dst - offset - 8);
}

void func_80A81A6C_jp(Actor* actor, Game_Play* play) {
    Gyo_Kage* fish = (Gyo_Kage*)actor;

    if (!func_80A81950_jp(actor, play)) {
        func_80A819E0_jp(
            play->objectExchangeBank.status[fish->bankIndex].segment,
            fish);
    }
}

s16 func_80A81AD0_jp(Actor* actor) {
    xyz_t flow;
    s16 angle;

    mCoBG_GetWaterFlow(&flow, actor->colCheck.colResult.unk5);
    angle = atans_table(flow.z, flow.x);
    return angle;
}

void func_80A81B0C_jp(Actor* thisx, Game_Play* play, s16 arg) {
    xyz_t pos = thisx->world.pos;
    f32 waterHeight = mCoBG_GetWaterHeight_File(thisx->world.pos, "../ac_gyo_kage.c", 0xD7);
    s16 angle = func_80A81AD0_jp(thisx);
    pos.y = waterHeight;
    common_data.clip.unk_090->unk_00(0x45, pos, 1, angle, (Game*)play, 0, arg, 0);
}

#define aGYO_KAGE_Wall_Check func_80A81BF4_jp

s32 aGYO_KAGE_Wall_Check(Actor* thisx) {
    Gyo_Kage* fish = (Gyo_Kage*)thisx;
    s32 count;
    s32 i;

    if (thisx->colCheck.colResult.hitWall != 0) {
        count = thisx->colCheck.colResult.unk3;

        if (count != 0) {
            for (i = 0; i < count; i++) {
                if (thisx->colCheck.wallInfo[i].type == 0) {
                    s16 angle =
                        thisx->colCheck.wallInfo[i].angleY;
                    s16 difference =
                        angle - (0x8000 + thisx->world.rot.y);

                    if (difference < 0) {
                        thisx->world.rot.y += 0x4000;
                    } else {
                        thisx->world.rot.y -= 0x4000;
                    }

                    thisx->shape.rot.y =
                        thisx->world.rot.y;
                    fish->turnFlag = TRUE;
                    return TRUE;
                }
            }
        }
    }

    return FALSE;
}

extern f32 D_FLT_80A824A0_jp[];
extern u32 func_800725C4_jp(xyz_t);
extern s32 func_8007620C_jp(u32);

void aGYO_KAGE_actor_ct(Actor* thisx, Game_Play* play) {
    Gyo_Kage* fish = (Gyo_Kage*)thisx;
    xyz_t* pos;
    f32 scale;

    thisx->isDrawn = TRUE;
    thisx->shape.drawShadow = FALSE;
    fish->bankIndex = -1;
    fish->gyoei = NULL;

    scale = D_FLT_80A824A0_jp[thisx->params] * 0.02f;
    thisx->scale.x = scale;
    thisx->scale.y = scale;
    thisx->scale.z = scale;

    thisx->speed = 2.0f;
    thisx->shape.rot.y = thisx->world.rot.y;
    fish->timer = 50;
    fish->animeFrame = 19;
    fish->exists = TRUE;
    fish->turnFlag = FALSE;

    pos = &thisx->world.pos;

    if (func_8007620C_jp(func_800725C4_jp(*pos))) {
        thisx->world.pos.y =
            mCoBG_GetWaterHeight_File(
                *pos, "../ac_gyo_kage.c", 0x13E) - 8.0f;
    }

    fish->gyoei = (Gyoei*)Actor_info_name_search(
        &play->actorInfo, 0x6B, ACTOR_PART_7);

    func_80A81A6C_jp(thisx, play);
}

void aGYO_KAGE_actor_dt(Actor* thisx, Game_Play* play) {
    Gyo_Kage* fish = (Gyo_Kage*)thisx;
    fish->exists = 0;
    ClObjPipe_dt(play, &fish->collider);
}

void func_80A81F90_jp(Actor* thisx) {
    mCoBG_BgCheckControll(NULL, thisx, 40.0f, 0.0f, 0, 0, 1);
}

void func_80A81FCC_jp(Actor* actor, Game_Play* play) {
    if (actor->blockX != play->unk_00E4 || actor->blockZ != play->unk_00E5) {
        Actor_delete(actor);
    }
}

void func_80A8200C_jp(Actor* thisx) {
    Gyo_Kage* fish = (Gyo_Kage*)thisx;
    xyz_t_move(&thisx->prevPos, &thisx->world.pos);
    if (fish->animeFrame <= 0) {
        fish->animeFrame = 19;
    } else {
        fish->animeFrame--;
    }
    Actor_position_moveF(thisx);
    thisx->world.pos.y = mCoBG_GetWaterHeight_File(thisx->world.pos, "../ac_gyo_kage.c", 0x1A0) - 8.0f;
}

extern s32 func_80A81BF4_jp(Actor*);

void aGYO_KAGE_actor_move(Actor* thisx, Game_Play* game_play) {
    Gyo_Kage* fish = (Gyo_Kage*)thisx;
    s32 timer;

    if (fish->gyoei != NULL && fish->gyoei->exist[0] != 0) {
        func_80A81A6C_jp(thisx, game_play);
        fish->gyoei->exist[0] = 0;
    }

    thisx->flags &= ~0x01000000;

    if (!(thisx->flags & 0x10)) {
        return;
    }

    func_80A8200C_jp(thisx);
    func_80A81F90_jp(thisx);

    if (fish->timer == 48) {
        switch (thisx->params) {
            case 0:
            case 1:
                func_80A81B0C_jp(thisx, game_play, 2);
                break;

            case 3:
                func_80A81B0C_jp(thisx, game_play, 1);
                break;

            case 2:
            case 4:
            case 5:
                func_80A81B0C_jp(thisx, game_play, 0);
                break;

            default:
                break;
        }
    }

    if (fish->timer == 0) {
        timer = 0;
    } else {
        timer = --fish->timer;
    }

    if (timer == 0) {
        Actor_delete(thisx);
    } else {
        if (func_80A81BF4_jp(thisx) && !fish->turnFlag) {
            return;
        }

        chase_f(&thisx->speed, 0.0f, 0.04f);
        fish->turnFlag = FALSE;
    }

    func_80A81FCC_jp(thisx, game_play);
}

/* Native released fish shadow renderer; original N64 behavior. */
extern void* D_80A82454_jp[];
extern u8 D_80A82464_jp[][2];
extern u8 D_80A8248C_jp[];
extern Gfx D_60061F8[];

void aGYO_KAGE_actor_draw(Actor* thisx, Game_Play* play) {
    Gyo_Kage* self = (Gyo_Kage*)thisx;
    GraphicsContext* graph = play->state.gfxCtx;
    s32 tex0;
    s32 tex1;
    s32 alpha = (self->timer - 10) * 6;
    s16 angleX = thisx->shape.rot.x;
    s16 angleY = thisx->shape.rot.y + 0x8000;

    Matrix_push();

    _texture_z_light_fog_prim_xlu(graph);

    tex0 = D_80A82464_jp[self->animeFrame][0];
    tex1 = D_80A82464_jp[self->animeFrame][1];

    if (alpha <= 0) {
        alpha = 0;
    }

    self->alpha = alpha;

    Matrix_translate(thisx->world.pos.x,
                     thisx->world.pos.y,
                     thisx->world.pos.z, 0);

    Matrix_RotateX(angleX, 1);
    Matrix_RotateY(angleY, 1);

    Matrix_scale(thisx->scale.x * 0.4f,
                 thisx->scale.y, thisx->scale.z, 1);

    SegmentBaseAddress[6] = (uintptr_t)self->segment - K0BASE;

    OPEN_DISPS(graph);

    gSPSegment(POLY_XLU_DISP++, 6, self->segment);

    gSPMatrix(POLY_XLU_DISP++, _Matrix_to_Mtx_new(graph),
              G_MTX_NOPUSH | G_MTX_LOAD | G_MTX_MODELVIEW);

    gSPSegment(POLY_XLU_DISP++, 8,
               Lib_SegmentedToVirtual(D_80A82454_jp[tex0]));

    gSPSegment(POLY_XLU_DISP++, 9,
               Lib_SegmentedToVirtual(D_80A82454_jp[tex1]));

    gDPSetPrimColor(POLY_XLU_DISP++, 0,
                    D_80A8248C_jp[self->animeFrame],
                    0, 0, 0, self->alpha);

    gSPDisplayList(POLY_XLU_DISP++, D_60061F8);

    CLOSE_DISPS(graph);

    Matrix_pull();
}
