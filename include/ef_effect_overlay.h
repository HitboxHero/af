#ifndef EF_EFFECT_OVERLAY_H
#define EF_EFFECT_OVERLAY_H

#include "overlays/actors/ovl_Effect_Control/ef_effect_control.h"
#include "overlays/gamestates/ovl_play/m_play.h"
#include "m_common_data.h"
#include "m_field_info.h"
#include "m_field_loaded_block.h"
#include "m_player_lib.h"
#include "m_event.h"
#include "sys_math.h"
#include "sys_math3d.h"
#include "libc64/qrand.h"

typedef struct EffectClipView {
    /* 0x00 */ Clip_unk_090_unk_00 spawn;
    /* 0x04 */ ClipEffectKillProc kill;
    /* 0x08 */ void (*vector_rotate_y_proc)(xyz_t*, f32);
    /* 0x0C */ s16 (*random_first_speed_proc)(xyz_t*, f32, f32, f32);
    /* 0x10 */ void (*set_continious_env_proc)(EffectInstance*, s16, s16);
    /* 0x14 */ f32 (*calc_adjust_proc)(s16, s16, s16, f32, f32);
    /* 0x18 */ void (*auto_matrix_xlu_proc)(struct Game*, xyz_t*, xyz_t*);
    /* 0x1C */ void (*auto_matrix_xlu_offset_proc)(struct Game*, xyz_t*, xyz_t*, xyz_t*);
    /* 0x20 */ u8 unk_20[8];
    /* 0x28 */ EffectInstance* (*make)(s16, xyz_t, xyz_t*, Game_Play*, void*, u16, s32, s16, s16);
    /* 0x2C */ u8 unk_2C[0xC];
    /* 0x38 */ s32 (*lookat)(xyz_t);
} EffectClipView;

#define EC ((EffectClipView*)common_data.clip.unk_090)

#endif
