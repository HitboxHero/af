#include "m_flashrom.h"
#include "6FD410.h"
#include "m_common_data.h"
#include "m_lib.h"
#include "libc/stddef.h"
#include "m_time.h"
#include "sFRm_flashrom.h"
#include "libu64/gfxprint.h"
#include "macros.h"
#include "PR/os_internal_flash.h"

#define AF_GAME_CODE 0x4E41464A

// Established GameCube names, with native linker identities preserved.
#define mFRm_ReturnCheckSum func_8008EE7C_jp
#define mFRm_GetFlatCheckSum func_8008EEB4_jp
#define mFRm_CheckSaveData_ID func_8008EEE8_jp
#define mFRm_CheckSaveData_common func_8008EF0C_jp
#define mFRm_SetSaveCheckData func_8008EFDC_jp
#define SAVE_FLASH_PAYLOAD_SIZE 0xF980

typedef struct FlashOperation {
    /* 0x00 */ s32 state;
    /* 0x04 */ u32 page;
    /* 0x08 */ s32 slot;
    /* 0x0C */ void* current;
    /* 0x10 */ void* base;
    /* 0x14 */ s32 retries;
} FlashOperation; // size = 0x18

typedef char FlashOperationSizeCheck[(sizeof(FlashOperation) == 0x18) ? 1 : -1];
#ifndef CC_CHECK
typedef char SaveSizeCheck[(sizeof(Save) == 0x10000) ? 1 : -1];
typedef char SaveCodeOffsetCheck[(offsetof(Save, saveCode) == 4) ? 1 : -1];
typedef char SaveLandIdOffsetCheck[(offsetof(Save, saveLandId) == 8) ? 1 : -1];
typedef char SaveTimeOffsetCheck[(offsetof(Save, saveTime) == 0xA) ? 1 : -1];
typedef char SaveChecksumOffsetCheck[(offsetof(Save, checksum) == 0x12) ? 1 : -1];
typedef char SaveLandOffsetCheck[(offsetof(Save, landInfo) == 0x2F60) ? 1 : -1];
typedef char SaveValidationFlagCheck[(offsetof(CommonData, saveValidationFailed) == 0x10A7C) ? 1 : -1];
#endif

extern s32 D_80106A90_jp;
extern s32 D_80106A94_jp;
extern u8 D_80106A98_jp;
extern s32 D_80106A9C_jp[6];
typedef s32 (*FlashWriteProc)(void*, s32, FlashOperation*);
typedef s32 (*FlashLoadProc)(Save*, Save*, FlashOperation*);
extern FlashWriteProc D_80106AB4_jp[2];
extern FlashLoadProc D_80106ABC_jp[4];
extern FlashOperation B_8013A380_jp;

extern const char RO_STR_80116F10_jp[];
extern const char RO_STR_80116F14_jp[];
extern const char RO_STR_80116F18_jp[];
extern const char RO_STR_80116F1C_jp[];
extern const char RO_STR_80116F20_jp[];
extern const char RO_STR_80116F24_jp[];

s32 func_8008F8A0_jp(Save*, s32);

void func_8008ECA0_jp(void);
void func_8008ECC8_jp(s32 arg0);
void func_8008ECF0_jp(s32 arg0);
void func_8008ED14_jp(gfxprint* printer);
void func_8008EE24_jp(void);
s32 func_8008EE5C_jp(void);
u8 func_8008EE6C_jp(void);
u16 mFRm_ReturnCheckSum(void* data, u32 size);
u16 mFRm_GetFlatCheckSum(void* arg0, u32 size, u16 arg2);
s32 mFRm_CheckSaveData_ID(Save* save);
s32 mFRm_CheckSaveData_common(Save* save, u16 landId);
s32 mFRm_CheckSaveData(void);
void mFRm_ClearSaveCheckData(CommonData* data);
void mFRm_SetSaveCheckData(Save* save);
void func_8008F020_jp(FlashOperation* arg0);
s32 func_8008F040_jp(void* arg0, UNK_TYPE arg1, FlashOperation* arg2);
s32 func_8008F0A0_jp(UNUSED UNK_PTR arg0, UNUSED UNK_TYPE arg1, FlashOperation* arg2);
s32 func_8008F1BC_jp(UNK_PTR arg0, UNK_TYPE arg1);
void func_8008F210_jp(void);
s32 func_8008F23C_jp(void);
s32 func_8008F24C_jp(Save* arg0, Save* arg1, FlashOperation* arg2);
s32 func_8008F5FC_jp(UNUSED Save* arg0, UNUSED Save* arg1, FlashOperation* arg2);
s32 func_8008F648_jp(Save* arg0, UNUSED Save* arg1, FlashOperation* arg2);
s32 func_8008F768_jp(void* arg0, void* arg1);
s32 func_8008F7C8_jp(void);

void func_8008ECA0_jp(void) {
    bzero(&D_80106A9C_jp, sizeof(D_80106A9C_jp));
}

void func_8008ECC8_jp(s32 arg0) {
    if ((arg0 >= 0) && (arg0 < ARRAY_COUNT(D_80106A9C_jp))) {
        D_80106A9C_jp[arg0] = TRUE;
    }
}

void func_8008ECF0_jp(s32 arg0) {
    if ((arg0 >= 0) && (arg0 < ARRAY_COUNT(D_80106A9C_jp))) {
        D_80106A9C_jp[arg0] = FALSE;
    }
}

void func_8008ED14_jp(gfxprint* printer) {
    gfxprint_color(printer, 250, 100, 250, 255);
    gfxprint_locate8x8(printer, 22, 3);

    if (D_80106A9C_jp[0]) {
        gfxprint_printf(printer, RO_STR_80116F10_jp);
    }

    if (D_80106A9C_jp[1]) {
        gfxprint_printf(printer, RO_STR_80116F14_jp);
    }

    if (D_80106A9C_jp[2]) {
        gfxprint_printf(printer, RO_STR_80116F18_jp);
    }

    if (D_80106A9C_jp[3]) {
        gfxprint_printf(printer, RO_STR_80116F1C_jp);
    }

    if (D_80106A9C_jp[4]) {
        gfxprint_printf(printer, RO_STR_80116F20_jp);
    }

    if (D_80106A9C_jp[5]) {
        gfxprint_printf(printer, RO_STR_80116F24_jp);
    }
}

void func_8008EE24_jp(void) {
    sFRm_Init();
    func_8008FA50_jp();
    D_80106A90_jp = 0;
    D_80106A94_jp = 0;
}

s32 func_8008EE5C_jp(void) {
    return D_80106A90_jp;
}

u8 func_8008EE6C_jp(void) {
    return D_80106A98_jp;
}

u16 mFRm_ReturnCheckSum(void* data, u32 size) {
    u16 ret = 0;
    if (size % 2 == 0) {
        for (; size > 0; size -= 2) {
            ret += *(u16*)data;
            data = (u16*)data + 1;
        }
    }
    return ret;
}

u16 mFRm_GetFlatCheckSum(void* arg0, u32 size, u16 arg2) {
    return ~(mFRm_ReturnCheckSum(arg0, size) - arg2) + 1;
}

s32 mFRm_CheckSaveData_ID(Save* save) {
    s32 ret = FALSE;

    if (save->saveCode == AF_GAME_CODE) {
        ret = TRUE;
    }
    return ret;
}

s32 mFRm_CheckSaveData_common(Save* save, u16 landId) {
    s32 ret = FALSE;

    if (mFRm_CheckSaveData_ID(save)) {
        if (((save->saveLandId & 0xFF00) == 0x3000) && (save->saveLandId == landId)) {
            ret = TRUE;
        }
    }
    return ret;
}

s32 mFRm_CheckSaveData(void) {
    return mFRm_CheckSaveData_common(&common_data.save, common_data.save.landInfo.id);
}

void mFRm_ClearSaveCheckData(CommonData* data) {
    Save* save = &data->save;
    save->saveCode = -1;
    save->saveLandId = 0xFFFF;
    mem_copy((void*)&save->saveTime, (void*)&mTM_rtcTime_clear_code, sizeof(lbRTC_time_c));
    save->checksum = 0;
}

void mFRm_SetSaveCheckData(Save* save) {
    u16 landId = common_data.save.landInfo.id;

    save->saveCode = AF_GAME_CODE;
    save->saveLandId = landId;
    lbRTC_TimeCopy(&save->saveTime, &common_data.time.rtcTime);
}

void func_8008F020_jp(FlashOperation* arg0) {
    arg0->state = 0;
    arg0->page = 0;
    arg0->slot = 0;
    arg0->current = NULL;
    arg0->base = NULL;
    arg0->retries = 0;
}

s32 func_8008F040_jp(void* arg0, UNK_TYPE arg1, FlashOperation* arg2) {
    u32 var_a1 = (arg1 == 0) ? 0 : 0x200;

    arg2->state = 1;
    arg2->page = var_a1;
    arg2->slot = arg1;
    arg2->current = arg0;
    arg2->base = arg2->current;
    arg2->retries = 0;

    sFRm_WriteAsync(arg2->current, arg2->page, 0x80);
    return 0;
}

s32 func_8008F0A0_jp(UNUSED UNK_PTR arg0, UNUSED UNK_TYPE arg1, FlashOperation* arg2) {
    u32 pageNum;
    s32 ret = 0;

    pageNum = arg2->slot * 0x200;
    if (sFRm_IsBusy() == 1) {
        if (sFRm_GetResult() == -1) {
            if (arg2->retries < 3) {
                arg2->current = arg2->base;
                sFRm_WriteAsync(arg2->current, pageNum, 0x80);
                arg2->retries++;
                arg2->page = pageNum;
            } else {
                func_8008F020_jp(arg2);
                ret = -1;
                func_8008ECC8_jp(2);
            }
        } else {
            arg2->page += 0x80;
            if (arg2->page >= (pageNum + 0x200)) {
                sFRm_AwaitResult();
                func_8008F020_jp(arg2);
                ret = 1;
            } else {
                sFRm_AwaitResult();
                arg2->current = (u8*)arg2->current + 0x4000;
                sFRm_WriteAsync(arg2->current, arg2->page, 0x80);
            }
        }
    }

    return ret;
}

s32 func_8008F1BC_jp(UNK_PTR arg0, UNK_TYPE arg1) {
    s32 ret = 1;

    if ((B_8013A380_jp.state >= 0) && (B_8013A380_jp.state < ARRAY_COUNT(D_80106AB4_jp))) {
        ret = D_80106AB4_jp[B_8013A380_jp.state](arg0, arg1, &B_8013A380_jp);
    }

    return ret;
}

void func_8008F210_jp(void) {
    func_8008F020_jp(&B_8013A380_jp);
    D_80106A94_jp = 0;
}

s32 func_8008F23C_jp(void) {
    return D_80106A94_jp;
}

s32 func_8008F24C_jp(Save* arg0, Save* arg1, FlashOperation* arg2) {
    UNUSED s32 pad[2]; // Tested removal changes native IDO frame; semantic recovery pending.
    s32 ret = 0;
    s32 retries;
    s32 var_s2 = 0;
    s32 sp30 = 0;
    s32 sp2C = 0;

    func_8008ECC8_jp(5);
    func_8008F020_jp(arg2);
    D_80106A94_jp = 1;
    bzero(arg0, sizeof(Save));
    common_data.saveValidationFailed = 0;
    if (sFRm_IsInit() == 0) {
        func_8008F020_jp(arg2);
        ret = 1;
    }

    if (ret == 0) {
        retries = 0;
        while (TRUE) {
            func_8008F8A0_jp(arg0, 0);
            if (mFRm_CheckSaveData_ID(arg0)) {
                var_s2 = 1;
            }

            if ((mFRm_ReturnCheckSum((void*)arg0, SAVE_FLASH_PAYLOAD_SIZE) == 0) &&
                mFRm_CheckSaveData_common(arg0, arg0->landInfo.id)) {
                D_80106A90_jp = 0;
                func_8008F020_jp(arg2);
                sp30 = 1;
                arg2->state = 1;
                arg2->page = 0;
                arg2->slot = 0;
                D_80106A94_jp = 0;
                func_8008ECF0_jp(5);
                break;
            }

            if (retries >= 3) {
                break;
            }

            retries++;
        }
    }

    if (ret == 0) {
        retries = 0;
        while (TRUE) {
            bzero(arg0, sizeof(Save));
            func_8008F8A0_jp(arg0, 0x200);
            if (mFRm_CheckSaveData_ID(arg0)) {
                var_s2 = 1;
            }

            if ((mFRm_ReturnCheckSum((void*)arg0, SAVE_FLASH_PAYLOAD_SIZE) == 0) &&
                mFRm_CheckSaveData_common(arg0, arg0->landInfo.id)) {
                func_8008F020_jp(arg2);
                if (sp30 == 0) {
                    D_80106A90_jp = 1;
                    arg2->state = 1;
                    arg2->page = 0x200;
                    arg2->slot = 1;
                }
                sp2C = 1;
                break;
            }

            if (retries >= 3) {
                break;
            }

            retries++;
        }
    }

    if ((ret == 0) && (sp30 == 0) && (sp2C == 0)) {
        ret = 1;
        if (var_s2 != 0) {
            common_data.saveValidationFailed = 1;
        }
        func_8008F020_jp(arg2);
        func_8008ECF0_jp(5);
    } else if ((sp30 == 1) && (sp2C == 1)) {
        func_8008F020_jp(arg2);
        bzero(arg0, sizeof(Save));
        func_8008F8A0_jp(arg0, 0);
        bzero(arg1, sizeof(Save));
        func_8008F8A0_jp(arg1, 0x200);
        if (bcmp(arg0, arg1, SAVE_FLASH_PAYLOAD_SIZE)) {
            D_80106A90_jp = 1;
            arg2->state = 1;
            arg2->page = 0x200;
            arg2->slot = 1;
        } else {
            D_80106A90_jp = 0;
            ret = 1;
            func_8008ECF0_jp(5);
            D_80106A94_jp = 0;
        }
    }
    return ret;
}

#pragma GLOBAL_ASM("asm/jp/nonmatchings/code/m_flashrom/func_8008F530_jp.s")

s32 func_8008F5FC_jp(UNUSED Save* arg0, UNUSED Save* arg1, FlashOperation* arg2) {
    arg2->current = arg2->base;
    sFRm_WriteAsync(arg2->current, arg2->page, 0x80);
    arg2->state = 3;
    return 0;
}

s32 func_8008F648_jp(Save* arg0, UNUSED Save* arg1, FlashOperation* arg2) {
    u32 pageNum;
    s32 ret = 0;

    pageNum = arg2->slot * 0x200;
    if (sFRm_IsBusy() == 1) {
        if (sFRm_GetResult() == -1) {
            if (arg2->retries < 3) {
                arg2->current = arg2->base;
                sFRm_WriteAsync(arg0, pageNum, 0x80);
                arg2->retries++;
                arg2->page = pageNum;
            } else {
                func_8008F020_jp(arg2);
                ret = 1;
                func_8008ECC8_jp(2);
            }
        } else {
            arg2->page += 0x80;
            if (arg2->page >= (pageNum + 0x200)) {
                sFRm_AwaitResult();
                func_8008F020_jp(arg2);
                ret = 1;
            } else {
                sFRm_AwaitResult();
                arg2->current = (u8*)arg2->current + 0x4000;
                sFRm_WriteAsync(arg2->current, arg2->page, 0x80);
            }
        }
    }

    return ret;
}

s32 func_8008F768_jp(void* arg0, void* arg1) {
    s32 ret;

    if ((B_8013A380_jp.state >= 0) && (B_8013A380_jp.state < ARRAY_COUNT(D_80106ABC_jp))) {
        ret = D_80106ABC_jp[B_8013A380_jp.state](arg0, arg1, &B_8013A380_jp);
    } else {
        func_8008F020_jp(&B_8013A380_jp);
        ret = 1;
    }
    return ret;
}

s32 func_8008F7C8_jp(void) {
    u8* iter = (u8*)&common_data.save;
    s32 err;
    s32 retries;
    s32 end = SAVE_FLASH_PAYLOAD_SIZE / FLASH_BLOCK_SIZE;
    s32 ret = 0;
    u32 pageNum;

    sFRm_EraseAll();
    mFRm_SetSaveCheckData(&common_data.save);
    common_data.save.checksum =
        mFRm_GetFlatCheckSum(&common_data.save, SAVE_FLASH_PAYLOAD_SIZE, common_data.save.checksum);

    for (pageNum = 0; pageNum < end; pageNum++) {
        if (sFRm_WritePage(iter, pageNum) == -1) {
            for (retries = 0; retries < 3; retries++) {
                err = sFRm_WritePage(iter, pageNum);
                if (err == 0) {
                    break;
                }
            }

            if (err == -1) {
                ret = -1;
            }
        }
        iter += FLASH_BLOCK_SIZE;
    }

    return ret;
}

#pragma GLOBAL_ASM("asm/jp/nonmatchings/code/m_flashrom/func_8008F8A0_jp.s")

s32 func_8008F938_jp(void) {
    return func_8008F8A0_jp(&common_data.save, D_80106A90_jp * 0x200);
}

#pragma GLOBAL_ASM("asm/jp/nonmatchings/code/m_flashrom/func_8008F968_jp.s")

/* Native asynchronous flash-write control block. */
typedef struct FlashAsyncWriteState {
    s32 state;
    s32 page;
    u8* current;
    u8* base;
    s32 verifyRetries;
    s32 writeRetries;
    s32 readRetries;
    s32 allocRetries;
} FlashAsyncWriteState;

typedef char FlashAsyncWriteStateSizeCheck[(sizeof(FlashAsyncWriteState) == 0x20) ? 1 : -1];
extern FlashAsyncWriteState B_8013A398_jp;
void func_8008FA28_jp(FlashAsyncWriteState* state) {
    state->state = 0;
    state->page = 0;
    state->current = NULL;
    state->base = NULL;
    state->verifyRetries = 0;
    state->writeRetries = 0;
    state->readRetries = 0;
    state->allocRetries = 0;
}

void func_8008FA50_jp(void) {
    func_8008FA28_jp(&B_8013A398_jp);
}

#pragma GLOBAL_ASM("asm/jp/nonmatchings/code/m_flashrom/func_8008FA74_jp.s")

s32 func_8008FA74_jp(void);
s32 func_8008FAB4_jp(void) {
    sFRm_AwaitResult();
    func_8008FA74_jp();
    return TRUE;
}

s32 func_8008FAE0_jp(FlashAsyncWriteState* state) {
    s32 ret = 0;
    func_8008ECA0_jp();
    state->current = func_800D97A0_jp(SAVE_FLASH_PAYLOAD_SIZE);
    if (state->current != NULL) {
        state->base = state->current;
        state->state = 1;
        state->allocRetries = 0;
    } else if (state->allocRetries < 10) {
        state->allocRetries++;
    } else {
        func_8008FA74_jp();
        ret = -1;
        func_8008ECC8_jp(1);
    }
    return ret;
}

s32 func_8008FB64_jp(FlashAsyncWriteState* state) {
    Save* save = (Save*)state->current;
    bcopy(&common_data.save, save, SAVE_FLASH_PAYLOAD_SIZE);
    state->page = 0;
    state->writeRetries = 0;
    save->saveVersion = 2;
    mFRm_SetSaveCheckData(save);
    save->checksum = mFRm_GetFlatCheckSum(save, SAVE_FLASH_PAYLOAD_SIZE, save->checksum);
    sFRm_WriteAsync(state->current, 0, FLASH_BLOCK_SIZE);
    state->state = 2;
    return 0;
}

s32 func_8008FBEC_jp(FlashAsyncWriteState* state) {
    s32 ret = 0;
    if (sFRm_IsBusy() == TRUE) {
        if (sFRm_GetResult() == -1) {
            if (state->writeRetries < 3) {
                state->page = 0;
                state->current = state->base;
                sFRm_WriteAsync(state->current, 0, 0x80);
                state->writeRetries++;
            } else {
                func_8008FAB4_jp();
                ret = -1;
                func_8008ECC8_jp(2);
            }
        } else {
            state->page += 0x80;
            if ((u32)state->page >= 0x200) {
                sFRm_AwaitResult();
                state->state = 3;
                state->writeRetries = 0;
                state->current = state->base;
            } else {
                sFRm_AwaitResult();
                state->current += 0x4000;
                sFRm_WriteAsync(state->current, state->page, 0x80);
            }
        }
    }
    return ret;
}

#pragma GLOBAL_ASM("asm/jp/nonmatchings/code/m_flashrom/func_8008FCE8_jp.s")

s32 func_8008FDD4_jp(FlashAsyncWriteState* state) {
    s32 ret = 0;
    state->current = state->base;
    if (func_8008F8A0_jp((Save*)state->current, 0) == TRUE) {
        state->readRetries = 0;
        state->state = 5;
        state->page = 0x200;
        sFRm_WriteAsync(state->current, 0x200, FLASH_BLOCK_SIZE);
    } else if (state->readRetries < 3) {
        state->readRetries++;
    } else {
        func_8008FA74_jp();
        ret = -1;
        func_8008ECC8_jp(3);
    }
    return ret;
}

s32 func_8008FE74_jp(FlashAsyncWriteState* state) {
    s32 ret = 0;
    if (sFRm_IsBusy() == TRUE) {
        if (sFRm_GetResult() == -1) {
            if (state->writeRetries < 3) {
                state->current = state->base;
                state->state = 4;
                state->writeRetries++;
            } else {
                func_8008FAB4_jp();
                ret = -1;
                func_8008ECC8_jp(2);
            }
        } else {
            state->page += 0x80;
            if ((u32)state->page >= 0x400) {
                sFRm_AwaitResult();
                state->state = 6;
                state->writeRetries = 0;
                state->current = state->base;
            } else {
                sFRm_AwaitResult();
                state->current += 0x4000;
                sFRm_WriteAsync(state->current, state->page, 0x80);
            }
        }
    }
    return ret;
}

s32 func_8008FF60_jp(FlashAsyncWriteState* state) {
    s32 ret = 0;
    if (func_8008F8A0_jp((Save*)state->current, 0x200) == TRUE) {
        state->readRetries = 0;
        if (mFRm_ReturnCheckSum(state->current, SAVE_FLASH_PAYLOAD_SIZE) == 0) {
            func_8008FA74_jp();
            ret = 1;
            func_8008ECA0_jp();
        } else if (state->verifyRetries < 3) {
            state->verifyRetries++;
            state->state = 4;
        } else {
            func_8008FA74_jp();
            ret = -1;
            func_8008ECC8_jp(4);
        }
    } else if (state->readRetries < 3) {
        state->readRetries++;
    } else {
        func_8008FA74_jp();
        ret = -1;
        func_8008ECC8_jp(3);
    }
    return ret;
}

extern s32 (*D_80106ACC_jp[])(FlashAsyncWriteState*);
s32 func_80090044_jp(void) {
    s32 state = B_8013A398_jp.state;
    s32 ret = -1;
    if (sFRm_IsInit()) {
        ret = D_80106ACC_jp[state](&B_8013A398_jp);
    } else {
        func_8008ECC8_jp(0);
    }
    return ret;
}

extern const char RO_STR_80116F28_jp[];
/* GameCube mFRm_PrintSavedDebug. */
void func_800900B0_jp(gfxprint* printer) {
    if ((u8)common_data.save.unk_0F8AC == 1) {
        gfxprint_color(printer, 50, 250, 100, 255);
        gfxprint_locate8x8(printer, 29, 3);
        gfxprint_printf(printer, RO_STR_80116F28_jp);
    }
}
