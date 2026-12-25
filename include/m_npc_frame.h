#ifndef M_NPC_FRAME_H
#define M_NPC_FRAME_H

#include "m_actor.h"
#include "c_keyframe.h"
#include "libc/stddef.h"

/* Native NPC and NPC2 animation-effect prefix. Both overlays have the same offsets. */
typedef struct NpcEffectTiming {
    s16 effectIndex;
    u8 endFrame;
    u8 count;
    u32* triggerFrames;
} NpcEffectTiming;

typedef struct NpcFrameView {
    Actor actor;
    u8 unk_174[0x24];
    FrameControl frame;
    u8 unk_1B0[0x72C-0x1B0];
    s16 effectFrame;
    s16 effectId;
    NpcEffectTiming* effectTiming;
    u32 effectTimer;
} NpcFrameView;

typedef char NpcEffectTimingSizeCheck[(sizeof(NpcEffectTiming) == 8) ? 1 : -1];
typedef char NpcEffectFrameOffsetCheck[(offsetof(NpcFrameView, frame) == 0x198) ? 1 : -1];
typedef char NpcEffectIdOffsetCheck[(offsetof(NpcFrameView, effectId) == 0x72E) ? 1 : -1];
typedef char NpcEffectTimingOffsetCheck[(offsetof(NpcFrameView, effectTiming) == 0x730) ? 1 : -1];
typedef char NpcEffectTimerOffsetCheck[(offsetof(NpcFrameView, effectTimer) == 0x734) ? 1 : -1];

#endif
