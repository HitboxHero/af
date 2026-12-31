#include "global.h"
#include "6B3DC0.h"
#include "color.h"
#include "ef_effect_overlay.h"

void func_80A4A3C0_jp(xyz_t pos, s32 prio, s16 angle,
                      Game_Play* play, u16 item_name,
                      s16 arg0, s16 arg1) {
    struct { s16 angle; } args;
    args.angle = arg0;
    EC->make(0x30, pos, NULL, play, &args,
             item_name, prio, 0, 0);
}
void func_80A4A454_jp(EffectInstance* effect,
                      Game_Play* play, void* ct_arg) {
    effect->timer = 10;
    effect->specific[0] = *(s16*)ct_arg;
}
void func_80A4A470_jp(EffectInstance* effect, Game_Play* play) {
}
typedef struct {
    char* str;
    s32 len;
    Color_RGBA8 color;
} EffectTextEntry;

extern EffectTextEntry* D_80A4A5C8_jp[];

void func_80A4A480_jp(EffectInstance* effect, Game_Play* play) {
    s32 index = effect->specific[0];

    if (index < 2) {
        EffectTextEntry* entry = D_80A4A5C8_jp[index];
        char* str = entry->str;
        s32 len = entry->len;
        f32 x, y;
        Color_RGBA8 color = entry->color;

        mFont_SetMatrix(play->state.gfxCtx, 1);
        x = (320.0f - len) * 0.5f;
        y = 162.0f;

        mFont_SetLineStrings_AndSpace(
            &play->state, str, len,
            x, y,
            color.r, color.g, color.b, color.a,
            0, 1, 0, 1.0f, 1.0f, 1);

        mFont_UnSetMatrix(play->state.gfxCtx, 1);
    }
}
