#include "gfx.h"
#include "m_std_dma.h"
#include "m_rcp.h"
#include "sys_matrix.h"
#include "code_variables.h"
#include "unknown_structs.h"
#include "ac_gyoei.h"

/* Established GameCube role names, original native linker symbols. */
#define aGYO_searchCastFishNum func_80A5B364_jp
#define aGYO_searchRegistSpace func_80A5B474_jp
#define bite_check func_80A5BC80_jp
#define aGYO_ballcheck func_80A5B844_jp
#define aGYO_cull_check func_80A5BBAC_jp
#define aGYO_anime_frame func_80A5BE14_jp
#include "m_actor_dlftbls.h"
#include "m_object.h"
#include "overlays/gamestates/ovl_play/m_play.h"

void aGYO_actor_ct(Actor* thisx, Game_Play* game_play);
void aGYO_actor_dt(Actor* thisx, Game_Play* game_play);
void aGYO_actor_move(Actor* thisx, Game_Play* game_play);
void aGYO_actor_draw(Actor* thisx, Game_Play* game_play);

#include "m_common_data.h"
#include "m_malloc.h"
#include "m_lib.h"
#include "m_collision_bg.h"
extern Gyoei* D_80A5C540_jp;
extern u8 B_80A5CAF0_jp[], D_80A642F0_jp[];
extern u8 D_60061B0[];
extern void func_80A5B4B4_jp(void*,s32);
extern void func_80A5B3A8_jp(ObjectExchangeBank*),aGYO_cull_check(GyoeiCtrl*,Game_Play*);
void aGYO_actor_dt(Actor* thisx,Game_Play* play);
u8* func_80A5B15C_jp(u8* dst);
s32 aGYO_searchCastFishNum(void);
void func_80A5B440_jp(GyoeiCtrl* ctrl,Game_Play* play);
s32 aGYO_searchRegistSpace(void);
s32 func_80A5B7C8_jp(void* init);
f32 func_80A5B808_jp(f32 radius,s16 type);
void aGYO_ballcheck(xyz_t* pos,f32 radius,s16 type);
void func_80A5B920_jp(xyz_t* pos,s16 type);
void func_80A5BADC_jp(void);
void func_80A5BB08_jp(GyoeiCtrl* ctrl);
void func_80A5BB70_jp(GyoeiCtrl* ctrl);
s32 bite_check(void);
void aGYO_actor_move(Actor* thisx,Game_Play* play);

#include "m_skin_matrix.h"
#include "m_player_lib.h"
extern s32 D_80A5C954_jp[4], D_80A5C964_jp[8], D_80A5C984_jp[36];
void func_80A5B180_jp(u8*, s32, s32);
u8* func_80A5B0DC_jp(u8*);

#if 0
ActorProfile Gyoei_Profile = {
    /* */ ACTOR_GYOEI,
    /* */ ACTOR_PART_7,
    /* */ ACTOR_FLAG_10 | ACTOR_FLAG_20,
    /* */ 0x0000,
    /* */ GAMEPLAY_KEEP,
    /* */ sizeof(Gyoei),
    /* */ aGYO_actor_ct,
    /* */ aGYO_actor_dt,
    /* */ aGYO_actor_move,
    /* */ aGYO_actor_draw,
    /* */ NULL,
};
#endif

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/actors/ovl_Gyoei/ac_gyoei/aGYO_actor_ct.s")

void aGYO_actor_dt(Actor* thisx,Game_Play* play) {
    GyoeiCtrl* ctrl = ((Gyoei*)thisx)->ctrl;
    s32 i;
    for (i = 0; i < 2; i++, ctrl++) {
        if (ctrl->overlay != NULL) {
            ctrl->overlay = NULL;
        }
    }
    func_80A5BADC_jp();
}

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/actors/ovl_Gyoei/ac_gyoei/func_80A5B04C_jp.s")

extern u8 D_60066B8[], D_6000000[], D_1871000[];
const char RO_STR_80A5CAB0_jp[] = "../ac_gyoei_ctrl.c";

u8* func_80A5B0DC_jp(u8* dst) {
    uintptr_t start = (uintptr_t)D_60061B0;
    uintptr_t offset = start - (uintptr_t)D_6000000;
    size_t size = ((uintptr_t)D_60066B8 - start + 7) & ~0xF;

    RomOffset rom = (RomOffset)D_1871000 + offset + 8;
    DmaMgr_RequestSyncDebug(dst, rom, size, RO_STR_80A5CAB0_jp, 137);
    return (u8*)((uintptr_t)dst - offset - 8);
}

extern u8 D_6000000[];

u8* func_80A5B15C_jp(u8* dst) {
    uintptr_t offset = (uintptr_t)D_60061B0 - (uintptr_t)D_6000000;

    return (u8*)((uintptr_t)dst - offset - 8);
}

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/actors/ovl_Gyoei/ac_gyoei/func_80A5B180_jp.s")

void func_80A5B238_jp(ObjectExchangeBank* bank) {
    Gyoei* manager = D_80A5C540_jp;
    GyoeiCtrl* ctrl = manager->ctrl;
    u8* segment = bank->status[manager->keep_bank].segment;
    s32 i;

    for (i = 0; i < 4; i++) {
        manager->keep_segment[i] = segment;
        segment += 0xA00;
        manager->exist[i] = TRUE;

    }

    manager->segment[0] =
        func_80A5B0DC_jp(manager->keep_segment[0]);

    for (i = 0; i < 2; i++, ctrl++) {
        if (ctrl->exist == TRUE) {
            if (ctrl->draw_type == 0) {
                ctrl->segment = manager->segment[0];
            } else if (ctrl->draw_type == 1) {
                func_80A5B180_jp(manager->keep_segment[1],
                                 1, ctrl->fish_type);
                ctrl->segment = manager->segment[1];
                ctrl->draw_type = 1;
            }
        }
    }

    for (i = 2; i < 4; i++) {
        if (manager->segment_type[i] != -1) {
            func_80A5B180_jp(manager->keep_segment[i],
                             i, manager->segment_type[i]);
        }
    }
}

s32 aGYO_searchCastFishNum(void) {
    Gyoei* gyoei = D_80A5C540_jp;
    GyoeiCtrl* ctrl = gyoei->ctrl;
    s32 i;

    for (i = 0; i < 2; i++) {
        if (ctrl[i].fish_flags & 4) {
            return i;
        }
    }
    return -1;
}

void func_80A5B3A8_jp(ObjectExchangeBank* bank) {
    s32 idx = aGYO_searchCastFishNum();
    Gyoei* manager = D_80A5C540_jp;
    GyoeiCtrl* ctrl = &manager->ctrl[idx];
    func_80A5B180_jp(bank->status[manager->keep_bank].segment + 0xA00, 1, ctrl->fish_type);
    ctrl->segment = manager->segment[1];
    ctrl->draw_type = 1;
}

void func_80A5B440_jp(GyoeiCtrl* ctrl,Game_Play* play) {
    ctrl->exist = 0;
    ctrl->fish_flags = 0;
    ClObjPipe_dt(play, &ctrl->collider);
}

s32 aGYO_searchRegistSpace(void) {
    Gyoei* gyoei = D_80A5C540_jp;
    GyoeiCtrl* ctrl = gyoei->ctrl;
    s32 i;

    for (i = 0; i < 2; i++) {
        if (!ctrl[i].exist) {
            return i;
        }
    }
    return -1;
}

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/actors/ovl_Gyoei/ac_gyoei/func_80A5B4B4_jp.s")

s32 func_80A5B7C8_jp(void* init) {
    s32 idx = aGYO_searchRegistSpace();
    if (idx >= 0) {
        func_80A5B4B4_jp(init, idx);
        return 1;
    }
    return 0;
}

f32 func_80A5B808_jp(f32 radius,s16 type) {
    f32 distance;
    if (type == 0) {
        distance = 150.0f;
    } else {
        distance = 30.0f;
    }
    return distance;
}

void aGYO_ballcheck(xyz_t* pos, f32 radius, s16 type) {
    Gyoei* gyoei = D_80A5C540_jp;
    GyoeiCtrl* ctrl = gyoei->ctrl;
    s32 i;

    for (i = 0; i < 2; i++) {
        if (ctrl->exist == TRUE) {
            f32 dist;
            f32 escapeDist;

            ctrl->escape_flag = FALSE;
            dist = search_position_distance(&ctrl->actor.world.pos, pos);
            escapeDist = func_80A5B808_jp(radius, type);
            if (dist < escapeDist) {
                ctrl->escape_flag = TRUE;
            }
        }
        ctrl++;
    }
}

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/actors/ovl_Gyoei/ac_gyoei/func_80A5B920_jp.s")

typedef struct GyoeiClipNative {
    s32 (*make)(void*);
    void (*destroy)(ObjectExchangeBank*);
    void (*update)(GyoeiCtrl*, Game_Play*);
    void (*ballCheck)(xyz_t*, f32, s16);
    void (*hitCheck)(xyz_t*, s16);
} GyoeiClipNative;

extern void func_80A5B04C_jp(Gyoei*, Game_Play*);

s32 func_80A5BA40_jp(Gyoei* actor, Game_Play* play) {
    common_data.clip.unk_0A8 =
        zelda_malloc(sizeof(GyoeiClipNative));

    if (common_data.clip.unk_0A8 != NULL) {
        ((GyoeiClipNative*)common_data.clip.unk_0A8)->make =
            func_80A5B7C8_jp;
        ((GyoeiClipNative*)common_data.clip.unk_0A8)->destroy =
            func_80A5B238_jp;
        ((GyoeiClipNative*)common_data.clip.unk_0A8)->update =
            func_80A5B440_jp;
        ((GyoeiClipNative*)common_data.clip.unk_0A8)->ballCheck =
            aGYO_ballcheck;
        ((GyoeiClipNative*)common_data.clip.unk_0A8)->hitCheck =
            func_80A5B920_jp;

        func_80A5B04C_jp(actor, play);
        return TRUE;
    }

    return FALSE;
}

void func_80A5BADC_jp(void) {
    zelda_free(common_data.clip.unk_0A8);
    common_data.clip.unk_0A8=NULL;
}

void func_80A5BB08_jp(GyoeiCtrl* ctrl) {
    xyz_t_move(&ctrl->actor.prevPos,&ctrl->actor.world.pos);
    if (ctrl->timer <= 0) {
        ctrl->timer = 19;
    } else {
        ctrl->timer--;
    }
    chase_f(&ctrl->actor.speed,ctrl->target_speed,ctrl->acceleration);
    Actor_position_moveF(&ctrl->actor);
}

void func_80A5BB70_jp(GyoeiCtrl* ctrl) {
    mCoBG_BgCheckControll(NULL,&ctrl->actor,ctrl->radius,0.0f,0,0,1);
}

void aGYO_cull_check(GyoeiCtrl* ctrl, Game_Play* play) {
    Actor* actor = &ctrl->actor;

    Skin_Matrix_PrjMulVector(&play->viewProjectionMtxF,
                             &actor->world.pos,
                             &actor->projectedPos,
                             &actor->projectedW);

    if (!Actor_draw_actor_no_culling_check(actor)) {
        f32 dist;
        Actor* player = (Actor*)get_player_actor_withoutCheck(play);

        actor->flags &= ~0x40;
        dist = search_position_distance(&actor->world.pos,
                                        &player->world.pos);
        if (dist > 600.0f &&
            (actor->blockX != play->unk_00E4 ||
             actor->blockZ != play->unk_00E5)) {
            func_80A5B440_jp(ctrl, play);
        }
    } else {
        actor->flags |= 0x40;
    }
}

s32 bite_check(void) {
    Gyoei* gyoei = D_80A5C540_jp;
    GyoeiCtrl* ctrl = gyoei->ctrl;
    s16 i;

    for (i = 0; i < 2; i++) {
        if (ctrl->fish_flags & 2) {
            return TRUE;
        }
        ctrl++;
    }
    return FALSE;
}

void aGYO_actor_move(Actor* thisx,Game_Play* play) {
    GyoeiCtrl* ctrl = ((Gyoei*)thisx)->ctrl;
    s32 i;
    for (i = 0; i < 2; i++, ctrl++){
        if(ctrl->exist==1){
            ctrl->actor.flags &= ~0x1000000;
            if(ctrl->actor.flags&0x50){
                func_80A5BB08_jp(ctrl);
                func_80A5BB70_jp(ctrl);
                if(bite_check())ctrl->fish_flags|=1;
                else ctrl->fish_flags&=~1;
                if (ctrl->fish_flags & 8) {
                    ctrl->fish_flags &= ~8;
                    ctrl->fish_flags |= 4;
                    func_80A5B3A8_jp(&play->objectExchangeBank);
                }
                ctrl->actor.update(&ctrl->actor,play);
            }
            aGYO_cull_check(ctrl,play);
            if (ctrl->fish_flags & 0x20) {
                ctrl->fish_flags &= ~0x20;
                func_80A5B440_jp(ctrl, play);
            }
        }
    }
}

s32 aGYO_anime_frame(GyoeiCtrl* ctrl) {
    s32 frame = ctrl->animeFrame;
    s32 result;
    s32 type = D_80A5C984_jp[ctrl->fish_type];

    frame++;
    if (type == 1) {
        if (frame >= 4) {
            frame = 0;
            if (ctrl->fish_flags & 0x200) {
                ctrl->swork2--;
            }
        }
        result = D_80A5C954_jp[frame];
    } else if (type == 2) {
        if (frame >= 8) {
            frame = 0;
            if (ctrl->fish_flags & 0x200) {
                ctrl->swork2--;
            }
        }
        result = D_80A5C964_jp[frame];
    } else {
        frame = 0;
        result = 0;
    }

    ctrl->animeFrame = frame;
    return result;
}

#include "m_actor_shadow.h"
#include "libc64/qrand.h"
#include "libc/stddef.h"
typedef char GyoeiCtrlSizeCheck[(sizeof(GyoeiCtrl) == 0x248) ? 1 : -1];
typedef char GyoeiCtrlCounterCheck[(offsetof(GyoeiCtrl, move_counter) == 0x232) ? 1 : -1];
extern Gfx** D_80A5C82C_jp[];
extern f32 D_FLT_80A5CA14_jp[];
extern xyz_t D_80A5CAA4_jp;

/* GameCube aGYO_actor_draw_fish; original N64 counter and timing. */
void func_80A5BED4_jp(GraphicsContext* graph, GyoeiCtrl* ctrl, Game* game) {
    Game_Play* play = (Game_Play*)game;
    s32 frame;
    s32 cnt;

    Matrix_translate(ctrl->actor.world.pos.x,
                     ctrl->actor.world.pos.y - D_FLT_80A5CA14_jp[ctrl->fish_type],
                     ctrl->actor.world.pos.z, 0);
    Matrix_mult(&play->billboardMtxF, 1);
    if (ctrl->fish_type < 32 && (ctrl->fish_flags & 0x200)) {
        if (ctrl->pattern_subcounter == 0) {
            cnt = 0;
        } else {
            cnt = --ctrl->pattern_subcounter;
        }
        if (cnt != 0) {
            if (D_80A5C984_jp[ctrl->fish_type] == 1) {
                ctrl->move_counter += 0xE38;
            } else {
                ctrl->move_counter += 0xAAA;
            }
        } else {
            if (ctrl->pattern_counter == 0) {
                cnt = 0;
            } else {
                cnt = --ctrl->pattern_counter;
            }
            if (cnt == 0) {
                ctrl->pattern_counter = (s16)(fqrand() * 15.0f);
                if (D_80A5C984_jp[ctrl->fish_type] == 1) {
                    ctrl->pattern_subcounter = 9;
                } else {
                    ctrl->pattern_subcounter = 12;
                }
                if (fqrand() * 2.0f < 1.0f) {
                    ctrl->move_counter = 0;
                } else {
                    ctrl->move_counter = -0x8000;
                }
            }
        }
        ctrl->move_angle = (s16)(sin_s(ctrl->move_counter) * 13.0f * 182.0444489f);
        Matrix_RotateY(ctrl->move_angle, 1);
    }
    Matrix_scale(ctrl->actor.scale.x, ctrl->actor.scale.y, ctrl->actor.scale.z, 1);

    SegmentBaseAddress[6] = (uintptr_t)ctrl->segment - K0BASE;
    gSPSegment(graph->polyOpa.p++, 6, ctrl->segment);
    gSPMatrix(graph->polyOpa.p++, _Matrix_to_Mtx_new(graph),
              G_MTX_NOPUSH | G_MTX_LOAD | G_MTX_MODELVIEW);

    if ((ctrl->fish_flags & 0x200) && ctrl->swork2 <= 0) {
        if (ctrl->targetYaw == 0) {
            cnt = 0;
        } else {
            cnt = --ctrl->targetYaw;
        }
        if (cnt == 0) {
            ctrl->swork2 = (s16)(fqrand() * 3.0f) + 1;
            ctrl->targetYaw = (s16)(fqrand2() * 10.0f) + 15;
        }
        frame = 0;
    } else {
        frame = aGYO_anime_frame(ctrl);
    }
    gSPDisplayList(graph->polyOpa.p++, D_80A5C82C_jp[ctrl->fish_type][frame]);
    mAc_UnagiActorShadow(&ctrl->actor, play, D_80A5CAA4_jp);
}

/* Native fish shadow renderer; original N64 behavior. */
extern void* D_80A5C908_jp[];
extern u8 D_80A5C918_jp[][2];
extern u8 D_80A5C940_jp[];
extern Gfx D_60061F8[];

void func_80A5C234_jp(GraphicsContext* graph,
                      GyoeiCtrl* ctrl, Game* game) {
    s32 tex0;
    s32 tex1;
    s16 angleX = ctrl->actor.shape.rot.x;
    s16 angleY = ctrl->actor.shape.rot.y + 0x8000;

    tex0 = D_80A5C918_jp[ctrl->timer][0];
    tex1 = D_80A5C918_jp[ctrl->timer][1];

    if (ctrl->fish_flags & 0x100) {
        s32 alpha = (ctrl->countdown - 10) * 6;

        if (alpha <= 0) {
            alpha = 0;
        }

        *(s32*)&ctrl->unk_240[0] = alpha;
    }

    Matrix_translate(ctrl->actor.world.pos.x,
                     ctrl->actor.world.pos.y,
                     ctrl->actor.world.pos.z, 0);

    Matrix_RotateX(angleX, 1);
    Matrix_RotateY(angleY, 1);

    Matrix_scale(ctrl->actor.scale.x * 0.4f,
                 ctrl->actor.scale.y,
                 ctrl->actor.scale.z, 1);

    SegmentBaseAddress[6] = (uintptr_t)ctrl->segment - K0BASE;

    OPEN_DISPS(graph);

    gSPSegment(POLY_XLU_DISP++, 6, ctrl->segment);

    gSPMatrix(POLY_XLU_DISP++, _Matrix_to_Mtx_new(graph),
              G_MTX_NOPUSH | G_MTX_LOAD | G_MTX_MODELVIEW);

    gSPSegment(POLY_XLU_DISP++, 8,
               Lib_SegmentedToVirtual(D_80A5C908_jp[tex0]));

    gSPSegment(POLY_XLU_DISP++, 9,
               Lib_SegmentedToVirtual(D_80A5C908_jp[tex1]));

    gDPSetPrimColor(POLY_XLU_DISP++, 0,
                    D_80A5C940_jp[ctrl->timer],
                    0, 0, 0, *(s32*)&ctrl->unk_240[0]);

    gSPDisplayList(POLY_XLU_DISP++, D_60061F8);

    CLOSE_DISPS(graph);
}

extern void func_80A5BED4_jp(GraphicsContext*, GyoeiCtrl*, Game*);

void aGYO_actor_draw(Actor* thisx, Game_Play* play) {
    Gyoei* gyoei = (Gyoei*)thisx;
    GyoeiCtrl* ctrl = gyoei->ctrl;
    GraphicsContext* gfxCtx = play->state.gfxCtx;
    s32 i;

    Matrix_push();
    _texture_z_light_fog_prim(gfxCtx);
    _texture_z_light_fog_prim_xlu(gfxCtx);
    for (i = 0; i < 2; i++) {
        if (ctrl->exist == TRUE && ctrl->actor.isDrawn &&
            (ctrl->actor.flags & 0x60) == 0x60) {
            if (ctrl->draw_type == 1) {
                func_80A5BED4_jp(gfxCtx, ctrl, &play->state);
            } else {
                func_80A5C234_jp(gfxCtx, ctrl, &play->state);
            }
        }
        ctrl++;
    }
    Matrix_pull();
}
