#include "global.h"
#include "m_actor.h"
#include "m_common_data.h"
#include "m_collision_bg.h"
#include "m_field_info.h"
#include "m_lib.h"
#include "m_player_lib.h"
#include "libc64/qrand.h"
#include "libc64/math64.h"
#include "sys_math_atan.h"
#include "overlays/gamestates/ovl_play/m_play.h"

/* Native butterfly actor view; fields follow original offsets, not later GC layout. */
#define aICH_anime_proc func_808E5E20_jp
#define aICH_jump_ctrl func_808E5E60_jp
#define aICH_avoid_player func_808E6410_jp
#define aICH_rest_check func_808E649C_jp
#define aICH_chou_fuwafuwa func_808E6568_jp
#define aICH_avoid func_808E65F8_jp
#define aICH_fly func_808E6710_jp
#define aICH_fly_init func_808E6C28_jp
#define aICH_rest_init func_808E6C78_jp
#define aICH_setupAction func_808E6CE4_jp

typedef struct Butterfly Butterfly;
typedef void (*ButterflyProc)(Butterfly*, Game_Play*);
struct Butterfly {
    Actor actor;
    u8 unk_174[0x54];
    s32 active;
    s32 type;
    u8 unk_1D0[4];
    s32 action;
    ButterflyProc actionProc;
    f32 animeFrame;
    u8 unk_1E0[8];
    f32 acceleration;
    f32 targetSpeed;
    u8 unk_1F0[4];
    f32 disturbance;
    u8 unk_1F8[0x1C];
    f32 heightOffset;
    s32 bgMode;
    u16 item;
    u8 unk_21E[2];
    s32 lifeTimer;
    s32 restTimer;
    s32 escapeTimer;
    s32 settle;
    s32 phase;
    s32 waypoint;
    s32 flowerX;
    s32 flowerZ;
    s32 wallLatch;
    f32 centerX;
    f32 centerZ;
    u8 unk_24C[4];
    f32 restDelay;
    u8 unk_254[4];
    s32 alpha;
    u8 unk_25C[0x1C];
    s32 perch;
};
typedef char ButterflyFieldCheck[(offsetof(Butterfly, perch) == 0x278) ? 1 : -1];
extern u16* func_8008A410_jp(s32, s32);
extern s32 func_80072C60_jp(xyz_t);
extern s32 func_800B3C64_jp(xyz_t*);
extern xyz_t func_80074208_jp(Actor*, f32, f32);
extern s32 D_808E6FB0_jp[2][4];
extern s32 D_808E6FD0_jp[2][4];
extern f32 D_FLT_808E6FF0_jp[2];
extern f32 D_FLT_808E6FF8_jp[4];
extern f32 D_FLT_808E7008_jp[4];
extern f32 D_FLT_808E7018_jp[4];
extern f32 D_FLT_808E7028_jp[4];
extern s16 D_808E7038_jp[2];
extern xyz_t D_FLT_808E703C_jp[3];
extern ButterflyProc D_808E7060_jp[3];
extern ButterflyProc D_808E706C_jp[3];
void func_808E5D30_jp(Butterfly* b);
void aICH_anime_proc(Butterfly* b);
void aICH_jump_ctrl(Butterfly* b, f32 offset);
s32 func_808E5EF0_jp(s32* outX, s32* outZ,
                     s32 x, s32 z, s32 count,
                     s32 dx, s32 dz);
s32 func_808E5FCC_jp(s32* outX, s32* outZ,
                     s32 radius, s32 count,
                     s32 x, s32 z);
s32 func_808E6144_jp(Butterfly* b);
void func_808E6304_jp(Butterfly* b);
void aICH_avoid_player(Butterfly* b, Game_Play* play);
void aICH_rest_check(Butterfly* b, Game_Play* play);
void aICH_chou_fuwafuwa(Butterfly* b);
void aICH_avoid(Butterfly* b, Game_Play* play);
void aICH_fly(Butterfly* b, Game_Play* play);
void func_808E6B34_jp(Butterfly* b, Game_Play* play);
void aICH_fly_init(Butterfly* b, Game_Play* play);
void aICH_rest_init(Butterfly* b, Game_Play* play);
void aICH_setupAction(Butterfly* b, s32 action, Game_Play* play);
void func_808E6F3C_jp(Actor* actor, Game_Play* play);
void func_808E6D34_jp(Actor* actor, Game_Play* play);
void func_808E5AB0_jp(Actor* actor, Game_Play* play);
void func_808E67E8_jp(Butterfly* b, Game_Play* play);

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/other_ovl/ovl__007DF180/ovl__007DF180/func_808E5AB0_jp.s")

void func_808E5D30_jp(Butterfly* b) {
    if ((b->actor.colCheck.colResult.hitWall & 2) ||
        (b->actor.colCheck.colResult.unk1 & 2)) {
        if (b->wallLatch == 0) {
            u16 angle = b->actor.shape.rot.y;

            if (angle > 0x2000 && angle <= 0x6000) {
                b->centerX -= 40.0f;
            } else if (angle > 0x6000 && angle <= 0xA000) {
                b->centerZ += 40.0f;
            } else if (angle > 0xA000 && angle <= 0xE000) {
                b->centerX += 40.0f;
            } else {
                b->centerZ -= 40.0f;
            }

            b->wallLatch = 1;
        }
    } else {
        b->wallLatch = 0;
    }
}

void aICH_anime_proc(Butterfly* b) {
    b->animeFrame += 0.4f;

    if (b->animeFrame >= 2.0f) {
        b->animeFrame -= 2.0f;
    }
}

void aICH_jump_ctrl(Butterfly* b, f32 offset) {
    f32 ground =
        mCoBG_GetBgY_OnlyCenter_FromWpos(b->actor.world.pos, offset);

    if (!(b->actor.world.pos.y < b->actor.home.pos.y) &&
        b->actor.world.pos.y < ground) {
        b->actor.velocity.y = fqrand() + 2.0f;
    }
}

s32 func_808E5EF0_jp(s32* outX, s32* outZ,
                     s32 x, s32 z, s32 count,
                     s32 dx, s32 dz) {
    u16* item;

    while (count > 0) {
        if ((x & 15) >= 2 && (x & 15) < 14 &&
            (z & 15) >= 2 && (z & 15) < 14) {
            item = func_8008A410_jp(x, z);

            if (item != NULL &&
                *item >= 0x845 && *item < 0x84E) {
                *outX = x;
                *outZ = z;
                return 1;
            }
        }

        count--;
        x += dx;
        z += dz;
    }

    return 0;
}

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/other_ovl/ovl__007DF180/ovl__007DF180/func_808E5FCC_jp.s")

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/other_ovl/ovl__007DF180/ovl__007DF180/func_808E6144_jp.s")

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/other_ovl/ovl__007DF180/ovl__007DF180/func_808E6304_jp.s")

void aICH_avoid_player(Butterfly* b, Game_Play* play) {
    Actor* player = (Actor*)get_player_actor_withoutCheck(play);

    if (player != NULL) {
        s16 angle =
            search_position_angleY(&b->actor.world.pos,
                                   &player->world.pos) + 0x8000;

        angle += D_808E7038_jp[
            ((u32)play->state.frameCounter & 0x20) >> 5
        ];

        chase_angle(&b->actor.shape.rot.y, angle, 0x600);
        b->actor.world.rot.y = b->actor.shape.rot.y;
    }
}

void aICH_rest_check(Butterfly* b, Game_Play* play) {
    u16* item;

    if (fabsf(b->restDelay) < 0.008f) {
        item = mFI_GetUnitFG(b->actor.world.pos);

        if (item != NULL && *item == 0x845 &&
            b->flowerX != -1) {
            aICH_setupAction(b, 2, play);
        }
    } else {
        b->restDelay -= 1.0f;

        if (b->restDelay < 0.0f) {
            b->restDelay = 0.0f;
        }
    }
}

void aICH_chou_fuwafuwa(Butterfly* b) {
    f32 frame = game_GameFrame__1F;
    f32 target;
    f32 wave;

    b->actor.speed = 1.5f;
    b->phase += 0x1000;

    wave = sin_s((s16)b->phase) * 10.0f;
    target = b->actor.home.pos.y + wave;

    b->actor.gravity += 1.5f;
    b->actor.velocity.y =
        (target - b->actor.world.pos.y) * frame +
        b->actor.gravity;
}

void aICH_avoid(Butterfly* b, Game_Play* play) {
    f32 offset;

    if (b->actor.params == 0) {
        func_808E5D30_jp(b);

        offset = -60.0f;

        if (b->type == 2) {
            offset = -80.0f;
        } else if (b->type == 3) {
            offset = -100.0f;
        }

        aICH_jump_ctrl(b, offset);
        aICH_avoid_player(b, play);

        if (b->disturbance < 85.0f) {
            aICH_setupAction(b, 1, play);
        }
    } else {
        aICH_chou_fuwafuwa(b);

        if (b->escapeTimer != 0) {
            b->escapeTimer--;
        }

        if (b->escapeTimer < 12) {
            b->alpha -= 21;
        }

        if (b->escapeTimer == 0 || b->alpha < 0) {
            b->alpha = 0;
            b->actor.params = 2;
        }
    }
}

void aICH_fly(Butterfly* b, Game_Play* play) {
    f32 offset;

    func_808E5D30_jp(b);

    offset = -30.0f;

    if (b->type == 2) {
        offset = -40.0f;
    } else if (b->type == 3) {
        offset = -50.0f;
    }

    aICH_jump_ctrl(b, offset);
    func_808E6304_jp(b);

    if ((b->type == 2 || b->type == 3) &&
        b->disturbance > 90.0f) {
        aICH_setupAction(b, 0, play);
        return;
    }

    if (b->type != 3) {
        aICH_rest_check(b, play);
    }
}

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/other_ovl/ovl__007DF180/ovl__007DF180/func_808E67E8_jp.s")

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/other_ovl/ovl__007DF180/ovl__007DF180/func_808E6B34_jp.s")

void aICH_fly_init(Butterfly* b, Game_Play* play) {
    b->heightOffset = 0.0f;
    b->targetSpeed = 2.0f;
    b->acceleration = 0.2f;
    b->waypoint = 0;
    b->restDelay = 120.0f;

    func_808E6144_jp(b);
}

void aICH_rest_init(Butterfly* b, Game_Play* play) {
    b->perch = play->unk_1EA0 % 3;
    b->settle = 0;
    b->acceleration = 0.1f;
    b->restTimer = (s32)(fqrand() * 60.0f + 10.0f);
}

void aICH_setupAction(Butterfly* b, s32 action, Game_Play* play) {
    b->action = action;
    b->actionProc = D_808E706C_jp[action];
    b->settle = 0;
    D_808E7060_jp[action](b, play);
}

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/other_ovl/ovl__007DF180/ovl__007DF180/func_808E6D34_jp.s")

void func_808E6F3C_jp(Actor* actor, Game_Play* play) {
    Butterfly* b = (Butterfly*)actor;

    if (func_800B3B74_jp() == actor) {
        b->settle = 0;
        b->disturbance = 20000.0f;
        actor->params = 1;
        aICH_setupAction(b, 0, play);
    } else {
        b->actionProc(b, play);
        aICH_anime_proc(b);
    }
}
