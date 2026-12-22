#ifndef AC_MAILBOX_H
#define AC_MAILBOX_H

#include "ultra64.h"
#include "m_actor.h"
#include "c_keyframe.h"
#include "unk.h"

struct Game_Play;
struct MailBox;

typedef void (*MailBoxActionFunc)(struct MailBox*, struct Game_Play*);

typedef struct MailBox {
    /* 0x000 */ Actor actor;
    /* 0x174 */ u8* objectSegment;
    /* 0x178 */ s32 animState;
    /* 0x17C */ SkeletonInfoR lid;
    /* 0x1EC */ s_xyz lidJoints[7];
    /* 0x216 */ s_xyz lidMorph[7];
    /* 0x240 */ s32 lidAnim;
    /* 0x244 */ u8 unk244[4];
    /* 0x248 */ SkeletonInfoR flag;
    /* 0x2B8 */ s_xyz flagJoints[7];
    /* 0x2E2 */ s_xyz flagMorph[7];
    /* 0x30C */ s32 flagAnim;
    /* 0x310 */ s32 action;
    /* 0x314 */ MailBoxActionFunc actionProc;
    /* 0x318 */ s32 arrangeIdx;
    /* 0x31C */ s32 request;
} MailBox; // size = 0x320

#endif
