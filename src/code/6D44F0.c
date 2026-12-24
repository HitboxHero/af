#include "global.h"
#include "6D44F0.h"
#include "m_common_data.h"
#include "m_field_info.h"
#include "m_player_lib.h"
#include "m_time.h"
#include "overlays/gamestates/ovl_play/m_play.h"

/* Original runtime growth state at common_data + 0x10150. */
typedef struct {
    u8 unk_150[4];
    u8 done;
    u8 days;
    s8 block_x;
    s8 block_z;
    lbRTC_time_c last_time;
} PlantGrowthState;

typedef char PlantGrowthStateSizeCheck[(sizeof(PlantGrowthState) == 0x10) ? 1 : -1];

#define GROWTH (*(PlantGrowthState*)(void*)common_data.unk_10150)

void mFI_BkandUtNum2Wpos(xyz_t*, s32, s32, s32, s32);
s32 func_80072340_jp(xyz_t);

void func_800B0850_jp(void) {
    /* Initialization uses a strict 07:00 boundary; daily dispatch uses >=. */
    if (common_data.time.nowSec > 25200) {
        GROWTH.done = TRUE;
    } else {
        GROWTH.done = FALSE;
    }
    GROWTH.block_x = -1;
    GROWTH.block_z = -1;
    GROWTH.days = 0;
}

void func_800B0890_jp(void) {
    s32 days = GROWTH.days + 1;
    if (days > 8) {
        days = 8;
    }
    GROWTH.days = days;
}

u8 func_800B08BC_jp(void) {
    lbRTC_time_c growth_time = GROWTH.last_time;
    lbRTC_time_c now = common_data.time.rtcTime;
    s32 i;
    for (i = 0; i < 6; i++) {
        if (lbRTC_IsOverTime(&now, &growth_time) == 1) {
            break;
        }
        lbRTC_Add_DD(&growth_time, 1);
    }
    return i;
}

#pragma GLOBAL_ASM("asm/jp/nonmatchings/code/6D44F0/func_800B0978_jp.s")

void func_800B0AD0_jp(s32 bx, s32 bz, s32 days) {
    s32 max_x = mFI_GetBlockXMax();
    s32 max_z = mFI_GetBlockZMax();
    s32 z;
    s32 x;
    /* The current block may be deferred until the player leaves it. */
    for (z = 0; z < max_z; z++) {
        for (x = 0; x < max_x; x++) {
            if (x != bx || z != bz) {
                func_800B0978_jp(mFI_BkNumtoUtFGTop(x, z), days, x, z);
            }
        }
    }
    GROWTH.block_x = bx;
    GROWTH.block_z = bz;
    GROWTH.done = TRUE;
}

void func_800B0BAC_jp(void) {
    func_800B0AD0_jp(-1, -1, GROWTH.days);
}

void func_800B0BD8_jp(struct Game_Play* play) {
    Actor* player = (Actor*)get_player_actor_withoutCheck(play);
    s32 bx;
    s32 bz;
    if (player != NULL) {
        mFI_Wpos2BlockNum(&bx, &bz, player->world.pos);
        func_800B0AD0_jp(bx, bz, 1);
        func_800B0890_jp();
    }
}

void func_800B0C40_jp(struct Game_Play* play) {
    if (GROWTH.done == FALSE && common_data.time.nowSec >= 25200) {
        func_800B0BD8_jp(play);
        GROWTH.last_time = common_data.time.rtcTime;
    } else if (GROWTH.done != FALSE && common_data.time.nowSec < 25200) {
        GROWTH.done = FALSE;
    }
}

void func_800B0CD4_jp(void) {
    if (GROWTH.done == FALSE && common_data.time.nowSec >= 25200) {
        func_800B0890_jp();
        GROWTH.done = TRUE;
        GROWTH.last_time = common_data.time.rtcTime;
    } else if (GROWTH.done != FALSE && common_data.time.nowSec < 25200) {
        GROWTH.done = FALSE;
    }
}

void func_800B0D78_jp(struct Game_Play* play) {
    if (play->unk_1EE3 == 0) {
        if (common_data.unk_10001 == 0) {
            func_800B0C40_jp(play);
        } else {
            func_800B0CD4_jp();
        }
    }
}

void func_800B0DC4_jp(void) {
    if (common_data.unk_10001 == 0 && GROWTH.block_x != -1 && GROWTH.block_z != -1) {
        u16* items = mFI_BkNumtoUtFGTop(GROWTH.block_x, GROWTH.block_z);
        func_800B0978_jp(items, GROWTH.days, GROWTH.block_x, GROWTH.block_z);
        GROWTH.block_x = -1;
        GROWTH.block_z = -1;
        GROWTH.days = 0;
    }
}

#pragma GLOBAL_ASM("asm/jp/nonmatchings/code/6D44F0/func_800B0E48_jp.s")

void func_800B0EE8_jp(struct Game_Play* play) {
    if (play->unk_1EE3 == 0) {
        func_800B0D78_jp(play);
        func_800B0E48_jp(play);
    }
}

void func_800B0F1C_jp(void) {
    if (common_data.unk_10001 == 0) {
        if (GROWTH.days != 0) {
            func_800B0BAC_jp();
        }
        func_800B0850_jp();
    } else if (lbRTC_IsEqualTime(&GROWTH.last_time, &mTM_rtcTime_clear_code, 0x7F) == TRUE) {
        func_800B0850_jp();
    } else {
        func_800B0850_jp();
        GROWTH.days = func_800B08BC_jp();
    }
}
