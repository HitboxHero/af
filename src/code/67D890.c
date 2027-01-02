#include "global.h"
#include "m_lib.h"
#include "m_player_lib.h"
#include "m_demo.h"
#include "m_event.h"
#include "overlays/actors/player_actor/m_player.h"

extern s32 func_800B3CB4_jp(void);

#include "m_common_data.h"
#include "overlays/gamestates/ovl_play/m_play.h"

typedef struct BantiTextureSelector {
    u32 unk_00;
    void** textures;
    u8* indices;
} BantiTextureSelector;

typedef struct BantiSegmentDescriptor {
    s8 segment;
    BantiTextureSelector* selector;
} BantiSegmentDescriptor;

void func_8005A154_jp(Game_Play*, Gfx*, s32, BantiTextureSelector*, s32, s32);


extern s32 B_8011B8B0_jp;
extern s32 B_8011B8B4_jp;
extern s32 B_8011B8B8_jp;
extern f32 B_FLT_8011B8BC_jp;
extern s32 B_8011B8C0_jp;

/* GameCube banti_ct: initialize the native clock/address display state. */
void func_80059BF0_jp(void) {
    B_8011B8B0_jp = 0;
    B_8011B8B4_jp = 0;
    B_8011B8B8_jp = 0;
    B_FLT_8011B8BC_jp = 0.0f;
    B_8011B8C0_jp = 0;
}

void banti_move(Game_Play* play) {
    s32 type;
    s32 update = FALSE;
    struct {
        xyz_t screen;
        s32 unused; /* Native projected-position stack slot includes a trailing word. */
    } projected;
    Player* player = get_player_actor_withoutCheck(play);

    Game_play_Projection_Trans(play, &player->actor.world.pos, &projected.screen);

    if (projected.screen.x >= 180.0f && projected.screen.y >= 150.0f) {
        if (B_FLT_8011B8BC_jp < 0.01f) {
            B_8011B8C0_jp = TRUE;
            B_8011B8B4_jp = FALSE;
        } else if (B_8011B8C0_jp != TRUE) {
            B_8011B8B4_jp = TRUE;
        }
    } else {
        if (B_FLT_8011B8BC_jp < 0.01f) {
            B_8011B8C0_jp = FALSE;
            B_8011B8B4_jp = FALSE;
        } else if (B_8011B8C0_jp != FALSE) {
            B_8011B8B4_jp = TRUE;
        }
    }
    type = func_800B3CB4_jp();
    if (B_8011B8B0_jp != type) {
        B_8011B8B8_jp++;
        if (type == 3) {
            if (B_8011B8B8_jp > 25) {
                update = TRUE;
            }
        } else if (B_8011B8B0_jp != 0) {
            if (B_8011B8B8_jp > 15 || type == 2) {
                update = TRUE;
            }
        } else if (B_8011B8B8_jp > 25 || type == 2) {
            update = TRUE;
        }
        if (update) {
            B_8011B8B8_jp = 0;
            B_8011B8B0_jp = type;
        }
    } else {
        B_8011B8B8_jp = 0;
    }
    if (mDemo_CheckDemo() || mEv_CheckTitleDemo() > 0 || B_8011B8B4_jp != FALSE) {
        B_8011B8B0_jp = 1;
        /* Complement form preserves the native single-precision rate and immediate. */
        add_calc(&B_FLT_8011B8BC_jp, 0.0f, 0.2f, (f32)(1.0 - 0.8), 0.01f);
    } else if (B_8011B8B0_jp == 0 && play->submenu.moveProcIndex == 0) {
        add_calc(&B_FLT_8011B8BC_jp, 1.0f, 0.2f, 0.085f, 0.001f);
    } else {
        add_calc(&B_FLT_8011B8BC_jp, 0.0f, 0.2f, 0.085f, 0.001f);
    }
}

#pragma GLOBAL_ASM("asm/jp/nonmatchings/code/67D890/func_80059EC0_jp.s")

/* Native 12-hour clock display texture selector. */
s32 func_8005A070_jp(s32 digit) {
    s32 value;
    switch (digit) {
        case 0:
            if (common_data.time.rtcTime.hour < 12) {
                value = 0;
            } else {
                value = 1;
            }
            break;
        case 1:
            value = common_data.time.rtcTime.hour;
            if (value >= 12) {
                value -= 12;
            }
            value /= 10;
            break;
        case 2:
            value = common_data.time.rtcTime.hour;
            if (value >= 12) {
                value -= 12;
            }
            value %= 10;
            break;
        case 3:
            value = common_data.time.rtcTime.min / 10;
            break;
        case 4:
            value = common_data.time.rtcTime.min % 10;
            break;
        default:
            value = 0;
            break;
    }
    return value;
}

extern s32 func_80059EC0_jp(s32 digit);
/* Set the selected digit's texture segment while the player is in a valid block. */
void func_8005A154_jp(Game_Play* play, Gfx* gfx, s32 segment, BantiTextureSelector* selector, s32 digit, s32 clock) {
    Gfx* packet = gfx;
    void** textures = Lib_SegmentedToVirtual(selector->textures);
    u8* indices = Lib_SegmentedToVirtual(selector->indices);
    s32 bx;
    s32 bz;
    Player* player = get_player_actor_withoutCheck(play);
    if (mFI_Wpos2BlockNum(&bx, &bz, player->actor.world.pos)) {
        s32 index;
        void* texture;
        if (clock == 0) {
            index = func_80059EC0_jp(digit);
        } else {
            index = func_8005A070_jp(digit);
        }
        texture = Lib_SegmentedToVirtual(textures[indices[index]]);
        gSPSegment(packet, segment, texture);
    }
}


/* A negative segment descriptor marks the final displayed digit. */
s32 func_8005A238_jp(Game_Play* play, Gfx* gfx, BantiSegmentDescriptor* descriptor, s32 clock) {
    s32 count = 0;
    s32 segment;
    s32 slot;
    if (descriptor != NULL && descriptor->segment != 0) {
        do {
            segment = descriptor->segment;
            slot = ABS(segment) + 7;
            func_8005A154_jp(play, &gfx[count], slot, Lib_SegmentedToVirtual(descriptor->selector), count, clock);
            descriptor++;
            count++;
        } while (segment >= 0);
    }
    return count;
}

#pragma GLOBAL_ASM("asm/jp/nonmatchings/code/67D890/banti_draw.s")
