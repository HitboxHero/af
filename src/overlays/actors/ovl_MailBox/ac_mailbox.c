#define aMBX_actor_draw func_8096D314_jp
#include "ac_mailbox.h"
#include "gfx.h"
#include "m_rcp.h"
#include "evw_anime.h"

#define aMBX_wait func_8096CDE8_jp
#define aMBX_setup_flag_anime func_8096C970_jp
#define aMBX_pl_wait func_8096CE9C_jp
#include "m_lib.h"
#include "m_actor_dlftbls.h"
#include "m_object.h"
#include "overlays/gamestates/ovl_play/m_play.h"

void aMBX_actor_ct(Actor* thisx, Game_Play* game_play);
void aMBX_actor_dt(Actor* thisx, Game_Play* game_play);
void aMBX_actor_init(Actor* thisx, Game_Play* game_play);

#include "m_common_data.h"
#include "m_mail.h"
#include "audio.h"
#include "m_field_info.h"
#include "m_player_lib.h"

enum {
    MAILBOX_FLAG_RAISING = 4,
    MAILBOX_FLAG_RAISED,
    MAILBOX_FLAG_LOWERING,
    MAILBOX_FLAG_UNINITIALIZED
};

enum {
    MAILBOX_ACTION_WAIT,
    MAILBOX_ACTION_PLAYER_WAIT,
    MAILBOX_ACTION_DELIVERY,
    MAILBOX_ACTION_PLAYER_OPEN,
    MAILBOX_ACTION_PLAYER_CLOSE
};

enum {
    MAILBOX_REQUEST_NONE,
    MAILBOX_REQUEST_DELIVERY,
    MAILBOX_REQUEST_OPEN
};

typedef struct MailboxAnimation {
    BaseAnimationR* animation;
    f32 start, end;
} MailboxAnimation;

extern MailboxAnimation D_8096D4C4_jp[];
extern s32 D_8096D518_jp[];
extern s8 D_8096D53C_jp[];
extern MailBoxActionFunc D_8096D550_jp[];
extern void func_8096CA0C_jp(MailBox*, Game_Play*);
extern void func_8096CCD4_jp(Actor*, Game_Play*);
extern void func_8096D314_jp(Actor*, Game_Play*);
void aMBX_actor_dt(Actor* thisx, Game_Play* play);
void func_8096C8FC_jp(Actor* thisx, Game_Play* play);
void aMBX_setup_flag_anime(MailBox* box, s32 anim);
void func_8096CB84_jp(MailBox* box);
void func_8096CC30_jp(u16 sound, MailBox* box, f32 frame);
void func_8096CC7C_jp(MailBox* box);
void aMBX_wait(MailBox* box, Game_Play* play);
void func_8096CF40_jp(MailBox* box, Game_Play* play);
void func_8096CFF4_jp(MailBox* box, Game_Play* play);
void func_8096D070_jp(MailBox* box, Game_Play* play);
void func_8096D0E0_jp(MailBox* box, s32 action);
void func_8096D194_jp(Actor* thisx, Game_Play* play);
void aMBX_actor_init(Actor* thisx, Game_Play* play);

#if 0
ActorProfile MailBox_Profile = {
    /* */ ACTOR_MAIL_BOX,
    /* */ ACTOR_PART_0,
    /* */ 0,
    /* */ 0xA000,
    /* */ OBJECT_26,
    /* */ sizeof(MailBox),
    /* */ aMBX_actor_ct,
    /* */ aMBX_actor_dt,
    /* */ aMBX_actor_init,
    /* */ (void*)none_proc1,
    /* */ NULL,
};
#endif

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/actors/ovl_MailBox/ac_mailbox/aMBX_actor_ct.s")

void aMBX_actor_dt(Actor* thisx, Game_Play* play) {
    cKF_SkeletonInfo_R_dt(&((MailBox*)thisx)->lid);
}

// Combine the independently animated lid and flag.
void func_8096C8FC_jp(Actor* thisx, Game_Play* play) {
    MailBox* box = (MailBox*)thisx;
    s32 segment = (s32)play->objectExchangeBank.status[thisx->unk_026].segment;
    box->animState = cKF_SkeletonInfo_R_combine_play(&box->lid, &box->flag, 6, 6, segment, segment, D_8096D53C_jp);
}

void aMBX_setup_flag_anime(MailBox* box, s32 anim) {
    MailboxAnimation* info = &D_8096D4C4_jp[anim];
    SkeletonInfoR* kf = &box->flag;
    s32 mode = ANIMATION_STOP;
    if (anim == MAILBOX_FLAG_RAISED) {
        mode = ANIMATION_REPEAT;
    }
    cKF_SkeletonInfo_R_init(kf, kf->skeleton, info->animation, info->start, info->end, info->start, 1.0f, 0.0f, mode, NULL);
    box->flagAnim = anim;
}

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/actors/ovl_MailBox/ac_mailbox/func_8096CA0C_jp.s")

// Choose the flag animation from the number of occupied mail slots.
void func_8096CB84_jp(MailBox* box) {
    s32 anim = MAILBOX_FLAG_LOWERING;
    if (mMl_count_use_mail_space(common_data.save.homes[box->arrangeIdx].mailbox, HOME_MAILBOX_SIZE) != 0) {
        if (box->flagAnim == MAILBOX_FLAG_RAISED || box->flagAnim == MAILBOX_FLAG_UNINITIALIZED) {
            anim = MAILBOX_FLAG_RAISED;
        } else {
            anim = MAILBOX_FLAG_RAISING;
        }
    }
    if (box->flagAnim != anim) {
        aMBX_setup_flag_anime(box, anim);
    }
}

// Play the flag sound at its specified animation frame.
void func_8096CC30_jp(u16 sound, MailBox* box, f32 frame) {
    if (cKF_FrameControl_passCheck_now(&box->flag.frameControl, frame) == TRUE) {
        sAdo_OngenTrgStart(sound, &box->actor.world.pos);
    }
}

// Dispatch the raising/lowering flag sound.
void func_8096CC7C_jp(MailBox* box) {
    switch (box->flagAnim) {
        case MAILBOX_FLAG_RAISING:
            func_8096CC30_jp(0x433, box, 15.0f);
            break;
        case MAILBOX_FLAG_LOWERING:
            func_8096CC30_jp(0x434, box, 15.0f);
            break;
    }
}

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/actors/ovl_MailBox/ac_mailbox/func_8096CCD4_jp.s")

void aMBX_wait(MailBox* box, Game_Play* play) {
    if (box->animState == 1) {
        func_8096CA0C_jp(box, play);

        switch (box->request) {
            case MAILBOX_REQUEST_DELIVERY:
                func_8096D0E0_jp(
                    box, MAILBOX_ACTION_DELIVERY);
                break;

            case MAILBOX_REQUEST_OPEN:
                func_8096D0E0_jp(
                    box, MAILBOX_ACTION_PLAYER_WAIT);
                break;
        }
    }

    func_8096CB84_jp(box);

    if (box->flagAnim == MAILBOX_FLAG_RAISING &&
        box->flag.frameControl.currentFrame ==
            box->flag.frameControl.end) {
        aMBX_setup_flag_anime(box, MAILBOX_FLAG_RAISED);
    }
}

extern s16 D_8096D544_jp[];
extern f32 D_FLT_8096D548_jp[];
extern s32 func_800B2A8C_jp(Game_Play*, const xyz_t*, s16);

void aMBX_pl_wait(MailBox* box, Game_Play* play) {
    if ((mPlib_get_player_actor_main_index(play) == 0x58) != FALSE) {
        func_8096D0E0_jp(box, MAILBOX_ACTION_PLAYER_OPEN);
    } else {
        xyz_t pos;
        s32 idx = box->arrangeIdx & 1;
        pos.x = D_FLT_8096D548_jp[idx] + box->actor.world.pos.x;
        pos.z = box->actor.world.pos.z + 24.0f;
        func_800B2A8C_jp(play, &pos, D_8096D544_jp[idx]);
    }
}

// Handle delivery: open, refresh the flag, close, and return to waiting.
void func_8096CF40_jp(MailBox* box, Game_Play* play) {
    FrameControl* frame = &box->lid.frameControl;
    if (cKF_FrameControl_passCheck_now(frame, 88.0f) == TRUE) func_8096CB84_jp(box);
    else if (cKF_FrameControl_passCheck_now(frame, 14.0f) == TRUE) sAdo_OngenTrgStart(0x146, &box->actor.world.pos);
    else if (cKF_FrameControl_passCheck_now(frame, 80.0f) == TRUE) sAdo_OngenTrgStart(0x147, &box->actor.world.pos);
    if (box->animState == 1) {
        box->request = MAILBOX_REQUEST_NONE;
        func_8096D0E0_jp(box, MAILBOX_ACTION_WAIT);
    }
}

// Open the mailbox inventory after the lid animation stops.
void func_8096CFF4_jp(MailBox* box, Game_Play* play) {
    if (cKF_FrameControl_passCheck_now(&box->lid.frameControl, 18.0f) == TRUE) sAdo_OngenTrgStart(0x146, &box->actor.world.pos);
    if (box->animState == 1) {
        mSM_open_submenu(&play->submenu, SUBMENU_PROGRAM_1, 1, 0);
        func_8096D0E0_jp(box, MAILBOX_ACTION_PLAYER_CLOSE);
    }
}

// Close the lid, update the flag, and clear the pending request.
void func_8096D070_jp(MailBox* box, Game_Play* play) {
    if (cKF_FrameControl_passCheck_now(&box->lid.frameControl, 4.0f) == TRUE) sAdo_OngenTrgStart(0x147, &box->actor.world.pos);
    if (box->animState == 1) {
        func_8096CB84_jp(box);
        box->request = MAILBOX_REQUEST_NONE;
        func_8096D0E0_jp(box, MAILBOX_ACTION_WAIT);
    }
}

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/actors/ovl_MailBox/ac_mailbox/func_8096D0E0_jp.s")

// Refresh the object segment, advance animation, run the state and play sounds.
void func_8096D194_jp(Actor* thisx, Game_Play* play) {
    MailBox* box = (MailBox*)thisx;
    func_8096CCD4_jp(thisx, play);
    func_8096C8FC_jp(thisx, play);
    box->actionProc(box, play);
    func_8096CC7C_jp(box);
}

void aMBX_actor_init(Actor* thisx, Game_Play* play) {
    MailBox* box = (MailBox*)thisx;
    thisx->update = func_8096D194_jp;
    thisx->draw = func_8096D314_jp;
    mFI_SetFG_common(0xF001 + box->arrangeIdx, thisx->world.pos, FALSE);
    func_8096D0E0_jp(box, MAILBOX_ACTION_WAIT);
    func_8096CB84_jp(box);
    box->flag.frameControl.currentFrame = box->flag.frameControl.end;
    func_8096D194_jp(thisx, play);
}

#pragma GLOBAL_ASM("asm/jp/nonmatchings/overlays/actors/ovl_MailBox/ac_mailbox/func_8096D28C_jp.s")

extern void* D_8096D650_jp[], *D_8096D658_jp[];
extern s32 func_80094C10_jp(s32);
extern s32 func_8096D28C_jp(Game_Play*, SkeletonInfoR*, s32, Gfx**, u8*, void*, s_xyz*, xyz_t*);
void aMBX_actor_draw(Actor* thisx, Game_Play* play) {
    MailBox* box = (MailBox*)thisx;
    SkeletonInfoR* kf = &box->lid;
    GraphicsContext* gfx = play->state.gfxCtx;
    Game* game = &play->state;
    Mtx* mtx;
    func_8096CCD4_jp(thisx, play);
    mtx = GRAPH_ALLOC_NO_ALIGN(gfx, kf->skeleton->unk01 * sizeof(Mtx));
    if (mtx != NULL) {
        _texture_z_light_fog_prim(gfx);
        if (box->flagAnim == 5) {
            Evw_Anime_Set(game, Lib_SegmentedToVirtual(D_8096D658_jp[common_data.time.season == 3]));
            if (common_data.playerNumber == func_80094C10_jp(box->arrangeIdx) && play->unk_1EA0 % 30 == 0) {
                sAdo_OngenTrgStart(0x43B, &thisx->world.pos);
            }
        } else {
            OPEN_POLY_OPA_DISP(gfx);
            gSPSegment(__polyOpa++, 8, Lib_SegmentedToVirtual(D_8096D650_jp[common_data.time.season == 3]));
            CLOSE_POLY_OPA_DISP(gfx);
        }
        cKF_Si3_draw_R_SV(play, kf, mtx, func_8096D28C_jp, NULL, thisx);
    }
}
