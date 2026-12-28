#include "global.h"

#pragma GLOBAL_ASM("asm/jp/nonmatchings/code/6FB340/func_800D76A0_jp.s")
#pragma GLOBAL_ASM("asm/jp/nonmatchings/code/6FB340/func_800D7794_jp.s")
typedef struct WatchdogDisplayState {
    u8 unk_000[0x24F];
    u8 unk_24F;
} WatchdogDisplayState;
extern WatchdogDisplayState* D_8010F400_jp;
#include "cfbinfo.h"
#include "viconfig.h"
void func_800D78F4_jp(CfbInfo* cfb) {
    func_800D2CDC_jp(cfb);

    if (D_8010F400_jp->unk_24F != 0 &&
        cfb->swapBuffer != NULL) {
        D_8010F400_jp->unk_24F = 0;
        ViConfig_UpdateVi(0);
    }
}
#include "fault.h"
#include "getcurrentms.h"
#include "m_nmi_buf.h"




void func_800D7948_jp(void) {
    u32 now = GetCurrentMilliseconds();

    if (fault_class.msgId != 0 ||
        (B_80145FF8_jp != 0 && now - B_80145FF8_jp > 5000) ||
        (B_80145FFC_jp != 0 && now - B_80145FFC_jp > 5000)) {
        APPNMI_SET(4);
    }
}
#include "viconfig.h"

void func_800D76A0_jp(void);
void func_800D7794_jp(void);
void func_800D79BC_jp(void) {
    func_800D76A0_jp();
    func_800D7794_jp();
    ViConfig_UpdateVi(1);
    D_8010F400_jp->unk_24F = 0;
}
#pragma GLOBAL_ASM("asm/jp/nonmatchings/code/6FB340/func_800D79F4_jp.s")
