#include "global.h"
#include "scheduler_display.h"
#include "viconfig.h"
#include "PR/sched.h"
#include "libc/stddef.h"

#ifndef CC_CHECK
typedef char native_scheduler_display_size[(sizeof(WatchdogDisplayState) == 0x258) ? 1 : -1];
typedef char native_scheduler_pending_offset[(offsetof(WatchdogDisplayState, pending) == 0x244) ? 1 : -1];
typedef char native_scheduler_queued_offset[(offsetof(WatchdogDisplayState, queued) == 0x248) ? 1 : -1];
typedef char native_scheduler_framebuffer_offset[(offsetof(OSScTask, framebuffer) == 0xC) ? 1 : -1];
#endif


#pragma GLOBAL_ASM("asm/jp/nonmatchings/code/6FB780/func_800D7AE0_jp.s")

#pragma GLOBAL_ASM("asm/jp/nonmatchings/code/6FB780/func_800D7B60_jp.s")

s32 func_800D7BAC_jp(OSScTask* task) {
    void* next = osViGetNextFramebuffer();
    void* current = osViGetCurrentFramebuffer();
    if (!(task != NULL &&
        D_8010F400_jp->queued == NULL &&
        (D_8010F400_jp->queued != NULL ? D_8010F400_jp->queued->swapBuffer : NULL) != ((CfbInfo*)task->framebuffer)->unk_00 &&
        (D_8010F400_jp->pending != NULL ? D_8010F400_jp->pending->swapBuffer : NULL) != ((CfbInfo*)task->framebuffer)->unk_00 &&
        (current != ((CfbInfo*)task->framebuffer)->unk_00 || gViConfigBlackNext) &&
        (next != ((CfbInfo*)task->framebuffer)->unk_00 || gViConfigBlack))) {
        return FALSE;
    }
    return TRUE;
}
