#include "m_field_make.h"
#include "m_collision_bg.h"
#include "ac_birth_control.h"
#include "m_lib.h"
#include "m_actor_dlftbls.h"
#include "m_object.h"
#include "overlays/gamestates/ovl_play/m_play.h"

void aBC_actor_move(Actor* thisx, Game_Play* game_play);

#if 0
ActorProfile Birth_Control_Profile = {
    /* */ ACTOR_BIRTH_CONTROL,
    /* */ ACTOR_PART_0,
    /* */ ACTOR_FLAG_10 | ACTOR_FLAG_20,
    /* */ 0x0000,
    /* */ GAMEPLAY_KEEP,
    /* */ sizeof(Birth_Control),
    /* */ (void*)none_proc1,
    /* */ (void*)none_proc1,
    /* */ aBC_actor_move,
    /* */ (void*)none_proc1,
    /* */ NULL,
};
#endif

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/actors/ovl_Birth_Control/ac_birth_control/func_80935DF0_jp.s")

/* GameCube aBC_setupOtherActor; native foreground restoration. */
s32 func_80935E98_jp(Game_Play* play, u16 actorId, s16 profile, f32 x, f32 z, u16 clearItem) {
    ActorInfo* actorInfo = &play->actorInfo;
    Actor* actor;
    xyz_t pos;
    s32 result = FALSE;

    pos.x = x;
    pos.z = z;
    pos.y = mCoBG_GetBgY_OnlyCenter_FromWpos2(pos, 0.0f);
    actor = Actor_info_make_actor(
        actorInfo, play, profile,
        pos.x, pos.y, pos.z, 0, 0, 0,
        play->unk_00E4, play->unk_00E5, -1,
        actorId, actorId, -1, -1);
    if (actor != NULL) {
        actor->unk_003 = TRUE;
        mFI_SetFG_common(clearItem, pos, FALSE);
    } else {
        result = TRUE;
    }
    return result;
}

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/actors/ovl_Birth_Control/ac_birth_control/func_80935FA8_jp.s")

/* GameCube aBC_setupCommonMvActor; native N64 parameters retained. */
s32 func_809361BC_jp(Game_Play* play,
                     FieldMakeMoveActor* entry,
                     s32 index, s16 profile,
                     f32 x, f32 z) {
    ActorInfo* actorInfo = &play->actorInfo;
    xyz_t pos;
    s32 result = FALSE;

    pos.x = x;
    pos.z = z;
    /* The native center-height query reads only X and Z. */
    pos.y = mCoBG_GetBgY_OnlyCenter_FromWpos(pos, 0.0f);

    if (Actor_info_make_actor(
            actorInfo, play, profile,
            pos.x, pos.y, pos.z,
            0, 0, 0,
            play->unk_00E4, play->unk_00E5,
            index, entry->nameId, entry->arg,
            entry->npcId, -1) != NULL) {
        result = TRUE;
    }

    return result;
}

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/actors/ovl_Birth_Control/ac_birth_control/func_8093629C_jp.s")

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/actors/ovl_Birth_Control/ac_birth_control/aBC_actor_move.s")
