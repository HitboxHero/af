#define aFD_SetBeachColorOpaSegment func_80934C38_jp
#include "ac_field_draw.h"
#include "m_actor_dlftbls.h"
#include "m_object.h"
#include "m_field_info.h"
#include "m_field_loaded_block.h"
#include "m_rcp.h"
#include "overlays/gamestates/ovl_play/m_play.h"

void Bg_Draw_Actor_ct(Actor* thisx, Game_Play* game_play);
void Bg_Draw_Actor_dt(Actor* thisx, Game_Play* game_play);
void Bg_Draw_Actor_move(Actor* thisx, Game_Play* game_play);
void Bg_Draw_Actor_draw(Actor* thisx, Game_Play* game_play);

#include "m_player_lib.h"

#include "evw_anime.h"
#include "m_lib.h"
#include "gfx.h"
extern EvwAnimeData D_8093590C_jp[];
extern void func_80934EDC_jp(FieldDrawBlock*, Actor*, Game_Play*);
void func_809347E0_jp(Actor* thisx, Game_Play* play);
void func_80934B44_jp(Game* game);
void func_80934B68_jp(void* data, Game* game);
Gfx* func_80934BB0_jp(u8 r, u8 g, u8 b, u8 a, Game* game);
void aFD_SetBeachColorOpaSegment(Actor* thisx, Game_Play* play, s32 bx, s32 bz);
void func_80934CE8_jp(Actor* thisx, Game_Play* play, s32 bx, s32 bz);
void func_80934E2C_jp(Gfx* dl, void* loadedData, Game_Play* play);
void func_80934E5C_jp(Gfx* dl, void* loadedData, Game_Play* play);

#if 0
ActorProfile Field_Draw_Profile = {
    /* */ ACTOR_FIELD_DRAW,
    /* */ ACTOR_PART_5,
    /* */ ACTOR_FLAG_10 | ACTOR_FLAG_20,
    /* */ 0x0000,
    /* */ GAMEPLAY_KEEP,
    /* */ sizeof(Field_Draw),
    /* */ Bg_Draw_Actor_ct,
    /* */ Bg_Draw_Actor_dt,
    /* */ Bg_Draw_Actor_move,
    /* */ Bg_Draw_Actor_draw,
    /* */ NULL,
};
#endif

/* Place the field actor above the player using the original vertical offset. */
void func_809347E0_jp(Actor* thisx, Game_Play* play) {
    Actor* player = (Actor*)get_player_actor_withoutCheck(play);
    thisx->world.pos.x = player->world.pos.x;
    thisx->world.pos.y = player->world.pos.y + 1000.0f;
    thisx->world.pos.z = player->world.pos.z;
}

extern void func_809356A8_jp(Actor*, Game_Play*);
void Bg_Draw_Actor_ct(Actor* thisx, Game_Play* play) {
    Field_Draw* field = (Field_Draw*)thisx;
    FieldDrawBlock* block = field->blocks;
    FieldLoadedBlock* loadedBlocks = func_80088CBC_jp();
    FieldLoadedBlock* loaded;
    s32 i;
    func_809347E0_jp(thisx, play);
    loaded = loadedBlocks;
    for (i = 0; i < 4; i++, loaded++, block++) {
        block->blockX = loaded->blockX;
        block->blockZ = loaded->blockZ;
        mFI_BkNum2WposXZ(&block->pos.x, &block->pos.z, block->blockX, block->blockZ);
        block->pos.y = func_80089114_jp(block->blockX, block->blockZ);
        block->loadedData = loaded->loadedData;
    }
    func_809356A8_jp(thisx, play);
}

void Bg_Draw_Actor_dt(Actor* thisx UNUSED, Game_Play* game_play UNUSED) {
}

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/actors/ovl_Field_Draw/ac_field_draw/Bg_Draw_Actor_move.s")

void func_80934B44_jp(Game* game) {
    Evw_Anime_Set(game, D_8093590C_jp);
}

void func_80934B68_jp(void* data, Game* game) {
    if (data != NULL) {
        Evw_Anime_Set(game, Lib_SegmentedToVirtual(data));
    } else {
        func_80934B44_jp(game);
    }
}

/* Allocate an environment-color display list and terminate it. */
Gfx* func_80934BB0_jp(u8 r, u8 g, u8 b, u8 a, Game* game) {
    Gfx* gfx = GRAPH_ALLOC(game->gfxCtx, 2 * sizeof(Gfx));
    if (gfx != NULL) {
        gDPSetEnvColor(gfx, r, g, b, a);
        gSPEndDisplayList(gfx + 1);
        return gfx;
    }
    return NULL;
}

// aFD_SetBeachColorOpaSegment (native opaque and translucent buffers).
void aFD_SetBeachColorOpaSegment(Actor* thisx, Game_Play* play, s32 bx, s32 bz) {
    Field_Draw* field = (Field_Draw*)thisx;
    Game* game = &play->state;
    if (mFI_BkNum2BlockKind(bx, bz) & 0x800) {
        Gfx* dl = func_80934BB0_jp(field->marine.envColor.r, field->marine.envColor.g,
            field->marine.envColor.b, field->marine.envColor.a, game);
        if (dl != NULL) {
            _texture_z_light_fog_prim(game->gfxCtx);
            _texture_z_light_fog_prim_xlu(game->gfxCtx);
            OPEN_DISPS(game->gfxCtx);
            gSPSegment(POLY_OPA_DISP++, 12, dl);
            gSPSegment(POLY_XLU_DISP++, 12, dl);
            CLOSE_DISPS(game->gfxCtx);
        }
    }
}

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/actors/ovl_Field_Draw/ac_field_draw/func_80934CE8_jp.s")

void func_80934E2C_jp(Gfx* dl, void* loadedData, Game_Play* play) {
    if (dl != NULL) {
        GraphicsContext* gfx = play->state.gfxCtx;
        gSPDisplayList(gfx->polyOpa.p++, dl);
    }
}

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/actors/ovl_Field_Draw/ac_field_draw/func_80934E5C_jp.s")

#include "code_variables.h"
#include "sys_matrix.h"

extern void* func_80089C0C_jp(u8*, s32, s32);
extern Gfx* func_80089B1C_jp(s32, s32);
extern Gfx* func_80089B94_jp(s32, s32);

typedef void (*FieldDrawProc)(Game_Play*);
extern FieldDrawProc D_80935920_jp[];

void func_80934EDC_jp(FieldDrawBlock* block, Actor* thisx,
                     Game_Play* play) {
    Game* game = &play->state;
    u8 count;
    void* anime;
    Gfx* opa;
    Gfx* xlu;
    void* loaded;

    if (block->loadedData != NULL) {
        anime = func_80089C0C_jp(&count,
                                 block->blockX, block->blockZ);
        opa = func_80089B1C_jp(block->blockX, block->blockZ);
        xlu = func_80089B94_jp(block->blockX, block->blockZ);
        loaded = block->loadedData;

        Matrix_translate(block->pos.x, block->pos.y,
                         block->pos.z, 0);
        Matrix_scale(0.05f, 0.05f, 0.05f, 1);

        _texture_z_light_fog_prim_xlu(game->gfxCtx);
        _texture_z_light_fog_prim(game->gfxCtx);

        OPEN_DISPS(game->gfxCtx);

        gSPSegment(POLY_XLU_DISP++, 6, block->loadedData);
        gSPMatrix(POLY_XLU_DISP++,
                  _Matrix_to_Mtx_new(game->gfxCtx),
                  G_MTX_MODELVIEW | G_MTX_LOAD | G_MTX_NOPUSH);

        gSPSegment(POLY_OPA_DISP++, 6, block->loadedData);
        gSPMatrix(POLY_OPA_DISP++,
                  _Matrix_to_Mtx_new(game->gfxCtx),
                  G_MTX_MODELVIEW | G_MTX_LOAD | G_MTX_NOPUSH);

        CLOSE_DISPS(game->gfxCtx);

        SegmentBaseAddress[6] = (uintptr_t)loaded - K0BASE;

        func_80934B68_jp(anime, game);
        aFD_SetBeachColorOpaSegment(thisx, play,
                                    block->blockX, block->blockZ);
        func_80934CE8_jp(thisx, play,
                         block->blockX, block->blockZ);

        D_80935920_jp[common_data.fieldDrawType](play);

        func_80934E5C_jp(xlu, loaded, play);
        func_80934E2C_jp(opa, loaded, play);
    }
}

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/actors/ovl_Field_Draw/ac_field_draw/func_809350C0_jp.s")

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/actors/ovl_Field_Draw/ac_field_draw/func_809356A8_jp.s")

void Bg_Draw_Actor_draw(Actor* thisx, Game_Play* play) {
    Field_Draw* field = (Field_Draw*)thisx;
    FieldDrawBlock* block = field->blocks;
    s32 i;
    for (i = 0; i < 4; i++, block++) {
        func_80934EDC_jp(block, thisx, play);
    }
}
