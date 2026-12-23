#include "overlays/actors/ovl_Weather/ac_weather.h"
#include "overlays/gamestates/ovl_play/m_play.h"
#include "macros.h"

extern Gfx* D_80A3DEB0_jp[];
extern xyz_t D_80A3DED0_jp;
extern Gfx D_6000000[];
s32 func_80A3D7E0_jp(Actor* thisx, Game_Play* play);
void func_80A3D834_jp(Actor* thisx, Game_Play* play);
void func_80A3DA08_jp(WeatherPrv* priv, Game_Play* play);
s32 func_80A3DA8C_jp(WeatherPrv* priv);
void func_80A3DB5C_jp(WeatherPrv* priv);
void func_80A3DC54_jp(WeatherPrv* priv);
void func_80A3DC70_jp(WeatherPrv* priv, Game_Play* play);
void func_80A3DCF4_jp(Game_Play* play);
void func_80A3DD20_jp(WeatherPrv* priv, Game_Play* play);

s32 func_80A3D7E0_jp(Actor* thisx, Game_Play* play) {
    Weather* this = (Weather*)thisx;
    s32 cur = this->currentLevel;
    if (cur == 1) {
        if (!(play->state.frameCounter & 7)) {
            return 1;
        } else {
            return 0;
        }
    } else {
        if (!(play->state.frameCounter & 3)) {
            return 1;
        } else {
            return 0;
        }
    }
}

void func_80A3D834_jp(Actor* thisx, Game_Play* play) {
    Weather* this = (Weather*)thisx;
    xyz_t pos = this->pos;
    f32 y = pos.y + 230.0f;
    s32 count = common_data.clip.weatherClip->getPrvNum(thisx);
    xyz_t base = D_80A3DED0_jp;
    UNUSED s32 pad;
    WeatherPrv* priv;
    f32 x;
    f32 z;
    xyz_t modPos;

    if (func_80A3D7E0_jp(thisx, play) != 0) {
        base.y = -1.6f + (RANDOM_F(-0.19999993f));
        if (count != -1) {
            x = -100.0f + (RANDOM_F(200.0f));
            z = -200.0f + (RANDOM_F(380.0f));

            modPos = pos;

            modPos.x += x;
            modPos.z += z;
            modPos.y = y;

            priv = common_data.clip.weatherClip->getPrv(4, 140, &modPos, &base, thisx, count);
            if (priv != NULL) {
                func_80A3DA08_jp(priv, play);
                priv->work[3] = 0;
                priv->work[4] = 313.0f + (RANDOM_F(521.0f));
                priv->currentY = y;
            }
        }
    }
}

void func_80A3DA08_jp(WeatherPrv* priv, Game_Play* play) {
    priv->work[0] = (s16)(s32)RANDOM_F(3.0f);
    priv->work[1] = (s16)(s32)RANDOM_F(65535.0f);
    priv->work[2] = (s16)(s32)RANDOM_F(65535.0f);
}

s32 func_80A3DA8C_jp(WeatherPrv* priv) {
    UNUSED s32 pad;
    Weather* weather = common_data.clip.weatherClip->actor;
    s32 ret = 0;

    if (weather != NULL) {
        xyz_t pos;
        f32 leafTemp;
        pos = weather->pos;
        leafTemp = priv->pos.x;

        if (leafTemp < (pos.x + (-100.0f))) {
            ret |= 2;
        }
        if (leafTemp > (pos.x + (100.0f))) {
            ret |= 8;
        }
        leafTemp = priv->pos.z;

        if (leafTemp > (pos.z + (180.0f))) {
            ret |= 4;
        }
        if (leafTemp < (pos.z + (-200.0f))) {
            ret |= 1;
        }
    }

    return ret;
}

void func_80A3DB5C_jp(WeatherPrv* priv) {
    s32 border = func_80A3DA8C_jp(priv);

    if (border != 0) {
        if ((border >> 1) & 1) {
            priv->pos.x += 200.0f;
        }
        if ((border >> 3) & 1) {
            priv->pos.x -= 200.0f;
        }
        if ((border >> 2) & 1) {
            priv->pos.z -= 380.0f;
        }
        if (border & 1) {
            priv->pos.z += 380.0f;
        }
    }

    if (common_data.clip.weatherClip != NULL) {
        f32 y;
        Weather* weather = common_data.clip.weatherClip->actor;

        if (weather != NULL) {
            y = 230.0f + weather->pos.y;
            if (priv->pos.y < +weather->pos.y) {
                priv->pos.y = (y + (priv->pos.y - priv->currentY));
                priv->currentY = y;
            }
        }
    }
}

void func_80A3DC54_jp(WeatherPrv* priv) {
    priv->pos.x += 0.9f;
}

void func_80A3DC70_jp(WeatherPrv* priv, Game_Play* play) {

    priv->pos.x += priv->speed.x;
    priv->pos.y += priv->speed.y;
    priv->pos.z += priv->speed.z;

    priv->work[3] += priv->work[4];
    func_80A3DC54_jp(priv);
    func_80A3DB5C_jp(priv);
    priv->work[1] += 4536;
    priv->work[2] += 2280;
}

void func_80A3DCF4_jp(Game_Play* play) {
    OPEN_DISPS(play->state.gfxCtx);
    gSPDisplayList(POLY_XLU_DISP++, D_6000000);
    CLOSE_DISPS(play->state.gfxCtx);
}

void func_80A3DD20_jp(WeatherPrv* priv, Game_Play* play) {
    /* Retain the unused scale/min locals also present in the later GameCube leaf renderer. */
    UNUSED f32 scale;
    UNUSED f32 min;
    xyz_t pos;
    xyz_t screenPos;

    pos.x = priv->pos.x + (6.0f * sin_s(priv->work[3]));

    pos.z = priv->pos.z + (6.0f * cos_s(priv->work[3]));
    pos.y = priv->pos.y;
    Game_play_Projection_Trans(play, &pos, &screenPos);

    if ((screenPos.x >= 0.0f) && (screenPos.x < SCREEN_WIDTH) && (screenPos.y >= 0.0f) &&
        (screenPos.y < SCREEN_HEIGHT)) {
        Mtx* work = GRAPH_ALLOC(play->state.gfxCtx, sizeof(Mtx));

        OPEN_DISPS(play->state.gfxCtx);

        suMtxMakeSRT(work, 0.005f, 0.005f, 0.005f, priv->work[2], priv->work[1], priv->work[2], pos.x, pos.y, pos.z);

        gSPMatrix(POLY_XLU_DISP++, work, G_MTX_NOPUSH | G_MTX_LOAD | G_MTX_MODELVIEW);

        gSPDisplayList(POLY_XLU_DISP++, D_80A3DEB0_jp[priv->work[0]]);

        CLOSE_DISPS(play->state.gfxCtx);
    }
}
