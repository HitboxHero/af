#include "ac_t_utiwa.h"
#include "m_lib.h"
#include "libc/stddef.h"
#include "m_actor_dlftbls.h"
#include "m_object.h"

extern void (*D_80A1FD2C_jp[])(Actor*);
extern f32 D_FLT_80A1FD40_jp[];
#include "overlays/gamestates/ovl_play/m_play.h"

#ifndef CC_CHECK
typedef char T_Utiwa_actionProc_offset_check[(offsetof(T_Utiwa, actionProc) == 0x1C8) ? 1 : -1];
typedef char T_Utiwa_action_offset_check[(offsetof(T_Utiwa, action) == 0x1CC) ? 1 : -1];
#endif


void aTUT_actor_ct(Actor* thisx, Game_Play* game_play);
void aTUT_actor_move(Actor* thisx, Game_Play* game_play);
void aTUT_actor_draw(Actor* thisx, Game_Play* game_play);

#if 0
ActorProfile T_Utiwa_Profile = {
    /* */ ACTOR_T_UTIWA,
    /* */ ACTOR_PART_4,
    /* */ ACTOR_FLAG_10 | ACTOR_FLAG_20,
    /* */ 0x0000,
    /* */ OBJECT_53,
    /* */ sizeof(T_Utiwa),
    /* */ aTUT_actor_ct,
    /* */ (void*)none_proc1,
    /* */ aTUT_actor_move,
    /* */ aTUT_actor_draw,
    /* */ NULL,
};
#endif

void aTUT_actor_ct(Actor* thisx, UNUSED Game_Play* game_play) {
    extern void func_80A1FB8C_jp(Actor* thisx, s32 action);

    func_80A1FB8C_jp(thisx, 0);
}

void func_80A1FAC4_jp(Actor* thisx, s32 index) {
    extern f32 D_80A1FD24_jp[];
    xyz_t* scale = &thisx->scale;
    f32 value = scale->x;

    chase_f(&value, D_80A1FD24_jp[index], 0.1f);
    scale->x = value;
    scale->y = value;
    scale->z = value;
}

void func_80A1FB2C_jp(Actor* thisx) {
    func_80A1FAC4_jp(thisx, 0);
}

void func_80A1FB4C_jp(Actor* thisx) {
    func_80A1FAC4_jp(thisx, 1);
}

void func_80A1FB6C_jp(Actor* thisx) {
    Actor_delete(thisx);
}

void func_80A1FB8C_jp(Actor* thisx, s32 action) {
    T_Utiwa* fan = (T_Utiwa*)thisx;
    f32 scale;
    fan->actionProc = D_80A1FD2C_jp[action];
    fan->action = action;
    scale = D_FLT_80A1FD40_jp[action];
    thisx->scale.x = scale;
    thisx->scale.y = scale;
    thisx->scale.z = scale;
}

void aTUT_actor_move(Actor* thisx, Game_Play* game_play UNUSED) {
    T_Utiwa* fan = (T_Utiwa*)thisx;
    if (fan->tool.unk1BC != fan->action) {
        func_80A1FB8C_jp(thisx, fan->tool.unk1BC);
    }
    fan->actionProc(thisx);
}

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/actors/ovl_T_Utiwa/ac_t_utiwa/aTUT_actor_draw.s")
