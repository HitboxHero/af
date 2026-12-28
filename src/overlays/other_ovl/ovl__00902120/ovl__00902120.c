#include "global.h"
#include "ef_effect_overlay.h"
typedef struct HanabiFrame {
    s16 frame;
    s16 effect_id;
} HanabiFrame; /* 4 */

typedef struct HanabiSet {
    HanabiFrame* frame_effects;
    s32 count;
} HanabiSet; /* 8 */

extern xyz_t D_80A3AB98_jp;
extern xyz_t D_80A3ABA4_jp;


extern HanabiSet* D_80A3ACC0_jp[8];
extern s32 func_8007E1D8_jp(s32 event_type);

void func_80A3A680_jp(xyz_t* out_pos, Game_Play* play) {
    struct Player* player = get_player_actor_withoutCheck(play);
    Actor* player_actor = (Actor*)player;
    xyz_t zerovec = D_80A3AB98_jp;

    *out_pos = zerovec;
    if (player != NULL) {
        xyz_t player_pos = player_actor->world.pos;
        s32 bx, bz;
        xyz_t wpos = D_80A3ABA4_jp;

        if (mFI_BlockKind2BkNum(&bx, &bz, 0x8000) &&
            mFI_BkNum2WposXZ(&wpos.x, &wpos.z, bx, bz)) {
            wpos.x += 320.0f;
            wpos.y = 0.0f;
            wpos.z += 320.0f;
            out_pos->x = (wpos.x + player_pos.x) * 0.5f;
            out_pos->y = func_80089114_jp(bx, bz) + 20.0f;
            out_pos->z =
                (wpos.z + player_pos.z) * 0.5f - 40.0f;
        }
    }
}
void func_80A3A7E8_jp(xyz_t pos, s32 prio, s16 angle,
                      Game_Play* play, u16 item_name,
                      s16 arg0, s16 arg1) {
    xyz_t out_pos;

    func_80A3A680_jp(&out_pos, play);
    EC->make(0x2A, out_pos, NULL, play, NULL,
             item_name, prio, 0, 0);
}
void func_80A3A87C_jp(EffectInstance* effect, Game_Play* play,
                      void* ct_arg) {
    s32 f = (s32)(fqrand() * 1000.0f) % 4;
    s32 end = func_8007E1D8_jp(11);
    s32 hour = common_data.time.rtcTime.hour;

    effect->timer = 100;
    if (hour >= end && hour <= func_8007E1D8_jp(11)) {
        effect->specific[1] = 1;
        effect->specific[0] = f + 4;
    } else {
        effect->specific[1] = 0;
        effect->specific[0] = f;
    }
}
void func_80A3A94C_jp(EffectInstance* effect, Game_Play* play) {
    s16 alive_frames = 100 - effect->timer;
    s32 idx = effect->specific[0];
    HanabiSet* set = D_80A3ACC0_jp[idx];
    HanabiFrame* frame_effect = set->frame_effects;
    s32 i;
    s32 count = set->count;

    func_80A3A680_jp(&effect->position, play);

    for (i = 0; i < count; frame_effect++, i++) {
        if (frame_effect->frame == alive_frames) {
            xyz_t effect_position = effect->position;
            s32 effect_id = frame_effect->effect_id;
            s32 bx, bz;
            s16 arg = 0;

            if (effect->specific[1] == 1) {
                arg = 1;
            }

            effect_position.x += fqrand() * 250.0f - 125.0f;
            effect_position.z += fqrand() * 250.0f - 125.0f;

            mFI_Wpos2BlockNum(&bx, &bz, effect_position);

            if (!EC->lookat(effect->position) ||
                mFI_CheckBlockKind_OR(bx, bz, 0x4040)) {
                effect_id = 0x52;
            }

            EC->spawn(effect_id, effect_position, effect->prio,
                      0, &play->state, effect->item_name, arg, 0);
        }
    }
}
void func_80A3AB6C_jp(EffectInstance* effect, Game_Play* play) {
}
