#ifndef SCHEDULER_DISPLAY_H
#define SCHEDULER_DISPLAY_H

#include "cfbinfo.h"

/* Native scheduler context: video-buffer portion only. */
typedef struct WatchdogDisplayState {
    u8 unk_000[0x240];
    CfbInfo* current;
    CfbInfo* pending;
    CfbInfo* queued;
    u8 unk_24C[3];
    u8 unk_24F;
    u8 unk_250[8];
} WatchdogDisplayState;

extern WatchdogDisplayState* D_8010F400_jp;

#endif
