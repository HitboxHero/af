#include "overlays/actors/ovl_Weather/ac_weather.h"
#include "overlays/gamestates/ovl_play/m_play.h"
#include "m_event.h"
#include "m_player_lib.h"
#include "macros.h"

#include "m_collision_bg.h"
extern Gfx D_6000040[];

s32 func_80A3C130_jp(Actor* thisx);
void func_80A3C3D8_jp(WeatherPrv* priv, Game_Play* play);
void func_80A3C3E8_jp(WeatherPrv* priv);
void func_80A3C420_jp(Actor* actor, Game_Play* play, xyz_t pos);
void func_80A3C510_jp(Game_Play* play);

s32 func_80A3C130_jp(Actor* thisx) {
    Weather* this = (Weather*)thisx;
    if (this->currentLevel == 1) {
        return 2;
    } else if (this->currentLevel == 2) {
        return 4;
    }
    return 6;
}

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/weather/ac_weather_rain/ac_weather_rain/func_80A3C168_jp.s")

void func_80A3C3D8_jp(WeatherPrv* priv, Game_Play* play) {

}

void func_80A3C3E8_jp(WeatherPrv* priv) {
    priv->pos.x += priv->speed.x;
    priv->pos.y += priv->speed.y;
    priv->pos.z += priv->speed.z;
}

void func_80A3C420_jp(Actor* actor, Game_Play* play, xyz_t pos) {
    s32 privNum = common_data.clip.weatherClip->getPrvNum(actor);
    WeatherPrv* priv;
    if (privNum != -1) {
        if (mEv_CheckTitleDemo() == -9) {
            Actor* player = (Actor*)get_player_actor_withoutCheck(play);
            pos.y = player->world.pos.y;
        } else {
            pos.y = mCoBG_GetBgY_OnlyCenter_FromWpos(pos, 0.0f);
        }
        priv = common_data.clip.weatherClip->getPrv(1, 4, &pos, NULL, actor, privNum);
        if (priv != NULL) {
            func_80A3C3D8_jp(priv, play);
            priv->work[0] = 1;
        }
    }
}

void func_80A3C510_jp(Game_Play* play) {
    OPEN_DISPS(play->state.gfxCtx);
    gSPDisplayList(POLY_XLU_DISP++, D_6000040);
    CLOSE_DISPS(play->state.gfxCtx);
}

void func_80A3C53C_jp(WeatherPrv* priv, Game_Play* play) {
    s16 elapsed = 1000 - priv->timer;
    Actor* actor;

    if (priv->work[0] == 0) {
        func_80A3C3E8_jp(priv);

        if (elapsed >= 5) {
            if (common_data.clip.weatherClip != NULL) {
                actor = (Actor*)common_data.clip.weatherClip->actor;

                if (actor != NULL) {
                    common_data.clip.weatherClip->removePrv(actor, priv->id);
                    func_80A3C420_jp(actor, play, priv->pos);
                }
            }
        }
    }
}

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/weather/ac_weather_rain/ac_weather_rain/func_80A3C5F0_jp.s")
