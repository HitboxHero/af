#include "ac_insect.h"
#include "libc/math.h"
#include "683030.h"
#include "m_player_lib.h"
#include "m_rcp.h"
#include "sys_matrix.h"
#include "global.h"

typedef char InsectSlotSizeCheck[(sizeof(InsectSlot) == 0x280) ? 1 : -1];
typedef char InsectSlotAlphaCheck[(offsetof(InsectSlot, alpha0) == 0x258) ? 1 : -1];

/* Established GameCube role names, original native linker symbols. */
#define aINS_make_actor func_80A102B8_jp
#define aINS_position_move func_80A10A20_jp
#define aINS_get_stress func_80A10D88_jp
#define aINS_calc_patience func_80A10E54_jp
#include "m_actor_dlftbls.h"
#include "m_object.h"
#include "m_common_data.h"
#include "overlays/gamestates/ovl_play/m_play.h"

extern void func_80A11264_jp(GraphicsContext*, InsectSlot*, Game_Play*, s32, s32);

void aINS_actor_ct(Actor* thisx, Game_Play* game_play);
void aINS_actor_dt(Actor* thisx, Game_Play* game_play);
void aINS_actor_move(Actor* thisx, Game_Play* game_play);
void aINS_actor_draw(Actor* thisx, Game_Play* game_play);

#include "../ovl_Bee/ac_bee.h"
#include "m_lib.h"

#if 0
ActorProfile Insect_Profile = {
    /* */ ACTOR_INSECT,
    /* */ ACTOR_PART_7,
    /* */ ACTOR_FLAG_10 | ACTOR_FLAG_20,
    /* */ 0x0000,
    /* */ GAMEPLAY_KEEP,
    /* */ sizeof(Insect),
    /* */ aINS_actor_ct,
    /* */ aINS_actor_dt,
    /* */ aINS_actor_move,
    /* */ aINS_actor_draw,
    /* */ NULL,
};
#endif

void aINS_actor_ct(Actor* thisx, Game_Play* game_play) {
    extern u8 B_80A11BC0_jp[3][0x1C00];
    extern Insect* D_80A11690_jp;
    extern void func_80A109A4_jp(Insect*, Game_Play*);
    Insect* manager = (Insect*)thisx;
    InsectSlot* slot = manager->slots;
    s32 i;

    for (i = 0; i < 3; i++) {
        slot->bank = B_80A11BC0_jp[i];
        slot->active = FALSE;
        slot++;
    }
    manager->objectBank = -1;
    D_80A11690_jp = manager;
    func_80A109A4_jp(manager, game_play);
}

void aINS_actor_dt(Actor* thisx, Game_Play* game_play UNUSED) {
    extern void func_80A10A10_jp(void);
    Insect* manager = (Insect*)thisx;
    InsectSlot* slot = manager->slots;
    s32 i;

    for (i = 0; i < 3; i++, slot++) {
        if (slot->bank != NULL) {
            slot->bank = NULL;
        }
    }
    func_80A10A10_jp();
}

s32 aINS_make_actor(Game_Play* play, s32 type, xyz_t* pos) {
    Clip_unk_07C_unk_0_arg0 init;

    init.unk_00 = type;
    xyz_t_move(&init.unk_04, pos);
    init.unk_10 = 1;
    init.unk_14 = play;

    return common_data.clip.unk_07C->unk_0(&init, 1);
}

void func_80A10314_jp(Insect* manager, Game_Play* game_play) {
    struct { s32 bank; s32 unused; } data;
    data.bank = game_play->objectExchangeBank.num;

    if (mSc_secure_exchange_keep_bank(&game_play->objectExchangeBank, 0, 0x2400)) {
        manager->objectBank = data.bank;
    }
}

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/actors/ovl_Insect/ac_insect/func_80A1035C_jp.s")

void func_80A103F8_jp(ObjectExchangeBank* bank) {
    extern Insect* D_80A11690_jp;
    extern void func_80A1035C_jp(u8*, InsectSlot*);
    Insect* manager = D_80A11690_jp;
    InsectSlot* slot = manager->slots;
    u8* segment = bank->status[manager->objectBank].segment;
    s32 i;

    for (i = 0; i < 3; i++, segment += 0xC00, slot++) {
        if (slot->active == TRUE) {
            func_80A1035C_jp(segment, slot);
        }
    }
}

void func_80A10494_jp(InsectSlot* slot, Game_Play* game_play) {
    if (slot->type == 27) {
        if (slot->hasLight != FALSE) {
            Global_light_list_delete(&game_play->glight, slot->light);
            slot->hasLight = FALSE;
        }
    }
    slot->active = FALSE;
    ClObjPipe_dt(game_play, &slot->collider);
}

s32 func_80A104F8_jp(s32 special) {
    extern Insect* D_80A11690_jp;
    Insect* manager = D_80A11690_jp;
    s32 i;
    InsectSlot* slot;

    if (special == 0) {
        for (i = 0, slot = manager->slots; i < 2; i++, slot++) {
            if (slot->active == FALSE) {
                return i;
            }
        }
        return -1;
    }
    if (manager->slots[2].active == FALSE) {
        return 2;
    }
    return -1;
}

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/actors/ovl_Insect/ac_insect/func_80A10558_jp.s")

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/actors/ovl_Insect/ac_insect/func_80A108AC_jp.s")

/* Native four-entry insect clip (later GameCube: aINS_init_dma_and_clip_area). */
typedef struct NativeInsectClip {
    Clip_unk_07C base;
    void (*destroy)(InsectSlot*, Game_Play*);
    s32 (*makeActor)(Game_Play*, s32, xyz_t*);
} NativeInsectClip;
typedef char NativeInsectClipSizeCheck[(sizeof(NativeInsectClip) == 0x10) ? 1 : -1];

void func_80A109A4_jp(Insect* manager, Game_Play* play) {
    extern NativeInsectClip B_80A16FC0_jp;
    extern s32 func_80A108AC_jp(Clip_unk_07C_unk_0_arg0*, s32);

    common_data.clip.unk_07C = &B_80A16FC0_jp.base;
    common_data.clip.unk_07C->unk_0 = func_80A108AC_jp;
    common_data.clip.unk_07C->unk_4 = func_80A103F8_jp;
    ((NativeInsectClip*)common_data.clip.unk_07C)->destroy = func_80A10494_jp;
    ((NativeInsectClip*)common_data.clip.unk_07C)->makeActor = aINS_make_actor;
    func_80A10314_jp(manager, play);
}

void func_80A10A10_jp(void) {
    common_data.clip.unk_07C = NULL;
}

void aINS_position_move(Actor* actor) {
    InsectSlot* slot = (InsectSlot*)actor;
    s16 angleY = actor->world.rot.y;

    xyz_t_move(&actor->prevPos, &actor->world.pos);
    chase_f(&actor->speed, slot->targetSpeed, slot->speedStep);

    actor->velocity.x = sin_s(angleY) * actor->speed;
    actor->velocity.z = cos_s(angleY) * actor->speed;

    if (slot->type != 27) {
        if ((slot->type != 0 && slot->type != 1 &&
             slot->type != 2 && slot->type != 3) ||
            actor->params == 0) {
            chase_f(&actor->velocity.y,
                    actor->terminalVelocity, actor->gravity);
        }
    }

    Actor_position_move(actor);
}

void func_80A10ADC_jp(InsectSlot* slot) {
    switch (slot->collisionMode) {
        case 1:
            mCoBG_BgCheckControll(NULL, &slot->actor, 12.0f, slot->collisionRadius, 1, 0, 0);
            break;
        case 2:
            mCoBG_BgCheckControll(NULL, &slot->actor, 12.0f, slot->collisionRadius, 0, 0, 0);
            break;
        case 3:
            mCoBG_BgCheckControll(NULL, &slot->actor, 6.0f, slot->collisionRadius, 1, 0, 0);
            break;
    }
}

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/actors/ovl_Insect/ac_insect/func_80A10B88_jp.s")

extern void func_80A10B88_jp(f32*, ActorListEntry*, xyz_t*, InsectSlot*);

f32 aINS_get_stress(InsectSlot* slot, Game_Play* play) {
    struct {
        f32 stress;
        s32 unused; /* Native stack has a trailing word. */
    } data;
    s32 i;
    data.stress = 0.0f;

    for (i = 0; i < ACTOR_PART_MAX; i++) {
        switch (i) {
            case ACTOR_PART_1:
            case ACTOR_PART_PLAYER:
            case ACTOR_PART_NPC:
            case ACTOR_PART_4:
                func_80A10B88_jp(&data.stress, &play->actorInfo.actorLists[i], &slot->actor.world.pos, slot);
                break;
        }
    }
    return data.stress;
}


/* GameCube role: aINS_calc_patience; N64 timing is native. */
void aINS_calc_patience(InsectSlot* slot, Game_Play* play) {
    f32 stress = aINS_get_stress(slot, play);

    if (fabsf(stress) < 0.008f) {
        slot->patience -= 1.0f;
        if (slot->patience < 0.0f) {
            slot->patience = 0.0f;
        }
    } else {
        slot->patience += stress;
        if (slot->patience > 100.0f) {
            slot->patience = 100.0f;
        }
    }
}

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/actors/ovl_Insect/ac_insect/func_80A10EF4_jp.s")

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/actors/ovl_Insect/ac_insect/aINS_actor_move.s")

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/actors/ovl_Insect/ac_insect/func_80A11264_jp.s")

void aINS_actor_draw(Actor* thisx, Game_Play* play) {
    GraphicsContext* graph = play->state.gfxCtx;
    Insect* insect = (Insect*)thisx;
    InsectSlot* slot = insect->slots;
    s32 alpha;
    s32 i;
    s32 draw_type;

    Matrix_push();
    _texture_z_light_fog_prim(graph);
    _texture_z_light_fog_prim_xlu(graph);

    for (i = 0; i < 3; i++) {
        draw_type = (s32)slot->animeFrame * 2;
        if (slot->active == 1 && slot->actor.isDrawn &&
            (slot->actor.flags & 0x60) == 0x60) {
            if (slot->initMatrix == 1) {
                draw_type = 0;
            }
            alpha = slot->alpha0;
            if (func_800B3B74_jp() != &slot->actor &&
                Camera2_CheckCullingMode() &&
                Camera2_CheckEnterCullingArea(slot->actor.world.pos.x, slot->actor.world.pos.z, 60.0f)) {
                alpha = 0;
            }
            if (slot->type == 0x1B) {
                draw_type = (s32)slot->animeFrame;
                alpha -= slot->alpha2;
                if (alpha < 0) {
                    alpha = 0;
                }
            }
            func_80A11264_jp(graph, slot, play, draw_type, alpha);
            if (slot->type != 0x1B) {
                func_80A11264_jp(graph, slot, play, draw_type + 1, alpha);
            } else {
                draw_type = (s32)slot->secondFrame;
                alpha = slot->alpha1 - slot->alpha2;
                if (alpha < 0) {
                    alpha = 0;
                }
                func_80A11264_jp(graph, slot, play, draw_type, alpha);
            }
            slot->initMatrix = 0;
        }
        slot++;
    }
    Matrix_pull();
}
