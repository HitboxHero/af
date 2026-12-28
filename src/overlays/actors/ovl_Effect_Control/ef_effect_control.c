#include "ef_effect_control.h"
#include "m_actor_dlftbls.h"
#include "m_object.h"
#include "m_malloc.h"
#include "overlays/gamestates/ovl_play/m_play.h"

#include "m_common_data.h"
#include "m_field_info.h"
#include "sys_math.h"
#include "sys_math3d.h"
#include "683030.h"

#include "gfx.h"
#include "code_variables.h"
#include "m_player_lib.h"
void eEC_actor_ct(Actor* thisx, Game_Play* game_play);
void eEC_actor_dt(Actor* thisx, Game_Play* game_play);
void eEC_actor_move(Actor* thisx, Game_Play* game_play);
void eEC_actor_draw(Actor* thisx, Game_Play* game_play);

// The original N64 controller has 80 0x58-byte effect records.
typedef struct EffectInstance {
    s16 timer;
    s16 name;
    s16 prog_idx;
    s16 arg0;
    s16 arg1;
    s16 unk_0A;
    u16 item_name;
    u8 prio;
    u8 state;
    xyz_t position;
    xyz_t velocity;
    xyz_t acceleration;
    xyz_t scale;
    xyz_t offset;
    s16 specific[6];
} EffectInstance; // size = 0x58

typedef struct EffectMorphData {
    u8 start_frame;
    u8 end_frame;
    u8 morph_flag;
    f32 start_val;
    f32 end_val;
} EffectMorphData;

typedef struct EffectLightData {
    s16 ctr;
    Color_RGBA8 start_color;
    Color_RGBA8 target_color;
    s16 max_frame;
    s16 n_frames;
    s32 light_state;
    s32 shadow_flag;
} EffectLightData;

typedef void (*EffectInitProc)(xyz_t, s32, s16, Game_Play*,
                               u16, s16, s16);
typedef void (*EffectMoveProc)(EffectInstance*, Game_Play*);

typedef struct EffectProgramInfo {
    void* buffer;
    s16 name;
    s16 unk_06;
    EffectInitProc init_proc;
    void (*ct_proc)(void);
    EffectMoveProc move_proc;
    void (*draw_proc)(void);
    s16 end_frame;
    s16 child;
    f32 max_dist;
} EffectProgramInfo; // size = 0x20

typedef struct EffectTextureInfo {
    void* buffer;
    u32 segment;
    s16 name;
    s16 pending;
} EffectTextureInfo; // size = 0xC

typedef struct EffectWork {
    /* 0x0000 */ EffectTextureInfo textures[6];
    /* 0x0048 */ s32 texture_count;
    /* 0x004C */ EffectProgramInfo programs[12];
    /* 0x01CC */ s32 program_count;
    /* 0x01D0 */ s32 active_effect_num;
    /* 0x01D4 */ EffectInstance effects[80];
    /* 0x1D54 */ u8 active_flags[80];
    /* 0x1DA4 */ Lights light_info;
    /* 0x1DB4 */ LightNode* light_list;
} EffectWork; // size = 0x1DB8

extern EffectWork B_80A1A8E8_jp;
extern EffectLightData B_80A1A8D0_jp;
extern const EffectLightData RO_80A1A880_jp;
extern Lights B_80A1C68C_jp;
extern LightNode* B_80A1C69C_jp;
extern s32 B_80A1AAB8_jp;
extern u8 B_80A1C63C_jp[80];
extern xyz_t D_80A1A824_jp, D_80A1A854_jp;

void func_80A189F0_jp(void);




typedef struct EffectTextureRange {
    u32 start;
    u32 end;
} EffectTextureRange;

extern EffectTextureRange D_80A1A43C_jp[];
extern u8 D_80A1A7B4_jp[];


extern s32 B_80A1A930_jp;
extern EffectInstance B_80A1AABC_jp[80];

void func_80A18A8C_jp(s16 name);
s32 func_80A18D50_jp(EffectInstance*, Game_Play*, s16);
u32 func_80A1902C_jp(s16 name);
void* func_80A1906C_jp(s16 name);

s32 func_80A1802C_jp(s32);
void func_80A17EAC_jp(s16);
#if 0
ActorProfile Effect_Control_Profile = {
    /* */ ACTOR_EFFECT_CONTROL,
    /* */ ACTOR_PART_7,
    /* */ ACTOR_FLAG_10 | ACTOR_FLAG_20 | ACTOR_FLAG_20000000,
    /* */ 0x0000,
    /* */ GAMEPLAY_KEEP,
    /* */ sizeof(Effect_Control),
    /* */ eEC_actor_ct,
    /* */ eEC_actor_dt,
    /* */ eEC_actor_move,
    /* */ eEC_actor_draw,
    /* */ NULL,
};
#endif

void func_80A17190_jp(u8* dest, s32 count, u8 val) {
    s32 i;
    for (i = 0; i < count; i++) {
        *dest++ = val;
    }
}

void func_80A171E4_jp(xyz_t* vec, f32 angle) {
    xyz_t src = *vec;
    f32 cos = cosf_table(angle);
    f32 sin = sinf_table(angle);
    vec->x = src.x * cos + src.z * sin;
    vec->z = -src.x * sin + src.z * cos;
}

s16 func_80A17278_jp(xyz_t* speed, f32 y, f32 max_z, f32 max_x) {
    xyz_t vec = D_80A1A824_jp;
    f32 angle = 0.0f;
    vec.y = y;
    if (max_z != 0.0f) {
        f32 rnd_z = RANDOM_F(max_z) - max_z * 0.5f;
        angle = rnd_z;
        sMath_RotateZ(&vec, 0.01745329238f * rnd_z);
    }
    if (max_x != 0.0f) {
        f32 rnd_x = RANDOM_F(max_x) - max_x * 0.5f;
        sMath_RotateX(&vec, 0.01745329238f * rnd_x);
    }
    if (speed != NULL) {
        *speed = vec;
    }
    return (s16)(s32)(0.01745329238f * angle * 10430.37793f);
}

void func_80A173C4_jp(EffectInstance* effect, s16 unused, s16 timer) {
    if (effect->state == 0) {
        if (effect->timer <= 1) {
            effect->state = 1;
            effect->timer = timer;
        }
    } else if (effect->state == 1) {
        if (effect->timer <= 1) {
            effect->state = 1;
            effect->timer = timer;
        }
    }
}

f32 func_80A17430_jp(s16 now, s16 start, s16 end, f32 start_val, f32 end_val) {
    if (start == end) {
        return start_val;
    }
    if (now <= start) {
        return start_val;
    }
    if (now >= end) {
        return end_val;
    }
    return (f32)(now - start) * ((end_val - start_val) / (f32)(end - start)) + start_val;
}

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/actors/ovl_Effect_Control/ef_effect_control/func_80A174BC_jp.s")

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/actors/ovl_Effect_Control/ef_effect_control/func_80A175C4_jp.s")

void func_80A17710_jp(u8* result, EffectMorphData* morph, s16 timer) {
    s32 i;
    for (i = 0; i < 9; i++) {
        if (morph[i].morph_flag) {
            result[i] = (s32)func_80A17430_jp(timer, morph[i].start_frame, morph[i].end_frame, morph[i].start_val, morph[i].end_val);
        } else {
            result[i] = (s32)morph[i].start_val;
        }
    }
}

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/actors/ovl_Effect_Control/ef_effect_control/func_80A177C8_jp.s")

s32 func_80A1786C_jp(Color_RGBA8* color, s32* shadow_flag) {
    color->r = B_80A1A8E8_jp.light_info.lights.diffuse.color[0];
    color->g = B_80A1A8E8_jp.light_info.lights.diffuse.color[1];
    color->b = B_80A1A8E8_jp.light_info.lights.diffuse.color[2];
    color->a = 0;
    *shadow_flag = B_80A1A8D0_jp.shadow_flag;
    return B_80A1A8D0_jp.light_state;
}

void func_80A178AC_jp(void) {
    B_80A1A8D0_jp = RO_80A1A880_jp;
    B_80A1A8D0_jp.n_frames = 10;
}

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/actors/ovl_Effect_Control/ef_effect_control/func_80A178FC_jp.s")

void func_80A17C14_jp(Color_RGBA8 color, s16 max_frame, s16 n_frames, s32 shadow_flag) {
    B_80A1A8D0_jp.start_color.r = B_80A1A8E8_jp.light_info.lights.diffuse.color[0];
    B_80A1A8D0_jp.start_color.g = B_80A1A8E8_jp.light_info.lights.diffuse.color[1];
    B_80A1A8D0_jp.start_color.b = B_80A1A8E8_jp.light_info.lights.diffuse.color[2];
    B_80A1A8D0_jp.ctr = 0;
    B_80A1A8D0_jp.target_color = color;
    B_80A1A8D0_jp.max_frame = max_frame;
    B_80A1A8D0_jp.n_frames = n_frames;
    B_80A1A8D0_jp.shadow_flag = shadow_flag;
}

/* Corresponding GameCube source name, original N64 linker symbol retained. */
#define eEL_DecideLightPower func_80A17C84_jp
void eEL_DecideLightPower(Color_RGBA8* result,
                      Color_RGBA8 base,
                      xyz_t pos,
                      Game* game,
                      f32 maxPower,
                      f32 minPower,
                      f32 maxDist) {
    Game_Play* play = (Game_Play*)game;
    Actor* player = (Actor*)get_player_actor_withoutCheck(play);

    if (player != NULL) {
        xyz_t playerPos = player->world.pos;
        f32 dist = search_position_distance(&pos, &playerPos);
        f32 power;

        if (dist > maxDist) {
            power = minPower;
        } else {
            power = (maxPower - minPower) *
                    (1.0f - dist / maxDist);
            power += minPower;
        }

        result->r = (s32)(base.r * power);
        result->g = (s32)(base.g * power);
        result->b = (s32)(base.b * power);
        result->a = 255;
    } else {
        *result = base;
    }
}

s32 func_80A17DF0_jp(xyz_t pos) {
    xyz_t* lookat = Camera2_getCenterPos_p();
    s32 bx, bz, look_bx, look_bz;
    if (mFI_Wpos2BlockNum(&bx, &bz, pos) && mFI_Wpos2BlockNum(&look_bx, &look_bz, *lookat)) {
        if (bx == look_bx && bz == look_bz) {
            return true;
        }
    }
    return false;
}

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/actors/ovl_Effect_Control/ef_effect_control/func_80A17EAC_jp.s")

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/actors/ovl_Effect_Control/ef_effect_control/func_80A1802C_jp.s")

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/actors/ovl_Effect_Control/ef_effect_control/func_80A18170_jp.s")

/* eEC_Name2EffectMake: native clip creation entry, with native resource loading. */
void func_80A181B8_jp(s32 name, xyz_t pos, s32 prio,
                      s16 angle, Game_Play* play, u16 item_name,
                      s16 arg0, s16 arg1) {
    s32 idx;

    if (name >= 0 && name < 0x6F) {
        if (D_80A1A7B4_jp[name] == 0) {
            idx = func_80A1802C_jp(name);

            if (idx != -1) {
                B_80A1A8E8_jp.programs[idx].init_proc(
                    pos, prio, angle, play, item_name, arg0, arg1);
            }
        } else if (D_80A1A7B4_jp[name] == 1) {
            s32 i;
            u8* active_flags = B_80A1C63C_jp;
            EffectInstance* effect = B_80A1AABC_jp;

            for (i = 0; i < 80; i++, active_flags++, effect++) {
                if (*active_flags && effect->name == name &&
                    effect->item_name == item_name) {
                    return;
                }
            }

            idx = func_80A1802C_jp(name);

            if (idx != -1) {
                B_80A1A8E8_jp.programs[idx].init_proc(
                    pos, prio, angle, play, item_name, arg0, arg1);
            }
        }
    }
}

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/actors/ovl_Effect_Control/ef_effect_control/func_80A18344_jp.s")

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/actors/ovl_Effect_Control/ef_effect_control/func_80A18490_jp.s")

void func_80A18594_jp(void) {
    EffectWork* work = &B_80A1A8E8_jp;
    s32 i;
    for (i = 0; i < 6; i++) {
        work->textures[i].buffer = NULL;
        work->textures[i].name = -1;
        work->textures[i].segment = 0;
        work->textures[i].pending = 0;
    }
    for (i = 0; i < 12; i++) {
        work->programs[i].buffer = NULL;
        work->programs[i].name = -1;
        work->programs[i].init_proc = NULL;
        work->programs[i].ct_proc = NULL;
        work->programs[i].move_proc = NULL;
        work->programs[i].draw_proc = NULL;
        work->programs[i].end_frame = -1;
        work->programs[i].child = 255;
        work->programs[i].max_dist = 800.0f;
    }
    func_80A17190_jp(B_80A1C63C_jp, 80, 0);
    B_80A1AAB8_jp = 0;
}

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/actors/ovl_Effect_Control/ef_effect_control/func_80A186AC_jp.s")

void func_80A18794_jp(void) {
    EffectWork* work = &B_80A1A8E8_jp;
    s32 count = 0;
    s32 i;
    for (i = 0; i < 12; i++) {
        work->programs[i].buffer = zelda_malloc(0xC00);
        if (work->programs[i].buffer == NULL) {
            break;
        }
        count++;
    }
    work->program_count = count;
}

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/actors/ovl_Effect_Control/ef_effect_control/func_80A187F8_jp.s")

void func_80A188E4_jp(Game_Play* play) {
    Light_diffuse_ct(&B_80A1C68C_jp, 0, 127, 0, 0, 0, 0);
    B_80A1C69C_jp = Global_light_list_new(play, &play->glight, &B_80A1C68C_jp);
}

void func_80A18940_jp(Game_Play* play) {
    Global_light_list_delete(&play->glight, B_80A1C69C_jp);
}

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/actors/ovl_Effect_Control/ef_effect_control/eEC_actor_ct.s")

/* Release every allocated native effect program buffer. */
void func_80A189F0_jp(void) {
    EffectWork* work = &B_80A1A8E8_jp;
    s32 i;
    for (i = 0; i < B_80A1A8E8_jp.program_count; i++) {
        zelda_free(work->programs[i].buffer);
    }
}

void eEC_actor_dt(Actor* thisx, Game_Play* play) {
    common_data.clip.unk_090 = NULL;
    func_80A189F0_jp();
    func_80A18940_jp(play);
}

void func_80A18A8C_jp(s16 name) {
    s32 count = B_80A1A930_jp;
    s32 i;
    u8* active_flags = B_80A1C63C_jp;
    EffectInstance* effects = B_80A1AABC_jp;

    for (i = 0; i < 80; i++) {
        if (active_flags[i] &&
            D_80A1A43C_jp[effects[i].name].start ==
                D_80A1A43C_jp[name].start) {
            return;
        }
    }

    for (i = 0; i < count; i++) {
        if (B_80A1A8E8_jp.textures[i].segment ==
            D_80A1A43C_jp[name].start) {
            B_80A1A8E8_jp.textures[i].name = -1;
            B_80A1A8E8_jp.textures[i].pending = 0;
            B_80A1A8E8_jp.textures[i].segment = 0;
            return;
        }
    }
}

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/actors/ovl_Effect_Control/ef_effect_control/eEC_actor_draw.s")

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/actors/ovl_Effect_Control/ef_effect_control/func_80A18D50_jp.s")

/* eEC_AllEffectMove: update native effects and release expired resources. */
void func_80A18E68_jp(Actor* thisx, Game_Play* play) {
    s32 i;
    u8* active_flags = B_80A1C63C_jp;
    EffectInstance* effect = B_80A1AABC_jp;

    for (i = 0; i < 80; i++, active_flags++, effect++) {
        if (*active_flags) {
            void* buffer = func_80A1906C_jp(effect->name);
            u32 offset = func_80A1902C_jp(effect->name);
            s16 idx = effect->prog_idx;

            if (buffer != NULL) {
                uintptr_t base = (uintptr_t)buffer - offset;

                SegmentBaseAddress[6] = base + 0x80000000;
                {
                    GraphicsContext* gfxCtx = play->state.gfxCtx;
                    gSPSegment(gfxCtx->polyXlu.p++, 6, base);
                }
            }

            if (idx != -1) {
                B_80A1A8E8_jp.programs[idx].move_proc(effect, play);
            }

            effect->timer--;

            if (effect->timer <= 0 ||
                func_80A18D50_jp(effect, play, idx) == 1) {
                *active_flags = 0;
                effect->timer = 0;
                effect->unk_0A = 0;
                func_80A18A8C_jp(effect->name);
                func_80A17EAC_jp(effect->name);
            }
        }
    }
}



extern void func_80A19254_jp(void);
extern void func_80A178FC_jp(Game_Play*);

void eEC_actor_move(Actor* thisx, Game_Play* game_play) {
    Game_Play* play = game_play;
    Actor* player = (Actor*)get_player_actor_withoutCheck(play);

    func_80A19254_jp();
    func_80A178FC_jp(play);
    func_80A18E68_jp(thisx, play);
    thisx->world.pos = player->world.pos;
}


#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/actors/ovl_Effect_Control/ef_effect_control/func_80A1902C_jp.s")

void* func_80A1906C_jp(s16 name) {
    s32 count = B_80A1A930_jp;
    s32 i;

    for (i = 0; i < count; i++) {
        if (B_80A1A8E8_jp.textures[i].segment ==
            D_80A1A43C_jp[name].start) {
            return B_80A1A8E8_jp.textures[i].buffer;
        }
    }

    return NULL;
}

void func_80A19170_jp(RomOffset* addr, size_t* size, s16 name) {
    extern u8 D_1410000[];
    u32 start = D_80A1A43C_jp[name].start;
    u32 end = D_80A1A43C_jp[name].end;
    *addr = (u32)D_1410000 + func_80A1902C_jp(name);
    *size = end - start - 8;
}

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/actors/ovl_Effect_Control/ef_effect_control/RO_80A1A880_jp.s")

void func_80A191F0_jp(void* dst, RomOffset vrom, size_t size, s16 name, s32 index) {
    EffectTextureInfo* texture;
    DmaMgr_RequestSyncDebug(dst, vrom, size, "../ef_effect_control.c", 1200);
    texture = &B_80A1A8E8_jp.textures[index];
    texture->name = name;
    texture->segment = D_80A1A43C_jp[name].start;
}

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/actors/ovl_Effect_Control/ef_effect_control/func_80A19254_jp.s")

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/actors/ovl_Effect_Control/ef_effect_control/func_80A19304_jp.s")

s32 func_80A1950C_jp(s32 prio) {
    s32 now_idx = B_80A1AAB8_jp;
    u8* active_flags = B_80A1C63C_jp;
    s32 i;
    for (i = now_idx; i < 80; i++) {
        if (active_flags[i] == 0) {
            return i;
        }
    }
    for (i = 0; i < now_idx - 1; i++) {
        if (active_flags[i] == 0) {
            return i;
        }
    }
    for (i = now_idx; i < 80; i++) {
        if (active_flags[i] < prio) {
            return i;
        }
    }
    for (i = 0; i < now_idx - 1; i++) {
        if (active_flags[i] != 2) {
            return i;
        }
    }
    return -1;
}

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/actors/ovl_Effect_Control/ef_effect_control/func_80A19770_jp.s")

void func_80A198D4_jp(EffectInstance* effect, xyz_t* ofs) {
    if (ofs != NULL) {
        effect->offset = D_80A1A854_jp;
        effect->offset = *ofs;
    } else {
        effect->offset = D_80A1A854_jp;
    }
}

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/actors/ovl_Effect_Control/ef_effect_control/func_80A19940_jp.s")

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/actors/ovl_Effect_Control/ef_effect_control/func_80A19ADC_jp.s")
