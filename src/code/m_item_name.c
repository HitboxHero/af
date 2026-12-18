#include "m_item_name.h"
#include "m_std_dma.h"

extern const char RO_STR_801170B0_jp[];

void func_80096710_jp(void* dst, RomOffset vrom) {
    DmaMgr_RequestSyncDebug(dst, vrom, 10, RO_STR_801170B0_jp, 85);
}

#pragma GLOBAL_ASM("asm/jp/nonmatchings/code/m_item_name/mIN_copy_name_str.s")
