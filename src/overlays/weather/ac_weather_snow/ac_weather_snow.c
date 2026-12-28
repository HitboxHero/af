#include "overlays/actors/ovl_Weather/ac_weather.h"
#include "overlays/gamestates/ovl_play/m_play.h"
#include "macros.h"
#include "m_player_lib.h"
#include "overlays/actors/player_actor/m_player.h"
#include "m_lib.h"
#include "sys_matrix.h"
#include "libc64/math64.h"

extern u8 D_6000000[];


extern Gfx D_6000048[];
extern void xyz_t_add(xyz_t*, xyz_t*, xyz_t*);
extern xyz_t D_80A3CF94_jp;
s32 func_80A3C890_jp(Actor* thisx, Game_Play* play);
void func_80A3C8F8_jp(Actor* thisx, Game_Play* play);
void func_80A3CACC_jp(WeatherPrv* priv, Game_Play* play);
void func_80A3CB8C_jp(WeatherPrv* priv, Game_Play* play);
void func_80A3CCB4_jp(WeatherPrv* priv);
void func_80A3CD08_jp(WeatherPrv* priv, Game_Play* play);
void func_80A3CD58_jp(Game_Play* play);

s32 func_80A3C890_jp(Actor* thisx, Game_Play* play) {
    Weather* this = (Weather*)thisx;
    s32 cur = this->currentLevel;
    if (cur == 1) {
        if (!(play->state.frameCounter & 3)) {
            return 1;
        } else {
            return 0;
        }
    } else if (cur == 2) {
        if (play->state.frameCounter & 1) {
            return 1;
        } else {
            return 0;
        }
    }
    return 1;
}

void func_80A3C8F8_jp(Actor* thisx, Game_Play* play) {
    Weather* this = (Weather*)thisx;
    xyz_t pos = this->pos;
    f32 y = pos.y + 230.0f;
    s32 count = common_data.clip.weatherClip->getPrvNum(thisx);
    xyz_t base = D_80A3CF94_jp;
    UNUSED s32 pad;
    WeatherPrv* priv;
    f32 x;
    f32 z;
    xyz_t modPos;

    if (func_80A3C890_jp(thisx, play) != 0) {
        base.y = -1.0f + (RANDOM_F(-4.0f));
        if (count != -1) {
            x = -100.0f + (RANDOM_F(200.0f));
            z = -200.0f + (RANDOM_F(380.0f));

            modPos = pos;

            modPos.x += x;
            modPos.z += z;
            modPos.y = y;

            priv = common_data.clip.weatherClip->getPrv(2, 140, &modPos, &base, thisx, count);
            if (priv != NULL) {
                func_80A3CACC_jp(priv, play);
                priv->work[0] = 0;
                priv->work[1] = 313.0f + (RANDOM_F(521.0f));
                priv->currentY = y;
            }
        }
    }
}

void func_80A3CACC_jp(WeatherPrv* priv, Game_Play* play) {

}

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/weather/ac_weather_snow/ac_weather_snow/func_80A3CADC_jp.s")

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/weather/ac_weather_snow/ac_weather_snow/func_80A3CB8C_jp.s")

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/weather/ac_weather_snow/ac_weather_snow/func_80A3CCB4_jp.s")

void func_80A3CD08_jp(WeatherPrv* priv, Game_Play* play) {
    xyz_t_add(&priv->pos, &priv->speed, &priv->pos);
    priv->work[0] += priv->work[1];
    func_80A3CCB4_jp(priv);
    func_80A3CB8C_jp(priv, play);
}

void func_80A3CD58_jp(Game_Play* play) {
    OPEN_DISPS(play->state.gfxCtx);
    gSPDisplayList(POLY_XLU_DISP++, D_6000048);
    CLOSE_DISPS(play->state.gfxCtx);
}

#define aWeatherSnow_draw func_80A3CD84_jp
void aWeatherSnow_draw(WeatherPrv* priv, Game_Play* play) {
    xyz_t pos;
    Game* game = &play->state;
    xyz_t screen;
    Player* player = get_player_actor_withoutCheck(play);
    Mtx* matrix;
    f32 scale;
    f32 height;
    f32 drawScale;

    pos.x = sin_s(priv->work[0]) * 6.0f + priv->pos.x;
    pos.y = priv->pos.y;
    pos.z = cos_s(priv->work[0]) * 6.0f + priv->pos.z;

    Game_play_Projection_Trans(play, &pos, &screen);

    if (0.0f <= screen.x && screen.x < 320.0f &&
        0.0f <= screen.y && screen.y < 240.0f) {
        matrix = GRAPH_ALLOC(game->gfxCtx, sizeof(Mtx));

        height = pos.y - (player->actor.world.pos.y + 40.0f);

        if (height < 0.0f) {
            height = 0.0f;
        }

        scale = height / 20.0f;

        if (scale > 1.0f) {
            scale = 1.0f;
        }

        drawScale = 0.00195999979042f * scale;
        OPEN_DISPS(game->gfxCtx);

        suMtxMakeTS(matrix,
                    drawScale,
                    drawScale,
                    drawScale,
                    pos.x, pos.y, pos.z);

        gSPMatrix(POLY_XLU_DISP++, matrix,
                  G_MTX_NOPUSH | G_MTX_LOAD | G_MTX_MODELVIEW);

        gSPMatrix(POLY_XLU_DISP++, play->unk_1E9C,
                  G_MTX_NOPUSH | G_MTX_MUL | G_MTX_MODELVIEW);

        gSPDisplayList(POLY_XLU_DISP++, (Gfx*)(D_6000000 + 0xD0));

        CLOSE_DISPS(game->gfxCtx);
    }
}
