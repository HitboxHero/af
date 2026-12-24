#ifndef M_HAND_OVL_H
#define M_HAND_OVL_H

#include "ultra64.h"
#include "unk.h"
#include "c_keyframe.h"
#include "PreRender.h"
#include "m_mail.h"

struct Submenu;

typedef enum HandAction {
    HAND_ACTION_POINT,
    HAND_ACTION_SIDE,
    HAND_ACTION_CLOSE,
    HAND_ACTION_HOLD,
    HAND_ACTION_OPEN,
    HAND_ACTION_CLOSE2,
    HAND_ACTION_MAX
} HandAction;

typedef struct HandOverlay {
    /* 0x000 */ s32 type;
    /* 0x004 */ f32 pos[2];
    /* 0x00C */ f32 offset[2];
    /* 0x014 */ s16 moveFlag;
    /* 0x016 */ s16 waitTimer;
    /* 0x018 */ SkeletonInfoR keyframe;
    /* 0x088 */ s32 keyframeState;
    /* 0x08C */ s_xyz work[29];
    /* 0x13A */ s_xyz morph[29];
    /* 0x1E8 */ PreRender render;
    /* 0x238 */ s16 action;
    /* 0x23A */ s16 nextAction;
    /* 0x23C */ u16 item;
    /* 0x23E */ Mail_c mail;
    /* 0x2E4 */ u32 itemCondition;
    /* 0x2E8 */ u8 holdTable;
    /* 0x2E9 */ u8 holdIndex;
    /* 0x2EA */ u8 returnFlag;
    /* 0x2EB */ u8 unk_2EB;
    /* 0x2EC */ u8 unk_2EC[4];
    /* 0x2F0 */ void (*nopHand)(struct Submenu*);
    /* 0x2F4 */ void (*setHand)(struct Submenu*);
    /* 0x2F8 */ u8 unk_2F8[8];
} HandOverlay; // size = 0x300

void mHD_hand_ovl_construct(struct Submenu* submenu);
void mHD_hand_ovl_destruct(struct Submenu* submenu);

#endif
