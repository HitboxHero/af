#include "ac_field_draw.h"
#include "m_actor_dlftbls.h"
#include "m_object.h"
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
void func_80934C38_jp(Actor* thisx, Game_Play* play, s32 bx, s32 bz);
void func_80934CE8_jp(Actor* thisx, Game_Play* play, s32 bx, s32 bz);
void func_80934E2C_jp(Gfx* dl, Actor* thisx, Game_Play* play);
void func_80934E5C_jp(Gfx* dl, Actor* thisx, Game_Play* play);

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

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/actors/ovl_Field_Draw/ac_field_draw/Bg_Draw_Actor_ct.s")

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

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/actors/ovl_Field_Draw/ac_field_draw/func_80934C38_jp.s")

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/actors/ovl_Field_Draw/ac_field_draw/func_80934CE8_jp.s")

void func_80934E2C_jp(Gfx* dl, Actor* thisx, Game_Play* play) {
    if (dl != NULL) {
        GraphicsContext* gfx = play->state.gfxCtx;
        gSPDisplayList(gfx->polyOpa.p++, dl);
    }
}

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/actors/ovl_Field_Draw/ac_field_draw/func_80934E5C_jp.s")

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/actors/ovl_Field_Draw/ac_field_draw/func_80934EDC_jp.s")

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
